# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (subfolder-sample)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/subfolder-sample.h` | 不備 3 件 (スレッド セーフの欠落 3 件) |

最初の `make doxy` は、この app に `prod/Doxyfile.part*` がないため Doxygen を実行しませんでした。作業の途中で、未追跡の `prod/Doxyfile.part.public` が追加されたため (私の作業ではありません)、再度 `make doxy` を実行しました。`doxy_public.warn` は作られず、警告は 0 件でした。

## 不備

Table: subfolder-sample の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/subfolder-sample.h:68-72` | 関数 `func` | スレッド セーフの欠落 | `@par スレッド セーフ` がありません。実装は定数 0 を返すだけで、共有状態にアクセスしません (`prod/libsrc/libsubfolder-sample/func.c:12-15`)。 | `@return` の後に空行を挟み、`@par            スレッド セーフ` <br>`本関数はスレッド セーフです。` を追加します。 |
| `prod/include/subfolder-sample.h:74-78` | 関数 `func_a` | スレッド セーフの欠落 | `@par スレッド セーフ` がありません。実装は定数 1 を返すだけで、共有状態にアクセスしません (`prod/libsrc/libsubfolder-sample/subfolder_a/func_a.c:12-15`)。 | `@par            スレッド セーフ` <br>`本関数はスレッド セーフです。` を追加します。 |
| `prod/include/subfolder-sample.h:80-84` | 関数 `func_b` | スレッド セーフの欠落 | `@par スレッド セーフ` がありません。実装は定数 2 を返すだけで、共有状態にアクセスしません (`prod/libsrc/libsubfolder-sample/subfolder_b/func_b.c:12-15`)。 | `@par            スレッド セーフ` <br>`本関数はスレッド セーフです。` を追加します。 |
