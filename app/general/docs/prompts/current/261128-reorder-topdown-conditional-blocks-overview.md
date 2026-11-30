<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-11-30 07:22:30 JST
最終更新エージェント: agy (セッション ID: 2eff9267-6758-4ea4-a08a-f60aa72a44e2)
稼働 OS: Linux (WSL)
上流文書: `../past/261125-topdown-function-order-backlog.md` (対策元の残課題一覧: BL-006、関連 BL-004)。削除されている場合があります。
下流文書: `261128-reorder-topdown-conditional-blocks-discussion.md` (検討用 Markdown)、`261128-reorder-topdown-conditional-blocks-lightadr.md` (簡易 ADR)、`261128-reorder-topdown-conditional-blocks-design.md` (最終仕様)、`261128-reorder-topdown-conditional-blocks-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261128 トップ ダウン条件分岐の扱い修正 全体管理

ファイル名: `261128-reorder-topdown-conditional-blocks-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261128-reorder-topdown-conditional-blocks-discussion.md`) に、決定事項は簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: `261128-reorder-topdown-conditional-blocks`

検討用 Markdown の版: 1

状態: 最終仕様の承認待ち

## 作業 WBS と進捗管理

この案件の作業 WBS です。対策元の残課題一覧 (`../past/261125-topdown-function-order-backlog.md`) の BL-006 (優先度 高) および BL-004 (優先度 中) を対象とし、さらに現行 `app/cplat` に残存する混在分岐 2 ファイルの分離までを含めて進めます。  
小項目 (末端項目) 1 件ごとに、着手直前 (🔄 への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態再判定) に都度この文書を更新します。決定事項は簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) に記録し、見送り事項や範囲外の気付きは残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) に追記します。あわせて、対策元 `../past/261125-topdown-function-order-backlog.md` の状態と経緯も進行に応じて随時更新します。

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (`app/general/bin/reorder_c_topdown.py`・`app/general/bin/check_c_topdown.py`・`app/general/bin_test/` の実装確認、一時ディレクトリでの最小再現と GCC 構文確認、現行 `app/*/prod/` 259 ファイルの混在分岐件数の実測、および対策元 `../past/261125-topdown-function-order-backlog.md` の BL-006・BL-004 の状態更新)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 ([Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) 〜 [Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件))、初期の簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`)、および残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (ターン 1: Q-001 〜 Q-007 の回答を受領し、回答者 Tetsuo Honda・回答日時 2026-11-30 07:13:27 JST・検証結果を記録)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) への決定事項の反映、WBS の見直し (対策元 `../past/261125-topdown-function-order-backlog.md` への合意方針の反映、および `app/cplat` 並行案件 `261129-clock-time-types` の変更状況を踏まえた 2 段階手順の組み込み)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答またはユーザーの明示的な指示との一致を確認し、懸念がないことをもってフェーズ 2 へ着手)
- 🔄 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261128-reorder-topdown-conditional-blocks-design.md` の作成 (対策元 `../past/261125-topdown-function-order-backlog.md` への確定方針・状態の反映)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - 🔄 3.3. 対話セッションにおける最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) の承認の受付 (第 2 ゲート: 作業着手の合意) ← **CURRENT**
- ⏸️ 4. 承認された最終仕様に従った作業の実施
    - ⏸️ 4.1. 第 1 段 (`app/general`): `app/general/bin/check_c_topdown.py` の改修 (前処理分岐木構築・範囲分割ロジックの移設と、ファイル全体分岐の各分岐独立評価による BL-004 解消)
    - ⏸️ 4.2. 第 1 段 (`app/general`): `app/general/bin/reorder_c_topdown.py` の改修 (`check_c_topdown.py` の分岐木ロジック共有、部分分岐の混在検出・`Unsupported` 停止、および `--verify` への順序検査追加による BL-006 解消)
    - ⏸️ 4.3. 第 1 段 (`app/general`): 単体テスト (`app/general/bin_test/test_check_c_topdown.py`・`app/general/bin_test/test_reorder_c_topdown.py`) への 6 パターン追加・更新
    - ⏸️ 4.4. 第 1 段 (`app/general`): 正本ドキュメント (`app/general/docs/coding-guideline.md`) およびコード コメントへの永続的知見の反映、`text_style_jp.py` による整形確認
    - ⏸️ 4.5. 第 1 段 (`app/general`): 局所検証 (`PYTHONSAFEPATH=1` 付き `make bin-test BIN_TEST_ARGS=app/general`、`check-python-import-path.py`、全対象 `check_c_topdown.py` のエラー 0 件確認、一時ディレクトリでの `gcc` 再現ケース確認)
    - ⏸️ 4.6. 第 2 段 (`app/cplat`): 並行案件 `261129-clock-time-types` 完了・コミット後の `app/cplat/prod/libsrc/cplat/runtime/process.c` と `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` の混在分岐分離
    - ⏸️ 4.7. 第 2 段 (`app/cplat`): `app/cplat` の Linux 側ビルド・単体テストおよび全対象 `check_c_topdown.py`・混在 0 件の再検証 (Windows 側は push 後の CI `build-and-test-windows` で確認)
    - ⏸️ 4.8. 受入条件への適合確認 (全作業の完了確認)
    - ⏸️ 4.9. 簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) の最終確認
    - ⏸️ 4.10. 残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) の再構築と整理、および対策元 `../past/261125-topdown-function-order-backlog.md` の最終状態・経緯の確定
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了)

## 対象と参照資料

対象成果物 (確定):

- `app/general/bin/check_c_topdown.py`
- `app/general/bin/reorder_c_topdown.py`
- `app/general/bin_test/test_check_c_topdown.py`
- `app/general/bin_test/test_reorder_c_topdown.py`
- `app/general/docs/coding-guideline.md`
- `app/cplat/prod/libsrc/cplat/runtime/process.c` (第 2 段: `261129-clock-time-types` 完了後に着手)
- `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` (第 2 段: `261129-clock-time-types` 完了後に着手)

今回の対象範囲 (確定):

- `../past/261125-topdown-function-order-backlog.md` の BL-006 (`reorder_c_topdown.py` の部分条件分岐混在時の停止と、`--verify` への非関数要素順序検査の追加) の解消
- `../past/261125-topdown-function-order-backlog.md` の BL-004 (`check_c_topdown.py` への分岐木ロジック共有と、ファイル全体を囲む 1 つの分岐の各分岐独立評価) の解消
- `app/general/docs/coding-guideline.md` の仕様更新と、現行 `app/cplat` 残存 2 ファイル (`process.c`・`sym_loader_resolve.c`) の混在分岐分離

書き込み可能な検討文書 (フェーズ 1 の範囲):

- この文書 (`261128-reorder-topdown-conditional-blocks-overview.md`)
- 検討用 Markdown (`261128-reorder-topdown-conditional-blocks-discussion.md`)
- 簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`)
- 残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`)
- 対策元の残課題一覧 (`../past/261125-topdown-function-order-backlog.md` のメタ情報と BL-006・BL-004 の状態および継続作業での経緯と対処のみ)

参照資料と版:

- `AGENTS.md` (リポジトリ ルート、2026-11-30 時点のワーク ツリー)
- `app/general/AGENTS.md` (2026-11-30 時点のワーク ツリー)
- `.agents/skills/agree-before-implement/SKILL.md` (2026-11-29 更新版、`app/general/.agents/skills/agree-before-implement/SKILL.md` と一致)
- `framework/docsfw/docs/japanese-technical-writing-guideline.md` (2026-11-28 時点のワーク ツリー)
- `app/general/docs/coding-guideline.md` (`## 関数の記載順と前方宣言` 節、441〜633 行目、2026-11-30 時点のワーク ツリー)
- `app/general/docs/prompts/past/261125-topdown-function-order-backlog.md` (BL-004、BL-006、2026-11-30 更新版)
- `app/general/docs/prompts/past/261125-topdown-function-order-design.md` (2026-11-25 改訂版)
- `app/general/bin/reorder_c_topdown.py` (全 613 行、2026-11-30 時点)
- `app/general/bin/check_c_topdown.py` (全 483 行、2026-11-30 時点)
- `app/general/bin_test/test_reorder_c_topdown.py` (全 566 行、18 テスト、2026-11-28 時点)
- `app/general/bin_test/test_check_c_topdown.py` (全 520 行、23 テスト、2026-11-28 時点)
- `.github/workflows/ci.yml` (`build-and-test-windows` ジョブの `make bin-test` 定義、604〜616 行目)
- `app/cplat/docs/prompts/current/` の clock-time-types 案件 (`261127-clock-time-types-backlog.md` ほか。並行案件の進行状況確認、2026-11-30 時点、WBS 4.2 実装中)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 初期依頼 ([LADR-001](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-001-継続案件の立ち上げと前提合意による進行方針))、[Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) (案 A)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) (案 A) |
| 範囲・境界 | 確認済み | [Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) (案 A)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) (案 A)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) (案 B) |
| 入力・根拠 | 確認済み | `reorder_c_topdown.py`、`check_c_topdown.py`、両単体テスト、`coding-guideline.md`、`../past/261125-topdown-function-order-backlog.md`、一時ディレクトリでの最小再現結果、現行 `app/*/prod/` 259 ファイルの実測結果、`git -C app/cplat status` による並行案件の変更状況を確認済み |
| 整合性・依存関係 | 確認済み | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) (案 A)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) (案 A)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) (案 B: 並行案件 `261129-clock-time-types` 完了後に第 2 段として着手) |
| 実現性・例外 | 確認済み | [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) (案 A)、[Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) (案 A)、[Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) (案 A) |
| 受入条件・検証 | 確認済み | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) (案 A)、[Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い) (案 A)、[Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件) (案 A、`app/cplat` ビルド・単体テストを含む) |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。Q-ID には検討用 Markdown の該当見出しへのリンクを設けます。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) | 混在する条件付きコンパイル分岐を検出したときの `reorder_c_topdown.py` の基本動作 | 解決済み | [Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界)、[Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) | [LADR-002](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-002-部分条件分岐における混在判定と停止動作) |
| [Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) | 混在と判定する非関数要素と入れ子分岐の境界 | 解決済み | [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) | [LADR-002](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-002-部分条件分岐における混在判定と停止動作) |
| [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) | `--verify` への順序検査の追加と書き換え後コンパイル確認の役割分担 | 解決済み | [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作)、[Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い) | [LADR-003](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-003---verify-への順序検査追加とコンパイル確認との役割分担) |
| [Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) | BL-004 を本案件で同時に扱うか | 解決済み | [Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い)、[Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い)、[Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件) | [LADR-004](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-004-bl-004-の同時対応と-check_c_topdownpy-への分岐木共有) |
| [Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) | コーディング規範の更新範囲と現行 `app/cplat` 残存 2 ファイルの扱い | 解決済み | [Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) | [LADR-005](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-005-コーディング規範の更新と-appcplat-残存-2-ファイルの分離) |
| [Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い) | 単体テストの追加範囲とコンパイル確認の扱い | 解決済み | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) | [LADR-006](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-006-単体テストの追加範囲と外部コンパイラ非依存の方針) |
| [Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件) | Windows 側の検証方法と完了条件 | 解決済み | [Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) | [LADR-007](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-007-linuxwindows-の検証方法と完了条件) |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261128-reorder-topdown-conditional-blocks-design.md` (作成・整合確認済み、第 2 ゲート承認待ち)

検討用 Markdown の合意版 (第 1 ゲート): 版 1 (2026-11-30 確定)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認

更新予定の成果物: `app/general/bin/check_c_topdown.py`、`app/general/bin/reorder_c_topdown.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/bin_test/test_reorder_c_topdown.py`、`app/general/docs/coding-guideline.md`、および第 2 段 (`261129-clock-time-types` 完了後) の `app/cplat/prod/libsrc/cplat/runtime/process.c`・`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c`

受入条件: 1) `reorder_c_topdown.py` が混在部分分岐を無変更・終了コード 1 で停止し、`--verify` が非関数要素の後退・相対順序逆転を検出すること、2) `check_c_topdown.py` が全対象ファイルでエラー 0 件・警告 0 件となること、3) `PYTHONSAFEPATH=1` 付き `make bin-test BIN_TEST_ARGS=app/general`・`check-python-import-path.py`・一時ディレクトリでの `gcc` 再現確認に合格すること、4) `coding-guideline.md` が新仕様と一致し `text_style_jp.py` に合格すること、5) 第 2 段で `app/cplat` 2 ファイルの混在分岐を分離し Linux ビルド・単体テストおよび全対象混在 0 件を確認すること、6) ユーザー指示による push 後の GitHub Actions CI (`build-and-test-windows`) が成功すること

## 経緯

案件の進行上の出来事を、発生順に末尾へ追記します。個々の決定の内容は簡易 ADR に記載し、ここには出来事と参照先だけを記載します。

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-28 08:38 | 案件の開始 | `../past/261125-topdown-function-order-backlog.md` の BL-006 (および関連 BL-004) の継続案件として事前調査と最小再現を実施し、全体管理文書、検討用 Markdown (版 1、Q-001 〜 Q-007)、初期の簡易 ADR ([LADR-001](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-001-継続案件の立ち上げと前提合意による進行方針))、残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) を作成。対策元 `../past/261125-topdown-function-order-backlog.md` の BL-006・BL-004 を検討中へ更新し、WBS 1.3 (ユーザー回答の受付) で停止 |
| 2026-11-30 07:19 | 版 1 回答の記録・検証と WBS 見直し | Tetsuo Honda 氏の回答 (2026-11-30 07:13:27 JST、Q-001 A・Q-002 A・Q-003 A・Q-004 A・Q-005 B・Q-006 A・Q-007 A) を検討用 Markdown へ記録・検証し、簡易 ADR ([LADR-002](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-002-部分条件分岐における混在判定と停止動作) 〜 [LADR-007](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-007-linuxwindows-の検証方法と完了条件))、残課題一覧、対策元 backlog へ反映。`app/cplat` 並行案件 `261129-clock-time-types` による `process.c`・`sym_loader_resolve.c` 変更中を確認し、2 段階の作業 WBS へ見直し |
| 2026-11-30 07:21 | 第 1 ゲート通過 | 6 観点すべて確認済み、Q-001 〜 Q-007 すべて解決済み、簡易 ADR との一致を確認。検討用 Markdown の合意版を版 1 で確定し、最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) の作成に着手 |
| 2026-11-30 07:22 | 最終仕様の作成と整合確認 | 最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) を作成し、対策元 backlog の BL-004・BL-006 を対応中へ更新。受入条件との整合および `text_style_jp.py` による整形を確認し、WBS 3.3 (第 2 ゲート: 最終仕様の承認待ち) で停止 |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
