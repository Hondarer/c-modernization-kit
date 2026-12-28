/**
 *******************************************************************************
 *  @file           main.c
 *  @brief          親プロセスとして、子プロセス 1〜3 を起動・監視し、第三者からの制御要求に応答します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/orchestrator.h>
#include <process_orchestration/orchestrator_protocol.h>

#include <cplat/argparser/argparser.h>
#include <cplat/base/platform.h>
#include <cplat/clock/deadline.h>
#include <cplat/clock/timespan.h>
#include <cplat/console/console.h>
#include <cplat/crt/path.h>
#include <cplat/crt/stdio.h>
#include <cplat/crt/stdlib.h>
#include <cplat/crt/string.h>
#include <cplat/ipc/ipc.h>
#include <cplat/runtime/process.h>
#include <cplat/runtime/shutdown.h>
#include <cplat/sync/sync.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define POS_PARENT_DEFAULT_STOP_TIMEOUT_MS 3000

static const cplat_timespan k_parent_child_start_timeout = {5, 0};
static const cplat_timespan k_parent_ping_interval = {0, 20000000};
static const cplat_timespan k_parent_monitor_interval = {0, 50000000};
static const cplat_timespan k_parent_child_ping_timeout = {0, 200000000};
static const cplat_timespan k_parent_child_terminate_wait = {3, 0};

typedef struct pos_managed_child
{
    cplat_process *proc;
    pos_child_status status;
    int pad; /* 明示的アラインメント */
} pos_managed_child;

typedef struct pos_parent_state
{
    pos_orch_config config;
    char *child_exe_path;
    char scope_arg[16];
    char instance_arg[128];
    char *base_dir_arg;
    pos_managed_child children[POS_ORCH_CHILD_COUNT];
    cplat_local_lock *lock;
    cplat_condvar *stop_cv;
    cplat_thread *monitor_thread;
    cplat_timespan child_stop_timeout;
    int stop_attempt_count;
    int stop_requested;
    int monitor_stopping;
    int pad;
} pos_parent_state;

/**
 *  @brief          親の実行ファイルと同じ場所にある子の実行ファイルのパスを求めます。
 *  @param[out]     path_out  パスの格納先。
 *  @param[in]      path_size @p path_out のサイズ [byte]。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int resolve_child_executable_path(char *path_out, size_t path_size);

/**
 *  @brief          終了要求を受け取り、親の終了をメイン スレッドへ通知します。
 *  @param[in]      event   終了要求のイベント。
 *  @param[in]      context 登録時に渡したプロセスの状態。
 */
static void on_shutdown_request(const cplat_shutdown_event *event, void *context);

/**
 *  @brief          「親の終了」の要求を処理し、全子を停止してから親の終了を通知します。
 *  @param[in]      method_id         呼び出されたメソッド ID。
 *  @param[in]      peer_user         要求を送ったユーザーの識別子。
 *  @param[in]      request_data      要求ペイロード。
 *  @param[in]      request_size      要求ペイロード長 [byte]。
 *  @param[out]     response_buffer   応答ペイロードの格納先。
 *  @param[in]      response_size     @p response_buffer の容量 [byte]。
 *  @param[out]     response_size_out 書き込んだ応答ペイロード長 [byte] の格納先。
 *  @param[in]      user_context      登録時に渡した状態。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int handle_parent_stop(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                              size_t request_size, void *response_buffer, size_t response_size,
                              size_t *response_size_out, void *user_context);

/**
 *  @brief          「子の起動」の要求を処理し、起動後の子の状態を返します。
 *  @param[in]      method_id         呼び出されたメソッド ID。
 *  @param[in]      peer_user         要求を送ったユーザーの識別子。
 *  @param[in]      request_data      要求ペイロード。
 *  @param[in]      request_size      要求ペイロード長 [byte]。
 *  @param[out]     response_buffer   応答ペイロードの格納先。
 *  @param[in]      response_size     @p response_buffer の容量 [byte]。
 *  @param[out]     response_size_out 書き込んだ応答ペイロード長 [byte] の格納先。
 *  @param[in]      user_context      登録時に渡した状態。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int handle_child_start(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                              size_t request_size, void *response_buffer, size_t response_size,
                              size_t *response_size_out, void *user_context);

/**
 *  @brief          「子の終了」の要求を処理し、停止後の子の状態を返します。
 *  @param[in]      method_id         呼び出されたメソッド ID。
 *  @param[in]      peer_user         要求を送ったユーザーの識別子。
 *  @param[in]      request_data      要求ペイロード。
 *  @param[in]      request_size      要求ペイロード長 [byte]。
 *  @param[out]     response_buffer   応答ペイロードの格納先。
 *  @param[in]      response_size     @p response_buffer の容量 [byte]。
 *  @param[out]     response_size_out 書き込んだ応答ペイロード長 [byte] の格納先。
 *  @param[in]      user_context      登録時に渡した状態。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int handle_child_stop(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                             size_t request_size, void *response_buffer, size_t response_size,
                             size_t *response_size_out, void *user_context);

/**
 *  @brief          「子の状態取得」の要求を処理し、子の状態を返します。
 *  @param[in]      method_id         呼び出されたメソッド ID。
 *  @param[in]      peer_user         要求を送ったユーザーの識別子。
 *  @param[in]      request_data      要求ペイロード。
 *  @param[in]      request_size      要求ペイロード長 [byte]。
 *  @param[out]     response_buffer   応答ペイロードの格納先。
 *  @param[in]      response_size     @p response_buffer の容量 [byte]。
 *  @param[out]     response_size_out 書き込んだ応答ペイロード長 [byte] の格納先。
 *  @param[in]      user_context      登録時に渡した状態。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int handle_child_status(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                               size_t request_size, void *response_buffer, size_t response_size,
                               size_t *response_size_out, void *user_context);

/**
 *  @brief          一定間隔で、親が要求していない子の終了を検知して記録します。
 *  @param[in]      arg スレッドの引数。
 */
static void monitor_thread_main(void *arg);

/**
 *  @brief          子プロセスを起動し、起動確認が取れたら稼働状態にします。起動中と停止中の子は CPLAT_ERR_BUSY で拒否します。
 *  @param[in,out]  state      親プロセスの状態。
 *  @param[in]      child_id   子 ID (1〜3)。
 *  @param[out]     status_out 子の状態の格納先。NULL 可。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int start_child(pos_parent_state *state, uint32_t child_id, pos_child_status *status_out);

/**
 *  @brief          子へ停止を要求し、停止要求と終了待ちを合わせた 1 つの期限で終了を待ちます。起動中と停止中の子は CPLAT_ERR_BUSY で拒否します。
 *  @param[in,out]  state      親プロセスの状態。
 *  @param[in]      child_id   子 ID (1〜3)。
 *  @param[out]     status_out 子の状態の格納先。NULL 可。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int stop_child(pos_parent_state *state, uint32_t child_id, pos_child_status *status_out);

/**
 *  @brief          全子を停止します。遷移中の子は、遷移が終わるまで再試行します。
 *  @param[in,out]  state 親プロセスの状態。
 */
static void stop_all_children(pos_parent_state *state);

/**
 *  @brief          終了した稼働中の子を回収し、終了コードに応じて EXITED または CRASHED と記録します (ロック保持中に呼びます)。
 *  @param[in,out]  state 親プロセスの状態。
 */
static void reap_exited_children_locked(pos_parent_state *state);

/**
 *  @brief          終了した子の終了の値を取得します。
 *  @param[in]      proc       対象のプロセス ハンドル。
 *  @param[out]     status_out 終了の値の格納先。取得できない場合は、終了の値がない状態にします。
 */
static void read_exit_status(cplat_process *proc, cplat_process_exit_status *status_out);

/**
 *  @brief          終了の値がない状態を設定します。
 *  @param[out]     status_out 終了の値の格納先。
 */
static void set_no_exit_status(cplat_process_exit_status *status_out);

/**
 *  @brief          起動した子が応答するまで待ち、応答した子の ID と PID を起動したプロセスと照合します。
 *  @param[in]      config   親・子の空間設定。
 *  @param[in]      child_id 子 ID (1〜3)。
 *  @param[in]      proc     起動したプロセス。
 *  @param[out]     pid_out  応答した子の PID の格納先。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int wait_for_child_ping(const pos_orch_config *config, uint32_t child_id, cplat_process *proc,
                               uint32_t *pid_out);
static int wait_process(cplat_process *proc, cplat_timespan timeout);

int main(int argc, char *argv[])
{
    int need_help = 0;
    const char *scope_str = "user";
    const char *instance_str = "default";
    const char *base_dir = NULL;
    int child_stop_timeout_ms = POS_PARENT_DEFAULT_STOP_TIMEOUT_MS;
    cplat_timespan server_stop_timeout = {CPLAT_IPC_DEFAULT_STOP_TIMEOUT_SECONDS, 0};
    pos_parent_state state;
    cplat_ipc_endpoint parent_ep;
    cplat_ipc_server *server = NULL;
    cplat_error detail;
    uint32_t i;
    cplat_timespan retry_window;
    int64_t retry_window_ns;
    int64_t retry_interval_ns;
    int rc;

    cplat_console_init();
    memset(&state, 0, sizeof(state));
    cplat_error_clear(&detail);

    if (cplat_argparser_init(argc, argv, "orchestrator-parent: 親プロセス (子 1-3 の起動・監視・制御)") != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "引数パーサーの初期化に失敗しました。\n");
        return 1;
    }

    (void)cplat_argparser_register_flag("-h", "--help", "ヘルプを表示します", &need_help);
    (void)cplat_argparser_register_option_string(NULL, "--scope", "SCOPE", "空間スコープ (user|custom)", 0U,
                                                 &scope_str);
    (void)cplat_argparser_register_option_string(NULL, "--instance", "NAME", "インスタンス名", 0U, &instance_str);
    (void)cplat_argparser_register_option_string(NULL, "--base-dir", "DIR", "CUSTOM スコープ時のベース ディレクトリ",
                                                 0U, &base_dir);
    (void)cplat_argparser_register_option_int_range(NULL, "--child-stop-timeout-ms", "MS",
                                                    "子のグレースフル停止待機時間 [ms]", 0U, &child_stop_timeout_ms, 1,
                                                    INT_MAX);

    if (cplat_argparser_get_register_error_count() > 0)
    {
        cplat_argparser_print_register_error_messages(stderr);
        return 1;
    }

    rc = cplat_argparser_parse();

    if (need_help != 0)
    {
        cplat_argparser_print_usage(stdout);
        return 0;
    }

    if (rc != CPLAT_OK)
    {
        cplat_argparser_print_error_messages(stderr);
        cplat_argparser_print_usage(stderr);
        return 2;
    }

    if (pos_orch_parse_scope(scope_str, &state.config.scope) != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "オプション値が不正です。\n");
        return 2;
    }

    if ((state.config.scope == CPLAT_IPC_SCOPE_CUSTOM) && ((base_dir == NULL) || (base_dir[0] == '\0')))
    {
        (void)cplat_fprintf(stderr, "--scope custom 指定時は --base-dir が必須です。\n");
        return 2;
    }

    state.config.namespace_name = "pos";
    state.config.instance_name = instance_str;
    state.config.custom_dir = base_dir;
    rc = cplat_timespan_from_milliseconds(child_stop_timeout_ms, &state.child_stop_timeout);
    if (rc != CPLAT_OK)
    {
        return 2;
    }

    rc = cplat_timespan_add(&k_parent_child_start_timeout, &state.child_stop_timeout, &retry_window);
    if ((rc != CPLAT_OK) || (cplat_timespan_to_nanoseconds(&retry_window, &retry_window_ns) != CPLAT_OK) ||
        (cplat_timespan_to_nanoseconds(&k_parent_ping_interval, &retry_interval_ns) != CPLAT_OK) ||
        (retry_interval_ns <= 0))
    {
        return 2;
    }

    state.stop_attempt_count = (int)(retry_window_ns / retry_interval_ns) + 1;

    /* 子プロセスへ渡す引数は、収まらない場合に切り詰めず、エラーにする。 */
    if ((cplat_strcpy(state.scope_arg, sizeof(state.scope_arg), scope_str) != CPLAT_OK) ||
        (cplat_strcpy(state.instance_arg, sizeof(state.instance_arg), instance_str) != CPLAT_OK))
    {
        (void)cplat_fprintf(stderr, "引数が長すぎます (--scope、--instance)。\n");
        return 2;
    }

    /* base_dir_arg と child_exe_path は長いパスを扱うためヒープに確保する。 */
    state.child_exe_path = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);
    if (state.child_exe_path == NULL)
    {
        (void)cplat_fprintf(stderr, "メモリの確保に失敗しました。\n");
        return 1;
    }

    state.child_exe_path[0] = '\0';

    if (base_dir != NULL)
    {
        size_t base_dir_len = strlen(base_dir);
        state.base_dir_arg = (char *)cplat_malloc(base_dir_len + 1U);
        if (state.base_dir_arg == NULL)
        {
            cplat_free(state.child_exe_path);
            (void)cplat_fprintf(stderr, "メモリの確保に失敗しました。\n");
            return 1;
        }

        memcpy(state.base_dir_arg, base_dir, base_dir_len + 1U);
    }

    for (i = 0U; i < POS_ORCH_CHILD_COUNT; ++i)
    {
        state.children[i].status.child_id = i + POS_ORCH_CHILD_ID_MIN;
        state.children[i].status.state = POS_CHILD_STATE_STOPPED;
        set_no_exit_status(&state.children[i].status.last_exit);
    }

    rc = resolve_child_executable_path(state.child_exe_path, PLATFORM_LONG_PATH_UTF8_SIZE);
    if (rc != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "orchestrator-child のパス解決に失敗しました (rc=%d)。\n", rc);
        cplat_free(state.base_dir_arg);
        cplat_free(state.child_exe_path);
        return 1;
    }

    if ((cplat_local_lock_create(&state.lock) != CPLAT_OK) || (cplat_condvar_create(&state.stop_cv) != CPLAT_OK))
    {
        (void)cplat_fprintf(stderr, "同期プリミティブの初期化に失敗しました。\n");
        cplat_free(state.base_dir_arg);
        cplat_free(state.child_exe_path);
        return 1;
    }

    rc = pos_orch_make_parent_endpoint(&state.config, &parent_ep);
    if (rc == CPLAT_OK)
    {
        rc = cplat_ipc_server_create(&parent_ep, NULL, &server, &detail);
    }

    if (rc != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "親 IPC サーバーの生成に失敗しました (rc=%d)。\n", rc);
        cplat_condvar_dispose(state.stop_cv);
        cplat_local_lock_dispose(state.lock);
        cplat_free(state.base_dir_arg);
        cplat_free(state.child_exe_path);
        return 1;
    }

    (void)cplat_ipc_server_register_handler(server, POS_ORCH_METHOD_PARENT_STOP, handle_parent_stop, &state);
    (void)cplat_ipc_server_register_handler(server, POS_ORCH_METHOD_CHILD_START, handle_child_start, &state);
    (void)cplat_ipc_server_register_handler(server, POS_ORCH_METHOD_CHILD_STOP, handle_child_stop, &state);
    (void)cplat_ipc_server_register_handler(server, POS_ORCH_METHOD_CHILD_STATUS, handle_child_status, &state);

    rc = cplat_ipc_server_start(server, &detail);
    if (rc != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "親 IPC サーバーの起動に失敗しました (rc=%d)。\n", rc);
        cplat_ipc_server_dispose(server);
        cplat_condvar_dispose(state.stop_cv);
        cplat_local_lock_dispose(state.lock);
        cplat_free(state.base_dir_arg);
        cplat_free(state.child_exe_path);
        return 1;
    }

    (void)cplat_shutdown_request_register(on_shutdown_request, &state);

    for (i = POS_ORCH_CHILD_ID_MIN; i <= POS_ORCH_CHILD_ID_MAX; ++i)
    {
        (void)start_child(&state, i, NULL);
    }

    (void)cplat_thread_create(&state.monitor_thread, monitor_thread_main, &state);

    cplat_local_lock_lock(state.lock, cplat_timespan_infinity());

    while (state.stop_requested == 0)
    {
        cplat_condvar_wait(state.stop_cv, state.lock, cplat_timespan_infinity());
    }

    state.monitor_stopping = 1;
    cplat_condvar_broadcast(state.stop_cv);
    cplat_local_lock_unlock(state.lock);

    if (state.monitor_thread != NULL)
    {
        cplat_thread_join(state.monitor_thread, cplat_timespan_infinity());
        state.monitor_thread = NULL;
    }

    stop_all_children(&state);

    /*
     * 停止が期限内に終わらない場合は、ログを残し、dispose を呼ばずにプロセスを終了する (意図的なリーク)。
     * 資源のリークより、終了処理が停止しないことを優先する。
     */
    if (cplat_ipc_server_stop(server, server_stop_timeout, NULL) == CPLAT_ERR_TIMEOUT)
    {
        (void)cplat_fprintf(stderr, "サーバーの停止が期限内に終わりませんでした。資源を解放せずに終了します。\n");
        return 1;
    }

    cplat_ipc_server_dispose(server);
    cplat_condvar_dispose(state.stop_cv);
    cplat_local_lock_dispose(state.lock);
    cplat_free(state.base_dir_arg);
    cplat_free(state.child_exe_path);

    return 0;
}

/* Doxygen コメントは、宣言に記載 */

static int resolve_child_executable_path(char *path_out, size_t path_size)
{
    char *self_path = NULL;
    char *dir_path = NULL;
    int rc;

    self_path = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);
    if (self_path == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    dir_path = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);
    if (dir_path == NULL)
    {
        cplat_free(self_path);
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    rc = cplat_process_get_executable_path(self_path, PLATFORM_LONG_PATH_UTF8_SIZE);
    if (rc != CPLAT_OK)
    {
        cplat_free(dir_path);
        cplat_free(self_path);
        return rc;
    }

    rc = cplat_path_dirname(dir_path, PLATFORM_LONG_PATH_UTF8_SIZE, NULL, self_path);
    if (rc != CPLAT_OK)
    {
        cplat_free(dir_path);
        cplat_free(self_path);
        return rc;
    }

#if defined(PLATFORM_WINDOWS)
    rc = cplat_path_join(path_out, path_size, NULL, dir_path, "orchestrator-child.exe");
#else
    rc = cplat_path_join(path_out, path_size, NULL, dir_path, "orchestrator-child");
#endif /* PLATFORM_ */

    cplat_free(dir_path);
    cplat_free(self_path);

    return rc;
}

/* Doxygen コメントは、宣言に記載 */

static void on_shutdown_request(const cplat_shutdown_event *event, void *context)
{
    pos_parent_state *state = (pos_parent_state *)context;
    (void)event;

    if (state != NULL)
    {
        cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
        state->stop_requested = 1;
        cplat_condvar_broadcast(state->stop_cv);
        cplat_local_lock_unlock(state->lock);
    }
}

/* Doxygen コメントは、宣言に記載 */

static int handle_parent_stop(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                              size_t request_size, void *response_buffer, size_t response_size,
                              size_t *response_size_out, void *user_context)
{
    pos_parent_state *state = (pos_parent_state *)user_context;

    (void)method_id;
    (void)peer_user;
    (void)request_data;
    (void)request_size;
    (void)response_buffer;
    (void)response_size;
    *response_size_out = 0U;

    stop_all_children(state);

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
    state->stop_requested = 1;
    cplat_condvar_broadcast(state->stop_cv);
    cplat_local_lock_unlock(state->lock);

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int handle_child_start(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                              size_t request_size, void *response_buffer, size_t response_size,
                              size_t *response_size_out, void *user_context)
{
    pos_parent_state *state = (pos_parent_state *)user_context;
    pos_child_status status;
    uint32_t child_id;
    int rc;

    (void)method_id;
    (void)peer_user;
    *response_size_out = 0U;

    if ((request_data == NULL) || (request_size != POS_ORCH_CHILD_ID_PAYLOAD_SIZE))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (response_size < POS_ORCH_STATUS_PAYLOAD_SIZE)
    {
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    child_id = pos_orch_decode_u32((const uint8_t *)request_data);
    rc = start_child(state, child_id, &status);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    pos_orch_encode_status(&status, (uint8_t *)response_buffer);
    *response_size_out = POS_ORCH_STATUS_PAYLOAD_SIZE;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int handle_child_stop(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                             size_t request_size, void *response_buffer, size_t response_size,
                             size_t *response_size_out, void *user_context)
{
    pos_parent_state *state = (pos_parent_state *)user_context;
    pos_child_status status;
    uint32_t child_id;
    int rc;

    (void)method_id;
    (void)peer_user;
    *response_size_out = 0U;

    if ((request_data == NULL) || (request_size != POS_ORCH_CHILD_ID_PAYLOAD_SIZE))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (response_size < POS_ORCH_STATUS_PAYLOAD_SIZE)
    {
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    child_id = pos_orch_decode_u32((const uint8_t *)request_data);
    rc = stop_child(state, child_id, &status);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    pos_orch_encode_status(&status, (uint8_t *)response_buffer);
    *response_size_out = POS_ORCH_STATUS_PAYLOAD_SIZE;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int handle_child_status(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                               size_t request_size, void *response_buffer, size_t response_size,
                               size_t *response_size_out, void *user_context)
{
    pos_parent_state *state = (pos_parent_state *)user_context;
    pos_child_status status;
    uint32_t child_id;

    (void)method_id;
    (void)peer_user;
    *response_size_out = 0U;

    if ((request_data == NULL) || (request_size != POS_ORCH_CHILD_ID_PAYLOAD_SIZE))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (response_size < POS_ORCH_STATUS_PAYLOAD_SIZE)
    {
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    child_id = pos_orch_decode_u32((const uint8_t *)request_data);
    if ((child_id < POS_ORCH_CHILD_ID_MIN) || (child_id > POS_ORCH_CHILD_ID_MAX))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
    reap_exited_children_locked(state);
    status = state->children[child_id - POS_ORCH_CHILD_ID_MIN].status;
    cplat_local_lock_unlock(state->lock);

    pos_orch_encode_status(&status, (uint8_t *)response_buffer);
    *response_size_out = POS_ORCH_STATUS_PAYLOAD_SIZE;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static void monitor_thread_main(void *arg)
{
    pos_parent_state *state = (pos_parent_state *)arg;

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());

    while (state->monitor_stopping == 0)
    {
        reap_exited_children_locked(state);
        (void)cplat_condvar_wait(state->stop_cv, state->lock, k_parent_monitor_interval);
    }

    cplat_local_lock_unlock(state->lock);
}

/* Doxygen コメントは、宣言に記載 */

static int start_child(pos_parent_state *state, uint32_t child_id, pos_child_status *status_out)
{
    pos_managed_child *slot;
    cplat_process_options proc_opts;
    cplat_process *proc = NULL;
    char child_id_arg[16];
    char *argv_buf[16];
    size_t argc_idx = 0U;
    uint32_t child_pid = 0U;
    int rc;

    if ((child_id < POS_ORCH_CHILD_ID_MIN) || (child_id > POS_ORCH_CHILD_ID_MAX))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
    reap_exited_children_locked(state);
    slot = &state->children[child_id - POS_ORCH_CHILD_ID_MIN];
    if ((slot->status.state == POS_CHILD_STATE_RUNNING) || (slot->status.state == POS_CHILD_STATE_STARTING) ||
        (slot->status.state == POS_CHILD_STATE_STOPPING))
    {
        cplat_local_lock_unlock(state->lock);
        return CPLAT_ERR_BUSY;
    }

    slot->status.state = POS_CHILD_STATE_STARTING;
    slot->status.pid = 0U;
    slot->status.start_count++;
    cplat_local_lock_unlock(state->lock);

    {
        char opt_child_id[] = "--child-id";
        char opt_scope[] = "--scope";
        char opt_instance[] = "--instance";
        char opt_base_dir[] = "--base-dir";

        (void)snprintf(child_id_arg, sizeof(child_id_arg), "%u", (unsigned int)child_id);
        argv_buf[argc_idx++] = state->child_exe_path;
        argv_buf[argc_idx++] = opt_child_id;
        argv_buf[argc_idx++] = child_id_arg;
        argv_buf[argc_idx++] = opt_scope;
        argv_buf[argc_idx++] = state->scope_arg;
        argv_buf[argc_idx++] = opt_instance;
        argv_buf[argc_idx++] = state->instance_arg;

        if ((state->base_dir_arg != NULL) && (state->base_dir_arg[0] != '\0'))
        {
            argv_buf[argc_idx++] = opt_base_dir;
            argv_buf[argc_idx++] = state->base_dir_arg;
        }

        argv_buf[argc_idx] = NULL;

        memset(&proc_opts, 0, sizeof(proc_opts));
        proc_opts.argv = argv_buf;
        proc_opts.stdin_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
        proc_opts.stdout_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
        proc_opts.stderr_spec.mode = CPLAT_PROCESS_STDIO_INHERIT;

        rc = cplat_process_start(&proc_opts, &proc, NULL, NULL);
    }

    if (rc != CPLAT_OK)
    {
        cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
        slot->status.state = POS_CHILD_STATE_CRASHED;
        slot->status.pid = 0U;

        /* 前回の値を今回の値と誤らせないため、直近の終了の値がない状態に戻す。 */
        set_no_exit_status(&slot->status.last_exit);

        if (status_out != NULL)
        {
            *status_out = slot->status;
        }

        cplat_local_lock_unlock(state->lock);
        return rc;
    }

    rc = wait_for_child_ping(&state->config, child_id, proc, &child_pid);
    if (rc != CPLAT_OK)
    {
        cplat_process_exit_status exit_status;

        if (wait_process(proc, cplat_timespan_zero()) != CPLAT_OK)
        {
            (void)cplat_process_terminate(proc);
            (void)wait_process(proc, k_parent_child_terminate_wait);
        }

        read_exit_status(proc, &exit_status);
        cplat_process_dispose(proc);

        cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
        slot->status.state = POS_CHILD_STATE_CRASHED;
        slot->status.pid = 0U;
        slot->status.last_exit = exit_status;

        if (status_out != NULL)
        {
            *status_out = slot->status;
        }

        cplat_local_lock_unlock(state->lock);
        return rc;
    }

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
    slot->proc = proc;
    slot->status.state = POS_CHILD_STATE_RUNNING;
    slot->status.pid = child_pid;

    if (status_out != NULL)
    {
        *status_out = slot->status;
    }

    cplat_local_lock_unlock(state->lock);

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int stop_child(pos_parent_state *state, uint32_t child_id, pos_child_status *status_out)
{
    pos_managed_child *slot;
    cplat_process *proc = NULL;
    cplat_ipc_endpoint child_ep;
    cplat_deadline deadline;
    cplat_process_exit_status exit_status;
    int wait_rc;

    if ((child_id < POS_ORCH_CHILD_ID_MIN) || (child_id > POS_ORCH_CHILD_ID_MAX))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
    reap_exited_children_locked(state);
    slot = &state->children[child_id - POS_ORCH_CHILD_ID_MIN];

    /* 起動中は slot->proc がなく、停止済みとみなすと稼働する子を見失う。遷移中の子への操作は拒否する。 */
    if ((slot->status.state == POS_CHILD_STATE_STARTING) || (slot->status.state == POS_CHILD_STATE_STOPPING))
    {
        cplat_local_lock_unlock(state->lock);
        return CPLAT_ERR_BUSY;
    }

    if (slot->proc == NULL)
    {
        slot->status.state = POS_CHILD_STATE_STOPPED;
        slot->status.pid = 0U;

        if (status_out != NULL)
        {
            *status_out = slot->status;
        }

        cplat_local_lock_unlock(state->lock);
        return CPLAT_OK;
    }

    slot->status.state = POS_CHILD_STATE_STOPPING;
    proc = slot->proc;
    slot->proc = NULL;
    cplat_local_lock_unlock(state->lock);

    /* 停止要求の送信と終了待ちを合わせて、1 つの期限 (child_stop_timeout) に収める。 */
    wait_rc = cplat_deadline_from_timespan(&state->child_stop_timeout, &deadline);

    if ((wait_rc == CPLAT_OK) && (pos_orch_make_child_endpoint(&state->config, child_id, &child_ep) == CPLAT_OK))
    {
        size_t resp_len = 0U;
        (void)cplat_ipc_call(&child_ep, POS_ORCH_METHOD_CHILD_SELF_STOP, NULL, 0U, NULL, 0U, &resp_len, NULL,
                             state->child_stop_timeout, NULL);
    }

    if (wait_rc == CPLAT_OK)
    {
        cplat_timespan remaining;
        wait_rc = cplat_deadline_remaining(&deadline, &remaining);
        if (wait_rc == CPLAT_OK)
        {
            wait_rc = wait_process(proc, remaining);
        }
    }

    if (wait_rc != CPLAT_OK)
    {
        (void)cplat_process_terminate(proc);
        (void)wait_process(proc, k_parent_child_terminate_wait);
    }

    read_exit_status(proc, &exit_status);
    cplat_process_dispose(proc);

    cplat_local_lock_lock(state->lock, cplat_timespan_infinity());
    slot->status.state = POS_CHILD_STATE_STOPPED;
    slot->status.pid = 0U;
    slot->status.last_exit = exit_status;

    if (status_out != NULL)
    {
        *status_out = slot->status;
    }

    cplat_local_lock_unlock(state->lock);

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static void stop_all_children(pos_parent_state *state)
{
    uint32_t id;
    int max_attempts = state->stop_attempt_count;

    for (id = POS_ORCH_CHILD_ID_MIN; id <= POS_ORCH_CHILD_ID_MAX; ++id)
    {
        int attempt;

        /* 起動中または停止中の子は CPLAT_ERR_BUSY になるため、遷移が終わるまで再試行する。 */
        for (attempt = 0; attempt < max_attempts; ++attempt)
        {
            if (stop_child(state, id, NULL) != CPLAT_ERR_BUSY)
            {
                break;
            }

            cplat_sleep(k_parent_ping_interval);
        }
    }
}

/* Doxygen コメントは、宣言に記載 */

static void reap_exited_children_locked(pos_parent_state *state)
{
    uint32_t i;

    for (i = 0U; i < POS_ORCH_CHILD_COUNT; ++i)
    {
        pos_managed_child *slot = &state->children[i];
        if ((slot->proc != NULL) && (slot->status.state == POS_CHILD_STATE_RUNNING))
        {
            if (wait_process(slot->proc, cplat_timespan_zero()) == CPLAT_OK)
            {
                read_exit_status(slot->proc, &slot->status.last_exit);
                cplat_process_dispose(slot->proc);
                slot->proc = NULL;
                slot->status.pid = 0U;

                /*
                 * 親が要求していない終了では自動再起動しない。終了コード 0 は EXITED、それ以外は CRASHED。
                 * 異常終了と、終了の値を取得できなかった場合の終了コードは、0 にならない。
                 */
                slot->status.state =
                    (slot->status.last_exit.exit_code == 0) ? POS_CHILD_STATE_EXITED : POS_CHILD_STATE_CRASHED;
            }
        }
    }
}

/* Doxygen コメントは、宣言に記載 */

static void read_exit_status(cplat_process *proc, cplat_process_exit_status *status_out)
{
    set_no_exit_status(status_out);

    /* 取得に失敗した場合は出力が変わらず、終了の値がない状態のまま残るため、戻り値は明示的に破棄する。 */
    (void)cplat_process_get_exit_status(proc, status_out);
}

/* Doxygen コメントは、宣言に記載 */

static void set_no_exit_status(cplat_process_exit_status *status_out)
{
    status_out->kind = CPLAT_PROCESS_EXIT_KIND_NONE;
    status_out->exit_code = EXIT_FAILURE;
    status_out->abnormal_code = 0U;
}

/* Doxygen コメントは、宣言に記載 */

static int wait_for_child_ping(const pos_orch_config *config, uint32_t child_id, cplat_process *proc, uint32_t *pid_out)
{
    cplat_ipc_endpoint child_ep;
    cplat_deadline deadline;
    uint32_t expected_pid = 0U;
    int rc;

    rc = cplat_deadline_from_timespan(&k_parent_child_start_timeout, &deadline);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = pos_orch_make_child_endpoint(config, child_id, &child_ep);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    /* 起動したプロセスの PID と照合し、別のプロセスの応答を起動の確認として扱わない。 */
    rc = cplat_process_get_child_pid(proc, &expected_pid);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    for (;;)
    {
        uint8_t resp[POS_ORCH_IDENTITY_PAYLOAD_SIZE];
        size_t resp_len = 0U;
        int status = CPLAT_OK;
        uint32_t resp_id = 0U;
        uint32_t resp_pid = 0U;

        if (wait_process(proc, cplat_timespan_zero()) == CPLAT_OK)
        {
            return CPLAT_ERR_EOF;
        }

        rc = cplat_ipc_call(&child_ep, POS_ORCH_METHOD_CHILD_PING, NULL, 0U, resp, sizeof(resp), &resp_len, &status,
                            k_parent_child_ping_timeout, NULL);
        if ((rc == CPLAT_OK) && (status == CPLAT_OK))
        {
            if ((pos_orch_decode_identity(resp, resp_len, &resp_id, &resp_pid) == CPLAT_OK) && (resp_id == child_id) &&
                (resp_pid == expected_pid))
            {
                *pid_out = resp_pid;
                return CPLAT_OK;
            }
        }

        {
            cplat_timespan remaining;

            if ((cplat_deadline_remaining(&deadline, &remaining) != CPLAT_OK) || cplat_timespan_is_zero(remaining))
            {
                return CPLAT_ERR_TIMEOUT;
            }
        }

        (void)wait_process(proc, k_parent_ping_interval);
    }
}

static int wait_process(cplat_process *proc, cplat_timespan timeout)
{
    return cplat_process_wait(proc, timeout);
}
