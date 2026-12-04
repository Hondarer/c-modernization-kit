/**
 *******************************************************************************
 *  @file           shared-and-static-calc.c
 *  @brief          動的リンクと静的リンクの計算関数を呼び出すコマンドを実装します。
 *  @author         c-modernization-kit sample team
 *  @date           2025/11/22
 *  @version        1.0.0
 *
 *  コマンド ライン引数から 2 つの整数を受け取り、
 *  calc 関数、calcbase_add, calcbase_subtract, calcbase_multiply, calcbase_divide 関数を使用して
 *  四則演算の結果を標準出力に出力します。
 *
 *  @copyright      Copyright (C) CompanyName, Ltd. 2025. All rights reserved.
 *
 *******************************************************************************
 */

#include <calc.h>
#include <calcbase.h>
#include <cplat/argparser/argparser.h>
#include <cplat/console/console.h>
#include <stdio.h>
#include <stdlib.h>

/**
 *  @brief          プログラムのエントリ ポイント。
 *  @param[in]      argc コマンド ライン引数の数。
 *  @param[in]      argv コマンド ライン引数の配列。
 *  @return         成功時は 0、失敗時は 0 以外の値を返します。
 *
 *  使用例:
 *
    @code{.c}
    ./shared-and-static-calc 10 + 20
    // 出力: 30
    @endcode
 *
 *  @attention      引数は正確に 3 つ必要です。
 */
int main(int argc, char *argv[])
{
    cplat_console_init();

    int need_help = 0;
    int arg1 = 0;
    int arg3 = 0;
    const char *operator_value = NULL;

    if (cplat_argparser_init(argc, argv, "動的リンクと静的リンクの計算結果を比較します。") != CPLAT_OK)
    {
        /* 診断の出力先がほかにないため、戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "引数の解析の準備に失敗しました。\n");
        return EXIT_FAILURE;
    }

    cplat_argparser_register_flag("-h", "--help", "ヘルプを表示します。", &need_help);
    cplat_argparser_register_positional_int("num1", "第一オペランド。", CPLAT_ARGPARSER_REQUIRED, &arg1);
    cplat_argparser_register_positional_string("operator", "+、-、x、/ のいずれか。", CPLAT_ARGPARSER_REQUIRED,
                                               &operator_value);
    cplat_argparser_register_positional_int("num2", "第二オペランド。", CPLAT_ARGPARSER_REQUIRED, &arg3);

    /*
     * 登録 API の成否は内部に蓄積される。
     * 登録エラーはコーディング エラーのため、解析前に報告して終了する。
     */
    if (cplat_argparser_get_register_error_count() > 0)
    {
        cplat_argparser_print_register_error_messages(stderr);
        return EXIT_FAILURE;
    }

    int parse_result = cplat_argparser_parse();

    /* 必須引数が省略されていても -h と --help を優先する。 */
    if (need_help != 0)
    {
        cplat_argparser_print_usage(stdout);
        return EXIT_SUCCESS;
    }

    if (parse_result != CPLAT_OK)
    {
        cplat_argparser_print_error_messages(stderr);
        cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    /* 演算子は 1 文字に限る。後続の switch は先頭文字だけを見る。 */
    if (operator_value[0] == '\0' || operator_value[1] != '\0')
    {
        fprintf(stderr, "Error: operator must be one of +, -, x, /.\n\n");
        cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    /*
     * 同じ演算を動的リンクの calc_handler() と静的リンクの calcbase 関数の双方で実行する。
     * シェルが '*' をファイル名へ展開するため、乗算は 'x' で受け付ける。
     */
    switch (operator_value[0])
    {
    case '+':
    {
        int result_shared;

        if (calc_handler(CALC_KIND_ADD, arg1, arg3, &result_shared) != CALC_OK)
        {
            fprintf(stderr, "Error: calc_handler failed\n");
            return EXIT_FAILURE;
        }

        printf("result_shared: %d\n", result_shared);

        int result_static;

        if (calcbase_add(arg1, arg3, &result_static) != CALC_OK)
        {
            fprintf(stderr, "Error: calcbase_add failed\n");
            return EXIT_FAILURE;
        }

        printf("result_static: %d\n", result_static);

        break;
    }
    case '-':
    {
        int result_shared;

        if (calc_handler(CALC_KIND_SUBTRACT, arg1, arg3, &result_shared) != CALC_OK)
        {
            fprintf(stderr, "Error: calc_handler failed\n");
            return EXIT_FAILURE;
        }

        printf("result_shared: %d\n", result_shared);

        int result_static;

        if (calcbase_subtract(arg1, arg3, &result_static) != CALC_OK)
        {
            fprintf(stderr, "Error: calcbase_subtract failed\n");
            return EXIT_FAILURE;
        }

        printf("result_static: %d\n", result_static);

        break;
    }
    case 'x':
    {
        int result_shared;

        if (calc_handler(CALC_KIND_MULTIPLY, arg1, arg3, &result_shared) != CALC_OK)
        {
            fprintf(stderr, "Error: calc_handler failed\n");
            return EXIT_FAILURE;
        }

        printf("result_shared: %d\n", result_shared);

        int result_static;

        if (calcbase_multiply(arg1, arg3, &result_static) != CALC_OK)
        {
            fprintf(stderr, "Error: calcbase_multiply failed\n");
            return EXIT_FAILURE;
        }

        printf("result_static: %d\n", result_static);

        break;
    }
    case '/':
    {
        int result_shared;

        if (calc_handler(CALC_KIND_DIVIDE, arg1, arg3, &result_shared) != CALC_OK)
        {
            fprintf(stderr, "Error: calc_handler failed\n");
            return EXIT_FAILURE;
        }

        printf("result_shared: %d\n", result_shared);

        int result_static;

        if (calcbase_divide(arg1, arg3, &result_static) != CALC_OK)
        {
            fprintf(stderr, "Error: calcbase_divide failed\n");
            return EXIT_FAILURE;
        }

        printf("result_static: %d\n", result_static);

        break;
    }
    default:
        fprintf(stderr, "Error: operator must be one of +, -, x, /.\n\n");
        cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
