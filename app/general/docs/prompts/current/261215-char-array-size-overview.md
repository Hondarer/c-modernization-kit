<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-15 21:11:30 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261214-char-array-size-backlog.md` (BL-001)
下流文書: `261215-char-array-size-discussion.md`、`261215-char-array-size-lightadr.md`、`261215-char-array-size-design.md`、`261215-char-array-size-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261215 char 配列の容量と終端 NUL 全体管理

## 案件の識別

検討 ID: 261215-char-array-size

検討用 Markdown の版: 2

状態: 検討中

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- 🔁️ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (第一者管理の C/C++ の大きさを表す定数の全件調査と分類。Fable に委譲。結果は `261215-char-array-size-inventory.md`)
    - ✅ 1.2. 理想の規則の全体案と確認項目 (Q-001 から Q-017、追加の Q-018 と Q-019) の作成
    - 🔁️ 1.3. ユーザー回答の受付と記録 (Q-001 から Q-019) ← **CURRENT**
    - ⏸️ 1.4. 回答検証、簡易 ADR (`lightadr.md`) 反映、WBS 見直し
- ⏸️ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ⏸️ 2.1. 全論点の未解決事項・質問の解消確認
    - ⏸️ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
- ⏸️ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ⏸️ 3.1. 最終仕様 (`261215-char-array-size-design.md`) の作成
    - ⏸️ 3.2. 受入条件と整合性の確認
    - ⏸️ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- ⏸️ 4. 承認された最終仕様に従った作業の実施 (項目は最終仕様の作成時に具体化する。cplat scanf 案件の各 app の移行と同じファイルに触れるため、その完了後に着手する)
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: 未確定 (候補は、C/C++ の共通規範の R5 と R6、第一者管理の C/C++ の大きさを表す定数とその使用箇所、生成器のひな形)

今回の対象範囲: 第三者ソース (cjson、lua、openssl、sqlite、zlib) を除く、リポジトリ全体の第一者管理のコード (起点の残課題一覧でユーザーが指定)

書き込み可能な検討文書: この文書、検討用 Markdown (`discussion.md`)、簡易 ADR (`lightadr.md`)、残課題一覧 (`backlog.md`、必要時・対策元過去分を含む)

参照資料と版:

- 起点の残課題一覧 `261214-char-array-size-backlog.md` の BL-001 (2026-12-14 版)
- [コーディング規範](../../coding-guideline.md) の R5、R6 (2026-12-15 時点)
- 関連案件: cplat の空白区切り行解析 (`../../../../cplat/docs/prompts/current/261215-cplat-scan-fields-overview.md`)。起点の BL-001 (配列容量と読み取り幅の二重管理) が関係します

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 未解決 | 未確認 |
| 範囲・境界 | 未解決 | 起点の残課題一覧で第一者管理のコード全体と指定済み。細部は未確認 |
| 入力・根拠 | 未解決 | 全件調査を完了 (`261215-char-array-size-inventory.md`)。回答待ち |
| 整合性・依存関係 | 未解決 | 未確認 |
| 実現性・例外 | 未解決 | 未確認 |
| 受入条件・検証 | 未解決 | 起点の残課題一覧に受け入れ条件案あり (未合意) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 理想の規則の全体案 | 未回答 | なし | 未反映 |
| [Q-002](261215-char-array-size-discussion.md#q-002-容量を表す定数の末尾の語) | 容量を表す定数の末尾の語 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-003](261215-char-array-size-discussion.md#q-003-長さを表す語の綴り) | 長さを表す語の綴り | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-004](261215-char-array-size-discussion.md#q-004-長さの上限を表す定数の語順) | 長さの上限を表す定数の語順 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-005](261215-char-array-size-discussion.md#q-005-os-の定数をまねた公開名の扱い) | OS の定数をまねた公開名の扱い | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-006](261215-char-array-size-discussion.md#q-006-ワイド文字の配列の容量の表し方) | ワイド文字の配列の容量の表し方 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-007](261215-char-array-size-discussion.md#q-007-長さの単位とコード-ポイントの数) | 長さの単位とコード ポイントの数 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-008](261215-char-array-size-discussion.md#q-008-終端を置かない文字領域の扱い) | 終端を置かない文字領域の扱い | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-009](261215-char-array-size-discussion.md#q-009-文字列以外の定数への語の適用) | 文字列以外の定数への語の適用 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-010](261215-char-array-size-discussion.md#q-010-条件式フィルターの行幅の扱い) | 条件式フィルターの行幅の扱い | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-011](261215-char-array-size-discussion.md#q-011-移行での定数の値の扱い) | 移行での定数の値の扱い | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-012](261215-char-array-size-discussion.md#q-012-旧名の扱いと移行の進め方) | 旧名の扱いと移行の進め方 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-013](261215-char-array-size-discussion.md#q-013-規則を適用する範囲) | 規則を適用する範囲 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-014](261215-char-array-size-discussion.md#q-014-規範への記載場所) | 規範への記載場所 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-015](261215-char-array-size-discussion.md#q-015-os-の定数に-1-を足す宣言) | OS の定数に 1 を足す宣言 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-016](261215-char-array-size-discussion.md#q-016-機械検査の追加) | 機械検査の追加 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-017](261215-char-array-size-discussion.md#q-017-移行の受入条件) | 移行の受入条件 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-018](261215-char-array-size-discussion.md#q-018-容量を引数に渡すときの書き方) | 容量を引数に渡すときの書き方 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 未反映 |
| [Q-019](261215-char-array-size-discussion.md#q-019-大きさを表す引数の名前) | 大きさを表す引数の名前 | 未回答 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案)、[Q-009](261215-char-array-size-discussion.md#q-009-文字列以外の定数への語の適用) | 未反映 |

## 対象成果物と合意版

最終仕様の設計書: `261215-char-array-size-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 未確定

最終仕様の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-15 20:45 | 案件の開始 | ユーザーの指示 (「進めて。」) により、起点の残課題一覧の BL-001 から開始しました。全体管理文書と検討用 Markdown を作成し、全件調査と理想の規則の全体案の作成を Fable に委譲しました |
| 2026-12-15 21:03 | 質問の提示 | 全件調査 (定義 507 件) を調査記録にまとめ、検討用 Markdown に理想の規則の全体案 (Q-001) と個別の判断 (Q-002 から Q-017) を追記しました |
| 2026-12-15 21:11 | 質問の追加 | ユーザーの指示 (「追記して。また、話を聞いたところ、関数の引数名も必要なら規範化すべきと思ったがどうか」) により、Q-018 (容量を引数に渡すときの書き方) と Q-019 (大きさを表す引数の名前) を追記しました |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
