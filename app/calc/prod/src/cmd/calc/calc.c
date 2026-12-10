/**
 *******************************************************************************
 *  @file           calc.c
 *  @brief          指定された演算子に基づいて 2 つの整数を計算するコマンドを実装します。
 *  @author         c-modernization-kit sample team
 *  @date           2025/11/22
 *  @version        1.0.0
 *
 *  コマンド ライン引数から 2 つの整数と演算子を受け取り、calc_handler 関数を使用して
 *  計算結果を標準出力に出力します。
 *
 *  @copyright      Copyright (C) CompanyName, Ltd. 2025. All rights reserved.
 *
 *******************************************************************************
 */

#include <calc.h>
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
    ./calc 10 + 20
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

    if (cplat_argparser_init(argc, argv, "指定された演算子に基づいて 2 つの整数を計算します。") != CPLAT_OK)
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

    int result;

    calc_kind kind;

    /* シェルが '*' をファイル名へ展開するため、乗算は 'x' で受け付ける。 */
    switch (operator_value[0])
    {
    case '+':
        kind = CALC_KIND_ADD;
        break;
    case '-':
        kind = CALC_KIND_SUBTRACT;
        break;
    case 'x':
        kind = CALC_KIND_MULTIPLY;
        break;
    case '/':
        kind = CALC_KIND_DIVIDE;
        break;
    default:
        fprintf(stderr, "Error: operator must be one of +, -, x, /.\n\n");
        cplat_argparser_print_usage(stderr);
        return EXIT_FAILURE;
    }

    if (calc_handler(kind, arg1, arg3, &result) != CALC_OK)
    {
        fprintf(stderr, "Error: calc_handler failed\n");
        return EXIT_FAILURE;
    }

    printf("%d\n", result);

    return EXIT_SUCCESS;
}
