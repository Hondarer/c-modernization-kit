/**
 *******************************************************************************
 *  @file           service-sample-impl.c
 *  @brief          クロスプラットフォーム サービスのサンプル処理を実装します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/28
 *  @version        2.0.0
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <cplat/account/account.h>
#include <cplat/crt/stdio.h>
#include <cplat/clock/monotonic_time.h>
#include <cplat/clock/timespan.h>
#include <cplat/ipc/ipc.h>
#include <cplat/service/service.h>

#include "service-sample.h"

/** 状態テキストを組み立てる配列の大きさ [byte] (終端 NUL を含む)。 */
#define SAMPLE_STATUS_TEXT_SIZE 64U

static_assert(SAMPLE_STATUS_TEXT_SIZE >= 53U, "状態テキストの文面と 20 桁と終端 NUL が収まること");
static_assert(CPLAT_ACCOUNT_NAME_SIZE >= CPLAT_ACCOUNT_ID_TEXT_SIZE, "名前の代わりに、識別子の文字列が収まること");

/** 周期処理の待機間隔 [秒]。 */
#define SAMPLE_CYCLE_INTERVAL_SECONDS 1

static int on_start(void *user_data);
static int on_run(void *user_data);
static int on_stop(void *user_data);
static void on_event(const cplat_service_event_info *info, void *user_data);
static void trace_session_event(const cplat_service_event_info *info, const char *action);
static void on_reload(void *user_data);

/**
 *  @brief          状態の問い合わせの待ち受けを始めます。
 *  @param[in,out]  status_server 待ち受け。`ipc_server` は NULL であること。
 *  @return         @ref CPLAT_OK 、または失敗に対応する結果コードを返します。
 *                  失敗した場合、`ipc_server` は NULL のままです。
 */
static int start_status_server(service_sample_status_server *status_server);

/**
 *  @brief          状態の問い合わせの待ち受けを止めます。
 *  @param[in,out]  status_server 待ち受け。待ち受けていない場合は何もしません。
 *  @return         @ref CPLAT_OK 、または失敗に対応する結果コードを返します。
 *                  失敗した場合は、スレッドが参照を続けるため、サーバーを破棄しません。
 */
static int stop_status_server(service_sample_status_server *status_server);

/**
 *  @brief          状態の問い合わせに答えます。
 *  @param[in]      method_id         メソッド ID。
 *  @param[in]      peer_user         要求したユーザー。
 *  @param[in]      request_data      要求ペイロード。使用しません。
 *  @param[in]      request_size      要求ペイロード長 [byte]。使用しません。
 *  @param[out]     response_buffer   応答ペイロードの格納先。
 *  @param[in]      response_size     @p response_buffer の容量 [byte]。
 *  @param[out]     response_size_out 書き込んだ応答ペイロード長 [byte] の格納先。
 *  @param[in]      user_context      待ち受け (@ref service_sample_status_server)。
 *  @return         @ref CPLAT_OK 、または失敗に対応する結果コードを返します。
 */
static int on_get_status(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                         size_t request_size, void *response_buffer, size_t response_size, size_t *response_size_out,
                         void *user_context);

/** サービス定義。 */
const cplat_service_definition g_service_def = {"service-sample",
                                                "C Modernization-kit Service Sample",
                                                "c-modernization-kit のクロスプラットフォーム サービス サンプルです。",
                                                on_start,
                                                on_run,
                                                on_stop,
                                                NULL,
                                                on_event,
                                                on_reload,
                                                NULL};

/* 要求するユーザーとサービスのユーザーが異なるため、CPLAT_IPC_SCOPE_SYSTEM の宛先を使う。
   サービスは root または LocalSystem で動くため、server_user は未設定にする。 */
const cplat_ipc_endpoint g_service_sample_status_endpoint = {
    CPLAT_IPC_SCOPE_SYSTEM, {CPLAT_ACCOUNT_KIND_NONE, 0U, {0U}}, "service-sample", NULL, "status", NULL};

static int on_start(void *user_data)
{
    service_sample_status_server *status_server = (service_sample_status_server *)user_data;

    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "起動処理 開始");

    /* TODO: ここに初期化処理を書く */

    /* 要求を受け付ける前に、初期化を終えておく。 */
    if (status_server != NULL)
    {
        int rc = start_status_server(status_server);

        if (rc != CPLAT_OK)
        {
            return rc;
        }
    }

    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "起動処理 終了");

    return 0;
}

static int on_run(void *user_data)
{
    char status_text[SAMPLE_STATUS_TEXT_SIZE];
    unsigned long cycle_count = 0;
    cplat_timespan cycle_interval;
    int rc;

    (void)user_data;

    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL,
                             "動作中です。Ctrl+C または停止コマンドで終了します。");
    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "サービス処理 開始");

    rc = cplat_timespan_from_seconds(SAMPLE_CYCLE_INTERVAL_SECONDS, &cycle_interval);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    while (cplat_service_wait_for_stop(cycle_interval) == CPLAT_ERR_TIMEOUT)
    {
        (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_VERBOSE, NULL, "動作中...");
        cycle_count++;
        (void)cplat_snprintf(status_text, sizeof(status_text), "動作中 (周期処理 %lu 回目)", cycle_count);
        cplat_service_set_status_text(status_text);
    }

    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "サービス処理 終了");

    return 0;
}

static int on_stop(void *user_data)
{
    service_sample_status_server *status_server = (service_sample_status_server *)user_data;
    int rc = CPLAT_OK;

    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "停止処理 開始");

    if (status_server != NULL)
    {
        rc = stop_status_server(status_server);
    }

    /* TODO: ここに停止処理を書く */
    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "停止処理 終了");

    return rc;
}

static void on_event(const cplat_service_event_info *info, void *user_data)
{
    (void)user_data;

    switch (info->type)
    {
    case CPLAT_SERVICE_EVENT_POWER_SUSPEND:
        (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "サスペンドを開始します。");
        break;
    case CPLAT_SERVICE_EVENT_POWER_RESUME:
        (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL,
                                 "サスペンドから復帰しました。");
        break;
    case CPLAT_SERVICE_EVENT_SESSION_LOGON:
        trace_session_event(info, "ログオンしました");
        break;
    case CPLAT_SERVICE_EVENT_SESSION_LOGOFF:
        trace_session_event(info, "ログオフしました");
        break;
    case CPLAT_SERVICE_EVENT_SESSION_CONNECT:
        trace_session_event(info, "接続されました");
        break;
    case CPLAT_SERVICE_EVENT_SESSION_DISCONNECT:
        trace_session_event(info, "切断されました");
        break;
    case CPLAT_SERVICE_EVENT_SESSION_LOCK:
        trace_session_event(info, "ロックされました");
        break;
    case CPLAT_SERVICE_EVENT_SESSION_UNLOCK:
        trace_session_event(info, "ロック解除されました");
        break;
    case CPLAT_SERVICE_EVENT_PRESHUTDOWN:
        (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL,
                                 "システムのシャットダウンが始まります。");
        break;
    default:
        (void)cplat_tracer_writef(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_WARNING, NULL,
                                  "未知のイベントです (種別: %d)。", (int)info->type);
        break;
    }
}

static void trace_session_event(const cplat_service_event_info *info, const char *action)
{
    char user_text[CPLAT_ACCOUNT_ID_TEXT_SIZE];

    if ((info->user.kind != CPLAT_ACCOUNT_KIND_NONE) &&
        (cplat_account_id_to_string(user_text, sizeof(user_text), &info->user) == CPLAT_OK))
    {
        (void)cplat_tracer_writef(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL,
                                  "セッションが%s (ID: %s、ユーザー: %s)。", action, info->session_id.text, user_text);
        return;
    }

    (void)cplat_tracer_writef(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "セッションが%s (ID: %s)。",
                              action, info->session_id.text);
}

static void on_reload(void *user_data)
{
    (void)user_data;

    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "設定再読込 開始");

    /* TODO: ここに設定再読込処理を書く */
    (void)cplat_tracer_write(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_INFO, NULL, "設定再読込 終了");
}

/* Doxygen コメントは、宣言に記載 */

static int start_status_server(service_sample_status_server *status_server)
{
    cplat_ipc_server_options options = {0};
    cplat_ipc_server *ipc_server = NULL;
    cplat_error error = {0};
    int rc;

    /* 待ち受けの開始の直後から要求が届くため、起動した時刻を先に決める。 */
    rc = cplat_monotonic_time_now(&status_server->started_at);

    if (rc == CPLAT_OK)
    {
        options.access_policy.mode = CPLAT_IPC_ACCESS_AUTHENTICATED_USERS;
        rc = cplat_ipc_server_create(&g_service_sample_status_endpoint, &options, &ipc_server, &error);
    }

    if (rc == CPLAT_OK)
    {
        rc = cplat_ipc_server_register_handler(ipc_server, SERVICE_SAMPLE_METHOD_GET_STATUS, on_get_status,
                                               status_server);
    }

    if (rc == CPLAT_OK)
    {
        rc = cplat_ipc_server_start(ipc_server, &error);
    }

    if (rc != CPLAT_OK)
    {
        (void)cplat_tracer_writef(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_ERROR, NULL,
                                  "状態の問い合わせの待ち受けを始められませんでした (結果コード: %d、詳細: %lu)。", rc,
                                  error.code);
        cplat_ipc_server_dispose(ipc_server);
        return rc;
    }

    status_server->ipc_server = ipc_server;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int stop_status_server(service_sample_status_server *status_server)
{
    cplat_timespan timeout;
    cplat_error error = {0};
    int rc;

    if (status_server->ipc_server == NULL)
    {
        return CPLAT_OK;
    }

    rc = cplat_timespan_from_seconds(CPLAT_IPC_DEFAULT_STOP_TIMEOUT_SECONDS, &timeout);

    if (rc == CPLAT_OK)
    {
        rc = cplat_ipc_server_stop(status_server->ipc_server, timeout, &error);
    }

    if (rc != CPLAT_OK)
    {
        (void)cplat_tracer_writef(service_sample_get_tracer(), CPLAT_TRACE_LEVEL_ERROR, NULL,
                                  "状態の問い合わせの待ち受けを止められませんでした (結果コード: %d、詳細: %lu)。", rc,
                                  error.code);
        return rc;
    }

    cplat_ipc_server_dispose(status_server->ipc_server);
    status_server->ipc_server = NULL;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int on_get_status(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                         size_t request_size, void *response_buffer, size_t response_size, size_t *response_size_out,
                         void *user_context)
{
    const service_sample_status_server *status_server = (const service_sample_status_server *)user_context;
    service_sample_status status;
    cplat_monotonic_time now;
    cplat_timespan elapsed;
    int rc;

    (void)method_id;
    (void)request_data;
    (void)request_size;

    /* 応答は別のユーザーのプロセスへ渡るため、使わない領域に残ったデータを含めない。 */
    memset(&status, 0, sizeof(status));

    if (response_size < sizeof(status))
    {
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    rc = cplat_monotonic_time_now(&now);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = cplat_monotonic_time_difference(&now, &status_server->started_at, &elapsed);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    status.elapsed_seconds = elapsed.tv_sec;

    if (cplat_account_get_name(status.user_name, sizeof(status.user_name), NULL, peer_user) != CPLAT_OK)
    {
        rc = cplat_account_id_to_string(status.user_name, sizeof(status.user_name), peer_user);
        if (rc != CPLAT_OK)
        {
            return rc;
        }
    }

    memcpy(response_buffer, &status, sizeof(status));
    *response_size_out = sizeof(status);

    return CPLAT_OK;
}
