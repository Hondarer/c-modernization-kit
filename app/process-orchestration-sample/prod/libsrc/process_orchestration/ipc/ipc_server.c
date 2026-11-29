/**
 *******************************************************************************
 *  @file           ipc_server.c
 *  @brief          汎用 IPC サーバーの待ち受け、フレームの組み立て、ワーカーによる要求の処理、停止を実装します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/ipc.h>
#include <process_orchestration/ipc_protocol.h>
#include <process_orchestration/ipc_transport.h>

#include <cplat/clock/clock.h>
#include <cplat/sync/sync.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define POS_IPC_IDLE_SWEEP_SLICE_MS 100
#define POS_IPC_MAX_EVENT_BATCH     32U

typedef struct pos_ipc_handler_entry
{
    uint32_t method_id;
    uint32_t pad;
    pos_ipc_handler_fn handler;
    void *user_context;
} pos_ipc_handler_entry;

/* 接続ごとの状態。受信中の状態は、ワーカーへ渡すまで I/O スレッドだけが操作する。 */
typedef struct pos_ipc_conn_slot
{
    pos_ipc_transport_conn *conn;
    uint64_t last_activity_ms;
    uint64_t rx_start_ms;
    uint8_t *payload;
    pos_ipc_frame_header header;
    uint8_t header_raw[POS_IPC_FRAME_HEADER_SIZE];
    uint32_t header_got;
    uint32_t payload_got;
    int header_done;
    int prefix_checked;
    int in_use;
    int in_worker;
} pos_ipc_conn_slot;

typedef struct pos_ipc_worker_ctx
{
    struct pos_ipc_server *server;
    uint8_t *response_buffer;
} pos_ipc_worker_ctx;

struct pos_ipc_server
{
    pos_ipc_resolved_endpoint resolved;
    pos_ipc_server_options options;
    const pos_ipc_transport_ops *ops;
    pos_ipc_transport_listener *listener;
    pos_ipc_transport_reactor *reactor;

    cplat_local_lock *lock;
    cplat_condvar *queue_cv;

    pos_ipc_handler_entry handlers[POS_IPC_MAX_HANDLERS];
    size_t handler_count;

    pos_ipc_conn_slot *slots;
    uint32_t active_connections;
    uint32_t queue_head;
    uint32_t queue_tail;
    uint32_t queue_count;
    pos_ipc_conn_slot **work_queue;

    cplat_thread *io_thread;
    cplat_thread **worker_threads;
    pos_ipc_worker_ctx *worker_ctxs;

    int started;
    int stopping;
};

/**
 *  @brief          I/O スレッドとして、接続の受け付け、フレームの受信、アイドル切断を行います。
 *  @param[in]      arg スレッドの引数。
 */
static void io_loop_thread(void *arg);

/**
 *  @brief          ワーカー スレッドとして、フレームがそろった要求を処理します。
 *  @param[in]      arg スレッドの引数。
 */
static void worker_thread(void *arg);

/**
 *  @brief          受け付けた接続を空きスロットへ登録し、監視対象にします。
 *  @param[in,out]  server        対象のサーバー。
 *  @param[in]      accepted_conn 受け付けた接続。
 */
static void handle_accept_event(pos_ipc_server *server, pos_ipc_transport_conn *accepted_conn);

/**
 *  @brief          読み取り可能な接続からフレームを組み立て、そろったらワーカーへ渡します。
 *  @param[in,out]  server 対象のサーバー。
 *  @param[in,out]  slot   対象の接続のスロット。
 *
 *  @details        I/O スレッドが、非ブロッキングでフレームを組み立てます。
 *                  フレームがそろわない場合は、監視対象へ戻します。
 */
static void handle_readable_event(pos_ipc_server *server, pos_ipc_conn_slot *slot);

/**
 *  @brief          受信できる分だけフレームを受信し、そろったかを返します。
 *  @param[in,out]  server       対象のサーバー。
 *  @param[in,out]  slot         対象の接続のスロット。
 *  @param[out]     complete_out フレームがそろった場合に 1 を格納する先。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 *
 *  @details        失敗した接続は、呼び出し側が閉じます。
 */
static int receive_frame_step(pos_ipc_server *server, pos_ipc_conn_slot *slot, int *complete_out);

/**
 *  @brief          そろったヘッダーを検証し、ペイロードの領域を確保します。
 *  @param[in,out]  server 対象のサーバー。
 *  @param[in,out]  slot   対象の接続のスロット。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 *
 *  @details        確保する領域は、検証済みのペイロード長だけです。
 */
static int finish_header(pos_ipc_server *server, pos_ipc_conn_slot *slot);

/**
 *  @brief          IPC 層の判定の応答 (ペイロードなし) を、待たずに送ります。
 *  @param[in,out]  server      対象のサーバー。
 *  @param[in,out]  slot        対象の接続のスロット。
 *  @param[in]      request_id  要求番号。
 *  @param[in]      method_id   メソッド ID。
 *  @param[in]      status_code 返す結果コード。
 *
 *  @details        期限なしで送ります。
 *                  送れない場合は、何もしません。
 */
static void send_ipc_result(pos_ipc_server *server, pos_ipc_conn_slot *slot, uint64_t request_id, uint32_t method_id,
                            int status_code);

/**
 *  @brief          そろった要求を処理側の関数で処理し、応答を送ります。
 *  @param[in,out]  server 対象のサーバー。
 *  @param[in]      ctx    ワーカーのコンテキスト。
 *  @param[in,out]  slot   対象の接続のスロット。
 */
static void process_request(pos_ipc_server *server, pos_ipc_worker_ctx *ctx, pos_ipc_conn_slot *slot);

/**
 *  @brief          処理を終えた接続を監視対象へ戻すか、閉じます (ロック保持中に呼びます)。
 *  @param[in,out]  server     対象のサーバー。
 *  @param[in,out]  slot       対象の接続のスロット。
 *  @param[in]      keep_alive 0 以外なら接続を使い続ける。
 *
 *  @details        失敗した接続と、停止中は閉じます。
 */
static void finish_request_locked(pos_ipc_server *server, pos_ipc_conn_slot *slot, int keep_alive);

/**
 *  @brief          接続の受信状態を初期化し、ペイロードの領域を解放します。
 *  @param[in,out]  slot 対象の接続のスロット。
 */
static void reset_rx_state(pos_ipc_conn_slot *slot);

/**
 *  @brief          フレームがそろった接続をワーカーの待ち行列へ入れます (ロック保持中に呼びます)。
 *  @param[in,out]  server 対象のサーバー。
 *  @param[in,out]  slot   対象の接続のスロット。
 */
static void enqueue_slot_locked(pos_ipc_server *server, pos_ipc_conn_slot *slot);

/**
 *  @brief          接続を閉じ、スロットを空きに戻します (ロック保持中に呼びます)。
 *  @param[in,out]  server 対象のサーバー。
 *  @param[in,out]  slot   対象の接続のスロット。
 */
static void release_slot_locked(pos_ipc_server *server, pos_ipc_conn_slot *slot);

/**
 *  @brief          アイドル期限と送受信期限を過ぎた接続を閉じます。
 *  @param[in,out]  server 対象のサーバー。
 *
 *  @details        受信中でない接続は `idle_timeout_ms`、受信が始まったのにフレームがそろわない接続は `io_timeout_ms` で、I/O スレッドが閉じます。
 *                  ワーカーが処理中の接続は対象外です。
 */
static void sweep_idle_connections(pos_ipc_server *server);

/**
 *  @brief          スレッドの終了を期限まで待ちます。
 *  @param[in,out]  thread      待つスレッドのハンドル。終了した場合は NULL にする。
 *  @param[in]      deadline_ms 期限の時刻 [ms] (`POS_IPC_DEADLINE_NONE` は期限なし)。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 *
 *  @details        期限を過ぎた場合は、`CPLAT_ERR_TIMEOUT` を返します。
 */
static int join_thread_until(cplat_thread **thread, uint64_t deadline_ms);

/**
 *  @brief          スレッドの終了後に、残った接続を閉じてサーバーを停止済みにします。
 *  @param[in,out]  server 対象のサーバー。
 */
static void close_all_connections(pos_ipc_server *server);

/**
 *  @brief          ワーカーの作業用バッファーを解放します。
 *  @param[in,out]  server 対象のサーバー。
 */
static void free_worker_buffers(pos_ipc_server *server);

/**
 *  @brief          メソッド ID に対応するハンドラーを探します (ロック保持中に呼びます)。
 *  @param[in,out]  server      対象のサーバー。
 *  @param[in]      method_id   メソッド ID。
 *  @param[out]     handler_out ハンドラーの格納先。
 *  @param[out]     context_out ハンドラーのコンテキストの格納先。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int find_handler_locked(const pos_ipc_server *server, uint32_t method_id, pos_ipc_handler_fn *handler_out,
                               void **context_out);

/**
 *  @brief          単調時計の現在時刻 [ms] を返します。
 *  @return         単調時計の現在時刻 [ms] を返します。
 */
static uint64_t now_monotonic_ms(void);

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_ipc_server_create(const pos_ipc_endpoint *endpoint, const pos_ipc_server_options *options,
                                  pos_ipc_server **server_out, cplat_error *detail_out)
{
    pos_ipc_server *server = NULL;
    pos_ipc_resolved_endpoint resolved;
    const pos_ipc_transport_ops *ops = NULL;
    int rc;

    cplat_error_clear(detail_out);

    if (server_out == NULL)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    *server_out = NULL;

    if (endpoint == NULL)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    rc = pos_ipc_endpoint_resolve(endpoint, &resolved, detail_out);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = pos_ipc_transport_get_ops(resolved.backend, &ops, detail_out);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    server = (pos_ipc_server *)calloc(1U, sizeof(*server));
    if (server == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    server->resolved = resolved;
    server->ops = ops;

    if (options != NULL)
    {
        server->options = *options;
    }

    if (server->options.worker_count == 0U)
    {
        server->options.worker_count = POS_IPC_DEFAULT_WORKER_COUNT;
    }

    if (server->options.max_connections == 0U)
    {
        server->options.max_connections = POS_IPC_DEFAULT_MAX_CONNECTIONS;
    }

    if (server->options.max_payload_size == 0U)
    {
        server->options.max_payload_size = POS_IPC_DEFAULT_MAX_PAYLOAD_SIZE;
    }

    if (server->options.idle_timeout_ms == 0)
    {
        server->options.idle_timeout_ms = POS_IPC_DEFAULT_IDLE_TIMEOUT_MS;
    }

    if (server->options.io_timeout_ms == 0)
    {
        server->options.io_timeout_ms = POS_IPC_DEFAULT_IO_TIMEOUT_MS;
    }

    if ((server->options.idle_timeout_ms < 0) || (server->options.io_timeout_ms < 0))
    {
        free(server);
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    rc = cplat_local_lock_create(&server->lock);
    if (rc != CPLAT_OK)
    {
        free(server);
        return rc;
    }

    rc = cplat_condvar_create(&server->queue_cv);
    if (rc != CPLAT_OK)
    {
        cplat_local_lock_dispose(server->lock);
        free(server);
        return rc;
    }

    server->slots = (pos_ipc_conn_slot *)calloc((size_t)server->options.max_connections, sizeof(*server->slots));
    server->work_queue =
        (pos_ipc_conn_slot **)calloc((size_t)server->options.max_connections, sizeof(*server->work_queue));
    server->worker_threads =
        (cplat_thread **)calloc((size_t)server->options.worker_count, sizeof(*server->worker_threads));
    server->worker_ctxs =
        (pos_ipc_worker_ctx *)calloc((size_t)server->options.worker_count, sizeof(*server->worker_ctxs));

    if ((server->slots == NULL) || (server->work_queue == NULL) || (server->worker_threads == NULL) ||
        (server->worker_ctxs == NULL))
    {
        pos_ipc_server_dispose(server);
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    *server_out = server;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_ipc_server_register_handler(pos_ipc_server *server, uint32_t method_id, pos_ipc_handler_fn handler,
                                            void *user_context)
{
    size_t i;

    if ((server == NULL) || (handler == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    cplat_local_lock_lock(server->lock);

    if (server->started != 0)
    {
        cplat_local_lock_unlock(server->lock);
        return CPLAT_ERR_BUSY;
    }

    for (i = 0U; i < server->handler_count; ++i)
    {
        if (server->handlers[i].method_id == method_id)
        {
            cplat_local_lock_unlock(server->lock);
            return CPLAT_ERR_DUPLICATE_DEFINITION;
        }
    }

    if (server->handler_count >= POS_IPC_MAX_HANDLERS)
    {
        cplat_local_lock_unlock(server->lock);
        return CPLAT_ERR_LIMIT_EXCEEDED;
    }

    server->handlers[server->handler_count].method_id = method_id;
    server->handlers[server->handler_count].handler = handler;
    server->handlers[server->handler_count].user_context = user_context;
    server->handler_count++;
    cplat_local_lock_unlock(server->lock);

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_ipc_server_start(pos_ipc_server *server, cplat_error *detail_out)
{
    uint32_t i;
    int rc;

    cplat_error_clear(detail_out);

    if (server == NULL)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    cplat_local_lock_lock(server->lock);

    if (server->started != 0)
    {
        cplat_local_lock_unlock(server->lock);
        return CPLAT_ERR_BUSY;
    }

    server->stopping = 0;
    cplat_local_lock_unlock(server->lock);

    /* ワーカーの作業用バッファーは、起動時に確保し、失敗を戻り値で返す。 */
    for (i = 0U; i < server->options.worker_count; ++i)
    {
        server->worker_ctxs[i].server = server;
        server->worker_ctxs[i].response_buffer = (uint8_t *)malloc((size_t)server->options.max_payload_size);
        if (server->worker_ctxs[i].response_buffer == NULL)
        {
            free_worker_buffers(server);
            return CPLAT_ERR_OUT_OF_MEMORY;
        }
    }

    rc = server->ops->listener_open(&server->resolved, &server->options.access_policy, &server->listener, detail_out);
    if (rc != CPLAT_OK)
    {
        free_worker_buffers(server);
        return rc;
    }

    rc = server->ops->reactor_create(server->listener, server->options.max_connections, &server->reactor, detail_out);
    if (rc != CPLAT_OK)
    {
        server->ops->listener_close(server->listener);
        server->listener = NULL;
        free_worker_buffers(server);
        return rc;
    }

    cplat_local_lock_lock(server->lock);
    server->started = 1;
    cplat_local_lock_unlock(server->lock);

    for (i = 0U; i < server->options.worker_count; ++i)
    {
        rc = cplat_thread_create(&server->worker_threads[i], worker_thread, &server->worker_ctxs[i]);
        if (rc != CPLAT_OK)
        {
            (void)pos_ipc_server_stop(server, CPLAT_WAIT_FOREVER, NULL);
            return rc;
        }
    }

    rc = cplat_thread_create(&server->io_thread, io_loop_thread, server);
    if (rc != CPLAT_OK)
    {
        (void)pos_ipc_server_stop(server, CPLAT_WAIT_FOREVER, NULL);
        return rc;
    }

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

int POS_API pos_ipc_server_stop(pos_ipc_server *server, int timeout_ms, cplat_error *detail_out)
{
    uint64_t deadline_ms;
    uint32_t i;
    int rc;

    cplat_error_clear(detail_out);

    if (server == NULL)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if ((timeout_ms != CPLAT_WAIT_FOREVER) && (timeout_ms != CPLAT_NO_WAIT) && (timeout_ms < 0))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    deadline_ms = pos_ipc_deadline_from_timeout(timeout_ms);

    cplat_local_lock_lock(server->lock);

    if (server->started == 0)
    {
        cplat_local_lock_unlock(server->lock);
        return CPLAT_OK;
    }

    server->stopping = 1;
    cplat_condvar_broadcast(server->queue_cv);
    cplat_local_lock_unlock(server->lock);

    if (server->reactor != NULL)
    {
        server->ops->reactor_wakeup(server->reactor);
    }

    /* 期限までにスレッドが終了しない場合は、停止が未完了のまま CPLAT_ERR_TIMEOUT を返す (再度の stop を呼べる)。 */
    rc = join_thread_until(&server->io_thread, deadline_ms);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    for (i = 0U; i < server->options.worker_count; ++i)
    {
        rc = join_thread_until(&server->worker_threads[i], deadline_ms);
        if (rc != CPLAT_OK)
        {
            return rc;
        }
    }

    close_all_connections(server);

    if (server->reactor != NULL)
    {
        server->ops->reactor_destroy(server->reactor);
        server->reactor = NULL;
    }

    if (server->listener != NULL)
    {
        server->ops->listener_close(server->listener);
        server->listener = NULL;
    }

    free_worker_buffers(server);

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

void POS_API pos_ipc_server_dispose(pos_ipc_server *server)
{
    if (server == NULL)
    {
        return;
    }

    if (server->started != 0)
    {
        (void)pos_ipc_server_stop(server, CPLAT_WAIT_FOREVER, NULL);
    }

    free(server->worker_ctxs);
    free(server->worker_threads);
    free(server->work_queue);
    free(server->slots);

    if (server->queue_cv != NULL)
    {
        cplat_condvar_dispose(server->queue_cv);
    }

    if (server->lock != NULL)
    {
        cplat_local_lock_dispose(server->lock);
    }

    free(server);
}

/* Doxygen コメントは、宣言に記載 */

static void io_loop_thread(void *arg)
{
    pos_ipc_server *server = (pos_ipc_server *)arg;
    pos_ipc_reactor_event events[POS_IPC_MAX_EVENT_BATCH];

    for (;;)
    {
        size_t event_count = 0U;
        size_t i;
        int rc;

        cplat_local_lock_lock(server->lock);

        if (server->stopping != 0)
        {
            cplat_local_lock_unlock(server->lock);
            break;
        }

        cplat_local_lock_unlock(server->lock);

        rc = server->ops->reactor_wait(server->reactor, POS_IPC_IDLE_SWEEP_SLICE_MS, events, POS_IPC_MAX_EVENT_BATCH,
                                       &event_count, NULL);
        if ((rc == CPLAT_OK) && (event_count > 0U))
        {
            for (i = 0U; i < event_count; ++i)
            {
                if (events[i].kind == POS_IPC_REACTOR_EVENT_ACCEPT)
                {
                    handle_accept_event(server, events[i].accepted_conn);
                }
                else if (events[i].kind == POS_IPC_REACTOR_EVENT_READABLE)
                {
                    handle_readable_event(server, (pos_ipc_conn_slot *)events[i].user_data);
                }
                else if (events[i].kind == POS_IPC_REACTOR_EVENT_CLOSED)
                {
                    pos_ipc_conn_slot *slot = (pos_ipc_conn_slot *)events[i].user_data;
                    cplat_local_lock_lock(server->lock);

                    if ((slot != NULL) && (slot->in_use != 0) && (slot->in_worker == 0))
                    {
                        release_slot_locked(server, slot);
                    }

                    cplat_local_lock_unlock(server->lock);
                }
            }
        }

        sweep_idle_connections(server);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void worker_thread(void *arg)
{
    pos_ipc_worker_ctx *ctx = (pos_ipc_worker_ctx *)arg;
    pos_ipc_server *server = ctx->server;

    for (;;)
    {
        pos_ipc_conn_slot *slot = NULL;

        cplat_local_lock_lock(server->lock);

        while ((server->queue_count == 0U) && (server->stopping == 0))
        {
            cplat_condvar_wait(server->queue_cv, server->lock);
        }

        if ((server->queue_count == 0U) && (server->stopping != 0))
        {
            cplat_local_lock_unlock(server->lock);
            break;
        }

        slot = server->work_queue[server->queue_head];
        server->queue_head = (server->queue_head + 1U) % server->options.max_connections;
        server->queue_count--;
        cplat_local_lock_unlock(server->lock);

        process_request(server, ctx, slot);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void handle_accept_event(pos_ipc_server *server, pos_ipc_transport_conn *accepted_conn)
{
    uint32_t i;
    pos_ipc_conn_slot *free_slot = NULL;

    if (accepted_conn == NULL)
    {
        return;
    }

    cplat_local_lock_lock(server->lock);

    if ((server->stopping != 0) || (server->active_connections >= server->options.max_connections))
    {
        cplat_local_lock_unlock(server->lock);
        server->ops->conn_close(accepted_conn);
        return;
    }

    for (i = 0U; i < server->options.max_connections; ++i)
    {
        if (server->slots[i].in_use == 0)
        {
            free_slot = &server->slots[i];
            break;
        }
    }

    if (free_slot == NULL)
    {
        cplat_local_lock_unlock(server->lock);
        server->ops->conn_close(accepted_conn);
        return;
    }

    reset_rx_state(free_slot);
    free_slot->conn = accepted_conn;
    free_slot->last_activity_ms = now_monotonic_ms();
    free_slot->in_use = 1;
    free_slot->in_worker = 0;
    server->active_connections++;

    if (server->ops->reactor_add_conn(server->reactor, accepted_conn, free_slot, NULL) != CPLAT_OK)
    {
        release_slot_locked(server, free_slot);
    }

    cplat_local_lock_unlock(server->lock);
}

/* Doxygen コメントは、宣言に記載 */

static void handle_readable_event(pos_ipc_server *server, pos_ipc_conn_slot *slot)
{
    int complete = 0;
    int rc;

    cplat_local_lock_lock(server->lock);

    if ((slot == NULL) || (slot->in_use == 0) || (slot->in_worker != 0))
    {
        cplat_local_lock_unlock(server->lock);
        return;
    }

    cplat_local_lock_unlock(server->lock);

    rc = receive_frame_step(server, slot, &complete);

    cplat_local_lock_lock(server->lock);

    if ((rc != CPLAT_OK) || (server->stopping != 0))
    {
        release_slot_locked(server, slot);
    }
    else if (complete != 0)
    {
        slot->in_worker = 1;
        enqueue_slot_locked(server, slot);
    }
    else if (server->ops->reactor_add_conn(server->reactor, slot->conn, slot, NULL) != CPLAT_OK)
    {
        release_slot_locked(server, slot);
    }

    cplat_local_lock_unlock(server->lock);
}

/* Doxygen コメントは、宣言に記載 */

static int receive_frame_step(pos_ipc_server *server, pos_ipc_conn_slot *slot, int *complete_out)
{
    *complete_out = 0;

    for (;;)
    {
        size_t got = 0U;
        int rc;

        if (slot->header_done == 0)
        {
            rc = server->ops->conn_recv_some(slot->conn, &slot->header_raw[slot->header_got],
                                             (size_t)POS_IPC_FRAME_HEADER_SIZE - (size_t)slot->header_got, &got, NULL);
            if (rc != CPLAT_OK)
            {
                return rc;
            }

            if (got == 0U)
            {
                return CPLAT_OK;
            }

            if (slot->header_got == 0U)
            {
                slot->rx_start_ms = now_monotonic_ms();
            }

            slot->header_got += (uint32_t)got;

            if ((slot->prefix_checked == 0) && (slot->header_got >= POS_IPC_FRAME_PREFIX_SIZE))
            {
                slot->prefix_checked = 1;
                rc = pos_ipc_frame_check_prefix(slot->header_raw);
                if (rc == CPLAT_ERR_VERSION_MISMATCH)
                {
                    /* 版だけが異なる要求には、自身の版で版の不一致を 1 つ返してから閉じる。 */
                    send_ipc_result(server, slot, 0U, 0U, CPLAT_ERR_VERSION_MISMATCH);
                }

                if (rc != CPLAT_OK)
                {
                    return rc;
                }
            }

            if (slot->header_got < POS_IPC_FRAME_HEADER_SIZE)
            {
                continue;
            }

            rc = finish_header(server, slot);
            if (rc != CPLAT_OK)
            {
                return rc;
            }
        }

        if (slot->payload_got < slot->header.payload_size)
        {
            rc = server->ops->conn_recv_some(slot->conn, &slot->payload[slot->payload_got],
                                             (size_t)(slot->header.payload_size - slot->payload_got), &got, NULL);
            if (rc != CPLAT_OK)
            {
                return rc;
            }

            if (got == 0U)
            {
                return CPLAT_OK;
            }

            slot->payload_got += (uint32_t)got;
        }

        if (slot->payload_got == slot->header.payload_size)
        {
            *complete_out = 1;
            return CPLAT_OK;
        }
    }
}

/* Doxygen コメントは、宣言に記載 */

static int finish_header(pos_ipc_server *server, pos_ipc_conn_slot *slot)
{
    int rc;

    pos_ipc_frame_decode_header(slot->header_raw, &slot->header);
    rc = pos_ipc_frame_validate_header(&slot->header, POS_IPC_FRAME_KIND_REQUEST, server->options.max_payload_size);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    if (slot->header.payload_size > 0U)
    {
        slot->payload = (uint8_t *)malloc((size_t)slot->header.payload_size);
        if (slot->payload == NULL)
        {
            send_ipc_result(server, slot, slot->header.request_id, slot->header.method_id, CPLAT_ERR_OUT_OF_MEMORY);
            return CPLAT_ERR_OUT_OF_MEMORY;
        }
    }

    slot->payload_got = 0U;
    slot->header_done = 1;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static void send_ipc_result(pos_ipc_server *server, pos_ipc_conn_slot *slot, uint64_t request_id, uint32_t method_id,
                            int status_code)
{
    pos_ipc_frame_header hdr;

    memset(&hdr, 0, sizeof(hdr));
    hdr.magic = POS_IPC_FRAME_MAGIC;
    hdr.version = POS_IPC_FRAME_VERSION;
    hdr.flags = POS_IPC_FRAME_FLAG_RESPONSE | POS_IPC_FRAME_FLAG_IPC_RESULT;
    hdr.request_id = request_id;
    hdr.method_id = method_id;
    hdr.status_code = (int32_t)status_code;

    (void)pos_ipc_frame_send(server->ops, slot->conn, &hdr, NULL, pos_ipc_deadline_from_timeout(CPLAT_NO_WAIT), NULL);
}

/* Doxygen コメントは、宣言に記載 */

static void process_request(pos_ipc_server *server, pos_ipc_worker_ctx *ctx, pos_ipc_conn_slot *slot)
{
    pos_ipc_frame_header resp_hdr;
    pos_ipc_handler_fn handler = NULL;
    void *user_ctx = NULL;
    size_t resp_size = 0U;
    size_t buf_size = (size_t)server->options.max_payload_size;
    uint16_t resp_flags = POS_IPC_FRAME_FLAG_RESPONSE;
    int handler_rc;
    int rc;

    cplat_local_lock_lock(server->lock);
    rc = find_handler_locked(server, slot->header.method_id, &handler, &user_ctx);
    cplat_local_lock_unlock(server->lock);

    if (rc != CPLAT_OK)
    {
        /* 未登録のメソッドは、処理側を呼ばずに IPC 層の判定として返す。 */
        handler_rc = CPLAT_ERR_NOT_FOUND;
        resp_flags |= POS_IPC_FRAME_FLAG_IPC_RESULT;
        resp_size = 0U;
    }
    else
    {
        const void *req_ptr = (slot->header.payload_size > 0U) ? slot->payload : NULL;
        handler_rc = handler(slot->header.method_id, req_ptr, (size_t)slot->header.payload_size, ctx->response_buffer,
                             buf_size, &resp_size, user_ctx);

        if (resp_size > buf_size)
        {
            handler_rc = CPLAT_ERR_LIMIT_EXCEEDED;
            resp_flags |= POS_IPC_FRAME_FLAG_IPC_RESULT;
            resp_size = 0U;
        }
    }

    memset(&resp_hdr, 0, sizeof(resp_hdr));
    resp_hdr.magic = POS_IPC_FRAME_MAGIC;
    resp_hdr.version = POS_IPC_FRAME_VERSION;
    resp_hdr.flags = resp_flags;
    resp_hdr.request_id = slot->header.request_id;
    resp_hdr.method_id = slot->header.method_id;
    resp_hdr.status_code = (int32_t)handler_rc;
    resp_hdr.payload_size = (uint32_t)resp_size;

    /* 応答の送信は、最大 io_timeout_ms の間、ワーカーを占有する。 */
    rc = pos_ipc_frame_send(server->ops, slot->conn, &resp_hdr, (resp_size > 0U) ? ctx->response_buffer : NULL,
                            pos_ipc_deadline_from_timeout(server->options.io_timeout_ms), NULL);

    cplat_local_lock_lock(server->lock);
    finish_request_locked(server, slot, (rc == CPLAT_OK) ? 1 : 0);
    cplat_local_lock_unlock(server->lock);
}

/* Doxygen コメントは、宣言に記載 */

static void finish_request_locked(pos_ipc_server *server, pos_ipc_conn_slot *slot, int keep_alive)
{
    if ((keep_alive != 0) && (server->stopping == 0))
    {
        reset_rx_state(slot);
        slot->last_activity_ms = now_monotonic_ms();
        slot->in_worker = 0;

        if (server->ops->reactor_add_conn(server->reactor, slot->conn, slot, NULL) != CPLAT_OK)
        {
            release_slot_locked(server, slot);
        }
        else
        {
            server->ops->reactor_wakeup(server->reactor);
        }
    }
    else
    {
        release_slot_locked(server, slot);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void reset_rx_state(pos_ipc_conn_slot *slot)
{
    free(slot->payload);
    slot->payload = NULL;
    slot->rx_start_ms = 0U;
    slot->header_got = 0U;
    slot->payload_got = 0U;
    slot->header_done = 0;
    slot->prefix_checked = 0;
    memset(&slot->header, 0, sizeof(slot->header));
}

/* Doxygen コメントは、宣言に記載 */

static void enqueue_slot_locked(pos_ipc_server *server, pos_ipc_conn_slot *slot)
{
    server->work_queue[server->queue_tail] = slot;
    server->queue_tail = (server->queue_tail + 1U) % server->options.max_connections;
    server->queue_count++;
    cplat_condvar_signal(server->queue_cv);
}

/* Doxygen コメントは、宣言に記載 */

static void release_slot_locked(pos_ipc_server *server, pos_ipc_conn_slot *slot)
{
    if (slot->conn != NULL)
    {
        server->ops->conn_close(slot->conn);
        slot->conn = NULL;
    }

    reset_rx_state(slot);
    slot->in_use = 0;
    slot->in_worker = 0;

    if (server->active_connections > 0U)
    {
        server->active_connections--;
    }
}

/* Doxygen コメントは、宣言に記載 */

static void sweep_idle_connections(pos_ipc_server *server)
{
    uint64_t now_ms = now_monotonic_ms();
    uint64_t idle_limit_ms = (uint64_t)server->options.idle_timeout_ms;
    uint64_t io_limit_ms = (uint64_t)server->options.io_timeout_ms;
    uint32_t i;

    cplat_local_lock_lock(server->lock);

    for (i = 0U; i < server->options.max_connections; ++i)
    {
        pos_ipc_conn_slot *slot = &server->slots[i];
        int expired = 0;

        if ((slot->in_use == 0) || (slot->in_worker != 0))
        {
            continue;
        }

        if (slot->rx_start_ms != 0U)
        {
            expired = ((now_ms >= slot->rx_start_ms) && ((now_ms - slot->rx_start_ms) >= io_limit_ms)) ? 1 : 0;
        }
        else
        {
            expired =
                ((now_ms >= slot->last_activity_ms) && ((now_ms - slot->last_activity_ms) >= idle_limit_ms)) ? 1 : 0;
        }

        if (expired != 0)
        {
            server->ops->reactor_remove_conn(server->reactor, slot->conn);
            release_slot_locked(server, slot);
        }
    }

    cplat_local_lock_unlock(server->lock);
}

/* Doxygen コメントは、宣言に記載 */

static int join_thread_until(cplat_thread **thread, uint64_t deadline_ms)
{
    int remaining_ms;
    int rc;

    if (*thread == NULL)
    {
        return CPLAT_OK;
    }

    remaining_ms = pos_ipc_deadline_remaining_ms(deadline_ms);
    rc = cplat_thread_timed_join(*thread, (remaining_ms < 0) ? CPLAT_WAIT_FOREVER : remaining_ms);
    if (rc == CPLAT_OK)
    {
        *thread = NULL;
    }

    return rc;
}

/* Doxygen コメントは、宣言に記載 */

static void close_all_connections(pos_ipc_server *server)
{
    uint32_t i;

    cplat_local_lock_lock(server->lock);

    for (i = 0U; i < server->options.max_connections; ++i)
    {
        if (server->slots[i].in_use != 0)
        {
            if (server->reactor != NULL)
            {
                server->ops->reactor_remove_conn(server->reactor, server->slots[i].conn);
            }

            release_slot_locked(server, &server->slots[i]);
        }
    }

    server->active_connections = 0U;
    server->queue_head = 0U;
    server->queue_tail = 0U;
    server->queue_count = 0U;
    server->started = 0;
    cplat_local_lock_unlock(server->lock);
}

/* Doxygen コメントは、宣言に記載 */

static void free_worker_buffers(pos_ipc_server *server)
{
    uint32_t i;

    for (i = 0U; i < server->options.worker_count; ++i)
    {
        free(server->worker_ctxs[i].response_buffer);
        server->worker_ctxs[i].response_buffer = NULL;
    }
}

/* Doxygen コメントは、宣言に記載 */

static int find_handler_locked(const pos_ipc_server *server, uint32_t method_id, pos_ipc_handler_fn *handler_out,
                               void **context_out)
{
    size_t i;

    for (i = 0U; i < server->handler_count; ++i)
    {
        if (server->handlers[i].method_id == method_id)
        {
            *handler_out = server->handlers[i].handler;
            *context_out = server->handlers[i].user_context;
            return CPLAT_OK;
        }
    }

    return CPLAT_ERR_NOT_FOUND;
}

/* Doxygen コメントは、宣言に記載 */

static uint64_t now_monotonic_ms(void)
{
    uint64_t ms = 0U;
    (void)cplat_clock_get_monotonic_ms(&ms);

    return ms;
}
