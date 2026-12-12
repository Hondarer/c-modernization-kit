# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (calc)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/calc.h` | 不備なし |
| `prod/include/calc/calc_const.h` | 不備なし |
| `prod/include/calc/calc_export.h` | 不備なし |
| `prod/include/calc/calc_spec.h` | 不備 1 件 (内容の食い違い 1 件。うち要確認 1 件) |
| `prod/include/calcbase.h` | 不備なし |
| `prod/include/calcbase/calcbase_spec.h` | 不備 2 件 (実装側の誤りの可能性 1 件、内容の食い違い 1 件。うち要確認 2 件) |

`make doxy` を実行しました。`doxy_public.warn` と `doxy_internal.warn` は作られず、警告は 0 件でした。

## 不備

Table: calc の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/calc/calc_spec.h:44` | 関数 `calc_handler` の引数 `b` | 内容の食い違い (要確認) | `@param[in] b` は「第二オペランド。」だけです。`kind` が `CALC_KIND_DIVIDE` で `b` が 0 の場合、`calcbase_divide` が `CALC_ERR_INVALID_ARGUMENT` を返し、`calc_handler` はそれをそのまま返します (`prod/libsrc/calcbase/calcbase_divide.c:26-29`、`prod/libsrc/calc/calc_handler.c:35-36`)。除数の前提は、`calcbase_divide` の `@param` にだけ書かれています。 | `@param[in]      b 第二オペランド。@p kind が @ref CALC_KIND_DIVIDE の場合は 0 を渡してはなりません。` |
| `prod/include/calcbase/calcbase_spec.h:39-64` (`calcbase_add`)、`91-116` (`calcbase_multiply`) | 関数 `calcbase_add`、`calcbase_multiply` | 実装側の誤りの可能性 (要確認) | 和と積が `int` の範囲を超える場合に、符号付き整数のオーバーフローで動作が未定義になります (`prod/libsrc/calcbase/calcbase_add.c:26`、`prod/libsrc/calcbase/calcbase_multiply.c:26`)。宣言は `@note` で呼び出し側の範囲チェックを求めていますが、同じヘッダーの `calcbase_subtract` は範囲外を検出して `CALC_ERR_INVALID_ARGUMENT` を返します。`calc_handler` の `@return` も減算だけを検出対象としているため、仕様とみなす余地があります。宣言は変えず、実装の側を残課題として記録するかどうかを判断してください。 | 宣言の変更は不要です。変更する場合は、`@note` を `@note           結果が int の範囲を超える場合は、動作が未定義です。呼び出し側で範囲チェックを行ってください。` にします。 |
| `prod/include/calcbase/calcbase_spec.h:118-141` | 関数 `calcbase_divide` | 内容の食い違い (要確認) | `INT_MIN` を `-1` で除算すると、商が `int` の範囲を超えて動作が未定義になります (`prod/libsrc/calcbase/calcbase_divide.c:31`)。宣言は除数 0 だけを前提とし、加算と乗算にある `@note` もありません。実装側の誤りの可能性もあります。 | `@par            使用例` の前に、次を追加します。<br>`@note           被除数が INT_MIN で除数が -1 の場合は、商が int の範囲を超えて動作が未定義になります。呼び出し側で除外してください。` |
