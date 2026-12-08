/**
 *******************************************************************************
 *  @file           orchestrator_client.c
 *  @brief          親プロセスと子プロセスを制御する C API のクライアント側を実装します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/orchestrator.h>
#include <process_orchestration/orchestrator_protocol.h>

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define POS_ORCH_STACK_ECHO_BUF_SIZE 4096U

/**
 *  @brief          親へ子 ID を指定した操作を要求し、応答の子の状態を復号します。
 *  @param[in]      config     親・子の空間設定。
 *  @param[in]      method_id  メソッド ID。
 *  @param[in]      child_id   子 ID (1〜3)。
 *  @param[out]     status_out 子の状態の格納先。NULL 可。
 *  @param[in]      timeout    待機時間。
 *  @param[out]     detail_out 詳細エラーの格納先。NULL 可。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int call_parent_child_op(const pos_orch_config *config, uint32_t method_id, uint32_t child_id,
                                pos_child_status *status_out, cplat_timespan timeout, cplat_error *detail_out);

/**
 *  @brief          エコー バックの応答から、子の ID、PID、文字列を取り出します。
 *  @param[in]      raw_resp         応答のペイロード。
 *  @param[in]      raw_len          応答の長さ [byte]。
 *  @param[out]     echo_buffer      返却文字列の格納先。NULL 可。
 *  @param[in]      echo_buffer_size @p echo_buffer のサイズ [byte]。
 *  @param[out]     result_out       応答のメタ情報の格納先。NULL 可。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int parse_echo_response(const uint8_t *raw_resp, size_t raw_len, char *echo_buffer, size_t echo_buffer_size,
                               pos_child_echo_result *result_out);

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_make_parent_endpoint(const pos_orch_config *config, cplat_ipc_endpoint *endpoint_out)
{
    if ((config == NULL) || (endpoint_out == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    memset(endpoint_out, 0, sizeof(*endpoint_out));
    endpoint_out->scope = config->scope;
    endpoint_out->backend = config->backend;
    endpoint_out->namespace_name = config->namespace_name;
    endpoint_out->instance_name = config->instance_name;
    endpoint_out->target_name = "parent";
    endpoint_out->custom_dir = config->custom_dir;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_make_child_endpoint(const pos_orch_config *config, uint32_t child_id,
                                         cplat_ipc_endpoint *endpoint_out)
{
    static const char *const k_child_names[POS_ORCH_CHILD_COUNT] = {"child-1", "child-2", "child-3"};

    if ((config == NULL) || (endpoint_out == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if ((child_id < POS_ORCH_CHILD_ID_MIN) || (child_id > POS_ORCH_CHILD_ID_MAX))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    memset(endpoint_out, 0, sizeof(*endpoint_out));
    endpoint_out->scope = config->scope;
    endpoint_out->backend = config->backend;
    endpoint_out->namespace_name = config->namespace_name;
    endpoint_out->instance_name = config->instance_name;
    endpoint_out->target_name = k_child_names[child_id - POS_ORCH_CHILD_ID_MIN];
    endpoint_out->custom_dir = config->custom_dir;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_parent_stop(const pos_orch_config *config, cplat_timespan timeout, cplat_error *detail_out)
{
    cplat_ipc_endpoint ep;
    size_t resp_size = 0U;
    int status = CPLAT_OK;
    int rc;

    cplat_error_clear(detail_out);
    rc = pos_orch_make_parent_endpoint(config, &ep);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = cplat_ipc_call(&ep, POS_ORCH_METHOD_PARENT_STOP, NULL, 0U, NULL, 0U, &resp_size, &status, timeout, detail_out);

    return (rc != CPLAT_OK) ? rc : status;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_child_start(const pos_orch_config *config, uint32_t child_id, pos_child_status *status_out,
                                 cplat_timespan timeout, cplat_error *detail_out)
{
    return call_parent_child_op(config, POS_ORCH_METHOD_CHILD_START, child_id, status_out, timeout, detail_out);
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_child_stop(const pos_orch_config *config, uint32_t child_id, pos_child_status *status_out,
                                cplat_timespan timeout, cplat_error *detail_out)
{
    return call_parent_child_op(config, POS_ORCH_METHOD_CHILD_STOP, child_id, status_out, timeout, detail_out);
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_child_status(const pos_orch_config *config, uint32_t child_id, pos_child_status *status_out,
                                  cplat_timespan timeout, cplat_error *detail_out)
{
    if (status_out == NULL)
    {
        cplat_error_clear(detail_out);
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    return call_parent_child_op(config, POS_ORCH_METHOD_CHILD_STATUS, child_id, status_out, timeout, detail_out);
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_child_echo(const pos_orch_config *config, uint32_t child_id, const char *message,
                                char *echo_buffer, size_t echo_buffer_size, pos_child_echo_result *result_out,
                                cplat_timespan timeout, cplat_error *detail_out)
{
    cplat_ipc_endpoint ep;
    cplat_ipc_client *client = NULL;
    int rc;

    cplat_error_clear(detail_out);
    rc = pos_orch_make_child_endpoint(config, child_id, &ep);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = cplat_ipc_client_open(&ep, timeout, &client, detail_out);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = pos_orch_child_echo_with_client(client, message, echo_buffer, echo_buffer_size, result_out, timeout,
                                         detail_out);
    cplat_ipc_client_close(client);

    return rc;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_child_echo_with_client(cplat_ipc_client *client, const char *message, char *echo_buffer,
                                            size_t echo_buffer_size, pos_child_echo_result *result_out,
                                            cplat_timespan timeout, cplat_error *detail_out)
{
    size_t msg_len;
    size_t need_raw_cap;
    uint8_t stack_buf[POS_ORCH_STACK_ECHO_BUF_SIZE + POS_ORCH_IDENTITY_PAYLOAD_SIZE];
    uint8_t *heap_buf = NULL;
    uint8_t *recv_buf = stack_buf;
    size_t recv_len = 0U;
    int status = CPLAT_OK;
    int rc;

    cplat_error_clear(detail_out);

    if (result_out != NULL)
    {
        memset(result_out, 0, sizeof(*result_out));
    }

    if ((client == NULL) || (message == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if ((echo_buffer_size > 0U) && (echo_buffer == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    msg_len = strlen(message);
    if (msg_len > (CPLAT_IPC_DEFAULT_MAX_PAYLOAD_SIZE - POS_ORCH_IDENTITY_PAYLOAD_SIZE))
    {
        return CPLAT_ERR_LIMIT_EXCEEDED;
    }

    need_raw_cap = msg_len + POS_ORCH_IDENTITY_PAYLOAD_SIZE;

    if (need_raw_cap > sizeof(stack_buf))
    {
        heap_buf = (uint8_t *)malloc(need_raw_cap);
        if (heap_buf == NULL)
        {
            return CPLAT_ERR_OUT_OF_MEMORY;
        }

        recv_buf = heap_buf;
    }

    rc = cplat_ipc_client_call(client, POS_ORCH_METHOD_CHILD_ECHO, (msg_len > 0U) ? message : NULL, msg_len, recv_buf,
                               need_raw_cap, &recv_len, &status, timeout, detail_out);
    if ((rc == CPLAT_OK) && (status != CPLAT_OK))
    {
        rc = status;
    }

    if (rc == CPLAT_OK)
    {
        rc = parse_echo_response(recv_buf, recv_len, echo_buffer, echo_buffer_size, result_out);
    }

    free(heap_buf);

    return rc;
}

/* Doxygen コメントは、宣言に記載 */

const char *POS_API pos_orch_child_state_name(pos_child_state state)
{
    switch (state)
    {
    case POS_CHILD_STATE_STOPPED:
        return "STOPPED";
    case POS_CHILD_STATE_STARTING:
        return "STARTING";
    case POS_CHILD_STATE_RUNNING:
        return "RUNNING";
    case POS_CHILD_STATE_STOPPING:
        return "STOPPING";
    case POS_CHILD_STATE_CRASHED:
        return "CRASHED";
    case POS_CHILD_STATE_EXITED:
        return "EXITED";
    default:
        return "UNKNOWN";
    }
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_parse_scope(const char *value, cplat_ipc_scope *scope_out)
{
    if ((value == NULL) || (scope_out == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (strcmp(value, "user") == 0)
    {
        *scope_out = CPLAT_IPC_SCOPE_USER;
        return CPLAT_OK;
    }

    if (strcmp(value, "custom") == 0)
    {
        *scope_out = CPLAT_IPC_SCOPE_CUSTOM;
        return CPLAT_OK;
    }

    return CPLAT_ERR_INVALID_ARGUMENT;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_orch_parse_backend(const char *value, cplat_ipc_backend *backend_out)
{
    if ((value == NULL) || (backend_out == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (strcmp(value, "default") == 0)
    {
        *backend_out = CPLAT_IPC_BACKEND_DEFAULT;
        return CPLAT_OK;
    }

    if (strcmp(value, "af_unix") == 0)
    {
        *backend_out = CPLAT_IPC_BACKEND_AF_UNIX;
        return CPLAT_OK;
    }

    if (strcmp(value, "named_pipe") == 0)
    {
        *backend_out = CPLAT_IPC_BACKEND_NAMED_PIPE;
        return CPLAT_OK;
    }

    return CPLAT_ERR_INVALID_ARGUMENT;
}

/* Doxygen コメントは、宣言に記載 */

static int call_parent_child_op(const pos_orch_config *config, uint32_t method_id, uint32_t child_id,
                                pos_child_status *status_out, cplat_timespan timeout, cplat_error *detail_out)
{
    cplat_ipc_endpoint ep;
    uint8_t req_buf[POS_ORCH_CHILD_ID_PAYLOAD_SIZE];
    uint8_t resp_buf[POS_ORCH_STATUS_PAYLOAD_SIZE];
    size_t resp_len = 0U;
    int status = CPLAT_OK;
    int rc;

    cplat_error_clear(detail_out);

    if ((child_id < POS_ORCH_CHILD_ID_MIN) || (child_id > POS_ORCH_CHILD_ID_MAX))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    rc = pos_orch_make_parent_endpoint(config, &ep);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    pos_orch_encode_u32(child_id, req_buf);
    rc = cplat_ipc_call(&ep, method_id, req_buf, sizeof(req_buf), resp_buf, sizeof(resp_buf), &resp_len, &status,
                        timeout, detail_out);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    if (status != CPLAT_OK)
    {
        return status;
    }

    if (status_out != NULL)
    {
        rc = pos_orch_decode_status(resp_buf, resp_len, status_out);
        if (rc != CPLAT_OK)
        {
            return rc;
        }
    }

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int parse_echo_response(const uint8_t *raw_resp, size_t raw_len, char *echo_buffer, size_t echo_buffer_size,
                               pos_child_echo_result *result_out)
{
    uint32_t child_id = 0U;
    uint32_t child_pid = 0U;
    size_t msg_len;
    int rc;

    rc = pos_orch_decode_identity(raw_resp, raw_len, &child_id, &child_pid);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    msg_len = raw_len - POS_ORCH_IDENTITY_PAYLOAD_SIZE;

    if (result_out != NULL)
    {
        result_out->child_id = child_id;
        result_out->child_pid = child_pid;
        result_out->message_len = msg_len;
    }

    if (echo_buffer != NULL)
    {
        if (echo_buffer_size <= msg_len)
        {
            return CPLAT_ERR_BUFFER_TOO_SMALL;
        }

        if (msg_len > 0U)
        {
            memcpy(echo_buffer, raw_resp + POS_ORCH_IDENTITY_PAYLOAD_SIZE, msg_len);
        }

        echo_buffer[msg_len] = '\0';
    }

    return CPLAT_OK;
}
