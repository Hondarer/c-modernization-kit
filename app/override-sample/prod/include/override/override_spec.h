/**
 *******************************************************************************
 *  @file           override_spec.h
 *  @brief          動的リンク用 override ライブラリの API を公開します。
 *  @author         c-modernization-kit sample team
 *  @date           2026/02/21
 *  @version        1.0.0
 *
 *  このライブラリは libbase から動的にロードされ、
 *  差し替え処理を実行するオーバーライド関数を提供します。
 *
 *  @copyright      Copyright (C) CompanyName, Ltd. 2026. All rights reserved.
 *
 *  @hideincludedbygraph
 *
 *******************************************************************************
 */

/*
 * このヘッダーは多数のソース ファイルから参照されるため、
 * @hideincludedbygraph によって "Included by" グラフを無効にする。
 */

#ifndef OVERRIDE_SPEC_H
#define OVERRIDE_SPEC_H

#include <base/base_const.h>
#include <override/override_export.h>

/**
 *  @ingroup        OVERRIDE_PUBLIC_API
 *  @{
 */

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    /**
     *  @brief          base_calc の差し替え実装として積を計算します。
     *  @param[in]      a 第一オペランド。
     *  @param[in]      b 第二オペランド。
     *  @param[out]     result 計算結果を格納するポインター。NULL を渡してはなりません。
     *  @return         成功時は @ref BASE_OK を返します。
     *  @return         @p result が NULL の場合は @ref BASE_ERR_INVALID_ARGUMENT を返します。
     *
     *                  シグネチャは @ref base_calc_fn に合わせます。\n
     *                  libbase の base_calc から動的にロードされ、呼び出されます。\n
     *                  a * b を計算して @p result に格納します。\n
     *                  処理の内容を標準出力へ 1 行出力します。
     *
     *  @par            使用例
        @code{.c}
         int result;
         if (override_calc(1, 2, &result) == BASE_OK)
         {
             base_console_output("result: %d\n", result);  // 出力: result: 2
         }
        @endcode
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  本関数自体は共有状態を持ちませんが、標準出力への出力順序は呼び出しごとに前後します。また、同一の @p result への同時書き込みは呼び出し側で避けてください。\n
     *  base_calc() から呼ばれる場合は、base_calc() のスレッド セーフの条件に従ってください。
     */
    BASE_EXT_EXPORT extern int BASE_EXT_API override_calc(int a, int b, int *result);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* OVERRIDE_SPEC_H */
