/**
 *******************************************************************************
 *  @file           override-sample.c
 *  @brief          関数の動的オーバーライドのサンプル コマンドを実装します。
 *  @author         c-modernization-kit sample team
 *  @date           2026/02/21
 *  @version        1.0.0
 *
 *  libbase の base_calc を呼び出し、オーバーライド機能を示すサンプル プログラムです。
 *
 *  @copyright      Copyright (C) CompanyName, Ltd. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#include <base.h>
#include <cplat/argparser/argparser.h>
#include <cplat/base/error.h>
#include <cplat/console/console.h>
#include <cplat/crt/path.h>
#include <cplat/crt/stdlib.h>
#include <stdio.h>
#include <stdlib.h>

/**
 *  @brief          メイン エントリ ポイントです。
 *  @param[in]      argc コマンド ライン引数の数。
 *  @param[in]      argv コマンド ライン引数の配列。
 *  @return         正常終了時は 0 を返します。引数が不正な場合、または標準出力へ書き込めない場合は
 *                  EXIT_FAILURE を返します。
 */
int main(int argc, char *argv[])
{
    cplat_console_init();

    int need_help = 0;

    if (cplat_argparser_init(argc, argv, "関数の動的オーバーライドのサンプル コマンド。") != CPLAT_OK)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "引数の解析の準備に失敗しました。\n");
        return EXIT_FAILURE;
    }

    /* 登録の失敗は cplat_argparser_get_register_error_count() でまとめて検査するため、戻り値は明示的に破棄する。 */
    (void)cplat_argparser_register_flag("-h", "--help", "ヘルプを表示します。", &need_help);

    /*
     * オプション登録の失敗は、コーディング エラーとして終了する。
     * 正本は app/cplat/prod/include/cplat/argparser/argparser.h の「使用例」節である。
     */
    if (cplat_argparser_get_register_error_count() > 0)
    {
        /* 終了コードはすでに失敗に決まっているため、戻り値は明示的に破棄する。 */
        (void)cplat_argparser_print_register_error_messages(stderr);
        return EXIT_FAILURE;
    }

    int parse_result = cplat_argparser_parse();

    /*
     * ヘルプが指定されていれば、解析エラーより先に用法を表示して成功で終了する。
     * 正本は app/cplat/prod/include/cplat/argparser/argparser.h の「使用例」節である。
     */
    if (need_help != 0)
    {
        if (cplat_argparser_print_usage(stdout) != CPLAT_OK || fflush(stdout) != 0 || ferror(stdout) != 0)
        {
            /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
            (void)fprintf(stderr, "error: failed to write stdout\n");
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;
    }

    if (parse_result != CPLAT_OK)
    {
        /* 終了コードはすでに失敗に決まっているため、この 2 つの表示の関数の戻り値は明示的に破棄する。 */
        (void)cplat_argparser_print_error_messages(stderr);
        (void)cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    int result;
    int ret;
    char *configpath = NULL;

    /*
     * 一時ディレクトリに libbase_extdef.jsonc を連結し、定義ファイルの作成例として表示するパスを作る。
     * 一時ディレクトリまたは連結結果が長すぎる場合は、失敗で終了する。
     * それ以外の理由で一時ディレクトリを取得できない場合は、パスを空文字にして続きを実行する。
     */
    configpath = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);
    if (configpath == NULL)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "failed to allocate config path buffer\n");
        return EXIT_FAILURE;
    }

    {
        cplat_error error;
        char *tmpdir = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);

        if (tmpdir == NULL)
        {
            /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
            (void)fprintf(stderr, "failed to allocate temp dir buffer\n");
            cplat_free(configpath);
            return EXIT_FAILURE;
        }

        if (cplat_path_get_temp_dir(tmpdir, PLATFORM_LONG_PATH_UTF8_SIZE, &error) == CPLAT_OK)
        {
            if (cplat_path_concat(configpath, PLATFORM_LONG_PATH_UTF8_SIZE, &error, tmpdir, PLATFORM_PATH_SEP,
                                  "libbase_extdef.jsonc") != CPLAT_OK)
            {
                /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
                (void)fprintf(stderr, "failed to build config path: exceeds buffer size\n");
                cplat_free(tmpdir);
                cplat_free(configpath);
                return EXIT_FAILURE;
            }
        }
        else if (cplat_error_is(&error, CPLAT_CAUSE_NAME_TOO_LONG) != 0)
        {
            /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
            (void)fprintf(stderr, "failed to build config path: exceeds buffer size\n");
            cplat_free(tmpdir);
            cplat_free(configpath);
            return EXIT_FAILURE;
        }
        else
        {
            configpath[0] = '\0';
        }

        cplat_free(tmpdir);
    }

    /*
     * 標準出力への途中の出力の失敗はストリームに残り、終了の直前にまとめて検査するため、
     * この関数の printf の戻り値は明示的に破棄する。
     */
    (void)printf("configpath: %s\n", configpath);
    (void)printf("Processing will be extended if defines.\n");
    (void)printf(" e.g.  printf '{\"base_calc\":{\"lib\":\"liboverride\",\"func\":\"override_calc\"}}\\n'"
                 " > \"%s\"\n",
                 configpath);
#if defined(PLATFORM_LINUX)
    (void)printf("       rm \"%s\"\n\n", configpath);
#elif defined(PLATFORM_WINDOWS)
    (void)printf("       del \"%s\"\n\n", configpath);
#endif /* PLATFORM_ */

    (void)printf("--- sym_loader info ---\n");
    ret = base_sym_loader_info();
    (void)printf("ret: %d\n\n", ret);

    /* 動作確認の表示例として固定値を渡す (失敗時の診断文面と対応)。 */
    ret = base_calc(1, 2, &result);
    base_console_output("ret: %d\n", ret);

    if (ret != BASE_OK)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "func failed (base_calc(1, 2, &result))\n");
    }
    else
    {
        (void)printf("result: %d\n", result);
    }

    /* 途中の出力の失敗はストリームに残るため、終了の直前にまとめて検査する。 */
    if (fflush(stdout) != 0 || ferror(stdout) != 0)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "error: failed to write stdout\n");
        cplat_free(configpath);
        return EXIT_FAILURE;
    }

    cplat_free(configpath);

    return EXIT_SUCCESS;
}
