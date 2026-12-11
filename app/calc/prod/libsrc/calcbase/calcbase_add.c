/**
 *******************************************************************************
 *  @file           calcbase_add.c
 *  @brief          2 つの整数を加算する calcbase_add 関数を提供します。
 *  @author         c-modernization-kit sample team
 *  @date           2025/11/22
 *  @version        1.0.0
 *
 *  @copyright      Copyright (C) CompanyName, Ltd. 2025. All rights reserved.
 *
 *******************************************************************************
 */

#include <calcbase/calcbase_spec.h>
#include <stddef.h>
#include <limits.h>

/* Doxygen コメントは、宣言に記載 */

int calcbase_add(const int a, const int b, int *result)
{
    if (result == NULL)
    {
        return CALC_ERR_INVALID_ARGUMENT;
    }

    if (((b > 0) && (a > (INT_MAX - b))) || ((b < 0) && (a < (INT_MIN - b))))
    {
        return CALC_ERR_INVALID_ARGUMENT;
    }

    *result = a + b;

    return CALC_OK;
}
