#ifndef IPC_SERVER_INJECT_H
#define IPC_SERVER_INJECT_H

#include <process_orchestration/ipc.h>
#include <process_orchestration/ipc_transport.h>

#ifdef __cplusplus
extern "C"
{
#endif
    /* サーバーが使うトランスポートの操作テーブルを差し替える。差し替える前の操作テーブルを返す。 */
    const pos_ipc_transport_ops *ipc_server_inject_swap_ops(pos_ipc_server *server, const pos_ipc_transport_ops *ops);
#ifdef __cplusplus
}
#endif

#endif /* IPC_SERVER_INJECT_H */
