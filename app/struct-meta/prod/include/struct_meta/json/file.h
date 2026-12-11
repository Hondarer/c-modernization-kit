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
     *
     *  既存のファイルは上書きします。末尾に改行がない場合は、改行を 1 つ付けて書き出します。\n
     *  変換に失敗した場合は、ファイルを作成しません。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_json_file_save(const struct_meta_descriptor *descriptor,
                                                                      const void *instance, const char *path);

    /**
     *  @brief          JSON テキスト ファイルを読み込み、構造体インスタンスへ復元します。
     *  @param[in]      descriptor    構造体の記述子です。NULL を渡してはなりません。
     *  @param[in]      path          読み込むファイルのパスです。NULL を渡してはなりません。
     *  @param[out]     instance_out  復元先の構造体インスタンスです。NULL を渡してはなりません。
     *
     *  復元に失敗した場合は、@p instance_out の一部のフィールドだけが更新されている場合があります。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_json_file_load(const struct_meta_descriptor *descriptor,
                                                                      const char *path, void *instance_out);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* STRUCT_META_JSON_FILE_H */
