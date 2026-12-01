<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-01 19:26:29 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53SJRB158pcoMsVAZVz
稼働 OS: Linux (WSL)
下流文書: `261201-prompt-audit-remediation-discussion.md` (検討用 Markdown)、`261201-prompt-audit-remediation-lightadr.md` (簡易 ADR)、`261201-prompt-audit-remediation-design.md` (最終仕様)、`261201-prompt-audit-remediation-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261201 プロンプト監査の是正 全体管理

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261201-prompt-audit-remediation-discussion.md`) に、決定事項は簡易 ADR (`261201-prompt-audit-remediation-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261201-prompt-audit-remediation

検討用 Markdown の版: 2

状態: 検討中

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

項目 4 の作業対象は、Q-001 から Q-008 の回答と、追加の Q-009 から Q-024 の回答で確定します。版 2 で、[Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) の回答による範囲の拡大 (委譲先の選定スキルの新設とメモリの整理) を項目 4 に加えました。

- 🚫 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (プロンプト監査の指摘 6 件と、根拠となるファイル、履歴の確認)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 (Q-001 から Q-008) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名または発言者)。Q-001 から Q-008 の回答 (2026-12-01 19:15:05 JST 保存) を受付
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261201-prompt-audit-remediation-lightadr.md`) への決定事項の反映、WBS の見直し。参照元の調査 (Q-004 の補足) と各 CLI の調査 (Q-007 の回答) を含め、追加の確認項目 (Q-009 から Q-024) を作成
    - 🚫 1.5. 追加の確認項目 (Q-009 から Q-024) の回答の受付と記録。停止理由: Q-002、Q-003、Q-004 が未解決で、Q-009 から Q-024 が未回答 ([検討用 Markdown](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言)) ← **CURRENT**
    - ⏸️ 1.6. 追加の回答に基づく検証、簡易 ADR への反映、WBS の見直し
- ⏸️ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ⏸️ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ⏸️ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、解決済み Q の回答またはユーザーの明示的な指示との一致を確認)
- ⏸️ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ⏸️ 3.1. `261201-prompt-audit-remediation-design.md` の作成
    - ⏸️ 3.2. 最終仕様における受入条件と整合性の確認
    - ⏸️ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート: 作業着手の合意)
- ⏸️ 4. 承認された最終仕様に従った作業の実施
    - ⏸️ 4.1. 指摘 1: `app/string-catalog-sample/AGENTS.md` と `app/string-catalog-sample/docs/architecture.md` の更新 ([LADR-002](261201-prompt-audit-remediation-lightadr.md#ladr-002-console-の破棄-api-の記載))
    - ⏸️ 4.2. 指摘 2、3: `framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md` と `framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md` のモデルの選定基準と呼び出し例の更新 ([Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言)、[Q-010](261201-prompt-audit-remediation-discussion.md#q-010-pro-系と-low-の除外行の扱い)、[Q-011](261201-prompt-audit-remediation-discussion.md#q-011-japanese-tech-writing-側の書き方)、[Q-012](261201-prompt-audit-remediation-discussion.md#q-012-呼び出し例のモデル指定)、[Q-013](261201-prompt-audit-remediation-discussion.md#q-013-呼び出し例の推論量の指定)、[Q-014](261201-prompt-audit-remediation-discussion.md#q-014-モデル-id-の形式の説明) の回答で確定)
    - ⏸️ 4.3. 指摘 4: `app/general/docs/agents-and-skills-guideline.md` への例外の追記。範囲によっては `app/general/AGENTS.md` とルートの `AGENTS.md` の改訂、およびスキル専用の文書 4 件の移設 ([Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲)、[Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設) の回答で確定)
    - ⏸️ 4.4. 指摘 5: `framework/docsfw/docs/japanese-technical-writing-guideline.md` の原則の文言と、docsfw の 2 つのスキルの観点一覧の参照化 ([LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言)、[LADR-004](261201-prompt-audit-remediation-lightadr.md#ladr-004-推敲の観点一覧の再掲)、[Q-017](261201-prompt-audit-remediation-discussion.md#q-017-推敲の原則の判断の主体))
    - ⏸️ 4.5. 指摘 6: docsfw の 2 つのスキルの agy の利用条件の更新 ([LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件))
    - ⏸️ 4.6. 委譲先の選定スキルの新設 (`app/c-modernization-kit/.agents/skills/<名前>/SKILL.md`。[Q-018](261201-prompt-audit-remediation-discussion.md#q-018-委譲先選定スキルの名前)、[Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方)、[Q-020](261201-prompt-audit-remediation-discussion.md#q-020-認識合わせを行う作業の基準)、[Q-021](261201-prompt-audit-remediation-discussion.md#q-021-認識合わせの形式)、[Q-024](261201-prompt-audit-remediation-discussion.md#q-024-作業別スキルと新スキルの優先関係) の回答で確定)
    - ⏸️ 4.7. 委譲先に関するメモリの整理 (リポジトリ外の `~/.claude/projects/-home-user-c-modernization-kit/memory/`。[Q-022](261201-prompt-audit-remediation-discussion.md#q-022-委譲先のメモリ-6-件の扱い)、[Q-023](261201-prompt-audit-remediation-discussion.md#q-023-関連するメモリ-2-件の扱い) の回答で確定。4.6 の完了後に実施)
    - ⏸️ 4.8. 正本ドキュメントへの永続的知見の反映 (該当がある場合)
    - ⏸️ 4.9. 変更した Markdown ごとの `text_style_jp.py --dry-run` と `--in-place`、および `make skills` による射影の確認
    - ⏸️ 4.10. 受入条件への適合確認 (全作業の完了確認)
    - ⏸️ 4.11. 簡易 ADR の最終確認
    - ⏸️ 4.12. 残課題一覧 (`261201-prompt-audit-remediation-backlog.md`) の再構築と整理
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了)

## 対象と参照資料

対象成果物: プロンプト監査が指摘したエージェント向け指示ファイルと、同じ記載を持つ文書、新設する委譲先の選定スキル、および委譲先に関するメモリ (リポジトリ外) です。具体的なファイルは作業 WBS の項目 4 に示します。

今回の対象範囲: 2026-12-01 のプロンプト監査 (`/claude-api prompt-audit`、対象モデルは Claude Fable 5.2) が報告した指摘 1 から指摘 6 と、[Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) の回答で加えた委譲先の選定スキルの新設とメモリの整理です ([LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先))。

書き込み可能な検討文書: この文書、検討用 Markdown (`261201-prompt-audit-remediation-discussion.md`)、簡易 ADR (`261201-prompt-audit-remediation-lightadr.md`)

参照資料と版:

| 資料 | 版 |
| --- | --- |
| c-modernization-kit (ワークスペース) | 案件の開始時 dd6fc914、版 2 の検証時 d9201f97 |
| `framework/docsfw` (サブモジュール) | 953f961 |
| `app/cplat` (サブモジュール) | 案件の開始時 fce8e481、版 2 の検証時 8a6caad2 |
| プロンプト監査の報告 | 2026-12-01 の対話セッションで提示。ファイルとしては保存していないため、指摘の内容と根拠は検討用 Markdown の各 Q の **Context** に転記 |
| `agy models` の出力 | 2026-12-01 19:19 JST に取得。内容は [Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言) の **Context** に転記 |
| 各 CLI のヘルプ | claude 2.1.333、codex 0.172.0、agy 1.5.20、grok 1.0.92、kiro-cli 3.7.1。2026-12-01 に取得。内容は [Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方) の **Context** に転記 |
| 文書の参照元の調査 | 2026-12-01 に `git ls-files --recurse-submodules` の追跡対象で実施。方法と結果は [Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設) の **Context** に記載 |

`framework/docsfw` と `app/cplat` は独立した Git ルートです。指摘 2、3、5、6 の変更と、`app/cplat` や `framework/docsfw` の文書を移設する場合の変更は、それぞれのサブモジュール内の差分になります。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | エージェントが読む指示ファイルから、事実と異なる記載と、ファイル間の食い違いを取り除きます。ユーザーの依頼 (2026-12-01、「上記修正計画を作成」) によります。委譲先の選定は、メモリではなくスキルで扱います ([LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先))。 |
| 範囲・境界 | 未解決 | 範囲の拡大は [Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) で確定。例外の範囲と既存文書の移設は [Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲)、[Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設)、メモリの整理の範囲は [Q-022](261201-prompt-audit-remediation-discussion.md#q-022-委譲先のメモリ-6-件の扱い)、[Q-023](261201-prompt-audit-remediation-discussion.md#q-023-関連するメモリ-2-件の扱い) |
| 入力・根拠 | 確認済み | 各指摘の根拠となるファイルの行と履歴、文書の参照元、`agy models` の出力、各 CLI のヘルプを確認済みです。検討用 Markdown の各 Q の **Context** に記載しています。 |
| 整合性・依存関係 | 未解決 | [Q-002](261201-prompt-audit-remediation-discussion.md#q-002-指摘-2-でそろえる向き) の選択と補足の食い違いは [Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言)、[Q-010](261201-prompt-audit-remediation-discussion.md#q-010-pro-系と-low-の除外行の扱い)、[Q-011](261201-prompt-audit-remediation-discussion.md#q-011-japanese-tech-writing-側の書き方)。[Q-004](261201-prompt-audit-remediation-discussion.md#q-004-指摘-4-の食い違いの解消方法) の補足と `app/general/AGENTS.md` などの規則の向きは [Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲)。正本の原則の主体は [Q-017](261201-prompt-audit-remediation-discussion.md#q-017-推敲の原則の判断の主体)。docsfw のスキルと新しいスキルの優先関係は [Q-024](261201-prompt-audit-remediation-discussion.md#q-024-作業別スキルと新スキルの優先関係)。[Q-001](261201-prompt-audit-remediation-discussion.md#q-001-指摘-1-の修正範囲)、[Q-005](261201-prompt-audit-remediation-discussion.md#q-005-指摘-5-の原則の文言)、[Q-006](261201-prompt-audit-remediation-discussion.md#q-006-指摘-5-の観点一覧の再掲)、[Q-008](261201-prompt-audit-remediation-discussion.md#q-008-指摘-6-の-agy-利用条件) は解決済み |
| 実現性・例外 | 未解決 | 呼び出し例の書き方は [Q-012](261201-prompt-audit-remediation-discussion.md#q-012-呼び出し例のモデル指定)、[Q-013](261201-prompt-audit-remediation-discussion.md#q-013-呼び出し例の推論量の指定)、[Q-014](261201-prompt-audit-remediation-discussion.md#q-014-モデル-id-の形式の説明) (ID の末尾と `--effort` の優先関係は未確認)。残量の確かめ方は [Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方) (非対話のコマンドがあるのは grok だけ) |
| 受入条件・検証 | 未解決 | 検証方法 (変更した Markdown への `text_style_jp.py`、`make skills` 後の射影確認、記載と実装の再照合) は確認済みです。受入条件は Q の回答で対象が確定した後に定めます。 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261201-prompt-audit-remediation-discussion.md#q-001-指摘-1-の修正範囲) | 指摘 1 の修正範囲 | 解決済み | なし | [LADR-002](261201-prompt-audit-remediation-lightadr.md#ladr-002-console-の破棄-api-の記載) |
| [Q-002](261201-prompt-audit-remediation-discussion.md#q-002-指摘-2-でそろえる向き) | 指摘 2 でそろえる向き | 未解決 | Q-008、Q-009、Q-010、Q-011 | 未反映 |
| [Q-003](261201-prompt-audit-remediation-discussion.md#q-003-指摘-3-のモデル名の書き方) | 指摘 3 のモデル名の書き方 | 未解決 | Q-012、Q-013、Q-014 | 未反映 |
| [Q-004](261201-prompt-audit-remediation-discussion.md#q-004-指摘-4-の食い違いの解消方法) | 指摘 4 の食い違いの解消方法 | 未解決 | Q-015、Q-016 | 未反映 |
| [Q-005](261201-prompt-audit-remediation-discussion.md#q-005-指摘-5-の原則の文言) | 指摘 5 の原則の文言 | 解決済み | Q-006、Q-017 | [LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言) |
| [Q-006](261201-prompt-audit-remediation-discussion.md#q-006-指摘-5-の観点一覧の再掲) | 指摘 5 の観点一覧の再掲 | 解決済み | Q-005 | [LADR-004](261201-prompt-audit-remediation-lightadr.md#ladr-004-推敲の観点一覧の再掲) |
| [Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) | 指摘 6 のメモリ整理の扱い | 解決済み | Q-008、Q-018 から Q-024 | [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) |
| [Q-008](261201-prompt-audit-remediation-discussion.md#q-008-指摘-6-の-agy-利用条件) | 指摘 6 の agy 利用条件 | 解決済み | Q-002、Q-007、Q-011、Q-024 | [LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件) |
| [Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言) | agy のモデルの選定基準の文言 | 未回答 | Q-002 | 未反映 |
| [Q-010](261201-prompt-audit-remediation-discussion.md#q-010-pro-系と-low-の除外行の扱い) | Pro 系と Low の除外行の扱い | 未回答 | Q-002、Q-009 | 未反映 |
| [Q-011](261201-prompt-audit-remediation-discussion.md#q-011-japanese-tech-writing-側の書き方) | japanese-tech-writing 側の書き方 | 未回答 | Q-002、Q-008、Q-009 | 未反映 |
| [Q-012](261201-prompt-audit-remediation-discussion.md#q-012-呼び出し例のモデル指定) | 呼び出し例のモデル指定 | 未回答 | Q-003、Q-009 | 未反映 |
| [Q-013](261201-prompt-audit-remediation-discussion.md#q-013-呼び出し例の推論量の指定) | 呼び出し例の推論量の指定 | 未回答 | Q-003、Q-009、Q-012 | 未反映 |
| [Q-014](261201-prompt-audit-remediation-discussion.md#q-014-モデル-id-の形式の説明) | モデル ID の形式の説明 | 未回答 | Q-003、Q-009 | 未反映 |
| [Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲) | スキル専用文書の例外の範囲 | 未回答 | Q-004 | 未反映 |
| [Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設) | 既存のスキル専用文書の移設 | 未回答 | Q-004、Q-015 | 未反映 |
| [Q-017](261201-prompt-audit-remediation-discussion.md#q-017-推敲の原則の判断の主体) | 推敲の原則の判断の主体 | 未回答 | Q-005 | 未反映 |
| [Q-018](261201-prompt-audit-remediation-discussion.md#q-018-委譲先選定スキルの名前) | 委譲先選定スキルの名前 | 未回答 | Q-007 | 未反映 |
| [Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方) | 各 CLI の残量の確かめ方 | 未回答 | Q-007 | 未反映 |
| [Q-020](261201-prompt-audit-remediation-discussion.md#q-020-認識合わせを行う作業の基準) | 認識合わせを行う作業の基準 | 未回答 | Q-007 | 未反映 |
| [Q-021](261201-prompt-audit-remediation-discussion.md#q-021-認識合わせの形式) | 認識合わせの形式 | 未回答 | Q-007、Q-019、Q-020 | 未反映 |
| [Q-022](261201-prompt-audit-remediation-discussion.md#q-022-委譲先のメモリ-6-件の扱い) | 委譲先のメモリ 6 件の扱い | 未回答 | Q-007 | 未反映 |
| [Q-023](261201-prompt-audit-remediation-discussion.md#q-023-関連するメモリ-2-件の扱い) | 関連するメモリ 2 件の扱い | 未回答 | Q-007、Q-022 | 未反映 |
| [Q-024](261201-prompt-audit-remediation-discussion.md#q-024-作業別スキルと新スキルの優先関係) | 作業別スキルと新スキルの優先関係 | 未回答 | Q-007、Q-008 | 未反映 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261201-prompt-audit-remediation-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 未確定 (残懸念なし確認時に確定)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-01 07:50 | 案件の開始 | プロンプト監査の指摘 6 件を対象に、全体管理文書、検討用 Markdown、簡易 ADR を作成。依頼に含まれる決定は [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) に記録 |
| 2026-12-01 19:15 | ユーザーの回答 | Q-001 から Q-008 の回答を検討用 Markdown に保存 (Tetsuo Honda) |
| 2026-12-01 19:19 | このセッションへの引き取り | 別セッション (session_01KJc53TzXCs37rcMa1tff4m) で作成した案件を、claude code のセッション (session_01KJc53SJRB158pcoMsVAZVz、Linux (WSL)) が引き取って管理を継続 |
| 2026-12-01 19:26 | 回答の検証と追加の質問 (版 2) | Q-001、Q-005、Q-006、Q-007、Q-008 を解決済み、Q-002、Q-003、Q-004 を未解決とし、追加の確認項目 Q-009 から Q-024 を作成。決定は [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) から [LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件) に記録 |
| 2026-12-01 19:26 | 範囲の拡大と作業 WBS の見直し | Q-007 の回答により、委譲先の選定スキルの新設とメモリの整理を対象に追加。作業 WBS に項目 1.5、1.6、4.6、4.7 を追加し、項目 4 を再編 |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
