<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-01 19:40:00 JST
最終更新エージェント: claude code (セッション ID: session_01KJc53SJRB158pcoMsVAZVz)
稼働 OS: Linux (WSL)
上流文書: `261128-reorder-topdown-conditional-blocks-overview.md` (全体管理文書)、`261128-reorder-topdown-conditional-blocks-discussion.md` (検討用 Markdown)、`261128-reorder-topdown-conditional-blocks-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261128 トップ ダウン条件分岐の扱い修正 最終仕様

ファイル名: `261128-reorder-topdown-conditional-blocks-design.md`

## 目的と対象範囲

この文書は、C ソース ファイルの関数トップ ダウン順の検査ツール (`app/general/bin/check_c_topdown.py`) と、並べ替え・等価性検証ツール (`app/general/bin/reorder_c_topdown.py`) における条件付きコンパイル分岐の扱いを修正するための最終仕様です。  
正本ドキュメントの更新と、`app/cplat` に残る混在分岐 2 か所の分離までを含みます。

Table: 対象と対象外

| 項目 | 対象・内容 |
| --- | --- |
| 対象ツール | `app/general/bin/check_c_topdown.py`、`app/general/bin/reorder_c_topdown.py` |
| 対象単体テスト | `app/general/bin_test/test_check_c_topdown.py`、`app/general/bin_test/test_reorder_c_topdown.py` |
| 対象正本文書 | `app/general/docs/coding-guideline.md` (`## 関数の記載順と前方宣言` の `### 検証` 節) |
| 対象 C ソース | `app/cplat/prod/libsrc/cplat/runtime/process.c`、`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` |
| 対象外 | `app/cplat` の `console.c`・`etw-viewer.c` の OS 別ファイル分割、外部コンパイラに依存する自動テストの追加、`check_c_topdown.py` への混在分岐の検出種別の追加 |

この文書で使う用語を次に示します。

Table: 用語

| 用語 | 意味 |
| --- | --- |
| 分岐群 | `#if`・`#ifdef`・`#ifndef` から、対応する `#endif` までの全体。コード上の型は `Group` |
| 区間 | 分岐群の中の、1 つの `#if`・`#elif`・`#else` などの指令から次の指令までの部分。コード上の型は `Branch` |
| 条件付きコンパイルの指令 | `#if`、`#ifdef`、`#ifndef`、`#elif`、`#elifdef`、`#elifndef`、`#else`、`#endif` |
| 範囲 | 関数の並びを独立して評価する単位。`find_regions` が返す |
| 部分的な分岐群 | 関数定義を含み、`find_regions` が内側へ降りない分岐群 |
| 関数定義以外の要素 | ファイル スコープの要素のうち、関数定義と条件付きコンパイルの指令を除いたもの (`#include`、`#define`、`#undef`、`#pragma`、型の定義、静的表明、変数、プロトタイプ宣言、末尾に `;` のないマクロ呼び出しなど) |
| 純粋な分岐群 | 関数定義を含み、関数定義以外の要素を入れ子の分岐群の中を含めて 1 つも含まない分岐群 |
| 混在する分岐群 | 関数定義を含み、関数定義以外の要素を入れ子の分岐群の中を含めて 1 つ以上含む部分的な分岐群 |

## 前提とする現状

2026-12-01 時点 (ルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`app/cjson` `02d5fab`) の実測値です。  
作業単位の受入条件にある件数と行番号は、この実測値を基準にしています。着手時に値が異なる場合は、関数名と構造で対象を特定し、件数の差を作業の記録に残します。

Table: 現状の実測値

| 項目 | 値 |
| --- | --- |
| `python3 app/general/bin/check_c_topdown.py` の全対象実行 | 対象 268 ファイル、エラー 7 件 (`console.c` 5 件、`etw-viewer.c` 2 件。すべて `non-topdown-order`)、警告 0 件、終了コード 1 |
| 関数定義を含む要素が 1 つの分岐群だけのファイル | 44 ファイル。このうち複数の区間に関数定義を持つのは `app/cplat/prod/libsrc/cplat/console/console.c` と `app/cplat/prod/src/cmd/etw-viewer/etw-viewer.c` の 2 ファイル |
| 部分的な分岐群を持つファイル | 19 ファイル (`app/cjson` 1、`app/cplat` 17、`app/process-orchestration-sample` 1) |
| 混在する分岐群 | 2 件。`process.c` の 998 行目の `#if defined(PLATFORM_LINUX)` (1300 行目の `#define NAME_MAX 255`) と、`sym_loader_resolve.c` の 276 行目の `#if defined(PLATFORM_LINUX)` (290 行目の変数 `s_entry_lock_wait_hook`) |
| 各区間を独立して評価した場合の検出 | 268 ファイルでエラー 0 件、警告 0 件 (この文書の評価規則を試算した結果) |
| `check_c_topdown.py` | 508 行。`scan` は、行末で閉じる大文字のマクロ呼び出し (末尾に `;` がなく、次の空白以外の文字が `{` でないもの) を `kind == "declaration"`、`name is None` の要素として区切る |
| `reorder_c_topdown.py` | 613 行。`classify` は、上記のマクロ呼び出しを `is_variable` により変数の区分 (`Unit("variable")`) として扱う |
| 単体テスト | `test_check_c_topdown.py` 24 件、`test_reorder_c_topdown.py` 18 件 |
| `app/general/docs/coding-guideline.md` | `## 関数の記載順と前方宣言` は 480 行目から、`### 検証` は 630 行目から 671 行目まで |
| `.github/workflows/ci.yml` | `build-and-test-windows` ジョブは 217 行目から。`make bin-test` は 608 行目 |

## 作業単位と依存

作業単位は W1 から W10 です。依存する作業単位が完了してから着手します。

Table: 作業単位の一覧

| ID | 段階 | 対象ファイル | 内容 | 依存 |
| --- | --- | --- | --- | --- |
| W1 | 第 1 段 | `app/general/bin/check_c_topdown.py` | 分岐木の部品の移設と、範囲ごとの独立した評価 | なし |
| W2 | 第 1 段 | `app/general/bin/reorder_c_topdown.py` | 共有部品への切り替え、混在する分岐群の検出と停止、`--verify` の順序検査 | W1 |
| W3 | 第 1 段 | `app/general/bin_test/test_check_c_topdown.py` | 単体テスト 7 件の追加 | W1 |
| W4 | 第 1 段 | `app/general/bin_test/test_reorder_c_topdown.py` | 単体テスト 17 件の追加 | W1、W2 |
| W5 | 第 1 段 | `app/general/docs/coding-guideline.md` | `### 検証` 節の更新 | W1、W2 |
| W6 | 第 1 段 | なし (検証だけ) | 第 1 段の局所検証 | W1 〜 W5 |
| W7 | 第 2 段 | `app/cplat/prod/libsrc/cplat/runtime/process.c` | `NAME_MAX` の補完定義の移動 | W6、第 2 段の着手条件 |
| W8 | 第 2 段 | `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` | 変数 `s_entry_lock_wait_hook` の移動 | W6、第 2 段の着手条件 |
| W9 | 第 2 段 | なし (検証だけ) | `app/cplat` のビルド、単体テスト、全対象の再検証 | W7、W8 |
| W10 | 最終確認 | なし (検証だけ) | push 後の CI の確認 | W9、ユーザーによる push の指示 |

### 共通の実行条件

- コマンドは、特記がない限りワークスペースのルート (`c-modernization-kit/`) で実行します。
- Git の書き込み操作 (ステージング、コミット、スタッシュ、`git rm`、`git mv`、`git add -N`) は、ユーザーの個別の指示があるまで行いません。改修前のファイルは `git show HEAD:<path>` で取り出します。
- 同時に実行する `make` は 1 本だけにします。`make clean` は実行しません。
- Markdown を変更した場合は、対象ファイルごとに `python3 framework/docsfw/bin/text_style_jp.py --dry-run <ファイル>` を実行し、問題がなければ `--in-place` を実行します。
- 一時ファイルは、セッション用の一時ディレクトリに置きます。以降は `$TMP` と表記します。
- 作業単位の受入条件を満たせない場合や、この文書にない判断が必要になった場合は、対象ファイルへの書き込みを止めて報告します。独断で仕様を変えません。

### 第 2 段の着手条件

`app/cplat` の `process.c` と `sym_loader_resolve.c` は、別の案件 `261129-clock-time-types` (`app/cplat/docs/prompts/current/261129-clock-time-types-*`) が変更したファイルです。  
第 2 段は、次の 2 点を着手の直前に確かめ、両方を満たしていれば着手します。その案件の成果物の承認 (第 3 ゲート) は待ちません。

1. その案件の実装がコミット済みで、CI が成功している。
2. 対象 2 ファイルに未コミットの変更がない。`app/cplat` の `docs/prompts/` 配下の文書の未コミットの変更は、条件に含めない。

Table: 着手条件の確認方法

| 条件 | 確認方法 | 満たしていると判定する結果 |
| --- | --- | --- |
| 1 | `git -C app/cplat merge-base --is-ancestor 4fba2fb8 HEAD` | 終了コード 0 (その案件の実装のコミット `4fba2fb8` が `app/cplat` の HEAD に含まれる) |
| 2 | `git -C app/cplat status --short -- prod/libsrc/cplat/runtime/process.c prod/libsrc/cplat/runtime/sym_loader_resolve.c` | 出力が空である |

条件 1 の CI の成功は、2026-12-01 時点で確認済みです (GitHub Actions の実行 46540921063 で全ジョブが成功)。着手の直前には、コミットが HEAD に含まれることだけを確かめます。  
着手条件を満たさない場合は、`app/cplat` のファイルを変更せずに待機し、第 1 段の成果物と検証結果、および満たさなかった条件を報告します。

> [!NOTE]
> 着手条件の目的は、同じ 2 ファイルへの編集の競合を防ぐことです。`app/cplat` は複数のセッションが並行して変更するため、条件 2 は W7 の着手の直前に確かめます。別の案件 `261130-cplat-account-session` (2026-12-01 時点で保留中) も `process.c` を対象に挙げていますが、その案件の進行は着手条件に含めません。第 2 段の変更は数行の移動であり、後からの取り込みの手間が小さいためです。

## 共通の前処理分岐木モデル

条件付きコンパイルの解析を両ツールで一本化するため、分岐木の構築と範囲の分割を `check_c_topdown.py` に置き、`reorder_c_topdown.py` から参照します。

Table: check_c_topdown.py に置く共有の定数・型・関数

| 名称 | 役割 |
| --- | --- |
| `CONDITIONAL_OPEN` | `("if", "ifdef", "ifndef")` |
| `CONDITIONAL_BRANCH` | `("elif", "elifdef", "elifndef", "else")` |
| `CONDITIONAL_DIRECTIVES` | `CONDITIONAL_OPEN + CONDITIONAL_BRANCH + ("endif",)` |
| `TreeError` | `Exception` の派生。対応のとれない条件付きコンパイルの指令を通知する |
| `Branch` | 区間。`directive: Item` と `nodes: list` を持つデータ クラス |
| `Group` | 分岐群。`branches: list[Branch]` と `end: Item \| None`、および `start`・`stop` のプロパティを持つデータ クラス |
| `build_tree(items)` | ファイル スコープの要素の並び (`list[Item]`) から分岐木を作る。対応がとれない場合は `TreeError` を送出する |
| `node_items(node)` | `Item` または `Group` に含まれる全 `Item` を出現順に返す (分岐群の指令を含む) |
| `definitions_in(node)` | `node` の中の関数定義 (`item.kind == "function"`) を出現順に返す |
| `find_regions(nodes, start, stop)` | 範囲の一覧 `(nodes, start, stop)` を返す |
| `is_static_prototype(item)` | `item.kind == "declaration" and item.is_function_declaration and item.is_static` を返す |

`Branch`、`Group`、`node_items`、`definitions_in`、`find_regions` の処理は、現在の `reorder_c_topdown.py` の同名の定義 (55〜154 行目) と同じにします。`Group` の型注釈の `topdown.Item` は `Item` に変えます。

`build_tree` は、現在の `reorder_c_topdown.py` の `build_tree` (87〜112 行目) と同じ処理とし、送出する例外とメッセージだけを次のとおりにします。

Table: TreeError のメッセージ

| 条件 | メッセージ |
| --- | --- |
| 開始の指令がない `#elif`・`#elifdef`・`#elifndef`・`#else` | `{item.line} 行目の #{item.directive} に対応する #if がありません` |
| 開始の指令がない `#endif` | `{item.line} 行目の #endif に対応する #if がありません` |
| 閉じていない分岐群 (最も内側の 1 件) | `{開始の指令の line} 行目の #{開始の指令の directive} が閉じていません` |

`find_regions` の規則は次のとおりです。

1. `nodes` のうち関数定義を含む要素 (`definitions_in(node)` が空でない要素) を数えます。
2. 0 個であれば、空の一覧を返します。
3. 1 個で、それが `Group` であれば、その分岐群の区間ごとに、区間の `nodes` へ同じ規則を再帰的に適用した結果を連結して返します。区間の開始位置は区間の指令の `end`、終了位置は次の区間の指令 (最後の区間では `#endif`) の `start` です。
4. それ以外は、`[(nodes, start, stop)]` を返します。

## W1 check_c_topdown.py の改修

### 手順

1. `Finding` の定義の後ろ、`preprocess` の前に、「共通の前処理分岐木モデル」の表にある定数、`TreeError`、`Branch`、`Group` を追加します。
2. `scan` の後ろ、`check_text` の前に、`build_tree`、`node_items`、`definitions_in`、`find_regions`、`is_static_prototype`、および次の `evaluation_regions` を追加します。
3. `check_text` を「範囲ごとの評価」のとおりに書き換えます。
4. モジュールの docstring を「docstring の変更」のとおりに書き換えます。

### 範囲ごとの評価

`evaluation_regions(nodes, outer)` は、評価する範囲と、その範囲から見える外側の `static` 関数のプロトタイプ宣言の組の一覧 `list[tuple[list, list[Item]]]` を返します。

```python
def evaluation_regions(nodes: list, outer: list[Item]) -> list[tuple[list, list[Item]]]:
    holders = [node for node in nodes if definitions_in(node)]
    if not holders:
        return []
    if len(holders) == 1 and isinstance(holders[0], Group):
        group = holders[0]
        visible = outer + [
            item for node in nodes if node.start < group.start
            for item in node_items(node) if is_static_prototype(item)
        ]
        regions = []
        for branch in group.branches:
            regions.extend(evaluation_regions(branch.nodes, visible))
        return regions
    return [(nodes, outer)]
```

`check_text(text, path)` の処理は次のとおりです。

1. `scan(text)` の結果に `error` があれば、従来どおり `parse-error` を 1 件返します。
2. `build_tree(parsed.items)` を呼びます。`TreeError` を受けた場合は、`Finding(path, 1, "error", "parse-error", str(error))` を 1 件返します。
3. `evaluation_regions(tree, [])` が返す範囲ごとに、次の「範囲の検査」を行い、検出結果を集めます。
4. 検出結果を `(finding.line, finding.rule)` で整列して返します。

範囲の検査は、現在の `check_text` の 335〜388 行目の処理を、次の入力に置き換えたものです。判定の式とメッセージは変えません。

Table: 範囲の検査の入力

| 変数 | 現在 | 改修後 |
| --- | --- | --- |
| `definitions` | ファイル全体の関数定義 | 範囲の `nodes` の各要素の `node_items` のうち、`kind == "function"` かつ `name is not None` の要素 (出現順) |
| `prototypes` | ファイル全体の `static` 関数のプロトタイプ宣言 | `outer` に、範囲の `nodes` の各要素の `node_items` のうち `is_static_prototype` が真の要素を、出現順に続けた並び |
| `first_definition` | ファイル全体の最初の関数定義の位置 | 範囲の最初の関数定義の位置 |

この置き換えにより、次の振る舞いになります。

Table: 改修後の check_text の振る舞い

| 項目 | 振る舞い |
| --- | --- |
| 関数定義を含む要素が 1 つの分岐群だけのファイル | 分岐群の区間ごとに `missing-prototype`、`non-topdown-order`、`order-mismatch` を判定する。区間の内側がさらに同じ形であれば、内側の区間ごとに判定する |
| 分岐群より前の、外側にある `static` 関数のプロトタイプ宣言 | どの区間でも「最初の関数定義より前の宣言」として扱う。条件付きコンパイルの条件は評価しないため、外側の別の分岐群の中にある宣言も同じに扱う |
| ほかの区間の中の宣言 | 宣言ありとしない |
| 分岐群の外にも関数定義があるファイル | ファイル全体が 1 つの範囲になり、従来と同じ結果になる |
| `order-mismatch` | 範囲ごとに、最初の不一致を 1 件報告する |
| 対応のとれない条件付きコンパイルの指令 | `parse-error` (1 行目、`error`) を報告する |

### docstring の変更

モジュールの docstring の 14〜15 行目と 21 行目を、次の内容に書き換えます。

```text
コメント、文字列リテラル、文字リテラルを除いたファイル スコープ (波括弧の深さ 0) の関数定義と関数宣言を解析する。
前処理指令の条件は評価しない。関数定義を含む要素が 1 つの分岐 (#if から #endif まで) だけのファイルは、
その分岐の #if、#elif、#else の区間をそれぞれ独立した並びとして検査し、内側が同じ形であれば再帰的に同じ扱いとする。
区間より前の外側にある static 関数のプロトタイプ宣言は、どの区間でも宣言ありとする。
それ以外のファイルは、すべての分岐を 1 つの並びとして扱う。
```

```text
字句と構文の解析処理、および前処理の分岐の木の構築と範囲の分割は、同じディレクトリの reorder_c_topdown.py と共有する。
```

検出する種別の `parse-error` の説明は、「波括弧や丸括弧、または条件付きコンパイルの指令の対応がとれず、ファイル スコープを解析できない」に変えます。  
`evaluation_regions` と `find_regions` には、規則を 1〜3 行で説明する docstring を付けます。

### 受入条件

- `PYTHONSAFEPATH=1 python3 -B app/general/bin_test/test_check_c_topdown.py` が、既存の 24 件すべてに合格する。
- `python3 app/general/bin/check_c_topdown.py` の全対象実行が、対象 268 ファイル、エラー 0 件、警告 0 件、終了コード 0 になる。
- `python3 app/general/bin/check-python-import-path.py app/general/bin app/general/bin_test` が終了コード 0 になる。

W1 だけを終えた時点では、`reorder_c_topdown.py` は自身の定義を使い続けるため、`test_reorder_c_topdown.py` の既存の 18 件も合格します。

## W2 reorder_c_topdown.py の改修

### 手順

1. 共有部品への切り替えを行います。
2. 混在する分岐群の検出と停止を追加します。
3. `--verify` の順序検査を追加します。
4. モジュールの docstring を書き換えます。

### 共有部品への切り替え

- `reorder_c_topdown.py` から、`CONDITIONAL_OPEN`、`CONDITIONAL_BRANCH`、`Branch`、`Group`、`build_tree`、`node_items`、`definitions_in`、`find_regions` の定義を削除します。
- `import check_c_topdown as topdown` の後ろに、次の別名を置きます。本体のほかの箇所は、名前を変えずに使い続けます。

```python
CONDITIONAL_OPEN = topdown.CONDITIONAL_OPEN
CONDITIONAL_BRANCH = topdown.CONDITIONAL_BRANCH
CONDITIONAL_DIRECTIVES = topdown.CONDITIONAL_DIRECTIVES
Branch = topdown.Branch
Group = topdown.Group
node_items = topdown.node_items
definitions_in = topdown.definitions_in
find_regions = topdown.find_regions
```

- `build_tree` は、`TreeError` を `Unsupported` へ変える関数として残します。

```python
def build_tree(items: list[topdown.Item]) -> list:
    """要素の並びを、前処理の分岐の木にする。対応がとれない場合は Unsupported を送出する。"""
    try:
        return topdown.build_tree(items)
    except topdown.TreeError as error:
        raise Unsupported(str(error)) from error
```

- `CONDITIONAL_OPEN + CONDITIONAL_BRANCH + ("endif",)` と書いている 2 か所 (198 行目、496 行目) は、`CONDITIONAL_DIRECTIVES` に置き換えます。
- `MOVABLE_DIRECTIVES`、`Unsupported`、`Unit`、`node_start`、`node_stop` は `reorder_c_topdown.py` に残します。

### 混在する分岐群の検出と停止

モジュール レベルに、次の 4 つの関数を追加します。

Table: 追加する関数

| 関数 | 役割 |
| --- | --- |
| `other_elements(group)` | `node_items(group)` のうち、`kind == "function"` でなく、`kind == "directive" and directive in CONDITIONAL_DIRECTIVES` でもない要素を出現順に返す |
| `element_label(item, source)` | 要素の種別の表示名を返す (次の表) |
| `mixed_group_message(group, source)` | `definitions_in(group)` が空でなく、`other_elements(group)` も空でない場合に、停止のメッセージを返す。それ以外は `None` を返す |
| `mixed_partial_groups(text)` | ファイルの内容から、混在する分岐群のメッセージを出現順に返す。`scan` の `error` と `TreeError` は `Unsupported` として送出する |

Table: element_label の表示名 (上から順に判定する)

| 条件 | 表示名 |
| --- | --- |
| `item.kind == "directive"` | `#{item.directive}` |
| `item.is_function_declaration` | `プロトタイプ宣言` |
| `topdown.MACRO_INVOCATION_RE.fullmatch(source.code[item.start:item.end].strip())` が一致する | `マクロ呼び出し` |
| `is_variable(source.code[item.start:item.end])` が真 | `変数` |
| 上記以外 | `型の定義または静的表明` |

停止のメッセージの書式は次のとおりです。要素は出現順に最大 5 件を示し、6 件以上ある場合は末尾に `、ほか {残りの件数} 件` を付けます。

```text
{分岐群の開始の指令の行} 行目の条件付きコンパイルの分岐に、関数定義と関数定義以外の要素が混在しています ({行} 行目の {表示名}、{行} 行目の {表示名})
```

`mixed_partial_groups(text)` が調べる分岐群は、次の規則で求めます。分岐木の最上位の `nodes` から始めます。

1. `nodes` のうち関数定義を含む要素を数えます。
2. 1 個で、それが `Group` であれば、その分岐群の各区間の `nodes` へ同じ規則を再帰的に適用します。
3. それ以外は、関数定義を含む要素のうち `Group` であるものを、調べる分岐群とします。

`Reorderer.make_units` では、`node` ごとの処理の最初 (「複数の要素が同じ行にあります」の検査の後ろ、`split_group` と `classify` の呼び分けの前) に、次の検査を置きます。

```python
if isinstance(node, Group):
    message = mixed_group_message(node, self.source)
    if message is not None:
        raise Unsupported(message)
```

Table: 部分的な分岐群の扱い

| 分岐群 | 動作 |
| --- | --- |
| 関数定義を 1 つも含まない分岐群 | 従来どおり、関数定義以外の要素として扱う (最初の関数定義より後ろにある `#include`・`#define` 以外の前処理指令の検査も、従来どおり行う) |
| 純粋な分岐群 | 従来どおり扱う。`static` 関数だけなら `Unit("helper")`、`static` でない関数だけなら `Unit("main")`、両方を含むなら `split_group` で 2 つに分ける |
| 混在する分岐群 | ファイルを変更せず、上記のメッセージで `Unsupported` を送出する。`reorder_file` が `自動で並べ替えられません: ` を付けて表示し、`main` は終了コード 1 を返す |

> [!NOTE]
> `Reorderer.run` は、`check_c_topdown.py` の検出が 0 件のファイルを変更せずに返します。このため、混在する分岐群があっても、トップ ダウンの順に適合しているファイルは停止の対象になりません。適合しているファイルの混在は、`mixed_partial_groups` で調べます。

> [!NOTE]
> 混在の判定を `split_group` と `classify` の前に置くことで、`static` 関数だけの分岐群、`static` でない関数だけの分岐群、両方を含む分岐群のどの経路でも、関数定義以外の要素の誤った移動を防ぎます。関数定義と同じ分岐群にある既存の `static` 関数のプロトタイプ宣言も混在として停止するため、前方プロトタイプ宣言の重複生成も起きません。

### --verify の順序検査

`verify_texts(before, after)` は、従来の検査で問題が 1 件もない場合に限り、次の順序検査を続けて行います。従来の検査で問題がある場合は、従来どおりその一覧を返します。

順序検査のために、`elements(text)` の戻り値へ `topdown.Parsed` を加え、`(要素の一覧, コメントの Counter, parsed)` の 3 つ組にします。`verify_texts` の呼び出しも合わせて変えます。

#### 準備

- 改修前後の要素の一覧を `before_elements`、`after_elements` とします (条件付きコンパイルの指令を含まない、従来と同じ一覧)。
- 要素の位置は、一覧の中の添字とします。
- 改修前後の要素を、`(element.context, element.tokens)` が同じ要素同士で、出現順に 1 対 1 で対応付けます (同じキーの k 番目同士)。従来の検査に合格しているため、改修前の要素はすべて対応先を持ちます。改修後にだけある要素は、新しい前方プロトタイプ宣言です。
- 要素の区分を次のとおり定めます。

Table: 要素の区分

| 区分 | 条件 |
| --- | --- |
| 関数定義 | `item.kind == "function"` |
| `static` 関数のプロトタイプ宣言 | `topdown.is_static_prototype(item)` が真 |
| 変数 | `item.kind == "declaration"`、`item.is_function_declaration` が偽、かつ `is_variable(code[item.start:item.end])` が真。`classify` が `Unit("variable")` とする条件と同じであり、末尾に `;` のないマクロ呼び出しを含む |
| その他 | 上記以外 (`#include`、`#define`、`#undef`、`#pragma`、型の定義、静的表明、`static` でない関数のプロトタイプ宣言など) |

- 検査の単位を次のとおり定めます。単位は、条件の接頭辞 (`context` の先頭部分) と、改修前の要素の集合の組です。

Table: 検査の単位

| 単位 | 条件の接頭辞 | 属する改修前の要素 |
| --- | --- | --- |
| ファイル全体 | `()` | すべての要素 |
| `find_regions(build_tree(before の items), 0, len(before))` が返す各範囲 (条件の接頭辞が `()` の範囲は、ファイル全体と同じであるため除く) | 範囲の `nodes[0]` の `context`。`nodes[0]` が `Group` の場合は、その開始の指令の `context` (`item_contexts` は、開始の指令に外側の条件を割り当てる) | 範囲の `nodes` の各要素の `node_items` のうち、条件付きコンパイルの指令を除いた要素 |

#### 検査 2 関数定義の後ろへの後退

検査の単位ごとに、次を行います。

1. 単位に属する関数定義のうち、改修前の位置が最も前のものを `first` とします。関数定義がなければ、この単位の検査 2 と検査 3 を行いません。
2. 単位に属する関数定義の改修後の位置のうち、最も前の位置を `first_after` とします。
3. 単位に属する要素 `e` のうち、改修前の位置が `first` より前で、区分が「変数」または「その他」のものを対象とします。
4. `e` の改修後の位置が `first_after` より後ろであれば、不合格とします。

メッセージ: `改修前の {e.line} 行目の要素が、改修後に関数定義より後ろへ移っています: {summary(e)}`

#### 検査 3 前方プロトタイプ宣言の後ろへの後退

検査 2 の対象のうち、区分が「その他」の要素 `e` について、次を行います。

1. 改修後の要素のうち、区分が「`static` 関数のプロトタイプ宣言」で、`context` の先頭が単位の条件の接頭辞と一致するものを `p` とします。
2. `p` が改修前の要素と対応しており、その改修前の位置が `e` より前であれば、`p` を対象から除きます (もともと `e` より前にあった宣言)。
3. 残った `p` のうち、改修後の位置が `e` の改修後の位置より前のものが 1 つでもあれば、不合格とします。メッセージには、そのうち最も前の `p` の行を示します。

メッセージ: `改修前の {e.line} 行目の要素が、改修後に static 関数の前方プロトタイプ宣言 (改修後の {p.line} 行目) より後ろへ移っています: {summary(e)}`

> [!NOTE]
> 区分が「変数」の要素は、規範の構成 (前方プロトタイプ宣言の後ろに変数を置く) に従って前方プロトタイプ宣言の後ろへ移るため、検査 3 の対象にしません。

#### 検査 4 関数定義以外の要素の相対順序

`context` が同じ要素ごとに、区分が「変数」または「その他」の要素を出現順に並べた列を、改修前後でそれぞれ作ります。改修前の列を `before_row`、改修後の列を `after_row` とします。従来の検査に合格しているため、2 つの列は同じ要素の並べ替えです。  
`context` ごとに、次の 3 つの規則を 4a、4b、4c の順に確かめます。規則に反する `context` は不合格とし、その `context` の残りの規則は確かめません。メッセージは、`context` ごとに最大 1 件です。

Table: 検査 4 の規則

| 規則 | 確かめる内容 | 不合格の条件 |
| --- | --- | --- |
| 4a | 「その他」の要素同士の順序 | `before_row` と `after_row` から区分が「その他」の要素だけを取り出した 2 つの列で、同じ位置の `tokens` が異なる箇所がある |
| 4b | 「変数」の要素同士の順序 | `before_row` と `after_row` から区分が「変数」の要素だけを取り出した 2 つの列で、同じ位置の `tokens` が異なる箇所がある |
| 4c | 「変数」の要素の前方への移動 | 列の中で、ある「変数」の要素より前にある「その他」の要素の個数を、その変数の先行数とする。`before_row` の k 番目の変数の先行数より、`after_row` の k 番目の変数の先行数が小さい |

4a と 4b に合格していれば、「その他」の要素の列と「変数」の要素の列は改修前後で一致します。このため、4c の先行数が小さくなることは、改修前にその変数より前にあった「その他」の要素のいずれかより、変数が前へ移ったことと同じです。先行数が同じか大きくなる移動 (変数が、改修前に後ろにあった「その他」の要素より後ろへ移ること) は合格です。

Table: 検査 4 のメッセージ

| 規則 | メッセージ | 示す要素 |
| --- | --- | --- |
| 4a | `改修前の {e.line} 行目の要素の順序が、同じ条件の要素の間で改修後に入れ替わっています: {summary(e)}` | `e` は、「その他」の要素だけの改修前の列で、最初に食い違う要素 |
| 4b | `改修前の {e.line} 行目の変数の順序が、同じ条件の変数の間で改修後に入れ替わっています: {summary(e)}` | `e` は、「変数」の要素だけの改修前の列で、最初に食い違う要素 |
| 4c | `改修前の {e.line} 行目の変数が、改修後に、同じ条件で前にあった要素 (改修前の {o.line} 行目) より前へ移っています: {summary(e)}` | `e` は、`before_row` で最初に規則に反する変数。`o` は、「その他」の要素だけの改修前の列の、添字 (0 始まり) が `e` の改修後の先行数である要素 (改修前は `e` より前にあり、改修後は `e` より後ろにある要素のうち、最も前のもの) |

> [!NOTE]
> 規範の構成は、マクロと型の定義、前方プロトタイプ宣言、変数の順です。`static` 関数を初期化子に使う変数が、マクロや型の定義より前にあるファイルを手作業で規範に合わせると、変数は、後ろにあったマクロや型の定義を飛び越えて前方プロトタイプ宣言の後ろへ移ります。検査 4 は、この移動を合格とし、変数が依存しうる要素 (改修前に変数より前にあった型の定義やマクロ) より前へ移ることを不合格とします。

> [!NOTE]
> 検査 4 は `context` が同じ要素の間だけを比べるため、条件付きコンパイルの分岐の内側の要素と外側の要素の前後関係は確かめません。分岐をまたぐ後退は、検査 2 と検査 3 が範囲ごとに確かめます。

> [!NOTE]
> 範囲ごとに検査 2 と検査 3 を行うことで、ファイル全体を 1 つの分岐群で囲むファイルの 2 番目以降の区間でも、区間の先頭側にあった `#include` などの後退を検出します。ヘッダーが宣言する名前や、OS ごとの条件の評価を含む完全な整合性の確認は、書き換えた後のコンパイル (`make` と CI) が担います。

### docstring の変更

モジュールの docstring を次のとおり変えます。

- 並べ替えの説明の 13〜16 行目を、次の内容にします。

```text
    前処理の分岐をまたいで要素を移さない。関数定義をすべて含む分岐 (ファイル全体を囲む条件) は、
    その内側を 1 つのファイルとして扱う。関数定義だけを含む部分的な分岐は、分岐全体を 1 つの単位として移し、
    前方プロトタイプ宣言は同じ条件の分岐に入れて宣言の区分に置く。
    関数定義を含む部分的な分岐に、関数定義以外の要素 (前処理指令、型、変数、プロトタイプ宣言など) が
    入れ子の分岐の中を含めて 1 つでもある場合は、並べ替えない。
    自動で並べ替えられない構造を検出した場合は、ファイルを変更せずに理由と行番号を表示し、終了コード 1 を返す。
```

- 等価性の検証の箇条書きに、検査 2 と検査 3 を 1 項目ずつ、検査 4 を規則 4a、4b、4c の 3 項目として追加します。文言は、W5 の `coding-guideline.md` の箇条書き D の 5 項目と同じにします。

### 受入条件

- `PYTHONSAFEPATH=1 python3 -B app/general/bin_test/test_reorder_c_topdown.py` が、既存の 18 件すべてに合格する (既存のテストの入力と期待値は変更しない)。
- `PYTHONSAFEPATH=1 python3 -B app/general/bin_test/test_check_c_topdown.py` が合格する。
- 次のコマンドの出力が、`process.c` の 998 行目と `sym_loader_resolve.c` の 276 行目の 2 件になる (第 2 段の前)。

```bash
python3 -B - <<'EOF'
import sys
sys.path.insert(0, "app/general/bin")
import check_c_topdown as topdown
import reorder_c_topdown as reorder

targets, _ = topdown.collect_targets([], topdown.TargetSelector())
count = 0
for path in targets:
    for message in reorder.mixed_partial_groups(path.read_text(encoding="utf-8")):
        count += 1
        print(f"{path}: {message}")
print(f"対象 {len(targets)} ファイル、混在する分岐群 {count} 件")
EOF
```

以降、このコマンドを「混在の全件確認」と呼びます。

## W3 test_check_c_topdown.py の単体テスト

外部コンパイラに依存せず、標準ライブラリの `unittest` だけで動くテストを追加します。既存のテストは変更しません。  
入力は、既存のテストと同じく `findings(text)` へ渡します。期待値は `(行, レベル, 種別)` の一覧です。

Table: 追加するテスト (ConditionalCompilationTest に 6 件、ParseErrorTest に 1 件)

| テスト名 | 入力 | 期待値 |
| --- | --- | --- |
| `test_each_branch_of_whole_file_condition_is_evaluated` | 入力 C1 | `[]` |
| `test_missing_prototype_is_detected_in_each_branch` | 入力 C2 | `[(22, "error", "missing-prototype")]` |
| `test_non_topdown_order_is_detected_in_each_branch` | 入力 C3 | `[(24, "error", "non-topdown-order")]` |
| `test_order_mismatch_is_detected_in_each_branch` | 入力 C4 | `[(23, "warning", "order-mismatch")]` |
| `test_prototype_before_whole_file_condition_counts` | 入力 C5 | `[]` |
| `test_nested_whole_file_condition_is_evaluated` | 入力 C6 | `[]` |
| `test_unbalanced_conditional_directive` | 入力 C7 の 3 件を `subTest` で検査 | 3 件とも `[(1, "error", "parse-error")]` |

入力 C1 (各区間がそれぞれトップ ダウンの順)。

```c
#include "sample.h"

#if defined(PLATFORM_WINDOWS)

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 2;
}

#elif defined(PLATFORM_LINUX)

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 1;
}

#endif
```

入力 C2 (後の区間にだけ前方プロトタイプ宣言がない。前の区間の宣言は数えない)。

```c
#if defined(PLATFORM_WINDOWS)

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 2;
}

#else

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 1;
}

#endif
```

入力 C3 (後の区間だけ、主たる関数が `static` 関数の後ろにある)。

```c
#if defined(PLATFORM_WINDOWS)

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 2;
}

#else

static int helper(void);

static int helper(void)
{
    return 1;
}

int sample_value(void)
{
    return helper();
}

#endif
```

入力 C4 (後の区間だけ、宣言の順序が定義の順序と異なる)。

```c
#if defined(PLATFORM_WINDOWS)

static int first(void);
static int second(void);

int sample_value(void)
{
    return first() + second();
}

static int first(void)
{
    return 1;
}

static int second(void)
{
    return 2;
}

#else

static int second(void);
static int first(void);

int sample_value(void)
{
    return first() + second();
}

static int first(void)
{
    return 1;
}

static int second(void)
{
    return 2;
}

#endif
```

入力 C5 (分岐群より前の外側にある共通の前方プロトタイプ宣言)。

```c
#include "sample.h"

static int helper(void);

#if defined(PLATFORM_WINDOWS)

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 2;
}

#else

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 1;
}

#endif
```

入力 C6 (ファイル全体を囲む分岐群の内側が、さらに 1 つの分岐群)。

```c
#if defined(SAMPLE_FEATURE)

#include "sample.h"

#if defined(PLATFORM_WINDOWS)

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 2;
}

#else

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 1;
}

#endif

#endif
```

入力 C7 (対応のとれない条件付きコンパイルの指令)。関数定義は 3 件とも `int sample_value(void) { return 0; }` を 4 行で書いたものです。

Table: 入力 C7 の 3 件

| 件 | 構成 | メッセージに含まれる文字列 |
| --- | --- | --- |
| a | 関数定義の後ろに `#endif` だけがある | `5 行目の #endif に対応する #if がありません` |
| b | 先頭に `#if defined(PLATFORM_LINUX)` があり、`#endif` がない | `1 行目の #if が閉じていません` |
| c | 関数定義の後ろに `#else` だけがある | `5 行目の #else に対応する #if がありません` |

C7 は、`findings` の期待値に加えて、`CHECKER.check_text(source(text), "sample.c")[0].message` に上記の文字列が含まれることを `assertIn` で確かめます。

### 受入条件

- `PYTHONSAFEPATH=1 python3 -B app/general/bin_test/test_check_c_topdown.py` が、31 件 (既存 24 件、追加 7 件) すべてに合格する。
- 追加した 7 件のうち C1・C2・C4・C5・C6・C7 は、W1 の改修前の `check_c_topdown.py` では期待値と異なる結果になる入力である (C1・C2・C4・C5・C6 は後の区間の `sample_value` に `non-topdown-order` が 1 件出る。C7 は検出が 0 件になる)。C3 は、改修前後で同じ結果になることを確かめる入力である。

## W4 test_reorder_c_topdown.py の単体テスト

外部コンパイラに依存せず、標準ライブラリの `unittest` だけで動くテストを追加します。既存のテストは変更しません。  
追加する 17 件と、確認するパターンの対応は次のとおりです。

Table: 追加するテスト

| パターン | クラス | テスト名 | 内容と期待値 |
| --- | --- | --- | --- |
| 1 | `UnsupportedTest` | `test_static_functions_mixed_in_partial_condition` | 入力 P1 を `reorder_text` へ渡すと、`Unsupported` が送出される。メッセージが `4 行目の条件付きコンパイルの分岐に、関数定義と関数定義以外の要素が混在しています` と `5 行目の #include` を含む |
| 1 | `MainTest` | `test_mixed_partial_condition_is_not_changed` | `make_repository` で作ったファイルを入力 P1 で上書きし、`REORDER.main(["--in-place", str(path)])` が 1 を返す。出力が `自動で並べ替えられません` と `混在しています` を含み、ファイルの内容が変わらない |
| 2 | `UnsupportedTest` | `test_static_and_public_functions_mixed_in_partial_condition` | 入力 P2 で `Unsupported`。メッセージが `3 行目の条件付きコンパイルの分岐に` と `4 行目の #define` を含む |
| 3 | `UnsupportedTest` | `test_public_function_mixed_in_partial_condition` | 入力 P3 で `Unsupported`。メッセージが `5 行目の条件付きコンパイルの分岐に` と `6 行目の #define` を含む |
| 4 | `UnsupportedTest` | `test_each_kind_of_other_element_in_partial_condition` | 入力 P4 の `{element}` を 4 通りに置き換え、`subTest` ごとに `Unsupported` と、メッセージに含まれる文字列を確かめる (次の表) |
| 4 | `MixedPartialGroupsTest` (新設) | `test_compliant_file_with_mixed_condition_is_reported` | 入力 P5 (トップ ダウンの順に適合) で、`reorder_text` は入力と同じ文字列を返す。`mixed_partial_groups` は 1 件を返し、`9 行目の条件付きコンパイルの分岐に` と `15 行目の #define` を含む |
| 6 | `MixedPartialGroupsTest` | `test_pure_partial_condition_is_not_reported` | 既存の `test_partial_condition_is_moved_as_a_unit` と同じ入力で、`mixed_partial_groups` が `[]` を返す |
| 5 | `VerifyOrderTest` (新設) | `test_unchanged_text_is_accepted` | `verify_texts(V0, V0)` が `[]` |
| 5 | `VerifyOrderTest` | `test_element_moved_behind_function_is_detected` | `verify_texts(V0, V1)` が 1 件で、`改修前の 12 行目の要素が、改修後に関数定義より後ろへ移っています` を含む |
| 5 | `VerifyOrderTest` | `test_element_moved_behind_prototype_is_detected` | `verify_texts(V0, V2)` が 1 件で、`改修前の 5 行目の要素が、改修後に static 関数の前方プロトタイプ宣言 (改修後の 5 行目) より後ろへ移っています` を含む |
| 5 | `VerifyOrderTest` | `test_changed_relative_order_is_detected` | `verify_texts(V0, V3)` が 1 件で、`改修前の 3 行目の要素の順序が、同じ条件の要素の間で改修後に入れ替わっています` を含む |
| 5 | `VerifyOrderTest` | `test_changed_variable_order_is_detected` | `verify_texts(V11, V12)` が 1 件で、`改修前の 1 行目の変数の順序が、同じ条件の変数の間で改修後に入れ替わっています` を含む |
| 5 | `VerifyOrderTest` | `test_variable_moved_ahead_of_preceding_element_is_detected` | `verify_texts(V0, V6)` が 1 件で、`改修前の 12 行目の変数が、改修後に、同じ条件で前にあった要素 (改修前の 5 行目) より前へ移っています` を含む |
| 5 | `VerifyOrderTest` | `test_variable_moved_behind_following_macro_is_accepted` | `verify_texts(V7, V8)` が `[]` (`prompt_windows.c` の書き換えと同じ形) |
| 5 | `VerifyOrderTest` | `test_variable_moved_behind_following_elements_is_accepted` | `verify_texts(V9, V10)` が `[]` (`elevated_process.c` の書き換えと同じ形) |
| 5 | `VerifyOrderTest` | `test_element_moved_behind_function_in_branch_is_detected` | `verify_texts(V4, V5)` が 1 件で、`改修前の 10 行目の要素が、改修後に関数定義より後ろへ移っています` を含む |
| 6 | `ReorderTest` | `test_each_branch_of_whole_file_condition_is_reordered` | 入力 P6 を `self.reorder` へ渡した結果が、期待値 P6 と一致する |

ツールによる正常な並べ替え (変数を前方プロトタイプ宣言の後ろへ置く場合を含む) が検証に合格することは、既存の `ReorderTestCase.reorder` を使うテスト (`test_prototypes_precede_variables_that_use_helpers` など) が確かめます。手作業の書き換えで、変数が後ろにあったマクロなどを飛び越える場合は、上の表の `is_accepted` で終わる 2 件が確かめます。

入力 P1 (`static` 関数と、`#include`・`#define`・型の定義・変数が混在する部分的な分岐群)。

```c
#define _POSIX_C_SOURCE 200809L
#include <stddef.h>

#if defined(PLATFORM_LINUX)
#include <unistd.h>
#define PLATFORM_TAG 1
typedef struct platform_state
{
    uid_t uid;
} platform_state;
static int s_platform_count = 0;

static uid_t get_current_uid(const platform_state *state)
{
    return state->uid;
}
#elif defined(PLATFORM_WINDOWS)
#define PLATFORM_TAG 2
typedef struct platform_state
{
    unsigned long uid;
} platform_state;
static int s_platform_count = 0;

static unsigned long get_current_uid(const platform_state *state)
{
    return state->uid;
}
#endif

int sample_public_api(void)
{
    platform_state state;
#if defined(PLATFORM_LINUX)
    state.uid = geteuid();
#elif defined(PLATFORM_WINDOWS)
    state.uid = 0UL;
#endif
    s_platform_count += PLATFORM_TAG;
    return (int)get_current_uid(&state);
}
```

入力 P2 (`static` 関数、`static` でない関数、`#define`、型の定義が混在する部分的な分岐群)。

```c
#include <stddef.h>

#if defined(PLATFORM_LINUX)
#define SAMPLE_BASE 10
typedef struct local_info
{
    int value;
} local_info;

static int helper_fn(const local_info *info)
{
    return info->value + SAMPLE_BASE;
}

int platform_entry(void)
{
    local_info info = {1};
    return helper_fn(&info);
}
#endif

int main(void)
{
#if defined(PLATFORM_LINUX)
    return platform_entry() + SAMPLE_BASE;
#else
    return 0;
#endif
}
```

入力 P3 (`static` でない関数と `#define` が混在する部分的な分岐群)。

```c
static void helper(void)
{
}

#if defined(PLATFORM_LINUX)
#define SAMPLE_LIMIT 4
int sample_limit(void)
{
    return SAMPLE_LIMIT;
}
#endif

int sample_value(void)
{
    helper();
    return 0;
}
```

入力 P4 (`{element}` を置き換える)。

```c
static void helper(void)
{
}

#if defined(PLATFORM_LINUX)
{element}
static void platform_helper(void)
{
}
#endif

void sample_run(void)
{
    helper();
}
```

Table: 入力 P4 の置き換えと期待値

| `{element}` | メッセージに含まれる文字列 |
| --- | --- |
| `#pragma pack(push, 1)` | `6 行目の #pragma` |
| `#undef SAMPLE_LIMIT` | `6 行目の #undef` |
| `#ifndef SAMPLE_LIMIT`、`#define SAMPLE_LIMIT 4`、`#endif` の 3 行 | `7 行目の #define` |
| `static void platform_helper(void);` | `6 行目の プロトタイプ宣言` |

4 通りとも、メッセージは `5 行目の条件付きコンパイルの分岐に` を含みます。

入力 P5 (トップ ダウンの順に適合しており、関数定義の間に入れ子の分岐群の `#define` がある)。

```c
static void first(void);
static void second(void);

void sample_run(void)
{
    first();
}

#if defined(PLATFORM_LINUX)
static void first(void)
{
}

    #ifndef SAMPLE_LIMIT
        #define SAMPLE_LIMIT 4
    #endif

static void second(void)
{
}
#endif
```

入力 V0 (`--verify` の改修前)。

```c
#include "sample.h"

#define SAMPLE_BASE 10

typedef struct sample_info
{
    int value;
} sample_info;

static int helper(const sample_info *info);

static int s_count = 0;

int sample_value(const sample_info *info)
{
    return helper(info) + s_count;
}

static int helper(const sample_info *info)
{
    return info->value + SAMPLE_BASE;
}
```

Table: V0 から作る改修後の入力

| 入力 | V0 からの変更 |
| --- | --- |
| V1 | 変数 `static int s_count = 0;` (直後の空行を含む) を、`helper` の定義の直前へ移す |
| V2 | `typedef struct sample_info` の定義 (直後の空行を含む) を、`static int s_count = 0;` の直前へ移す |
| V3 | `#define SAMPLE_BASE 10` と `typedef struct sample_info` の定義の順序を入れ替える |
| V6 | 変数 `static int s_count = 0;` (直後の空行を含む) を、`typedef struct sample_info` の定義の直前へ移す |

テストでは、V0 の文字列に対する `str.replace` で V1〜V3 と V6 を作ります。

入力 V4 (ファイル全体を 1 つの分岐群で囲むファイル) と V5。

```c
#if defined(PLATFORM_WINDOWS)

int sample_value(void)
{
    return 2;
}

#else

#include <unistd.h>

int sample_value(void)
{
    return (int)getpid();
}

#endif
```

V5 は、V4 の `#include <unistd.h>` (直後の空行を含む) を、`#endif` の直前へ移したものです。

入力 V7 (`static` 関数を初期化子に使う変数の後ろにマクロがある。`app/cplat` の `prompt_windows.c` の書き換えの改修前と同じ形)。

```c
#include "sample.h"

typedef int (*sample_fn)(int value);

static int sample_default(int value)
{
    return value;
}

static sample_fn s_fn = sample_default;

#define SAMPLE_LIMIT 100

int sample_value(int value)
{
    return s_fn(value) + SAMPLE_LIMIT;
}
```

入力 V8 (V7 を手作業で規範に合わせたもの。変数が、後ろにあった `#define SAMPLE_LIMIT 100` を飛び越えて、前方プロトタイプ宣言の後ろへ移る)。

```c
#include "sample.h"

typedef int (*sample_fn)(int value);

#define SAMPLE_LIMIT 100

static int sample_default(int value);

static sample_fn s_fn = sample_default;

int sample_value(int value)
{
    return s_fn(value) + SAMPLE_LIMIT;
}

static int sample_default(int value)
{
    return value;
}
```

入力 V9 (最初の関数定義より前にある変数の後ろに、マクロと静的表明がある。`app/cplat` の `elevated_process.c` の書き換えの改修前と同じ形)。

```c
#include "sample.h"

#define SAMPLE_FLAG_A "--a"

static char s_path[SAMPLE_PATH_MAX] = {0};

#define SAMPLE_FLAG_B "--b"
#define SAMPLE_FLAG_C "--c"

static_assert(sizeof(SAMPLE_FLAG_B) == sizeof(SAMPLE_FLAG_C), "same length");

static int helper(void)
{
    return s_path[0];
}

int sample_value(void)
{
    return helper();
}
```

入力 V10 (V9 を手作業で書き換えたもの。変数が、後ろにあった 2 つの `#define` と静的表明を飛び越えて、前方プロトタイプ宣言の後ろへ移る)。

```c
#include "sample.h"

#define SAMPLE_FLAG_A "--a"

#define SAMPLE_FLAG_B "--b"
#define SAMPLE_FLAG_C "--c"

static_assert(sizeof(SAMPLE_FLAG_B) == sizeof(SAMPLE_FLAG_C), "same length");

static int helper(void);

static char s_path[SAMPLE_PATH_MAX] = {0};

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return s_path[0];
}
```

入力 V11 (変数が 2 つある)。

```c
static int s_first = 0;
static int s_second = 0;

int sample_value(void)
{
    return s_first + s_second;
}
```

V12 は、V11 の 1 行目と 2 行目を入れ替えたものです。

> [!NOTE]
> V7 は、現在の `reorder_text` が `前方プロトタイプ宣言より前に置かれます` として停止する形です。V9 を `reorder_text` へ渡すと、変数を移さずに並べ替えます。V8 と V10 は、どちらも手作業の書き換えを表す入力であり、`reorder_text` の出力とは比べません。

入力 P6 と期待値 P6。

```c
#include "sample.h"

#if defined(PLATFORM_WINDOWS)

static int helper(void)
{
    return 2;
}

int sample_value(void)
{
    return helper();
}

#elif defined(PLATFORM_LINUX)

    #include <unistd.h>

static int helper(void)
{
    return (int)getpid();
}

int sample_value(void)
{
    return helper();
}

#endif
```

```c
#include "sample.h"

#if defined(PLATFORM_WINDOWS)

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return 2;
}

#elif defined(PLATFORM_LINUX)

    #include <unistd.h>

static int helper(void);

int sample_value(void)
{
    return helper();
}

static int helper(void)
{
    return (int)getpid();
}

#endif
```

### 受入条件

- `PYTHONSAFEPATH=1 python3 -B app/general/bin_test/test_reorder_c_topdown.py` が、35 件 (既存 18 件、追加 17 件) すべてに合格する。
- テストが外部コンパイラを呼び出さず、スキップするテストがない。

## W5 coding-guideline.md の更新

`app/general/docs/coding-guideline.md` の `### 検証` 節 (630〜671 行目) を、次のとおり書き換えます。ほかの節は変更しません。

Table: 検証節の書き換え

| 現在の記載 | 書き換え後 |
| --- | --- |
| 「コメント、文字列リテラル、文字リテラルを除いたファイル スコープの関数定義と関数宣言を対象とし、前処理の条件は評価せず、すべての分岐を 1 つの並びとして扱います。」 | 「コメント、文字列リテラル、文字リテラルを除いたファイル スコープの関数定義と関数宣言を対象とし、前処理の条件は評価しません。」とし、その後ろに段落 A を追加する |
| 「同名の関数が条件付きコンパイルの複数の分岐に現れる場合、定義は最初に現れた位置で 1 つの関数として扱い、`non-topdown-order` では各定義の位置をそれぞれ評価します。宣言は、どの分岐にあっても宣言ありとします。」 | 「1 つの並びの中で、同名の関数が条件付きコンパイルの複数の分岐に現れる場合、定義は最初に現れた位置で 1 つの関数として扱い、`non-topdown-order` では各定義の位置をそれぞれ評価します。宣言は、同じ並びの中であれば、どの分岐にあっても宣言ありとします。」 |
| 「波括弧や丸括弧の対応がとれず解析できないファイルは、`parse-error` のエラーとして報告します。」 | 「波括弧や丸括弧、または条件付きコンパイルの指令 (`#if` と `#endif` など) の対応がとれず解析できないファイルは、`parse-error` のエラーとして報告します。」 |
| 「前処理の分岐をまたいで要素を移しません。関数定義を含む部分的な分岐は分岐全体を 1 つの単位として移し、前方プロトタイプ宣言は同じ条件の分岐に入れて置きます。」 | 段落 B に置き換える |
| 「自動で並べ替えられない構造 (関数定義の間の `#pragma` や `#undef` など) を検出した場合は、ファイルを変更せずに理由を表示して終了コード 1 を返します。その場合は手作業で書き換え、`--verify` で等価性を検証します。」 | 段落 C に置き換える |
| 等価性の検証の箇条書き (4 項目) | 既存の 4 項目の後ろに箇条書き D の 5 項目を追加し、その後ろに段落 E を追加する |

段落 A:

```markdown
関数定義を含む要素が 1 つの条件付きコンパイルの分岐 (`#if` から `#endif` まで) だけであるファイルは、その分岐の `#if`、`#elif`、`#else` の区間を、それぞれ独立した並びとして検査します。区間の内側がさらに同じ形であれば、内側の区間ごとに検査します。  
区間より前の、分岐の外側にある `static` 関数のプロトタイプ宣言は、どの区間でも宣言ありとします。ほかの区間の中の宣言は、宣言ありとしません。  
それ以外のファイルは、すべての分岐を 1 つの並びとして検査します。
```

段落 B:

```markdown
前処理の分岐をまたいで要素を移しません。関数定義だけを含む部分的な分岐は分岐全体を 1 つの単位として移し、前方プロトタイプ宣言は同じ条件の分岐に入れて置きます。  
関数定義を含む部分的な分岐に、関数定義以外の要素 (`#include`、`#define`、`#undef`、`#pragma`、型の定義、静的表明、変数、プロトタイプ宣言など) が入れ子の分岐の中を含めて 1 つでもある場合は、並べ替えません。
```

段落 C:

```markdown
自動で並べ替えられない構造 (関数定義と関数定義以外の要素が混在する部分的な分岐、関数定義の間の `#pragma` や `#undef` など) を検出した場合は、ファイルを変更せずに理由と行番号を表示して終了コード 1 を返します。その場合は、関数定義以外の要素を関数定義の分岐から分けるなど手作業で書き換え、`--verify` で等価性を検証します。
```

箇条書き D:

```markdown
- 改修前に最初の関数定義より前にあった関数定義以外の要素 (ファイル内補助関数の前方プロトタイプ宣言を除く) が、改修後もすべての関数定義より前にある。ファイル全体を 1 つの条件で囲むファイルでは、条件の区間ごとにも同じことを確かめる。
- 上記の要素のうち変数以外の要素 (`#include`、マクロ、型の定義、静的表明、`#pragma` など) が、改修後にファイル内補助関数の前方プロトタイプ宣言より後ろへ移っていない。
- 同じ前処理の条件の下にある、関数定義と変数以外の要素 (`#include`、マクロ、型の定義など。ファイル内補助関数の前方プロトタイプ宣言を除く) 同士の順序が、改修前後で同じである。
- 同じ前処理の条件の下にある変数同士の順序が、改修前後で同じである。
- 変数が、改修前に同じ前処理の条件の下で自分より前にあった変数以外の要素より前へ移っていない。変数が、後ろにあったマクロや型の定義より後ろへ移ることは認める。
```

段落 E:

```markdown
等価性の検証は、ヘッダーが宣言する名前や、OS ごとの条件の評価を扱いません。書き換えた後は、対象の app をビルドして確かめます。
```

箇条書き D の 1 項目めは W2 の検査 2、2 項目めは検査 3、3〜5 項目めは検査 4 の規則 4a、4b、4c に対応します。

### 受入条件

- `python3 framework/docsfw/bin/text_style_jp.py --dry-run app/general/docs/coding-guideline.md` が変更を表示しない (表示する場合は `--in-place` で整形し、再度確かめる)。
- `### 検証` 節の記載が、W1 と W2 の振る舞いと一致する。
- `git diff -- app/general/docs/coding-guideline.md` の変更が `### 検証` 節の中だけである。

## W6 第 1 段の局所検証

W1〜W5 の完了後に、次の順で実行します。

Table: 第 1 段の検証

| 順 | コマンド | 合格の条件 |
| --- | --- | --- |
| 1 | `PYTHONSAFEPATH=1 make bin-test BIN_TEST_ARGS=app/general` | 終了コード 0。想定外のスキップがない |
| 2 | `python3 app/general/bin/check-python-import-path.py` | 終了コード 0 |
| 3 | `python3 app/general/bin/check_c_topdown.py` | 対象 268 ファイル、エラー 0 件、警告 0 件、終了コード 0 |
| 4 | 混在の全件確認 | `process.c` と `sym_loader_resolve.c` の 2 件 |
| 5 | 最小再現の確認 (次の手順) | 手順のすべての期待に一致する |
| 6 | 過去の書き換えの再検証 (最小再現の確認の後ろに示すコマンド) | `対象 96 ファイル、不合格 0 ファイル` を表示する |

最小再現の確認は、次の手順で行います。

1. `$TMP/repro/app/repro/prod/src/` を作り、W4 の入力 P1 を `repro_helper_mixed.c`、入力 P2 を `repro_split_mixed.c` として置きます。同じ 2 ファイルを `$TMP/repro/before/` へ複製します。
2. `$TMP/repro` で `git init -q` と `git add -f app` を実行します。対象の判定 (Git で追跡されたファイルだけを扱う) を満たすための、一時ディレクトリの中だけの操作です。ワークスペースのリポジトリには書き込みません。
3. 改修前の 2 ファイルが、`gcc -std=c17 -Wall -Wextra -Werror -fsyntax-only -DPLATFORM_LINUX` と `-DPLATFORM_WINDOWS` の両方に合格することを確かめます。
4. `python3 app/general/bin/reorder_c_topdown.py --in-place $TMP/repro/app/repro/prod/src` を実行します。終了コードが 1 で、2 ファイルとも `自動で並べ替えられません` と `混在しています` を表示し、`対象 2 ファイル、変更 0 ファイル、並べ替えられない 2 ファイル` を表示することを確かめます。`cmp` で、2 ファイルが `$TMP/repro/before/` の複製と同じであることを確かめます。
5. 改修前のツールの誤った出力を作ります。`git show HEAD:app/general/bin/check_c_topdown.py` と `git show HEAD:app/general/bin/reorder_c_topdown.py` を `$TMP/repro/old_bin/` へ取り出します (改修をコミットした後に実行する場合は、改修の直前のコミットを指定します)。2 ファイルを `$TMP/repro/old/app/repro/prod/src/` へ複製し、手順 2 と同じく一時リポジトリにしてから、`python3 $TMP/repro/old_bin/reorder_c_topdown.py --in-place` を実行します。
6. 手順 5 の出力が、`gcc -std=c17 -Wall -Wextra -Werror -fsyntax-only -DPLATFORM_LINUX` に失敗することを確かめます (改修前のツールの誤った並べ替えの再現)。
7. `python3 app/general/bin/reorder_c_topdown.py --verify $TMP/repro/before/<ファイル> $TMP/repro/old/app/repro/prod/src/<ファイル>` を 2 ファイルに実行します。どちらも終了コードが 1 で、`関数定義より後ろへ移っています` を表示することを確かめます。

過去の書き換えの再検証は、次のコマンドで行います。`app/cplat` の `1780861a` (81 ファイル) と `192376be` (8 ファイル)、`app/porter` の `2ae36e9` (7 ファイル) は、過去に関数をトップ ダウンの順へ書き換えたコミットです。いずれも、Linux と Windows のビルドとテストに合格しています。順序検査を加えた `verify_texts` が、この 96 ファイルの書き換えをすべて合格とすることを確かめます。Git の読み取りだけを行います。

```bash
python3 -B - <<'EOF'
import subprocess
import sys
sys.path.insert(0, "app/general/bin")
import reorder_c_topdown as reorder

total = 0
failed = 0
for repo, revision in (("app/cplat", "1780861a"), ("app/cplat", "192376be"), ("app/porter", "2ae36e9")):
    def git(*args):
        return subprocess.run(["git", "-C", repo, *args], capture_output=True, check=True).stdout.decode("utf-8")
    for name in git("diff", "--name-only", f"{revision}^", revision).split():
        if not name.endswith(".c"):
            continue
        total += 1
        problems = reorder.verify_texts(git("show", f"{revision}^:{name}"), git("show", f"{revision}:{name}"))
        if problems:
            failed += 1
            print(f"{repo} {revision} {name}: {problems[0]}")
print(f"対象 {total} ファイル、不合格 {failed} ファイル")
EOF
```

不合格のファイルがある場合は、ツールの仕様を独断で変えずに、メッセージと対象の書き換えを報告します。

## W7 process.c の分離

対象は `app/cplat/prod/libsrc/cplat/runtime/process.c` です。「第 2 段の着手条件」を満たしてから着手します。

### 手順

1. 着手の直前に、「第 2 段の着手条件」の表の 2 つのコマンドを実行します。`git -C app/cplat merge-base --is-ancestor 4fba2fb8 HEAD` の終了コードが 0 で、`git -C app/cplat status --short -- prod/libsrc/cplat/runtime/process.c prod/libsrc/cplat/runtime/sym_loader_resolve.c` の出力が空であることを確かめます。どちらかを満たさない場合は着手せずに報告します。
2. `git -C app/cplat show HEAD:prod/libsrc/cplat/runtime/process.c > $TMP/process.before.c` で、改修前のファイルを取り出します。
3. 関数 `exec_with_path` の定義の直前 (`setup_child_stdio` 系の関数の閉じ波括弧と、`/* Doxygen コメントは、宣言に記載 */` の間。現在の 1299〜1301 行目) にある次の 3 行と、その直後の空行 1 行を削除します。

```c
    #ifndef NAME_MAX
        #define NAME_MAX 255
    #endif /* NAME_MAX */
```

4. ファイルの先頭側の `#if defined(PLATFORM_LINUX)` (現在の 33 行目) の区間の中で、`SYS_pidfd_open` の補完定義の `#endif` (現在の 51 行目) の直後の空行の後ろ、`extern char **environ;` の前に、削除した 3 行と空行 1 行を同じ字下げのまま挿入します。挿入後は次の並びになります。

```c
    #ifndef SYS_pidfd_open
        #define SYS_pidfd_open 434L
    #endif

    #ifndef NAME_MAX
        #define NAME_MAX 255
    #endif /* NAME_MAX */

extern char **environ;
#elif defined(PLATFORM_WINDOWS)
```

`NAME_MAX` を定義する `<limits.h>` は 28 行目で取り込み済みであり、移動先はその後ろです。コメントと、ほかの行は変更しません。

### 受入条件

- `python3 app/general/bin/reorder_c_topdown.py --verify $TMP/process.before.c app/cplat/prod/libsrc/cplat/runtime/process.c` が `等価性の検証に合格しました` を表示し、終了コード 0 になる。
- `python3 app/general/bin/check_c_topdown.py app/cplat/prod/libsrc/cplat/runtime/process.c` がエラー 0 件、警告 0 件になる。
- `clang-format --dry-run -Werror app/cplat/prod/libsrc/cplat/runtime/process.c` が終了コード 0 になる。
- `python3 app/general/bin/check_c_blank_lines.py app/cplat/prod/libsrc/cplat/runtime/process.c` の検出が、改修前と同じ 15 件である (既存の検出であり、この作業では直さない)。
- `git -C app/cplat diff --stat -- prod/libsrc/cplat/runtime/process.c` が、挿入 4 行、削除 4 行である。

## W8 sym_loader_resolve.c の分離

対象は `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` です。「第 2 段の着手条件」を満たしてから着手します。

### 手順

1. `git -C app/cplat show HEAD:prod/libsrc/cplat/runtime/sym_loader_resolve.c > $TMP/sym_loader_resolve.before.c` で、改修前のファイルを取り出します。
2. 関数 `wait_for_entry_lock_initialization` の定義がある `#if defined(PLATFORM_LINUX)` の分岐群 (現在の 276〜291 行目) から、変数の定義の行 (現在の 290 行目) と、その直前の空行 1 行を削除します。分岐群は次の形になります。

```c
#if defined(PLATFORM_LINUX)
/*
 * エントリ ロックの初期化完了を待機する間、CPU を他のスレッドへ譲る。
 */
static void wait_for_entry_lock_initialization(cplat_sym_loader_entry *fobj)
{
    (void)fobj;
    /*
     * Linux の sched_yield() は常に成功するため、戻り値は明示的に破棄する。
     * see: https://man7.org/linux/man-pages/man2/sched_yield.2.html
     */
    (void)sched_yield();
}
#endif /* PLATFORM_LINUX */
```

3. 前方プロトタイプ宣言の最後の行 `static void fail_locked(cplat_sym_loader_entry *fobj);` (現在の 79 行目) の直後に、空行 1 行と次の 3 行を挿入します。挿入した分岐群と、最初の関数定義の前の `/* Doxygen コメントは、宣言に記載 */` の間は、空行 1 行にします。

```c
#if defined(PLATFORM_LINUX)
static void (*s_entry_lock_wait_hook)(cplat_sym_loader_entry *fobj) = wait_for_entry_lock_initialization;
#endif /* PLATFORM_LINUX */
```

変数の初期化子が参照する `wait_for_entry_lock_initialization` の前方プロトタイプ宣言は、60〜62 行目にあります。  
テスト用の `test/src/libcplatTest/runtime/symLoaderResolveTest/sym_loader_resolve.inject.c` は、この変数を名前で参照するだけであり、変更しません。

### 受入条件

- `python3 app/general/bin/reorder_c_topdown.py --verify $TMP/sym_loader_resolve.before.c app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` が `等価性の検証に合格しました` を表示し、終了コード 0 になる。
- `python3 app/general/bin/check_c_topdown.py app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` がエラー 0 件、警告 0 件になる。
- `clang-format --dry-run -Werror app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` が終了コード 0 になる。
- `python3 app/general/bin/check_c_blank_lines.py app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` の検出が、改修前と同じ 16 件である (既存の検出であり、この作業では直さない)。
- `git -C app/cplat diff --stat -- prod/libsrc/cplat/runtime/sym_loader_resolve.c` が、挿入 4 行、削除 2 行である。

## W9 app/cplat の検証

W7 と W8 の完了後に、次の順で実行します。

Table: 第 2 段の検証

| 順 | コマンド | 合格の条件 |
| --- | --- | --- |
| 1 | `make -C app/cplat` | 終了コード 0 |
| 2 | `make -C app/cplat test` | 終了コード 0。失敗するテストがない |
| 3 | `find app/cplat -name '*.warn' -size +0` | 出力が空である。出力がある場合は内容を確かめ、この作業に起因する警告を直す |
| 4 | `python3 app/general/bin/check_c_topdown.py` | エラー 0 件、警告 0 件、終了コード 0 |
| 5 | 混在の全件確認 | 混在する分岐群 0 件 |

`make -C app/cplat test` は、製品のソースを取り込むテスト (`processTest`、`symLoaderResolveTest` など) の複製を作り直してから実行します。ほかの `make` が動いていないことを確かめてから実行します。

## W10 CI の確認

ユーザーの指示によるコミットと push の後に、GitHub Actions の CI を確かめます。

- `build-and-test-windows` ジョブが成功する (`PYTHONSAFEPATH=1` での `make bin-test` と、`app/cplat` のビルドと単体テストを含む)。
- Linux の各ジョブが成功する。
- `warnings-summary` の注釈と `*-warns` の成果物に、この案件に起因する警告がない。

## 知見の反映計画

Table: 正本ドキュメントとコード コメントへの反映

| 反映先 | 反映する内容 | 作業単位 |
| --- | --- | --- |
| `app/general/docs/coding-guideline.md` の `### 検証` 節 | `check_c_topdown.py` の区間ごとの検査、`reorder_c_topdown.py` が混在する部分的な分岐で停止すること、`--verify` の順序の条件、コンパイルによる確認との役割分担 | W5 |
| `app/general/bin/check_c_topdown.py` の docstring | 共有する分岐木の部品、区間ごとの検査の規則 | W1 |
| `app/general/bin/reorder_c_topdown.py` の docstring | 混在する部分的な分岐で停止すること、`--verify` の順序の条件 | W2 |

## 受入条件

次の条件をすべて満たすことをもって、この案件の完了とします。

1. `reorder_c_topdown.py` が、混在する分岐群を検出した場合にファイルを変更せず、理由と行番号を表示して終了コード 1 で停止する。`--verify` と `--in-place` の書き込み前の検証が、関数定義以外の要素の後退、変数以外の要素同士と変数同士の順序の入れ替わり、および変数の前方への移動を不合格にし、変数が後ろにあったマクロや型の定義より後ろへ移る書き換えを合格にする (W2、W4、W6)。
2. `python3 app/general/bin/check_c_topdown.py` の全対象実行が、エラー 0 件、警告 0 件、終了コード 0 になる (W1、W6、W9)。
3. Linux (WSL) で、`PYTHONSAFEPATH=1 make bin-test BIN_TEST_ARGS=app/general`、`python3 app/general/bin/check-python-import-path.py`、および最小再現の確認に合格する (W6)。
4. `app/general/docs/coding-guideline.md` の記載が新しい仕様と一致し、`text_style_jp.py` の確認に合格する (W5)。
5. `app/cplat` の `process.c` と `sym_loader_resolve.c` の混在する分岐群が分離され、Linux の `app/cplat` のビルドと単体テストに合格し、混在の全件確認が 0 件になる (W7、W8、W9)。
6. ユーザーの指示による push の後に、GitHub Actions の CI (`build-and-test-windows`) の成功を確認できる (W10)。
