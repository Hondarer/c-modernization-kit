<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-13 21:08:19 JST
最終更新エージェント: agy / セッション ID: 19cfb050-966c-456b-98e3-b31d864d1c54
稼働 OS: Linux (WSL)
下流文書: `261213-agree-before-implement-cleanup-discussion.md` (検討用 Markdown)、`261213-agree-before-implement-cleanup-lightadr.md` (簡易 ADR)、`261213-agree-before-implement-cleanup-design.md` (最終仕様)、`261213-agree-before-implement-cleanup-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。同一セッション内で会話の文脈が要約 (コンパクション) された後や、長い中断の後に作業を続ける場合も再開として扱います。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS と実態 (対象成果物の内容や差分、生成物、検証結果など) を照合したうえで、`← **CURRENT**` の項目 (並行作業中の待ち状態で `← **CURRENT**` がない場合は実施中 (🔁️) の項目) から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261213 前提合意スキルの整理 全体管理

ファイル名: `261213-agree-before-implement-cleanup-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261213-agree-before-implement-cleanup-discussion.md`) に、決定事項は簡易 ADR (`261213-agree-before-implement-cleanup-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261213-agree-before-implement-cleanup

検討用 Markdown の版: 2

状態: 完了

## 作業 WBS と進捗管理

`app/general/.agents/skills/agree-before-implement` 配下の各 Markdown ファイルについて、重複記述の削減によるトークン最適化と、誤解を招く表現・指示の矛盾の解消を行う案件の作業 WBS です。小項目 (末端項目) 1 件ごとに着手直前 (🔁️ への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態再判定) に都度この文書を更新します。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (`app/general/.agents/skills/agree-before-implement` 配下全 8 個の Markdown ファイルの精読、重複箇所・矛盾・誤解表現の抽出)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 ([Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲) から [Q-017](261213-agree-before-implement-cleanup-discussion.md#q-017-受入条件とサイズ削減の基準)) および初期簡易 ADR の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名または発言者)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261213-agree-before-implement-cleanup-lightadr.md`) への決定事項の反映、WBS の見直し
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答またはユーザーの明示的な指示との一致を確認し、懸念がないことをもってフェーズ 2 へ着手)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261213-agree-before-implement-cleanup-design.md` の作成
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. 対話セッションにおける最終仕様 (`261213-agree-before-implement-cleanup-design.md`) の承認の受付 (第 2 ゲート: 作業着手の合意)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. `app/general/.agents/skills/agree-before-implement/SKILL.md` の構成再編・重複削減・矛盾解消
    - ✅ 4.2. `app/general/.agents/skills/agree-before-implement/references/sources.md` の見直し・整合修正
    - ✅ 4.3. `app/general/.agents/skills/agree-before-implement/assets/*-template.md` (全 6 ファイル: `overview`, `discussion`, `question`, `lightadr`, `design`, `backlog`) のスリム化・整合修正
    - ✅ 4.4. 関連メタデータ (`agents/openai.yaml` 等) の整合確認および永続的知見の反映要否確認
    - ✅ 4.5. 機械的検証 (`text_style_jp.py`、`make skills`、リンク・見出し構造・前後サイズ比較) の実施
    - ✅ 4.6. 受入条件への適合確認 (全作業の完了確認)
    - ✅ 4.7. 簡易 ADR (`261213-agree-before-implement-cleanup-lightadr.md`) の最終確認
    - ✅ 4.8. 残課題一覧 (`261213-agree-before-implement-cleanup-backlog.md`) の再構築と整理 (残渣がない場合は削除または未作成確認)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了)

## 対象と参照資料

対象成果物: `app/general/.agents/skills/agree-before-implement/` 配下の Markdown ファイル群 (`SKILL.md`、`references/sources.md`、`assets/overview-template.md`、`assets/discussion-template.md`、`assets/question-template.md`、`assets/lightadr-template.md`、`assets/design-template.md`、`assets/backlog-template.md`。最終的な対象範囲は [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲) で確定)

今回の対象範囲: `agree-before-implement` スキル内 Markdown の重複記述の集約・削減、およびレビューで抽出した指示の矛盾・不整合・誤解を招く表現の解消 (既存規則間の明白な記載漏れである `overview.md` の書き込み可能文書への `backlog.md` 追記、`discussion.md` 更新許可リストの整合、Mermaid 図の順序微調整、`Architectural` 表記統一、Git ユーザー名未設定時のフォールバック表記の整合を含む)

書き込み可能な検討文書: この文書 (`261213-agree-before-implement-cleanup-overview.md`)、検討用 Markdown (`261213-agree-before-implement-cleanup-discussion.md`)、簡易 ADR (`261213-agree-before-implement-cleanup-lightadr.md`)、および必要時の残課題一覧 (`261213-agree-before-implement-cleanup-backlog.md`)

参照資料と版:

- ワークスペース Git HEAD: `92629b67` (`main`)
- [SKILL.md](../../../.agents/skills/agree-before-implement/SKILL.md) (568 行、93.5 KB、`92629b67`)
- [references/sources.md](../../../.agents/skills/agree-before-implement/references/sources.md) (50 行、22.4 KB、`92629b67`)
- `app/general/.agents/skills/agree-before-implement/assets/*-template.md` (全 6 ファイル、合計 295 行、28.4 KB、`92629b67`)
- [AGENTS.md](../../../../../AGENTS.md)、[app/general/AGENTS.md](../../../AGENTS.md)、[AGENTS とスキルの設計指針](../../agents-and-skills-guideline.md)、[スキル同期](../../skill-sync.md)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | ユーザー依頼 (重複削減によるトークン最適化と矛盾・誤解表現の解消、利用者: 本スキルを利用する AI エージェントおよびユーザー)、[LADR-001](261213-agree-before-implement-cleanup-lightadr.md#ladr-001-見直しの目的と案件ファイルの配置先) |
| 範囲・境界 | 確認済み | [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲)、[Q-002](261213-agree-before-implement-cleanup-discussion.md#q-002-出典一覧の独自設計節の扱い)、[Q-003](261213-agree-before-implement-cleanup-discussion.md#q-003-テンプレートの再開手順と本文説明のスリム化)、[Q-004](261213-agree-before-implement-cleanup-discussion.md#q-004-テンプレート冒頭のファイル名行の扱い)、[Q-014](261213-agree-before-implement-cleanup-discussion.md#q-014-個別アプリ名と固有ツール例とローカル-uri-の汎用化) |
| 入力・根拠 | 確認済み | 全 8 ファイル (`92629b67`) およびリポジトリ規範 (`AGENTS.md`、`app/general/AGENTS.md`、`agents-and-skills-guideline.md`、`skill-sync.md`) を確認済み |
| 整合性・依存関係 | 確認済み | [Q-005](261213-agree-before-implement-cleanup-discussion.md#q-005-第-1-ゲート前の検討文書に対するフォーマット検証)、[Q-006](261213-agree-before-implement-cleanup-discussion.md#q-006-記録の更新がない応答での出力形式)、[Q-007](261213-agree-before-implement-cleanup-discussion.md#q-007-三段階ゲートの名称と第-1-ゲートの表現)、[Q-008](261213-agree-before-implement-cleanup-discussion.md#q-008-文書内の日時と日付の書式統一)、[Q-009](261213-agree-before-implement-cleanup-discussion.md#q-009-検討用-markdown-の版番号の進め方)、[Q-010](261213-agree-before-implement-cleanup-discussion.md#q-010-回答追記後の書式例の明文化)、[Q-015](261213-agree-before-implement-cleanup-discussion.md#q-015-skill-本文の構成再編と重複削減の強度)、[Q-016](261213-agree-before-implement-cleanup-discussion.md#q-016-回答記録におけるトランスクリプト言及の扱い) |
| 実現性・例外 | 確認済み | [Q-005](261213-agree-before-implement-cleanup-discussion.md#q-005-第-1-ゲート前の検討文書に対するフォーマット検証)、[Q-006](261213-agree-before-implement-cleanup-discussion.md#q-006-記録の更新がない応答での出力形式)、[Q-011](261213-agree-before-implement-cleanup-discussion.md#q-011-通常の回答待ちと承認待ちの-wbs-状態)、[Q-012](261213-agree-before-implement-cleanup-discussion.md#q-012-複数ターン質問時の-wbs-小項目管理)、[Q-013](261213-agree-before-implement-cleanup-discussion.md#q-013-検討用-markdown-省略時の全体管理文書の記載) |
| 受入条件・検証 | 確認済み | [Q-017](261213-agree-before-implement-cleanup-discussion.md#q-017-受入条件とサイズ削減の基準) |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。Q-ID には検討用 Markdown の該当見出しへのリンクを設けます。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲) | 見直しの対象ファイル範囲 | 解決済み | なし | [LADR-002](261213-agree-before-implement-cleanup-lightadr.md#ladr-002-見直しの対象範囲と明白な記載漏れの一括整合) |
| [Q-002](261213-agree-before-implement-cleanup-discussion.md#q-002-出典一覧の独自設計節の扱い) | `references/sources.md` の独自設計節の扱い | 解決済み | [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲) | [LADR-003](261213-agree-before-implement-cleanup-lightadr.md#ladr-003-出典一覧の独自設計節の圧縮方針) |
| [Q-003](261213-agree-before-implement-cleanup-discussion.md#q-003-テンプレートの再開手順と本文説明のスリム化) | テンプレートの再開手順と本文説明のスリム化 | 解決済み | [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲) | [LADR-004](261213-agree-before-implement-cleanup-lightadr.md#ladr-004-テンプレートのスリム化と冒頭ファイル名行の削除) |
| [Q-004](261213-agree-before-implement-cleanup-discussion.md#q-004-テンプレート冒頭のファイル名行の扱い) | テンプレート冒頭の `ファイル名:` 行の扱い | 解決済み | [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲)、[Q-003](261213-agree-before-implement-cleanup-discussion.md#q-003-テンプレートの再開手順と本文説明のスリム化) | [LADR-004](261213-agree-before-implement-cleanup-lightadr.md#ladr-004-テンプレートのスリム化と冒頭ファイル名行の削除) |
| [Q-005](261213-agree-before-implement-cleanup-discussion.md#q-005-第-1-ゲート前の検討文書に対するフォーマット検証) | 第 1 ゲート前の検討文書に対するフォーマット検証・整形の可否 | 解決済み | なし | [LADR-005](261213-agree-before-implement-cleanup-lightadr.md#ladr-005-第-1-ゲート前の案件文書整形とユーザー応答整形の扱い) |
| [Q-006](261213-agree-before-implement-cleanup-discussion.md#q-006-記録の更新がない応答での出力形式) | 記録の更新がない応答での `📝記録の更新:` の出力形式 | 解決済み | [Q-015](261213-agree-before-implement-cleanup-discussion.md#q-015-skill-本文の構成再編と重複削減の強度) | [LADR-006](261213-agree-before-implement-cleanup-lightadr.md#ladr-006-skill-本文の構成再編と対話セッション報告形式) |
| [Q-007](261213-agree-before-implement-cleanup-discussion.md#q-007-三段階ゲートの名称と第-1-ゲートの表現) | 三段階ゲートの名称と第 1 ゲートの表現 | 解決済み | なし | [LADR-007](261213-agree-before-implement-cleanup-lightadr.md#ladr-007-三段階ゲートの名称と第-1-ゲートの扱い) |
| [Q-008](261213-agree-before-implement-cleanup-discussion.md#q-008-文書内の日時と日付の書式統一) | 文書内の日時・日付の書式統一 | 解決済み | なし | [LADR-008](261213-agree-before-implement-cleanup-lightadr.md#ladr-008-文書内の日時と日付の書式統一) |
| [Q-009](261213-agree-before-implement-cleanup-discussion.md#q-009-検討用-markdown-の版番号の進め方) | `検討用 Markdown の版` の進め方 | 解決済み | なし | [LADR-009](261213-agree-before-implement-cleanup-lightadr.md#ladr-009-検討用-markdown-の運用細則の明確化) |
| [Q-010](261213-agree-before-implement-cleanup-discussion.md#q-010-回答追記後の書式例の明文化) | 回答追記後の **Answer** / **Assessment** / **History** の書式例 | 解決済み | なし | [LADR-009](261213-agree-before-implement-cleanup-lightadr.md#ladr-009-検討用-markdown-の運用細則の明確化) |
| [Q-011](261213-agree-before-implement-cleanup-discussion.md#q-011-通常の回答待ちと承認待ちの-wbs-状態) | 通常の回答待ち・承認待ちの WBS 状態 (`🔁️` と `🚫` の区別) | 解決済み | なし | [LADR-010](261213-agree-before-implement-cleanup-lightadr.md#ladr-010-作業-wbs-の待機状態と複数ターン管理) |
| [Q-012](261213-agree-before-implement-cleanup-discussion.md#q-012-複数ターン質問時の-wbs-小項目管理) | 複数ターン質問時の WBS 小項目管理 | 解決済み | [Q-011](261213-agree-before-implement-cleanup-discussion.md#q-011-通常の回答待ちと承認待ちの-wbs-状態) | [LADR-010](261213-agree-before-implement-cleanup-lightadr.md#ladr-010-作業-wbs-の待機状態と複数ターン管理) |
| [Q-013](261213-agree-before-implement-cleanup-discussion.md#q-013-検討用-markdown-省略時の全体管理文書の記載) | 検討用 Markdown 省略時の全体管理文書の記載方法 | 解決済み | なし | [LADR-009](261213-agree-before-implement-cleanup-lightadr.md#ladr-009-検討用-markdown-の運用細則の明確化) |
| [Q-014](261213-agree-before-implement-cleanup-discussion.md#q-014-個別アプリ名と固有ツール例とローカル-uri-の汎用化) | 個別 app 名・固有ツール名・ローカル URI 例の汎用化 | 解決済み | [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲) | [LADR-011](261213-agree-before-implement-cleanup-lightadr.md#ladr-011-汎用スキル内の固有例とローカル-uri-の置き換え) |
| [Q-015](261213-agree-before-implement-cleanup-discussion.md#q-015-skill-本文の構成再編と重複削減の強度) | `SKILL.md` の構成再編と重複削減の強度 | 解決済み | [Q-006](261213-agree-before-implement-cleanup-discussion.md#q-006-記録の更新がない応答での出力形式) | [LADR-006](261213-agree-before-implement-cleanup-lightadr.md#ladr-006-skill-本文の構成再編と対話セッション報告形式) |
| [Q-016](261213-agree-before-implement-cleanup-discussion.md#q-016-回答記録におけるトランスクリプト言及の扱い) | 回答記録におけるトランスクリプト (`.vtt`) 言及の扱い | 解決済み | なし | [LADR-009](261213-agree-before-implement-cleanup-lightadr.md#ladr-009-検討用-markdown-の運用細則の明確化) |
| [Q-017](261213-agree-before-implement-cleanup-discussion.md#q-017-受入条件とサイズ削減の基準) | 受入条件とサイズ削減の基準 | 解決済み | [Q-001](261213-agree-before-implement-cleanup-discussion.md#q-001-見直しの対象ファイル範囲)、[Q-015](261213-agree-before-implement-cleanup-discussion.md#q-015-skill-本文の構成再編と重複削減の強度) | [LADR-012](261213-agree-before-implement-cleanup-lightadr.md#ladr-012-受入条件と検証基準) |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261213-agree-before-implement-cleanup-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (2026-12-13 20:58 JST 確定)

最終仕様 (`design.md`) の合意版 (第 2 ゲート): 承認済み (2026-12-13 21:01 JST 承認)

更新予定の成果物: `app/general/.agents/skills/agree-before-implement/` 配下の全 8 個の Markdown ファイル (`SKILL.md`、`references/sources.md`、`assets/overview-template.md`、`assets/discussion-template.md`、`assets/question-template.md`、`assets/lightadr-template.md`、`assets/design-template.md`、`assets/backlog-template.md`)、および整合確認結果に応じた `agents/openai.yaml`

受入条件: (1) 必要な仕様・制約の欠落がないこと、(2) 合意した全重複・矛盾・不整合が解消されていること、(3) `text_style_jp.py`、`make skills`、見出し階層および内部リンク検証を通過すること (強制サイズ上限値は設けず、変更前後の行数・バイト数比較表を提示して確認)

## 経緯

案件の進行上の出来事を、発生順に末尾へ追記します。個々の決定の内容は簡易 ADR に記載し、ここには出来事と参照先だけを記載します。

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-13 20:40 | 案件の開始 | ユーザーより `agree-before-implement` スキル自体を用いた修正プラン策定の指示を受領。案件ファイルの配置先を `app/general/docs/prompts/current` と確定 ([LADR-001](261213-agree-before-implement-cleanup-lightadr.md#ladr-001-見直しの目的と案件ファイルの配置先)) |
| 2026-12-13 20:41 | 全体管理文書の作成 | `261213-agree-before-implement-cleanup-overview.md` を作成し、WBS 1.2 (確認項目 Q-001 から Q-017 および初期簡易 ADR の作成) に着手 |
| 2026-12-13 20:44 | 版 1 の質問と初期簡易 ADR の作成 | `261213-agree-before-implement-cleanup-discussion.md` (Q-001 から Q-017) および `261213-agree-before-implement-cleanup-lightadr.md` (LADR-001) を作成。WBS 1.2 を完了し、1.3 (版 1 のユーザー回答待ち) へ移行 |
| 2026-12-13 20:55 | 版 1 回答の受領と記録 | Q-001 から Q-017 全 17 件のユーザー回答を受領し、`discussion.md` (版 2) へ回答者・回答日時・Assessment・確定記法を反映。WBS 1.3 を完了し、1.4 (簡易 ADR 反映と観点確認) へ移行 |
| 2026-12-13 20:58 | 第 1 ゲート通過と最終仕様作成への着手 | 全 17 件の Q 解決・全 6 観点確認済み・簡易 ADR (`LADR-001` から `LADR-012`) との一致を確認。検討用 Markdown 合意版を版 2 で確定し、WBS 1.4・2.1・2.2 を完了して WBS 3.1 (`design.md` 作成) に着手 |
| 2026-12-13 20:59 | 最終仕様の作成 | `261213-agree-before-implement-cleanup-design.md` を作成。WBS 3.1 を完了し、3.2 (受入条件と整合性の確認) へ移行 |
| 2026-12-13 21:01 | 第 2 ゲート承認依頼の準備完了 | 全 4 文書の整合性・自己完結性・`text_style_jp.py --dry-run` を確認。WBS 3.2 を完了し、3.3 (最終仕様の承認待ち) へ移行 |
| 2026-12-13 21:01 | 第 2 ゲート承認受領と作業着手 | ユーザーより最終仕様の承認を受領。WBS 3.3 を完了し、WBS 4.1 (`SKILL.md` の更新) に着手 |
| 2026-12-13 21:06 | 全作業・機械検証の完了と第 3 ゲート提示 | 全 8 個の Markdown ファイルの更新、関連メタデータ整合確認、機械検証 (`text_style_jp.py`・`make skills`・見出しおよびリンク検証)、受入条件確認、簡易 ADR 最終確認、残課題なし確認を完了 (合計 144,252 B → 70,416 B、-51.2%)。WBS 4.1 から 5.1 を完了し、5.2 (第 3 ゲート: 成果物の承認待ち) へ移行 |
| 2026-12-13 21:08 | 第 3 ゲート承認とスキル完了 | ユーザーより成果物の承認を受領。WBS 5.2 を完了し `← **CURRENT**` を除去、状態を「完了」へ更新してスキル フローを終了 |

## 反映と検証の記録

### 対応箇所

- `app/general/.agents/skills/agree-before-implement/SKILL.md`: 構成再編、重複削減 (正本 1 箇所主義)、矛盾・運用細則の統一、汎用化、frontmatter 簡潔化
- `app/general/.agents/skills/agree-before-implement/references/sources.md`: `## 本スキルの独自設計` を 1 行一覧 (`SKILL.md` 参照形式) へ圧縮
- `app/general/.agents/skills/agree-before-implement/assets/*-template.md` (全 6 ファイル): 骨格＋最小限の HTML メタ情報 (スキル探索誘導保持) へスリム化、冒頭 `ファイル名:` 行削除、各種整合・汎用化
- `app/general/.agents/skills/agree-before-implement/agents/openai.yaml`: `SKILL.md` との整合確認済み (不整合なしのため変更不要)

### 変更前後のサイズ比較

| ファイル | 変更前 (行 / バイト) | 変更後 (行 / バイト) | 増減 (バイト / 率) |
| --- | --- | --- | --- |
| `SKILL.md` | 568 / 93,477 | 424 / 50,097 | -43,380 (-46.4%) |
| `references/sources.md` | 50 / 22,400 | 40 / 6,580 | -15,820 (-70.6%) |
| `assets/overview-template.md` | 108 / 10,321 | 97 / 4,728 | -5,593 (-54.2%) |
| `assets/backlog-template.md` | 51 / 6,093 | 47 / 2,762 | -3,331 (-54.7%) |
| `assets/lightadr-template.md` | 47 / 3,859 | 42 / 2,072 | -1,787 (-46.3%) |
| `assets/discussion-template.md` | 20 / 2,872 | 16 / 1,163 | -1,709 (-59.5%) |
| `assets/design-template.md` | 17 / 2,616 | 13 / 1,225 | -1,391 (-53.2%) |
| `assets/question-template.md` | 52 / 2,614 | 50 / 1,789 | -825 (-31.6%) |
| **合計** | **913 / 144,252** | **729 / 70,416** | **-73,836 (-51.2%)** |

### 検証結果

- `python3 framework/docsfw/bin/text_style_jp.py --dry-run`: 変更した全 8 ファイルすべて指摘なし (終了コード 0)
- `make skills`: 正常完了 (`.agents/skills/agree-before-implement` および `.claude/skills/agree-before-implement` 同期確認済み)
- 見出し階層・内部リンク・相対リンク・固有表現残存チェック: 問題なし (H1 先頭 1 か所・階層飛びなし・実リンク切れなし・固有表現残存なし)

### 未完了項目・残課題

- なし (未対応残渣は発生していないため `backlog.md` は未作成)
