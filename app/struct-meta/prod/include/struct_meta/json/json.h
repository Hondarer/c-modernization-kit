/**
 *******************************************************************************
 *  @file           json.h
 *  @brief          構造体と cJSON オブジェクトを相互変換します。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#ifndef STRUCT_META_JSON_H
#define STRUCT_META_JSON_H

#include <cJSON.h>
#include <cJSON_PatchCheck.h>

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
     *  @brief          構造体インスタンスを cJSON オブジェクトへ変換します。
     *  @param[in]      descriptor  構造体の記述子です。NULL を渡してはなりません。
     *  @param[in]      instance    変換元の構造体インスタンスです。NULL を渡してはなりません。
     *  @param[out]     json_out    生成した cJSON オブジェクトの格納先です。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、引数不正時は @c CPLAT_ERR_INVALID_ARGUMENT 、
     *                  記述子不正時は @c CPLAT_ERR_CORRUPT_DESCRIPTOR 、
     *                  確保に失敗した場合は @c CPLAT_ERR_OUT_OF_MEMORY 、
     *                  char 配列に終端 NUL がない場合は @c CPLAT_ERR_INVALID_ENCODING 、
     *                  要素の幅が型と一致しない場合は @c CPLAT_ERR_UNSUPPORTED を返します。
     *
     *  @c json.ignore 属性を持つフィールドは出力しません。@c json.name 属性がある場合は、
     *  その値を JSON のキーにします。\n
     *  成功したときは、@p json_out の値を @c cjson_app_cJSON_Delete で解放してください。
     *  引数不正以外で失敗したときは、@p json_out へ NULL を格納します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  同一 @p instance への書き込みとは、同時に呼び出さないでください。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照するため、索引を更新する操作とは同時に呼び出さないでください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_json_encode(const struct_meta_descriptor *descriptor,
                                                                   const void *instance, cJSON **json_out);

    /**
     *  @brief          cJSON オブジェクトの内容を構造体インスタンスへ復元します。
     *  @param[in]      descriptor    構造体の記述子です。NULL を渡してはなりません。
     *  @param[in]      json          復元元の cJSON オブジェクトです。NULL を渡してはなりません。
     *  @param[out]     instance_out  復元先の構造体インスタンスです。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、引数不正時と JSON の型または配列の要素数が不正な場合は
     *                  @c CPLAT_ERR_INVALID_ARGUMENT 、記述子不正時は @c CPLAT_ERR_CORRUPT_DESCRIPTOR 、
     *                  @c json.required 属性のキーがない場合は @c CPLAT_ERR_MISSING_REQUIRED 、
     *                  値が範囲外の場合は @c CPLAT_ERR_OUT_OF_RANGE 、
     *                  char 配列に収まらない場合は @c CPLAT_ERR_BUFFER_TOO_SMALL を返します。
     *
     *  JSON に存在しないキーのフィールドは変更しません。@c json.ignore 属性を持つフィールドは読み込みません。\n
     *  失敗した場合は、@p instance_out の一部のフィールドだけが更新されている場合があります。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  同一 @p instance_out への同時の操作、または同一 @p json への書き込みとは、同時に呼び出さないでください。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照するため、索引を更新する操作とは同時に呼び出さないでください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_json_decode(const struct_meta_descriptor *descriptor,
                                                                   const cJSON *json, void *instance_out);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* STRUCT_META_JSON_H */
