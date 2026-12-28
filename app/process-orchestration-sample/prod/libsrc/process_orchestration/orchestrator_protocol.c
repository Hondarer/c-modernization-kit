/**
 *******************************************************************************
 *  @file           orchestrator_protocol.c
 *  @brief          親プロセスと子プロセスの制御要求のペイロードを符号化・復号します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/orchestrator_protocol.h>

#include <cplat/net/byteorder.h>
#include <string.h>

void pos_orch_encode_u32(uint32_t value, uint8_t out[4])
{
    uint32_t be = cplat_hton32(value);
    memcpy(out, &be, sizeof(be));
}

uint32_t pos_orch_decode_u32(const uint8_t in[4])
{
    uint32_t be = 0U;
    memcpy(&be, in, sizeof(be));

    return cplat_ntoh32(be);
}

void pos_orch_encode_status(const pos_child_status *status, uint8_t out[POS_ORCH_STATUS_PAYLOAD_SIZE])
{
    pos_orch_encode_u32(status->child_id, out + 0U);
    pos_orch_encode_u32((uint32_t)status->state, out + 4U);
    pos_orch_encode_u32(status->pid, out + 8U);
    pos_orch_encode_u32(status->start_count, out + 12U);
    pos_orch_encode_u32((uint32_t)status->last_exit.kind, out + 16U);
    pos_orch_encode_u32((uint32_t)status->last_exit.exit_code, out + 20U);
    pos_orch_encode_u32(status->last_exit.abnormal_code, out + 24U);
}

int pos_orch_decode_status(const uint8_t *in, size_t in_size, pos_child_status *status_out)
{
    uint32_t raw_state;
    uint32_t raw_exit_kind;

    if ((in == NULL) || (status_out == NULL) || (in_size != POS_ORCH_STATUS_PAYLOAD_SIZE))
    {
        return CPLAT_ERR_CORRUPT_DATA;
    }

    raw_state = pos_orch_decode_u32(in + 4U);
    if (raw_state > (uint32_t)POS_CHILD_STATE_EXITED)
    {
        return CPLAT_ERR_CORRUPT_DATA;
    }

    raw_exit_kind = pos_orch_decode_u32(in + 16U);
    if (raw_exit_kind > (uint32_t)CPLAT_PROCESS_EXIT_KIND_ABNORMAL)
    {
        return CPLAT_ERR_CORRUPT_DATA;
    }

    status_out->child_id = pos_orch_decode_u32(in + 0U);
    status_out->state = (pos_child_state)raw_state;
    status_out->pid = pos_orch_decode_u32(in + 8U);
    status_out->start_count = pos_orch_decode_u32(in + 12U);
    status_out->last_exit.kind = (cplat_process_exit_kind)raw_exit_kind;
    status_out->last_exit.exit_code = (int32_t)pos_orch_decode_u32(in + 20U);
    status_out->last_exit.abnormal_code = pos_orch_decode_u32(in + 24U);

    return CPLAT_OK;
}

void pos_orch_encode_identity(uint32_t child_id, uint32_t child_pid, uint8_t out[POS_ORCH_IDENTITY_PAYLOAD_SIZE])
{
    pos_orch_encode_u32(child_id, out + 0U);
    pos_orch_encode_u32(child_pid, out + 4U);
}

int pos_orch_decode_identity(const uint8_t *in, size_t in_size, uint32_t *child_id_out, uint32_t *child_pid_out)
{
    if ((in == NULL) || (in_size < POS_ORCH_IDENTITY_PAYLOAD_SIZE))
    {
        return CPLAT_ERR_CORRUPT_DATA;
    }

    if (child_id_out != NULL)
    {
        *child_id_out = pos_orch_decode_u32(in + 0U);
    }

    if (child_pid_out != NULL)
    {
        *child_pid_out = pos_orch_decode_u32(in + 4U);
    }

    return CPLAT_OK;
}
