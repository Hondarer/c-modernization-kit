/**
 *******************************************************************************
 *  @file           ipc_transport.h
 *  @brief          汎用 IPC 層の内部トランスポート抽象インターフェイスを定義します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *  @version        1.0.0
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#ifndef PROCESS_ORCHESTRATION_IPC_TRANSPORT_H
#define PROCESS_ORCHESTRATION_IPC_TRANSPORT_H

#include <cplat/base/error.h>
#include <cplat/base/result.h>
#include <cplat/clock/monotonic_time.h>
#include <cplat/clock/timespan.h>
#include <process_orchestration/ipc.h>
#include <stddef.h>
#include <stdint.h>

/** @brief AF_UNIX の sun_path 最大バイト数 (終端 NUL 含む。Linux・Windows 共通)。 */
#define POS_IPC_UNIX_PATH_MAX 108U

/** @brief 抽象名前空間の AF_UNIX アドレス名の最大バイト数 (先頭の NUL を除く)。 */
#define POS_IPC_ABSTRACT_NAME_MAX (POS_IPC_UNIX_PATH_MAX - 1U)

/** @brief IPC 操作で共有する単調時計基準の期限。 */
typedef struct pos_ipc_deadline
{
    int infinite;               /**< 1 の場合は期限なしです。 */
    uint32_t _pad;              /**< パディング。 */
    cplat_monotonic_time value; /**< 有限期限です。 */
} pos_ipc_deadline;

/** @brief 解決済みアドレス文字列の格納バッファー サイズ [byte]。 */
#define POS_IPC_RESOLVED_ADDR_MAX 512U

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    /** @brief 解決済みエンドポイント情報。 */
    typedef struct pos_ipc_resolved_endpoint
    {
        pos_ipc_backend backend;                 /**< 解決後の実バックエンド (AF_UNIX または NAMED_PIPE)。 */
        pos_ipc_scope scope;                     /**< 元の空間スコープ。 */
        char address[POS_IPC_RESOLVED_ADDR_MAX]; /**< 抽象名 (Linux)、ソケット パス (Windows の AF_UNIX)、パイプ名。 */
        char parent_dir
            [POS_IPC_RESOLVED_ADDR_MAX]; /**< Windows の AF_UNIX 用の親ディレクトリ パス (不要時は空文字列)。 */
    } pos_ipc_resolved_endpoint;

    /** @brief トランスポート接続ハンドル (バックエンド固有の不透明型)。 */
    typedef struct pos_ipc_transport_conn pos_ipc_transport_conn;

    /** @brief トランスポート リスナー ハンドル (バックエンド固有の不透明型)。 */
    typedef struct pos_ipc_transport_listener pos_ipc_transport_listener;

    /** @brief トランスポート I/O 多重化リアクター ハンドル (バックエンド固有の不透明型)。 */
    typedef struct pos_ipc_transport_reactor pos_ipc_transport_reactor;

    /** @brief リアクターが通知するイベント種別。 */
    typedef enum pos_ipc_reactor_event_kind
    {
        POS_IPC_REACTOR_EVENT_ACCEPT = 1,   /**< 新規クライアント接続を受け付けた。 */
        POS_IPC_REACTOR_EVENT_READABLE = 2, /**< 監視中の接続が読み取り可能になった。 */
        POS_IPC_REACTOR_EVENT_CLOSED = 3    /**< 監視中の接続が切断またはエラー状態になった。 */
    } pos_ipc_reactor_event_kind;

    /** @brief リアクター待機で返却する 1 件のイベント。 */
    typedef struct pos_ipc_reactor_event
    {
        pos_ipc_reactor_event_kind kind;       /**< イベント種別。 */
        uint32_t pad;                          /**< 明示的アラインメント。 */
        void *user_data;                       /**< 接続登録時に渡した任意ポインター。 */
        pos_ipc_transport_conn *accepted_conn; /**< ACCEPT イベント時の新規接続ハンドル。 */
    } pos_ipc_reactor_event;

    /**
     *  @brief          バックエンド別のトランスポート操作テーブル。
     *
     *  送受信と接続の各操作は、単調時計から計算した同じ期限を受け取ります。
     *  呼び出し全体の期限を 1 回だけ計算し、各段階へ渡すためです。
     *
     *  名前付きパイプのように、接続ごとに次の受け付けを開始するトランスポートの `reactor_wait` は、
     *  その開始に失敗しても利用側へ通知せず、次の `reactor_wait` の呼び出しで再開を試みます。
     *  再試行の間隔は、I/O スレッドが `reactor_wait` を呼ぶ区切りです。
     *  `reactor_drain` の開始後は、受け付けを再開しません。
     *
     *  `reactor_drain` は、I/O スレッドが終了し、リアクターへ登録したすべての接続を `conn_close` で
     *  閉じた後に呼びます。`reactor_wait` と同時には呼びません。待ち受けの受け付けを取り消し、
     *  取り消した受け付けと閉じた接続の入出力の完了通知を、期限まで受け取ります。
     *  非同期の入出力に渡した領域は、その完了通知を受け取るまで解放しません。
     *  未完了の入出力が残っていなければ `CPLAT_OK`、期限までに受け取れなければ `CPLAT_ERR_TIMEOUT`、
     *  完了通知の取得そのものが失敗した場合は対応する `CPLAT_ERR_*` を返します。
     *  `CPLAT_OK` 以外を返した後も再度呼べ、続きから受け取ります。
     *
     *  `reactor_destroy` は、`reactor_drain` が `CPLAT_OK` を返した後、または非同期の入出力を
     *  1 つも開始していないリアクターに対して呼びます。
     *
     *  `conn_shutdown_send` は、接続の送信側だけを閉じ、受信側は開いたままにします。
     *  未読のデータを残して接続を閉じると、接続のリセットとなり、先に送った応答が相手で失われる場合があります。
     *  応答の後に送信側を閉じ、相手が閉じるまで受信したデータを読み捨ててから閉じるために使います。
     *  送信側だけを閉じる操作を OS が持たないトランスポートは、何もせずに `CPLAT_OK` を返します。
     *
     *  see: https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func
     *  see: https://www.rfc-editor.org/rfc/rfc2525#section-2.17
     *  see: https://learn.microsoft.com/en-us/windows/win32/winsock/graceful-shutdown-linger-options-and-socket-closure-2
     */
    typedef struct pos_ipc_transport_ops
    {
        int (*client_connect)(const pos_ipc_resolved_endpoint *resolved, pos_ipc_deadline deadline,
                              pos_ipc_transport_conn **conn_out, cplat_error *detail_out);
        int (*conn_send_all)(pos_ipc_transport_conn *conn, const void *buf, size_t len, pos_ipc_deadline deadline,
                             cplat_error *detail_out);
        int (*conn_recv_all)(pos_ipc_transport_conn *conn, void *buf, size_t len, pos_ipc_deadline deadline,
                             cplat_error *detail_out);
        int (*conn_recv_some)(pos_ipc_transport_conn *conn, void *buf, size_t capacity, size_t *received_out,
                              cplat_error *detail_out);
        int (*conn_peer_alive)(pos_ipc_transport_conn *conn);
        int (*conn_shutdown_send)(pos_ipc_transport_conn *conn, cplat_error *detail_out);
        void (*conn_close)(pos_ipc_transport_conn *conn);

        int (*listener_open)(const pos_ipc_resolved_endpoint *resolved, const pos_ipc_access_policy *policy,
                             pos_ipc_transport_listener **listener_out, cplat_error *detail_out);
        void (*listener_close)(pos_ipc_transport_listener *listener);

        int (*reactor_create)(pos_ipc_transport_listener *listener, uint32_t max_connections,
                              pos_ipc_transport_reactor **reactor_out, cplat_error *detail_out);
        int (*reactor_add_conn)(pos_ipc_transport_reactor *reactor, pos_ipc_transport_conn *conn, void *user_data,
                                cplat_error *detail_out);
        void (*reactor_remove_conn)(pos_ipc_transport_reactor *reactor, pos_ipc_transport_conn *conn);
        int (*reactor_wait)(pos_ipc_transport_reactor *reactor, cplat_timespan timeout,
                            pos_ipc_reactor_event *events_out, size_t max_events, size_t *event_count_out,
                            cplat_error *detail_out);
        void (*reactor_wakeup)(pos_ipc_transport_reactor *reactor);
        int (*reactor_drain)(pos_ipc_transport_reactor *reactor, pos_ipc_deadline deadline, cplat_error *detail_out);
        void (*reactor_destroy)(pos_ipc_transport_reactor *reactor);
    } pos_ipc_transport_ops;

    /**
     *  @brief          待機時間から単調時計の期限を計算します。
     *  @param[in]      timeout       正規形の非負時間または無期限。
     *  @param[out]     deadline_out  期限の格納先。NULL 不可。
     *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。失敗時は @p deadline_out を変更しません。
     */
    int pos_ipc_deadline_from_timeout(cplat_timespan timeout, pos_ipc_deadline *deadline_out);

    /**
     *  @brief          期限までの残り時間を返します。
     *  @param[in]      deadline      期限。
     *  @param[out]     remaining_out 残り時間の格納先。期限なしの場合は無期限。
     *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。失敗時は @p remaining_out を変更しません。
     */
    int pos_ipc_deadline_remaining(pos_ipc_deadline deadline, cplat_timespan *remaining_out);

    /**
     *  @brief          タイムアウトとして使える正規形の非負時間、または無期限かを判定します。
     *  @param[in]      timeout 判定する時間幅。
     *  @return         有効なら 1、無効なら 0 を返します。
     */
    int pos_ipc_timespan_is_valid_timeout(cplat_timespan timeout);

    /**
     *  @brief          OS のミリ秒待機 API へ渡すため、時間幅を切り上げて整数ミリ秒へ変換します。
     *  @param[in]      timeout 正規形の非負時間または無期限。
     *  @return         ミリ秒。無期限は -1、表現範囲を超える場合は INT_MAX、不正値は 0 です。
     *
     *  @par            スレッド セーフ
     *  内部共有状態を使いません。
     */
    int pos_ipc_timespan_to_wait_ms(cplat_timespan timeout);

    /**
     *  @brief          OS のミリ秒待機 API へ渡すため、期限までの残り時間を切り上げて整数ミリ秒へ変換します。
     *  @param[in]      deadline 期限。
     *  @return         ミリ秒。期限なしは -1、期限切れまたは時計取得失敗は 0 です。
     *
     *  @par            スレッド セーフ
     *  内部共有状態を使いません。
     */
    int pos_ipc_deadline_remaining_ms(pos_ipc_deadline deadline);

    /** @brief 論理エンドポイントを検証し、バックエンド別の物理アドレスへ解決します。 */
    int pos_ipc_endpoint_resolve(const pos_ipc_endpoint *endpoint, pos_ipc_resolved_endpoint *resolved_out,
                                 cplat_error *detail_out);

    /** @brief 指定バックエンドに対応するトランスポート操作テーブルを取得します。 */
    int pos_ipc_transport_get_ops(pos_ipc_backend backend, const pos_ipc_transport_ops **ops_out,
                                  cplat_error *detail_out);

#if defined(PLATFORM_LINUX)
    /** @brief Linux の抽象名前空間の AF_UNIX トランスポートの操作テーブルを返します。 */
    const pos_ipc_transport_ops *pos_ipc_transport_unix_linux_ops(void);
#elif defined(PLATFORM_WINDOWS)
/** @brief Windows の AF_UNIX トランスポートの操作テーブルを返します。 */
const pos_ipc_transport_ops *pos_ipc_transport_unix_windows_ops(void);

/** @brief Windows の名前付きパイプ トランスポートの操作テーブルを返します。 */
const pos_ipc_transport_ops *pos_ipc_transport_pipe_windows_ops(void);
#endif /* PLATFORM_ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* PROCESS_ORCHESTRATION_IPC_TRANSPORT_H */
