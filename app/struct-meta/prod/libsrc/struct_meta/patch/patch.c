/**
 *******************************************************************************
 *  @file           patch.c
 *  @brief          記述子の階層をメニュー形式で辿り、対話形式で構造体インスタンスの値を編集します。
 *  @author         Tetsuo Honda
 *  @date           2026/08/16
 *  @version        1.0.0
 *
 *  `cplat_prompt` (`cplat/prompt/prompt.h`) を使用します。TTY でない場合
 *  (パイプ・リダイレクト等) は `cplat_prompt` 自身が `cplat_line_buffer_read` にフォールバック
 *  するため、本ファイルは対話端末かどうかを意識しません。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <struct_meta/patch/patch.h>

#include <struct_meta/access/access.h>
#include <struct_meta/meta/bytes.h>
#include <struct_meta/meta/integer.h>

#include <cplat/base/result.h>
#include <cplat/crt/stdlib.h>
#include <cplat/prompt/prompt.h>

#include <assert.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 *  @brief          現在位置へ区切り文字と末尾文字列を追加したパスを確保します。
 *  @param[in]      path       現在位置のパスです。
 *  @param[in]      separator  追加する区切り文字です。
 *  @param[in]      suffix     追加する末尾文字列です。
 *  @param[out]     path_out   確保したパスの格納先です。
 *  @return         確保できた場合は @c CPLAT_OK を返します。長さが範囲を超える場合は
 *                  @c CPLAT_ERR_OUT_OF_RANGE 、確保できない場合は @c CPLAT_ERR_OUT_OF_MEMORY を返します。
 */
static int append_path(const char *path, const char *separator, const char *suffix, char **path_out);

/**
 *  @brief          現在位置へフィールド名を追加したパスを確保します。
 *  @param[in]      path        現在位置のパスです。
 *  @param[in]      field_name  追加するフィールド名です。
 *  @param[out]     path_out    確保したパスの格納先です。
 *  @return         `append_path` の結果コードを返します。
 */
static int append_field_path(const char *path, const char *field_name, char **path_out);

/**
 *  @brief          現在位置へ配列インデックスを追加したパスを確保します。
 *  @param[in]      path      現在位置のパスです。
 *  @param[in]      index     追加する配列インデックスです。
 *  @param[out]     path_out  確保したパスの格納先です。
 *  @return         添字の文字列が収まらない場合は @c CPLAT_ERR_OUT_OF_RANGE 、それ以外は
 *                  `append_path` の結果コードを返します。
 */
static int append_index_path(const char *path, size_t index, char **path_out);

/**
 *  @brief          フィールド 1 個分の現在値を、一覧表示用に短く整形します。
 *  @param[in]      kind              フィールドの種別です。
 *  @param[in]      field_ptr         フィールドの値です。
 *  @param[in]      element_size      整数として読むときの幅 [byte] です。
 *  @param[in]      char_buffer_size  文字配列で NUL を探す範囲の大きさ [byte] です。
 *  @param[out]     dest              整形した文字列の格納先です。
 *  @param[in]      dest_size         @p dest の大きさ [byte] です。
 */
static void format_scalar_value(struct_meta_field_kind kind, const unsigned char *field_ptr, size_t element_size,
                                size_t char_buffer_size, char *dest, size_t dest_size);

/**
 *  @brief          入力行を int へ変換します。空行は「変更なし」を表す @c CPLAT_ERR_EOF を返します。
 *  @param[in]      text       変換する入力行です。
 *  @param[out]     value_out  変換した値の格納先です。
 *  @return         変換できた場合は @c CPLAT_OK 、空行の場合は @c CPLAT_ERR_EOF 、
 *                  数値として解釈できない場合は @c CPLAT_ERR_INVALID_INTEGER を返します。
 */
static int parse_int(const char *text, int *value_out);

/**
 *  @brief          現在位置のメンバー名からフィールドを検索します。
 *  @param[in]      descriptor  検索する構造体の記述子です。
 *  @param[in]      name        現在位置のメンバー名です。
 *  @param[out]     field_out   見つかったフィールドの格納先です。
 *  @return         見つかった場合は @c CPLAT_OK 、見つからない場合は @c CPLAT_ERR_NOT_FOUND 、
 *                  引数が不正な場合は @c CPLAT_ERR_INVALID_ARGUMENT を返します。
 *
 *  最初に一致したフィールドを返します。同名のフィールドは
 *  @ref struct_meta_descriptor_validate が拒否するため、公開の入口からは届きません。
 */
static int find_field_by_name(const struct_meta_descriptor *descriptor, const char *name,
                              const struct_meta_field **field_out);

/**
 *  @brief          符号付き整数フィールド用に、入力行を @c int64_t として解釈します。
 *  @param[in]      text       解釈する入力行です。
 *  @param[out]     value_out  解釈した値の格納先です。
 *  @return         解釈できた場合は @c CPLAT_OK 、空行の場合は @c CPLAT_ERR_EOF 、
 *                  解釈できない場合は @c CPLAT_ERR_INVALID_INTEGER を返します。
 *
 *  幅ごとの範囲検査は @ref struct_meta_internal_integer_store_signed が行うため、
 *  ここでは @c int64_t に収まるかだけを判定します。
 */
static int parse_signed_integer(const char *text, int64_t *value_out);

/**
 *  @brief          符号なし整数フィールド用に、入力行を @c uint64_t として解釈します。
 *  @param[in]      text       解釈する入力行です。
 *  @param[out]     value_out  解釈した値の格納先です。
 *  @return         解釈できた場合は @c CPLAT_OK 、空行の場合は @c CPLAT_ERR_EOF 、
 *                  解釈できない場合は @c CPLAT_ERR_INVALID_INTEGER を返します。
 *
 *  幅ごとの範囲検査は @ref struct_meta_internal_integer_store_unsigned が行うため、
 *  ここでは @c uint64_t に収まるかだけを判定します。
 */
static int parse_unsigned_integer(const char *text, uint64_t *value_out);
static int parse_double(const char *text, double *value_out);

/**
 *  @brief          スカラー フィールド 1 個分の値を対話入力で書き換えます。
 *  @param[in]      prompt     対話入力に使うプロンプトです。
 *  @param[in]      field      書き換えるフィールドです。
 *  @param[in,out]  field_ptr  フィールドの値です。入力に応じて書き換えます。
 *  @param[in]      path       表示する現在位置のパスです。
 *  @return         @c CPLAT_OK (書き換えた)、@c CPLAT_ERR_EOF (空行、変更なしで戻る)、
 *                  それ以外は @p prompt からのエラー。
 */
static int patch_scalar(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *field_ptr,
                        const char *path);
static int patch_hex_array(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *field_ptr,
                           const char *path);

/**
 *  @brief          フィールド 1 要素分 (配列要素、またはネスト構造体) を編集します。
 *  @param[in]      prompt    対話入力に使うプロンプトです。
 *  @param[in]      field     編集するフィールドです。
 *  @param[in,out]  elem_ptr  要素の値です。入力に応じて書き換えます。
 *  @param[in]      path      表示する現在位置のパスです。
 *  @return         編集できた場合、または変更せずに戻った場合は @c CPLAT_OK 、失敗した場合は対応する結果コードを返します。
 */
static int patch_element(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *elem_ptr,
                         const char *path);

/**
 *  @brief          配列フィールドの要素インデックスをメニュー形式で選択させ、選択した要素を編集します。
 *  @param[in]      prompt     対話入力に使うプロンプトです。
 *  @param[in]      field      編集する配列フィールドです。
 *  @param[in,out]  field_ptr  配列の値です。入力に応じて書き換えます。
 *  @param[in]      path       表示する現在位置のパスです。
 *  @return         要素の選択を終えて戻る場合は @c CPLAT_OK 、失敗した場合は対応する結果コードを返します。
 */
static int patch_array_field(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *field_ptr,
                             const char *path);

/**
 *  @brief          構造体インスタンス 1 個分のフィールド一覧をメニュー形式で辿ります。
 *  @param[in]      prompt  対話入力に使うプロンプトです。
 *  @param[in]      desc    辿る構造体の記述子です。
 *  @param[in,out]  base    構造体インスタンスの先頭です。入力に応じて書き換えます。
 *  @param[in]      path    表示する現在位置のパスです。
 *  @return         フィールドの選択を終えて戻る場合は @c CPLAT_OK 、失敗した場合は対応する結果コードを返します。
 *
 *  フィールドは番号または現在位置のメンバー名の完全一致で選択できます。
 */
static int patch_struct(cplat_prompt *prompt, const struct_meta_descriptor *desc, unsigned char *base,
                        const char *path);

/**
 *  @brief          検査済みのパスで、終端フィールドの配列インデックスが指定されているかを返します。
 *  @param[in]      path  検査するパスです。
 *  @return         指定されている場合は 1、指定されていない場合は 0 を返します。
 */
static int path_has_terminal_index(const char *path);

/**
 *  @brief          プロンプトを作成し、指定されたフィールドまたは配列を編集します。
 *  @param[in]      field       編集するフィールドです。
 *  @param[in,out]  value       編集する値です。入力に応じて書き換えます。
 *  @param[in]      path        表示する現在位置のパスです。
 *  @param[in]      edit_array  配列の要素を選ばせる場合は 0 以外です。
 *  @param[in]      edit_hex    バイト列を 16 進で編集する場合は 0 以外です。
 *  @return         編集できた場合、または空行で戻った場合は @c CPLAT_OK 、プロンプトを作成できない場合は
 *                  @c CPLAT_ERR_OUT_OF_MEMORY 、それ以外は編集処理の結果コードを返します。
 */
static int patch_target(const struct_meta_field *field, unsigned char *value, const char *path, int edit_array,
                        int edit_hex);

/* Doxygen コメントは、宣言に記載 */

int struct_meta_patch_interactive(const struct_meta_descriptor *desc, void *instance)
{
    if ((desc == NULL) || (instance == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    int ret = struct_meta_descriptor_validate(desc);
    if (ret != CPLAT_OK)
    {
        return ret;
    }

    cplat_prompt *prompt = cplat_prompt_create(NULL);
    if (prompt == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    ret = patch_struct(prompt, desc, (unsigned char *)instance, "");
    cplat_prompt_dispose(prompt);

    if (ret == CPLAT_ERR_EOF)
    {
        return CPLAT_OK;
    }

    return ret;
}

/* Doxygen コメントは、宣言に記載 */

int struct_meta_patch_path_interactive(const struct_meta_descriptor *desc, void *instance, const char *path)
{
    if ((desc == NULL) || (instance == NULL) || (path == NULL) || (path[0] == '\0'))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    const struct_meta_field *field;
    void *value;
    int ret = struct_meta_path_resolve(desc, instance, path, &field, &value);
    if (ret != CPLAT_OK)
    {
        return ret;
    }

    int edit_array = (field->kind != STRUCT_META_FIELD_CHAR_ARRAY) && (field->element_count > 1U) &&
                     (path_has_terminal_index(path) == 0);
    struct_meta_internal_byte_format byte_format;
    ret = struct_meta_internal_field_byte_format(field, &byte_format);
    if (ret != CPLAT_OK)
    {
        return ret;
    }

    int edit_hex = (byte_format == STRUCT_META_INTERNAL_BYTE_FORMAT_HEX) && (path_has_terminal_index(path) == 0);
    ret = patch_target(field, (unsigned char *)value, path, edit_array, edit_hex);

    return ret;
}

/* Doxygen コメントは、宣言に記載 */

static int append_path(const char *path, const char *separator, const char *suffix, char **path_out)
{
    size_t path_length = strlen(path);
    size_t separator_length = strlen(separator);
    size_t suffix_length = strlen(suffix);

    if ((path_length > (SIZE_MAX - separator_length)) ||
        ((path_length + separator_length) > (SIZE_MAX - suffix_length)) ||
        ((path_length + separator_length + suffix_length) == SIZE_MAX))
    {
        return CPLAT_ERR_OUT_OF_RANGE;
    }

    size_t dest_size = path_length + separator_length + suffix_length + 1U;
    char *dest = (char *)malloc(dest_size);
    if (dest == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    memcpy(dest, path, path_length);
    memcpy(dest + path_length, separator, separator_length);
    memcpy(dest + path_length + separator_length, suffix, suffix_length + 1U);
    *path_out = dest;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int append_field_path(const char *path, const char *field_name, char **path_out)
{
    const char *separator;

    if (path[0] == '\0')
    {
        separator = "";
    }
    else
    {
        separator = ".";
    }

    return append_path(path, separator, field_name, path_out);
}

/** 添字の経路 "[N]" を格納する配列の大きさ [byte] です。size_t の 10 進の桁数の上限、括弧 2 文字、終端 NUL を含みます。 */
#define INDEX_PATH_SUFFIX_SIZE ((sizeof(size_t) * 3U) + 3U)

/* Doxygen コメントは、宣言に記載 */

static int append_index_path(const char *path, size_t index, char **path_out)
{
    char suffix[INDEX_PATH_SUFFIX_SIZE];
    int length = snprintf(suffix, sizeof(suffix), "[%zu]", index);
    if ((length < 0) || ((size_t)length >= sizeof(suffix)))
    {
        return CPLAT_ERR_OUT_OF_RANGE;
    }

    return append_path(path, "", suffix, path_out);
}

/* Doxygen コメントは、宣言に記載 */

static void format_scalar_value(struct_meta_field_kind kind, const unsigned char *field_ptr, size_t element_size,
                                size_t char_buffer_size, char *dest, size_t dest_size)
{
    /*
     * 一覧に添える現在値の短い表示であり、収まらない分の切り詰めを許容するため、
     * この関数の snprintf の戻り値は明示的に破棄する。
     */
    switch (kind)
    {
    case STRUCT_META_FIELD_SIGNED_INTEGER:
    {
        int64_t value;

        if (struct_meta_internal_integer_load_signed(field_ptr, element_size, &value) != CPLAT_OK)
        {
            (void)snprintf(dest, dest_size, "?");
            break;
        }

        (void)snprintf(dest, dest_size, "%" PRId64, value);
        break;
    }
    case STRUCT_META_FIELD_UNSIGNED_INTEGER:
    {
        uint64_t value;

        if (struct_meta_internal_integer_load_unsigned(field_ptr, element_size, &value) != CPLAT_OK)
        {
            (void)snprintf(dest, dest_size, "?");
            break;
        }

        (void)snprintf(dest, dest_size, "%" PRIu64, value);
        break;
    }
    case STRUCT_META_FIELD_FLOAT:
    {
        float value;
        memcpy(&value, field_ptr, sizeof(value));
        (void)snprintf(dest, dest_size, "%g", (double)value);
        break;
    }
    case STRUCT_META_FIELD_DOUBLE:
    {
        double value;
        memcpy(&value, field_ptr, sizeof(value));
        (void)snprintf(dest, dest_size, "%g", value);
        break;
    }
    case STRUCT_META_FIELD_CHAR_ARRAY:
        if ((char_buffer_size == 0U) || (memchr(field_ptr, '\0', char_buffer_size) == NULL))
        {
            (void)snprintf(dest, dest_size, "<NUL 終端なし>");
        }
        else
        {
            (void)snprintf(dest, dest_size, "\"%s\"", (const char *)field_ptr);
        }

        break;
    case STRUCT_META_FIELD_STRUCT:
    default:
        (void)snprintf(dest, dest_size, "{...}");
        break;
    }
}

/* Doxygen コメントは、宣言に記載 */

static int parse_int(const char *text, int *value_out)
{
    if (text[0] == '\0')
    {
        return CPLAT_ERR_EOF;
    }

    /* 範囲を超える値も、数値として解釈できない入力と同じ結果コードで通知する。失敗時は格納先を変更しない。 */
    int value = 0;
    if (cplat_parse_int(&value, text, 10) != CPLAT_OK)
    {
        return CPLAT_ERR_INVALID_INTEGER;
    }

    *value_out = value;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int find_field_by_name(const struct_meta_descriptor *descriptor, const char *name,
                              const struct_meta_field **field_out)
{
    if ((descriptor == NULL) || (name == NULL) || (field_out == NULL))
    {
        return CPLAT_ERR_INVALID_ARGUMENT;
    }

    for (size_t i = 0; i < descriptor->field_count; i++)
    {
        if (strcmp(descriptor->fields[i].name, name) == 0)
        {
            *field_out = &descriptor->fields[i];
            return CPLAT_OK;
        }
    }

    *field_out = NULL;

    return CPLAT_ERR_NOT_FOUND;
}

/* Doxygen コメントは、宣言に記載 */

static int parse_signed_integer(const char *text, int64_t *value_out)
{
    if (text[0] == '\0')
    {
        return CPLAT_ERR_EOF;
    }

    /* 範囲を超える値も、数値として解釈できない入力と同じ結果コードで通知する。失敗時は格納先を変更しない。 */
    int64_t value = 0;
    if (cplat_parse_int64(&value, text, 10) != CPLAT_OK)
    {
        return CPLAT_ERR_INVALID_INTEGER;
    }

    *value_out = value;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int parse_unsigned_integer(const char *text, uint64_t *value_out)
{
    if (text[0] == '\0')
    {
        return CPLAT_ERR_EOF;
    }

    /* 負の数と範囲を超える値も、数値として解釈できない入力と同じ結果コードで通知する。失敗時は格納先を変更しない。 */
    uint64_t value = 0U;
    if (cplat_parse_uint64(&value, text, 10) != CPLAT_OK)
    {
        return CPLAT_ERR_INVALID_INTEGER;
    }

    *value_out = value;

    return CPLAT_OK;
}

/*
 * 入力文字列を浮動小数点数 (double) として解釈する。
 * 成功時は CPLAT_OK、空行は CPLAT_ERR_EOF、数値でない場合は CPLAT_ERR_INVALID_INTEGER を返す。
 */
static int parse_double(const char *text, double *value_out)
{
    if (text[0] == '\0')
    {
        return CPLAT_ERR_EOF;
    }

    /* 範囲を超える値も、数値として解釈できない入力と同じ結果コードで通知する。失敗時は格納先を変更しない。 */
    double value = 0.0;
    if (cplat_parse_double(&value, text) != CPLAT_OK)
    {
        return CPLAT_ERR_INVALID_INTEGER;
    }

    *value_out = value;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int patch_scalar(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *field_ptr,
                        const char *path)
{
    cplat_line_buffer line;
    char current[STRUCT_META_SCALAR_TEXT_SIZE];

    cplat_line_buffer_init(&line);
    format_scalar_value(field->kind, field_ptr, field->element_size, field->char_buffer_size, current, sizeof(current));

    /*
     * 入力の誤りの案内は、利用者が画面で確認する対話の表示のため、
     * この関数の printf の戻り値は明示的に破棄する。
     */
    for (;;)
    {
        int ret =
            cplat_prompt_readline_fmt(prompt, &line, "%s (現在値 %s、空行で変更なし)> ", path, current);
        if (ret != CPLAT_OK)
        {
            cplat_line_buffer_dispose(&line);
            return ret;
        }

        if (line.data[0] == '\0')
        {
            cplat_line_buffer_dispose(&line);
            return CPLAT_ERR_EOF;
        }

        switch (field->kind)
        {
        case STRUCT_META_FIELD_SIGNED_INTEGER:
        {
            int64_t value;
            int parse_ret = parse_signed_integer(line.data, &value);
            if (parse_ret != CPLAT_OK)
            {
                (void)printf("整数として解釈できません: %s\n", line.data);
                break;
            }

            parse_ret = struct_meta_internal_integer_store_signed(field_ptr, field->element_size, value);
            if (parse_ret == CPLAT_OK)
            {
                cplat_line_buffer_dispose(&line);
                return CPLAT_OK;
            }

            (void)printf("%zu バイトの符号付き整数で表せません: %s\n", field->element_size, line.data);
            break;
        }
        case STRUCT_META_FIELD_UNSIGNED_INTEGER:
        {
            uint64_t value;
            int parse_ret = parse_unsigned_integer(line.data, &value);
            if (parse_ret != CPLAT_OK)
            {
                (void)printf("符号なし整数として解釈できません: %s\n", line.data);
                break;
            }

            parse_ret = struct_meta_internal_integer_store_unsigned(field_ptr, field->element_size, value);
            if (parse_ret == CPLAT_OK)
            {
                cplat_line_buffer_dispose(&line);
                return CPLAT_OK;
            }

            (void)printf("%zu バイトの符号なし整数で表せません: %s\n", field->element_size, line.data);
            break;
        }
        case STRUCT_META_FIELD_FLOAT:
        {
            double parsed;
            int parse_ret = parse_double(line.data, &parsed);
            if (parse_ret == CPLAT_OK)
            {
                float value = (float)parsed;
                memcpy(field_ptr, &value, sizeof(value));
                cplat_line_buffer_dispose(&line);
                return CPLAT_OK;
            }

            (void)printf("数値として解釈できません: %s\n", line.data);
            break;
        }
        case STRUCT_META_FIELD_DOUBLE:
        {
            double value;
            int parse_ret = parse_double(line.data, &value);
            if (parse_ret == CPLAT_OK)
            {
                memcpy(field_ptr, &value, sizeof(value));
                cplat_line_buffer_dispose(&line);
                return CPLAT_OK;
            }

            (void)printf("数値として解釈できません: %s\n", line.data);
            break;
        }
        case STRUCT_META_FIELD_CHAR_ARRAY:
        {
            size_t text_len = strlen(line.data);
            if ((field->char_buffer_size == 0U) || (text_len >= field->char_buffer_size))
            {
                (void)printf("文字列がバッファー サイズ (%zu バイト) を超えています。\n", field->char_buffer_size);
                break;
            }

            memcpy(field_ptr, line.data, text_len + 1U);
            cplat_line_buffer_dispose(&line);
            return CPLAT_OK;
        }
        case STRUCT_META_FIELD_STRUCT:
        default:
            /* ここには到達しない (呼び出し元がスカラーだけを渡す)。 */
            cplat_line_buffer_dispose(&line);
            return CPLAT_ERR_INVALID_ARGUMENT;
        }
    }
}

/*
 * 16 進数表記のバイト配列フィールドを対話入力で編集する。
 * 書き換えた場合と、空行で変更しない場合は CPLAT_OK を返す。
 * それ以外は、文字列長の計算や入力の結果、CPLAT_ERR_OUT_OF_RANGE、CPLAT_ERR_OUT_OF_MEMORY を返す。
 */
static int patch_hex_array(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *field_ptr,
                           const char *path)
{
    size_t text_size;
    int ret = struct_meta_internal_bytes_hex_text_size(field->element_count, &text_size);
    if (ret != CPLAT_OK)
    {
        return ret;
    }

    char *current = (char *)malloc(text_size);
    cplat_line_buffer line;

    if (current == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    cplat_line_buffer_init(&line);
    ret = struct_meta_internal_bytes_to_hex(field_ptr, field->element_count, current, text_size);
    while (ret == CPLAT_OK)
    {
        ret = cplat_prompt_readline_fmt(prompt, &line, "%s (現在値 %s、空行で変更なし)> ", path, current);
        if ((ret != CPLAT_OK) || (line.data[0] == '\0'))
        {
            break;
        }

        int parse_ret = struct_meta_internal_bytes_from_hex(field_ptr, field->element_count, line.data);
        if (parse_ret == CPLAT_OK)
        {
            break;
        }

        /* 入力の誤りの案内は、利用者が画面で確認する対話の表示のため、戻り値は明示的に破棄する。 */
        (void)printf("%zu 個のバイトを2桁の16進数で空白区切りにしてください: %s\n", field->element_count, line.data);
    }

    free(current);
    cplat_line_buffer_dispose(&line);

    return ret;
}

/* Doxygen コメントは、宣言に記載 */

static int patch_element(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *elem_ptr,
                         const char *path)
{
    if (field->kind == STRUCT_META_FIELD_STRUCT)
    {
        return patch_struct(prompt, field->nested, elem_ptr, path);
    }

    int ret = patch_scalar(prompt, field, elem_ptr, path);
    if (ret == CPLAT_ERR_EOF)
    {
        /* 空行 (変更なし) は呼び出し元にとってはエラーではない。 */
        return CPLAT_OK;
    }

    return ret;
}

/* Doxygen コメントは、宣言に記載 */

static int patch_array_field(cplat_prompt *prompt, const struct_meta_field *field, unsigned char *field_ptr,
                             const char *path)
{
    cplat_line_buffer line;

    cplat_line_buffer_init(&line);

    /*
     * 要素のメニューと入力の誤りの案内は、利用者が画面で確認する対話の表示のため、
     * この関数の printf の戻り値は明示的に破棄する。
     */
    for (;;)
    {
        (void)printf("-- %s (現在位置: %s、配列、要素数 %zu) --\n", field->name, path, field->element_count);

        for (size_t i = 0; i < field->element_count; i++)
        {
            char *element_path;
            int path_ret = append_index_path(path, i, &element_path);
            if (path_ret != CPLAT_OK)
            {
                cplat_line_buffer_dispose(&line);
                return path_ret;
            }

            (void)printf("  %zu) %s\n", i, element_path);
            free(element_path);
        }

        int ret = cplat_prompt_readline_fmt(prompt, &line, "要素番号を選択 (空行で戻る)> ");
        if (ret != CPLAT_OK)
        {
            cplat_line_buffer_dispose(&line);
            return ret;
        }

        if (line.data[0] == '\0')
        {
            cplat_line_buffer_dispose(&line);
            return CPLAT_OK;
        }

        int index;

        if ((parse_int(line.data, &index) != CPLAT_OK) || (index < 0) || ((size_t)index >= field->element_count))
        {
            (void)printf("0 から %zu の範囲で入力してください。\n", field->element_count - 1U);
            continue;
        }

        unsigned char *element = field_ptr + ((size_t)index * field->element_size);
        char *element_path;
        ret = append_index_path(path, (size_t)index, &element_path);
        if (ret == CPLAT_OK)
        {
            ret = patch_element(prompt, field, element, element_path);
            free(element_path);
        }

        if (ret != CPLAT_OK)
        {
            cplat_line_buffer_dispose(&line);
            return ret;
        }
    }
}

/* Doxygen コメントは、宣言に記載 */

static int patch_struct(cplat_prompt *prompt, const struct_meta_descriptor *desc, unsigned char *base, const char *path)
{
    cplat_line_buffer line;
    const char *display_path;

    cplat_line_buffer_init(&line);

    if (path[0] == '\0')
    {
        display_path = "<root>";
    }
    else
    {
        display_path = path;
    }

    /*
     * フィールドのメニューと入力の誤りの案内は、利用者が画面で確認する対話の表示のため、
     * この関数の printf の戻り値は明示的に破棄する。
     */
    for (;;)
    {
        if ((desc->brief != NULL) && (desc->brief[0] != '\0'))
        {
            (void)printf("-- %s (現在位置: %s) --  %s\n", desc->name, display_path, desc->brief);
        }
        else
        {
            (void)printf("-- %s (現在位置: %s) --\n", desc->name, display_path);
        }

        for (size_t i = 0; i < desc->field_count; i++)
        {
            const struct_meta_field *field = &desc->fields[i];
            char *field_path;
            int path_ret = append_field_path(path, field->name, &field_path);
            if (path_ret != CPLAT_OK)
            {
                cplat_line_buffer_dispose(&line);
                return path_ret;
            }

            void *element;
            int access_ret = struct_meta_field_get_element(field, base, 0U, &element);
            if (access_ret != CPLAT_OK)
            {
                free(field_path);
                cplat_line_buffer_dispose(&line);
                return access_ret;
            }

            unsigned char *field_ptr = (unsigned char *)element;
            const char *brief = "";
            const char *brief_sep = "";

            if ((field->brief != NULL) && (field->brief[0] != '\0'))
            {
                brief_sep = "  ";
                brief = field->brief;
            }

            if (field->kind == STRUCT_META_FIELD_STRUCT)
            {
                if (field->element_count > 1U)
                {
                    (void)printf("  %zu) %s [配列 %zu 件]%s%s\n", i + 1U, field_path, field->element_count, brief_sep,
                                 brief);
                }
                else
                {
                    (void)printf("  %zu) %s {...}%s%s\n", i + 1U, field_path, brief_sep, brief);
                }
            }
            else if ((field->kind != STRUCT_META_FIELD_CHAR_ARRAY) && (field->element_count > 1U))
            {
                struct_meta_internal_byte_format byte_format;
                int format_ret = struct_meta_internal_field_byte_format(field, &byte_format);
                if (format_ret != CPLAT_OK)
                {
                    free(field_path);
                    cplat_line_buffer_dispose(&line);
                    return format_ret;
                }

                if (byte_format == STRUCT_META_INTERNAL_BYTE_FORMAT_HEX)
                {
                    size_t text_size;
                    format_ret = struct_meta_internal_bytes_hex_text_size(field->element_count, &text_size);
                    char *text = NULL;

                    if (format_ret == CPLAT_OK)
                    {
                        text = (char *)malloc(text_size);
                        if (text == NULL)
                        {
                            format_ret = CPLAT_ERR_OUT_OF_MEMORY;
                        }
                        else
                        {
                            format_ret = CPLAT_OK;
                        }
                    }

                    if (format_ret == CPLAT_OK)
                    {
                        format_ret =
                            struct_meta_internal_bytes_to_hex(field_ptr, field->element_count, text, text_size);
                    }

                    if (format_ret != CPLAT_OK)
                    {
                        free(text);
                        free(field_path);
                        cplat_line_buffer_dispose(&line);
                        return format_ret;
                    }

                    (void)printf("  %zu) %s = %s%s%s\n", i + 1U, field_path, text, brief_sep, brief);
                    free(text);
                }
                else
                {
                    (void)printf("  %zu) %s [配列 %zu 件]%s%s\n", i + 1U, field_path, field->element_count, brief_sep,
                                 brief);
                }
            }
            else
            {
                char current[STRUCT_META_SCALAR_TEXT_SIZE];
                format_scalar_value(field->kind, field_ptr, field->element_size, field->char_buffer_size, current,
                                    sizeof(current));
                (void)printf("  %zu) %s = %s%s%s\n", i + 1U, field_path, current, brief_sep, brief);
            }

            free(field_path);
        }

        int ret = cplat_prompt_readline_fmt(prompt, &line,
                                            "フィールド番号またはメンバー名を選択 (空行で戻る)> ");
        if (ret != CPLAT_OK)
        {
            cplat_line_buffer_dispose(&line);
            return ret;
        }

        if (line.data[0] == '\0')
        {
            cplat_line_buffer_dispose(&line);
            return CPLAT_OK;
        }

        int index;
        const struct_meta_field *field = NULL;
        const int parse_result = parse_int(line.data, &index);
        if (parse_result == CPLAT_OK)
        {
            if ((index < 1) || ((size_t)index > desc->field_count))
            {
                (void)printf("1 から %zu の範囲で入力してください。\n", desc->field_count);
                continue;
            }

            field = &desc->fields[(size_t)index - 1U];
        }
        else
        {
            const int find_result = find_field_by_name(desc, line.data, &field);
            if (find_result != CPLAT_OK)
            {
                (void)printf("1 から %zu の番号、またはメンバー名を入力してください。\n", desc->field_count);
                continue;
            }
        }

        char *field_path;
        ret = append_field_path(path, field->name, &field_path);
        if (ret != CPLAT_OK)
        {
            cplat_line_buffer_dispose(&line);
            return ret;
        }

        struct_meta_internal_byte_format byte_format;
        ret = struct_meta_internal_field_byte_format(field, &byte_format);
        if (ret != CPLAT_OK)
        {
            free(field_path);
            cplat_line_buffer_dispose(&line);
            return ret;
        }

        if (byte_format == STRUCT_META_INTERNAL_BYTE_FORMAT_HEX)
        {
            void *element;
            ret = struct_meta_field_get_element(field, base, 0U, &element);
            if (ret == CPLAT_OK)
            {
                ret = patch_hex_array(prompt, field, (unsigned char *)element, field_path);
            }
        }
        else if ((field->kind != STRUCT_META_FIELD_CHAR_ARRAY) && (field->element_count > 1U))
        {
            void *element;
            ret = struct_meta_field_get_element(field, base, 0U, &element);
            if (ret == CPLAT_OK)
            {
                ret = patch_array_field(prompt, field, (unsigned char *)element, field_path);
            }
        }
        else
        {
            void *element;
            ret = struct_meta_field_get_element(field, base, 0U, &element);
            if (ret == CPLAT_OK)
            {
                ret = patch_element(prompt, field, (unsigned char *)element, field_path);
            }
        }

        free(field_path);

        if (ret != CPLAT_OK)
        {
            cplat_line_buffer_dispose(&line);
            return ret;
        }
    }
}

/* Doxygen コメントは、宣言に記載 */

static int path_has_terminal_index(const char *path)
{
    const char *terminal = strrchr(path, '.');
    if (terminal == NULL)
    {
        terminal = path;
    }
    else
    {
        terminal++;
    }

    return strchr(terminal, '[') != NULL;
}

/* Doxygen コメントは、宣言に記載 */

static int patch_target(const struct_meta_field *field, unsigned char *value, const char *path, int edit_array,
                        int edit_hex)
{
    cplat_prompt *prompt = cplat_prompt_create(NULL);
    if (prompt == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    int ret;

    if (edit_hex != 0)
    {
        ret = patch_hex_array(prompt, field, value, path);
    }
    else if (edit_array != 0)
    {
        ret = patch_array_field(prompt, field, value, path);
    }
    else
    {
        ret = patch_element(prompt, field, value, path);
    }

    cplat_prompt_dispose(prompt);

    if (ret == CPLAT_ERR_EOF)
    {
        return CPLAT_OK;
    }

    return ret;
}
