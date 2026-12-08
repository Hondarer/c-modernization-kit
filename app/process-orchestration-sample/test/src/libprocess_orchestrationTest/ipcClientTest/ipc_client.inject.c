#ifndef _IN_TEST_SRC
    #include "ipc_client.c"
#endif
#include "ipc_client.inject.h"

pos_ipc_client *ipc_client_inject_create_unopened(void)
{
    return (pos_ipc_client *)cplat_calloc(1U, sizeof(pos_ipc_client));
}
