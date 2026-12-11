/**
 *******************************************************************************
 *  @file           access.h
 *  @brief          メタデータを使って構造体のフィールドと要素へアクセスします。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#ifndef STRUCT_META_ACCESS_H
#define STRUCT_META_ACCESS_H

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
     *  @brief          インデックスでフィールドを取得します。
     *  @param[in]      descriptor   構造体記述子です。NULL を渡してはなりません。
     *  @param[in]      index        インデックスです。
     *  @param[out]     field_out    取得結果の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、インデックスが範囲外の場合は @c CPLAT_ERR_OUT_OF_RANGE 、
     *                  引数不正時は @c CPLAT_ERR_INVALID_ARGUMENT 、記述子不正時は対応するエラー コードを返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照します。\n
     *  索引を更新する操作 (@ref struct_meta_index_register 、@ref struct_meta_index_unregister 、カタログの作成と破棄、
     *  生成コードによるカタログの初回取得) と同時に呼び出さない場合は、同時に実行できます。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_descriptor_get_field(const struct_meta_descriptor *descriptor,
                                                                            size_t index,
                                                                            const struct_meta_field **field_out);

    /**
     *  @brief          名前でフィールドを検索します。
     *  @param[in]      descriptor   構造体記述子です。NULL を渡してはなりません。
     *  @param[in]      name         フィールド名です。NULL を渡してはなりません。
     *  @param[out]     field_out    取得結果の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、未検出時は @c CPLAT_ERR_NOT_FOUND 、引数不正時は
     *                  @c CPLAT_ERR_INVALID_ARGUMENT 、記述子不正時は対応するエラー コードを返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照します。\n
     *  索引を更新する操作 (@ref struct_meta_index_register 、@ref struct_meta_index_unregister 、カタログの作成と破棄、
     *  生成コードによるカタログの初回取得) と同時に呼び出さない場合は、同時に実行できます。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_descriptor_find_field(const struct_meta_descriptor *descriptor,
                                                                             const char *name,
                                                                             const struct_meta_field **field_out);

    /**
     *  @brief          構造体記述子の属性を検索します。
     *  @param[in]      descriptor   構造体記述子です。NULL を渡してはなりません。
     *  @param[in]      key          属性キーです。NULL を渡してはなりません。
     *  @param[out]     attribute_out 検索結果です。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、未検出時は @c CPLAT_ERR_NOT_FOUND 、引数不正時は
     *                  @c CPLAT_ERR_INVALID_ARGUMENT 、記述子不正時は対応するエラー コードを返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照します。\n
     *  索引を更新する操作 (@ref struct_meta_index_register 、@ref struct_meta_index_unregister 、カタログの作成と破棄、
     *  生成コードによるカタログの初回取得) と同時に呼び出さない場合は、同時に実行できます。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_descriptor_find_attribute(
        const struct_meta_descriptor *descriptor, const char *key, const struct_meta_attribute **attribute_out);

    /**
     *  @brief          フィールドの属性を検索します。
     *  @param[in]      field          フィールドです。NULL を渡してはなりません。
     *  @param[in]      key            属性キーです。NULL を渡してはなりません。
     *  @param[out]     attribute_out  取得結果の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、未検出時は @c CPLAT_ERR_NOT_FOUND 、引数不正時は
     *                  @c CPLAT_ERR_INVALID_ARGUMENT を返します。
     *
     *  @par            スレッド セーフ
     *  本関数はスレッド セーフです。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_field_find_attribute(
        const struct_meta_field *field, const char *key, const struct_meta_attribute **attribute_out);

    /**
     *  @brief          配列要素を取得します。
     *  @param[in]      field        フィールドです。NULL を渡してはなりません。
     *  @param[in]      instance     親構造体のインスタンスです。NULL を渡してはなりません。返す要素のアドレスを通して、呼び出し元が書き換えられます。
     *  @param[in]      index        インデックスです。0 以上、@p field の element_count 未満を指定します。
     *  @param[out]     element_out  取得結果の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、引数不正時は @c CPLAT_ERR_INVALID_ARGUMENT 、@p index が範囲外の場合は @c CPLAT_ERR_OUT_OF_RANGE を返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  異なる @p instance に対する操作は同時に実行できます。\n
     *  同一 @p instance に対する操作は、呼び出し側で直列化してください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_field_get_element(const struct_meta_field *field, void *instance,
                                                                         size_t index, void **element_out);

    /**
     *  @brief          読み取り専用の配列要素を取得します。
     *  @param[in]      field        フィールドです。NULL を渡してはなりません。
     *  @param[in]      instance     親構造体のインスタンスです。NULL を渡してはなりません。
     *  @param[in]      index        インデックスです。0 以上、@p field の element_count 未満を指定します。
     *  @param[out]     element_out  取得結果の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、引数不正時は @c CPLAT_ERR_INVALID_ARGUMENT 、@p index が範囲外の場合は @c CPLAT_ERR_OUT_OF_RANGE を返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  異なる @p instance に対する操作は同時に実行できます。\n
     *  同一 @p instance に対する操作は、呼び出し側で直列化してください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_field_get_const_element(const struct_meta_field *field,
                                                                               const void *instance, size_t index,
                                                                               const void **element_out);

    /**
     *  @brief          パスを変更可能な値へ解決します。
     *  @param[in]      descriptor   構造体記述子です。NULL を渡してはなりません。
     *  @param[in]      instance     構造体インスタンスです。NULL を渡してはなりません。返す値のアドレスを通して、呼び出し元が書き換えられます。
     *  @param[in]      path         パス文字列です。NULL と空文字列を渡してはなりません。
     *  @param[out]     field_out    終端フィールドの格納先。NULL を渡せます。
     *  @param[out]     value_out    終端値の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、未検出時は @c CPLAT_ERR_NOT_FOUND 、引数不正時は
     *                  @c CPLAT_ERR_INVALID_ARGUMENT 、インデックスが範囲外の場合は @c CPLAT_ERR_OUT_OF_RANGE 、
     *                  記述子不正時は対応するエラー コードを返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  異なる @p instance に対する操作は同時に実行できます。\n
     *  同一 @p instance に対する操作は、呼び出し側で直列化してください。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照するため、
     *  索引を更新する操作 (@ref struct_meta_index_register 、@ref struct_meta_index_unregister 、カタログの作成と破棄、
     *  生成コードによるカタログの初回取得) とは同時に呼び出さないでください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_path_resolve(const struct_meta_descriptor *descriptor,
                                                                    void *instance, const char *path,
                                                                    const struct_meta_field **field_out,
                                                                    void **value_out);

    /**
     *  @brief          パスを読み取り専用の値へ解決します。
     *  @param[in]      descriptor   構造体記述子です。NULL を渡してはなりません。
     *  @param[in]      instance     構造体インスタンスです。NULL を渡してはなりません。
     *  @param[in]      path         パス文字列です。NULL と空文字列を渡してはなりません。
     *  @param[out]     field_out    終端フィールドの格納先。NULL を渡せます。
     *  @param[out]     value_out    終端値の格納先。NULL を渡してはなりません。
     *  @return         成功時は @c CPLAT_OK 、未検出時は @c CPLAT_ERR_NOT_FOUND 、引数不正時は
     *                  @c CPLAT_ERR_INVALID_ARGUMENT 、インデックスが範囲外の場合は @c CPLAT_ERR_OUT_OF_RANGE 、
     *                  記述子不正時は対応するエラー コードを返します。
     *
     *  @par            スレッド セーフ
     *  本関数は条件付きスレッド セーフです。\n
     *  異なる @p instance に対する操作は同時に実行できます。\n
     *  同一 @p instance に対する操作は、呼び出し側で直列化してください。\n
     *  記述子の索引 (@ref struct_meta_index_register) を参照するため、
     *  索引を更新する操作 (@ref struct_meta_index_register 、@ref struct_meta_index_unregister 、カタログの作成と破棄、
     *  生成コードによるカタログの初回取得) とは同時に呼び出さないでください。
     */
    STRUCT_META_EXPORT int STRUCT_META_API struct_meta_path_resolve_const(const struct_meta_descriptor *descriptor,
                                                                          const void *instance, const char *path,
                                                                          const struct_meta_field **field_out,
                                                                          const void **value_out);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* STRUCT_META_ACCESS_H */
