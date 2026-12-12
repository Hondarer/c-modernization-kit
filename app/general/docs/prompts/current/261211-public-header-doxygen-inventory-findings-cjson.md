# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (cjson)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/cJSON_Integer.h` | 不備 3 件 (欠落 (形式) 1 件、内容の食い違い 2 件。うち要確認 2 件) |
| `prod/include/cJSON_JSONC.h` | 不備 2 件 (欠落 (形式) 2 件。うち要確認 1 件) |
| `prod/include/cJSON_PatchCheck.h` | 不備なし |

`make doxy` を実行し、`doxy_public.warn` に 18 行の警告が出ました。内訳は次のとおりです。

- `@ref cjson_app_cJSON_Delete` を解決できない警告が 10 行あります。ヘッダーの不備として下の表に取り込みました。
- `CJSON_PUBLIC(type)` を型として読めず、`@param` が見つからない、または多すぎるという警告が 8 行あります (`cJSON_Integer.h:150`、`167`、`309`、`cJSON_JSONC.h:39`)。ヘッダーの不備ではありません。`prod/Doxyfile.part.public` が `cJSON.h` を `EXCLUDE` するため、マクロ `CJSON_PUBLIC` の定義を Doxygen が読めないことが原因です。`prod/Doxyfile.part.public` に `PREDEFINED = "CJSON_PUBLIC(type)=type"` と `MACRO_EXPANSION = YES` を足して、一時的な設定で確かめたところ、この 8 行は消え、`@ref` の 10 行だけが残りました。段階 1 の設定の修正として、まとめ役の判断をお願いします。なお、行番号 `cJSON_Integer.h:167` は、読み違えたマクロ宣言に付いた位置で、実際の `@ref` の位置ではありません。

## 不備

Table: cjson の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/cJSON_Integer.h:70`、`82`、`94`、`106`、`118`、`130`、`142`、`154` | 関数 `cjson_app_cJSON_CreateInt8`、`CreateUInt8`、`CreateInt16`、`CreateUInt16`、`CreateInt32`、`CreateUInt32`、`CreateInt64`、`CreateUInt64` | 欠落 (形式) | `@ref cjson_app_cJSON_Delete` を Doxygen が解決できず、警告が出ます。`cjson_app_cJSON_Delete` は `cJSON.h` の宣言で、この生成単位の入力から外れています。`doxygen-comment-guideline.md` の「参照できるシンボルの範囲」は、別の生成単位のシンボルにバッククォートを使うよう定めています。 | 各関数の ``生成した項目は @ref cjson_app_cJSON_Delete で解放してください。`` を ``生成した項目は `cjson_app_cJSON_Delete` で解放してください。`` に変更します。 |
| `prod/include/cJSON_JSONC.h:46`、`89` | 関数 `cjson_app_cJSON_ParseJSONCWithLength`、`cjson_app_cJSON_ParseJSONCWithLengthOpts` | 欠落 (形式) | 上と同じ理由で、`@ref cjson_app_cJSON_Delete` を解決できません。 | ``戻り値は @ref cjson_app_cJSON_Delete で解放してください。`` を ``戻り値は `cjson_app_cJSON_Delete` で解放してください。`` に変更します。 |
| `prod/include/cJSON_JSONC.h:26` | 型 `cjson_app_jsonc_status` | 欠落 (形式) (要確認) | 前置コメント `/** JSONC の解析の結果の種別です。 */` に `@brief` がありません。`JAVADOC_AUTOBRIEF` により Doxygen は先頭の文を概要とみなすため、警告は出ません。判定の基準の表は、型に `@brief` または後置コメントを求めています。 | `/** @brief JSONC の解析の結果の種別です。 */` に変更します。 |
| `prod/include/cJSON_Integer.h:180`、`201`、`222`、`243`、`264`、`285`、`306`、`327` | 関数 `cjson_app_cJSON_GetInt8Value`、`GetUInt8Value`、`GetInt16Value`、`GetUInt16Value`、`GetInt32Value`、`GetUInt32Value`、`GetInt64Value`、`GetUInt64Value` の `value_out` | 内容の食い違い (要確認) | `@param[out] value_out` は「NULL を渡せます。」とだけ書き、NULL のときの動作を書いていません。実装は、`value_out` が NULL の場合は値を格納せず、取得できるときに真を返します (`prod/libsrc/cjson/integer/cJSON_Integer.c:335-351`。ほかの 7 関数も同じ構造です)。 | `@param[out]     value_out   値の格納先。NULL を渡せます。` <br>を次に変更します。<br>`@param[out]     value_out   値の格納先。NULL を渡した場合は値を格納せず、取得できるかどうかだけを戻り値で返します。` |
| `prod/include/cJSON_Integer.h:48-63`、`161-327` (`cjson_app_cJSON_HasExactInteger` と上の 8 つの `Get*Value`) | `@par スレッド セーフ` | 内容の食い違い (要確認) | 「同一 @p item に対する操作は、呼び出し側で直列化してください」とありますが、9 関数は `const cJSON *` を読むだけで、項目も共有状態も書き換えません (`cJSON_Integer.c:272-276`、`568-677`)。`errno` はスレッドごとの変数で、`s_int64_upper_exclusive` などの共有値は `const` です。ほかのスレッドが同じ項目を変更しない限り、同一 @p item への同時の呼び出しは安全です。記述が実装より厳しく、利用者に不要な排他制御を求めます。 | 条件を次のように置き換えます。<br>`本関数は条件付きスレッド セーフです。\n` <br>`ほかのスレッドが同じ @p item を変更していない場合は、同一の @p item に対する呼び出しも含めて、同時に実行できます。\n` <br>`@p item を変更する操作と同時に呼び出す場合は、呼び出し側で直列化してください。` |
