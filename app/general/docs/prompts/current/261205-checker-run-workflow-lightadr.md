<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-05 16:45:00 JST
最終更新エージェント: claude code (Fable 5.2) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-checker-run-workflow-overview.md` (全体管理文書)、`261205-checker-run-workflow-discussion.md` (検討用 Markdown)。下流文書: `261205-checker-run-workflow-design.md` (最終仕様)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 チェッカー実行の運用整備 簡易 ADR

ファイル名: `261205-checker-run-workflow-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-既存の違反を含むファイルを編集する場合の扱い) | 既存の違反を含むファイルを編集する場合の扱い | 2026-12-05 | [Q-001](261205-checker-run-workflow-discussion.md#q-001-既存の違反を含むファイルを部分的に編集する場合の扱い) |
| [LADR-002](#ladr-002-統合の前の検査の手段) | 統合の前の検査の手段 | 2026-12-05 | [Q-002](261205-checker-run-workflow-discussion.md#q-002-並行案件や長期ブランチを統合する際の検査) |
| [LADR-003](#ladr-003-エージェントに実行を促す記載の置き場所) | エージェントに実行を促す記載の置き場所 | 2026-12-05 | [Q-003](261205-checker-run-workflow-discussion.md#q-003-エージェントに編集時のチェッカーの実行を促す手段)、[Q-007](261205-checker-run-workflow-discussion.md#q-007-追跡されていない新規の-c-ファイルの編集時の扱い) |
| [LADR-004](#ladr-004-スキルに挙げるチェッカーの範囲) | スキルに挙げるチェッカーの範囲 | 2026-12-05 | [Q-004](261205-checker-run-workflow-discussion.md#q-004-スキルに記載するチェッカーの範囲) |
| [LADR-005](#ladr-005-doxygen-の句読点の規則を手順へ組み込む範囲) | Doxygen の句読点の規則を手順へ組み込む範囲 | 2026-12-05 | [Q-005](261205-checker-run-workflow-discussion.md#q-005-doxygen-の句読点の規則を手順へ組み込む範囲) |
| [LADR-006](#ladr-006-ソースへの-text_style_jp-の実行の-agentsmd-への記載) | ソースへの text_style_jp の実行の AGENTS.md への記載 | 2026-12-05 | [Q-006](261205-checker-run-workflow-discussion.md#q-006-ソースへの-text_style_jp-の実行を-agentsmd-に書くか) |
| [LADR-007](#ladr-007-追跡されていない新規の-c-ファイルの編集時の検査) | 追跡されていない新規の .c ファイルの編集時の検査 | 2026-12-05 | [Q-007](261205-checker-run-workflow-discussion.md#q-007-追跡されていない新規の-c-ファイルの編集時の扱い) |

## LADR-001 既存の違反を含むファイルを編集する場合の扱い

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

`check_c_topdown.py` の既存の違反を含む `.c` ファイルを数行だけ編集する場合の扱いが、規範に書かれていませんでした。とくに、並べ替え (`reorder_c_topdown.py` の実行) と機能の変更を同じ差分に混ぜてよいかどうかを決める必要がありました。対策元は `261128-reorder-topdown-conditional-blocks-backlog.md` の BL-005 です。

### 得られた事実

- 規範の「実施の規則」は、対象の `.c` を新規作成または編集した場合に、そのファイルに対して `check_c_topdown.py` を実行し、エラーと警告を 0 件にすると定めています (`app/general/docs/coding-guideline.md` の 626 行目)。編集した範囲だけを対象にする例外はありません。
- `check_c_topdown.py` は、ファイルまたはディレクトリの単位で検査します。変更した行だけを検査する機能はありません (`app/general/bin/check_c_topdown.py` の `collect_targets` と `main`)。
- 2026-12-05 の時点で、全対象 278 ファイルはエラー 0 件、警告 0 件です (検討用 Markdown の作成時の実行結果)。

### 決定

ファイル全体を適合させる現行の規則を維持します。既存の違反を含むファイルでは、並べ替えを先に行い、機能の変更と別の差分 (別のコミット) に分ける旨を、規範の「実施の規則」に書き足します。コミットの実行そのものは、従来どおりユーザーの指示に従います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:00 | [Q-001](261205-checker-run-workflow-discussion.md#q-001-既存の違反を含むファイルを部分的に編集する場合の扱い) | A: ファイル全体を適合させ、並べ替えと機能の変更を別の差分に分ける旨を規範に書き足す | なし | 新規に決定 |

## LADR-002 統合の前の検査の手段

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

並行案件や長期ブランチの変更を main へ統合する際に、変更した `.c` へ `check_c_topdown.py` を実行することを、どの手段で担保するかを決める必要がありました。規則の制定の前に分岐したブランチの変更が、違反を含んだまま main に入っても検出されないためです。対策元は `261128-reorder-topdown-conditional-blocks-backlog.md` の BL-006 です。

### 得られた事実

- 規範は、`check_c_topdown.py` を `make` と CI に組み込まないと定めています (`app/general/docs/coding-guideline.md` の 627 行目)。
- 空行のチェッカー (`check_c_blank_lines.py`) では、ユーザーが「再発の防止の仕組み (CI の検査、make のターゲット) は設けず、手作業の運用のままにする」を選んでいます (`261205-blank-line-migration-discussion.md` の Q-002 の回答 C、2026-12-05)。
- `check_c_topdown.py` は、引数を省くとワークスペースの `app/*/prod/` の全件を検査します (`collect_targets`)。検査の対象は、各 Git リポジトリで追跡されている `app/<name>/prod/` 配下の `.c` です。追跡されていないファイルは、明示して指定しても「対象外のため検査しません」と表示して検査しません (`TargetSelector.exclusion_reason`)。
- `app/general/docs/workspace-agent-workflow.md` の「ソースの変更」(129 行目から) には、チェッカーの実行の記載がありません。

### 決定

手作業の運用のままとします。統合の担当が、統合の前に全件 (引数なし) の検査を実行する手順を、`app/general/docs/workspace-agent-workflow.md` の「ソースの変更」に書き足します。CI と `make` には組み込みません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:00 | [Q-002](261205-checker-run-workflow-discussion.md#q-002-並行案件や長期ブランチを統合する際の検査) | A: 手作業の運用のまま、統合の前の全件の検査を作業ガイドに書き足す | なし | 新規に決定 |

## LADR-003 エージェントに実行を促す記載の置き場所

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

編集時にチェッカーを実行する規則は規範にありますが、エージェントが C ソースの編集時に読む `check-coding-guideline` スキルは、関数の記載順にもチェッカーにも触れていません。エージェントに実行を促す記載をどこに置くかを決める必要がありました。対策元は `261128-reorder-topdown-conditional-blocks-backlog.md` の BL-007 です。

### 得られた事実

- `check-coding-guideline` スキルの正本 (`app/general/.agents/skills/check-coding-guideline/SKILL.md`) は、規範の見出しから該当の節を選ぶよう指示するだけで、チェッカーの記載がありません (2026-12-05 に読み取りで確認)。
- 設計指針は、同じ詳細をスキルと通常の文書の双方へ書かないと定めています (`app/general/docs/agents-and-skills-guideline.md` の「SKILL.md の内容」、80 行目)。
- ユーザーの補足を受けて、各ツールがファイル単位の検査に対応しているかを、2026-12-05 にコードの読み取りと、セッション用の一時ディレクトリに作った Git リポジトリでの実行で確かめました。結果は次の表のとおりです。

    Table: 各ツールの対象の指定と、追跡されていないファイルの扱い

    | ツール | ファイルの指定 | ディレクトリの指定 | 引数なしの全件 | 追跡されていない新規のファイル |
    | --- | --- | --- | --- | --- |
    | `check_c_topdown.py` | できる | できる | できる (`app/*/prod/`) | ファイルを明示しても検査しない。「対象外のため検査しません (Git で追跡されていません)」と表示し、終了コードは 0。ステージすると検査する |
    | `reorder_c_topdown.py` | できる | できる | できない (指定が必須) | `check_c_topdown.py` と同じ対象の判定で、処理しない |
    | `check_c_blank_lines.py` | できる | できる (`.c`、`.h`、`.cc`) | できない (指定が必須) | 検査する (Git の状態を見ない) |
    | `check_c_doxygen_marker.py` | できる | できる (`.c`、`.cc`、`.cpp`) | できない (指定が必須) | ファイルを明示すれば検査する。ディレクトリの指定では、表示なしで対象から外れる |
    | `text_style_jp.py` | できる (1 回に 1 ファイル) | できない (`IsADirectoryError`) | できない | 検査する (Git の状態を見ない) |

- ルートの `AGENTS.md` は、ユーザーから個別に指示されるまで、エージェントがステージングを行うことを禁止しています。このため、エージェントが新規に作成した `.c` は、ユーザーがステージするまで `check_c_topdown.py` で検査できません。
- 規範の「関数の記載順と前方宣言」の「適用範囲」は、Git リポジトリで追跡されていることを条件の 1 つにしています (`app/general/docs/coding-guideline.md` の 495 行目)。

### 決定

`check-coding-guideline` スキルの正本に、実行の契機を 1 から 2 文で書き足します。対象の条件と合格の基準は、スキルに書かず、規範を参照させます。ルートの `AGENTS.md` には書きません。

スキルの記載は、変更したファイルを明示して指定する実行を前提にします。追跡されていない新規のファイルの検査は、[LADR-007](#ladr-007-追跡されていない新規の-c-ファイルの編集時の検査) で決定しています。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:00 | [Q-003](261205-checker-run-workflow-discussion.md#q-003-エージェントに編集時のチェッカーの実行を促す手段) | A: `check-coding-guideline` スキルの正本に、実行の契機を書き足す | 「チェックのユース ケースを各ツールがカバーしているかを確認してください。(一括チェックではなく、ファイル単位のチェックもサポートしているか)」 | 新規に決定。補足で求められた確認は 2026-12-05 12:30 ごろに実施し、結果を「得られた事実」に記録。ファイル単位の検査は全ツールが対応。追跡されていない新規のファイルを `check_c_topdown.py` が検査しない点は、扱いが未決 (追加の Q で確認する) |
| 2026-12-05 16:27 | [Q-007](261205-checker-run-workflow-discussion.md#q-007-追跡されていない新規の-c-ファイルの編集時の扱い) | A: ファイルを明示した場合は、追跡されていなくても検査する (案件 261205-c-checker-followup で変更する) | なし | 決定を補足 (未決の記載を外し、明示の指定を前提にすることと LADR-007 への案内を追記)。回答 A の選択は変更なし |

## LADR-004 スキルに挙げるチェッカーの範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

`check-coding-guideline` スキルに実行の契機を書き足す場合に、編集時に実行するチェッカーとしてどれを挙げるかを決める必要がありました。対策元の BL-007 は `check_c_topdown.py` だけを挙げていましたが、C ソースの規範を確かめるチェッカーは 3 つあります。

### 得られた事実

- `app/general/bin/` には、`check_c_topdown.py`、`check_c_blank_lines.py`、`check_c_doxygen_marker.py` があります (2026-12-05 に確認)。
- 規範での記載は、`check_c_topdown.py` が「関数の記載順と前方宣言」の「実施の規則」と「検証」(`coding-guideline.md` の 624 行目と 630 行目)、`check_c_blank_lines.py` と `check_c_doxygen_marker.py` が「処理を区切る空行」の「検証」(同 446 行目から) です。
- 3 つとも、`make` と CI に組み込まれていません (検討用 Markdown の調査)。

### 決定

3 つのチェッカーをすべて挙げます。スキルには、「`.c` または `.h` を作成・変更した場合は、規範の各節の『検証』のチェッカーを実行する」旨と、3 つの名前だけを書きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:00 | [Q-004](261205-checker-run-workflow-discussion.md#q-004-スキルに記載するチェッカーの範囲) | A: 3 つのチェッカーをすべて挙げる | なし | 新規に決定 |

## LADR-005 Doxygen の句読点の規則を手順へ組み込む範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

公開ヘッダーの 5 か所で、`@ref` の引数の直後に日本語の句読点が続き、CI の `docs-warns` で警告が出ました。規則と検出の手段はありましたが、Doxygen コメントを書く作業の手順から案内されていませんでした。規則を手順へどこまで組み込むかを決める必要がありました。対策元は `app/cplat/docs/prompts/current/261130-cplat-account-session-backlog.md` の BL-003 です。

### 得られた事実

- 規則は `app/general/docs/coding-guideline.md` の節「Doxygen コメントの @p などコマンド引数と日本語句読点の間隔」(5031 行目から) にあり、検出の手段は `framework/docsfw/bin/text_style_jp.py` の `doxygen-inline-arg-punctuation-spacing` ルールです (同 5058 行目からの「検証」)。
- `maintain-doxygen-comment` スキルの正本 (`app/general/.agents/skills/maintain-doxygen-comment/SKILL.md`) と `app/general/docs/doxygen-comment-guideline.md` は、この規則にも `text_style_jp.py` にも触れていません。`make doxy` の確認は、スキルと `doxygen-comment-guideline.md` の 99 行目にすでに記載があります (2026-12-05 に読み取りで確認)。
- 規範の 5048 行目は「Doxygen はこのケースで警告を出さない」としていますが、`@ref` は参照を解決できない警告を出します (CI run 47019868629 の `docs-warns`)。
- 現在の `app/cplat/prod/include/cplat/account/account.h` への `text_style_jp.py --dry-run` は、指摘 0 件です (2026-12-05 に実行)。

### 決定

`maintain-doxygen-comment` スキルの正本と、`doxygen-comment-guideline.md` の「整形と生成確認」に、規範の該当の節への案内と、「Doxygen コメントを変えたソースとヘッダーに `text_style_jp.py --dry-run` を実行する」手順を加えます。あわせて、規範の「警告を出さない」の記述を、`@ref` と `@p` などで書き分けます。変更は文書とスキルだけとし、`make doxy` の定型の確認の追加と、ビルドでの自動の検査は行いません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:00 | [Q-005](261205-checker-run-workflow-discussion.md#q-005-doxygen-の句読点の規則を手順へ組み込む範囲) | A: スキルと Doxygen の規範から案内し、ソースへの `text_style_jp.py --dry-run` の手順を加える。規範の「警告を出さない」の記述も直す | なし | 新規に決定 |

## LADR-006 ソースへの text_style_jp の実行の AGENTS.md への記載

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

ルートの `AGENTS.md` の「変更後の確認」は、`text_style_jp.py` を Markdown の変更の確認としてだけ示しています。C/C++ の Doxygen コメントを変えた場合の実行を、`AGENTS.md` にも書くかどうかを決める必要がありました。

### 得られた事実

- ルートの `AGENTS.md` の「変更後の確認」の該当の項目は、「Markdown の変更は、対象ファイルごとに `text_style_jp.py --dry-run` を先に実行し、問題がなければ `--in-place` を実行してください。」です。
- `text_style_jp.py` は、`--mode` で `c`、`cpp` などの構文に対応し、既定の `auto` ではファイル名から推定します (`--help` の出力)。
- 設計指針は、他の文書に存在するチェックリストを `AGENTS.md` に記載しないと定めています (`app/general/docs/agents-and-skills-guideline.md` の「AGENTS.md の内容」、63 行目)。

### 決定

ルートの `AGENTS.md` は変えません。手順は、`maintain-doxygen-comment` スキルと `doxygen-comment-guideline.md` にだけ置きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:00 | [Q-006](261205-checker-run-workflow-discussion.md#q-006-ソースへの-text_style_jp-の実行を-agentsmd-に書くか) | A: `AGENTS.md` は変えず、スキルと Doxygen の規範にだけ置く | なし | 新規に決定 |

## LADR-007 追跡されていない新規の .c ファイルの編集時の検査

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

`check_c_topdown.py` は、Git で追跡されていない `.c` を、ファイルを明示して指定しても検査しません。エージェントはステージングを行えないため、新規に作成した `.c` を編集の時点で検査できず、スキルに実行の契機を書き足しても (LADR-003)、新規のファイルは「対象外」の表示で済んでしまいます。編集の時点でどう検査するかを決める必要がありました。

### 得られた事実

- 対象の判定は `app/general/bin/check_c_topdown.py` の `TargetSelector.exclusion_reason` (クラスは 528 行目から) で、Git のインデックスにないファイルを「Git で追跡されていません」として外します。違反を含む未追跡のファイルを明示して指定すると、「対象外のため検査しません (Git で追跡されていません)」と「対象 0 ファイル、エラー 0 件、警告 0 件」を表示し、終了コードは 0 です。ステージした後の同じファイルは、エラー 2 件で終了コード 1 でした (2026-12-05 に、セッション用の一時ディレクトリの Git リポジトリで実行)。
- 単体テスト `app/general/bin_test/test_check_c_topdown.py` の `test_only_tracked_regular_files_under_app_prod` (724 行目から) が、この動作を確かめています。
- 規範の「関数の記載順と前方宣言」の「適用範囲」(`app/general/docs/coding-guideline.md` の 491 行目から) は、Git リポジトリで追跡されていることを条件の 1 つにしています (495 行目)。配布物から展開した第三者のソースや、生成器の出力を対象から外すための条件です。
- ルートの `AGENTS.md` の「最優先の制約」は、ユーザーから個別に指示されるまで、エージェントのステージングを禁止しています。
- `check_c_topdown.py` と `test_check_c_topdown.py` は、案件 261205-c-checker-followup が変更するファイルです (同案件の最終仕様の「書き込み先のファイル」)。

### 決定

ファイルを明示して指定した場合は、Git で追跡されていなくても、ignore の対象でなく、シンボリック リンクでもなければ検査します。一括の検査 (ディレクトリの指定と、引数なしの全件) の対象は変えません。

ツール (`check_c_topdown.py`)、単体テスト (`test_check_c_topdown.py`)、規範の「適用範囲」の変更は、案件 261205-c-checker-followup の最終仕様へ加え、同案件で行います。この案件は、その変更を前提に、スキルと規範の「実施の規則」の記載を合わせます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 16:27 | [Q-007](261205-checker-run-workflow-discussion.md#q-007-追跡されていない新規の-c-ファイルの編集時の扱い) | A: ファイルを明示した場合は、追跡されていなくても検査する (案件 261205-c-checker-followup で変更する) | なし | 新規に決定 |
