/**
 *******************************************************************************
 *  @file           string-catalog-command-sample.c
 *  @brief          文字列カタログの利用例を示すコマンドを実装します。
 *  @author         Tetsuo Honda
 *  @date           2026/09/10
 *  @version        1.0.0
 *
 *  カタログに登録したすべての文字列を、ニュートラル言語、日本語、英語で組み立てて表示します。\n
 *  カタログはライブラリ側では保持しないため、呼び出しごとにカタログを渡します。\n
 *  本コマンドは 2 つのカタログ定義を同時に使用し、呼び出しごとに対象のカタログを指定します。\n
 *  出力言語はプロセス全体で一元管理され、文字列組み立ての都度指定する必要はありません。\n
 *  同一の呼び出しで語順が切り替わること、同一の引数を複数回参照できること、
 *  値の文字列表現が言語に依存しないことを確認できます。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include "gen/sample_messages.h"
#include "gen/sample_metrics.h"
#include "gen/sample_trace.h"

#include <cplat/console/console.h>
#include <cplat/string_catalog/string_catalog.h>
#include <cplat/trace/tracer.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/** サンプルで使用するファイル パスです。 */
#define SAMPLE_PATH "config.json"

/**
 *  @brief          文字列の分類値を、トレース レベルとして読み取ります。
 *  @param[in]      catalog   参照するカタログ識別オブジェクト。NULL は指定できません。
 *  @param[in]      string_key 参照する文字列のキー。
 *  @return         トレース レベルを返します。
 *
 *  分類値はライブラリが解釈しない `int` であり、範囲の保証がありません。\n
 *  範囲外の値やカタログに存在しない文字列キーの 0 を
 *  @c CPLAT_TRACE_LEVEL_NONE へフォールバックし、表示名のインデックスとして安全に使用できるようにします。
 *
 *  分類値の意味付けは本 app の規約であるため、範囲制限処理もこの階層で行います。
 */
static cplat_trace_level trace_level_of(const cplat_string_catalog *const catalog, const int string_key);

/**
 *  @brief          1 件の文字列を組み立てて標準出力へ表示します。
 *  @param[in]      catalog   参照するカタログ識別オブジェクト。NULL は指定できません。
 *  @param[in]      string_key 表示する文字列のキー。
 *  @param[in]      ...        文字列キーの引数スキーマが定義する順序と型の値。
 *  @return         成功時は @c CPLAT_OK 、失敗時はライブラリの結果コードを返します。
 *
 *  可変長引数をそのまま中継するため、@c cplat_string_catalog_vformat を使用します。
 */
static int print_string(const cplat_string_catalog *const catalog, const int string_key, ...);

/**
 *  @brief          カタログのすべての文字列を表示します。
 *  @return         成功時は @c CPLAT_OK 、失敗時は最初に検出した結果コードを返します。
 *
 *  引数の値はサンプルとして固定しています。
 */
static int print_all_strings(void);

/**
 *  @brief          トレース種別のカタログから、トレースへ出力します。
 *  @return         成功時は @c CPLAT_OK 、失敗時は最初に検出した結果コードを返します。
 *
 *  トレース種別の生成物は、呼び出し位置を付与して出力する関数形式マクロを提供します。\n
 *  出力先はカタログが保持するため、出力の前に @c sample_trace_set_tracer で設定します。\n
 *  未設定のまま出力を要求した場合は、何も出力せずに失敗を返します。
 *
 *  トレーサーの出力先は既定でいずれも無効です。\n
 *  本サンプルは画面で結果を確認するため、標準エラー出力のみを有効にします。
 *
 *  トレーサーの破棄は行いません。cplat がプロセスの終了時に自動で破棄するためです。\n
 *  破棄したあとに出力を要求する場合に限り、破棄の前に出力先へ NULL を設定します。
 *
 *  呼び出し位置と実行コンテキストは引数として渡されます。書式が位置指定を持たない項目では、
 *  組み立てた文字列に現れません。\n
 *  SAMPLE_TRACE_KEY_STATE_DUMP は 40 番からの位置指定を書式へ持つため、これらの値が出力へ現れます。
 *
 *  引数の値はサンプルの表示例として固定しています。
 */
static int write_traces(void);

/**
 *  @brief          カタログの整合を確認し、結果を表示します。
 *  @param[in]      catalog_name 結果の表示に使うカタログの名前。
 *  @param[in]      catalog      確認するカタログ識別オブジェクト。
 *  @return         整合している場合は @c CPLAT_OK 、
 *                  不正がある場合は @c CPLAT_ERR_MALFORMED_DEFINITION を返します。
 */
static int verify_catalog(const char *const catalog_name, const cplat_string_catalog *const catalog);

/** ポインター引数の実例として、アドレスを表示する対象です。 */
static const char s_sample_object[] = SAMPLE_PATH;

/** レベルの表示名です。@c cplat_trace_level の値をインデックスとして参照します。 */
static const char *const s_level_labels[] = {"CRITICAL", "ERROR", "WARNING", "INFO", "VERBOSE", "DEBUG", "NONE"};

/**
 *  @brief          プログラムのエントリ ポイント。
 *  @param[in]      argc コマンド ライン引数の数。この引数は使用しません。
 *  @param[in]      argv コマンド ライン引数の配列。この引数は使用しません。
 *  @return         成功時は 0、失敗時は 0 以外の値を返します。
 */
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    int ret;

    cplat_console_init();

    ret = verify_catalog("sample_messages", sample_messages_catalog());
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    ret = verify_catalog("sample_metrics", sample_metrics_catalog());
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    ret = verify_catalog("sample_trace", sample_trace_catalog());
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    ret = cplat_string_catalog_set_language(CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL);
    if (ret != CPLAT_OK)
    {
        /* 診断の出力先がほかにないため、この関数の fprintf の戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "エラー: 言語 %d を設定できませんでした。\n", (int)CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL);
        return EXIT_FAILURE;
    }

    /*
     * 標準出力への途中の出力の失敗はストリームに残り、終了の直前にまとめて検査するため、
     * この関数の printf の戻り値は明示的に破棄する。
     */
    (void)printf("\n[Neutral]\n\n");
    ret = print_all_strings();
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    ret = cplat_string_catalog_set_language(CPLAT_STRING_CATALOG_LANGUAGE_JAPANESE);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 言語 %d を設定できませんでした。\n",
                      (int)CPLAT_STRING_CATALOG_LANGUAGE_JAPANESE);
        return EXIT_FAILURE;
    }

    (void)printf("\n[日本語]\n\n");
    ret = print_all_strings();
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    ret = cplat_string_catalog_set_language(CPLAT_STRING_CATALOG_LANGUAGE_ENGLISH);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 言語 %d を設定できませんでした。\n", (int)CPLAT_STRING_CATALOG_LANGUAGE_ENGLISH);
        return EXIT_FAILURE;
    }

    (void)printf("\n[English]\n\n");
    ret = print_all_strings();
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    /* トレースの出力言語も、文字列の組み立てと同じプロセスの設定に従う。 */
    ret = cplat_string_catalog_set_language(CPLAT_STRING_CATALOG_LANGUAGE_JAPANESE);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 言語 %d を設定できませんでした。\n",
                      (int)CPLAT_STRING_CATALOG_LANGUAGE_JAPANESE);
        return EXIT_FAILURE;
    }

    (void)printf("\n[トレース出力]\n\n");
    ret = write_traces();
    if (ret != CPLAT_OK)
    {
        return EXIT_FAILURE;
    }

    /* 途中の出力の失敗はストリームに残るため、終了の直前にまとめて検査する。 */
    if (fflush(stdout) != 0 || ferror(stdout) != 0)
    {
        (void)fprintf(stderr, "エラー: 標準出力へ書き込めませんでした。\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

/* Doxygen コメントは、宣言に記載 */

static cplat_trace_level trace_level_of(const cplat_string_catalog *const catalog, const int string_key)
{
    const int category = cplat_string_catalog_get_category(catalog, string_key);

    if ((unsigned int)category > (unsigned int)CPLAT_TRACE_LEVEL_NONE)
    {
        return CPLAT_TRACE_LEVEL_NONE;
    }

    return (cplat_trace_level)category;
}

/* Doxygen コメントは、宣言に記載 */

static int print_string(const cplat_string_catalog *const catalog, const int string_key, ...)
{
    char text[CPLAT_STRING_CATALOG_TEXT_SIZE];
    va_list args;
    int ret;

    va_start(args, string_key);
    ret = cplat_string_catalog_vformat(catalog, text, sizeof(text), string_key, args);
    va_end(args);

    if (ret != CPLAT_OK)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "エラー: 文字列 %d の組み立てに失敗しました (結果コード=%d)。\n", string_key, ret);
        return ret;
    }

    const char *id;
    const char *note;
    cplat_trace_level level;

    /* ID は処理では意味を持たない補足の文字列で、省略された定義では NULL になる。 */
    id = cplat_string_catalog_get_id(catalog, string_key);
    note = cplat_string_catalog_get_note(catalog, string_key);
    level = trace_level_of(catalog, string_key);

    /*
     * 標準出力への途中の出力の失敗はストリームに残り、main() が終了の直前にまとめて検査するため、
     * この 2 つの printf の戻り値は明示的に破棄する。
     */
    (void)printf("  %s: %-8s %s\n", (id != NULL) ? id : "-", s_level_labels[(unsigned int)level], text);
    (void)printf("  %s\n\n", note);

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static int print_all_strings(void)
{
    int result = CPLAT_OK;
    int ret;

    ret = print_string(sample_messages_catalog(), SAMPLE_MESSAGES_KEY_STARTUP_COMPLETED);
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = print_string(sample_messages_catalog(), SAMPLE_MESSAGES_KEY_FILE_OPEN_FAILED, SAMPLE_PATH, 2);
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = print_string(sample_messages_catalog(), SAMPLE_MESSAGES_KEY_MEMORY_SIGNATURE, (const void *)s_sample_object,
                       UINT64_C(0x00000000DEADBEEF));
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = print_string(sample_messages_catalog(), SAMPLE_MESSAGES_KEY_BUFFER_LIMIT, (size_t)8192U, (size_t)4096U);
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = print_string(sample_messages_catalog(), SAMPLE_MESSAGES_KEY_RECORD_MISMATCH, UINT32_C(42),
                       UINT32_C(0x1234ABCD));
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = print_string(sample_messages_catalog(), SAMPLE_MESSAGES_KEY_RETRY_SCHEDULED, INT32_C(3), INT64_C(1500));
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = print_string(sample_metrics_catalog(), SAMPLE_METRICS_KEY_THROUGHPUT_REPORT, 12.5, UINT64_C(4000000000));
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    return result;
}

/* Doxygen コメントは、宣言に記載 */

static int write_traces(void)
{
    cplat_tracer *tracer;
    int result = CPLAT_OK;
    int ret;

    tracer = cplat_tracer_create(CPLAT_TRACER_CONCURRENCY_TRACER_MANAGED);
    if (tracer == NULL)
    {
        /* 診断の出力先がほかにないため、この関数の fprintf の戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "エラー: トレーサーを生成できませんでした。\n");
        return CPLAT_ERR_UNKNOWN;
    }

    /* 出力先は既定でいずれも無効のため、使用する出力先のみを設定する。 */
    ret = cplat_tracer_set_stderr_level(tracer, CPLAT_TRACE_LEVEL_DEBUG);
    if (ret != CPLAT_OK)
    {
        cplat_tracer_dispose(&tracer);
        (void)fprintf(stderr, "エラー: 標準エラー出力の詳細度を設定できませんでした。\n");
        return ret;
    }

    ret = cplat_tracer_start(tracer);
    if (ret != CPLAT_OK)
    {
        cplat_tracer_dispose(&tracer);
        (void)fprintf(stderr, "エラー: トレースを開始できませんでした。\n");
        return ret;
    }

    /* 出力先はカタログが保持するため、呼び出しごとにトレーサーを渡さない。 */
    sample_trace_set_tracer(tracer);

    ret = sample_trace_key_service_started();
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = sample_trace_key_file_open_failed(SAMPLE_PATH, 2);
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    ret = sample_trace_key_record_parsed(UINT32_C(42), (size_t)512U);
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    /* この項目の書式は、インデックス 40 からのコンテキスト引数を参照する。 */
    ret = sample_trace_key_state_dump(UINT32_C(7));
    if ((ret != CPLAT_OK) && (result == CPLAT_OK))
    {
        result = ret;
    }

    /*
     * 解除と破棄は行わない。トレーサーはプロセスの終了時に cplat が自動で破棄し、
     * 破棄したあとに出力を要求しないため、カタログの設定を解除する必要もない。
     */
    return result;
}

/* Doxygen コメントは、宣言に記載 */

static int verify_catalog(const char *const catalog_name, const cplat_string_catalog *const catalog)
{
    int string_key = 0;
    cplat_string_catalog_language language = CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL;
    int ret;

    ret = cplat_string_catalog_verify(catalog, &string_key, &language);
    if (ret != CPLAT_OK)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "エラー: カタログ %s の定義が不正です (文字列キー=%d、言語=%d)。\n", catalog_name,
                      string_key, (int)language);
        return ret;
    }

    /* 失敗は標準出力のストリームに残り、main() が終了の直前にまとめて検査するため、戻り値は明示的に破棄する。 */
    (void)printf("カタログ %s の書式と引数スキーマは整合しています。\n", catalog_name);

    return CPLAT_OK;
}
