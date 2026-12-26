<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 15:31:30 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: なし (`261211-ci-windows-job-time` の実施後に CI で判明した事象)
下流文書: `261217-ci-windows-job-limit-discussion.md`、`261217-ci-windows-job-limit-lightadr.md`、`261217-ci-windows-job-limit-design.md`、`261217-ci-windows-job-limit-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261217 CI の Windows のジョブの上限 全体管理

## 案件の識別

検討 ID: 261217-ci-windows-job-limit

検討用 Markdown の版: 9

状態: 完了

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (直近 30 回の Windows のジョブの所要時間、ステップと単位ごとの内訳、ランナーの CPU とメモリ)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261217-ci-windows-job-limit-discussion.md#q-001-既存の案件との関係) から [Q-004](261217-ci-windows-job-limit-discussion.md#q-004-目標の時間)) の作成
    - ✅ 1.3. ユーザー回答の受付と記録 (版 1 の Q-001 から Q-004)
    - ✅ 1.4. 回答検証、簡易 ADR (`lightadr.md`) 反映 (LADR-001 から LADR-004)、WBS 見直し (版 2。分割の前の測定を 3.1 に追加)
    - ✅ 1.5. ユーザー回答の受付と記録 (版 3。分割の前の調査で分かった事実による [Q-005](261217-ci-windows-job-limit-discussion.md#q-005-linux-のジョブの扱い) と [Q-006](261217-ci-windows-job-limit-discussion.md#q-006-分け方))
    - ✅ 1.6. 回答検証、簡易 ADR 反映、WBS 見直し (版 4)
    - ✅ 1.7. ユーザー回答の受付と記録 (版 5。最終仕様の作成の前の調査で分かった事実による [Q-007](261217-ci-windows-job-limit-discussion.md#q-007-linux-のスクリプトのテストのジョブの待ち合わせ) から [Q-012](261217-ci-windows-job-limit-discussion.md#q-012-同時に走るジョブの数の上限))
    - ✅ 1.8. 回答検証、簡易 ADR 反映 (LADR-007 から LADR-012)、WBS 見直し (版 6。Q-009 の回答から一意に決まらない 2 点を [Q-013](261217-ci-windows-job-limit-discussion.md#q-013-カバレッジを合成するジョブ) と [Q-014](261217-ci-windows-job-limit-discussion.md#q-014-カバレッジを合成する単位) として追加)
    - ✅ 1.9. ユーザー回答の受付と記録 (版 6 の Q-013 と Q-014)
    - ✅ 1.10. 回答検証、簡易 ADR 反映 (LADR-009 の確定)、WBS 見直し (版 7)
    - ✅ 1.11. ユーザー回答の受付と記録 (版 8。最終仕様の作成中に分かった [Q-015](261217-ci-windows-job-limit-discussion.md#q-015-linux-の-3-つの-os-のジョブの定義の仕方))
    - ✅ 1.12. 回答検証、簡易 ADR 反映 (LADR-013)、WBS 見直し (版 9)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ✅ 2.1. 全論点の未解決事項・質問の解消確認
    - ✅ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
    - ✅ 2.3. Q-005 と Q-006 の解決後の残懸念の再確認と合意版の記録
    - ✅ 2.4. Q-007 から Q-014 の解決後の残懸念の再確認と合意版の記録
    - ✅ 2.5. Q-015 の解決後の残懸念の再確認と合意版の記録
- ✅ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ✅ 3.1. 分割の前の調査と測定 (LADR-003)
        - ✅ 3.1.1. 分け方の候補と、ジョブの間で受け渡すファイルの洗い出し (app の依存、後段のジョブの make が受け取ったライブラリを作り直さない条件。kiro-cli に委譲。`--trust-all-tools` で起動)。分け方の 3 案、受け渡すディレクトリ、後段のジョブは受け取った app を make しないことを確認
        - ✅ 3.1.2. 受け渡すファイルの量の測定 (Windows のセッションのビルド後のツリー。char 配列の容量の案件の 4.14 の再実行で全体をビルドした後に依頼)
        - ✅ 3.1.3. 受け渡しの時間の測定 (CI。測定用のワークフローの実行 50057135641)。4 GiB (圧縮後 2 GiB) の受け渡しは、Windows で約 130 秒、Linux で約 89 秒
        - ✅ 3.1.4. cplat-lib のジョブが base のジョブを待つ必要の確認 (cplat の mock のライブラリは静的ライブラリで testfw のライブラリをリンクしないが、cplat のビルドに openssl のビルドが生成するヘッダーが要るため、base を待つ)
    - ✅ 3.2. 最終仕様 (`261217-ci-windows-job-limit-design.md`) の作成。ツリー全体を前提にする処理、下流のジョブの参照、ツールの導入、同時実行の上限を調べる (kiro-cli に委譲。`--trust-all-tools` で起動)。調査は完了し、判断が要る点を Q-007 から Q-015 で決めた
    - ✅ 3.3. 受入条件と整合性の確認 (LADR-001 から LADR-013 と最終仕様の一致を確認)
    - ✅ 3.4. 最終仕様の承認の受付 (第 2 ゲート)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. ワークフローの変更 (`.github/workflows/ci.yml`、新設の `.github/workflows/linux-build-and-test.yml`、`.github/actions/` の composite action) (kiro-cli に委譲。`--trust-all-tools` で起動)
    - ✅ 4.2. 変更のレビューと静的な確認 (YAML の構文、成果物の名前と待ち合わせの対応、Linux のコンテナーの zstd の有無)
    - ✅ 4.3. 文書への反映 (kiro-cli に委譲。`--trust-all-tools` で起動) (`app/c-modernization-kit/docs/github-actions.md`、`fix-ci-warnings` スキル、ワークスペース作業ガイドの CI の節)
    - ✅ 4.4. CI の 3 回の実行と所要時間の判定 (各ジョブ 240 分以下、注釈と警告の成果物)
    - ✅ 4.5. 受入条件への適合確認
    - ✅ 4.6. 簡易 ADR (`lightadr.md`) の最終確認
    - ✅ 4.7. 残課題一覧 (`backlog.md`) の再構築と整理 (BL-001、BL-002。整理済み)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: `.github/workflows/ci.yml`、新設する Linux の再利用可能なワークフロー、CI の成果物の名前を参照する文書 (ワークスペース作業ガイドの CI の節ほか。最終仕様の反映計画を参照)

今回の対象範囲: CI の Windows のジョブと Linux のジョブ (ol8、ol9、ol10。LADR-005) を、GitHub Actions のジョブの上限 (360 分) に余裕をもって収めること。方式はジョブの分割です (LADR-002)。

書き込み可能な検討文書: この文書、検討用 Markdown (`discussion.md`)、簡易 ADR (`lightadr.md`)、残課題一覧 (`backlog.md`)

参照資料と版:

- `.github/workflows/ci.yml` (ルートの 2026-12-17 時点。Windows の Build の `MAKEFW_CPU_BUDGET` は 12)
- 案件 `261211-ci-windows-job-time` の全体管理文書と簡易 ADR (LADR-008: 360 分以内の受け入れ)
- CI の実行 49966541317 と 49937032550 のログ (ステップと単位の所要時間)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | main への push の CI が、Windows のジョブの上限で取り消されないこと |
| 範囲・境界 | 確認済み | [Q-001](261217-ci-windows-job-limit-discussion.md#q-001-既存の案件との関係)、[Q-002](261217-ci-windows-job-limit-discussion.md#q-002-対策の方式) |
| 入力・根拠 | 確認済み | 直近 30 回の実行の所要時間と、2 回の実行のステップの内訳 |
| 整合性・依存関係 | 確認済み | [Q-001](261217-ci-windows-job-limit-discussion.md#q-001-既存の案件との関係) |
| 実現性・例外 | 確認済み | [Q-015](261217-ci-windows-job-limit-discussion.md#q-015-linux-の-3-つの-os-のジョブの定義の仕方)、[Q-003](261217-ci-windows-job-limit-discussion.md#q-003-分割の前の測定)、[Q-007](261217-ci-windows-job-limit-discussion.md#q-007-linux-のスクリプトのテストのジョブの待ち合わせ) から [Q-014](261217-ci-windows-job-limit-discussion.md#q-014-カバレッジを合成する単位) |
| 受入条件・検証 | 確認済み | [Q-004](261217-ci-windows-job-limit-discussion.md#q-004-目標の時間) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261217-ci-windows-job-limit-discussion.md#q-001-既存の案件との関係) | 既存の案件との関係 | 解決済み | なし | [LADR-001](261217-ci-windows-job-limit-lightadr.md#ladr-001-既存の案件との関係) |
| [Q-002](261217-ci-windows-job-limit-discussion.md#q-002-対策の方式) | 対策の方式 | 解決済み | Q-001 | [LADR-002](261217-ci-windows-job-limit-lightadr.md#ladr-002-対策の方式) |
| [Q-003](261217-ci-windows-job-limit-discussion.md#q-003-分割の前の測定) | 分割の前の測定 | 解決済み | Q-002 | [LADR-003](261217-ci-windows-job-limit-lightadr.md#ladr-003-分割の前の測定) |
| [Q-004](261217-ci-windows-job-limit-discussion.md#q-004-目標の時間) | 目標の時間 | 解決済み | Q-002 | [LADR-004](261217-ci-windows-job-limit-lightadr.md#ladr-004-目標の時間) |
| [Q-005](261217-ci-windows-job-limit-discussion.md#q-005-linux-のジョブの扱い) | Linux のジョブの扱い | 解決済み | Q-002、Q-004 | [LADR-005](261217-ci-windows-job-limit-lightadr.md#ladr-005-linux-のジョブの扱い) |
| [Q-006](261217-ci-windows-job-limit-discussion.md#q-006-分け方) | 分け方 | 解決済み | Q-002、Q-003、Q-005 | [LADR-006](261217-ci-windows-job-limit-lightadr.md#ladr-006-分け方) |
| [Q-007](261217-ci-windows-job-limit-discussion.md#q-007-linux-のスクリプトのテストのジョブの待ち合わせ) | Linux のスクリプトのテストのジョブの待ち合わせ | 解決済み | Q-006 | [LADR-007](261217-ci-windows-job-limit-lightadr.md#ladr-007-linux-のスクリプトのテストのジョブの待ち合わせ) |
| [Q-008](261217-ci-windows-job-limit-discussion.md#q-008-ツリー全体で-1-回だけ行う確認の置き場所) | ツリー全体で 1 回だけ行う確認の置き場所 | 解決済み | Q-006、Q-012 | [LADR-008](261217-ci-windows-job-limit-lightadr.md#ladr-008-ツリー全体で-1-回だけ行う確認の置き場所) |
| [Q-009](261217-ci-windows-job-limit-discussion.md#q-009-カバレッジの合成) | カバレッジの合成 | 解決済み | Q-006 | [LADR-009](261217-ci-windows-job-limit-lightadr.md#ladr-009-カバレッジの合成) |
| [Q-010](261217-ci-windows-job-limit-discussion.md#q-010-生成ソースの一覧の作り方) | 生成ソースの一覧の作り方 | 解決済み | Q-006 | [LADR-010](261217-ci-windows-job-limit-lightadr.md#ladr-010-生成ソースの一覧の作り方) |
| [Q-011](261217-ci-windows-job-limit-discussion.md#q-011-windows-のジョブのツールの導入) | Windows のジョブのツールの導入 | 解決済み | Q-006 | [LADR-011](261217-ci-windows-job-limit-lightadr.md#ladr-011-windows-のジョブのツールの導入) |
| [Q-012](261217-ci-windows-job-limit-discussion.md#q-012-同時に走るジョブの数の上限) | 同時に走るジョブの数の上限 | 解決済み | Q-008 | [LADR-012](261217-ci-windows-job-limit-lightadr.md#ladr-012-同時に走るジョブの数の上限) |
| [Q-013](261217-ci-windows-job-limit-discussion.md#q-013-カバレッジを合成するジョブ) | カバレッジを合成するジョブ | 解決済み | Q-009、Q-012 | [LADR-009](261217-ci-windows-job-limit-lightadr.md#ladr-009-カバレッジの合成) |
| [Q-014](261217-ci-windows-job-limit-discussion.md#q-014-カバレッジを合成する単位) | カバレッジを合成する単位 | 解決済み | Q-009 | [LADR-009](261217-ci-windows-job-limit-lightadr.md#ladr-009-カバレッジの合成) |
| [Q-015](261217-ci-windows-job-limit-discussion.md#q-015-linux-の-3-つの-os-のジョブの定義の仕方) | Linux の 3 つの OS のジョブの定義の仕方 | 解決済み | Q-005、Q-006 | [LADR-013](261217-ci-windows-job-limit-lightadr.md#ladr-013-linux-の-3-つの-os-のジョブの定義の仕方) |

## 対象成果物と合意版

最終仕様の設計書: `261217-ci-windows-job-limit-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 9 (2026-12-18。Q-001 から Q-015 がすべて解決済み)

最終仕様の合意版 (第 2 ゲート): 2026-12-18 の版 (ルート 24397e1d)

更新予定の成果物: `.github/workflows/ci.yml` の Windows のジョブ、ワークスペース作業ガイドの CI の節

受入条件: Windows と Linux の分割の後の各ジョブが 240 分以下であることを、変更後の 3 回の実行のすべてで満たす (LADR-004、LADR-005)

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-17 21:15 | 案件の開始 | 全体管理文書と検討用 Markdown (版 1、Q-001 から Q-004) を作成 |
| 2026-12-17 21:29 | 版 1 の回答の反映と第 1 ゲートの通過 | Q-001 から Q-004 の回答を反映し (版 2)、簡易 ADR (LADR-001 から LADR-004) と残課題一覧 (BL-001) を作成しました。`261211-ci-windows-job-time` の残課題一覧に BL-003 を記録しました。6 観点を確認済みとし、第 1 ゲートを自動通過しました。最終仕様の前の調査と測定 (3.1) に着手しました |
| 2026-12-17 21:45 | 分割の前の調査 (3.1.1) の完了と Q-005、Q-006 の追加 | kiro-cli の調査で、分け方の 3 案と受け渡すファイル、後段のジョブの make の条件が分かりました。Linux のジョブも上限に近い (ol8 で 353 分) ことが分かったため、Q-005 と Q-006 を追加しました (版 3) |
| 2026-12-17 21:50 | 版 3 の回答の反映と第 1 ゲートの再通過 | Q-005 と Q-006 の回答 (A) を反映し (版 4)、簡易 ADR に LADR-005 と LADR-006 を追加しました。範囲に Linux のジョブを加え、5 ジョブに分けます。cplat-lib が base を待つ必要を確かめました (3.1.4)。受け渡しの時間の測定 (3.1.3) に着手しました |
| 2026-12-17 21:54 | 受け渡しの時間の測定 (3.1.3) の完了 | 一時的なブランチ `ci-measure-transfer` の測定用のワークフロー (実行 50057135641) で測りました。測定後にブランチを削除しました。受け渡すファイルの量の測定 (3.1.2) は、Windows 側のセッションのツリーの全体のビルドの後に依頼します |
| 2026-12-18 01:05 | 直近の CI のジョブ時間の記録 | CI 50029481440 (ルート 9482ce10) は成功しましたが、Windows のジョブは 342 分、ol8 は 311 分、ol10 は 254 分、ol9 は 222 分でした。Windows は 360 分の上限まで 18 分しかありません |
| 2026-12-18 06:07 | 受け渡すファイルの量の測定 (3.1.2) の完了 | Windows 側のセッションが、全体のビルドの後のツリーで測りました。結果は「反映と検証の記録」に記載しました |
| 2026-12-18 06:10 | 3.2 の着手 | 最終仕様に必要な事実の調査 (ツリー全体を前提にする処理、下流のジョブの参照、ツールの導入、同時実行の上限、Linux の段ごとの時間) を kiro-cli に委譲しました。結果に判断が要る点があれば、Q を追加します |
| 2026-12-18 06:32 | 最終仕様の前の追加の質問 (版 5) | 調査の結果、Linux の `make bin-test` が base のライブラリを読むこと、ルートの `make` が行う確認とカバレッジの合成が分割の後は動かないこと、生成ソースの一覧が部分的になること、ツールの導入、同時に走るジョブの数の上限の 6 点に判断が要ると分かり、Q-007 から Q-012 を追加しました。main のブランチ保護はなく、ジョブ名の変更は必須のチェックに影響しないことを確かめました |
| 2026-12-18 08:51 | 版 5 の回答の反映と版 6 の作成 | [Q-007](261217-ci-windows-job-limit-discussion.md#q-007-linux-のスクリプトのテストのジョブの待ち合わせ) から [Q-012](261217-ci-windows-job-limit-discussion.md#q-012-同時に走るジョブの数の上限) の回答を反映し、Q-009 以外を解決済みにしました。簡易 ADR に LADR-007 から LADR-012 を追加しました。Q-009 (B: 合成する) は、合成を行うジョブと合成の単位が回答から一意に決まらないため、[Q-013](261217-ci-windows-job-limit-discussion.md#q-013-カバレッジを合成するジョブ) と [Q-014](261217-ci-windows-job-limit-discussion.md#q-014-カバレッジを合成する単位) を追加しました (版 6) |
| 2026-12-18 12:37 | 版 6 の回答の反映と第 1 ゲートの再通過 | [Q-013](261217-ci-windows-job-limit-discussion.md#q-013-カバレッジを合成するジョブ) (A) と [Q-014](261217-ci-windows-job-limit-discussion.md#q-014-カバレッジを合成する単位) (A) の回答を反映し、Q-009 も解決済みにしました (版 7)。LADR-009 を確定しました。6 観点を確認済みとし、第 1 ゲートを再通過しました。最終仕様の作成 (3.2) を続けます |
| 2026-12-18 12:41 | 最終仕様の作成中の追加の質問 (版 8) | Windows の `results/` を Linux で合成すると、Windows で合成した場合と同じ相対のファイル名になることを、実行 50029481440 の成果物で確かめました。スクリプトのテストは、`make skills` が作るディレクトリを読まないことを確かめました。Linux の 5 ジョブを matrix にすると、1 つの OS の失敗でほかの OS の後段も止まると分かったため、[Q-015](261217-ci-windows-job-limit-discussion.md#q-015-linux-の-3-つの-os-のジョブの定義の仕方) を追加しました |
| 2026-12-18 12:43 | 版 8 の回答の反映と第 1 ゲートの再通過 | [Q-015](261217-ci-windows-job-limit-discussion.md#q-015-linux-の-3-つの-os-のジョブの定義の仕方) (A) の回答を反映し (版 9)、LADR-013 を追加しました。6 観点を確認済みとし、第 1 ゲートを再通過しました。最終仕様の作成 (3.2) を続けます |
| 2026-12-18 12:45 | 最終仕様の作成と第 2 ゲートの提示 | 最終仕様 (`261217-ci-windows-job-limit-design.md`) を作成し、承認を依頼しました。app の割り当ては `APP_DEPS` からワークフローの中で決め、Windows のツールの導入と受け渡しは composite action にまとめます |
| 2026-12-18 14:21 | 第 2 ゲートの通過と 4.1 の着手 | ユーザーが対話で最終仕様を承認しました。ワークフローの変更 (4.1) を kiro-cli に委譲しました (`--trust-all-tools` で起動) |
| 2026-12-18 14:33 | 4.1 の完了、4.2 と 4.3 の着手 | kiro-cli が `ci.yml` を変え、`linux-build-and-test.yml` と composite action 6 個 (Windows のツールの導入、app の割り当て、受け渡しのまとめと展開、リソースの採取、ツリー全体の確認) を新設しました。yamllint のエラーはなく、待ち合わせと成果物の名前の対応の確認は成功しました。レビュー (4.2) で、受け渡しの対象 (testfw の gtest は Git の管理下、openssl の生成ヘッダーは `prod/include`)、`cobertura_merge.py` の出力先の引数を確かめました。Linux のコンテナーの zstd の有無を確かめています。文書への反映 (4.3) を kiro-cli に委譲しました (`--trust-all-tools` で起動) |
| 2026-12-18 17:38 | 4.2 と 4.3 の完了、4.4 の着手 | ol8、ol9、ol10 のイメージのすべてに zstd があることを確かめました。zstd は Dockerfile で明示的には入れておらず、`Development Tools` の `rpm-build` の依存で入ります。kiro-cli による文書の反映 (`github-actions.md`、`fix-ci-warnings` スキル、ワークスペース作業ガイド) をレビューしました。変更をコミットして main へ push し、CI の 1 回目を起動しました |
| 2026-12-18 21:30 | CI の 1 回目の結果と coverage-merge の修正 | 実行 50258618840 は、ビルドとテストの 20 ジョブと docs が成功しました。最長は Linux ol8 の cplat-lib で 115 分、Windows の最長は porter-others で 83 分でした。coverage-merge は、`cobertura_merge.py` がサブモジュール `framework/testfw` にあるのに、取得をサブモジュールなしの sparse-checkout にしていたため失敗しました。testfw だけを取得するように直し、同じ実行の成果物で合成が動くことをローカルで確かめました。`docs-warns` の警告は cplat 便利マクロの案件の変更が原因のため、その案件で扱います。github-pages の 1 GB 超の注釈は前回の実行にもありました |
| 2026-12-19 06:09 | CI の 2 回目の結果と 3 回目の起動 | 実行 50295630919 (ルート 2d78a022) は 25 ジョブすべてが成功しました。最長は Linux ol8 の cplat-lib で 138 分、Windows の最長は porter-others で 106 分でした。coverage-merge は 4 つの OS の合成結果 (`linux-ol8-coverage.xml` ほか) を作りました。注釈は github-pages の 1 GB 超 (前回からある) と `docs-warns` (cplat 便利マクロの案件で扱う) だけです。このコミットで 3 回目を起動しました |
| 2026-12-19 10:22 | CI の 3 回目の結果と 4 回目の起動 | 実行 50388903499 (ルート ada8af4d、約 4 時間) は、25 ジョブのうち windows-cplat-test だけが失敗しました。`ipcClientTest` の一括実行が最初のテスト (`ClientOpenClientAllocationFailure`) で止まり、323 秒で打ち切られました (`TESTFW_TEST_TIMEOUT_SEC=300`)。これは、サーバーの稼働中に `NiceMock<Mock_cplat>` を作るテストの既知の競合で、testfw の mock の後片付けの競合の案件 (LADR-005) で扱います。CI の分割による失敗ではありません。所要時間は、Linux の最長が ol8 の cplat-lib で 111 分、Windows の最長が porter-others で 133 分で、すべて 240 分以下でした。注釈は、上の失敗のほかに、ol10 の script と cplat-lib、ol8 の cplat-test のサブモジュールの取得の接続の打ち切り (再試行で成功) と、`docs-warns` (cplat 便利マクロの案件で扱う) です。失敗したジョブは再実行せず、このコミットで 4 回目を起動して全ジョブの成功を確かめます |
| 2026-12-19 14:40 | CI の 4 回目の結果、受入条件の確認、残課題の整理 | 実行 50424836787 (ルート cb5071e5) は 25 ジョブすべてが成功し、警告の成果物はありませんでした。最長は Linux の ol9 の cplat-lib で 132 分、Windows の porter-others で 134 分でした。`coverage-merged` は 4 つの OS の合成結果を持ち、受け渡しの成果物は 92 MB から 677 MB でした。変更の後の実行 (50258618840、50295630919、50388903499、50407715594、50424836787) のすべてで各ジョブが 240 分以下で、受入条件を満たしました。50258618840 の coverage-merge の失敗は修正済み、50388903499 の windows-cplat-test の失敗は testfw の mock の後片付けの競合の案件で扱う既知の競合です。簡易 ADR は実装と食い違いがないことを確かめました。毎回出るサブモジュールの取得の打ち切りを残課題 BL-002 として記録し、残課題一覧を整理済みにしました。第 3 ゲートは、一括で進めている案件の完了時にまとめて提示します |
| 2026-12-26 15:31 | 成果物の承認 (第 3 ゲート) | ユーザーが対話で「成果を承認します。」と回答し、24 件をまとめて承認した。案件を完了とした |

## 反映と検証の記録

### 受け渡しの時間の測定 (3.1.3)

測定用のワークフロー (実行 50057135641) で、乱数 2 GiB と 0 埋め 2 GiB を tar と zstd (`-T0 -3`) で 1 ファイル (2 GiB) にまとめ、`actions/upload-artifact` (`archive: false`) と `actions/download-artifact` で受け渡しました。

| ランナー | まとめる | アップロード | ダウンロード | 展開 | 合計 |
| --- | ---: | ---: | ---: | ---: | ---: |
| windows-2025-vs2026 | 20 秒 | 12 秒 | 91 秒 | 7 秒 | 130 秒 |
| ubuntu-latest | 7 秒 | 22 秒 | 42 秒 | 18 秒 | 89 秒 |

1 GiB (圧縮後 0.5 GiB) では、Windows で 43 秒、Linux で 21 秒でした。数 GiB の受け渡しは、各ジョブの目標 (240 分以下) に対して数分の増加にとどまります。

### 受け渡すファイルの量の測定 (3.1.2)

Windows 側のセッションが、全体のビルドの後のツリーで測りました (単位は MB)。

Table: 受け渡しの対象と量 (Windows)

| ディレクトリ | 量 | 受け渡し |
| --- | ---: | --- |
| `app/cplat/test/src` | 48179.4 | 渡さない (同じジョブで実行する) |
| `app/porter/test/src` | 22146.9 | 渡さない |
| `framework/testfw/libsrc` | 4801.0 | 渡さない (ライブラリだけを渡す) |
| `app/cplat/test/libsrc` | 3109.0 | 渡さない |
| `app/cplat/test/lib` | 2747.5 | 渡す (このうち、過去の Linux のビルドで残った `libmock_cplat.a` 1904.9 は CI のツリーにはない) |
| `framework/testfw/lib` | 2264.8 | 渡す |
| `app/porter/test/lib` | 551.9 | 渡さない (下流が porter に依存しない。過去の `libmock_porter.a` 259.0 を含む) |
| `app/openssl/gen` | 451.9 | 渡さない |
| `app/openssl/test/lib` | 337.1 | 渡す |
| `app/sqlite/test/lib`、`app/cjson/test/lib`、`app/lua/test/lib`、`app/zlib/test/lib` | 270.9 | 渡す |
| `prod/lib`、`prod/cbin`、`prod/include` と `test/include`、`test/include_override` | 各 50 以下 | 渡す |

`app/cplat/test/lib` の PDB は 3 個で 66.4 MB、`app/porter/test/lib` の PDB は 1 個で 13.9 MB です。

渡す対象を圧縮せずに tar でまとめると 6.2 GiB で、17.9 秒でした (過去の `.a` の 2.1 GiB を含む)。Git Bash には zstd がありません。CI のランナーでは、受け渡しの時間の測定 (3.1.3) で zstd を使えることを確かめています。CI のツリーで渡す量は、過去の `.a` と porter を除いて約 3.5 GiB の見込みです。受け渡しの時間の測定の 4 GiB の場合 (Windows で約 130 秒) 以下に収まります。
