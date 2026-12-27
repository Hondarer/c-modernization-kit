/**
 *******************************************************************************
 *  @file           service-sample.c
 *  @brief          `cplat/service/service.h` を利用するサービス CLI エントリ ポイントを実装します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/28
 *  @version        2.0.0
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cplat/argparser/argparser.h>
#include <cplat/clock/timespan.h>
#include <cplat/console/console.h>
#include <cplat/ipc/ipc.h>
#include <cplat/runtime/elevated_process.h>
#include <cplat/service/service.h>
#include <cplat/trace/trace_file.h>

#include "service-sample.h"

/** 状態の問い合わせの期限 [秒]。 */
#define STATUS_TIMEOUT_SECONDS 5

static void tracer_close(void);
static int tracer_open(const cplat_service_definition *def, const int enable_stderr);
static int dispatch_elevated_command(const char *command, const cplat_service_definition *def);

/**
 *  @brief          動作中のサービスへ状態を問い合わせ、結果を表示します。
 *  @return         成功時は `EXIT_SUCCESS`、失敗時は `EXIT_FAILURE` を返します。
 */
static int print_service_status(void);

/**
 *  @brief          動作中のサービスへ状態を問い合わせます。
 *  @param[out]     status_out 状態の格納先。
 *  @return         @ref CPLAT_OK 、または失敗に対応する結果コードを返します。
 */
static int query_service_status(service_sample_status *status_out);

/** サンプル共通の tracer ハンドル。main() が open / close します。 */
static cplat_tracer *s_tracer = NULL;

/** 状態の問い合わせの待ち受け。停止できなかった場合にスレッドが参照を続けるため、静的な領域に置きます。 */
static service_sample_status_server s_status_server = {0};

/**
 *  @brief          メイン エントリ ポイント。
 *  @param[in]      argc  コマンド ライン引数の数。
 *  @param[in]      argv  コマンド ライン引数の配列。
 *  @return         正常終了時は 0、異常終了時は 0 以外を返します。
 */
int main(int argc, char *argv[])
{
    int attached = 0;
    int need_help = 0;
    const char *command = NULL;
    int parse_result;
    int is_service_mode;
    cplat_service_definition def;
    int rc = EXIT_FAILURE;

    /*
     * 昇格起動された場合、親プロセスの名前付きパイプへ標準出力・標準エラー出力を接続する。
     * 失敗時は標準ストリームの状態が不定となるため、出力に頼らず即終了する。
     */
    if (cplat_elevated_process_attach_output_pipes(&argc, argv, &attached) != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    cplat_console_init();

    if (cplat_argparser_init(argc, argv, "サービスの登録、削除、起動を行います。") != CPLAT_OK)
    {
        (void)fprintf(stderr, "引数の解析の準備に失敗しました。\n");
        return EXIT_FAILURE;
    }

    (void)cplat_argparser_register_flag("-h", "--help", "ヘルプを表示します。", &need_help);
    (void)cplat_argparser_register_positional_string("command", "install、uninstall、run、console、status のいずれか。",
                                                     CPLAT_ARGPARSER_REQUIRED, &command);

    if (cplat_argparser_get_register_error_count() > 0)
    {
        (void)cplat_argparser_print_register_error_messages(stderr);
        return EXIT_FAILURE;
    }

    parse_result = cplat_argparser_parse();

    if (need_help != 0)
    {
        if (cplat_argparser_print_usage(stdout) != CPLAT_OK || fflush(stdout) != 0 || ferror(stdout) != 0)
        {
            (void)fprintf(stderr, "エラー: 使い方を標準出力へ書き込めませんでした。\n");
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;
    }

    if (parse_result != CPLAT_OK)
    {
        (void)cplat_argparser_print_error_messages(stderr);
        (void)cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    if (strcmp(command, "install") != 0 && strcmp(command, "uninstall") != 0 && strcmp(command, "run") != 0 &&
        strcmp(command, "console") != 0 && strcmp(command, "status") != 0)
    {
        (void)fprintf(stderr, "不明なコマンド '%s'\n\n", command);
        (void)cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    if (strcmp(command, "status") == 0)
    {
        return print_service_status();
    }

    is_service_mode = (strcmp(command, "run") == 0);

    if (is_service_mode != 0)
    {
        if (cplat_service_prepare_run() != CPLAT_OK)
        {
            (void)fprintf(stderr, "エラー: run コマンドの実行の準備に失敗しました。\n");
            return EXIT_FAILURE;
        }
    }

    (void)tracer_open(&g_service_def, !is_service_mode);

    def = g_service_def;
    def.tracer = s_tracer;

    if (strcmp(command, "install") == 0 || strcmp(command, "uninstall") == 0)
    {
        rc = dispatch_elevated_command(command, &def);
    }
    else if (strcmp(command, "run") == 0)
    {
        int exit_code = EXIT_FAILURE;

        /* console は、一般ユーザーが使うことがあり、共通サービス空間の宛先を作れないため、run だけが待ち受ける。 */
        def.user_data = &s_status_server;

        if (cplat_service_run(&def, &exit_code) == CPLAT_OK)
        {
            rc = exit_code;
        }
    }
    else if (strcmp(command, "console") == 0)
    {
        int exit_code = EXIT_FAILURE;
        if (cplat_service_run_console(&def, &exit_code) == CPLAT_OK)
        {
            rc = exit_code;
        }
    }

    tracer_close();

    return rc;
}

/* Doxygen コメントは、宣言に記載 */

cplat_tracer *service_sample_get_tracer(void)
{
    return s_tracer;
}

/*
 * ============================================================
 *  内部ヘルパー
 * ============================================================
 */

static void tracer_close(void)
{
    if (s_tracer != NULL)
    {
        (void)cplat_tracer_stop(s_tracer);
        cplat_tracer_dispose(&s_tracer);
        s_tracer = NULL;
    }
}

static int tracer_open(const cplat_service_definition *def, const int enable_stderr)
{
    cplat_trace_level stderr_level;
    int file_result;
    int start_result;

    s_tracer = cplat_tracer_create(CPLAT_TRACER_CONCURRENCY_TRACER_MANAGED);
    if (s_tracer == NULL)
    {
        return -1;
    }

    (void)cplat_tracer_set_name(s_tracer, def->name, 0);
    (void)cplat_tracer_set_os_level(s_tracer, CPLAT_TRACE_LEVEL_NONE);

    stderr_level = (enable_stderr != 0) ? CPLAT_TRACE_LEVEL_INFO : CPLAT_TRACE_LEVEL_NONE;
    (void)cplat_tracer_set_stderr_level(s_tracer, stderr_level);

    file_result =
        cplat_tracer_set_file_level(s_tracer, NULL, CPLAT_TRACE_LEVEL_VERBOSE, 0, 0, CPLAT_TRACE_FILE_SINK_SHARED);
    if (file_result != CPLAT_OK)
    {
        (void)fprintf(stderr, "ファイルへのトレースを設定できませんでした (結果コード: %d)。\n", file_result);
    }

    start_result = cplat_tracer_start(s_tracer);
    if (start_result != CPLAT_OK)
    {
        (void)fprintf(stderr, "トレースを開始できませんでした (結果コード: %d)。\n", start_result);

        if (cplat_tracer_get_state(s_tracer) != CPLAT_TRACER_STATE_STARTED)
        {
            tracer_close();
            return -1;
        }
    }

    return 0;
}

static int dispatch_elevated_command(const char *command, const cplat_service_definition *def)
{
    int elevated_exit_code = EXIT_FAILURE;
    int handled = 0;
    int ret;

    ret = cplat_elevated_process_run_piped(command, NULL, NULL, &elevated_exit_code, &handled);
    if (ret != CPLAT_OK)
    {
        (void)cplat_tracer_writef(s_tracer, CPLAT_TRACE_LEVEL_ERROR, NULL, "%s には管理者または root 権限が必要です。",
                                  command);
        return EXIT_FAILURE;
    }

    if (handled != 0)
    {
        return elevated_exit_code;
    }

    if (strcmp(command, "install") == 0)
    {
        return (cplat_service_install(def, NULL) == CPLAT_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    return (cplat_service_uninstall(def) == CPLAT_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/* Doxygen コメントは、宣言に記載 */

static int print_service_status(void)
{
    service_sample_status status;
    int rc = query_service_status(&status);

    switch (rc)
    {
    case CPLAT_OK:
        break;
    case CPLAT_ERR_NOT_FOUND:
        (void)fprintf(stderr, "サービスは動いていません。\n");
        return EXIT_FAILURE;
    case CPLAT_ERR_PERMISSION_DENIED:
        (void)fprintf(stderr, "サービスに接続できませんでした。"
                              "相手がサービスのユーザーではないか、接続が許可されていません。\n");
        return EXIT_FAILURE;
    case CPLAT_ERR_TIMEOUT:
        (void)fprintf(stderr, "サービスから応答がありません。\n");
        return EXIT_FAILURE;
    default:
        (void)fprintf(stderr, "サービスへの問い合わせに失敗しました (結果コード: %d)。\n", rc);
        return EXIT_FAILURE;
    }

    (void)printf("状態: 実行中\n");
    (void)printf("起動からの時間: %" PRId64 " 秒\n", status.elapsed_seconds);
    (void)printf("要求したユーザー: %s\n", status.user_name);

    if (fflush(stdout) != 0 || ferror(stdout) != 0)
    {
        (void)fprintf(stderr, "エラー: 状態を標準出力へ書き込めませんでした。\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

/* Doxygen コメントは、宣言に記載 */

static int query_service_status(service_sample_status *status_out)
{
    cplat_timespan timeout;
    size_t response_size = 0U;
    int handler_rc = CPLAT_OK;
    int rc;

    rc = cplat_timespan_from_seconds(STATUS_TIMEOUT_SECONDS, &timeout);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = cplat_ipc_call(&g_service_sample_status_endpoint, SERVICE_SAMPLE_METHOD_GET_STATUS, NULL, 0U, status_out,
                        sizeof(*status_out), &response_size, &handler_rc, timeout, NULL);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    if (handler_rc != CPLAT_OK)
    {
        return handler_rc;
    }

    /* 版の異なるサービスの応答を、文字列として読まない。 */
    if ((response_size != sizeof(*status_out)) ||
        (memchr(status_out->user_name, '\0', sizeof(status_out->user_name)) == NULL))
    {
        return CPLAT_ERR_CORRUPT_DATA;
    }

    return CPLAT_OK;
}
