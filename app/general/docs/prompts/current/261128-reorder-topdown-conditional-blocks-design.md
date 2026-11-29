<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-11-30 07:21:00 JST
最終更新エージェント: agy (セッション ID: 2eff9267-6758-4ea4-a08a-f60aa72a44e2)
稼働 OS: Linux (WSL)
上流文書: `261128-reorder-topdown-conditional-blocks-overview.md` (全体管理文書)、`261128-reorder-topdown-conditional-blocks-discussion.md` (検討用 Markdown)、`261128-reorder-topdown-conditional-blocks-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261128 トップ ダウン条件分岐の扱い修正 最終仕様

ファイル名: `261128-reorder-topdown-conditional-blocks-design.md`

## 目的と対象範囲

この文書は、C ソース ファイルの関数トップ ダウン順検査ツール (`app/general/bin/check_c_topdown.py`) および並べ替え・等価性検証ツール (`app/general/bin/reorder_c_topdown.py`) における条件付きコンパイル分岐の扱いを修正し、正本ドキュメントおよび現行 `app/cplat` の残存混在箇所までを含めて整合させるための最終仕様を定めます。

| 項目 | 対象・内容 |
| --- | --- |
| 対象ツール | `app/general/bin/check_c_topdown.py`、`app/general/bin/reorder_c_topdown.py` |
| 対象単体テスト | `app/general/bin_test/test_check_c_topdown.py`、`app/general/bin_test/test_reorder_c_topdown.py` |
| 対象正本文書 | `app/general/docs/coding-guideline.md` (`## 関数の記載順と前方宣言` 節) |
| 対象 C ソース | `app/cplat/prod/libsrc/cplat/runtime/process.c`、`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` |
| 対象外 | `app/cplat` の `console.c`・`etw-viewer.c` の OS 別ファイル分割、外部コンパイラ依存の自動テスト追加 |

## 共通の前処理分岐木モデル (check_c_topdown.py と reorder_c_topdown.py の共有)

条件付きコンパイル分岐の解析モデルを両ツールで一本化するため、分岐木構築と範囲分割のロジックを `app/general/bin/check_c_topdown.py` へ配置し、`app/general/bin/reorder_c_topdown.py` から参照します。

### 共有する定数・型・関数

| 名称 | 配置先 | 役割 |
| --- | --- | --- |
| `CONDITIONAL_OPEN` | `check_c_topdown.py` | `("if", "ifdef", "ifndef")` |
| `CONDITIONAL_BRANCH` | `check_c_topdown.py` | `("elif", "elifdef", "elifndef", "else")` |
| `Branch` | `check_c_topdown.py` | 1 つの分岐指令 (`directive: Item`) とその直下のノード列 (`nodes: list`) |
| `Group` | `check_c_topdown.py` | `#if` 系から対応する `#endif` までの分岐群 (`branches: list[Branch]`、`end: Item \| None`) |
| `TreeError` (または専用の例外型) | `check_c_topdown.py` | 対応する `#if` がない `#elif`/`#else`/`#endif` や、閉じていない `#if` を通知する例外 |
| `build_tree(items)` | `check_c_topdown.py` | ファイル スコープの要素列 (`list[Item]`) から前処理分岐の木を構築する |
| `node_items(node)` | `check_c_topdown.py` | `Item` または `Group` に含まれる全 `Item` を出現順で列挙する |
| `definitions_in(node)` | `check_c_topdown.py` | `node` 内の関数定義 (`item.kind == "function"`) を出現順で返す |
| `find_regions(nodes, start, stop)` | `check_c_topdown.py` | 関数定義を含むトップレベル要素が 1 つの `Group` だけの場合、その各分岐の内側へ再帰的に降りて独立した範囲 `(branch_nodes, region_start, region_stop)` を返す。それ以外は `[(nodes, start, stop)]` を返す |

> [!NOTE]
> `reorder_c_topdown.py` はすでに `check_c_topdown` をインポートしているため、分岐木ロジックを `check_c_topdown.py` 側へ移設することで循環インポートを生じさせずに共有できます。`TreeError` は `check_c_topdown.py` では `parse-error`、`reorder_c_topdown.py` では `Unsupported` へ変換して扱います。

## check_c_topdown.py の仕様

### ファイル全体分岐の各分岐独立評価

`check_text(text, path)` は、`scan(text)` の後に `build_tree(parsed.items)` で前処理分岐の木を構築し、`find_regions(tree, 0, len(text))` で得られた各範囲をそれぞれ独立した並びとして検査します。

| 項目 | 仕様 |
| --- | --- |
| 分岐の構文エラー | `build_tree` が `TreeError` を送出した場合は、`parse-error` (`error`) として報告する |
| 範囲ごとの独立評価 | ファイル全体が 1 つの `#if` / `#elif` / `#else` / `#endif` で囲まれている場合 (関数定義を含む要素がその 1 つの `Group` だけの場合)、各分岐の内側を個別の範囲として `missing-prototype`、`non-topdown-order`、`order-mismatch` を判定する |
| 範囲外の共通プロトタイプ宣言 | ある範囲 (分岐) 内の `missing-prototype` 判定では、その範囲の先頭より前に置かれた外側 (祖先コンテキスト) の `static` 関数プロトタイプ宣言も「最初の関数定義より前の宣言」として有効とみなす |
| 入れ子の全関数分岐 | 分岐の内側でさらに 1 つの `Group` が全関数定義を囲む場合も、`find_regions` の再帰により同様に各分岐を独立して評価する |
| 部分分岐の扱い | 分岐の外にも関数定義がある場合はファイル全体を 1 つの範囲とし、従来どおり全定義の出現順で検査する |

## reorder_c_topdown.py の仕様

### 混在する部分条件付きコンパイル分岐の検出と停止

`find_regions` で分岐内へ降りなかった部分的な `Group` (分岐の外にも関数定義がある場合の `Group`、およびファイル全体分岐の内側にある入れ子の部分分岐) について、以下の規則で混在を検査します。

| 条件 | 判定 | 動作 |
| --- | --- | --- |
| 関数定義を 1 つも含まない `Group` | 非関数要素 (`other` / `variable` 相当) | 従来どおり非関数要素として扱う (`first_definition` より後ろにある非可動指令の検査も継続) |
| 関数定義を含み、条件付きコンパイル指令 (`#if`・`#ifdef`・`#ifndef`・`#elif`・`#elifdef`・`#elifndef`・`#else`・`#endif`) と関数定義以外のファイル スコープ要素を 1 つも含まない `Group` | 純粋な関数定義分岐 | `static` のみなら `Unit("helper")`、非 `static` のみなら `Unit("main")`、混在なら `split_group` で `Unit("main")` と `Unit("helper")` に分離 (入れ子分岐内での `static`/非 `static` 混在は従来どおり `Unsupported`) |
| 関数定義を含み、関数定義以外のファイル スコープ要素 (`#include`、`#define`、`#undef`、`#pragma`、型定義、静的表明、ファイル内変数、プロトタイプ宣言など) を入れ子分岐内を含めて 1 つでも含む `Group` | 混在分岐 | ファイルを変更せず、開始行番号と混在している非関数要素の種別・行番号を示すメッセージで `Unsupported` を送出し、終了コード 1 で停止する |

> [!IMPORTANT]
> 混在判定は `make_units` で `split_group` や `classify` へ渡す前に実行します。これにより、`static` 関数のみの分岐、非 `static` 関数のみの分岐、`static` と非 `static` が混在する分岐のいずれの経路でも、非関数要素の誤移動と既存 `static` プロトタイプ宣言の重複生成を確実に防止できます。

### --verify (および --in-place 書き込み前検証) の順序検査

`verify_texts(before, after)` は、従来の等価条件に加えて、改修前後の要素の前後関係に関する次の静的順序検査を実行します。

| 検査項目 | 対象範囲・対象要素 | 不合格条件 |
| --- | --- | --- |
| 1. 従来の集合・条件・コメント一致 | ファイル全体 | 要素のトークン集合・囲む前処理条件の不一致、新規追加が対応する `static` 定義と一致しない前方プロトタイプ宣言以外であること、コメント集合の不一致 |
| 2. 非関数要素の関数後ろへの後退禁止 | `find_regions` で得られる各範囲ごとに、改修前で最初の関数定義より前にあった非関数要素 (既存の `static` プロトタイプ宣言を除く) | 改修後において、同一範囲内のいずれかの関数定義より後ろに配置されている |
| 3. 変数以外の非関数要素のプロトタイプ宣言後ろへの後退禁止 | 各範囲ごとに、改修前で最初の関数定義より前にあった非関数要素のうち、ファイル内変数および既存の `static` プロトタイプ宣言を除いた要素 (`#include`、`#define`、型定義、静的表明、`#pragma` 等) | 改修後において、同一範囲内の `static` 前方プロトタイプ宣言より後ろに配置されている |
| 4. 非関数要素同士の相対順序の保存 | 各範囲・同一前処理条件 (`context`) に属する非関数要素 (既存の `static` プロトタイプ宣言を除く) | 改修前後で相対順序が逆転している (ファイル内変数が前方プロトタイプ宣言の後ろへ配置されることと、既存 `static` プロトタイプ宣言の順序調整は許容する) |

> [!NOTE]
> `verify_texts` での範囲分割にも `find_regions` を用いることで、ファイル全体を 1 つの `#if` / `#elif` で囲むファイルにおいて、前の分岐の関数定義と後の分岐の `#include` 等を誤って比較しないようにします。ヘッダー由来の外部シンボルや OS 別の条件評価を含む完全な構文・型整合性の検証は、書き換え後のコンパイル確認 (`make` および CI) が担います。

## 単体テストの仕様 (app/general/bin_test/)

外部コンパイラ (`gcc`、`cl` 等) に依存せず、標準ライブラリの `unittest` のみで動作するテスト ケースを次のとおり追加します。

| 対象ファイル | 追加するテスト パターン |
| --- | --- |
| `test_reorder_c_topdown.py` | 1. `static` 関数と `#include`・`#define`・`typedef`/`struct`・`static` 変数が混在する部分 `#if`/`#elif` 分岐で `Unsupported` (無変更・終了コード 1) になること |
| `test_reorder_c_topdown.py` | 2. `static` 関数・非 `static` 関数と `#include`・`#define`・型定義が混在する部分 `#if` 分岐 (`split_group` 経路) で `Unsupported` になること |
| `test_reorder_c_topdown.py` | 3. 非 `static` 関数と非関数要素が混在する部分 `#if` 分岐 (`Unit("main")` 経路) で `Unsupported` になること |
| `test_reorder_c_topdown.py` | 4. 関数定義を含む部分 `#if` 分岐内の `#pragma`・`#undef`、入れ子分岐内マクロ (`#ifndef` / `#define` / `#endif`)、既存 `static` プロトタイプ宣言がすべて `Unsupported` になること |
| `test_reorder_c_topdown.py` | 5. `--verify` (および `--in-place` 書き込み前検証) が、非関数要素の関数定義後ろへの後退、変数以外の非関数要素のプロトタイプ宣言後ろへの後退、非関数要素同士の相対順序逆転をそれぞれ不合格にし、正常な並べ替え (変数の前方宣言後ろ配置を含む) は合格にすること |
| `test_reorder_c_topdown.py` | 6. 純粋に関数定義だけを含む部分 `#if` 分岐と、ファイル全体を 1 つの `#if`/`#elif` で囲むファイルが引き続き正常に並べ替え・検証できること (回帰確認) |
| `test_check_c_topdown.py` | 7. ファイル全体を 1 つの `#if`/`#elif`/`#else`/`#endif` で囲むファイルで、各分岐が独立に評価され、`missing-prototype`・`non-topdown-order`・`order-mismatch` が分岐ごとに正しく検出・合格判定されること、および分岐外の共通プロトタイプ宣言と分岐構文エラー (`parse-error`) の扱い |

## app/cplat 残存 2 ファイルの分離仕様

現行 `app/cplat` に残存する部分分岐混在の 2 ファイルについて、非関数要素を関数定義の分岐から分離して整えます。

| ファイル | 対象箇所と分離内容 |
| --- | --- |
| `app/cplat/prod/libsrc/cplat/runtime/process.c` | `#if defined(PLATFORM_LINUX)` 内の関数定義の間に置かれている `#ifndef NAME_MAX / #define NAME_MAX 255 / #endif` を、ファイル先頭側の `#if defined(PLATFORM_LINUX)` 定義部へ移し、関数定義部から分離する |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` | `#if defined(PLATFORM_LINUX)` 内で `wait_for_entry_lock_initialization` 関数定義と同じ分岐内にある関数ポインター変数 `static void (*s_entry_lock_wait_hook)(cplat_sym_loader_entry *fobj) = wait_for_entry_lock_initialization;` を、前方プロトタイプ宣言の後ろの変数区分に独立した `#if defined(PLATFORM_LINUX) ... #endif` として移し、関数定義部から分離する |

## 知見の反映計画 (正本ドキュメントとコード コメント)

| 反映先 | 反映する恒久的な仕様・知見 |
| --- | --- |
| `app/general/docs/coding-guideline.md` (`### 検証` 節) | ・`check_c_topdown.py` がファイル全体を 1 つの条件で囲む分岐の各分岐を独立した並びとして評価すること<br>・`reorder_c_topdown.py` が、関数定義と非関数要素が混在する部分的な条件付きコンパイル分岐を自動書き換えせず、理由と行番号を表示して終了コード 1 で停止すること<br>・`--verify` の等価条件に「改修前に先頭側にあった非関数要素の関数・前方宣言後ろへの後退禁止」および「非関数要素同士の相対順序の保存」が含まれること<br>・ヘッダー由来シンボルや各プラットフォーム分岐の完全な検証は書き換え後のコンパイル確認 (`make`・CI) で担保すること |
| `app/general/bin/check_c_topdown.py` (モジュール docstring・関数コメント) | 共有する前処理分岐木モデル (`build_tree`、`find_regions`) の仕様と、ファイル全体分岐の各分岐独立評価の前提 |
| `app/general/bin/reorder_c_topdown.py` (モジュール docstring・関数コメント) | 混在部分分岐の停止仕様と、`--verify` の順序検査の仕様 |

## 段階的な作業手順と並行案件との調整

`app/cplat` では並行案件 `261129-clock-time-types` (`app/cplat/docs/prompts/current/261129-clock-time-types-*`) が `process.c` と `sym_loader_resolve.c` の双方を変更中であるため、編集競合と手戻りを防ぐために作業を 2 段階に分けて実施します。

| 段階 | 対象リポジトリ | 着手条件と実施手順 |
| --- | --- | --- |
| 第 1 段 | `app/general` (親リポジトリ) | 本最終仕様の承認 (第 2 ゲート通過) 後、直ちに着手する。<br>1. `check_c_topdown.py` へ分岐木ロジックを移設し、各分岐独立評価を実装する。<br>2. `reorder_c_topdown.py` を共有ロジック参照へ切り替え、混在部分分岐の検出・停止と `--verify` の順序検査を実装する。<br>3. `test_check_c_topdown.py` と `test_reorder_c_topdown.py` へ 6 パターンの単体テストを追加する。<br>4. `app/general/docs/coding-guideline.md` を更新し、`text_style_jp.py` で整形する。<br>5. Linux (WSL) で局所検証 (`PYTHONSAFEPATH=1` 付き `make bin-test BIN_TEST_ARGS=app/general`、`check-python-import-path.py`、全対象 `check_c_topdown.py`、一時ディレクトリでの `gcc` 最小再現確認) を実施する。 |
| 第 2 段 | `app/cplat` (サブモジュール) | 並行案件 `261129-clock-time-types` の完了およびコミットにより `app/cplat` のワーク ツリーがクリーンになったことを確認した後に着手する。<br>1. 最新の `process.c` と `sym_loader_resolve.c` を読み込み、混在分岐の該当箇所を確認したうえで分離する。<br>2. `make -C app/cplat` および `app/cplat` の単体テスト (Linux 側) を実行してビルド・テスト合格と `.warn` ファイルを確認する。<br>3. 全対象 `check_c_topdown.py` のエラー 0 件・警告 0 件、および現行 `app/*/prod/` で混在部分分岐が 0 件であることを再確認する。 |
| 最終確認 | CI (Windows 側) | ユーザーの明示的な指示によるコミット・push 後、GitHub Actions CI (`build-and-test-windows`) における `make bin-test` (`PYTHONSAFEPATH=1`) および `app/cplat` のビルド・単体テストの成功を確認する。 |

> [!IMPORTANT]
> 第 1 段の完了時点で `app/cplat` の並行案件がまだ進行中の場合は、`app/cplat` の作業ファイルを変更せずに待機し、第 1 段の成果物と検証結果を報告して状況を共有します。

## 受入条件

次の条件をすべて満たすことをもって本案件の完了とします。

1. `app/general/bin/reorder_c_topdown.py` が、関数定義と非関数要素が混在する部分的な条件付きコンパイル分岐を検出した場合にファイルを変更せず理由と行番号を表示して終了コード 1 で停止し、`--verify` (および `--in-place` 書き込み前検証) が非関数要素の後退および相対順序の逆転を不合格として検出できること。
2. `python3 app/general/bin/check_c_topdown.py` の全対象実行がエラー 0 件・警告 0 件・終了コード 0 で完了すること。
3. Linux (WSL) で `PYTHONSAFEPATH=1` を設定した `make bin-test BIN_TEST_ARGS=app/general`、`python3 app/general/bin/check-python-import-path.py`、および一時ディレクトリでの最小再現 C ファイル 2 件に対する `gcc -std=c17 -Wall -Wextra -Werror -fsyntax-only` とツール挙動確認にすべて合格すること。
4. `app/general/docs/coding-guideline.md` の記載が新仕様と一致しており、`framework/docsfw/bin/text_style_jp.py` の確認に合格すること。
5. 第 2 段として `app/cplat` の `process.c` と `sym_loader_resolve.c` の混在分岐が分離され、Linux 側の `app/cplat` ビルド・単体テストに合格し、ワークスペース全体で混在部分分岐が 0 件になること。
6. ユーザーの指示による push 後、GitHub Actions CI (`build-and-test-windows`) の成功を確認できること。
