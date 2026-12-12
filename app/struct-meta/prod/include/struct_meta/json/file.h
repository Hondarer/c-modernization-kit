/**
 *******************************************************************************
 *  @file           file.h
 *  @brief          構造体と JSON テキスト ファイルを相互変換します。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#ifndef STRUCT_META_JSON_FILE_H
#define STRUCT_META_JSON_FILE_H

#include <struct_meta/meta/meta.h>

/**
 *  @addtogroup STRUCT_META_PUBLIC_API
 *  @{
 */

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    /**
     *  @brief          構造体インスタンスを JSON テキスト ファイルへ保存します。
     *  @param[in]      descriptor  構造体の記述子です。NULL を渡してはなりません。
     *  @param[in]      instance    保存する構造体インスタンスです。NULL を渡してはなりません。
     *  @param[in]      path        保存先のファイルのパスです。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、引数不正時は @c CPLAT_ERR_INVALID_ARGUMENT 、
     *                  JSON 変換に失敗した場合は `struct_meta_json_encode()` の結果コード、
     *                  メモリ確保に失敗した場合は @c CPLAT_ERR_OUT_OF_MEMORY 、
     *                  ファイルを開けない場合は `cplat_fopen()` の詳細エラーの結果コード (`cplat_error.result`)、
     *                  書き出し長が表現範囲を超える場合は @c CPLAT_ERR_OUT_OF_RANGE 、
     *                  書き込みまたは閉じる処理に失敗した場合は @c CPLAT_ERR_UNKNOWN を返します。
     *
     *  既存のファイルは上書きします。末尾に改行がない場合は、改行を 1 つ付けて書き出します。\n
     *  変換に失敗した場合は、ファイルを作成しません。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  同一 @p instance への書き込み、または同一 @p path のファイルへの同時の書き込みとは、同時に呼び出さないでください。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照するため、索引を更新する操作とは同時に呼び出さないでください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_json_file_save(const struct_meta_descriptor *descriptor,
                                                                      const void *instance, const char *path);

    /**
     *  @brief          JSON テキスト ファイルを読み込み、構造体インスタンスへ復元します。
     *  @param[in]      descriptor    構造体の記述子です。NULL を渡してはなりません。
     *  @param[in]      path          読み込むファイルのパスです。NULL を渡してはなりません。
     *  @param[out]     instance_out  復元先の構造体インスタンスです。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、引数不正時または JSON 構文不正時は @c CPLAT_ERR_INVALID_ARGUMENT 、
     *                  ファイルを開けない場合は `cplat_fopen()` の詳細エラーの結果コード (`cplat_error.result`)、
     *                  ファイルの読み込みまたはシークに失敗した場合は @c CPLAT_ERR_UNKNOWN 、
     *                  メモリ確保に失敗した場合は @c CPLAT_ERR_OUT_OF_MEMORY 、
     *                  JSON 復元に失敗した場合は `struct_meta_json_decode()` の結果コードを返します。
     *
     *  復元に失敗した場合は、@p instance_out の一部のフィールドだけが更新されている場合があります。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  同一 @p instance_out への同時の操作、または同一 @p path のファイルへの同時の書き込みとは、同時に呼び出さないでください。\n
     *  JSON の解析はスレッドごとに独立した状態を使うため、ほかの解析と並行に実行できます。この並行実行は、cJSON のパッチ 0003 の適用に依存します。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照するため、索引を更新する操作とは同時に呼び出さないでください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_json_file_load(const struct_meta_descriptor *descriptor,
                                                                      const char *path, void *instance_out);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* STRUCT_META_JSON_FILE_H */
