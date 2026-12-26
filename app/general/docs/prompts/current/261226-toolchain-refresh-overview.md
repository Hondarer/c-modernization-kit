<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 18:50:22 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53UCcynRuFpvpHwADCx
稼働 OS: Linux (WSL)
上流文書: `oracle-linux-container` の `docs/prompts/current/261206-component-update-*.md`、`devbin-win` の `docs/prompts/current/261205-component-update-*.md` (別リポジトリ)
下流文書: `261226-toolchain-refresh-survey.md`、`261226-toolchain-refresh-discussion.md`、`261226-toolchain-refresh-lightadr.md`、`261226-toolchain-refresh-design.md`、`261226-toolchain-refresh-backlog.md` (削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261226 開発環境の部品の最新化 全体管理

## 案件の識別

検討 ID: 261226-toolchain-refresh

検討用 Markdown の版: 9

状態: 実施中 (最終仕様は承認済み)

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 既存の調査と 2 つのリポジトリの定義の確認、公開版とサポート期限の調査 (`261226-toolchain-refresh-survey.md`)
    - ✅ 1.2. 論点の抽出と確認項目 ([Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) から [Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作)) の作成
    - ✅ 1.3. 版 1 の回答 (23 件) の受付と記録
    - ✅ 1.4. 回答検証、簡易 ADR (`261226-toolchain-refresh-lightadr.md`) への反映 (LADR-004 から LADR-012)、追加の確認項目 ([Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) と [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け)) の作成 (版 2)
    - ✅ 1.5. 既存の未コミットの変更の確認と、作業用のブランチへのコミット ([Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い))
    - ✅ 1.6. 版 2 の回答 (2 件) の受付と記録、回答検証 (版 3)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ✅ 2.1. 全論点の未解決事項・質問の解消確認
    - ✅ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
- ✅ 3. 最終仕様 (`261226-toolchain-refresh-design.md`) の作成と承認の受付 (第 2 ゲート)
    - ✅ 3.1. 公開版の再取得と、採用する版の確定
    - ✅ 3.2. 最終仕様の作成、受入条件と整合性の確認
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- 🔁️ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. 段階 1: `oracle-linux-container` の更新 (系列の中の更新、Python パッケージの固定、評価の間だけの公開先の変更)
    - ✅ 4.2. 段階 1: `devbin-win` の更新 (`packages.psd1`、テスト、文書、パッケージの取得)
    - ✅ 4.3. 段階 1: `c-modernization-kit` と `framework/docsfw` の追随 (CI の版、Doxygen 1.17.0、Material for MkDocs 9.8.3)
    - 🔁️ 4.4. 段階 1: 評価用イメージの作成、CI の全体、文書の比較 ← **CURRENT**
    - 🔁️ 4.5. 段階 2: `oracle-linux-container` の更新 (Node.js 26、OL10 の取得元、OL9 の Python 3.14、文書と検査のツール)
    - ✅ 4.6. 段階 2: `devbin-win` の更新 (Mermaid CLI、textlint、editorconfig-checker、NuGet) と配布物の作成
    - ✅ 4.7. 段階 2: `framework/docsfw` の図の新しい見た目、`CalcApp` の `net10.0`
    - 🔁️ 4.8. 段階 2: 評価用イメージの作成、CI の全体、文書の比較
    - 🔁️ 4.9. 検証機での導入の評価 (新規、入れ直し、コンテナー) と、評価の前の状態への復元
    - ⏸️ 4.10. 正本ドキュメントへの知見の反映
    - ⏸️ 4.11. 公開 (一時的な変更の復元、`main` への取り込み、タグ、`devbin-win` のリリース) と、`main` の CI の確認
    - ⏸️ 4.12. 評価用のタグの消し方と、PC の入れ直しの手順の案内
    - ⏸️ 4.13. 前回の調査の残課題 (`oracle-linux-container` の 261206 の BL-001 と BL-002) の結果の記録
    - ⏸️ 4.14. 受入条件への適合確認と、簡易 ADR の最終確認
    - ⏸️ 4.15. 残課題一覧 (`261226-toolchain-refresh-backlog.md`) の再構築と整理
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: 3 つの OS の開発用コンテナー イメージ、`devbin-win` の配布物、`c-modernization-kit` の版の指定

今回の対象範囲: 2 つのリポジトリと、`c-modernization-kit` の追随が必要な箇所 ([Q-002](261226-toolchain-refresh-discussion.md#q-002-対象に含める範囲))。PC の入れ直しは案内だけ行う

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
| 入力・根拠 | 確認済み | 公開版と期限は [調査結果](261226-toolchain-refresh-survey.md)、締め切りは [Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日)、[Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) |
| 整合性・依存関係 | 確認済み | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則)、[Q-005](261226-toolchain-refresh-discussion.md#q-005-コンテナーの固定していない-python-パッケージ) から [Q-017](261226-toolchain-refresh-discussion.md#q-017-ol8-の-doxygen-のビルドに使う-flex)、[Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) |
| 実現性・例外 | 確認済み | [Q-022](261226-toolchain-refresh-discussion.md#q-022-更新を進める段階)、[Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) |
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
| [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) | Pandoc の版 | 解決済み | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則)、[Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日) | [LADR-006](261226-toolchain-refresh-lightadr.md#ladr-006-版を選ぶ規則と締め切り) |
| [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) | 評価用のタグの後片付け | 解決済み | [Q-019](261226-toolchain-refresh-discussion.md#q-019-評価用のコンテナー-イメージの作り方) | [LADR-011](261226-toolchain-refresh-lightadr.md#ladr-011-評価用イメージと更新の段階) |
| [Q-026](261226-toolchain-refresh-discussion.md#q-026-plantuml-の脆弱性への対応) | PlantUML の脆弱性への対応 | 解決済み | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則) | [LADR-006](261226-toolchain-refresh-lightadr.md#ladr-006-版を選ぶ規則と締め切り) |
| [Q-027](261226-toolchain-refresh-discussion.md#q-027-mingw-の-gcc-libs-の版) | MinGW の gcc-libs の版 | 解決済み | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則) | [LADR-006](261226-toolchain-refresh-lightadr.md#ladr-006-版を選ぶ規則と締め切り) |
| [Q-028](261226-toolchain-refresh-discussion.md#q-028-mingw-の-dll-が必要とする-libwinpthread-の追加) | MinGW の DLL が必要とする libwinpthread の追加 | 解決済み | [Q-027](261226-toolchain-refresh-discussion.md#q-027-mingw-の-gcc-libs-の版) | [LADR-006](261226-toolchain-refresh-lightadr.md#ladr-006-版を選ぶ規則と締め切り) |
| [Q-029](261226-toolchain-refresh-discussion.md#q-029-devbin-win-の更新の処理の修正) | devbin-win の更新の処理の修正 | 解決済み | [Q-027](261226-toolchain-refresh-discussion.md#q-027-mingw-の-gcc-libs-の版) | [LADR-012](261226-toolchain-refresh-lightadr.md#ladr-012-確認の範囲と検証機の使い方) |
| [Q-030](261226-toolchain-refresh-discussion.md#q-030-暗い画面で読めなくなる-4-種類の図の配色) | 暗い画面で読めなくなる 4 種類の図の配色 | 解決済み | [Q-013](261226-toolchain-refresh-discussion.md#q-013-mermaid-cli-の系列) | [LADR-009](261226-toolchain-refresh-lightadr.md#ladr-009-文書と検査のツールの系列) |

## 対象成果物と合意版

最終仕様の設計書: [`261226-toolchain-refresh-design.md`](261226-toolchain-refresh-design.md)

検討用 Markdown の合意版 (第 1 ゲート): 版 3

最終仕様の合意版 (第 2 ゲート): `c-modernization-kit` のコミット `2e8735c4` の `261226-toolchain-refresh-design.md`

更新予定の成果物: 最終仕様の「変更の内容」のとおり

受入条件: 最終仕様の「受入条件」の 13 項目

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-26 11:46 | 案件の開始 | ユーザーの依頼を受け、既存の調査、公開版、サポート期限、利用側の指定を調べた。調査結果、全体管理文書、検討用 Markdown (版 1、質問 23 件)、簡易 ADR を作成した |
| 2026-12-26 12:01 | 版 1 の回答の受領 | [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) から [Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作) の全件に回答。推奨と違う選択は Q-001 (B)、Q-002 (C)、Q-013 (B)、Q-023 (B) |
| 2026-12-26 12:06 | 既存の変更のコミット | 変更の内容を確かめ、両方のリポジトリの作業用のブランチ `feature/toolchain-refresh` にコミットしてプッシュした。`oracle-linux-container` は 9321d68 (前回の調査の文書 6 件)、`devbin-win` は 4e88235 (Go 1.27.5) と fde9367 (前回の調査の文書 5 件) |
| 2026-12-26 12:06 | 検証機の操作の確認 | Windows 側のセッションで `hyperv-tweezers-mcp` が使え、4 台の一覧、画面、入力、電源、チェックポイントの操作が許可されていることを確かめた (読み取りだけ)。ゲストの中でのコマンドの実行は、これまでの接続で行う。cmk-lab3 は最後のチェックポイントの後にも変更があるため、評価の前に新しいチェックポイントを作る |
| 2026-12-26 12:07 | 版 2 の作成 | 回答を検証し、簡易 ADR に反映した。残る 2 点を [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) と [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) として追加した |
| 2026-12-26 12:12 | 版 2 の回答の受領 | [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) は A (7 日を待たずに取り込む)、[Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) は C (補足により、評価の間だけ公開先を変え、タグはユーザーが消す) |
| 2026-12-26 12:16 | 第 1 ゲートの通過 | 全 25 件が解決済みで、6 観点に未解決がないことと、簡易 ADR の決定が回答と一致することを確かめた。合意版は版 3 |
| 2026-12-26 12:16 | 最終仕様の作成 | 採用する版を 2026-12-26 で締め切り、`261226-toolchain-refresh-design.md` を作成した。検証機 4 台が外部につながること、図のキャッシュが版の変更では作り直されないことを確かめ、仕様に反映した |
| 2026-12-26 13:27 | 着手の保留 | ユーザーが PC を再起動するため、着手を保留する (対話)。最終仕様は、まだ承認されていない。再開する時は、改めて承認を受ける。日をまたいだ場合は、版の締め切りをそのままにするかどうかも確かめる |
| 2026-12-26 16:37 | 第 2 ゲートの通過 | ユーザーが最終仕様を承認した (対話)。検証機 4 台の継続利用も合わせて承認された。同じ日の再開のため、版の締め切りは変えない |
| 2026-12-26 16:37 | 作業の分担と開始 | ユーザーの指示により、作業を並列に進める。ユーザーが用意した担当のセッションに、4.1 (`oracle-linux-container`)、4.2 (`devbin-win`)、検証機の評価の前のチェックポイントの作成 (`c-mod-sub-win`) を依頼した。段階 2 の変更は段階 1 の評価の間に別のコミットで準備し、合否の判定は段階の順に行う |
| 2026-12-26 16:38 | 作業ツリーの分離 | `framework/doxyfw` に別の案件の未コミットの文書があるため、この案件の変更は、専用の作業ツリー `/home/user/cmk-toolchain-refresh` で行う。案件の記録は、これまでどおり `main` の作業ツリーで更新する |
| 2026-12-26 16:48 | 検証機のチェックポイントの作成 | `c-mod-sub-win` が、4 台を通常のシャットダウンで停止し、16:38 に `05-before-toolchain-refresh` を作成した。評価の開始まで停止したままにする |
| 2026-12-26 16:48 | 仕様の一部の確認 | 作業中に、仕様どおりに進められない点が 2 件見つかった ([Q-026](261226-toolchain-refresh-discussion.md#q-026-plantuml-の脆弱性への対応)、[Q-027](261226-toolchain-refresh-discussion.md#q-027-mingw-の-gcc-libs-の版))。関係しない作業は続ける |
| 2026-12-26 16:51 | 仕様の一部の変更 | ユーザーの回答により、PlantUML は仕様どおり 1.2026.10 とし、gcc-libs は分かれた 5 つのパッケージの 16.2.0-7 とする。最終仕様を直し、各担当に伝えた |
| 2026-12-26 16:56 | `c-modernization-kit` の一部の変更 | CI のツールの版と `CalcApp` の `net10.0` への変更を、作業用のブランチにコミットした。`app/calc.net` のテストは 23 件すべて合格 |
| 2026-12-26 16:56 | `devbin-win` の段階 1 と段階 2 のプッシュ | 段階 1 は b7576de (テスト 465 件合格、gcc-libs を除く)、段階 2 は 2d24ab9 (466 件合格)。gcc-libs の分割で判断が必要な 2 点を [Q-028](261226-toolchain-refresh-discussion.md#q-028-mingw-の-dll-が必要とする-libwinpthread-の追加) と [Q-029](261226-toolchain-refresh-discussion.md#q-029-devbin-win-の更新の処理の修正) に記録した |
| 2026-12-26 17:00 | 仕様の一部の変更 | ユーザーの回答により、`libwinpthread` を加え、`devbin-win` の更新はアンインストールしてからの入れ直しとする。最終仕様を直し、各担当に伝えた |
| 2026-12-26 17:11 | `devbin-win` の更新の完了 | gcc-libs の分割と `libwinpthread` (14.0.0.r777.g38da246f8-2) の追加を 9899aa7 で終え、評価用の配布物 `devbin-win-261226.zip` を作成した。テストは 467 件すべて合格。実機での導入は 4.9 で確かめる |
| 2026-12-26 17:21 | 検証機での評価の開始 | `devbin-win` の評価はコンテナー イメージに依存しないため、cmk-lab3 (入れ直し) と cmk-lab4 (新規導入) を先に始める。チェックポイントの適用と起動を `c-mod-sub-win` に依頼した。手順とスクリプトは `/home/user/cmk-lab/toolchain-refresh` に置いた |
| 2026-12-26 17:25 | `docsfw` の段階 1 の完了 | `docsfw` の 7644d69 と、親リポジトリの 64511177 を、ブランチ `feature/toolchain-refresh` にプッシュした。検証機は 2 台とも起動し、導入の評価を始めた |
| 2026-12-26 17:30 | cmk-lab3 の評価のやり直し | 1 回目は、古い版の完全アンインストールが「アクセスが拒否されました」で失敗した。検証機の構築時に管理者権限で導入したため、ファイルの所有者が管理者になっていたことが原因で、`devbin-win` の不具合ではない。評価の前のチェックポイントに戻し、所有者を通常の利用者に直して (16,300 件)、始めからやり直した |
| 2026-12-26 17:35 | Mermaid 12 への対応と Q-030 の追加 | `docsfw` の図の新しい見た目の実装が終わり、画像で確かめた。暗い画面で 4 種類の図が読めなくなるため、扱いを Q-030 で確認する |
| 2026-12-26 17:46 | 段階 1 の CI の開始 | 段階 1 の評価用イメージ (`sha-ff5dae9`、実行 51917976567) が 3 つの OS ともできた。`:latest` は変わっていない。c-modernization-kit の 9388884a (`docsfw` は 7644d69) で、下書きのプル リクエスト #62 を作り、CI の全体を起動した (実行 51923757731)。段階 2 のイメージは `oracle-linux-container` の 2eb9486 で作成中 (実行 51923646229) |
| 2026-12-26 17:50 | Q-030 の回答 | B (変えない。Mermaid の側の対処に任せる)。暗い画面の 4 種類の図を、受入条件の 8 番の例外とし、残課題の BL-006 に記録した。`docsfw` の段階 2 は a11d00e のままで確定した |
| 2026-12-26 18:02 | 文書の比較の準備 | 比較ツールと基準のデータを `/home/user/cmk-toolchain-refresh-doccompare` に用意した。基準は、更新前の `main` の CI (実行 51875417597) の成果物。基準どうしの比較は違い 0 件、変更を加えた 41 項目はすべて期待どおりに判定した |
| 2026-12-26 18:02 | cmk-lab4 の途中の結果 | 既定の部品 62 件の導入と確認、静的発行は合格。動的発行は不合格。`devbin-win` に入る `pymdown-extensions` 14.0.1 と `watchdog` 7.1.1 が、`docsfw` の採用条件を超えていたことが原因。`docsfw` の条件を新しい版に合わせる作業を始めた (4.7 を再開) |
| 2026-12-26 18:03 | 公開の準備の確認 | `v20261226.0.0` は、今回の変更を含まない内容で、すでに公開されていた。今回のタグは、公開する日の日付とし、同じ日のタグがある場合は `v<日付>.1.0` とする (既存の規則と同じ)。`devbin-win` の zip は、大きさと再配布の条件のため、これまでと同じくリリースに添付しない。PC の入れ直しには、評価した zip をそのまま使う。`devbin-win` の前の配布物も、`docsfw` の動的発行の採用条件を超えていた |
| 2026-12-26 18:25 | 動的発行の部品の追随 | `docsfw` 7837173 で、採用条件を `pymdown-extensions` 14.0.1 以上 15 未満、`watchdog` 6.0.0 以上 8 未満に改め、`feature/toolchain-refresh-stage2` を 965e12d に進めた。`docsfw` のスクリプトのテスト 11 グループは、担当の報告ですべて合格。`cmk-lab4` で動的発行をやり直し、`venv` を作らずに成功した。発行結果の比較では、HTML 1,744 ファイルのうち違いは 10 ファイル。見た目が悪くなるのは、`docsfw` の見本にある Grid table の区切り行だけで、更新前から表として表示されていないため、残課題 BL-008 とした |
| 2026-12-26 18:39 | cmk-lab3 の入れ直しの合格 | 古い版の記録、個別の取り外し、完全アンインストール、全部品の導入 (約 57 分)、導入後の確認、DLL と版の記録が、すべて終了コード 0 で終わった。続けて 18:40 にビルドと発行の評価を始めた |
| 2026-12-26 18:50 | 段階 2 の CI の開始 | 段階 2 の評価用イメージ (`sha-2eb9486`、実行 51923646229) が 3 つの OS ともできた。WSL 用のファイルは OL8 が 1896 MiB、OL9 が 1982 MiB、OL10 が 1969 MiB で、上限の 2048 MiB を下回る。c-modernization-kit の 11ac7815 (`docsfw` は 7837173) で、下書きのプル リクエスト #63 を作り、CI の全体を起動した (実行 51930482614)。段階 1 の CI と並行して実行する。cmk-lab1 と cmk-lab2 のチェックポイントの適用と起動を `c-mod-sub-win` に依頼した |

## 反映と検証の記録

### devbin-win

Table: devbin-win の結果

| 項目 | 結果 |
| --- | --- |
| コミット | 段階 1 は b7576de、段階 2 は 2d24ab9、gcc-libs の分割は 9899aa7、文書は fcdc0f5 (ブランチ `feature/toolchain-refresh`) |
| テスト | 467 件すべて合格 (全 19 ファイルを並列に実行) |
| 部品の件数 | 69 件 |
| 評価用の配布物 | `devbin-win-261226.zip` (5,212,884,067 バイト、SHA-256 `1194fdd37fef104143e2d61dc2f648219b1e72aa89a0abf167c1de050b42deba`) |
| MinGW の DLL | `PATH` を System32 だけにした状態で、5 つとも、導入した DLL と Windows の DLL だけで読み込めた |

配布元の SHA-256 と照合できなかった配布物は、次のとおり署名で確かめました。npm と pip のパッケージは、各ツールの取得の処理に任せ、個別には照合していません。

Table: 公開値と照合できなかった配布物

| 配布物 | 署名 | 取得したファイルの SHA-256 |
| --- | --- | --- |
| Kiro CLI 3.13.0 | 有効 (Amazon Web Services, Inc.) | `9ec186de126f9fca469835fc01079e0b3e361c5ae12ab21d6737dbdf138dd185` |
| PsTools 2.56 | 中の実行ファイル 26 個がすべて有効 (Microsoft Corporation) | `deec880b471a9c8c70443bf6a180051fbcc48a546176841cffd9486bf10471de` |
| NuGet 8.0.1 | 有効 (Microsoft Corporation) | `9d5477e6945035f9200391f20e42446590f8eab173a0fef5dd34c00e6f2e67b7` |

### c-modernization-kit

`CalcApp` を `net10.0` にし、Linux で `app/calc.net` のテスト 23 件がすべて合格しました。Windows での結果は、CI で確かめます。

### oracle-linux-container の段階 1

Table: 段階 1 の評価用イメージ (タグは sha-ff5dae9)

| OS | ダイジェスト | WSL 用ファイルの大きさ |
| --- | --- | --- |
| OL8 | `sha256:a80943d9668452482367a10073ee9637fcfbdbdfc2218dcd5b67f7361698e4fb` | 1890 MiB |
| OL9 | `sha256:76a22b99d8fa64026edcb4bf18f35c58dd01966dc956d0d920dccd9a885a02d8` | 1977 MiB (更新前は 1953 MiB) |
| OL10 | `sha256:1fb08fd3ed89b540f860e5ecf58c22db36ea431f161b84c6585fec0184001035` | 1953 MiB |

- 版の更新は 6a5819a、評価の間だけの公開先の変更は ff5dae9 です。Docker Hub への公開は行っていません。
- GitHub のリリースに置けるファイルの上限は 2048 MiB です。OL9 の残りは約 70 MiB のため、段階 2 でも大きさを確かめます。
- Chrome for Testing は、配布元が SHA-256 を公開していません。取得したファイルから計算した値を `Dockerfile` で照合します。配信元が返す MD5 とは一致しました。

### framework/docsfw の段階 1

- コミット 7644d69 で、Puppeteer 25.19.0、sharp 0.35.6、`@plantuml/core` 1.2026.10、MkDocs Material 9.8.3 に更新しました。Material 9.8.3 が Python 3.11 以上を要求するため、前提の版の記載も改めました。
- 担当のサブエージェントの報告では、`docsfw` の `bin_test` は全 11 グループが合格しました。静的発行と動的発行も、エラーなしで終わりました。
- 手動で実行する `bin_internal/test-html-diagrams.js` と `bin_internal/test-html-ui.js` は失敗しました。変更前のコードと部品でも同じ箇所で失敗するため、この更新が原因ではありません (`BL-004`)。
- Pandoc 3.15 では、Word のリストの 2 段落目以降の番号付けと段落の間隔、見出しのブックマーク名、YAML のコードの色付けに、3.11 との差があります。発行文書の比較では、これらを区別して数えます。
- Windows での動作と、Word での表示は確かめていません。
