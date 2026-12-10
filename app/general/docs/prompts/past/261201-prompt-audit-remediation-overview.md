<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-04 14:04:00 JST
最終更新エージェント: claude code (Opus 5.5。一括進行の統括 session_01KJc53RVYNGgfcitng7LYAm)
稼働 OS: Linux (WSL)
下流文書: `261201-prompt-audit-remediation-discussion.md` (検討用 Markdown)、`261201-prompt-audit-remediation-lightadr.md` (簡易 ADR)、`261201-prompt-audit-remediation-design.md` (最終仕様)、`261201-prompt-audit-remediation-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261201 プロンプト監査の是正 全体管理

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261201-prompt-audit-remediation-discussion.md`) に、決定事項は簡易 ADR (`261201-prompt-audit-remediation-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261201-prompt-audit-remediation

検討用 Markdown の版: 4

状態: 完了 (2026-12-04、第 3 ゲート通過。ユーザーが対話で一括進行の 8 案件の成果物を承認)

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

項目 4 の作業対象は、簡易 ADR の決定 ([LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) から [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則)) と、最終仕様 (`261201-prompt-audit-remediation-design.md`) の作業単位 U1 から U9 で確定しています。版 2 で、[Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) の回答による範囲の拡大 (委譲先の選定スキルの新設とメモリの整理) を項目 4 に加えました。版 3 で項目 1.7 と 1.8 を加え、版 4 で項目 4 を最終仕様の作業単位に合わせて再編しました。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (プロンプト監査の指摘 6 件と、根拠となるファイル、履歴の確認)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 (Q-001 から Q-008) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名または発言者)。Q-001 から Q-008 の回答 (2026-12-01 19:15:05 JST 保存) を受付
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261201-prompt-audit-remediation-lightadr.md`) への決定事項の反映、WBS の見直し。参照元の調査 (Q-004 の補足) と各 CLI の調査 (Q-007 の回答) を含め、追加の確認項目 (Q-009 から Q-024) を作成
    - ✅ 1.5. 追加の確認項目 (Q-009 から Q-024) の回答の受付と記録。Q-009 から Q-024 の回答 (2026-12-02 04:22:16 JST 保存) を受付
    - ✅ 1.6. 追加の回答に基づく検証、簡易 ADR への反映、WBS の見直し。[Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲) の規則による既存文書の再評価を含め、追加の確認項目 (Q-025 から Q-032) を作成
    - ✅ 1.7. 追加の確認項目 (Q-025 から Q-032) の回答の受付と記録。Q-025 から Q-032 の回答 (2026-12-02 04:42:53 JST 保存) を受付
    - ✅ 1.8. Q-025 から Q-032 の回答に基づく検証、簡易 ADR への反映、WBS の見直し。Q-001 から Q-032 のすべてを解決済みとした
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、解決済み Q の回答またはユーザーの明示的な指示との一致を確認)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261201-prompt-audit-remediation-design.md` の作成
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート: 作業着手の合意)。2026-12-02 に対話セッションで承認 (Tetsuo Honda、「プロンプト監査の是正も対象とします」)
- ✅ 4. 承認された最終仕様に従った作業の実施 (作業単位は最終仕様の U1 から U9)
    - ✅ 4.1. U1: `app/string-catalog-sample/AGENTS.md` と `app/string-catalog-sample/docs/architecture.md` の更新 ([LADR-002](261201-prompt-audit-remediation-lightadr.md#ladr-002-console-の破棄-api-の記載))
    - ✅ 4.2. U2: `framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md` の更新 ([LADR-004](261201-prompt-audit-remediation-lightadr.md#ladr-004-推敲の観点一覧の再掲)、[LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件)、[LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載))
    - ✅ 4.3. U3: `framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md` の更新 ([LADR-004](261201-prompt-audit-remediation-lightadr.md#ladr-004-推敲の観点一覧の再掲)、[LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件)、[LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載)。4.2 の後に実施)
    - ✅ 4.4. U4: `framework/docsfw/docs/japanese-technical-writing-guideline.md` の原則の文言の更新 ([LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言))
    - ✅ 4.5. U5: `app/general/docs/agents-and-skills-guideline.md`、ルートの `AGENTS.md`、`app/general/AGENTS.md`、`.agents/skills/README.md` の規則の改訂 ([LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則))
    - ✅ 4.6. U6: `app/c-modernization-kit/docs/ci-warning-remediation.md` の `fix-ci-warnings/SKILL.md` への統合と、`app/c-modernization-kit/AGENTS.md`、`app/c-modernization-kit/docs/README.md` の参照の更新 ([LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則))
    - ✅ 4.7. U7: `app/c-modernization-kit/.agents/skills/select-delegation-agent/SKILL.md` の新設と `make skills` ([LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様))
    - ✅ 4.8. U8: 委譲先に関するメモリ 8 件の削除と索引の更新 (リポジトリ外の `~/.claude/projects/-home-user-c-modernization-kit/memory/`。[LADR-007](261201-prompt-audit-remediation-lightadr.md#ladr-007-委譲に関するメモリの整理)。4.7 の完了後に実施)
    - ✅ 4.9. U9: 全体の検証 (変更した Markdown ごとの `text_style_jp.py --dry-run`、各作業単位の受入条件の再実行、変更ファイルの一覧の照合)
    - ✅ 4.10. 受入条件への適合確認 (全作業の完了確認。Windows 側は、Windows 側のセッションへ `git pull` (サブモジュールの更新を含む) と `make skills` の実行を依頼し、射影の差分がないことの返信で確認。返信がない場合は未確認の事項として提示)
    - ✅ 4.11. 簡易 ADR の最終確認 (LADR-001 から LADR-009 の決定が作業の結果と一致し、変更は不要)
    - ✅ 4.12. 残課題一覧 (`261201-prompt-audit-remediation-backlog.md`) の再構築と整理 (見送り事項と範囲外の残課題がないため、残課題一覧は作成しない)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了) (2026-12-04、ユーザーが対話で承認)

## 対象と参照資料

対象成果物: プロンプト監査が指摘したエージェント向け指示ファイルと、同じ記載を持つ文書、新設する委譲先の選定スキル、および委譲先に関するメモリ (リポジトリ外) です。具体的なファイルは作業 WBS の項目 4 に示します。

今回の対象範囲: 2026-12-01 のプロンプト監査 (`/claude-api prompt-audit`、対象モデルは Claude Fable 5.2) が報告した指摘 1 から指摘 6 と、[Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) の回答で加えた委譲先の選定スキルの新設とメモリの整理です ([LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先))。

書き込み可能な検討文書: この文書、検討用 Markdown (`261201-prompt-audit-remediation-discussion.md`)、簡易 ADR (`261201-prompt-audit-remediation-lightadr.md`)。第 1 ゲートの通過後は、最終仕様 (`261201-prompt-audit-remediation-design.md`) も作成・更新できます。

参照資料と版:

| 資料 | 版 |
| --- | --- |
| c-modernization-kit (ワークスペース) | 案件の開始時 dd6fc914、版 2 の検証時 d9201f97、版 3 の検証時 35de82aa |
| `framework/docsfw` (サブモジュール) | 版 2 の検証時 953f961、版 3 の検証時 88013fe (対象の 2 つのスキルと文章規範の行番号は変わっていません) |
| `app/cplat` (サブモジュール) | 案件の開始時 fce8e481、版 2 の検証時 8a6caad2、版 3 の検証時 7cf372cf |
| プロンプト監査の報告 | 2026-12-01 の対話セッションで提示。ファイルとしては保存していないため、指摘の内容と根拠は検討用 Markdown の各 Q の **Context** に転記 |
| `agy models` の出力 | 2026-12-01 19:19 JST に取得。内容は [Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言) の **Context** に転記 |
| 各 CLI のヘルプ | claude 2.1.333、codex 0.172.0、agy 1.5.20、grok 1.0.92、kiro-cli 3.7.1。2026-12-01 に取得。内容は [Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方) の **Context** に転記 |
| 文書の参照元の調査 | 2026-12-01 に `git ls-files --recurse-submodules` の追跡対象で実施。方法と結果は [Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設) の **Context** に記載 |
| 既存文書の再評価 | 2026-12-02 にワークスペース 35de82aa で実施。[Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲) の規則の 2 つの条件で、スキルが参照する通常文書を評価。方法と結果は [Q-031](261201-prompt-audit-remediation-discussion.md#q-031-スキルへ移す既存文書) の **Context** に記載 |

`framework/docsfw` と `app/cplat` は独立した Git ルートです。指摘 2、3、5、6 の変更と、`app/cplat` や `framework/docsfw` の文書を移設する場合の変更は、それぞれのサブモジュール内の差分になります。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | エージェントが読む指示ファイルから、事実と異なる記載と、ファイル間の食い違いを取り除きます。ユーザーの依頼 (2026-12-01、「上記修正計画を作成」) によります。委譲先の選定は、メモリではなくスキルで扱います ([LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先))。 |
| 範囲・境界 | 確認済み | 範囲の拡大は [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先)、メモリの整理の範囲 (8 件) は [LADR-007](261201-prompt-audit-remediation-lightadr.md#ladr-007-委譲に関するメモリの整理)、スキルに含める詳細の規則と、スキルへ移す既存の文書 (1 件) は [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則)、agy で選ぶモデルの範囲 (Gemini) は [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) で確定しました。規則と向きが異なる記載として最終仕様の作成時に見つけた 3 か所 (設計指針の 11 行目、ルートの `AGENTS.md` の 43 行目、`.agents/skills/README.md` の 13 行目) は、最終仕様の U5 に対象として明示し、第 2 ゲートで承認を求めます。 |
| 入力・根拠 | 確認済み | 各指摘の根拠となるファイルの行と履歴、文書の参照元、`agy models` の出力、各 CLI のヘルプ、スキルが参照する通常文書の内容を確認済みです。検討用 Markdown の各 Q の **Context** に記載しています。 |
| 整合性・依存関係 | 確認済み | モデルを選ぶ水準についての 3 つの回答は [Q-026](261201-prompt-audit-remediation-discussion.md#q-026-評価を確認して選ぶモデルの水準)、`--effort` の扱いは [Q-027](261201-prompt-audit-remediation-discussion.md#q-027-難易度に応じた推論量の指定)、委譲先が途中で使えなくなった場合は [Q-030](261201-prompt-audit-remediation-discussion.md#q-030-合意した委譲先が使えなくなった場合) の回答で食い違いが解消しました ([LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様)、[LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載))。docsfw のスキルと新しいスキルの優先関係は [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様)、正本の原則の主体は [LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言)、規則の向きは [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) で確定しています。簡易 ADR の各決定が、解決済みの Q の回答と一致することを確認しました。 |
| 実現性・例外 | 確認済み | web fetch で評価を確かめられない場合は [Q-028](261201-prompt-audit-remediation-discussion.md#q-028-評価を確認できない場合の扱い) ([LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載))、残量の確かめ方と委譲案の拠り所は [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) で確定しました。ID の末尾と `--effort` の優先関係は未確認のままですが、2 つの値をそろえる書き方 ([Q-027](261201-prompt-audit-remediation-discussion.md#q-027-難易度に応じた推論量の指定)) により、優先関係に依存しません。`make skills` は環境ごとに実行します。Windows 側は、Windows 側のセッションが自身の作業ツリーで `git pull` (サブモジュールの更新を含む) と `make skills` を実行し、射影の差分がないことを返信して確認します。 |
| 受入条件・検証 | 確認済み | 作業単位ごとの受入条件と検証コマンドを、最終仕様の U1 から U9 に定めました。 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261201-prompt-audit-remediation-discussion.md#q-001-指摘-1-の修正範囲) | 指摘 1 の修正範囲 | 解決済み | なし | [LADR-002](261201-prompt-audit-remediation-lightadr.md#ladr-002-console-の破棄-api-の記載) |
| [Q-002](261201-prompt-audit-remediation-discussion.md#q-002-指摘-2-でそろえる向き) | 指摘 2 でそろえる向き | 解決済み | Q-008 から Q-011、Q-025、Q-026、Q-028 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-003](261201-prompt-audit-remediation-discussion.md#q-003-指摘-3-のモデル名の書き方) | 指摘 3 のモデル名の書き方 | 解決済み | Q-012、Q-013、Q-014、Q-027 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-004](261201-prompt-audit-remediation-discussion.md#q-004-指摘-4-の食い違いの解消方法) | 指摘 4 の食い違いの解消方法 | 解決済み | Q-015、Q-016、Q-031、Q-032 | [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) |
| [Q-005](261201-prompt-audit-remediation-discussion.md#q-005-指摘-5-の原則の文言) | 指摘 5 の原則の文言 | 解決済み | Q-006、Q-017 | [LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言) |
| [Q-006](261201-prompt-audit-remediation-discussion.md#q-006-指摘-5-の観点一覧の再掲) | 指摘 5 の観点一覧の再掲 | 解決済み | Q-005 | [LADR-004](261201-prompt-audit-remediation-lightadr.md#ladr-004-推敲の観点一覧の再掲) |
| [Q-007](261201-prompt-audit-remediation-discussion.md#q-007-指摘-6-のメモリ整理の扱い) | 指摘 6 のメモリ整理の扱い | 解決済み | Q-008、Q-018 から Q-024、Q-029、Q-030 | [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) |
| [Q-008](261201-prompt-audit-remediation-discussion.md#q-008-指摘-6-の-agy-利用条件) | 指摘 6 の agy 利用条件 | 解決済み | Q-002、Q-007、Q-011、Q-024 | [LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件) |
| [Q-009](261201-prompt-audit-remediation-discussion.md#q-009-agy-のモデルの選定基準の文言) | agy のモデルの選定基準の文言 | 解決済み | Q-002、Q-025、Q-026、Q-028、Q-029 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-010](261201-prompt-audit-remediation-discussion.md#q-010-pro-系と-low-の除外行の扱い) | Pro 系と Low の除外行の扱い | 解決済み | Q-002、Q-009、Q-026、Q-027 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-011](261201-prompt-audit-remediation-discussion.md#q-011-japanese-tech-writing-側の書き方) | japanese-tech-writing 側の書き方 | 解決済み | Q-002、Q-008、Q-009 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-012](261201-prompt-audit-remediation-discussion.md#q-012-呼び出し例のモデル指定) | 呼び出し例のモデル指定 | 解決済み | Q-003、Q-009 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-013](261201-prompt-audit-remediation-discussion.md#q-013-呼び出し例の推論量の指定) | 呼び出し例の推論量の指定 | 解決済み | Q-003、Q-009、Q-010、Q-012、Q-027 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-014](261201-prompt-audit-remediation-discussion.md#q-014-モデル-id-の形式の説明) | モデル ID の形式の説明 | 解決済み | Q-003、Q-009 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-015](261201-prompt-audit-remediation-discussion.md#q-015-スキル専用文書の例外の範囲) | スキル専用文書の例外の範囲 | 解決済み | Q-004、Q-031、Q-032 | [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) |
| [Q-016](261201-prompt-audit-remediation-discussion.md#q-016-既存のスキル専用文書の移設) | 既存のスキル専用文書の移設 | 解決済み | Q-004、Q-015、Q-031、Q-032 | [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) |
| [Q-017](261201-prompt-audit-remediation-discussion.md#q-017-推敲の原則の判断の主体) | 推敲の原則の判断の主体 | 解決済み | Q-005 | [LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言) |
| [Q-018](261201-prompt-audit-remediation-discussion.md#q-018-委譲先選定スキルの名前) | 委譲先選定スキルの名前 | 解決済み | Q-007 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-019](261201-prompt-audit-remediation-discussion.md#q-019-各-cli-の残量の確かめ方) | 各 CLI の残量の確かめ方 | 解決済み | Q-007 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-020](261201-prompt-audit-remediation-discussion.md#q-020-認識合わせを行う作業の基準) | 認識合わせを行う作業の基準 | 解決済み | Q-007、Q-030 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-021](261201-prompt-audit-remediation-discussion.md#q-021-認識合わせの形式) | 認識合わせの形式 | 解決済み | Q-007、Q-019、Q-020、Q-029、Q-030 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-022](261201-prompt-audit-remediation-discussion.md#q-022-委譲先のメモリ-6-件の扱い) | 委譲先のメモリ 6 件の扱い | 解決済み | Q-007 | [LADR-007](261201-prompt-audit-remediation-lightadr.md#ladr-007-委譲に関するメモリの整理) |
| [Q-023](261201-prompt-audit-remediation-discussion.md#q-023-関連するメモリ-2-件の扱い) | 関連するメモリ 2 件の扱い | 解決済み | Q-007、Q-022 | [LADR-007](261201-prompt-audit-remediation-lightadr.md#ladr-007-委譲に関するメモリの整理) |
| [Q-024](261201-prompt-audit-remediation-discussion.md#q-024-作業別スキルと新スキルの優先関係) | 作業別スキルと新スキルの優先関係 | 解決済み | Q-007、Q-008 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-025](261201-prompt-audit-remediation-discussion.md#q-025-agy-のモデル選定の対象範囲) | agy のモデル選定の対象範囲 | 解決済み | Q-002、Q-009、Q-026 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-026](261201-prompt-audit-remediation-discussion.md#q-026-評価を確認して選ぶモデルの水準) | 評価を確認して選ぶモデルの水準 | 解決済み | Q-002、Q-009、Q-010、Q-025、Q-027 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-027](261201-prompt-audit-remediation-discussion.md#q-027-難易度に応じた推論量の指定) | 難易度に応じた推論量の指定 | 解決済み | Q-003、Q-010、Q-013、Q-026 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-028](261201-prompt-audit-remediation-discussion.md#q-028-評価を確認できない場合の扱い) | 評価を確認できない場合の扱い | 解決済み | Q-008、Q-009、Q-020 | [LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載) |
| [Q-029](261201-prompt-audit-remediation-discussion.md#q-029-新スキルの委譲案の拠り所) | 新スキルの委譲案の拠り所 | 解決済み | Q-007、Q-009、Q-020、Q-021 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-030](261201-prompt-audit-remediation-discussion.md#q-030-合意した委譲先が使えなくなった場合) | 合意した委譲先が使えなくなった場合 | 解決済み | Q-019、Q-020、Q-021 | [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) |
| [Q-031](261201-prompt-audit-remediation-discussion.md#q-031-スキルへ移す既存文書) | スキルへ移す既存文書 | 解決済み | Q-004、Q-015、Q-016、Q-032 | [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) |
| [Q-032](261201-prompt-audit-remediation-discussion.md#q-032-スキルへ移す文書の置き方) | スキルへ移す文書の置き方 | 解決済み | Q-015、Q-016、Q-031 | [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261201-prompt-audit-remediation-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 4 (2026-12-02。Q-001 から Q-032 がすべて解決済み)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-02 04:51:54 JST 版 (2026-12-02 に承認)

更新予定の成果物: 最終仕様の U1 から U8 の対象です。

- `app/string-catalog-sample/AGENTS.md`、`app/string-catalog-sample/docs/architecture.md`
- `framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md`、`framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md`、`framework/docsfw/docs/japanese-technical-writing-guideline.md` (サブモジュール内)
- `app/general/docs/agents-and-skills-guideline.md`、`AGENTS.md`、`app/general/AGENTS.md`、`.agents/skills/README.md`
- `app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md`、`app/c-modernization-kit/AGENTS.md`、`app/c-modernization-kit/docs/README.md`、`app/c-modernization-kit/docs/ci-warning-remediation.md` (削除)
- `app/c-modernization-kit/.agents/skills/select-delegation-agent/SKILL.md` (新規)
- `~/.claude/projects/-home-user-c-modernization-kit/memory/` の 8 ファイル (削除) と `MEMORY.md` (リポジトリ外)

受入条件: 最終仕様の U1 から U8 の各受入条件と、U9 の全体の受入条件です。

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-01 07:50 | 案件の開始 | プロンプト監査の指摘 6 件を対象に、全体管理文書、検討用 Markdown、簡易 ADR を作成。依頼に含まれる決定は [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) に記録 |
| 2026-12-01 19:15 | ユーザーの回答 | Q-001 から Q-008 の回答を検討用 Markdown に保存 (Tetsuo Honda) |
| 2026-12-01 19:19 | このセッションへの引き取り | 別セッション (session_01KJc53TzXCs37rcMa1tff4m) で作成した案件を、claude code のセッション (session_01KJc53SJRB158pcoMsVAZVz、Linux (WSL)) が引き取って管理を継続 |
| 2026-12-01 19:26 | 回答の検証と追加の質問 (版 2) | Q-001、Q-005、Q-006、Q-007、Q-008 を解決済み、Q-002、Q-003、Q-004 を未解決とし、追加の確認項目 Q-009 から Q-024 を作成。決定は [LADR-001](261201-prompt-audit-remediation-lightadr.md#ladr-001-案件の対象と生成物の配置先) から [LADR-005](261201-prompt-audit-remediation-lightadr.md#ladr-005-agy-へ推敲を任せる条件) に記録 |
| 2026-12-01 19:26 | 範囲の拡大と作業 WBS の見直し | Q-007 の回答により、委譲先の選定スキルの新設とメモリの整理を対象に追加。作業 WBS に項目 1.5、1.6、4.6、4.7 を追加し、項目 4 を再編 |
| 2026-12-02 04:22 | ユーザーの回答 | Q-009 から Q-024 の回答を検討用 Markdown に保存 (Tetsuo Honda) |
| 2026-12-02 04:24 | このセッションへの引き取り | claude code のセッション (session_01KJc53TZjC4n3HNnmdD9bpw、Linux (WSL)) が引き取って管理を継続 |
| 2026-12-02 04:33 | 回答の検証と追加の質問 (版 3) | Q-010、Q-011、Q-012、Q-014、Q-015、Q-017 から Q-024 を解決済み、Q-009、Q-013、Q-016 を未解決とし、追加の確認項目 Q-025 から Q-032 を作成。Q-002、Q-003、Q-004 は未解決のまま。決定は [LADR-003](261201-prompt-audit-remediation-lightadr.md#ladr-003-推敲の原則の文言)、[LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様) から [LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) に記録 |
| 2026-12-02 04:33 | 作業 WBS の見直し | 項目 1.7、1.8 を追加。項目 4.2、4.3、4.6、4.7 の根拠を、解決済みの決定と追加の Q に更新 |
| 2026-12-02 04:42 | ユーザーの回答 | Q-025 から Q-032 の回答を検討用 Markdown に保存 (Tetsuo Honda) |
| 2026-12-02 04:51 | 回答の検証 (版 4) | Q-025 から Q-032 と、未解決であった Q-002、Q-003、Q-004、Q-009、Q-013、Q-016 を解決済みとした。決定は [LADR-006](261201-prompt-audit-remediation-lightadr.md#ladr-006-委譲先の選定スキルの仕様)、[LADR-008](261201-prompt-audit-remediation-lightadr.md#ladr-008-agy-の呼び出しの記載)、[LADR-009](261201-prompt-audit-remediation-lightadr.md#ladr-009-スキルに含める詳細の規則) に記録 |
| 2026-12-02 04:51 | 第 1 ゲートの通過 | 未解決の Q と観点がないことを確認し、検討用 Markdown の合意版を版 4 とした |
| 2026-12-02 04:51 | 最終仕様の作成と作業 WBS の見直し | `261201-prompt-audit-remediation-design.md` を作成。項目 4 を最終仕様の作業単位 U1 から U9 に合わせて再編。第 2 ゲートの承認待ち |
| 2026-12-02 04:55 | 第 2 ゲートの通過 | ユーザーが対話セッションで最終仕様を承認 (Tetsuo Honda、「プロンプト監査の是正も対象とします」)。一括進行の担当エージェント (claude code、Linux (WSL)) が作業を開始。Git の書き込み操作は、一括進行の共通規則でユーザーが許可済み |
| 2026-12-02 04:59 | Windows 側の `make skills` の手順の明確化 | ユーザーの補足 (統括経由、「make skills は、それぞれの環境で pull してそれぞれで動作させる必要があるはず。」) により、最終仕様の U7 の注記と全体の受入条件、作業 WBS の項目 4.10 を、Windows 側のセッションが `git pull` (サブモジュールの更新を含む) の後に `make skills` を実行して結果を返信する手順に改めた |
| 2026-12-02 05:23 | 作業の実施と検証 | U1 から U9 を実施し、受入条件を確認。`framework/docsfw` を 6752661 で、ワークスペースを 48068431 で push。CI と、Windows 側のセッションによる `make skills` の結果を確認中 |
| 2026-12-02 05:24 | Windows 側の確認 | Windows 側のセッションが `git pull`、サブモジュールの更新、`make skills` を実行し、射影の差分がないことを返信。作業 WBS の項目 4 を完了とし、第 3 ゲートの承認待ち |
| 2026-12-02 09:15 | CI の確認 | ワークスペース 48068431 の CI 46737036861 が全ジョブ成功 (build-and-test-linux の ol8・ol9・ol10、build-and-test-windows、docs、verify-gen、warnings-summary、deploy-pages)。warnings-summary の注釈と `*-warns` の成果物はなし。統括 (claude code、session_01KJc53RXB6vnzTceeSeQ6NU、Linux (WSL)) が確認し、第 3 ゲートの提示へ進めた |

## 反映と検証の記録

| 作業単位 | 対応箇所 | 検証結果 |
| --- | --- | --- |
| U1 | `app/string-catalog-sample/AGENTS.md`、`app/string-catalog-sample/docs/architecture.md` | 受入条件の grep の出力は `architecture.md` の「破棄の API」の 1 行だけ |
| U2 | `framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md` | 除外語の grep の出力なし。呼び出し例の一致は 2 件。3 つの見出しが残存 |
| U3 | `framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md` | 受入条件の grep の出力なし |
| U4 | `framework/docsfw/docs/japanese-technical-writing-guideline.md` | 受入条件の grep の出力なし |
| U5 | `app/general/docs/agents-and-skills-guideline.md`、ルートの `AGENTS.md`、`app/general/AGENTS.md`、`.agents/skills/README.md` | 旧文言の grep の出力なし。新文言の件数は 4 ファイルとも 1 以上。`agree-before-implement` の差分なし。ルートの `AGENTS.md` は、testfw の担当の変更 (5251ad7e) を取り込んだ後に変更 |
| U6 | `app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md`、`app/c-modernization-kit/AGENTS.md`、`app/c-modernization-kit/docs/README.md`、`app/c-modernization-kit/docs/ci-warning-remediation.md` (削除) | 参照の grep の出力なし。frontmatter は変更なし。対象外の文書の差分なし。`app/cplat` の作業ツリーには別案件 (時刻型の継続) の未コミット変更があり、この案件の変更ではないことを確認 |
| U7 | `app/c-modernization-kit/.agents/skills/select-delegation-agent/SKILL.md` (新規) | WSL で `make skills` が `INFO: skills sync completed.` で終了。射影のシンボリック リンクと `name:` の行を確認。追跡対象の変更なし |
| U8 | リポジトリ外のメモリ 8 ファイルと `MEMORY.md` | 残存ファイルなし、索引の該当行 0、索引は 32 行 |
| U9 | 変更した Markdown 13 ファイル | `text_style_jp.py --dry-run` の指摘なし。U1 から U8 の受入条件を再実行して満たすことを確認。変更ファイルは最終仕様の表と一致 |

Windows 側の確認: Windows 側のセッションが、自身の作業ツリーをワークスペース 7017eb64 (48068431 を含む)、`framework/docsfw` 6752661 へ更新し、`make skills` を 1 回実行しました。終了コードは 0、最終行は `INFO: skills sync completed.` です。`select-delegation-agent` の `SKILL.md` が `.agents/skills/` と `.claude/skills/` の両方にあり、`name` の行を含みます。`fix-ci-warnings` に `ci-warning-remediation`、`review-japanese-doc` に `gemini-3.8-flash-medium` は含まれません。`git status --short` の出力はなく、射影の差分はありません。

CI の確認: ワークスペース 48068431 の CI 46737036861 は全ジョブ成功です。warnings-summary の注釈と `*-warns` の成果物はありません。
