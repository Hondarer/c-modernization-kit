<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 12:07:13 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TUGH5Ji1XgS4Kgsn6
稼働 OS: Linux (WSL)
上流文書: `oracle-linux-container` の `docs/prompts/current/261206-component-update-*.md`、`devbin-win` の `docs/prompts/current/261205-component-update-*.md` (別リポジトリ)
下流文書: `261226-toolchain-refresh-survey.md`、`261226-toolchain-refresh-discussion.md`、`261226-toolchain-refresh-lightadr.md`、`261226-toolchain-refresh-design.md`、`261226-toolchain-refresh-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261226 開発環境の部品の最新化 全体管理

## 案件の識別

検討 ID: 261226-toolchain-refresh

検討用 Markdown の版: 2

状態: 検討中 (回答待ち)

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- 🔁️ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 既存の調査と 2 つのリポジトリの定義の確認、公開版とサポート期限の調査 (`261226-toolchain-refresh-survey.md`)
    - ✅ 1.2. 論点の抽出と確認項目 ([Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) から [Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作)) の作成
    - ✅ 1.3. 版 1 の回答 (23 件) の受付と記録
    - ✅ 1.4. 回答検証、簡易 ADR (`261226-toolchain-refresh-lightadr.md`) への反映 (LADR-004 から LADR-012)、追加の確認項目 ([Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) と [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け)) の作成 (版 2)
    - ✅ 1.5. 既存の未コミットの変更の確認と、作業用のブランチへのコミット ([Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い))
    - 🔁️ 1.6. 版 2 の回答の受付と記録、回答検証 ← **CURRENT**
- ⏸️ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ⏸️ 2.1. 全論点の未解決事項・質問の解消確認
    - ⏸️ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
- ⏸️ 3. 最終仕様 (`261226-toolchain-refresh-design.md`) の作成と承認の受付 (第 2 ゲート)
    - ⏸️ 3.1. 公開版の再取得と、採用する版の確定
    - ⏸️ 3.2. 最終仕様の作成、受入条件と整合性の確認
    - ⏸️ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- ⏸️ 4. 承認された最終仕様に従った作業の実施 (段階の分け方は [Q-022](261226-toolchain-refresh-discussion.md#q-022-更新を進める段階) の回答で見直す)
    - ⏸️ 4.1. `oracle-linux-container` の更新 (Dockerfile、導入スクリプト、テストの期待値、CI、文書、ライセンス表記)
    - ⏸️ 4.2. `devbin-win` の更新 (`packages.psd1`、導入処理、テスト、文書、パッケージの取得、配布物の作成)
    - ⏸️ 4.3. `c-modernization-kit` の追随 (CI の版、docsfw、文書)
    - ⏸️ 4.4. 3 つの OS の評価用イメージの作成とテスト
    - ⏸️ 4.5. 検証機での導入の評価 (コンテナー イメージ、Windows の配布物)
    - ⏸️ 4.6. `c-modernization-kit` のビルド、テスト、文書の発行の確認
    - ⏸️ 4.7. 公開 (`:latest` のイメージ、`devbin-win` のリリース)
    - ⏸️ 4.8. 前回の調査の残課題 (`oracle-linux-container` の 261206 の BL-001 と BL-002) の結果の記録
    - ⏸️ 4.9. 受入条件への適合確認と、簡易 ADR の最終確認
    - ⏸️ 4.10. 残課題一覧 (`261226-toolchain-refresh-backlog.md`) の再構築と整理
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: 3 つの OS の開発用コンテナー イメージ、`devbin-win` の配布物、`c-modernization-kit` の版の指定

今回の対象範囲: [Q-002](261226-toolchain-refresh-discussion.md#q-002-対象に含める範囲) の回答で確定

書き込み可能な検討文書: この文書、`261226-toolchain-refresh-survey.md` (調査結果)、`261226-toolchain-refresh-discussion.md`、`261226-toolchain-refresh-lightadr.md`、`261226-toolchain-refresh-backlog.md` (必要時)

参照資料と版:

- [調査結果](261226-toolchain-refresh-survey.md) (2026-12-26 時点)
- `oracle-linux-container` コミット `0edfe89` と、ステージされた 261206 の調査の文書 6 件
- `devbin-win` コミット `fc258f6` と、未コミットの Go 1.27.5 への変更 4 ファイル
- `c-modernization-kit` コミット `3c920019`

前回の調査の残課題 (261206 の BL-001 と BL-002) は、この案件で扱う見込みです。元の文書は、[Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) の回答に従って作業用のブランチにコミットしました。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | ユーザーの依頼 (2 つの配布物を最新化し、`c-modernization-kit` が正しくビルドでき、機能することを確認する) |
| 範囲・境界 | 確認済み | [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い)、[Q-002](261226-toolchain-refresh-discussion.md#q-002-対象に含める範囲)、[Q-018](261226-toolchain-refresh-discussion.md#q-018-calcapp-の対象の-net)、[Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作) |
| 入力・根拠 | 未解決 | 公開版と期限は [調査結果](261226-toolchain-refresh-survey.md)、締め切りは [Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日) で確認済み。Pandoc の版は [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) |
| 整合性・依存関係 | 未解決 | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則)、[Q-005](261226-toolchain-refresh-discussion.md#q-005-コンテナーの固定していない-python-パッケージ) から [Q-017](261226-toolchain-refresh-discussion.md#q-017-ol8-の-doxygen-のビルドに使う-flex) は確認済み。Pandoc の版は [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) |
| 実現性・例外 | 未解決 | [Q-022](261226-toolchain-refresh-discussion.md#q-022-更新を進める段階) は確認済み。評価用のタグの後片付けは [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) |
| 受入条件・検証 | 確認済み | [Q-020](261226-toolchain-refresh-discussion.md#q-020-c-modernization-kit-の確認の範囲)、[Q-021](261226-toolchain-refresh-discussion.md#q-021-検証機での導入の評価の方法) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) | 2 つのリポジトリの未コミットの変更の扱い | 解決済み | なし | [LADR-004](261226-toolchain-refresh-lightadr.md#ladr-004-git-の操作と自律的な進行) |
| [Q-002](261226-toolchain-refresh-discussion.md#q-002-対象に含める範囲) | 対象に含める範囲 | 解決済み | なし | [LADR-005](261226-toolchain-refresh-lightadr.md#ladr-005-対象の範囲) |
| [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則) | 採用する版を選ぶ共通の規則 | 解決済み | なし | [LADR-006](261226-toolchain-refresh-lightadr.md#ladr-006-版を選ぶ規則と締め切り) |
| [Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日) | 採用する版を締め切る日 | 解決済み | なし | [LADR-006](261226-toolchain-refresh-lightadr.md#ladr-006-版を選ぶ規則と締め切り) |
| [Q-005](261226-toolchain-refresh-discussion.md#q-005-コンテナーの固定していない-python-パッケージ) | コンテナーの固定していない Python パッケージ | 解決済み | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則) | [LADR-007](261226-toolchain-refresh-lightadr.md#ladr-007-コンテナーの-python-パッケージの固定) |
| [Q-006](261226-toolchain-refresh-discussion.md#q-006-コンテナーの-nodejs-の系列) | コンテナーの Node.js の系列 | 解決済み | [Q-007](261226-toolchain-refresh-discussion.md#q-007-ol10-の-nodejs-の取得元) | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-007](261226-toolchain-refresh-discussion.md#q-007-ol10-の-nodejs-の取得元) | OL10 の Node.js の取得元 | 解決済み | [Q-006](261226-toolchain-refresh-discussion.md#q-006-コンテナーの-nodejs-の系列) | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-008](261226-toolchain-refresh-discussion.md#q-008-コンテナーの-java-の系列) | コンテナーの Java の系列 | 解決済み | なし | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-009](261226-toolchain-refresh-discussion.md#q-009-コンテナーの-python-の系列) | コンテナーの Python の系列 | 解決済み | なし | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-010](261226-toolchain-refresh-discussion.md#q-010-net-sdk-の系列) | .NET SDK の系列 | 解決済み | [Q-018](261226-toolchain-refresh-discussion.md#q-018-calcapp-の対象の-net) | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-011](261226-toolchain-refresh-discussion.md#q-011-powershell-の系列) | PowerShell の系列 | 解決済み | なし | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-012](261226-toolchain-refresh-discussion.md#q-012-windows-の-msvc-の系列) | Windows の MSVC の系列 | 解決済み | なし | [LADR-008](261226-toolchain-refresh-lightadr.md#ladr-008-言語の実行環境と開発ツールの系列) |
| [Q-013](261226-toolchain-refresh-discussion.md#q-013-mermaid-cli-の系列) | Mermaid CLI の系列 | 解決済み | なし | [LADR-009](261226-toolchain-refresh-lightadr.md#ladr-009-文書と検査のツールの系列) |
| [Q-014](261226-toolchain-refresh-discussion.md#q-014-textlint-の系列) | textlint の系列 | 解決済み | なし | [LADR-009](261226-toolchain-refresh-lightadr.md#ladr-009-文書と検査のツールの系列) |
| [Q-015](261226-toolchain-refresh-discussion.md#q-015-editorconfig-checker-の系列) | editorconfig-checker の系列 | 解決済み | なし | [LADR-009](261226-toolchain-refresh-lightadr.md#ladr-009-文書と検査のツールの系列) |
| [Q-016](261226-toolchain-refresh-discussion.md#q-016-nuget-の系列) | NuGet の系列 | 解決済み | なし | [LADR-009](261226-toolchain-refresh-lightadr.md#ladr-009-文書と検査のツールの系列) |
| [Q-017](261226-toolchain-refresh-discussion.md#q-017-ol8-の-doxygen-のビルドに使う-flex) | OL8 の Doxygen のビルドに使う flex | 解決済み | なし | [LADR-009](261226-toolchain-refresh-lightadr.md#ladr-009-文書と検査のツールの系列) |
| [Q-018](261226-toolchain-refresh-discussion.md#q-018-calcapp-の対象の-net) | CalcApp の対象の .NET | 解決済み | [Q-010](261226-toolchain-refresh-discussion.md#q-010-net-sdk-の系列) | [LADR-010](261226-toolchain-refresh-lightadr.md#ladr-010-calcapp-の対象の-net) |
| [Q-019](261226-toolchain-refresh-discussion.md#q-019-評価用のコンテナー-イメージの作り方) | 評価用のコンテナー イメージの作り方 | 解決済み | [Q-020](261226-toolchain-refresh-discussion.md#q-020-c-modernization-kit-の確認の範囲) | [LADR-011](261226-toolchain-refresh-lightadr.md#ladr-011-評価用イメージと更新の段階) |
| [Q-020](261226-toolchain-refresh-discussion.md#q-020-c-modernization-kit-の確認の範囲) | c-modernization-kit の確認の範囲 | 解決済み | なし | [LADR-012](261226-toolchain-refresh-lightadr.md#ladr-012-確認の範囲と検証機の使い方) |
| [Q-021](261226-toolchain-refresh-discussion.md#q-021-検証機での導入の評価の方法) | 検証機での導入の評価の方法 | 解決済み | なし | [LADR-012](261226-toolchain-refresh-lightadr.md#ladr-012-確認の範囲と検証機の使い方) |
| [Q-022](261226-toolchain-refresh-discussion.md#q-022-更新を進める段階) | 更新を進める段階 | 解決済み | [Q-019](261226-toolchain-refresh-discussion.md#q-019-評価用のコンテナー-イメージの作り方) | [LADR-011](261226-toolchain-refresh-lightadr.md#ladr-011-評価用イメージと更新の段階) |
| [Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作) | 2 つのリポジトリでの Git の操作 | 解決済み | [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) | [LADR-004](261226-toolchain-refresh-lightadr.md#ladr-004-git-の操作と自律的な進行) |
| [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) | Pandoc の版 | 未回答 | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則)、[Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日) | 未反映 |
| [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) | 評価用のタグの後片付け | 未回答 | [Q-019](261226-toolchain-refresh-discussion.md#q-019-評価用のコンテナー-イメージの作り方) | 未反映 |

## 対象成果物と合意版

最終仕様の設計書: `261226-toolchain-refresh-design.md` (未作成)

検討用 Markdown の合意版 (第 1 ゲート): 未確定

最終仕様の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-26 11:46 | 案件の開始 | ユーザーの依頼を受け、既存の調査、公開版、サポート期限、利用側の指定を調べた。調査結果、全体管理文書、検討用 Markdown (版 1、質問 23 件)、簡易 ADR を作成した |
| 2026-12-26 12:01 | 版 1 の回答の受領 | [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) から [Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作) の全件に回答。推奨と違う選択は Q-001 (B)、Q-002 (C)、Q-013 (B)、Q-023 (B) |
| 2026-12-26 12:06 | 既存の変更のコミット | 変更の内容を確かめ、両方のリポジトリの作業用のブランチ `feature/toolchain-refresh` にコミットしてプッシュした。`oracle-linux-container` は 9321d68 (前回の調査の文書 6 件)、`devbin-win` は 4e88235 (Go 1.27.5) と fde9367 (前回の調査の文書 5 件) |
| 2026-12-26 12:06 | 検証機の操作の確認 | Windows 側のセッションで `hyperv-tweezers-mcp` が使え、4 台の一覧、画面、入力、電源、チェックポイントの操作が許可されていることを確かめた (読み取りだけ)。ゲストの中でのコマンドの実行は、これまでの接続で行う。cmk-lab3 は最後のチェックポイントの後にも変更があるため、評価の前に新しいチェックポイントを作る |
| 2026-12-26 12:07 | 版 2 の作成 | 回答を検証し、簡易 ADR に反映した。残る 2 点を [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) と [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) として追加した |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
