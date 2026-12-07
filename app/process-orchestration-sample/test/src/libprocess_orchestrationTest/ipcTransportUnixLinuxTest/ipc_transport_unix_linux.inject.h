/* テスト対象ソース ファイルの注入用追加ヘッダー
 * このヘッダーをテスト プログラムが参照することで
 * テスト プログラムからテスト対象ソースの構造体のメンバーにアクセスできます
 */
#ifndef IPC_TRANSPORT_UNIX_LINUX_INJECT_H
#define IPC_TRANSPORT_UNIX_LINUX_INJECT_H

#include <cplat/sync/sync.h>
#include <process_orchestration/ipc_transport.h>

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    /* 接続のファイル記述子を返す。 */
    int ipc_transport_unix_linux_inject_conn_fd(const pos_ipc_transport_conn *conn);

    /* 接続のファイル記述子を差し替える。 */
    void ipc_transport_unix_linux_inject_set_conn_fd(pos_ipc_transport_conn *conn, int fd);

    /* リスナーのファイル記述子を返す。 */
    int ipc_transport_unix_linux_inject_listener_fd(const pos_ipc_transport_listener *listener);

    /* リスナーのファイル記述子を差し替える。 */
    void ipc_transport_unix_linux_inject_set_listener_fd(pos_ipc_transport_listener *listener, int fd);

    /* リアクターの起床用のファイル記述子を返す。 */
    int ipc_transport_unix_linux_inject_reactor_wakeup_fd(const pos_ipc_transport_reactor *reactor);

    /* リアクターの起床用のファイル記述子を差し替える。 */
    void ipc_transport_unix_linux_inject_set_reactor_wakeup_fd(pos_ipc_transport_reactor *reactor, int fd);

    /* リアクターのロックを取り外して返す。リアクターのロックは NULL になる。 */
    cplat_local_lock *ipc_transport_unix_linux_inject_take_reactor_lock(pos_ipc_transport_reactor *reactor);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* IPC_TRANSPORT_UNIX_LINUX_INJECT_H */
