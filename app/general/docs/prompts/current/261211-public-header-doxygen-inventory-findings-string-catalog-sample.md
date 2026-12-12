# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (string-catalog-sample)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/samplecatalog/samplecatalog.h` | 不備 1 件 (内容の食い違い 1 件。うち要確認 1 件) |
| `prod/include/samplecatalog/samplecatalog_context.h` | 不備 1 件 (欠落 (形式) 1 件。うち要確認 1 件) |
| `prod/include/samplecatalog/samplecatalog_export.h` | 不備なし |
| `prod/include/samplecatalog/samplecatalog_messages.h` (生成物) | 不備 4 件 (スレッド セーフの欠落 3 件、欠落 (形式) 1 件。うち要確認 3 件) |
| `prod/include/samplecatalog/samplecatalog_trace.h` (生成物) | 不備 5 件 (スレッド セーフの欠落 3 件、欠落 (形式) 2 件。うち要確認 3 件) |

`make doxy` を実行しました。`doxy.warn` は作られず、警告は 0 件でした。

生成物の 2 ファイルは、`prod/libsrc/samplecatalog/samplecatalog_messages.jsonc` と `samplecatalog_trace.jsonc` を入力に、生成器 `app/cplat/bin_internal/string_catalog_gen.py` が出力します。生成物の不備は、すべて生成器の出力の誤りです。入力の `*.jsonc` に起因する不備はありません。生成器の修正で、同じ生成器を使う別の生成ヘッダー (たとえば `prod/src/cmd/*/gen/` の生成ヘッダー) も同時に直ります。

## 不備

Table: string-catalog-sample の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/samplecatalog/samplecatalog.h:36-52` | 関数 `samplecatalog_initialize` | 内容の食い違い (要確認) | 点検に失敗して非 `CPLAT_OK` を返す場合も、トレースの出力先は設定済みのまま残ります。実装は点検の前に `samplecatalog_trace_set_tracer` を呼び、失敗時に戻しません (`prod/libsrc/samplecatalog/samplecatalog.c:51`、`59-67`)。宣言にはこの状態が書かれていません。 | 詳細説明の「自身が保持するカタログを点検し、トレースの出力先を設定します。\n」の後に、次の 1 行を追加します。<br>`点検に失敗した場合も、トレースの出力先は @p tracer のまま残ります。失敗の記録をその出力先へ残すためです。` |
| `prod/include/samplecatalog/samplecatalog_context.h:30-31` | マクロ `SAMPLECATALOG_SEQUENCE_NUMBER_MAX` | 欠落 (形式) (要確認) | 前置コメント `/** 巡回連番の上限値です。... */` に `@brief` がありません。`JAVADOC_AUTOBRIEF` により Doxygen は先頭の文を概要とみなすため、警告は出ません。判定の基準の表は、マクロに `@brief` または後置コメントを求めています。 | `/** @brief 巡回連番の上限値です。この値を超えると 1 へ戻ります。 */` に変更します。 |
| `prod/include/samplecatalog/samplecatalog_messages.h:266-282` | 関数 `samplecatalog_messages_key_library_ready` | スレッド セーフの欠落 (要確認) | 公開ヘッダーの `static inline` 関数ですが、`@par スレッド セーフ` がありません。実装は `samplecatalog_messages_format` を呼ぶだけで、スレッド セーフの条件は同関数と同じです。生成器 `app/cplat/bin_internal/string_catalog_gen.py` の `emit_wrapper` (909-965 行) が出力します。コーディング規範は `static` 関数を対象外としますが、利用者が直接呼び出す公開 API のため対象としました。 | `@par            書式` の前の `@return` の直後に、次を追加します。<br>`@par            スレッド セーフ` <br>`本関数は条件付きスレッド セーフです。\n` <br>`言語設定を同時に変更しない場合は、同時に実行できます。\n` <br>`他スレッドが言語設定を変更する場合は、呼び出し側で同期してください。\n` <br>`@c cplat_string_catalog_set_language で言語を設定しておらず、言語がまだ決まっていない場合は、環境変数から言語を決定します。\n` <br>`このとき、他スレッドが環境変数を同時に変更する場合は、呼び出し側で同期してください。` <br>生成元は、`emit_wrapper` が出力する `@return` の行の後に、この `@par` を足す形にします。 |
| `prod/include/samplecatalog/samplecatalog_messages.h:284-305` | 関数 `samplecatalog_messages_key_item_not_found` | スレッド セーフの欠落 (要確認) | 上と同じです。 | 上と同じ文面を追加します。 |
| `prod/include/samplecatalog/samplecatalog_messages.h:307-328` | 関数 `samplecatalog_messages_key_limit_exceeded` | スレッド セーフの欠落 (要確認) | 上と同じです。 | 上と同じ文面を追加します。 |
| `prod/include/samplecatalog/samplecatalog_messages.h:131-133` | 関数 `samplecatalog_messages_entry` | 欠落 (形式) | 詳細説明の途中に、`*` のない空行があります。1318 行の `\n` が、通常の三重引用符の文字列 (`ACCESSOR_DECLARATIONS`) の中で改行文字になるためです。ほかの行は `\\n` と書いています (たとえば 1305 行)。Doxygen の出力は崩れませんが、コメントの書式が崩れます。 | 生成器の 1318 行の末尾 `\n` を `\\n` に変更します。生成後の出力は、`本カタログ定義から文字列キーに対応する項目を取得するための簡易関数です。\n` の次の行が ` *  内部で ...` となり、空行がなくなります。 |
| `prod/include/samplecatalog/samplecatalog_trace.h:440-465` | 関数 `samplecatalog_trace_key_library_initialized_with_source` | スレッド セーフの欠落 (要確認) | 公開ヘッダーの `static inline` 関数ですが、`@par スレッド セーフ` がありません。実装は `samplecatalog_trace_write` を呼び出し、`cplat_process_get_pid`、`cplat_process_get_tid`、`samplecatalog_next_sequence_number` を評価するだけで、条件は `samplecatalog_trace_write` と同じです (`samplecatalog_trace.h:459-465`)。生成器の `emit_trace_wrapper` が出力します (`string_catalog_gen.py:831-906`)。 | `@return` の直後に、次を追加します。<br>`@par            スレッド セーフ` <br>`本関数は条件付きスレッド セーフです。\n` <br>`出力先の設定、条件式フィルターの接続、および言語設定を同時に変更しない場合は、同時に実行できます。\n` <br>`他スレッドがそれらを同時に変更する場合は、呼び出し側で同期してください。\n` <br>`@c cplat_string_catalog_set_language で言語を設定しておらず、言語がまだ決まっていない場合は、環境変数から言語を決定します。\n` <br>`このとき、他スレッドが環境変数を同時に変更する場合は、呼び出し側で同期してください。\n` <br>`接続したスロットへの @c cplat_string_catalog_filter_slot_attach_source とは、同時に呼び出さないでください。\n` <br>`出力先のトレーサーを @c CPLAT_TRACER_CONCURRENCY_CALLER_MANAGED で生成した場合は、同じトレーサーへの呼び出しを呼び出し側で直列化してください。` <br>生成元は、生成器の `emit_trace_wrapper` が出力する、`_with_source` 用の `@return` の行の後に足します。`samplecatalog_trace_write` の `@par` (`TRACE_WRITE_DECLARATION`、1436 行から) と同じ文面を共通の文字列として共用すると、食い違いを防げます。 |
| `prod/include/samplecatalog/samplecatalog_trace.h:489-516` | 関数 `samplecatalog_trace_key_verify_failed_with_source` | スレッド セーフの欠落 (要確認) | 上と同じです。 | 上と同じ文面を追加します。 |
| `prod/include/samplecatalog/samplecatalog_trace.h:542-567` | 関数 `samplecatalog_trace_key_lookup_performed_with_source` | スレッド セーフの欠落 (要確認) | 上と同じです。 | 上と同じ文面を追加します。 |
| `prod/include/samplecatalog/samplecatalog_trace.h:162-164` | 関数 `samplecatalog_trace_entry` | 欠落 (形式) | `samplecatalog_messages_entry` と同じく、詳細説明の途中に `*` のない空行があります (原因は同じ `string_catalog_gen.py:1318`)。 | 上の生成器の修正で直ります。 |
| `prod/include/samplecatalog/samplecatalog_trace.h:26-34` | ファイル コメントの表 | 欠落 (形式) | ファイル コメント内の Markdown 表に `Table:` キャプションがありません。`doxygen-comment-guideline.md` の「Markdown 表の記法」は、コメント内の表にキャプションを必須としています。生成器が表の見出し行を出力しています (`string_catalog_gen.py:796`)。 | 生成器の 796 行の前に、`" *  Table: トレースへ付与するコンテキスト引数",` と `" *",` を足し、出力を ` *  Table: ...` の行、` *` の行、表の見出し行の順にします。 |
