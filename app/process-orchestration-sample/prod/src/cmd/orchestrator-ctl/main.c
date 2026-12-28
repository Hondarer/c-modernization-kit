/**
 *******************************************************************************
 *  @file           main.c
 *  @brief          第三者プロセスとして、親プロセスと子プロセスへ制御要求とエコー バックを送るコマンドです。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/orchestrator.h>

#include <cplat/argparser/argparser.h>
#include <cplat/base/platform.h>
#include <cplat/clock/timespan.h>
#include <cplat/console/console.h>
#include <cplat/crt/stdio.h>
#include <cplat/crt/stdlib.h>
#include <cplat/ipc/ipc.h>
#include <cplat/runtime/process.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define POS_CTL_DEFAULT_TIMEOUT_MS 5000
#define POS_CTL_ECHO_SIZE          65536U

/** 異常終了の値の書式。Linux はシグナル番号、Windows はエラー番号のため、資料と照合しやすい基数で表示する。 */
#if defined(PLATFORM_WINDOWS)
    #define POS_CTL_ABNORMAL_CODE_FORMAT "0x%08X"
#else /* !PLATFORM_WINDOWS */
    #define POS_CTL_ABNORMAL_CODE_FORMAT "%u"
#endif /* PLATFORM_WINDOWS */

/**
 *  @brief          子 ID の文字列を検証し、1〜3 の整数へ変換します。
 *  @param[in]      value        書き込む値。
 *  @param[out]     child_id_out 変換した子 ID の格納先。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int parse_child_id_str(const char *value, uint32_t *child_id_out);

/**
 *  @brief          子の状態を 1 行のキー値形式で標準出力へ出力します。
 *  @param[in]      status 出力する子の状態。
 */
static void print_child_status(const pos_child_status *status);

/**
 *  @brief          終わり方の種別の、表示に使う名前を返します。
 *  @param[in]      kind 終わり方の種別。
 *  @return         `"none"`、`"exited"`、`"abnormal"` のいずれかを返します。
 */
static const char *exit_kind_name(cplat_process_exit_kind kind);

/**
 *  @brief          子へ直接エコー バックを送り、結果を出力します (単発接続または持続接続)。
 *  @param[in]      config           親・子の空間設定。
 *  @param[in]      child_id         子 ID (1〜3)。
 *  @param[in]      message          送る文字列 (UTF-8)。
 *  @param[in]      persistent_count 持続接続で送る回数。0 なら単発接続。
 *  @param[in]      timeout          待機時間。
 *  @return         成功した場合は 0、失敗した場合は 1 (コマンドの終了コード) を返します。
 */
static int run_child_echo(const pos_orch_config *config, uint32_t child_id, const char *message, int persistent_count,
                          cplat_timespan timeout);

int main(int argc, char *argv[])
{
    int need_help = 0;
    const char *scope_str = "user";
    const char *instance_str = "default";
    const char *base_dir = NULL;
    int timeout_ms = POS_CTL_DEFAULT_TIMEOUT_MS;
    cplat_timespan timeout;
    int persistent_count = 0;
    const char *command = NULL;
    const char *arg1 = NULL;
    const char *arg2 = NULL;
    pos_orch_config config;
    cplat_error detail;
    int rc;

    cplat_console_init();
    memset(&config, 0, sizeof(config));
    cplat_error_clear(&detail);

    if (cplat_argparser_init(
            argc, argv,
            "orchestrator-ctl: 親・子プロセス制御 CLI (parent-stop|child-start|child-stop|child-status|child-echo)") !=
        CPLAT_OK)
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
    (void)cplat_argparser_register_option_int_range(NULL, "--timeout-ms", "MS", "タイムアウト [ms]", 0U, &timeout_ms, 0,
                                                    INT_MAX);
    (void)cplat_argparser_register_option_int_range(NULL, "--persistent-count", "N",
                                                    "child-echo で持続接続を再利用する回数 (0 は単発接続)", 0U,
                                                    &persistent_count, 0, INT_MAX);
    (void)cplat_argparser_register_positional_string(
        "command", "サブコマンド (parent-stop|child-start|child-stop|child-status|child-echo)",
        CPLAT_ARGPARSER_REQUIRED, &command);
    (void)cplat_argparser_register_positional_string("child_id", "対象の子 ID (1-3)", 0U, &arg1);
    (void)cplat_argparser_register_positional_string("message", "child-echo で送信する文字列", 0U, &arg2);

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

    if (pos_orch_parse_scope(scope_str, &config.scope) != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "オプション値が不正です。\n");
        return 2;
    }

    rc = cplat_timespan_from_milliseconds(timeout_ms, &timeout);
    if (rc != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "タイムアウト値が範囲外です。\n");
        return 2;
    }

    if ((config.scope == CPLAT_IPC_SCOPE_CUSTOM) && ((base_dir == NULL) || (base_dir[0] == '\0')))
    {
        (void)cplat_fprintf(stderr, "--scope custom 指定時は --base-dir が必須です。\n");
        return 2;
    }

    config.namespace_name = "pos";
    config.instance_name = instance_str;
    config.custom_dir = base_dir;

    if (strcmp(command, "parent-stop") == 0)
    {
        rc = pos_orch_parent_stop(&config, timeout, &detail);
        if (rc != CPLAT_OK)
        {
            (void)cplat_fprintf(stderr, "parent-stop に失敗しました (rc=%d)。\n", rc);
            return 1;
        }

        printf("parent-stop: OK\n");
        return 0;
    }

    if ((strcmp(command, "child-start") == 0) || (strcmp(command, "child-stop") == 0) ||
        (strcmp(command, "child-status") == 0))
    {
        uint32_t child_id = 0U;
        pos_child_status status;
        memset(&status, 0, sizeof(status));

        if (parse_child_id_str(arg1, &child_id) != CPLAT_OK)
        {
            (void)cplat_fprintf(stderr, "子 ID (1-3) を指定してください。\n");
            return 2;
        }

        if (strcmp(command, "child-start") == 0)
        {
            rc = pos_orch_child_start(&config, child_id, &status, timeout, &detail);
        }
        else if (strcmp(command, "child-stop") == 0)
        {
            rc = pos_orch_child_stop(&config, child_id, &status, timeout, &detail);
        }
        else
        {
            rc = pos_orch_child_status(&config, child_id, &status, timeout, &detail);
        }

        if (rc != CPLAT_OK)
        {
            (void)cplat_fprintf(stderr, "%s に失敗しました (rc=%d)。\n", command, rc);
            return 1;
        }

        print_child_status(&status);
        return 0;
    }

    if (strcmp(command, "child-echo") == 0)
    {
        uint32_t child_id = 0U;
        if ((parse_child_id_str(arg1, &child_id) != CPLAT_OK) || (arg2 == NULL))
        {
            (void)cplat_fprintf(stderr, "child-echo には子 ID (1-3) とメッセージを指定してください。\n");
            return 2;
        }

        return run_child_echo(&config, child_id, arg2, persistent_count, timeout);
    }

    (void)cplat_fprintf(stderr, "未知のサブコマンドです: %s\n", command);

    return 2;
}

/* Doxygen コメントは、宣言に記載 */

static int parse_child_id_str(const char *value, uint32_t *child_id_out)
{
    if (value == NULL)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    /* 負の数、数値の後に文字が続く入力、範囲の外の値は、どれも不正な引数として通知する。 */
    if (cplat_parse_uint32_range(child_id_out, value, 10, POS_ORCH_CHILD_ID_MIN, POS_ORCH_CHILD_ID_MAX) != CPLAT_OK)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static void print_child_status(const pos_child_status *status)
{
    printf("child_id=%u state=%s pid=%u start_count=%u last_exit=%s last_exit_code=%d "
           "last_abnormal_code=" POS_CTL_ABNORMAL_CODE_FORMAT "\n",
           (unsigned int)status->child_id, pos_orch_child_state_name(status->state), (unsigned int)status->pid,
           (unsigned int)status->start_count, exit_kind_name(status->last_exit.kind), status->last_exit.exit_code,
           (unsigned int)status->last_exit.abnormal_code);
}

/* Doxygen コメントは、宣言に記載 */

static const char *exit_kind_name(cplat_process_exit_kind kind)
{
    switch (kind)
    {
    case CPLAT_PROCESS_EXIT_KIND_EXITED:
        return "exited";
    case CPLAT_PROCESS_EXIT_KIND_ABNORMAL:
        return "abnormal";
    case CPLAT_PROCESS_EXIT_KIND_NONE:
    default:
        return "none";
    }
}

/* Doxygen コメントは、宣言に記載 */

static int run_child_echo(const pos_orch_config *config, uint32_t child_id, const char *message, int persistent_count,
                          cplat_timespan timeout)
{
    char *echo_buf = (char *)malloc(POS_CTL_ECHO_SIZE);
    pos_child_echo_result res;
    cplat_error detail;
    int rc = CPLAT_OK;

    if (echo_buf == NULL)
    {
        (void)cplat_fprintf(stderr, "メモリ確保に失敗しました。\n");
        return 1;
    }

    memset(&res, 0, sizeof(res));
    cplat_error_clear(&detail);

    if (persistent_count <= 0)
    {
        rc = pos_orch_child_echo(config, child_id, message, echo_buf, POS_CTL_ECHO_SIZE, &res, timeout, &detail);
        if (rc == CPLAT_OK)
        {
            printf("child_id=%u child_pid=%u message=%s\n", (unsigned int)res.child_id, (unsigned int)res.child_pid,
                   echo_buf);
        }
    }
    else
    {
        cplat_ipc_endpoint child_ep;
        cplat_ipc_client *client = NULL;
        int i;

        rc = pos_orch_make_child_endpoint(config, child_id, &child_ep);
        if (rc == CPLAT_OK)
        {
            rc = cplat_ipc_client_open(&child_ep, timeout, &client, &detail);
        }

        if (rc == CPLAT_OK)
        {
            for (i = 0; i < persistent_count; ++i)
            {
                rc = pos_orch_child_echo_with_client(client, message, echo_buf, POS_CTL_ECHO_SIZE, &res, timeout,
                                                     &detail);
                if (rc != CPLAT_OK)
                {
                    break;
                }
            }

            cplat_ipc_client_close(client);
        }

        if (rc == CPLAT_OK)
        {
            printf("child_id=%u child_pid=%u count=%d message=%s\n", (unsigned int)res.child_id,
                   (unsigned int)res.child_pid, persistent_count, echo_buf);
        }
    }

    free(echo_buf);

    if (rc != CPLAT_OK)
    {
        (void)cplat_fprintf(stderr, "child-echo に失敗しました (rc=%d)。\n", rc);
        return 1;
    }

    return 0;
}
