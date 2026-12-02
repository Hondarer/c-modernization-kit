#ifndef _IN_TEST_SRC
    #include "ipc_server.c"
#endif
#include "ipc_server.inject.h"
const pos_ipc_transport_ops *ipc_server_inject_swap_ops(pos_ipc_server *server, const pos_ipc_transport_ops *ops)
{
    const pos_ipc_transport_ops *previous = server->ops;

    server->ops = ops;

    return previous;
}
