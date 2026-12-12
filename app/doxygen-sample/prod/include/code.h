/**
 *******************************************************************************
 *  @file           code.h
 *  @brief          Doxygen コメント内でコードを記述する例を提供します。
 *
 *  @hideincludedbygraph
 *
 *******************************************************************************
 */

/*
 * このヘッダーは多数のソース ファイルから参照されるため、
 * @hideincludedbygraph によって "Included by" グラフを無効にする。
 */

/**
 *  @brief          文字列を反転します。
 *  @param[in,out]  str 反転する文字列。
 *
 *  以下は使用例です。
    @code{.c}
    char text[] = "Hello";
    reverse_string(text);
    printf("%s\n", text);  // 出力: olleH
    @endcode
 *
 *  @par            スレッド セーフ
 *  本関数は条件付きスレッド セーフです。\n
 *  異なる @p str に対する操作は同時に実行できます。\n
 *  同一 @p str に対する操作は、呼び出し側で直列化してください。
 */
void reverse_string(char *str);
