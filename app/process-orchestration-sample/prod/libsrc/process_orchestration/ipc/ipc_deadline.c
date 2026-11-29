/**
 *******************************************************************************
 *  @file           ipc_deadline.c
 *  @brief          タイムアウト指定から期限の時刻を計算し、残り時間を求めます。
 *  @author         Tetsuo Honda
 *  @date           2026/11/29
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <process_orchestration/ipc_transport.h>

#include <cplat/base/wait.h>
#include <cplat/clock/clock.h>
#include <stdint.h>

/**
 *  @brief          単調時計の現在時刻 [ms] を返します。
 *  @return         単調時計の現在時刻 [ms] を返します。
 */
static uint64_t now_monotonic_ms(void);

/* Doxygen コメントは、宣言に記載 */

uint64_t pos_ipc_deadline_from_timeout(int timeout_ms)
{
    if (timeout_ms == CPLAT_WAIT_FOREVER)
    {
        return POS_IPC_DEADLINE_NONE;
    }

    if (timeout_ms == CPLAT_NO_WAIT)
    {
        return now_monotonic_ms();
    }

    return now_monotonic_ms() + (uint64_t)timeout_ms;
}

/* Doxygen コメントは、宣言に記載 */

int pos_ipc_deadline_remaining_ms(uint64_t deadline_ms)
{
    uint64_t now;
    uint64_t remaining;

    if (deadline_ms == POS_IPC_DEADLINE_NONE)
    {
        return -1;
    }

    now = now_monotonic_ms();
    if (now >= deadline_ms)
    {
        return 0;
    }

    remaining = deadline_ms - now;

    return (remaining > (uint64_t)INT32_MAX) ? INT32_MAX : (int)remaining;
}

/* Doxygen コメントは、宣言に記載 */

static uint64_t now_monotonic_ms(void)
{
    uint64_t ms = 0U;
    (void)cplat_clock_get_monotonic_ms(&ms);

    return ms;
}
