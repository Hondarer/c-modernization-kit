/**
 *******************************************************************************
 *  @file           ipc_deadline.c
 *  @brief          時間幅から単調時計の期限を計算し、OS 待機用の値へ変換します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/30
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/ipc_transport.h>

#include <limits.h>

/* Doxygen コメントは、ヘッダーに記載 */

int pos_ipc_timespan_is_valid_timeout(cplat_timespan timeout)
{
    if (cplat_timespan_is_infinity(timeout))
    {
        return 1;
    }

    return (timeout.tv_sec >= 0 && timeout.tv_nsec >= 0 && timeout.tv_nsec < 1000000000) ? 1 : 0;
}

/* Doxygen コメントは、ヘッダーに記載 */

int pos_ipc_deadline_from_timeout(cplat_timespan timeout, pos_ipc_deadline *deadline_out)
{
    pos_ipc_deadline deadline = {0};
    cplat_monotonic_time now;
    int rc;

    if ((deadline_out == NULL) || (pos_ipc_timespan_is_valid_timeout(timeout) == 0))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (cplat_timespan_is_infinity(timeout))
    {
        deadline.infinite = 1;
        *deadline_out = deadline;
        return CPLAT_OK;
    }

    rc = cplat_monotonic_time_now(&now);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = cplat_monotonic_time_add_timespan(&now, &timeout, &deadline.value);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    *deadline_out = deadline;
    return CPLAT_OK;
}

/* Doxygen コメントは、ヘッダーに記載 */

int pos_ipc_deadline_remaining(pos_ipc_deadline deadline, cplat_timespan *remaining_out)
{
    cplat_monotonic_time now;
    cplat_timespan remaining;
    int rc;

    if (remaining_out == NULL)
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    if (deadline.infinite != 0)
    {
        *remaining_out = cplat_timespan_infinity();
        return CPLAT_OK;
    }

    rc = cplat_monotonic_time_now(&now);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    rc = cplat_monotonic_time_difference(&deadline.value, &now, &remaining);
    if (rc != CPLAT_OK)
    {
        return rc;
    }

    if (remaining.tv_sec < 0)
    {
        remaining = cplat_timespan_zero();
    }

    *remaining_out = remaining;
    return CPLAT_OK;
}

/* Doxygen コメントは、ヘッダーに記載 */

int pos_ipc_timespan_to_wait_ms(cplat_timespan timeout)
{
    int64_t milliseconds;
    int64_t fraction_ms;

    /* poll/WSAPoll と IOCP は整数ミリ秒単位で待ち時間を受け取る。端数を切り上げ、要求時間より早い期限切れを防ぐ。 */
    /* see: https://man7.org/linux/man-pages/man2/poll.2.html */
    /* see: https://learn.microsoft.com/en-us/windows/win32/api/winsock2/nf-winsock2-wsapoll */
    /* see: https://learn.microsoft.com/en-us/windows/win32/api/ioapiset/nf-ioapiset-getqueuedcompletionstatus */
    if (cplat_timespan_is_infinity(timeout))
    {
        return -1;
    }

    if ((timeout.tv_sec < 0) || (timeout.tv_nsec < 0) || (timeout.tv_nsec >= 1000000000))
    {
        return 0;
    }

    if (timeout.tv_sec > (INT_MAX / 1000))
    {
        return INT_MAX;
    }

    milliseconds = timeout.tv_sec * 1000;
    fraction_ms = (timeout.tv_nsec + 999999) / 1000000;
    if (milliseconds > INT_MAX - fraction_ms)
    {
        return INT_MAX;
    }

    return (int)(milliseconds + fraction_ms);
}

/* Doxygen コメントは、ヘッダーに記載 */

int pos_ipc_deadline_remaining_ms(pos_ipc_deadline deadline)
{
    cplat_timespan remaining;

    if (pos_ipc_deadline_remaining(deadline, &remaining) != CPLAT_OK)
    {
        return 0;
    }

    return pos_ipc_timespan_to_wait_ms(remaining);
}
