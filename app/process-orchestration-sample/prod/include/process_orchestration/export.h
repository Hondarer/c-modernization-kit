/**
 *******************************************************************************
 *  @file           export.h
 *  @brief          process-orchestration-sample ライブラリのシンボル公開マクロを定義します。
 *  @author         Tetsuo Honda
 *  @date           2026/11/27
 *  @version        1.0.0
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *  @hideincludedbygraph
 *
 *******************************************************************************
 */

#ifndef PROCESS_ORCHESTRATION_EXPORT_H
#define PROCESS_ORCHESTRATION_EXPORT_H

#include <cplat/base/platform.h>

#if defined(PLATFORM_WINDOWS)
    #if defined(POS_SHARED)
        #if defined(POS_EXPORTS)
            /** @brief 共有ライブラリのシンボル公開制御マクロです。Windows の DLL ビルドでは `__declspec(dllexport)` に展開されます。 */
            #define POS_EXPORT __declspec(dllexport)
        #else /* !POS_EXPORTS */
            /** @brief 共有ライブラリのシンボル公開制御マクロです。Windows の DLL 利用側では `__declspec(dllimport)` に展開されます。 */
            #define POS_EXPORT __declspec(dllimport)
        #endif /* POS_EXPORTS */
    #else      /* !POS_SHARED */
        /** @brief 共有ライブラリのシンボル公開制御マクロです。Windows の静的リンクでは空に展開されます。 */
        #define POS_EXPORT
    #endif /* POS_SHARED */
    /** @brief 呼び出し規約マクロです。Windows 環境では `__cdecl` 呼び出し規約を指定します。 */
    #define POS_API __cdecl
#else /* !PLATFORM_WINDOWS */
    #if defined(POS_SHARED)
        /** @brief 共有ライブラリのシンボル公開制御マクロです。Linux の共有ライブラリでは `__attribute__((visibility("default")))` に展開されます。 */
        #define POS_EXPORT __attribute__((visibility("default")))
    #else /* !POS_SHARED */
        /** @brief 共有ライブラリのシンボル公開制御マクロです。Linux の静的リンクでは空に展開されます。 */
        #define POS_EXPORT
    #endif /* POS_SHARED */
    /** @brief 呼び出し規約マクロです。Linux (非 Windows) 環境では空に展開されます。 */
    #define POS_API
#endif /* PLATFORM_WINDOWS */

#endif /* PROCESS_ORCHESTRATION_EXPORT_H */
