<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-04 14:04:00 JST
最終更新エージェント: claude code (Opus 5.5。一括進行の統括 session_01KJc53RVYNGgfcitng7LYAm)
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

検討用 Markdown の版: 2

状態: 完了 (2026-12-04、第 3 ゲート通過。ユーザーが対話で一括進行の 8 案件の成果物を承認)

## 作業 WBS と進捗管理

この案件の作業 WBS です。対策元の残課題一覧 (`../past/261125-topdown-function-order-backlog.md`) の BL-006 (優先度 高) および BL-004 (優先度 中) を対象とし、さらに現行 `app/cplat` に残存する混在分岐 2 ファイルの分離までを含めて進めます。  
小項目 (末端項目) 1 件ごとに、着手直前 (🔁️ への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態再判定) に都度この文書を更新します。決定事項は簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) に記録し、見送り事項や範囲外の気付きは残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) に追記します。あわせて、対策元 `../past/261125-topdown-function-order-backlog.md` の状態と経緯も進行に応じて随時更新します。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (`app/general/bin/reorder_c_topdown.py`・`app/general/bin/check_c_topdown.py`・`app/general/bin_test/` の実装確認、一時ディレクトリでの最小再現と GCC 構文確認、現行 `app/*/prod/` 259 ファイルの混在分岐件数の実測、および対策元 `../past/261125-topdown-function-order-backlog.md` の BL-006・BL-004 の状態更新)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 ([Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) 〜 [Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件))、初期の簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`)、および残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (ターン 1: Q-001 〜 Q-007 の回答を受領し、回答者 Tetsuo Honda・回答日時 2026-11-30 07:13:27 JST・検証結果を記録)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) への決定事項の反映、WBS の見直し (対策元 `../past/261125-topdown-function-order-backlog.md` への合意方針の反映、および `app/cplat` 並行案件 `261129-clock-time-types` の変更状況を踏まえた 2 段階手順の組み込み)
    - ✅ 1.5. Windows 側の変更のマージ後 (ルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`app/cjson` `02d5fab`) の前提の再確認 (対象ファイル・行・件数・ツールの検出結果と最終仕様の照合、一時ディレクトリでの評価規則と順序検査の試作による確認)
    - ✅ 1.6. 追加の確認項目 (版 2: [Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い)、[Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定)) の回答の受付 (回答者 Tetsuo Honda・回答日時 2026-12-01 19:02:06 JST。Q-008 A・Q-009 A、補足なし)
    - ✅ 1.7. 版 2 の回答の検証、簡易 ADR ([LADR-003](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-003---verify-への順序検査追加とコンパイル確認との役割分担)、[LADR-005](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-005-コーディング規範の更新と-appcplat-残存-2-ファイルの分離)) への反映 (一時ディレクトリでの試作による案 A の規則の再確認を含む)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答またはユーザーの明示的な指示との一致を確認し、懸念がないことをもってフェーズ 2 へ着手)
    - ✅ 2.3. 版 2 の全論点に対する未解決事項の解消確認 (第 1 ゲートの再確認: 6 観点すべて確認済み、Q-001 〜 Q-009 すべて解決済み、簡易 ADR の決定と回答の一致を確認)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261128-reorder-topdown-conditional-blocks-design.md` の作成 (対策元 `../past/261125-topdown-function-order-backlog.md` への確定方針・状態の反映)
    - ✅ 3.1a. Windows 側の変更のマージ後の事実に合わせた `261128-reorder-topdown-conditional-blocks-design.md` の改訂 (作業単位 W1 〜 W10 への分割、手順・受入条件・検証コマンド・依存の具体化、未確定の 2 件の明示)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.2a. [Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い)・[Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定) の回答の `261128-reorder-topdown-conditional-blocks-design.md` への反映 (「検査 4」を規則 4a・4b・4c へ確定、「第 2 段の着手条件」を確定、「未確定の事項」の節を削除、W4 の単体テストを 13 件から 17 件へ、W5 の箇条書き D を 5 項目へ、W6 に過去の書き換え 96 ファイルの再検証を追加。`text_style_jp.py` による整形を確認)
    - ✅ 3.3. 対話セッションにおける最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) の承認の受付 (第 2 ゲート: 作業着手の合意。2026-12-02 に対話で承認)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. 第 1 段 W1: `app/general/bin/check_c_topdown.py` の改修 (分岐木の部品の移設と、範囲ごとの独立した評価による BL-004 解消)
    - ✅ 4.2. 第 1 段 W2: `app/general/bin/reorder_c_topdown.py` の改修 (共有部品への切り替え、混在する分岐群の検出と停止、`--verify` の順序検査による BL-006 解消)
    - ✅ 4.3. 第 1 段 W3: `app/general/bin_test/test_check_c_topdown.py` への単体テスト 7 件の追加
    - ✅ 4.4. 第 1 段 W4: `app/general/bin_test/test_reorder_c_topdown.py` への単体テスト 17 件の追加
    - ✅ 4.5. 第 1 段 W5: `app/general/docs/coding-guideline.md` の `### 検証` 節の更新と `text_style_jp.py` による整形確認
    - ✅ 4.6. 第 1 段 W6: 局所検証 (`PYTHONSAFEPATH=1` 付き `make bin-test BIN_TEST_ARGS=app/general`、`check-python-import-path.py`、全対象 `check_c_topdown.py` のエラー 0 件確認、混在の全件確認 2 件、一時ディレクトリでの `gcc` 最小再現確認、過去の書き換え 96 ファイルの `verify_texts` による再検証)
    - ✅ 4.7. 第 2 段 W7: `app/cplat/prod/libsrc/cplat/runtime/process.c` の `NAME_MAX` の補完定義の移動 (着手条件の確認を含む)
    - ✅ 4.8. 第 2 段 W8: `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` の変数 `s_entry_lock_wait_hook` の移動
    - ✅ 4.9. 第 2 段 W9: `app/cplat` の Linux 側ビルド・単体テスト、全対象 `check_c_topdown.py`、混在の全件確認 0 件の再検証
    - ✅ 4.10. 最終確認 W10: ユーザー指示による push 後の CI (`build-and-test-windows` ほか) の確認
    - ✅ 4.11. 受入条件への適合確認 (全作業の完了確認)
    - ✅ 4.12. 簡易 ADR (`261128-reorder-topdown-conditional-blocks-lightadr.md`) の最終確認
    - ✅ 4.13. 残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) の再構築と整理、および対策元 `../past/261125-topdown-function-order-backlog.md` の最終状態・経緯の確定
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了) (2026-12-04、ユーザーが対話で承認)

## 対象と参照資料

対象成果物 (確定):

- `app/general/bin/check_c_topdown.py`
- `app/general/bin/reorder_c_topdown.py`
- `app/general/bin_test/test_check_c_topdown.py`
- `app/general/bin_test/test_reorder_c_topdown.py`
- `app/general/docs/coding-guideline.md`
- `app/cplat/prod/libsrc/cplat/runtime/process.c` (第 2 段: 着手条件を着手の直前に確かめる)
- `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` (第 2 段: 着手条件を着手の直前に確かめる)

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

- `AGENTS.md` (リポジトリ ルート、2026-12-01 時点のワーク ツリー、ルート `d9201f97`)
- `app/general/AGENTS.md` (2026-12-01 時点のワーク ツリー)
- `app/cplat/AGENTS.md` (2026-12-01 時点のワーク ツリー、`app/cplat` `8a6caad2`)
- `.claude/skills/agree-before-implement/SKILL.md` (2026-12-01 時点のワーク ツリー)
- `framework/docsfw/docs/japanese-technical-writing-guideline.md` (2026-11-28 時点のワーク ツリー)
- `app/general/docs/coding-guideline.md` (`## 関数の記載順と前方宣言` 節、480〜671 行目。`### 検証` は 630 行目から。2026-12-01 時点のワーク ツリー)
- `app/general/docs/prompts/past/261125-topdown-function-order-backlog.md` (BL-004、BL-006、2026-11-30 更新版)
- `app/general/docs/prompts/past/261125-topdown-function-order-design.md` (2026-11-25 改訂版)
- `app/general/bin/reorder_c_topdown.py` (全 613 行、2026-12-01 時点。2026-11-30 から変更なし)
- `app/general/bin/check_c_topdown.py` (全 508 行、2026-12-01 時点。`0cea9e3d` で、末尾に `;` のないマクロ呼び出しを要素として区切る処理が加わった)
- `app/general/bin_test/test_reorder_c_topdown.py` (全 566 行、18 テスト、2026-12-01 時点)
- `app/general/bin_test/test_check_c_topdown.py` (全 542 行、24 テスト、2026-12-01 時点)
- `.github/workflows/ci.yml` (`build-and-test-windows` ジョブは 217 行目から。`make bin-test` の定義は 604〜616 行目)
- `app/cplat/docs/prompts/current/` の clock-time-types 案件 (`261129-clock-time-types-overview.md` ほか。並行案件の進行状況確認、2026-12-01 時点、実装のコミットと CI の成功まで完了し、第 3 ゲートの手前)
- `app/cplat/docs/prompts/current/261130-cplat-account-session-overview.md` (2026-12-01 時点、保留中。対象に `runtime/process.c` を含む)
- `app/cplat/prod/libsrc/cplat/runtime/process.c` (全 2402 行)、`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` (全 689 行)。いずれも `app/cplat` `8a6caad2` 時点

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 初期依頼 ([LADR-001](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-001-継続案件の立ち上げと前提合意による進行方針))、[Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) (案 A)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) (案 A) |
| 範囲・境界 | 確認済み | [Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) (案 A)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) (案 A)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) (案 B) |
| 入力・根拠 | 確認済み | `reorder_c_topdown.py`、`check_c_topdown.py`、両単体テスト、`coding-guideline.md`、`../past/261125-topdown-function-order-backlog.md`、一時ディレクトリでの最小再現結果、現行 `app/*/prod/` 268 ファイルの実測結果 (2026-12-01 再測)、`git -C app/cplat status` による並行案件の変更状況を確認済み |
| 整合性・依存関係 | 確認済み | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) (案 A)、[Q-004](261128-reorder-topdown-conditional-blocks-discussion.md#q-004-bl-004-を本案件で同時に扱うか) (案 A)、[Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い) (案 B: `app/cplat` の 2 ファイルの分離を第 2 段として実施)、[Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定) (案 A: 並行案件の実装のコミットと CI の成功、および対象 2 ファイルに未コミットの変更がないことを着手の直前に確かめる。第 3 ゲートの承認は待たない) |
| 実現性・例外 | 確認済み | [Q-001](261128-reorder-topdown-conditional-blocks-discussion.md#q-001-混在する条件付きコンパイル分岐を検出したときの-reorder_c_topdownpy-の基本動作) (案 A)、[Q-002](261128-reorder-topdown-conditional-blocks-discussion.md#q-002-混在と判定する非関数要素と入れ子分岐の境界) (案 A)、[Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担) (案 A)、[Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い) (案 A: 変数が後ろへ移ることを許容し、変数以外の要素同士の順序、変数同士の順序、変数が前へ移らないことを確かめる。過去の書き換え 96 ファイルが試作ですべて合格) |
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
| [Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い) | `--verify` の相対順序の検査での変数の扱い | 解決済み | [Q-003](261128-reorder-topdown-conditional-blocks-discussion.md#q-003---verify-への順序検査の追加と書き換え後コンパイル確認の役割分担)、[Q-006](261128-reorder-topdown-conditional-blocks-discussion.md#q-006-単体テストの追加範囲とコンパイル確認の扱い) | [LADR-003](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-003---verify-への順序検査追加とコンパイル確認との役割分担) |
| [Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定) | 第 2 段の着手条件における並行案件の完了の判定 | 解決済み | [Q-005](261128-reorder-topdown-conditional-blocks-discussion.md#q-005-コーディング規範の更新範囲と現行-appcplat-残存-2-ファイルの扱い)、[Q-007](261128-reorder-topdown-conditional-blocks-discussion.md#q-007-windows-側の検証方法と完了条件) | [LADR-005](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-005-コーディング規範の更新と-appcplat-残存-2-ファイルの分離) |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261128-reorder-topdown-conditional-blocks-design.md` (2026-12-01 に Windows 側の変更のマージ後の事実へ合わせて改訂し、Q-008・Q-009 の回答を反映済み。2026-12-02 に対話で承認)

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (2026-12-01 確定。Q-001 〜 Q-009 がすべて解決済み。版 1 は 2026-11-30 に確定)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-01 19:40 改訂版 (2026-12-02、対話で承認)

更新予定の成果物: `app/general/bin/check_c_topdown.py`、`app/general/bin/reorder_c_topdown.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/bin_test/test_reorder_c_topdown.py`、`app/general/docs/coding-guideline.md`、および第 2 段 (着手条件を着手の直前に確かめる) の `app/cplat/prod/libsrc/cplat/runtime/process.c`・`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c`

受入条件: 1) `reorder_c_topdown.py` が混在部分分岐を無変更・終了コード 1 で停止し、`--verify` が非関数要素の後退、変数以外の要素同士と変数同士の順序の入れ替わり、変数の前方への移動を検出し、変数が後ろのマクロや型の定義より後ろへ移る書き換えを合格にすること、2) `check_c_topdown.py` が全対象ファイル (2026-12-01 時点で 268 ファイル) でエラー 0 件・警告 0 件となること、3) `PYTHONSAFEPATH=1` 付き `make bin-test BIN_TEST_ARGS=app/general`・`check-python-import-path.py`・一時ディレクトリでの `gcc` 再現確認に合格すること、4) `coding-guideline.md` が新仕様と一致し `text_style_jp.py` に合格すること、5) 第 2 段で `app/cplat` 2 ファイルの混在分岐を分離し Linux ビルド・単体テストおよび全対象混在 0 件を確認すること、6) ユーザー指示による push 後の GitHub Actions CI (`build-and-test-windows`) が成功すること

## 経緯

案件の進行上の出来事を、発生順に末尾へ追記します。個々の決定の内容は簡易 ADR に記載し、ここには出来事と参照先だけを記載します。

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-28 08:38 | 案件の開始 | `../past/261125-topdown-function-order-backlog.md` の BL-006 (および関連 BL-004) の継続案件として事前調査と最小再現を実施し、全体管理文書、検討用 Markdown (版 1、Q-001 〜 Q-007)、初期の簡易 ADR ([LADR-001](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-001-継続案件の立ち上げと前提合意による進行方針))、残課題一覧 (`261128-reorder-topdown-conditional-blocks-backlog.md`) を作成。対策元 `../past/261125-topdown-function-order-backlog.md` の BL-006・BL-004 を検討中へ更新し、WBS 1.3 (ユーザー回答の受付) で停止 |
| 2026-11-30 07:19 | 版 1 回答の記録・検証と WBS 見直し | Tetsuo Honda 氏の回答 (2026-11-30 07:13:27 JST、Q-001 A・Q-002 A・Q-003 A・Q-004 A・Q-005 B・Q-006 A・Q-007 A) を検討用 Markdown へ記録・検証し、簡易 ADR ([LADR-002](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-002-部分条件分岐における混在判定と停止動作) 〜 [LADR-007](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-007-linuxwindows-の検証方法と完了条件))、残課題一覧、対策元 backlog へ反映。`app/cplat` 並行案件 `261129-clock-time-types` による `process.c`・`sym_loader_resolve.c` 変更中を確認し、2 段階の作業 WBS へ見直し |
| 2026-11-30 07:21 | 第 1 ゲート通過 | 6 観点すべて確認済み、Q-001 〜 Q-007 すべて解決済み、簡易 ADR との一致を確認。検討用 Markdown の合意版を版 1 で確定し、最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) の作成に着手 |
| 2026-11-30 07:22 | 最終仕様の作成と整合確認 | 最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) を作成し、対策元 backlog の BL-004・BL-006 を対応中へ更新。受入条件との整合および `text_style_jp.py` による整形を確認し、WBS 3.3 (第 2 ゲート: 最終仕様の承認待ち) で停止 |
| 2026-12-01 16:20 | Windows のマージ後の前提の再確認 | Windows 側の変更のマージ (ルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`app/cjson` `02d5fab`) の後に、最終仕様の前提を現在のソースで確かめた。対象は 259 から 268 ファイルへ増え、混在する分岐群は同じ 2 ファイルで行だけが移動 (`process.c` 998 行目、`sym_loader_resolve.c` 276 行目)、`check_c_topdown.py` の全対象実行は同じエラー 7 件、`check_c_topdown.py` は `0cea9e3d` で 508 行・テスト 24 件になった。最終仕様を作業単位 W1 〜 W10 へ分けて改訂し、作業 WBS の 4 章を対応させた。新たに判断が要る 2 件を検討用 Markdown の版 2 ([Q-008](261128-reorder-topdown-conditional-blocks-discussion.md#q-008-相対順序の検査での変数の扱い)、[Q-009](261128-reorder-topdown-conditional-blocks-discussion.md#q-009-第-2-段の着手条件における並行案件の完了の判定)) として追記し、WBS 1.6 (回答の受付) で停止。範囲外の気付き 2 件を残課題一覧の BL-003・BL-004 に追記 |
| 2026-12-01 19:10 | 版 2 回答の記録・検証 | Tetsuo Honda 氏の回答 (2026-12-01 19:02:06 JST、Q-008 A・Q-009 A、補足なし) を検討用 Markdown へ記録・検証し、簡易 ADR ([LADR-003](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-003---verify-への順序検査追加とコンパイル確認との役割分担)、[LADR-005](261128-reorder-topdown-conditional-blocks-lightadr.md#ladr-005-コーディング規範の更新と-appcplat-残存-2-ファイルの分離)) へ反映。案 A の検査の規則を一時ディレクトリで再度試作し、過去の書き換え 96 ファイルがすべて合格すること、変数の前方への移動などの不合格の入力を検出することを確認 |
| 2026-12-01 19:20 | 第 1 ゲートの再確認 | 6 観点すべて確認済み、Q-001 〜 Q-009 すべて解決済み、簡易 ADR との一致を確認。検討用 Markdown の合意版を版 2 で確定 |
| 2026-12-01 19:50 | 最終仕様の改訂と整合確認 | 最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) の「検査 4」と「第 2 段の着手条件」を回答どおりに確定し、「未確定の事項」の節を削除。W4 の単体テストを 17 件、W5 の箇条書き D を 5 項目とし、W6 に過去の書き換えの再検証を追加。`text_style_jp.py` による整形を確認し、WBS 3.3 (第 2 ゲート: 最終仕様の承認待ち) で停止 |
| 2026-12-02 04:53 | 第 2 ゲート通過 | ユーザーが最終仕様 (`261128-reorder-topdown-conditional-blocks-design.md`) を承認 (2026-12-02、対話)。一括進行の担当エージェントが WBS 4 の作業 (W1 〜 W10) に着手 |
| 2026-12-02 05:37 | 担当の引き継ぎと W6 の再実施 | WSL の異常終了 (05:29 頃) で前の担当が止まったため、新しい担当が引き継いだ。W1 〜 W5、W7、W8 の変更を作業ツリーで確かめ、記録のなかった W6 の検証をすべてやり直して合格した |
| 2026-12-02 08:55 | W9 の合格 | `app/cplat` のビルドと単体テストに合格し、全対象の `check_c_topdown.py` と混在の全件確認が 0 件になった |
| 2026-12-02 09:00 | コミットと push | `app/cplat` `41c8d58e`、ルート `ddc6dc43` (ツール、単体テスト、規範) と `2a893d11` (`app/cplat` の参照) を push した。ほかの案件の未 push のコミットを含めないよう、一時の作業ツリーで自分のコミットだけを `origin/main` の上へ載せた。残課題一覧を再構築し、対策元の BL-001 〜 BL-003 を BL-005 〜 BL-007 へ転記した |
| 2026-12-02 17:50 | W10 の合格と第 3 ゲートの手前 | CI 46774395128 の全ジョブ成功を確かめ (ol8 は一過性の失敗の後に再実行で成功)、対策元の BL-004・BL-006 を対策済みにした。WBS 5.1 (成果物・検証結果・残課題の提示) で停止 |

## 反映と検証の記録

Table: 作業単位ごとの反映先と検証結果

| 作業単位 | 反映先 | 検証結果 |
| --- | --- | --- |
| W1 〜 W5 | `app/general/bin/check_c_topdown.py`、`app/general/bin/reorder_c_topdown.py`、`app/general/bin_test/test_check_c_topdown.py` (31 件)、`app/general/bin_test/test_reorder_c_topdown.py` (35 件)、`app/general/docs/coding-guideline.md` の `### 検証` 節 (ルート `ddc6dc43`) | 下の W6 のとおり |
| W6 | なし (検証だけ) | `PYTHONSAFEPATH=1 make bin-test BIN_TEST_ARGS=app/general` は 160 件合格、スキップなし。`check-python-import-path.py` は 202 ファイル合格。`check_c_topdown.py` は 268 ファイル、エラー 0 件、警告 0 件。混在の全件確認は、W7・W8 の適用前の 2 ファイル (`app/cplat` の HEAD の版) で `process.c` 998 行目と `sym_loader_resolve.c` 276 行目の 2 件。最小再現の確認は手順 3 〜 7 のすべての期待に一致した。過去の書き換えの再検証は `対象 96 ファイル、不合格 0 ファイル`。`text_style_jp.py --dry-run` は変更なし |
| W7、W8 | `app/cplat/prod/libsrc/cplat/runtime/process.c`、`app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` (`app/cplat` `41c8d58e`) | 2 ファイルとも `--verify` に合格、`check_c_topdown.py` はエラー 0 件・警告 0 件、`clang-format --dry-run -Werror` に合格、`check_c_blank_lines.py` の検出は改修前と同じ 15 件と 16 件。差分は挿入 4 行・削除 4 行と、挿入 4 行・削除 2 行 |
| W9 | なし (検証だけ) | `make -C app/cplat` と `make -C app/cplat test` は終了コード 0 (失敗 0 件)。`app/cplat` の内容のある `.warn` はない。全対象の `check_c_topdown.py` はエラー 0 件・警告 0 件、混在の全件確認は 0 件 |
| W10 | なし (検証だけ) | GitHub Actions の実行 46774395128 (ルート `2a893d11`) は全ジョブ成功 (`build-and-test-linux` の ol8・ol9・ol10、`build-and-test-windows`、`docs`、`verify-gen`、`warnings-summary`、`deploy-pages`)。`warnings-summary` の注釈と `*-warns` の成果物はない。最初の実行では ol8 だけが、`app/cplat` の `syncTest` の `syncAdditionalFailureTest.local_lock_finite_wait_retries_before_deadline` のセグメンテーション違反 (終了コード 139) で失敗した。この案件の変更は sync に触れず、失敗したジョブの再実行で再発しなかったため一過性と判断した (残課題一覧の BL-009) |

受入条件 1 〜 6 をすべて満たすことを確かめた。
