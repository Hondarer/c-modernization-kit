<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 15:31:30 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261214-char-array-size-backlog.md` (BL-001)
下流文書: `261215-char-array-size-discussion.md`、`261215-char-array-size-inventory.md` (調査記録)、`261215-char-array-size-lightadr.md`、`261215-char-array-size-design.md`、`261215-char-array-size-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261215 char 配列の容量と終端 NUL 全体管理

## 案件の識別

検討 ID: 261215-char-array-size

検討用 Markdown の版: 11

状態: 完了

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (第一者管理の C/C++ の大きさを表す定数の全件調査と分類。Fable に委譲。結果は `261215-char-array-size-inventory.md`)
    - ✅ 1.2. 理想の規則の全体案と確認項目 (Q-001 から Q-017、追加の Q-018 と Q-019) の作成
    - ✅ 1.3. ユーザー回答の受付と記録 (Q-001 から Q-019)
    - ✅ 1.4. 回答検証、簡易 ADR (`lightadr.md`) 反映、WBS 見直し (LADR-001 から LADR-010。未決の 4 点を追加の Q にした)
    - ✅ 1.5. 追加の確認項目 (Q-020 から Q-023) の作成 (版 3)
    - ✅ 1.6. ユーザー回答の受付と記録 (Q-020 から Q-023)
    - ✅ 1.7. 回答検証、簡易 ADR 反映、WBS 見直し (Q-022 は未解決。追加の Q-024、Q-025 を作成。版 4)
    - ✅ 1.8. ユーザー回答の受付と記録 (Q-024、Q-025)
    - ✅ 1.9. 回答検証、簡易 ADR 反映、WBS 見直し (Q-022 を解決済みにした。版 5)
    - ✅ 1.10. 最終仕様の作成中に判明した論点の確認項目 (Q-026 から Q-034) の作成 (版 6)
    - ✅ 1.11. ユーザー回答の受付と記録 (Q-026 から Q-034) (すべて A。2026-12-16 08:18:35 JST 保存)
    - ✅ 1.12. 回答検証、簡易 ADR 反映、WBS 見直し (LADR-002、006、007、010 に反映)
    - ✅ 1.13. 最終仕様の仕上げで判明した名前 2 点の、版 8 の質問 ([Q-035](261215-char-array-size-discussion.md#q-035-elevated_processc-のパイプのバッファーの定数)、[Q-036](261215-char-array-size-discussion.md#q-036-struct-meta-sample-の読み取りの領域の定数)) の作成と回答の受付 (どちらも A。2026-12-16 08:31:58 JST 保存)
    - ✅ 1.14. 4.2 の機械検査で見つかった、付録 A にない定数の名前 3 点の、版 10 の質問 ([Q-037](261215-char-array-size-discussion.md#q-037-porter-の設定項目の番号の-udp-受信バッファーの名前)、[Q-038](261215-char-array-size-discussion.md#q-038-struct-meta-のテストの書式の名前の定数)、[Q-039](261215-char-array-size-discussion.md#q-039-testfw-の端末の読み取りの領域の定数)) の作成と回答の受付 (すべて A。2026-12-16 10:46:08 JST 保存)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過。Q-026 から Q-034 の解決後に再確認)
    - ✅ 2.1. 全論点の未解決事項・質問の解消確認
    - ✅ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
    - ✅ 2.3. Q-026 から Q-034 の解決後の再確認と合意版の更新 (版 7 を合意版に更新)
    - ✅ 2.4. Q-035 と Q-036 の解決後の再確認と合意版の更新 (版 9 を合意版に更新)
- ✅ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ✅ 3.1. 最終仕様 (`261215-char-array-size-design.md`) の作成 (Q-026 から Q-036 の回答を反映済み)
    - ✅ 3.2. 受入条件と整合性の確認 (受入条件は件数に依存しない書き方で、回答の反映後も整合)
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート) (2026-12-16 承認)
- ✅ 4. 承認された最終仕様に従った作業の実施 (内容は最終仕様の「作業 WBS の案」のとおり。ユーザーの指示により、実施中のほかの作業 (porter の通信記録の 4.4 と 4.5 など) の完了後に着手する。付録の行番号は着手時に集め直す)
    - ✅ 4.1. 規範の改定 (kiro-cli に委譲。安全性のオプション `--trust-all-tools` を解除して起動)
    - ✅ 4.2. 機械検査の追加 (kiro-cli に委譲。`--trust-all-tools` で起動)
    - ✅ 4.3. `CPLAT_COUNTOF` の追加 (kiro-cli に委譲。`--trust-all-tools` で起動)。MSVC のビルドとテストは CI 50029481440 で成功
    - ✅ 4.4. 変更前の配置の記録 (kiro-cli に委譲。`--trust-all-tools` で起動。Windows の出力は Windows 側のセッション)
    - ✅ 4.5. cplat の非公開の定数と宣言の移行 (kiro-cli に委譲。`--trust-all-tools` で起動)。Windows は CI 49737541896 の再実行で cplat が成功
    - ✅ 4.6. cplat の公開の定数の移行 (kiro-cli に委譲。`--trust-all-tools` で起動)。Windows は CI 49798069966 (root 65ae7aae) で成功
    - ✅ 4.7. cplat の公開の引数と構造体のメンバーの移行 (kiro-cli に委譲。`--trust-all-tools` で起動。付録 C の `cplat/...` の行と関数名の 11 個。porter と struct-meta の行は 4.9 と 4.10 で行う)。Windows は CI 49884458705 (root 31af4737) で成功
    - ✅ 4.8. cplat の非公開の引数と構造体のメンバーの移行 (kiro-cli に委譲。`--trust-all-tools` で起動)
    - ✅ 4.9. porter の移行 (kiro-cli に委譲。`--trust-all-tools` で起動)
    - ✅ 4.10. ルートの app と framework の移行 (kiro-cli に委譲。`--trust-all-tools` で起動)。Windows は CI 50029481440 で成功
    - ✅ 4.11. `sizeof(a) / sizeof(a[0])` と容量の引数の移行 (kiro-cli に委譲。`--trust-all-tools` で起動。機械検査をワークスペース全体で 0 件にする)。Windows は CI 50029481440 で成功
    - ✅ 4.12. 文書の更新 (kiro-cli に委譲。`--trust-all-tools` で起動)
    - ✅ 4.13. 全体の検証 (WSL)
    - ✅ 4.14. 全体の検証 (Windows。Windows 側のセッションに依頼。WSL の 4.13 の完了後に cplat から再実行)
    - ✅ 4.15. 永続的な知見の反映
    - ✅ 4.16. 受入条件との照合と、簡易 ADR の最終確認 (4.16 で porter に加えたテストと `static_assert` の Windows は、その後の CI (ルート 1cc689fb、実行 50630940194 など) の Windows のジョブの成功で確認)
    - ✅ 4.17. 残課題一覧の整理と、起点の残課題一覧の最終状態の記録
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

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
| 目的・利用者 | 確認済み | 起点の残課題一覧 BL-001、[Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) |
| 範囲・境界 | 確認済み | [Q-012](261215-char-array-size-discussion.md#q-012-旧名の扱いと移行の進め方)、[Q-013](261215-char-array-size-discussion.md#q-013-規則を適用する範囲) |
| 入力・根拠 | 確認済み | 調査記録 `261215-char-array-size-inventory.md` |
| 整合性・依存関係 | 確認済み | Q-035、Q-036 (どちらも A)、[Q-026](261215-char-array-size-discussion.md#q-026-付録-a-の新しい名前の一覧) から [Q-034](261215-char-array-size-discussion.md#q-034-testfw-の-mock-が写す-os-の引数の名前) (すべて A)、LADR-002、006、007、010 |
| 実現性・例外 | 確認済み | [Q-008](261215-char-array-size-discussion.md#q-008-終端を置かない文字領域の扱い)、[Q-009](261215-char-array-size-discussion.md#q-009-文字列以外の定数への語の適用)、[Q-011](261215-char-array-size-discussion.md#q-011-移行での定数の値の扱い) |
| 受入条件・検証 | 確認済み | [Q-017](261215-char-array-size-discussion.md#q-017-移行の受入条件)、[Q-021](261215-char-array-size-discussion.md#q-021-機械検査の実行場所)、[Q-022](261215-char-array-size-discussion.md#q-022-windows-での確認の範囲)、[Q-024](261215-char-array-size-discussion.md#q-024-構造体の配置の比較の方法) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | 理想の規則の全体案 | 解決済み | なし | [LADR-001](261215-char-array-size-lightadr.md#ladr-001-文字列の大きさを表す語の全体方針) |
| [Q-002](261215-char-array-size-discussion.md#q-002-容量を表す定数の末尾の語) | 容量を表す定数の末尾の語 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-002](261215-char-array-size-lightadr.md#ladr-002-名前の末尾の語) |
| [Q-003](261215-char-array-size-discussion.md#q-003-長さを表す語の綴り) | 長さを表す語の綴り | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-002](261215-char-array-size-lightadr.md#ladr-002-名前の末尾の語) |
| [Q-004](261215-char-array-size-discussion.md#q-004-長さの上限を表す定数の語順) | 長さの上限を表す定数の語順 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-002](261215-char-array-size-lightadr.md#ladr-002-名前の末尾の語) |
| [Q-005](261215-char-array-size-discussion.md#q-005-os-の定数をまねた公開名の扱い) | OS の定数をまねた公開名の扱い | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-002](261215-char-array-size-lightadr.md#ladr-002-名前の末尾の語) |
| [Q-006](261215-char-array-size-discussion.md#q-006-ワイド文字の配列の容量の表し方) | ワイド文字の配列の容量の表し方 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-003](261215-char-array-size-lightadr.md#ladr-003-ワイド文字と文字数) |
| [Q-007](261215-char-array-size-discussion.md#q-007-長さの単位とコード-ポイントの数) | 長さの単位とコード ポイントの数 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-003](261215-char-array-size-lightadr.md#ladr-003-ワイド文字と文字数) |
| [Q-008](261215-char-array-size-discussion.md#q-008-終端を置かない文字領域の扱い) | 終端を置かない文字領域の扱い | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-004](261215-char-array-size-lightadr.md#ladr-004-終端を置かない文字領域) |
| [Q-009](261215-char-array-size-discussion.md#q-009-文字列以外の定数への語の適用) | 文字列以外の定数への語の適用 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-002](261215-char-array-size-lightadr.md#ladr-002-名前の末尾の語) |
| [Q-010](261215-char-array-size-discussion.md#q-010-条件式フィルターの行幅の扱い) | 条件式フィルターの行幅の扱い | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-002](261215-char-array-size-lightadr.md#ladr-002-名前の末尾の語) |
| [Q-011](261215-char-array-size-discussion.md#q-011-移行での定数の値の扱い) | 移行での定数の値の扱い | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-005](261215-char-array-size-lightadr.md#ladr-005-移行の進め方) |
| [Q-012](261215-char-array-size-discussion.md#q-012-旧名の扱いと移行の進め方) | 旧名の扱いと移行の進め方 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-005](261215-char-array-size-lightadr.md#ladr-005-移行の進め方) |
| [Q-013](261215-char-array-size-discussion.md#q-013-規則を適用する範囲) | 規則を適用する範囲 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-006](261215-char-array-size-lightadr.md#ladr-006-規則の適用範囲) |
| [Q-014](261215-char-array-size-discussion.md#q-014-規範への記載場所) | 規範への記載場所 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-007](261215-char-array-size-lightadr.md#ladr-007-規範への記載と機械検査) |
| [Q-015](261215-char-array-size-discussion.md#q-015-os-の定数に-1-を足す宣言) | OS の定数に 1 を足す宣言 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-007](261215-char-array-size-lightadr.md#ladr-007-規範への記載と機械検査) |
| [Q-016](261215-char-array-size-discussion.md#q-016-機械検査の追加) | 機械検査の追加 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-007](261215-char-array-size-lightadr.md#ladr-007-規範への記載と機械検査) |
| [Q-017](261215-char-array-size-discussion.md#q-017-移行の受入条件) | 移行の受入条件 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-008](261215-char-array-size-lightadr.md#ladr-008-移行の受入条件) |
| [Q-018](261215-char-array-size-discussion.md#q-018-容量を引数に渡すときの書き方) | 容量を引数に渡すときの書き方 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-009](261215-char-array-size-lightadr.md#ladr-009-容量を引数に渡すときの書き方) |
| [Q-019](261215-char-array-size-discussion.md#q-019-大きさを表す引数の名前) | 大きさを表す引数の名前 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | [LADR-010](261215-char-array-size-lightadr.md#ladr-010-大きさを表す引数の名前) |
| [Q-020](261215-char-array-size-discussion.md#q-020-ワイド文字の長さの末尾) | ワイド文字の長さの末尾 | 解決済み | [Q-006](261215-char-array-size-discussion.md#q-006-ワイド文字の配列の容量の表し方) | [LADR-003](261215-char-array-size-lightadr.md#ladr-003-ワイド文字と文字数) |
| [Q-021](261215-char-array-size-discussion.md#q-021-機械検査の実行場所) | 機械検査の実行場所 | 解決済み | [Q-016](261215-char-array-size-discussion.md#q-016-機械検査の追加) | [LADR-007](261215-char-array-size-lightadr.md#ladr-007-規範への記載と機械検査) |
| [Q-022](261215-char-array-size-discussion.md#q-022-windows-での確認の範囲) | Windows での確認の範囲 | 解決済み | [Q-017](261215-char-array-size-discussion.md#q-017-移行の受入条件) | [LADR-008](261215-char-array-size-lightadr.md#ladr-008-移行の受入条件) |
| [Q-023](261215-char-array-size-discussion.md#q-023-配列の要素数を求めるマクロ) | 配列の要素数を求めるマクロ | 解決済み | [Q-018](261215-char-array-size-discussion.md#q-018-容量を引数に渡すときの書き方) | [LADR-009](261215-char-array-size-lightadr.md#ladr-009-容量を引数に渡すときの書き方) |
| [Q-024](261215-char-array-size-discussion.md#q-024-構造体の配置の比較の方法) | 構造体の配置の比較の方法 | 解決済み | [Q-022](261215-char-array-size-discussion.md#q-022-windows-での確認の範囲) | [LADR-008](261215-char-array-size-lightadr.md#ladr-008-移行の受入条件) |
| [Q-025](261215-char-array-size-discussion.md#q-025-配列の要素数を求めるマクロの名前) | 配列の要素数を求めるマクロの名前 | 解決済み | [Q-023](261215-char-array-size-discussion.md#q-023-配列の要素数を求めるマクロ) | [LADR-009](261215-char-array-size-lightadr.md#ladr-009-容量を引数に渡すときの書き方) |
| [Q-026](261215-char-array-size-discussion.md#q-026-付録-a-の新しい名前の一覧) | 付録 A の新しい名前の一覧 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-002 |
| [Q-027](261215-char-array-size-discussion.md#q-027-上限下限既定を表す語の語順) | 上限、下限、既定を表す語の語順 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-002 |
| [Q-028](261215-char-array-size-discussion.md#q-028-ハッシュ-テーブルの-key_length-の名前) | ハッシュ テーブルの key_length の名前 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-010 |
| [Q-029](261215-char-array-size-discussion.md#q-029-通信データの欄の名前) | 通信データの欄の名前 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-002 |
| [Q-030](261215-char-array-size-discussion.md#q-030-文字列以外の定数の-_buf_size-と-_buffer_size) | 文字列以外の定数の _BUF_SIZE と _BUFFER_SIZE | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-002 |
| [Q-031](261215-char-array-size-discussion.md#q-031-文字列以外の定数の-_bytes) | 文字列以外の定数の _BYTES | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-002 |
| [Q-032](261215-char-array-size-discussion.md#q-032-表示幅を表す-_width) | 表示幅を表す _WIDTH | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-002 |
| [Q-033](261215-char-array-size-discussion.md#q-033-テスト-コードの-sizeofa--sizeofa0-の移行) | テスト コードの sizeof(a) / sizeof(a[0]) の移行 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-006 |
| [Q-034](261215-char-array-size-discussion.md#q-034-testfw-の-mock-が写す-os-の引数の名前) | testfw の mock が写す OS の引数の名前 | 解決済み | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | LADR-006、LADR-007 |
| [Q-035](261215-char-array-size-discussion.md#q-035-elevated_processc-のパイプのバッファーの定数) | elevated_process.c のパイプのバッファーの定数 | 解決済み | Q-030、Q-031 | LADR-002 |
| [Q-036](261215-char-array-size-discussion.md#q-036-struct-meta-sample-の読み取りの領域の定数) | struct-meta-sample の読み取りの領域の定数 | 解決済み | Q-030、Q-031 | LADR-002 |
| [Q-037](261215-char-array-size-discussion.md#q-037-porter-の設定項目の番号の-udp-受信バッファーの名前) | porter の設定項目の番号の UDP 受信バッファーの名前 | 解決済み | Q-035 | LADR-002 |
| [Q-038](261215-char-array-size-discussion.md#q-038-struct-meta-のテストの書式の名前の定数) | struct-meta のテストの書式の名前の定数 | 解決済み | Q-031 | LADR-002 |
| [Q-039](261215-char-array-size-discussion.md#q-039-testfw-の端末の読み取りの領域の定数) | testfw の端末の読み取りの領域の定数 | 解決済み | Q-036 | LADR-002 |

## 対象成果物と合意版

最終仕様の設計書: `261215-char-array-size-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 9 (2026-12-16)

最終仕様の合意版 (第 2 ゲート): 2026-12-16 承認 (root 001b190c の版)

更新予定の成果物: 未確定

受入条件: 簡易 ADR の LADR-008 のとおり (名前と用途の分類の一致、機械検査の検出 0 件、両 OS での `sizeof` と `offsetof` の前後比較、WSL と Windows での変更した app の全体テストの成功と警告の不増加)

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-15 20:45 | 案件の開始 | ユーザーの指示 (「進めて。」) により、起点の残課題一覧の BL-001 から開始しました。全体管理文書と検討用 Markdown を作成し、全件調査と理想の規則の全体案の作成を Fable に委譲しました |
| 2026-12-15 21:03 | 質問の提示 | 全件調査 (定義 507 件) を調査記録にまとめ、検討用 Markdown に理想の規則の全体案 (Q-001) と個別の判断 (Q-002 から Q-017) を追記しました |
| 2026-12-15 21:11 | 質問の追加 | ユーザーの指示 (「追記して。また、話を聞いたところ、関数の引数名も必要なら規範化すべきと思ったがどうか」) により、Q-018 (容量を引数に渡すときの書き方) と Q-019 (大きさを表す引数の名前) を追記しました |
| 2026-12-15 21:50 | 回答の反映と追加の質問 | Q-001 から Q-019 の回答 (すべて推奨案、補足なし) を検証し、簡易 ADR に LADR-001 から LADR-010 を記録しました。回答だけでは決まらない 4 点を Q-020 から Q-023 として追記しました (版 3) |
| 2026-12-15 21:55 | 回答の反映と追加の質問 | Q-020 (A)、Q-021 (C)、Q-023 (A) を解決済みにし、簡易 ADR の LADR-003、007、008、009 を更新しました。Q-022 は補足から全体テストの実行を決定に反映し、構造体の配置の比較の方法を Q-024 で確認します。マクロの名前を Q-025 で確認します (版 4) |
| 2026-12-15 21:57 | 第 1 ゲートの通過 | Q-024 (A) と Q-025 (A) の回答を反映し、Q-022 を解決済みにしました。全 25 問が解決済みで、6 観点に根拠があり、簡易 ADR の 10 件が回答と一致することを確かめて第 1 ゲートを通過しました (版 5)。最終仕様の作成を Fable に委譲しました |
| 2026-12-15 22:18 | 最終仕様の下書きと追加の質問 | Fable が最終仕様の下書きを作成しました。下書きで判明した要確認の 13 件のうち、決定から導ける 4 件 (char と wchar_t の両方で使う定数の分割、個数の上限の対象外、`_Countof` の判定条件、終端の 1 を表す定数の廃止) は下書きの案のままとし、残る 9 件を Q-026 から Q-034 として追記しました (版 6) |
| 2026-12-16 08:19 | 版 6 の回答の検証と第 1 ゲートの再通過 | Q-026 から Q-034 はすべて A (推奨) で、補足はありませんでした (2026-12-16 08:18:35 JST 保存)。解決済みとし、LADR-002、006、007、010 に反映しました。全観点に根拠があり、未解決の質問がないため第 1 ゲートを再通過とし、版 7 を合意版にしました。最終仕様への反映 (付録 A から `ARGPARSER_USAGE_SHORT_NAME_WIDTH` を外す、`_BYTES` の 26 件と `POTR_PKT_OFF_PAYLOAD_LEN` を加える、検査の除外を加えるなど) を、下書きを作った Fable に依頼しました |
| 2026-12-16 08:23 | 最終仕様の仕上げと版 8 の質問 | Fable が Q-026 から Q-034 の回答を最終仕様に反映しました (付録 A は 144 件から 171 件)。`_BYTES` を `_SIZE` に替えると `_BUFFER_SIZE` になる定数が 3 件あり、名前が一意に決まらないため、版 8 の質問 (Q-035、Q-036) にしました。最終仕様には推奨案を仮に記載しています。`POTR_PACKET_PAYLOAD_LEN_OFFSET` は、Q-029 で決めた欄の名前の定義元のため、同じ欄の名前 `POTR_PACKET_PAYLOAD_SIZE_OFFSET` に改める行を加えました |
| 2026-12-16 08:32 | 版 8 の回答の検証と第 2 ゲートの依頼 | Q-035 と Q-036 はどちらも A (推奨) で、補足はありませんでした (2026-12-16 08:31:58 JST 保存)。最終仕様の記載と一致するため、最終仕様は変えません。LADR-002 に反映し、第 1 ゲートを再通過として版 9 を合意版にしました。最終仕様の承認 (第 2 ゲート) を依頼します |
| 2026-12-16 08:35 | 第 2 ゲートの通過 | ユーザーが「char 配列の容量の最終仕様を承認します。現在実施中の作業後に進めてください。」と回答しました。第 2 ゲートを通過とし、作業 WBS のフェーズ 4 を最終仕様の案のとおりに具体化しました。着手は、実施中のほかの作業の完了後です |
| 2026-12-16 10:03 | 実施の着手 | porter の通信記録の 4.4 と 4.5 の実装を終え、残りは CI の待ちだけになったため、4.1 (規範の改定) に着手しました。コーディング規範の R7 の追加と関連する節の変更を kiro-cli に委譲しました |
| 2026-12-16 10:15 | 4.2 の完了と版 10 の質問 | kiro-cli から機械検査のスクリプトとテストを受け取り、確認しました。変更前のツリーの検出件数と最終仕様の件数の差は、すべて理由が分かりました (別案件で増えた行と、仕様の収集コマンドの漏れ)。付録 A にない定数のうち、名前が一意に決まらない 3 点を版 10 の質問 (Q-037 から Q-039) にしました。回答を待つ間に 4.3 に進みます |
| 2026-12-16 10:19 | 4.3 の実装と 4.4 の着手 | kiro-cli から `CPLAT_COUNTOF` を受け取り、`extern "C++"` で囲む修正を加えてコミットしました (cplat)。MSVC の確認が残るため 4.3 は要注意とし、4.4 に進みます |
| 2026-12-16 10:26 | 4.4 の完了と 4.5 の着手 | Windows 側のセッションから変更前の出力を受け取り、4.4 を完了にしました。4.5 (cplat の非公開の定数と宣言の移行) を kiro-cli に委譲しました |
| 2026-12-16 10:48 | 版 10 の回答の検証と最終仕様の改訂 | Q-037 から Q-039 はすべて A で、補足はありませんでした (2026-12-16 10:46:08 JST 保存)。解決済みとし、LADR-002 に加えました。第 1 ゲートを通過とし、版 11 を合意版にしました。Q-037 の例外の追加を規範とスクリプトに反映しました。最終仕様の例外の表と付録 A を改め、改訂部分の承認を依頼します |
| 2026-12-16 10:53 | 版 11 の改訂部分の承認 | ユーザーが「2 つの最終仕様の改訂部分を承認します。」と回答し、例外の表の 2 個と付録 A の追加の表を加えた最終仕様の改訂部分が承認されました |
| 2026-12-16 15:44 | 4.5 の完了と CI の起動 | kiro-cli の作業をレビューし、cplat の 83 ファイルの改名をコミットしました。WSL の make test は 3068 件すべて合格で、`.warn` は空でした。Windows 専用のソースは CI で確かめます。4.6 に着手しました |
| 2026-12-16 21:35 | 4.6 の実施 | kiro-cli が付録 A の公開の定数 28 個を改名し、`PLATFORM_PATH_WCHAR_COUNT` などの `wchar_t` 用の 3 個を新設しました。cplat 120、porter 17、ルート 20 のファイルを変えました。cplat の `make`、変更したテストのディレクトリ 33 か所 (958 件)、porter (1157 件)、override-sample、string-catalog-sample、struct-meta、process-orchestration-sample の `make test` が成功し、`.warn` は空でした。cplat の `array-size-name` は 215 件から 0 件になりました。レビューで、`CPLAT_DLLMAIN_SYSLOG_MESSAGE_SIZE` のコメント (末尾は改行で、終端 NUL は置かない) を直しました。CI 49737541896 の Windows の 1 回目は、cplat の ipcClientTest の 1 件が異常終了しました。4.5 の変更 (改名だけ) と関係がなく、直前の CI で成功していたため、一過性と判断して再実行しました |
| 2026-12-17 00:22 | 4.5 の完了 | CI 49737541896 の Windows のジョブの再実行で、cplat のテスト (Windows 専用のソースと追加したテストを含む) が成功しました。ipcClientTest の異常終了は再発せず、一過性でした。失敗は porter の通信記録のテスト 3 件だけで、root 65ae7aae で修正済みです |
| 2026-12-17 02:19 | 4.6 の完了 | CI 49798069966 (root 65ae7aae) が Windows を含めてすべて成功しました。注釈は GitHub Pages の大きさの警告 (既知) だけで、警告のまとめのアーティファクトはありません |
| 2026-12-17 04:26 | 4.7 の実施 | kiro-cli が付録 C の cplat の行 (引数とメンバー) と、`cplat_hashtable_*_with_key_length` の 11 関数の `*_with_key_size` への改名を行いました。cplat 149、porter 10、ルート 15 のファイルを変えました。cplat の `make`、テスト ディレクトリ 20 か所 (exportTest を含む)、porter、process-orchestration-sample、string-catalog-sample、struct-meta の `make test` が成功し、`.warn` は空でした。公開ヘッダーの `param-suffix` は 25 件から 0 件になりました。レビューで、改名で崩れた `@param` の説明の桁を元の桁に戻しました (コメントだけ)。Windows は CI で確かめます。4.8 に着手しました |
| 2026-12-17 09:00 | 4.8 の実施 | kiro-cli が cplat の非公開の引数とメンバーを改名しました (89 ファイル)。`length`、`_length`、`_bytes` はすべて改め、`len` は送受信のバイト数など、バイト列の大きさの分だけ `_size` に改めました。`param-suffix` は 211 件から 0 件になりました。cplat の `make` と、変更したテストのディレクトリの `make test` が成功し、`.warn` は空でした。公開ヘッダーと mock のヘッダーは変わらないため、利用側のビルドは不要です。Windows は CI で確かめます。4.9 に着手しました |
| 2026-12-17 10:05 | 4.7 の完了 | CI 49884458705 (root 31af4737) が Windows を含めてすべて成功しました。注釈は GitHub Pages の大きさの警告 (既知) だけで、警告のまとめのアーティファクトはありません |
| 2026-12-17 12:18 | 4.9 の実施 | kiro-cli が porter の定数 (付録 A の 28 個と `kPacketEstimateSize`)、公開の `len` と `payload_len` (`size`、`payload_size`)、非公開の引数とメンバーを改名しました (134 ファイル)。`param-suffix`、`constant-suffix`、`array-size-name`、`capacity-constant` は 0 件になりました。容量の引数に定数を渡す呼び出しのうち、配列が見える `porter_spec.h` の 4 件と並行処理テストの 5 件、`trace_monitor.c` の 2 件は `sizeof` に改め、`reason` がポインターの 4 件は例外の注記を書きました (4.11 の分を前倒し)。`make` と `make test` が成功し、`.warn` は空でした。レビューで、最終仕様の「終端を置かない領域」の PEM の 2 個が、関数の中の配列ではなく `potr_auth.c` の中だけで使う構造体のメンバーと分かりました。kiro-cli は例外の注記で済ませていましたが、ファイルの外に見えない構造体で ABI に影響しないため、最終仕様どおりに `_SIZE` の配列と終端 NUL に改め、増えた大きさを明示のパディングで埋めました (potrAuthTest 成功、`.warn` は空)。Windows は CI で確かめます。4.10 に着手しました |
| 2026-12-17 12:54 | 4.10 の実施 | kiro-cli が struct-meta (14)、string-catalog-sample (8)、process-orchestration-sample (4)、override-sample (2)、framework/testfw (2) のファイルを改名しました。付録 A の定数 18 個、`catalog.h` の `length` → `text_len`、非公開の引数とメンバーです。struct-meta の `signed_bytes` などのバイト配列のメンバーは、`kBytesField` の扱いに合わせて `*_byte_array` に改めました。`wide_buf` 用に `kReadChunkWcharCount` を新設しました。4.11 の 3 種別を除く検出は 0 件で、各 app の `make` と `make test` が成功し、`.warn` は空でした。CI は 2 本が実行中のため、`[skip ci]` でコミットし、Windows は 4.11 の後の CI で確かめます。4.11 に着手しました |
| 2026-12-17 15:06 | 4.8 の完了 | CI 49937032550 (root 7aefa5b9) は、Windows のビルドとテストが成功しました。続くスクリプトのテストの途中で、ジョブの上限の 6 時間に達して打ち切られました。ビルドが前回の約 4 時間 5 分から約 4 時間 47 分に延びたためです (cplat の全ソースの再ビルド)。4.8 の変更は C のソースだけで、スクリプトのテストは 4.9 の CI でも実行するため、4.8 は完了とします。Linux の 3 ジョブと文書は成功し、注釈は打ち切りの 2 件だけで、警告のまとめのアーティファクトはありません |
| 2026-12-17 18:19 | 4.9 の完了 | CI 49966541317 (root 256ea644) は、Windows (ビルド約 3 時間 32 分、スクリプトのテストまで成功)、ol8、ol9、文書が成功しました。ol10 は cplat の `ipcClientTest.ClientOpenLockCreateFailure` が `CPLAT_ABORT: local lock を破棄できません` で異常終了し、以降の app のテストが飛ばされました。4.9 は cplat を変更しておらず、porter は ol8 と ol9 で成功しているため、4.9 は完了とします。この異常終了は cplat 行バッファーの案件の BL-001 の再発で、別に調べます。注釈は終了コードの 1 件だけで、警告のまとめのアーティファクトはありません |
| 2026-12-17 19:15 | 4.11 の実施 | kiro-cli が、要素数の割り算 267 件を `CPLAT_COUNTOF` に置き換え、`size-minus-one`、`array-size-expression`、`capacity-constant`、`wchar-count-name` を定数の新設、`sizeof`、理由付きの例外の注記 (5 件、9 か所) で解消しました (cplat 70、porter 16、testfw 3、ルート 10 ファイル)。ワークスペース全体の機械検査は終了コード 0 になりました。C で `CPLAT_COUNTOF` を使い始めたことで、GCC と Clang の配列の検査の無名の構造体に末尾の詰め物が入り、`-Wpadded` が出ました。ビット フィールドの幅を `int` の全ビットにして解消しました (ポインターを渡すとコンパイル エラーになることは確認済み)。cplat、porter、string-catalog-sample、struct-meta、override-sample、process-orchestration-sample の `make` が成功し、内容のある `.warn` はありません。kiro-cli による各 app の `make test` (cplat 1230 件、porter 1159 件ほか) はすべて成功しました。Windows は CI で確かめます |
| 2026-12-17 19:17 | 4.11 のコミットと 4.12 の着手 | 4.11 をコミットし (root 9482ce10)、CI で 4.10 と 4.11 の Windows を確かめます。4.12 (文書の更新) を kiro-cli に委譲しました (`--trust-all-tools` で起動) |
| 2026-12-17 19:20 | 4.12 の完了 | 表の大半は先行の作業で更新済みでした。kiro-cli が、cplat の規範に「配列の要素数」の節と空白区切り行解析の例の定数、`api-cheatsheet.md` に `CPLAT_COUNTOF` の行を加え、ワークスペースの規範と porter の規範の例に残っていた `payload_len` と `len` を改めました (4 ファイル)。A-3 の旧名の検索 (付録 A と付録 C の公開の旧名、217 個) では、第一者の Markdown とコードと生成器に旧名は残っていません。非公開のコードには、`src_len` などの引数と、cplat の hashtable の非公開の関数 `hashtable_entry_key_length` などが残っています。関数の名前は最終仕様の改名の対象外のため、残課題 BL-001 に記録しました。`text_style_jp.py` の指摘はありません |
| 2026-12-17 19:37 | 4.13 と 4.14 の着手 | ユーザーが全体の検証の実施を承認しました。WSL で、変更した app (framework/testfw、cplat、porter、string-catalog-sample、struct-meta、override-sample、process-orchestration-sample) の `make` と `make test` を直列で始めました。Windows 側のセッションに 4.14 を依頼しました。A-2 (機械検査の終了コード 0、例外の注記はすべて理由付き)、A-8 (検査のテスト 51 件成功) を確かめました。A-4 は、Linux (GCC) と Windows (MSVC、ルート 02eb9757) の両方で、変更前と変更後の出力 51 行が一致しました。A-7 の MSVC の C++ は、配列で `count=5`、ポインターでコンパイル エラー (C2672) でした。最初の指示に `/utf-8` がなく、日本語のコメントの読み違えで 2 回ともエラーになったため、`/utf-8` を加えて再実行した結果です |
| 2026-12-17 20:24 | 4.14 の中断 | Windows 側のセッションで、framework/testfw (16 件) と process-orchestration-sample (37 件) は成功しました。cplat の mock_cplat の 57 ファイルが、MSVC の仮想メモリの不足 (C3859、C1076) でコンパイルできませんでした。後続の 4 つの app は、古い libmock_cplat とリンクしたため `*_with_key_size` の 11 件が未解決になりました。同じマシンの WSL で 4.13 の全体テストが動いており、メモリを取り合ったと判断しました。WSL の 4.13 の完了後に、cplat から override-sample までを再実行します。内容のある `.warn` はありません |
| 2026-12-18 00:17 | 4.13 の完了と 4.14 の再依頼 | WSL で、framework/testfw (275 秒)、cplat (11401 秒)、porter (4460 秒)、string-catalog-sample、struct-meta、override-sample、process-orchestration-sample の `make` と `make test` がすべて終了コード 0 で、内容のある `.warn` はありませんでした。Windows 側のセッションに、cplat から override-sample までの直列の再実行を依頼しました |
| 2026-12-18 01:05 | 4.11 の CI の成功 | CI 50029481440 (ルート 9482ce10) で、Windows と Linux (ol8、ol9、ol10) のビルドとテスト、文書、生成物の検証がすべて成功しました。`*-warns` のアーティファクトはなく、注釈は GitHub Pages のアーティファクトが 1 GB を超える既知の警告だけです (cplat の scan-fields の案件で記録済み)。4.3、4.10、4.11 の未確認事項が解消したため、完了にしました |
| 2026-12-18 06:07 | 4.14 の完了と 4.15 の着手 | Windows 側のセッションで、cplat (2901 件、成功 2898、警告 3)、porter (1169 件)、string-catalog-sample (68 件)、struct-meta (133 件)、override-sample (17 件) の `make` と `make test` がすべて成功しました。WSL のページ キャッシュを捨ててメモリを空けたため、C3859 と C1076 は再発しませんでした。前回の framework/testfw (16 件) と process-orchestration-sample (37 件) と合わせて 7 か所すべて成功で、内容のある `.warn` はありません。cplat の警告 3 件は、`accountLsaLogonFailureTest` のパラメーターの型に `PrintTo()` がないことを知らせる GoogleTest の表示で、失敗ではありません。このテストは今回の案件で変更していません。4.15 に着手しました |
| 2026-12-18 06:08 | 4.15 の完了 | 反映計画の 8 項目を確かめました。ワークスペースの規範の R7 (検証を含む) と「出力引数」と「マクロ」、`compiler.h` の Doxygen と `compiler.md`、cplat の `api-cheatsheet.md` と規範、パスを受け取る領域の規則は、先行の作業で反映済みでした。`check-coding-guideline` スキルの手順に `check_c_string_size.py` がなかったため、正本 (`app/general/.agents/skills/check-coding-guideline/SKILL.md`) に加えました。4.16 に着手しました |
| 2026-12-18 06:30 | 4.16 の照合 | A-2 (機械検査の終了コード 0、例外の注記 12 件はすべて理由付き) と A-8 (51 件成功) を再実行で確かめました。A-1、A-3、A-5 は kiro-cli (`--trust-all-tools` で起動) が照合しました。A-1 は付録 A の新名がすべて定義場所にあり、改名しない定数も残っていて合格です。A-3 は付録 A の旧名 173 種類と付録 C の公開の旧名が 0 件で合格です。porter の `packet.c` の `static_assert` のメッセージに残っていた `payload_len` は、`payload_size` に直しました。A-5 では、porter の 2 件に値の `static_assert` と境界のテストがなかったため、`static_assert` 2 件と、PEM の境界の行が 128 [byte] なら受け付け 129 [byte] なら拒否するテスト `credentials_accept_pem_boundary_line_up_to_line_head_max_len` を加えました (porter の potrAuthTest 81 件成功、`.warn` は空)。ラベルの長さの上限 (64) は、許可するラベルの一覧 (最長 21 [byte]) の照合が先に拒否するため、外から境界を確かめられません。値の `static_assert` で確かめます。`SESSION_WINDOWS_ID` の境界のテストは Windows 専用で、4.14 で成功しています。最終仕様の「4 件とも関数の中の配列」は、porter の 2 件が `potr_auth.c` の中だけの構造体のメンバーであることと合いませんが、ABI に影響しないことを 2026-12-17 12:18 に記録済みです。簡易 ADR の決定と実装に食い違いはありません。4.17 に着手しました |
| 2026-12-18 06:33 | 4.17 の完了 | この案件の残課題一覧を整理済みにしました (BL-001 は非公開の名前に残る旧来の長さの名前、BL-002 は Windows の `accountLsaLogonFailureTest` の `PrintTo()` の警告)。起点の残課題一覧 `261214-char-array-size-backlog.md` の BL-001 を「対応済み」にしました。4.16 で porter に加えた変更の Windows は次の CI で確かめます。第 3 ゲートは、ほかの案件とまとめて提示します |
| 2026-12-21 03:21 | CI の確認 | 4.16 の porter の変更を含む CI (ルート 1cc689fb) の Windows のジョブが成功したため、4.16 を完了にした |
| 2026-12-26 15:31 | 成果物の承認 (第 3 ゲート) | ユーザーが対話で「成果を承認します。」と回答し、24 件をまとめて承認した。案件を完了とした |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。

### 規範の改定 (WBS 4.1、2026-12-16 10:05)

`app/general/docs/coding-guideline.md` に R7 (文字列の大きさを名前で表す) を加え、最終仕様の「既存の節の変更」の 9 行 (R3、R4、R5、R6、適用範囲、「マクロ」の「命名」の 2 行、「出力引数」、その「検証」) を反映しました。R7 には、定数の名前の末尾の語、文字列以外への適用と例外 (5 つ)、配列の宣言、終端の式の置き場所、長さの検査、コメントの定型、OS の定数に 1 を足す宣言、容量を引数に渡す書き方、要素数を求めるマクロ、適用範囲、検証 (検出種別と例外の注記) を載せました。`text_style_jp.py` の指摘はありません。差分はこのセッションで確認しました。

### 機械検査の追加 (WBS 4.2、2026-12-16 10:15)

`app/general/bin/check_c_string_size.py` と `app/general/bin_test/test_check_c_string_size.py` (51 件) を作りました。テストは全件成功し、`app/general/bin_test` の全体 (251 件) も成功しました。全体の検査は約 11 秒です。外部由来の配布物 (`framework/testfw/gtest`、`framework/docsfw/bin_internal/modules/LibDeflate`) は、第一者のコードではないため対象から外しています。

変更前のツリーの検出件数と、最終仕様との対応:

| 種別 | 検出 | 最終仕様との対応 |
| --- | --- | --- |
| `array-size-expression` | 41 | 付録 B の宣言 26 件とテストの 15 件で一致。うち `trace_file.c:302` は付録 B にない新しい宣言 (porter 94171d5) |
| `countof-idiom` | 267 | 付録 D の 263 行に、仕様の収集コマンドが落とした 3 行 (`*size = ...` などで始まる行) と、新しい 1 行 (`trace_recorder.c:461`) を加えた数 |
| `capacity-constant` | 16 | 仕様の 14 件のうち、`porter_spec.h` の Doxygen の例の 4 件はコメントのため検出しない。新しい 6 件 (`trace_monitor.c` の `REASON_SIZE`) がある。Doxygen の例の 4 件は 4.11 で手で直す |
| `constant-suffix` | 99 | 付録 A の旧名で対象の末尾を持つ 74 個のうち 73 個 (残る `SAMPLE_COPY_BUFFER_SIZE` は検査の対象外の提案文書の中)。付録 A にない 8 個がある |
| `size-minus-one`、`array-size-name`、`wchar-count-name`、`param-suffix` | 22、341、27、459 | 最終仕様に件数がない。移行の後に 0 件になることで確かめる |

付録 A に加える定数 (規則から名前が一意に決まるもの):

- `GUID_TEXT_LENGTH` (`app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c`) を `GUID_TEXT_LEN` に改めます。
- `kPacketEstimateBytes` (`app/porter/test/src/libporter/potrFlowControlTest/potrFlowControlN1WidthTest.cc`) を `kPacketEstimateSize` に改めます。

名前が一意に決まらなかった 5 個は Q-037 から Q-039 で決まりました (すべて A)。`POTR_CONFIG_GFIELD_UDP_RECEIVE_BUFFER_SIZE` と `POTR_CONFIG_SFIELD_UDP_RECEIVE_BUFFER_SIZE` は規範の例外の表とスクリプトの許可の一覧に加え (テスト 51 件が成功)、`kBytes` などは `kBytesField` などに、`kReadBufferSize` は `kReadChunkSize` に改めます (4.10)。最終仕様の付録 A に「付録の作成の後に見つかった定数」の表を加えました。

### CPLAT_COUNTOF の追加 (WBS 4.3、2026-12-16 10:19)

`app/cplat/prod/include/cplat/base/compiler.h` に `CPLAT_COUNTOF` を加え、`compiler.md` に節を加えました。`compilerTest` (4 件) が成功し、`.warn` は空です。C++ の関数テンプレートは、利用側が `extern "C"` のブロックの中で取り込んでもコンパイルできるよう、`extern "C++"` で囲みました (レビューで加えた修正。`extern "C"` の中で取り込む C++ のソースがコンパイルできることを確かめました)。

使い捨ての確認用ソースで、ポインターを渡した場合を確かめました (GCC 8.5.0)。

| 処理系とオプション | 配列 | ポインター |
| --- | --- | --- |
| GCC の C、`-std=c11` | 成功 (`-Wall -Wextra -Werror`) | コンパイル エラー (ビット フィールドの幅が負) |
| GCC の C、`-std=gnu17` | 成功 | コンパイル エラー (同上) |
| GCC の C++、`-std=c++17` | 成功 | コンパイル エラー (`cplat_countof_helper(int*&)` に適合する関数がない) |

配列では、`static_assert`、`enum`、配列の要素数、`static const` の初期化子に使えることも確かめました。clang はこの環境にないため確かめていません。`_Countof` の根拠は WG14 の N3550 (2025-05-02 の C2y の作業文書) です。GCC 8 には `_Countof` がないため、この経路はコンパイルしていません。MSVC の確認は 4.14 で行います。

### 変更前の配置の記録 (WBS 4.4、2026-12-16 10:24)

使い捨ての確認用プログラム (変更前の名前の版と変更後の名前の版) を、セッションの一時ディレクトリに作りました。リポジトリには置きません。対象は、公開の構造体 8 個 (改名する定数を配列の要素数に使うもの 1 個、メンバーの名前を改めるもの 7 個)、メンバー 14 個、公開の定数 30 個 (付録 A の公開の 29 個と、新設する `PLATFORM_PATH_WCHAR_COUNT` の元の値) です。出力の見出しは通し番号です。

- Linux (GCC 8.5.0、`gnu17`): 変更前の出力 51 行を得ました。警告とエラーはありません。
- Windows (MSVC 19.50.35724、`/std:c11`): Windows 側のセッションが、ルート e0c11812 (cplat 4d499afe、porter 662f4e87) で変更前の出力 51 行を得ました。警告とエラーはありません。
- `shared_lib_lifecycle.h` は `DllMain` などを定義するため、定数の `#define` 行だけを抜き出して使います。
