# 出典と独自ルールの区別

このスキルは AWS の AI-DLC を参考に、AI とユーザーの対話を通じて作業前に合意を行うための運用を汎用化した独自スキルです。AWS 公式の配布物ではありません。v1 の特定タグやコミットとの対応は未確認であり、v1 への準拠は保証しません。次の表に示す main ブランチや公開記事は、今後更新される可能性があります。

## 参考にした公開資料

| 出典 | 参考にした内容 | 確認の範囲 |
| --- | --- | --- |
| [AI-Driven Development Life Cycle: Reimagining Software Engineering](https://aws.amazon.com/blogs/devops/ai-driven-development-life-cycle/) (AWS) | AI-DLC の方法論と、AI による作業および人間による判断の組み合わせ | 公開記事を参照。個々の独自ルールの出典とはしない |
| [Building with AI-DLC using Amazon Q Developer](https://aws.amazon.com/blogs/devops/building-with-ai-dlc-using-amazon-q-developer/) (AWS) | 明確化の質問、承認、監査記録。質問ファイルへの回答と回答の矛盾・曖昧さの確認 | 公開記事と検索取得部分を参照 |
| [awslabs/aidlc-workflows](https://github.com/awslabs/aidlc-workflows) (AWS Labs) | AI-DLC ワークフローの公開実装の所在 | 公開リポジトリ情報を参照。v1 のタグ・コミットを固定した検証は未実施 |
| [Session Continuity Templates](https://github.com/awslabs/aidlc-workflows/blob/main/aidlc-rules/aws-aidlc-rule-details/common/session-continuity.md) (AWS Labs、旧構成パス) | 質問を Markdown に配置する運用、Answer タグ、再開時に関連資料を読み込む手順 | 検索サービスが取得した公開本文を参照。現行 main で同じパスが存在するとは保証しない |
| [aws-samples/sample-ai-modernization-flow](https://github.com/aws-samples/sample-ai-modernization-flow) (AWS Samples) | `ja/harness/templates/session-context.md.template` の Status Icons にある、✅ 完了、🔁️ 進行中、⏸️ 未着手、🚫 ブロック中、⚠️ 要注意の絵文字による進捗表示と、現在の作業を示す `← **CURRENT**` の印 | main ブランチのコミット `b0d8b088` (2026-10-02) を参照。各状態を設定する時点、項目への併記事項、親項目の状態の判定は本スキルの独自設計 |
| [adr/madr](https://github.com/adr/madr) (MADR: Markdown Architectural Decision Records) | 設計判断の記録を Markdown で記載する方式と、`template/adr-template.md` の節構成 (Context and Problem Statement、Considered Options、Decision Outcome など) | develop ブランチの README、`template/adr-template.md`、`template/adr-template-minimal.md`、CHANGELOG (最新のリリース記載は 4.0.0、2024-09-17) を 2026-11-19 に参照。簡易 ADR は Context and Problem Statement と Decision Outcome に相当する節だけを参考にし、必須節の Considered Options は採用していないため、MADR には準拠しない。1 つのファイルに複数の決定をまとめる構成、決定の書き換え、経緯の表は本スキルの独自設計 |

引用文や公式ルールの転載は行わず、参考にした考え方を独自の手順として記述しました。リンク先の内容を、このスキルの規則へ自動的に取り込まないでください。

## 本スキルの独自設計

次の領域は本スキルの独自設計であり、対応する外部出典はありません。架空の外部 URL を関連付けないでください。各規則の詳細は [SKILL.md](../SKILL.md) の該当節を正本とします。

- 汎用スキル方針、5 文書への役割分離、およびユーザー指示を要求として全体最適の観点から分析する原則 (`SKILL.md` 「基本原則」)
- 進行段階に応じた厳格な書き込み境界と、案件文書に対する節目整形の扱い (`SKILL.md` 「書き込みの境界」「出力品質と文書管理」)
- `yymmdd-` 形式のファイル命名、H1 タイトル基準、および別環境・別 OS 引き継ぎやスキル探索誘導を含む HTML メタ情報 (`SKILL.md` 「生成物の命名・タイトル・メタ情報」)
- 対話セッションでの 4 項目報告 (`📝`・`🙋`/`☕`・`🔛`・`🔜`)、フラグメント回避、および通常対話復帰時の報告終了 (`SKILL.md` 「対話セッションでの報告と案内」)
- `discussion.md` 省略例外、保存漏れ検出、および文書と実態を照合する再開手順 (`SKILL.md` 「検討の開始と再開」)
- `overview.md` への管理節分離、`discussion.md` の更新許可範囲、および経緯の実時刻記録 (`SKILL.md` 「全体管理文書 (overview.md)」)
- 作業 WBS の 5 状態絵文字定義、通常待機と想定外中断の区別、小項目ごとの都度更新、複数ターン管理、並行作業 (`SKILL.md` 「作業 WBS の進捗表示」)
- 6 観点による多角的確認、1 問 1 判断の質問形式、Mermaid キャプション記法、モバイル セッション対話質問 (`SKILL.md` 「多角的な確認」「質問と回答の形式」「対話セッションでの個別質問」)
- 回答追記書式、回答確認後の編集不能な選択肢記法 (`✅`/`➖`)、補足照合、一括委任禁止、選択肢 X による再生成、版番号規則 (`SKILL.md` 「回答の検証と追加質問」)
- 三段階のゲート (第 1 ゲート自動通過、第 2・第 3 ゲート承認)、自己完結の最終仕様、永続的知見の正本反映、第 3 ゲート終了処理 (`SKILL.md` 「三段階のゲートと進行順序」)
- 1 ファイル集約型の簡易 ADR (正式 ADR 非扱い・決定の上書き更新と経緯表) (`SKILL.md` 「決定事項の記録 (lightadr.md)」)
- 2 段階記録の残課題一覧と、過去 `backlog.md` の保持・4 段階随時更新・未対処項目の転記 (`SKILL.md` 「残課題の記録 (backlog.md)」)
- 見出し階層、文体、日時・日付書式の統一とローカル時刻注記 (`SKILL.md` 「出力品質と文書管理」)

## 出典を扱う際の規則

AWS の原則、公開実装に見られる方式、本スキルの独自ルールを混同しないでください。  
将来 v1 への準拠を求められた場合は、対象のタグまたはコミットを特定して差分を確認します。  
確認できない事項を公式仕様として説明しないでください。
