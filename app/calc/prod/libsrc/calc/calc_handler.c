/**
 *******************************************************************************
 *  @file           calc_handler.c
 *  @brief          演算種別に基づいて適切な計算関数を呼び出すハンドラーを提供します。
 *  @author         c-modernization-kit sample team
 *  @date           2025/11/22
 *  @version        1.0.0
 *
 *  @copyright      Copyright (C) CompanyName, Ltd. 2025. All rights reserved.
 *
 *******************************************************************************
 */

#include <calc/calc_spec.h>
#include <calcbase/calcbase_spec.h>
#include <stddef.h>

/* Doxygen コメントは、宣言に記載 */

int calc_handler(const calc_kind kind, const int a, const int b, int *result)
{
    if (result == NULL)
    {
        return CALC_ERR_INVALID_ARGUMENT;
    }

    switch (kind)
    {
    case CALC_KIND_ADD:
        return calcbase_add(a, b, result);
    case CALC_KIND_SUBTRACT:
        return calcbase_subtract(a, b, result);
    case CALC_KIND_MULTIPLY:
        return calcbase_multiply(a, b, result);
    case CALC_KIND_DIVIDE:
        return calcbase_divide(a, b, result);
    default:
        return CALC_ERR_INVALID_ARGUMENT;
    }
}
