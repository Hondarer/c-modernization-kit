/**
 *******************************************************************************
 *  @file           diagnostic.c
 *  @brief          解析と記述子構築が使う診断の書き込みを実装します。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <struct_meta/parse/diagnostic.h>

#include <stdarg.h>
#include <stdio.h>

/* Doxygen コメントは、宣言に記載 */

void struct_meta_internal_diagnostic_clear(struct_meta_diagnostic *diagnostic)
{
    if (diagnostic == NULL)
    {
        return;
    }

    diagnostic->line = 0;
    diagnostic->message[0] = '\0';
}

/* Doxygen コメントは、宣言に記載 */

void struct_meta_internal_diagnose(struct_meta_diagnostic *diagnostic, int line,
                                   CPLAT_PRINTF_FORMAT_STRING const char *format, ...)
{
    if ((diagnostic == NULL) || (format == NULL))
    {
        return;
    }

    /* 最初の 1 件だけを残す。後続は最初の診断の波及であることが多い。 */
    if (diagnostic->message[0] != '\0')
    {
        return;
    }

    va_list args;
    va_start(args, format);

    /* 診断の文面は固定長の配列に収め、収まらない分の切り詰めを許容するため、戻り値は明示的に破棄する。 */
    (void)vsnprintf(diagnostic->message, sizeof(diagnostic->message), format, args);
    va_end(args);

    diagnostic->line = line;
}
