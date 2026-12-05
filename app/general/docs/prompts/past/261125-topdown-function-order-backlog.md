<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-02 17:50:00 JST
最終更新エージェント: claude code (session_01KJc53RXB6vnzTceeSeQ6NU)
稼働 OS: Linux (WSL)
上流文書: `261125-topdown-function-order-overview.md` (全体管理文書)、`261125-topdown-function-order-design.md` (最終仕様)、`261125-topdown-function-order-discussion.md` (検討用 Markdown)、`261125-topdown-function-order-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: BL-006 および BL-004 の継続作業として、`../current/261128-reorder-topdown-conditional-blocks-overview.md` (全体管理文書)、`../current/261128-reorder-topdown-conditional-blocks-discussion.md` (検討用 Markdown)、`../current/261128-reorder-topdown-conditional-blocks-lightadr.md` (簡易 ADR)、`../current/261128-reorder-topdown-conditional-blocks-design.md` (最終仕様)、`../current/261128-reorder-topdown-conditional-blocks-backlog.md` (残課題一覧) を作成済み。BL-005 の継続作業として、`../current/261129-doxygen-marker-audit-overview.md` (全体管理文書) と `../current/261129-doxygen-marker-audit-backlog.md` (残課題一覧)、その残課題の継続作業として `../current/261130-doxygen-marker-followup-overview.md` (全体管理文書) を作成済み。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261125 関数のトップ ダウン順 残課題一覧

ファイル名: `261125-topdown-function-order-backlog.md`

## 案件の識別

案件名: `261125-topdown-function-order`  
作成日: `2026-11-25`  
整理状態: 整理済み

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった残課題を記録します。作業の完了後に再構築して整理済みです。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | 移行前のファイルを部分的に編集する場合のチェッカーの扱い | 検討時見送り | 中 | 移管済 (../current/261128-reorder-topdown-conditional-blocks-backlog.md の BL-005)。それまでの状態: 次フェーズへ転記 (BL-005) |
| BL-002 | 並行案件の変更へのトップ ダウン規則の適用 | 検討時見送り | 中 | 移管済 (../current/261128-reorder-topdown-conditional-blocks-backlog.md の BL-006)。それまでの状態: 次フェーズへ転記 (BL-006) |
| BL-003 | エージェントに編集時のチェッカー実行を発火させる手段 | 検討時見送り | 中 | 移管済 (../current/261128-reorder-topdown-conditional-blocks-backlog.md の BL-007)。それまでの状態: 次フェーズへ転記 (BL-007) |
| BL-004 | 複数の分岐にそれぞれ完全な実装を持つファイルとチェッカーの判定 | 作業中判明 | 中 | 対策済み (継続案件 261128-reorder-topdown-conditional-blocks) |
| BL-005 | Doxygen の誘導マーカーと定義側のコメントの全件の精査、static 関数の前方宣言への Doxygen コメントの付与 | 作業中判明 | 中 | 対応済み (継続案件 261129-doxygen-marker-audit で完了。その残件 BL-001〜BL-005 は継続案件 261130-doxygen-marker-followup で対処済み) |
| BL-006 | reorder_c_topdown.py が、条件付きコンパイルの分岐の中の #include、マクロ、型の定義を主たる関数の後ろへ移す | 作業中判明 | 高 | 対策済み (継続案件 261128-reorder-topdown-conditional-blocks) |

## BL-001 移行前のファイルを部分的に編集する場合のチェッカーの扱い

### 概要と問題点

- **現状の事象**: 規範 (`app/general/docs/coding-guideline.md`) は、対象の `.c` を新規作成または編集した場合に、そのファイルに対して `check_c_topdown.py` を実行してエラーと警告を 0 件にすると定める。第 2 段の書き換え (`porter`、`cplat`) の完了により、現行 main の移行前ファイルは解消した (残存違反は BL-004 の 2 ファイルのみ) が、既存違反を含むファイル (BL-004 該当ファイルや、今後取り込む未移行ブランチ・コードなど) を数行だけ編集した場合にファイル全体の書き換えを求めるのか、編集範囲に限るのかが規範に明記されていない。
- **本来あるべき姿**: 既存違反を含むファイルを部分的に編集する場合に、ファイル全体の書き換えを求めるか、編集した関数の範囲に限るか、並べ替えを別コミットへ分けるかが規範に明記されている。

### 経緯と見送り理由

- **摘出契機**: 最終仕様のレビュー (2026-11-25、Opus の指摘 8)
- **今回の見送り理由**: ユーザーの指示により、問い合わせずに規範の文言どおりに記載し、未確定の細部を残課題へ送った。
- **継続作業での経緯と対処**: なし (第 2 段の完了により、当初想定していた `cplat`・`porter` の移行期間中の問題は解消した)。2026-12-02 に、継続案件 `261128-reorder-topdown-conditional-blocks` の範囲外として、その残課題一覧 `../current/261128-reorder-topdown-conditional-blocks-backlog.md` の BL-005 へ転記した。

### 影響範囲とリスク

- **影響対象**: BL-004 該当ファイル (`console.c`、`etw-viewer.c`) や、今後マージ・追加される未移行の `.c` ファイルを部分編集する作業
- **放置した場合のリスク**: 小さな修正に大規模な並べ替えが混ざりレビューと統合の負担が増えるか、逆にチェッカー実行の適用を省くことで規則が形骸化する。

### 推奨される対応策

- **恒久対応案**: BL-004 の解消とあわせて、既存違反を含むファイルを編集する際の運用 (`reorder_c_topdown.py` の実行を機能変更と別のコミットに分けるなど) を `coding-guideline.md` に追記するか、不要と判断してクローズするかを決める。
- **参考情報**: 最終仕様の「実施の規則」「段階の分け方」、`app/general/docs/coding-guideline.md` の「関数の記載順と前方宣言」

## BL-002 並行案件の変更へのトップ ダウン規則の適用

### 概要と問題点

- **現状の事象**: 当初並行していた 2 案件 (`261125-consumable-backlog-items`、`261123-porter-remaining-backlog-phase2`) は第 2 段の開始前に main へ統合され、第 1 段以降の変更 9 ファイルも作業 WBS 4.2.6 で `check_c_topdown.py` のエラー 0 件・警告 0 件を確認済みである。一方、今後別の長期ブランチや並行案件が規則の制定・移行前の状態から `.c` の変更を持ち込む場合に、いつ・どの工程でチェッカーを実行するかの運用が定まっていない。
- **本来あるべき姿**: 長期ブランチや並行案件の成果物も、main へ統合される時点でトップ ダウン規則を満たしていることが運用手順で担保されている。

### 経緯と見送り理由

- **摘出契機**: 最終仕様のレビュー (2026-11-25、Opus の指摘 8)
- **今回の見送り理由**: ユーザーの指示により、問い合わせずに残課題へ送った。本案件では第 2 段と作業 WBS 4.2.6 で当時の 2 並行案件の変更分を確認・吸収した。
- **継続作業での経緯と対処**: なし (当時の 2 並行案件分は第 2 段および作業 WBS 4.2.6 で確認済み)。2026-12-02 に、継続案件 `261128-reorder-topdown-conditional-blocks` の範囲外として、その残課題一覧 `../current/261128-reorder-topdown-conditional-blocks-backlog.md` の BL-006 へ転記した。

### 影響範囲とリスク

- **影響対象**: 今後 main へ統合される並行案件や長期ブランチが変更する `app/*/prod/` 配下の `.c`
- **放置した場合のリスク**: `check_c_topdown.py` が `make` と CI に組み込まれていないため、移行前のブランチから持ち込まれた変更が規則違反のまま main に残る可能性がある。

### 推奨される対応策

- **恒久対応案**: BL-003 (エージェントへの発火手段の整備) とあわせて、並行案件や長期ブランチの第 3 ゲート前・マージ前に変更ファイルへ `check_c_topdown.py` を実行する手順を、スキルやワークスペース作業ガイドへ組み込むかを判断する。
- **参考情報**: 最終仕様の「段階の分け方」、BL-003

## BL-003 エージェントに編集時のチェッカー実行を発火させる手段

### 概要と問題点

- **現状の事象**: 編集時のチェッカー実行は規範に記載するが、エージェントが C ソースの編集時にそれを想起する手段 (`check-coding-guideline` スキルの手順への追加、`AGENTS.md` の変更後の確認への追記など) が定まっていない。
- **本来あるべき姿**: C ソースを編集するエージェントが、規範を読み込まなくても `check_c_topdown.py` の実行に至る。

### 経緯と見送り理由

- **摘出契機**: 最終仕様のレビュー (2026-11-25、Opus の指摘 8)
- **今回の見送り理由**: ユーザーの指示により、問い合わせずに残課題へ送った。スキルと AGENTS.md の変更は「AGENTS とスキルの設計指針」とスキル同期の手順に従う別の判断を要する。
- **継続作業での経緯と対処**: 2026-12-02 に、継続案件 `261128-reorder-topdown-conditional-blocks` の範囲外として、その残課題一覧 `../current/261128-reorder-topdown-conditional-blocks-backlog.md` の BL-007 へ転記した。

### 影響範囲とリスク

- **影響対象**: app 配下の C ソースを編集するすべてのエージェント作業
- **放置した場合のリスク**: `make` と CI に組み込まないため、実行が漏れても検出されず、違反が再び増える。

### 推奨される対応策

- **恒久対応案**: `check-coding-guideline` スキルの手順に `check_c_topdown.py` の実行を加える。`app/general/docs/agents-and-skills-guideline.md` と `app/general/docs/skill-sync.md` に従い、スキルの正本と同期先を更新する。
- **参考情報**: `.agents/skills/` 配下の `check-coding-guideline`

## BL-004 複数の分岐にそれぞれ完全な実装を持つファイルとチェッカーの判定

### 概要と問題点

- **現状の事象**: 1 つの前処理の分岐の各分岐に、主たる関数とファイル内補助関数の完全な実装を持つ 2 ファイル (`app/cplat/prod/libsrc/cplat/console/console.c` と `app/cplat/prod/src/cmd/etw-viewer/etw-viewer.c`。`#if defined(PLATFORM_WINDOWS)` と `#elif defined(PLATFORM_LINUX)` の各分岐に実装がある) は、`reorder_c_topdown.py` で各分岐の内側を並べ替えても、`check_c_topdown.py` の `non-topdown-order` が残る (作業 WBS 4.3 の 2026-11-27 実行結果で、`console.c` 5 件、`etw-viewer.c` 2 件の計 7 件)。チェッカーは最終仕様どおり前処理の条件を評価せず、すべての分岐を 1 つの並びとして扱うため、後の分岐の主たる関数が前の分岐のファイル内補助関数より後に来るためである。
- **本来あるべき姿**: 規範の「ファイル全体を 1 つの条件で囲むファイルでは、条件の内側で構成に従う」と、チェッカーの判定が両立し、該当する 2 ファイルを含め全対象でエラー 0 件にできる。

### 経緯と見送り理由

- **摘出契機**: 作業 WBS 4.1.3 で `reorder_c_topdown.py` を全対象の違反ファイル (154 ファイル) へ一時的に適用した試行 (2026-11-26、リポジトリのファイルは変更していない)。作業 WBS 4.2.4・4.3 (2026-11-27) で実ファイルでも同様に計 7 件が残存することを確認した。
- **今回の見送り理由**: 解消するには、(a) チェッカーの判定基準の変更 (関数定義をすべて含む 1 つの分岐の各分岐を、別のファイルとして評価する) か、(b) 該当 2 ファイルの OS 別ファイル分割のどちらかを決める設計判断が要る。本案件では解消せず、受入条件 4 は BL-004 の 7 件を除きエラー・警告 0 件として「条件付きで適合」(最終仕様の定義どおりでは不適合) とする判断を第 3 ゲートでユーザーへ提示する。
- **継続作業での経緯と対処**: 2026-11-28 に BL-006 の継続案件 `261128-reorder-topdown-conditional-blocks` (`app/general/docs/prompts/current/261128-reorder-topdown-conditional-blocks-overview.md`、`../current/261128-reorder-topdown-conditional-blocks-discussion.md`、`../current/261128-reorder-topdown-conditional-blocks-lightadr.md`、`../current/261128-reorder-topdown-conditional-blocks-backlog.md`) を開始した。2026-11-30 の Q-004 回答 (案 A) で本案件に含めて同時対応する方針 (`check_c_topdown.py` へ分岐木ロジックを共有し、ファイル全体を囲む分岐の各分岐を独立評価、`app/cplat` のファイル分割は不要) が合意され、最終仕様 `../current/261128-reorder-topdown-conditional-blocks-design.md` を作成して第 2 ゲート (承認待ち) へ進んだ。2026-12-02 にユーザーが最終仕様を承認し (第 2 ゲート通過)、`check_c_topdown.py` を、関数定義を含む要素が 1 つの分岐だけのファイルでは区間ごとに独立して評価するよう改修した。全対象 268 ファイルでエラー 0 件、警告 0 件になった (`console.c`・`etw-viewer.c` のファイル分割は不要)。2026-12-02 に CI 46774395128 (ルート `2a893d11`、`app/cplat` `41c8d58e`) の全ジョブの成功を確かめ、対策済みとした。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat/console/console.c` (エラー 5 件)、`app/cplat/prod/src/cmd/etw-viewer/etw-viewer.c` (エラー 2 件)、`app/general/bin/check_c_topdown.py`、および全対象走査 (終了コード 1 が返る)
- **放置した場合のリスク**: `python3 app/general/bin/check_c_topdown.py` を引数なしで全対象実行すると常にエラー 7 件 (終了コード 1) になり、新たな違反の発生を見落としやすくなる。

### 推奨される対応策

- **恒久対応案**: 次期案件で、(a) `check_c_topdown.py` において、関数定義をすべて含む 1 つの前処理分岐の各分岐を別の並びとして評価する (`reorder_c_topdown.py` の範囲の決め方と同じ) か、(b) 該当 2 ファイルを OS 別のファイル (`*_linux.c`、`*_windows.c`) へ分割するかを決めて実施する。(a) は規範の「条件の内側で構成に従う」と一致し、`reorder_c_topdown.py` の振る舞いとも揃う。BL-006 の分岐の扱い設計と合わせて検討すると整合しやすい。
- **参考情報**: 最終仕様の「機械的チェック ツールの仕様」の「解析の前提」、`coding-guideline.md` の「関数の記載順と前方宣言」節の「条件付きコンパイル」、BL-006

## BL-005 Doxygen の誘導マーカーと定義側のコメントの全件の精査、static 関数の前方宣言への Doxygen コメントの付与

### 概要と問題点

- **現状の事象 (誘導マーカー)**: ユーザーが `app/porter/prod/libsrc/porter/api/api_open_paths_tcp.c` で、次の 2 つの逸脱を指摘した (2026-11-27)。どちらも第 2 段の書き換えの前からある。
    - 誘導マーカー `/* Doxygen コメントは、ヘッダーに記載 */` と関数定義の間に、空行がない。
    - マーカーの直前に、関数の説明が通常のコメント (`/* TCP / TCP_BIDIR: RECEIVER は listen ソケット作成、SENDER はアドレス解決のみ行う。 */`) で置かれている。この説明は宣言側の Doxygen にも出力にも載らない。
- **2026-11-27 時点の件数**: 主エージェントがワークスペースの第一者管理の `.c` と `.cpp` を数えた結果は、次のとおり。数えたのはこの 2 つの型だけで、全件の精査ではない。
    - 空行なし: `app/porter` 51 (9 ファイル)、`app/cjson` 2、`app/cplat` 1
    - マーカーの前の通常のコメント: `app/porter` 8 (`api_open_paths_tcp.c`、`api_open_paths_udp.c`、`thread_recv_health.c`。うち 1 件は複数行のコメントの後。拡張した `check_c_blank_lines.py` の検出による)
- **逸脱の理由**:
    - 空行の規則は `app/general/docs/doxygen-comment-guideline.md` にあったが、機械的な確認の手段がなかった。
    - 宣言側に説明がある関数へ定義側で補足を書く方法が、正本の規範になかった。
- **現状の事象 (static 関数の前方宣言)**: 第 2 段の書き換えで、static 関数の前方プロトタイプ宣言がファイルの先頭にまとまる (例: `api_open_paths_tcp.c` の 28 から 30 行の 3 つ)。ユーザーは、これらの宣言に Doxygen コメントを付け、定義ではなく前方宣言に置くのが望ましいと考えている (2026-11-27)。
    - 現行の規範 (`doxygen-comment-guideline.md` の「静的関数とファイル内シンボル」と「先行宣言のない関数」) は、static 関数の説明を定義側に置く前提で書かれている。前方宣言がある static 関数の説明を、宣言と定義のどちらに置くかを定めていない。
- **本来あるべき姿**:
    - 誘導マーカーと定義側のコメントが、すべて規範に沿っている。
    - static 関数の前方宣言と定義の、Doxygen コメントの置き場所が規範で決まり、既存のファイルが移行済みである。

### 経緯と見送り理由

- **摘出契機**: 第 2 段の `porter` の書き換え中に、ユーザーが指摘 (2026-11-27)。
- **今回の対処**:
    - `doxygen-comment-guideline.md` の「定義側の誘導マーカー」に、規範を足した。内容は、マーカーの前のコメントの禁止、定義側の補足、機械的な確認の 3 つ。定義側の補足には、詳細説明として成り立つ範囲で必要なタグをすべて使える。`@brief` と宣言側と同じ内容は書かない。
    - `app/general/bin/check_c_blank_lines.py` に、2 つの検出の種別を足す (マーカーの後の空行、マーカーの直前のコメント)。
- **今回の見送り理由**: ユーザーの提案 (2026-11-27「backlog に回して全件精査を改めてするのはどうか」) による。見送りの理由は次の 3 つ。
    - 第 2 段の書き換え (`cplat`、`porter`) と同じファイルを触る。
    - 数えた 2 つの型のほかにも逸脱がある見込みがある。
    - 8 か所のコメントは、定義側の補足にするか宣言側へ移すかを 1 件ずつ判断する必要がある。
- **継続作業での経緯と対処**: 2026-11-29 に継続案件 `261129-doxygen-marker-audit` (`app/general/docs/prompts/current/261129-doxygen-marker-audit-overview.md`、`261129-doxygen-marker-audit-discussion.md`、`261129-doxygen-marker-audit-lightadr.md`) を開始した。対象ファイルの実測、検討用 Markdown (版 1、Q-001 〜 Q-009) の作成を終え、全質問が解決済み。最終仕様 `261129-doxygen-marker-audit-design.md` を作成し、第 2 ゲートを通過し、全 app の移行を完了した (2026-11-29)。確定した方針: 第一者管理の全 app を対象、static 関数は前方宣言へ Doxygen コメントを置き定義側にマーカー、マーカーの文言を「宣言に記載」へ統一、前方宣言のない static 関数へ前方宣言を新設、検出は新スクリプト `check_c_doxygen_marker.py`、修正は grok (high) をエージェントが起動して実施。第 2 段は親 `3c9e0c08`・CI 45964310605 で main へ統合完了している。 案件 `261129-doxygen-marker-audit` は第 3 ゲートを通過して完了した。その残課題 (`261129-doxygen-marker-audit-backlog.md` の BL-001〜BL-005) は、2026-11-30 に継続案件 `261130-doxygen-marker-followup` で対処し、残件はない。

### 影響範囲とリスク

- **影響対象**: ワークスペースの第一者管理のすべての C/C++ のソースとヘッダー、`doxygen-comment-guideline.md`、`check_c_blank_lines.py`
- **放置した場合のリスク**:
    - 関数の説明が宣言側と定義側に分かれ、Doxygen の出力から欠ける。
    - エディターがマーカーを関数のホバー説明として誤って示す。
    - static 関数の前方宣言だけを読んでも、役割が分からない。

### 推奨される対応策

- **恒久対応案**: 第 2 段の main 統合が完了したため、新しい案件として agree-before-implement で始める。
    - `check_c_blank_lines.py` の新しい検出で、全件の一覧を作る。
    - 次の型も合わせて精査する: 宣言側に説明があるのにマーカーがない関数、static 関数への不要なマーカー、宣言側と定義側の説明の重複。
    - static 関数の前方宣言と定義の、Doxygen コメントの置き場所を規範に書く。ユーザーは、前方宣言に置くのが望ましいと考えている (2026-11-27)。この方針を前提に、定義の直前の扱い (公開関数と同じ誘導マーカーを置くか) と、前方宣言のない static 関数の扱いを決める。
    - 決めた規範に従って、全 app を移行する。
- **参考情報**:
    - `doxygen-comment-guideline.md` の「定義側の誘導マーカー」と「静的関数とファイル内シンボル」
    - `coding-guideline.md` の「関数の記載順と前方宣言」
    - Doxygen の詳細説明の連結: https://www.doxygen.nl/manual/docblocks.html

## BL-006 reorder_c_topdown.py が、条件付きコンパイルの分岐の中の #include、マクロ、型の定義を主たる関数の後ろへ移す

### 概要と問題点

- **現状の事象**: 第 2 段の `cplat` の書き換え (作業 WBS 4.2.4、2026-11-27) で、`reorder_c_topdown.py --in-place` の結果が、`make -C app/cplat` でコンパイル エラーになった。
    - `#if defined(PLATFORM_LINUX) ... #elif defined(PLATFORM_WINDOWS) ... #endif` の分岐の中に、`#include`、マクロ、型の定義、ファイル内変数、`static` 関数の定義が混在していた。
    - ツールが、この分岐をまとめて主たる関数の後ろへ移した。このため、`elevated_process.c` で、`#include <unistd.h>` より前に `geteuid()` の呼び出しが来た。
    - `process.c` でも、`struct process_start_resources` と `typedef struct wide_buffer` が、主たる関数や前方プロトタイプ宣言の後ろへ移った。これは Windows でだけコンパイル エラーになる。
    - 実装の担当 (agy) が、`elevated_process.c`、`process.c`、`eventlog-register.c` を手作業で直した。Windows の検証 (依頼 20) および CI 45964310605 (親 3c9e0c08) で、今回の書き換え対象については Windows でも崩れが見つからず全テストが合格することを確認済みだが、`reorder_c_topdown.py` 自体の欠陥は未修正である。
- **`--verify` で見つからない理由**: `--verify` は、関数の集合とトークンの一致を確かめるだけで、宣言と定義の前後関係 (使う前に宣言されているか) を確かめない。
- **本来あるべき姿**: ツールが、`#include`、マクロ、型の定義、ファイル内変数を、それを使う関数の前に残す。崩れが起きた場合は、`--verify` か、書き換え後のコンパイルで必ず止まる。

### 経緯と見送り理由

- **摘出契機**: 作業 WBS 4.2.4 の `make -C app/cplat` (2026-11-27)
- **今回の見送り理由**: 第 2 段の書き換えは、手作業の修正で完了させた。ツールの修正は、分岐の扱いの設計 (BL-004 と同じく、分岐の中の並べ替えの範囲の決め方) と合わせて決める必要があるため。
- **継続作業での経緯と対処**: 2026-11-28 に継続案件 `261128-reorder-topdown-conditional-blocks` (`app/general/docs/prompts/current/261128-reorder-topdown-conditional-blocks-overview.md`、`../current/261128-reorder-topdown-conditional-blocks-discussion.md`、`../current/261128-reorder-topdown-conditional-blocks-lightadr.md`、`../current/261128-reorder-topdown-conditional-blocks-backlog.md`) を開始した。2026-11-30 の Q-001 〜 Q-007 回答で、部分条件分岐の混在検出時の停止 (Q-001 A・Q-002 A)、`--verify` への順序検査追加 (Q-003 A)、`coding-guideline.md` 更新および `app/cplat` 残存 2 ファイル分離 (Q-005 B)、単体テスト 6 パターン追加 (Q-006 A)、Linux 局所検証 + Windows CI 確認 (Q-007 A) の方針が合意され、最終仕様 `../current/261128-reorder-topdown-conditional-blocks-design.md` を作成して第 2 ゲート (承認待ち) へ進んだ。2026-12-02 にユーザーが最終仕様を承認し (第 2 ゲート通過)、`reorder_c_topdown.py` に混在する部分的な分岐の検出と停止、`--verify` の順序検査 (関数定義以外の要素の後退、同じ条件の要素同士と変数同士の順序、変数の前方への移動) を追加し、`app/cplat` の `process.c`・`sym_loader_resolve.c` の混在する分岐を分離した。2026-12-02 に CI 46774395128 (ルート `2a893d11`、`app/cplat` `41c8d58e`) の全ジョブの成功を確かめ、対策済みとした。

### 影響範囲とリスク

- **影響対象**: `app/general/bin/reorder_c_topdown.py` を使う、すべての書き換え。特に、OS ごとの分岐の中に宣言を持つファイル。
- **放置した場合のリスク**: 書き換えが、片方の OS でだけコンパイル エラーになる。Linux だけで確かめると、Windows の崩れを見落とす。優先度を高とした理由は、ツールの結果が、確認なしでは正しいと扱えないため。

### 推奨される対応策

- **恒久対応案**:
    - ツールで、関数の定義だけを並べ替えの単位にし、`#include`、マクロ、型の定義、ファイル内変数は元の位置 (関数より前) に残す。
    - 分岐の中に関数の定義とそれ以外が混在する場合は、書き換えを止めて、手作業を求める。
    - `--verify` に、宣言より前の使用がないことの確認を加えるか、書き換えたファイルのコンパイルを確認の手順に入れる。
- **参考情報**: 作業 WBS 4.2.4 の記録 (`261125-topdown-function-order-overview.md`)、BL-004
