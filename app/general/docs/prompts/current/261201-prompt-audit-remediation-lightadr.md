<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-02 04:51:54 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TZjC4n3HNnmdD9bpw
稼働 OS: Linux (WSL)
上流文書: `261201-prompt-audit-remediation-overview.md` (全体管理文書)、`261201-prompt-audit-remediation-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261201 プロンプト監査の是正 簡易 ADR

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-案件の対象と生成物の配置先) | 案件の対象と生成物の配置先 | 2026-12-02 | 対話での指示、[Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) |
| [LADR-002](#ladr-002-console-の破棄-api-の記載) | console の破棄 API の記載 | 2026-12-01 | [Q-001](261201-prompt-audit-remediation-discussion.md#q-001-指摘-1-の修正範囲) |
| [LADR-003](#ladr-003-推敲の原則の文言) | 推敲の原則の文言 | 2026-12-02 | [Q-005](261201-prompt-audit-remediation-discussion.md#q-005-指摘-5-の原則の文言)、[Q-017](261201-prompt-audit-remediation-discussion.md#q-017-推敲の原則の判断の主体) |
| [LADR-004](#ladr-004-推敲の観点一覧の再掲) | 推敲の観点一覧の再掲 | 2026-12-01 | [Q-006](261201-prompt-audit-remediation-discussion.md#q-006-指摘-5-の観点一覧の再掲) |
| [LADR-005](#ladr-005-agy-へ推敲を任せる条件) | agy へ推敲を任せる条件 | 2026-12-01 | [Q-008](261201-prompt-audit-remediation-discussion.md#q-008-指摘-6-の-agy-利用条件) |
| [LADR-006](#ladr-006-委譲先の選定スキルの仕様) | 委譲先の選定スキルの仕様 | 2026-12-02 | [Q-018](261201-prompt-audit-remediation-discussion.md#q-018-委譲先選定スキルの名前)、[Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方)、[Q-020](261201-prompt-audit-remediation-discussion.md#q-020-認識合わせを行う作業の基準)、[Q-021](261201-prompt-audit-remediation-discussion.md#q-021-認識合わせの形式)、[Q-024](261201-prompt-audit-remediation-discussion.md#q-024-作業別スキルと新スキルの優先関係)、[Q-029](261201-prompt-audit-remediation-discussion.md#q-029-新スキルの委譲案の拠り所)、[Q-030](261201-prompt-audit-remediation-discussion.md#q-030-合意した委譲先が使えなくなった場合) |
| [LADR-007](#ladr-007-委譲に関するメモリの整理) | 委譲に関するメモリの整理 | 2026-12-02 | [Q-022](261201-prompt-audit-remediation-discussion.md#q-022-委譲先のメモリ-6-件の扱い)、[Q-023](261201-prompt-audit-remediation-discussion.md#q-023-関連するメモリ-2-件の扱い) |
| [LADR-008](#ladr-008-agy-の呼び出しの記載) | agy の呼び出しの記載 | 2026-12-02 | [Q-002](261201-prompt-audit-remediation-discussion.md#q-002-指摘-2-でそろえる向き)、[Q-003](261201-prompt-audit-remediation-discussion.md#q-003-指摘-3-のモデル名の書き方)、[Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言)、[Q-010](261201-prompt-audit-remediation-discussion.md#q-010-pro-系と-low-の除外行の扱い)、[Q-011](261201-prompt-audit-remediation-discussion.md#q-011-japanese-tech-writing-側の書き方)、[Q-012](261201-prompt-audit-remediation-discussion.md#q-012-呼び出し例のモデル指定)、[Q-013](261201-prompt-audit-remediation-discussion.md#q-013-呼び出し例の推論量の指定)、[Q-014](261201-prompt-audit-remediation-discussion.md#q-014-モデル-id-の形式の説明)、[Q-025](261201-prompt-audit-remediation-discussion.md#q-025-agy-のモデル選定の対象範囲)、[Q-026](261201-prompt-audit-remediation-discussion.md#q-026-評価を確認して選ぶモデルの水準)、[Q-027](261201-prompt-audit-remediation-discussion.md#q-027-難易度に応じた推論量の指定)、[Q-028](261201-prompt-audit-remediation-discussion.md#q-028-評価を確認できない場合の扱い) |
| [LADR-009](#ladr-009-スキルに含める詳細の規則) | スキルに含める詳細の規則 | 2026-12-02 | [Q-004](261201-prompt-audit-remediation-discussion.md#q-004-指摘-4-の食い違いの解消方法)、[Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲)、[Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設)、[Q-031](261201-prompt-audit-remediation-discussion.md#q-031-スキルへ移す既存文書)、[Q-032](261201-prompt-audit-remediation-discussion.md#q-032-スキルへ移す文書の置き方) |

## LADR-001 案件の対象と生成物の配置先

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

プロンプト監査が、エージェント向け指示ファイルについて 6 件の指摘と 3 件の提案差分を報告しました。この指摘への対応をどの手続きで進め、検討文書をどこへ置くかを決める必要がありました。

### 得られた事実

- 監査は編集を適用しておらず、指摘 1 から指摘 3 は提案差分、指摘 4 から指摘 6 は判断待ちの指摘として報告されています (2026-12-01 の対話セッション)。
- `app/general/docs/prompts/current/` には、進行中の案件の検討文書が置かれています。
- 設計指針 ([agents-and-skills-guideline.md](../../agents-and-skills-guideline.md) の 40 行目) は、ワークスペース構成や CI に固有のスキルを `app/<workspace>/.agents/skills/` に配置すると定めています。`app/c-modernization-kit/.agents/skills/` には `fix-ci-warnings` と `release-tag` があります。
- 委譲先に関するメモリは、リポジトリの外 (`~/.claude/projects/-home-user-c-modernization-kit/memory/`) にあり、Git の管理対象外です。

### 決定

監査の指摘への対応は、agree-before-implement スキルの手続きで進めます。検討文書は `app/general/docs/prompts/current/` に置きます。

案件の対象には、監査の指摘 1 から指摘 6 に加えて、次の 2 点を含めます。

- 委譲先のエージェントを選定するスキルを、`app/c-modernization-kit/.agents/skills/` に新設します。スキルは claude、codex、agy、grok、kiro-cli の利用率を確認し、大きな作業の着手前にユーザーと委譲先の認識を合わせます。
- 委譲先の選定に関する記載は、エージェントのローカル メモリに残しません。既存のメモリの項目を整理します。

スキルの仕様は [LADR-006](#ladr-006-委譲先の選定スキルの仕様)、整理するメモリの範囲は [LADR-007](#ladr-007-委譲に関するメモリの整理) に記載します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 07:40 | 対話での指示 (`/agree-before-implement` の引数) | 選択肢なし | 「による上記修正計画を、app/general/docs/prompts/current に作成してください。」 | 新規に決定 |
| 2026-12-01 19:15 | [Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) | D: その他 | 委譲先のエージェントの選定を app/c-modernization-kit のスキルにする。claude、codex、agy、grok、kiro-cli の利用率を確認し、大きな作業の着手前にユーザーと認識合わせを行う。残りのトークンや自身のモデルで選定の候補は変わるため、エージェントのローカル メモリには残すべきでない。 | 決定を変更 (案件の対象に、委譲先の選定スキルの新設とメモリの整理を追加) |

## LADR-002 console の破棄 API の記載

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

`app/string-catalog-sample/AGENTS.md` の 13 行目と `docs/architecture.md` の 384 行目は、この app が `cplat_console_dispose` を利用すると書いていますが、サンプルのコマンドは `cplat_console_init()` だけを呼びます。どの範囲で記載を直すかを決める必要がありました。

### 得られた事実

- `app/cplat/prod/include/cplat/console/console.h` の 75 行目から 76 行目は、shutdown コールバックが自動登録されるため、一般的な利用では `cplat_console_dispose` を呼び出す必要はないと記載しています (2026-09-12 のコミット e971ef4c)。
- サンプルの 3 つのコマンドに `cplat_console_dispose` の呼び出しはありません。
- 設計指針 (`agents-and-skills-guideline.md` の 5 行目から 6 行目と 62 行目) は、`AGENTS.md` に詳細を重複して記載せず、一般的な技術解説を記載しないと定めています。

### 決定

`AGENTS.md` と `docs/architecture.md` の両方で、利用する API を `cplat_console_init` に直します。  
`docs/architecture.md` の該当の段落には、破棄の API (`cplat_console_dispose`) はあるが、一般的な利用ではプロセスの終了に合わせた自動の破棄に任せるため呼ばない、という背景を記載します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:15 | [Q-001](261201-prompt-audit-remediation-discussion.md#q-001-指摘-1-の修正範囲) | A: `AGENTS.md` と `docs/architecture.md` の両方を直す | 破棄する API はあるが、一般的なユース ケースではプロセスのライフサイクルに合わせた自動破棄とするため使用しない、という背景を盛り込む。 | 新規に決定 (背景の記載位置は、設計指針から `docs/architecture.md` とした) |

## LADR-003 推敲の原則の文言

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

docsfw の文章規範 (正本) と 2 つのスキル (`japanese-tech-writing`、`review-japanese-doc`) で、推敲の原則「検出は機械、判断は…」の後半が異なります。どちらの文言へそろえるかを決める必要がありました。

### 得られた事実

- 正本 `framework/docsfw/docs/japanese-technical-writing-guideline.md` の 304 行目は「検出は機械、判断は人間またはエージェント」と書いています (2026-09-23)。
- `japanese-tech-writing/SKILL.md` の 23 行目 (2026-10-03) と `review-japanese-doc/SKILL.md` の 74 行目 (2026-09-23) は「検出は機械、判断は文脈」と書いています。

### 決定

正本の推敲の原則を、スキルと同じ「検出は機械、判断は文脈」へそろえます。  
正本の 304 行目は「推敲時は、「検出は機械、判断は文脈」の原則を徹底します。」とします。判断の主体 (人間、エージェント) は、正本にも 2 つのスキルにも書きません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:15 | [Q-005](261201-prompt-audit-remediation-discussion.md#q-005-指摘-5-の原則の文言) | B: 正本を、スキルの「検出は機械、判断は文脈」へそろえる | 判断は文脈であり、原則エージェントが行う想定。 | 新規に決定 (主体の記載は Q-017 で確認) |
| 2026-12-02 04:22 | [Q-017](261201-prompt-audit-remediation-discussion.md#q-017-推敲の原則の判断の主体) | A: 主体を書かない。正本とスキルは「検出は機械、判断は文脈」だけにする | なし | 決定を補足 (主体を書かないことを確定) |

## LADR-004 推敲の観点一覧の再掲

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

2 つのスキルは、正本の推敲の 8 つの観点と「情報の非付加」の列挙を本文に再掲しており、列挙はすでに 3 か所で異なります。再掲をどう扱うかを決める必要がありました。

### 得られた事実

- 「情報の非付加」で補ってはならないものの列挙は、正本 (322 行目) が「動作主、名詞、行動、原因、条件、数値、例、専門用語」、`japanese-tech-writing` (24 行目) が「主体、数値、設定値、原因、効果」、`review-japanese-doc` (70 行目) が「主体、数値、原因、効果」です。
- 設計指針の 79 行目は、同じ詳細を SKILL.md と通常文書の双方へ記載しないと定めています。

### 決定

2 つのスキルの観点一覧と「情報の非付加」の列挙を、正本の該当節への参照に置き換えます。推敲の原則の文は、スキルに残します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:15 | [Q-006](261201-prompt-audit-remediation-discussion.md#q-006-指摘-5-の観点一覧の再掲) | A: 2 つのスキルの観点一覧と列挙を、正本の該当節への参照に置き換える | なし | 新規に決定 |

## LADR-005 agy へ推敲を任せる条件

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

docsfw の 2 つのスキルは、`agy` が利用可能な環境であれば Antigravity CLI へ作業を任せるよう指示しています。コマンドが導入されていれば利用枠が尽きていても「利用可能」と読めるため、条件を変更するかを決める必要がありました。

### 得られた事実

- 条件の記載は `japanese-tech-writing/SKILL.md` の 42 行目と `review-japanese-doc/SKILL.md` の 13 行目にあります。
- `agy --help` (版 1.5.20) には、利用枠の残りを事前に表示するサブコマンドはありません。
- `framework/docsfw` は汎用層であり、設計指針の「依存方向」(43 行目から 50 行目) により、`app/c-modernization-kit` のスキルを参照できません。

### 決定

2 つのスキルの条件を「`agy` が導入済みで利用枠が残っている場合」へ絞り、利用できない場合は自身で作業を行う旨を追記します。日本語の推敲は agy を優先します。この条件は docsfw の 2 つのスキルに置きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:15 | [Q-008](261201-prompt-audit-remediation-discussion.md#q-008-指摘-6-の-agy-利用条件) | B: 条件を「導入済みで利用枠が残っている場合」へ絞り、利用できない場合は自身で行う旨を追記する | 日本語の推敲は agy を優先する。 | 新規に決定 |

## LADR-006 委譲先の選定スキルの仕様

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

委譲先のエージェントを選定するスキルを `app/c-modernization-kit` に新設することが決まりました ([LADR-001](#ladr-001-案件の対象と生成物の配置先))。スキルの名前、各 CLI の残量の確かめ方、ユーザーと認識を合わせる時点と形式、作業別のスキルが定める委譲先との優先関係を決める必要がありました。

### 得られた事実

- `app/*/.agents/skills/` と `framework/*/.agents/skills/` に `select-delegation-agent` という名前のスキルはありません (2026-12-02 に確認)。`make skills` は、同じ名前のスキルが複数あるとエラーで停止します (`app/general/docs/skill-sync.md`)。
- 各 CLI のヘルプ (claude 2.1.333、codex 0.172.0、agy 1.5.20、grok 1.0.92、kiro-cli 3.7.1。2026-12-01 に確認) では、残量を表示する非対話のコマンドは grok の `grok usage` だけです。`grok usage` は実行しておらず、出力の形式は未確認です。
- `framework/docsfw` は汎用層であり、設計指針の「依存方向」により、`app/c-modernization-kit` のスキルを参照できません。

### 決定

- スキルの名前は `select-delegation-agent` とし、`app/c-modernization-kit/.agents/skills/select-delegation-agent/SKILL.md` に置きます。
- 残量は、非対話のコマンドで表示できる CLI はそのコマンドを実行して確かめ、表示できない CLI はユーザーに尋ねます。
- 認識合わせは、1 つの依頼で、最初に委譲を計画した時点で 1 回行います。1 つの依頼が複数の案件 (複数の agree-before-implement 案件を含む) にまたがる場合も、依頼の全体で 1 回とし、案件ごと、ゲートごと、委譲ごとに繰り返しません。
- 委譲先の順位は固定しません。各 CLI で使えるモデルの一般的な評価を着手時に web fetch で確かめ、残量、自身のモデル、作業の難易度と合わせて委譲案を作ります。
- 認識合わせでは、対話で表 (CLI、残量、委譲案、使えなくなった場合の代替) を示し、ユーザーの返答を待ってから着手します。
- 合意した委譲先が作業の途中で使えなくなった場合は、作業を止めずに、合意した代替へ切り替え、完了時に切り替えたことを報告します。
- 作業別のスキルが委譲先を指定している作業 (日本語の推敲を agy で行う指定など) は、その指定に従います。このスキルは、指定のない作業の委譲先を決めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-02 04:22 | [Q-018](261201-prompt-audit-remediation-discussion.md#q-018-委譲先選定スキルの名前) | A: `select-delegation-agent` | なし | 新規に決定 |
| 2026-12-02 04:22 | [Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方) | A: 非対話のコマンドで残量を表示できる CLI はそれを実行し、できない CLI は残量をユーザーに尋ねる | なし | 決定を補足 |
| 2026-12-02 04:22 | [Q-020](261201-prompt-audit-remediation-discussion.md#q-020-認識合わせを行う作業の基準) | A: 1 つの依頼で、最初に委譲を計画した時点で 1 回確認する | 複数の agree-before-implement 案件をまとめて実施する場合に、途中で停止したり同じ質問を繰り返すことは避けたい。 | 決定を補足 (複数の案件にまたがる依頼でも 1 回とする。途中で使えなくなった場合は Q-030 で確認) |
| 2026-12-02 04:22 | [Q-021](261201-prompt-audit-remediation-discussion.md#q-021-認識合わせの形式) | A: 対話で表を示し、ユーザーの返答を待ってから着手する | なし | 決定を補足 |
| 2026-12-02 04:22 | [Q-024](261201-prompt-audit-remediation-discussion.md#q-024-作業別スキルと新スキルの優先関係) | A: 作業別スキルの指定を優先し、新しいスキルは指定のない作業の委譲先を決める | なし | 決定を補足 |
| 2026-12-02 04:42 | [Q-029](261201-prompt-audit-remediation-discussion.md#q-029-新スキルの委譲案の拠り所) | A: 順位を固定せず、各 CLI のモデルの一般的な評価を着手時に web fetch で確かめて、委譲案を作る | なし | 決定を補足 |
| 2026-12-02 04:42 | [Q-030](261201-prompt-audit-remediation-discussion.md#q-030-合意した委譲先が使えなくなった場合) | A: 認識合わせの表に代替も含めて合意し、途中では止まらずに代替へ切り替えて、完了時に報告する | なし | 決定を補足 (表に代替の列を追加) |

## LADR-007 委譲に関するメモリの整理

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

委譲先の選定に関する記載は、エージェントのローカル メモリに残さないことが決まりました ([LADR-001](#ladr-001-案件の対象と生成物の配置先))。索引にある委譲先の項目 6 件と、委譲やモデルの選び方に関係する項目 2 件を、どう扱うかを決める必要がありました。

### 得られた事実

- メモリは `~/.claude/projects/-home-user-c-modernization-kit/memory/` にあり、Git の管理対象外です。
- 対象の 8 件のファイルが存在することを、ファイル名で確認しました (2026-12-02)。本文は読んでおらず、検討文書にも転記していません。

### 決定

次の 8 件のファイルを削除し、索引 (`MEMORY.md`) から対応する行を外します。

- `feedback_agent_delegation.md`
- `feedback_codex_effort_low.md`
- `feedback_agy_launch_confirmation.md`
- `feedback_agy_priority_rules.md`
- `feedback_delegation_tiers_20261129.md`
- `feedback_delegation_claude_first_20261130.md`
- `feedback_parallel_agents_limit.md`
- `feedback_design_by_fable.md`

削除は、最終仕様の承認後、新しいスキル ([LADR-006](#ladr-006-委譲先の選定スキルの仕様)) を作成した後に行います。  
8 件の内容を新しいスキルへ引き継ぐ指定はないため、引き継ぐ作業は行いません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-02 04:22 | [Q-022](261201-prompt-audit-remediation-discussion.md#q-022-委譲先のメモリ-6-件の扱い) | A: 6 件のファイルを削除し、索引 (`MEMORY.md`) から外す | なし | 新規に決定 |
| 2026-12-02 04:22 | [Q-023](261201-prompt-audit-remediation-discussion.md#q-023-関連するメモリ-2-件の扱い) | B: 2 件 (「並列実行は 5 本程度まで」「最終仕様は Fable で作る」) とも含め、6 件と同じ扱いにする | 最終仕様をどのモデルで作成するかも、残トークンや状況によって異なりメモリするものではない。 | 決定を補足 (対象を 8 件に拡大) |

## LADR-008 agy の呼び出しの記載

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

`review-japanese-doc` は、agy で使うモデルを系統名と版で名指しし、呼び出し例にも版を固定したモデル名を書いています。`japanese-tech-writing` は別の範囲 (Gemini 系の最新モデル) を指定しています。モデルの更新時にスキルを改訂しなくてよい記載にするため、各行の扱いを決める必要がありました。

### 得られた事実

- `review-japanese-doc/SKILL.md` (`framework/docsfw` 88013fe) は、18 行目に ID の形式の説明、20 行目から 23 行目に Flash 系を名指しした優先順位、25 行目に Pro 系と Low Effort の除外、45 行目と 50 行目に `--model gemini-3.8-flash-medium --effort medium`、59 行目に版の置き換えの注意書きを持ちます。
- `japanese-tech-writing/SKILL.md` の 42 行目は、「Gemini 系の最新モデル」を指定しています。
- 2026-12-01 19:19 JST の `agy models` の一覧 (20 件) に、Flash 系のモデルと `gemini-3.8-flash-medium` はありません。一覧は ID と表示名の 2 列です。

### 決定

- `review-japanese-doc` の「モデルの選定基準」には、次の基準を書きます。作業の着手時に、`agy models` の出力にある Gemini のモデルの一般的な評価を web fetch で確認し、最新の世代のうち中程度の能力を持つモデルを選択します。作業が真に難しい場合は上位のモデルを、真に易しい場合は下位のモデルを選択できます。
- 評価を確認できない場合は、`agy models` の出力と自身の知識から選択し、評価を確認できなかったことを作業の報告に含めます。
- `review-japanese-doc` の 20 行目から 23 行目の優先順位の一覧と、25 行目 (Pro 系と Low Effort を選ばないよう求める行) を削除します。
- `japanese-tech-writing` の 42 行目は、`review-japanese-doc` の「実行環境とモデルの選定」への参照にします。条件の部分は [LADR-005](#ladr-005-agy-へ推敲を任せる条件) に従います。
- `review-japanese-doc` の 45 行目と 50 行目の `--model` の値をプレースホルダー (`<agy models で選んだ ID>`) にして、59 行目の注意書きと 22 行目の例示の ID を削除します。
- `review-japanese-doc` の 18 行目は、「`--model` には、`agy models` の出力の 1 列目の ID を指定してください。2 列目の表示名は `--model` に渡せません。」に書き換えます。
- 呼び出し例の `--effort medium` は既定の値として残します。難易度に応じて medium 以外の推論量のモデルを選んだ場合は、`--effort` の値も ID の末尾と同じ段階にする旨を、呼び出し例の後に書きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:15 | [Q-002](261201-prompt-audit-remediation-discussion.md#q-002-指摘-2-でそろえる向き) | B: `review-japanese-doc` を、`japanese-tech-writing` と同じ「Gemini 系の最新モデル」へ広げる | Gemini Flash は無くなった。agy の最新モデルで、中程度の能力を持ったモデル。という抽象的な表現にして、モデルの更新時に skill を改訂しなくてよいようにする。 | 2 つのスキルを同じ基準にそろえ、系統名や版に依存しない基準にすることを決定 (文言は Q-009 から Q-011 で確認) |
| 2026-12-01 19:15 | [Q-003](261201-prompt-audit-remediation-discussion.md#q-003-指摘-3-のモデル名の書き方) | C: その他 | Q-002 の補足のとおり。 | 呼び出し例にも版や系統を固定したモデル名を書かないことを決定 (書き方は Q-012 から Q-014 で確認) |
| 2026-12-02 04:22 | [Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言) | D: その他 | 着手時に都度、web fetch で一般的な評価を確認して利用モデルを選定する。 | 決定を補足 (確かめ方を確定。対象、水準、確かめられない場合は Q-025、Q-026、Q-028 で確認) |
| 2026-12-02 04:22 | [Q-010](261201-prompt-audit-remediation-discussion.md#q-010-pro-系と-low-の除外行の扱い) | A: 削除する | 真に難易度が高い/低いのであれば選択を妨げない | 新規に決定 (補足を選定基準に書くかどうかは Q-026、Q-027 で確認) |
| 2026-12-02 04:22 | [Q-011](261201-prompt-audit-remediation-discussion.md#q-011-japanese-tech-writing-側の書き方) | A: `review-japanese-doc` の「実行環境とモデルの選定」への参照にする | なし | 決定を補足 |
| 2026-12-02 04:22 | [Q-012](261201-prompt-audit-remediation-discussion.md#q-012-呼び出し例のモデル指定) | A: `--model` の値をプレースホルダーにして、59 行目の注意書きと 22 行目の例示の ID を削除する | なし | 決定を補足 |
| 2026-12-02 04:22 | [Q-013](261201-prompt-audit-remediation-discussion.md#q-013-呼び出し例の推論量の指定) | A: `--effort medium` を残す | なし | 決定を補足 (Q-010 の補足との関係は Q-027 で確認) |
| 2026-12-02 04:22 | [Q-014](261201-prompt-audit-remediation-discussion.md#q-014-モデル-id-の形式の説明) | A: 系統名と版を含まない説明に書き換える | なし | 決定を補足 |
| 2026-12-02 04:42 | [Q-025](261201-prompt-audit-remediation-discussion.md#q-025-agy-のモデル選定の対象範囲) | B: Gemini のモデルに限る | なし | 決定を補足 (対象を確定) |
| 2026-12-02 04:42 | [Q-026](261201-prompt-audit-remediation-discussion.md#q-026-評価を確認して選ぶモデルの水準) | A: 中程度の能力のモデルを既定とし、作業が真に難しい、または易しい場合は上位、下位のモデルを選べると書く | なし | 決定を補足 (水準を確定) |
| 2026-12-02 04:42 | [Q-027](261201-prompt-audit-remediation-discussion.md#q-027-難易度に応じた推論量の指定) | A: `--effort medium` を既定の値として書き、medium 以外を選んだ場合は ID の末尾と同じ段階にする旨を追記する | なし | 決定を補足 (`--effort` の扱いを確定) |
| 2026-12-02 04:42 | [Q-028](261201-prompt-audit-remediation-discussion.md#q-028-評価を確認できない場合の扱い) | A: `agy models` の一覧と自身の知識から選び、確かめられなかったことを報告に含める | なし | 決定を補足 |

## LADR-009 スキルに含める詳細の規則

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

ルートの `AGENTS.md` と設計指針は、スキルの詳細を通常の文書へ置くよう定めています。一方、`agree-before-implement/SKILL.md` は規範の全文を本文に持ち、対応する通常の文書がありません。この食い違いを解消するため、どの詳細をスキルの内部に持つかの規則を決める必要がありました。

### 得られた事実

- ルートの `AGENTS.md` の 44 行目は「SKILL.md は発火条件と作業手順の要点だけを持ち、詳細は正本ドキュメントを参照します。」と定めています。
- `app/general/docs/agents-and-skills-guideline.md` の 15 行目は「判定表、長い例、規範本文は通常のドキュメントへ置き、SKILL.md には再掲しません。」と定めています。
- `app/general/AGENTS.md` の 21 行目は「全 app 向けのスキルは `.agents/skills/` に配置し、詳細を通常文書へ集約してください。」と定めています。
- `agree-before-implement/SKILL.md` は 463 行で、`assets/` にテンプレート 6 件、`references/` に `sources.md` を持ちます。
- 設計指針の 11 行目は「通常のドキュメントは、規範、設計、手順の唯一の詳細記載箇所です。」、ルートの `AGENTS.md` の 43 行目は「詳細な規範、設計、手順は通常のドキュメントを唯一の正本とします。」と定めています。
- ルートの `.agents/skills/README.md` (追跡対象) の 13 行目は「適用条件は `description` に含め、詳細な規範や手順は正本ドキュメントへ集約します。」と定めています (2026-12-02 の最終仕様の作成時に確認)。
- スキルが参照する通常文書を規則の 2 つの条件で評価した結果 (2026-12-02)、`app/c-modernization-kit/docs/ci-warning-remediation.md` (57 行) は `fix-ci-warnings/SKILL.md` と手順が重なり、参照元は `fix-ci-warnings/SKILL.md`、`app/c-modernization-kit/AGENTS.md` の 11 行目、`app/c-modernization-kit/docs/README.md` の 14 行目だけです。

### 決定

スキルの動作に必要なファイル片で、ユーザーが単一の文書として読む必然性のないものは、スキルに含めます。  
この規則に合わせて、設計指針の 15 行目、ルートの `AGENTS.md` の 44 行目、`app/general/AGENTS.md` の 21 行目を改訂します。  
`agree-before-implement` のスキル本文は変更しません。

既存の通常文書のうち、`app/c-modernization-kit/docs/ci-warning-remediation.md` を、重なる記載を除いて `fix-ci-warnings/SKILL.md` の本文へ統合し、元の文書を削除します。参照元の 2 か所を直します。  
`release-workflow.md`、`mock-cplat-guideline.md`、`japanese-translation-style.md`、`markdown-style-bulk-check.md` は、通常文書のまま残します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:15 | [Q-004](261201-prompt-audit-remediation-discussion.md#q-004-指摘-4-の食い違いの解消方法) | A: 設計指針に、持ち運ぶ汎用スキルの例外を明記する。スキル本文は変更しない | 他にも、docs にあっても実質的にスキルからしか参照されないものは、スキル内部に保持すべき。(あまりない認識だが、チェックしてください。) | スキル本文を変更しないことを決定 (例外の範囲は Q-015 で確認) |
| 2026-12-02 04:22 | [Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲) | C: その他 | もう少し正確に言うと、スキルの動作に必要なファイル片で、ユーザーが単一ドキュメントとして読む必然性のないものは、スキルに含める。というルールになる。 | 新規に決定 (規則を確定。既存の文書への適用は Q-031、Q-032 で確認) |
| 2026-12-02 04:22 | [Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設) | D: その他 | Q-015 のルールに従い再考してください。 | 規則の 2 つの条件で既存の文書を評価し直した (判定は Q-031、Q-032 で確認) |
| 2026-12-02 04:42 | [Q-031](261201-prompt-audit-remediation-discussion.md#q-031-スキルへ移す既存文書) | A: `app/c-modernization-kit/docs/ci-warning-remediation.md` を `fix-ci-warnings` へ移す (B から F は選択なし) | なし | 決定を補足 (移す文書を 1 件に確定) |
| 2026-12-02 04:42 | [Q-032](261201-prompt-audit-remediation-discussion.md#q-032-スキルへ移す文書の置き方) | A: `SKILL.md` の本文へ統合し、重なる記載を除いて、元の文書を削除する | なし | 決定を補足 (置き方を確定) |
