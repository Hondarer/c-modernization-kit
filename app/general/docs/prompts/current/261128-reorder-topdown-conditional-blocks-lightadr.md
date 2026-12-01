<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-01 19:15:00 JST
最終更新エージェント: claude code (セッション ID: session_01KJc53SJRB158pcoMsVAZVz)
稼働 OS: Linux (WSL)
上流文書: `261128-reorder-topdown-conditional-blocks-overview.md` (全体管理文書)、`261128-reorder-topdown-conditional-blocks-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261128 トップ ダウン条件分岐の扱い修正 簡易 ADR

ファイル名: `261128-reorder-topdown-conditional-blocks-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-継続案件の立ち上げと前提合意による進行方針) | 継続案件の立ち上げと前提合意による進行方針 | 2026-11-28 | 初期依頼 (2026-11-28 対話) |
| [LADR-002](#ladr-002-部分条件分岐における混在判定と停止動作) | 部分条件分岐における混在判定と停止動作 | 2026-11-30 | [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作)、[Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) |
| [LADR-003](#ladr-003---verify-への順序検査追加とコンパイル確認との役割分担) | `--verify` への順序検査追加とコンパイル確認との役割分担 | 2026-12-01 | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担)、[Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い) |
| [LADR-004](#ladr-004-bl-004-の同時対応と-check_c_topdownpy-への分岐木共有) | BL-004 の同時対応と `check_c_topdown.py` への分岐木共有 | 2026-11-30 | [Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) |
| [LADR-005](#ladr-005-コーディング規範の更新と-appcplat-残存-2-ファイルの分離) | コーディング規範の更新と `app/cplat` 残存 2 ファイルの分離 | 2026-12-01 | [Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い)、[Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定) |
| [LADR-006](#ladr-006-単体テストの追加範囲と外部コンパイラ非依存の方針) | 単体テストの追加範囲と外部コンパイラ非依存の方針 | 2026-11-30 | [Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い) |
| [LADR-007](#ladr-007-linuxwindows-の検証方法と完了条件) | Linux・Windows の検証方法と完了条件 | 2026-11-30 | [Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) |

## LADR-001 継続案件の立ち上げと前提合意による進行方針

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`../past/261125-topdown-function-order-backlog.md` の BL-006 (優先度 高) として記録された、`app/general/bin/reorder_c_topdown.py` による条件付きコンパイル分岐の誤移動と `--verify` の検出漏れを解消する必要があります。あわせて、関連する BL-004 (複数分岐に完全な実装を持つ 2 ファイルと `check_c_topdown.py` の判定) の扱いも含め、実装前に設計方針を合意する進め方を確定します。

### 得られた事実

- `app/general/bin/reorder_c_topdown.py` は、`find_regions` (139〜154 行目) でファイル全体を 1 つの `#if` で囲む場合だけ分岐内へ降り、分岐外にも関数定義がある場合はファイル全体を 1 つの範囲として処理する。
- 同ツールの `classify` (313〜332 行目) は、関数定義を含む部分的な `Group` に非関数要素 (`#include`、`#define`、型定義、ファイル内変数、`#pragma`、プロトタイプ宣言) が混在していても、定義がすべて `static` なら `Unit("helper")`、すべて非 `static` なら `Unit("main")` として分岐全体を 1 単位で移動する。
- 同ツールの `make_units` (260〜261 行目) と `split_group` (268〜308 行目) は、`static` 関数と非 `static` 関数が混在する部分的な `Group` について、`static` 関数だけを `Unit("helper")` へ分け、非関数要素を非 `static` 関数とともに `Unit("main")` 側へ残す。このため、生成済みプロトタイプ宣言や入口関数 (`main`、`wmain`) の後ろへ非関数要素が移動する。
- 同ツールの `verify_texts` (509〜548 行目) は `Counter((element.context, element.tokens))` によるマルチ セット比較であり、要素の前後関係を検査しない。
- 作業用一時ディレクトリに作成した最小再現 C ファイル 2 件 (`repro_helper_mixed.c`、`repro_split_mixed.c`) では、変換前は `gcc -std=c17 -Wall -Wextra -Werror -fsyntax-only` に合格し、`reorder_c_topdown.py --in-place`、`--verify`、`check_c_topdown.py` もいずれも終了コード 0 で合格したにもかかわらず、変換後は型未定義・暗黙宣言・未宣言識別子・型競合でコンパイルに失敗した。
- 2026-11-28 時点の `app/*/prod/` 対象 259 ファイル (第一者管理 `.c`) を走査した結果、ファイル全体が 1 つの `#if` で囲まれるファイルは 41 ファイル (うち複数分岐に関数定義を持つ BL-004 該当は `console.c` と `etw-viewer.c` の 2 ファイル)、部分的な `#if` 分岐に関数定義を含むファイルは 18 ファイル、そのうち現在も部分分岐内に関数定義と非関数要素が混在するファイルは 2 ファイル (`app/cplat/prod/libsrc/cplat/runtime/process.c:688`、`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c:269`) であった。
- 2026-11-28 時点の `python3 app/general/bin/check_c_topdown.py` の全対象実行結果は、対象 259 ファイル、エラー 7 件 (`console.c` 5 件、`etw-viewer.c` 2 件)、警告 0 件、終了コード 1 であった。
- 2026-12-01 の再測 (Windows 側の変更のマージ後。ルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`app/cjson` `02d5fab`) では、対象は 268 ファイル、ファイル全体が 1 つの `#if` で囲まれるファイルは 44 ファイル (複数分岐に関数定義を持つのは同じ 2 ファイル)、部分的な `#if` 分岐に関数定義を含むファイルは 19 ファイル、混在は同じ 2 ファイル (`process.c:998`、`sym_loader_resolve.c:276`) であった。`check_c_topdown.py` の全対象実行結果は、同じエラー 7 件、警告 0 件、終了コード 1 であった。最小再現 2 件は、現在のツールでも同じ誤変換を再現した。

### 決定

`../past/261125-topdown-function-order-backlog.md` の BL-006 (および関連する BL-004 の扱い確認) について、案件名 `261128-reorder-topdown-conditional-blocks` として `app/general/docs/prompts/current/` に検討文書一式を作成し、`agree-before-implement` スキルの手順で進める。フェーズ 1 ではソース コード、ツール、既存文書 (対策元 backlog の BL-006・BL-004 への継続作業開始の追記を除く) を変更せず、`make` および Git の書き込み操作も行わず、Q&A の提示後にユーザー回答の受付で停止する。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:33 | 初期依頼 (対話) | 新案件 `261128-reorder-topdown-conditional-blocks` を検討段階 (フェーズ 1) まで作成 | 元の backlog の BL-006 (関連 BL-004) について、`reorder_c_topdown.py` の現状実装の特定、scratchpad での最小再現、`app/` 配下の概数調査を行い、overview・discussion・lightadr・backlog を作成してユーザー回答の受付を `← **CURRENT**` として停止する。対策元 backlog の BL-006 (扱うなら BL-004) の継続作業での経緯と対処への追記のみ許可し、Git 書き込みと `make` は禁止 | 新規に決定 |

## LADR-002 部分条件分岐における混在判定と停止動作

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

`reorder_c_topdown.py` が関数定義と非関数要素の混在する部分的な条件付きコンパイル分岐を 1 つの関数単位として移動したため、`#include`・マクロ・型定義・ファイル内変数・`#pragma` 等が主たる関数や前方プロトタイプ宣言の後ろへ移り、コンパイル エラーが発生していました。混在分岐を検出したときの基本動作と、混在と判定する要素の境界を確定する必要があります。

### 得られた事実

- 現行 `app/*/prod/` 259 ファイル (2026-11-28 実測) のうち、部分的な `#if` 分岐に関数定義を含むファイルは 18 ファイルであり、そのうち関数定義と非関数要素が混在しているのは 2 ファイル (`process.c`、`sym_loader_resolve.c`) のみである。
- 現行の `reorder_c_topdown.py` は、`classify` (315〜326 行目) と `split_group` (268〜308 行目) で部分的な `Group` 内の非関数要素を検査しておらず、`declared_names` (334〜342 行目) も関数定義を含む分岐内の既存 `static` プロトタイプ宣言を除外しているため、重複宣言生成の潜在問題もある。

### 決定

部分的な条件付きコンパイル分岐 (`find_regions` が分岐内へ降りない `Group`、およびファイル全体分岐の内側にある入れ子の部分分岐) に関数定義と関数定義以外のファイル スコープ要素 (`#include`、`#define`、`#undef`、`#pragma`、型定義、静的表明、変数、プロトタイプ宣言など、入れ子分岐内を含む) が 1 つでも混在している場合は、例外を設けずすべて混在と判定する。混在を検出した場合は、ファイルを変更せずに理由と行番号を表示して `Unsupported` (終了コード 1) で停止し、手作業での分離を求める。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:13 | [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) | A: 部分的な条件付きコンパイル分岐に関数定義と非関数要素が混在している場合は、自動で書き換えずに理由と行番号を表示して停止 (`Unsupported`、終了コード 1) し、手作業での分離を求める | なし | 新規に決定 |
| 2026-11-30 07:13 | [Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) | A: 関数定義を含む部分的な条件付きコンパイル分岐内に、関数定義以外のファイル スコープ要素 (`#include`、`#define`、`#undef`、`#pragma`、型定義、静的表明、変数、プロトタイプ宣言) が 1 つでも含まれる場合 (入れ子分岐内を含む) は、例外を設けずすべて混在と判定する | なし | 混在判定の境界を追記して確定 |

## LADR-003 --verify への順序検査追加とコンパイル確認との役割分担

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

現行の `reorder_c_topdown.py --verify` (`verify_texts` 509〜548 行目) は要素のマルチ セット比較のみを行っており、`#include`・マクロ・型定義・変数が関数定義や前方プロトタイプ宣言の後ろへ移動しても合格していました。`--verify` に追加する静的順序検査の範囲と、書き換え後のコンパイル確認との役割分担を確定する必要があります。

### 得られた事実

- 最小再現 2 件 (`repro_helper_mixed.c`、`repro_split_mixed.c`) では、変換後に GCC 構文確認が失敗したにもかかわらず、`verify_texts` は終了コード 0 を返した。
- Python の簡易パーサーは外部ヘッダーの展開や OS 別のマクロ評価を行わない。
- 規範 (`app/general/docs/coding-guideline.md` の「ファイル全体の構成」) は、マクロと型の定義、前方プロトタイプ宣言、変数の順に置くと定めている。`static` 関数を初期化子に使う変数が、マクロや型の定義より前にある場合は、変数を前方プロトタイプ宣言の後ろへ移すため、変数は後ろにあったマクロや型の定義を飛び越える。
- 過去の実際の書き換え 96 ファイル (`app/cplat` の `1780861a` 81 ファイル、`192376be` 8 ファイル、`app/porter` の `2ae36e9` 7 ファイル。いずれも現行の `--verify` と Linux・Windows のビルドとテストに合格) に、順序検査の試作を当てた (2026-12-01)。変数を含むすべての要素の順序の一致を求める規則では、`prompt_windows.c` (変数 `s_cancel_sync_io_fn`) と `elevated_process.c` (変数 `s_result_target_path`) の 2 ファイルが不合格になった。下記の決定の規則では、96 ファイルすべてが合格した。
- 同じ試作で、`prompt_windows.c` と `elevated_process.c` の書き換えを模した入力は合格し、変数を型の定義より前へ移した入力、変数同士の順序を入れ替えた入力、マクロと型の定義を入れ替えた入力は不合格になった。現行の単体テスト 18 件は、試作の検査を加えた状態でもすべて合格した。

### 決定

`reorder_c_topdown.py --verify` (および `--in-place` の書き込み前検証) には、現行の等価条件に加えて次の順序検査を追加する。

1. 改修前に最初の関数定義より前にあった非関数要素 (既存の `static` プロトタイプ宣言を除く) が、改修後にいずれかの関数定義より後ろに配置されている場合は不合格とする。
2. 改修前に最初の関数定義より前にあった、変数以外の非関数要素 (`#include`、`#define`、型定義、静的表明、`#pragma` 等) が、改修後に `static` 前方プロトタイプ宣言より後ろに配置されている場合は不合格とする。
3. 同じ前処理条件に属する非関数要素 (既存の `static` プロトタイプ宣言を除く) の相対順序は、次の 3 点を確かめ、いずれかを満たさない場合は不合格とする。既存 `static` プロトタイプ宣言の位置調整は許容する。
    - 変数以外の要素同士の順序が、改修前後で同じである。
    - 変数同士の順序が、改修前後で同じである。
    - 変数が、改修前に自分より前にあった変数以外の要素より前へ移っていない。
4. 変数が、改修前に自分より後ろにあった同じ条件の変数以外の要素 (マクロ、型の定義、`#include` など) より後ろへ移ることは許容する。

ヘッダー由来シンボルや各プラットフォームの条件分岐ごとの完全な型・宣言整合性の確認は、書き換え後のコンパイル確認 (`make` および CI) で担保する。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:13 | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) | A: `--verify` (および `--in-place` 書き込み前検証) に「改修前に先頭側にあった非関数要素が関数定義・前方プロトタイプ宣言の後ろへ後退していないこと、および非関数要素同士の相対順序が崩れていないこと」の検査を追加し、ヘッダー由来シンボルや各プラットフォームでの完全な検証は書き換え後のコンパイル確認 (`make`・CI) で担保する | なし | 新規に決定 |
| 2026-12-01 19:02 | [Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い) | A: 変数が、同じ条件の変数以外の要素より後ろへ移ることを許容する。変数以外の要素同士の順序、変数同士の順序、および変数が変数以外の要素より前へ移らないことを確かめる | なし | 決定の 3 を 3 つの規則へ書き換え、4 (変数の後ろへの移動の許容) を追加 |

## LADR-004 BL-004 の同時対応と check_c_topdown.py への分岐木共有

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

`../past/261125-topdown-function-order-backlog.md` の BL-004 により、ファイル全体が `#if defined(PLATFORM_WINDOWS) ... #elif defined(PLATFORM_LINUX) ... #endif` で囲まれた 2 ファイル (`console.c`、`etw-viewer.c`) で `check_c_topdown.py` が計 7 件の `non-topdown-order` エラーを報告し、全対象実行が終了コード 1 になっていました。BL-004 を本案件で同時に扱うか、および解消方針を確定する必要があります。

### 得られた事実

- `app/general/docs/coding-guideline.md` (515 行目) は「ファイル全体を 1 つの条件で囲むファイル (OS 別の実装ファイルなど) では、条件の内側でファイル全体の構成に従います」と定めている。
- `reorder_c_topdown.py` の `find_regions` (139〜154 行目) はすでにファイル全体を囲む 1 つの分岐の各分岐を独立した範囲として扱うが、`check_c_topdown.py` の `check_text` (304〜365 行目) は全分岐を 1 列に並べて評価している。

### 決定

BL-004 を本案件に含め、`check_c_topdown.py` において関数定義をすべて含む 1 つの前処理分岐の各分岐を独立した並びとして評価するよう改修する。前処理分岐木の構築と範囲分割ロジック (`Branch`、`Group`、`build_tree`、`find_regions` 等) は `check_c_topdown.py` へ配置して `reorder_c_topdown.py` と共有し、`app/cplat` の `console.c`・`etw-viewer.c` の OS 別ファイル分割は行わない。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:13 | [Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) | A: BL-004 も本案件に含め、`check_c_topdown.py` において関数定義をすべて含む 1 つの前処理分岐の各分岐を独立した並びとして評価するよう改修する (分岐木ロジックを `reorder_c_topdown.py` と共有し、`app/cplat` のファイル分割は行わない) | なし | 新規に決定 |

## LADR-005 コーディング規範の更新と app/cplat 残存 2 ファイルの分離

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

今回のツール改修に伴う `app/general/docs/coding-guideline.md` の更新範囲と、現行 `app/cplat` に残存する部分分岐混在の 2 ファイル (`process.c`、`sym_loader_resolve.c`) を本案件で整えるかを確定する必要があります。

### 得られた事実

- `app/general/docs/coding-guideline.md` の「関数の記載順と前方宣言 > 検証」節 (591〜633 行目) に、`check_c_topdown.py`、`reorder_c_topdown.py`、`--verify` の仕様が記載されている。
- 2026-11-30 時点で `git -C app/cplat status` を確認したところ、別セッションの案件 `261129-clock-time-types` (`app/cplat/docs/prompts/current/261129-clock-time-types-*`、WBS 4.2 実装中) が `app/cplat/prod/libsrc/cplat/runtime/process.c` (207 行差分) および `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` (6 行差分) の双方を変更中である。
- 2026-12-01 時点では、`261129-clock-time-types` の実装は `app/cplat` にコミット済み (HEAD `8a6caad2`) で、CI の実行 46540921063 は全ジョブが成功している。同案件は第 3 ゲート (成果物の承認) の手前にあり、仕様との不一致 2 件 (BL-101、BL-102) が判断待ちである。対象 2 ファイルに未コミットの変更はない。
- 2026-12-01 19:05 JST 時点で、`app/cplat` の HEAD は `8a6caad2` であり、`261129-clock-time-types` の実装のコミット `4fba2fb8` を含む。`git -C app/cplat status --short` が示す未コミットの変更は、`docs/prompts/current/` 配下の 3 文書だけである。
- 別の案件 `261130-cplat-account-session` (保留中) は、対象ファイルに `runtime/process.c` を挙げている。

### 決定

`app/general/docs/coding-guideline.md` の「関数の記載順と前方宣言 > 検証」節 (および必要な周辺記述) を新仕様に合わせて更新する。あわせて、`app/cplat` の `prod/libsrc/cplat/runtime/process.c` (`NAME_MAX` 補完定義) と `prod/libsrc/cplat/runtime/sym_loader_resolve.c` (`s_entry_lock_wait_hook` 変数) の混在分岐を分離して整える。  
実装は、第 1 段 (`app/general` のツール・単体テスト・規範の改修と検証) と第 2 段 (`app/cplat` 2 ファイルの分離とビルド・テスト検証) の 2 段階に分けて実施する。  
第 2 段は、次の 2 点を着手の直前に確かめ、満たしていれば着手する。並行案件 `261129-clock-time-types` の第 3 ゲートの承認は待たない。

1. `261129-clock-time-types` の実装がコミット済みで、CI が成功している。
2. 対象 2 ファイル (`process.c`、`sym_loader_resolve.c`) に未コミットの変更がない。`docs/prompts/` 配下の文書の変更は条件に含めない。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:13 | [Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) | B: `app/general/docs/coding-guideline.md` を更新するとともに、`app/cplat` の `process.c` と `sym_loader_resolve.c` の混在分岐も分離して整える | なし | 新規に決定 (並行案件 `261129-clock-time-types` の変更状況を反映し、2 段階の着手手順を確定) |
| 2026-12-01 19:02 | [Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定) | A: 並行案件の実装がコミット済みで CI が成功しており、対象 2 ファイルに未コミットの変更がなければ着手する。第 3 ゲートの承認は待たない | なし | 第 2 段の着手条件を「並行案件の完了・コミット後」から、着手の直前に確かめる 2 点へ書き換え |

## LADR-006 単体テストの追加範囲と外部コンパイラ非依存の方針

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

`app/general/bin_test/` に追加する単体テストの網羅範囲と、単体テスト内で C コンパイラを呼び出すかどうかを確定する必要があります。

### 得られた事実

- 現行の `test_reorder_c_topdown.py` (18 件) と `test_check_c_topdown.py` (23 件) は標準ライブラリの `unittest` のみで動作し、外部コンパイラに依存しない。
- `.github/workflows/ci.yml` の `run-bin-tests.py` は想定外のスキップを失敗として扱う。

### 決定

混在分岐パターン (`static` のみ、`static` + 非 `static`、非 `static` のみ、`#pragma`/`#undef`/入れ子/既存プロトタイプ宣言)、`--verify` の順序検査、およびファイル全体分岐の独立評価 (`check_c_topdown.py` の `missing-prototype`・`non-topdown-order`・`order-mismatch`) の全 6 パターンを、外部コンパイラに依存しない Python の `unittest` として `test_reorder_c_topdown.py` と `test_check_c_topdown.py` に追加する。実コンパイラ (`gcc`) による最小再現ケースの構文確認は、実装後の局所検証として一時ディレクトリで実施する。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:13 | [Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い) | A: 6 パターンすべてを Python の単体テスト (`test_reorder_c_topdown.py`、および BL-004 対応時は `test_check_c_topdown.py`) に追加し、外部コンパイラには依存させない。実コンパイラによる構文確認は実装後の局所検証で実施する | なし | 新規に決定 |

## LADR-007 Linux・Windows の検証方法と完了条件

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

`Linux (WSL)` 環境で作業を進めるにあたり、Linux 側と Windows 側の検証手段および完了条件 (受入条件) を確定する必要があります。

### 得られた事実

- `.github/workflows/ci.yml` の `build-and-test-windows` ジョブ (604〜616 行目) は、`PYTHONSAFEPATH=1` を有効にして `make bin-test` を実行するとともに、`app/cplat` を含む C/C++ のビルドと単体テストを実行する。

### 決定

Linux (WSL) 側では、`PYTHONSAFEPATH=1` 付きの `make bin-test BIN_TEST_ARGS=app/general`、`check-python-import-path.py`、全対象 `check_c_topdown.py`、一時ディレクトリでの `gcc` 再現ケース確認、および第 2 段における `app/cplat` のビルド・単体テストを実施して確認する。Windows 側の検証は、ユーザー指示による push 後の GitHub Actions CI (`build-and-test-windows`) の成功を完了条件とする。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:13 | [Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件) | A: Linux (WSL) で `PYTHONSAFEPATH=1` 付きの `make bin-test BIN_TEST_ARGS=app/general`・`check-python-import-path.py`・全対象 `check_c_topdown.py` を確認し、Windows 側の検証は push 後の GitHub Actions CI (`build-and-test-windows`) の成功を完了条件とする | なし | 新規に決定 ([Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) 案 B に伴う `app/cplat` ビルド・単体テスト確認を含める) |
