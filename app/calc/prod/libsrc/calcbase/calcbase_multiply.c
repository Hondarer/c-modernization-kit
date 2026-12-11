/**
 *******************************************************************************
 *  @file           calcbase_multiply.c
 *  @brief          2 つの整数を乗算する calcbase_multiply 関数を提供します。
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

int calcbase_multiply(const int a, const int b, int *result)
{
    if (result == NULL)
    {
        return CALC_ERR_INVALID_ARGUMENT;
    }

    if (a > 0)
    {
        if (b > 0)
        {
            if (a > (INT_MAX / b))
            {
                return CALC_ERR_INVALID_ARGUMENT;
            }
        }
        else if (b < 0)
        {
            if (b < (INT_MIN / a))
            {
                return CALC_ERR_INVALID_ARGUMENT;
            }
        }
    }
    else if (a < 0)
    {
        if (b > 0)
        {
            if (a < (INT_MIN / b))
            {
                return CALC_ERR_INVALID_ARGUMENT;
            }
        }
        else if (b < 0)
        {
            if (a < (INT_MAX / b))
            {
                return CALC_ERR_INVALID_ARGUMENT;
            }
        }
    }

    *result = a * b;

    return CALC_OK;
}
