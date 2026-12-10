<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-06 18:29:33 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧 `261128-reorder-topdown-conditional-blocks-backlog.md` (BL-003、BL-004、BL-008) と `261205-blank-line-migration-backlog.md` (BL-001)。削除されている場合があります。
下流文書: `261205-c-checker-followup-discussion.md` (検討用 Markdown)、`261205-c-checker-followup-lightadr.md` (簡易 ADR)、`261205-c-checker-followup-design.md` (最終仕様)、`261205-c-checker-followup-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261205 C チェッカーの残課題対策 全体管理

ファイル名: `261205-c-checker-followup-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261205-c-checker-followup-discussion.md`) に、決定事項は簡易 ADR (`261205-c-checker-followup-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261205-c-checker-followup

検討用 Markdown の版: 3

状態: 最終仕様の承認待ち

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前と完了直後にこの文書を更新します。決定事項は簡易 ADR に、見送り事項や範囲外の気付きは残課題一覧 (`261205-c-checker-followup-backlog.md`) に記録します。対策元の残課題一覧の状態と経緯も、進行に応じて随時更新します。項目 4 の作業対象は現時点の見込みで、回答に応じて見直します。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (`check_c_topdown.py`、`reorder_c_topdown.py`、`check_c_blank_lines.py`、規範の該当の節、該当する形の全件の走査。対策元の 4 項目を「検討中」へ更新し、継続案件の開始を記録)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261205-c-checker-followup-discussion.md#q-001-関数定義を生成するマクロ呼び出しの扱い) から [Q-006](261205-c-checker-followup-discussion.md#q-006-空行を挟むコメントと-else-の検出)) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (09:13 に回答を記録。全 Q が解決済み)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、WBS の見直し、対策元 backlog への合意方針の反映 (LADR-001 から LADR-005 を記録。`261128-reorder-topdown-conditional-blocks-backlog.md` の BL-003、BL-004、BL-008 へ合意した方針を反映。`261205-blank-line-migration-backlog.md` の BL-001 は、進行中の案件のファイルのため未更新)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (Q-001 から Q-006 がすべて解決済み。追加の質問なし)
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の LADR-001 から LADR-005 が、各 Q の回答と一致することを確認)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261205-c-checker-followup-design.md` の作成 (対策元の BL-003、BL-004、BL-008 を「対応中」へ更新。`261205-blank-line-migration-backlog.md` の BL-001 は、進行中の案件のファイルのため未更新)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (受入条件 AC-01 から AC-11 を、検証の手段と対応づけた。記載した行番号、関数名、件数は、ルート 5b6312c5 の作業ツリーで確認)
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート) (2026-12-06 12:14 にユーザーが承認)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. マクロ呼び出しの扱い (最終仕様の項目 1 と項目 2。`app/general/bin/reorder_c_topdown.py`、`app/general/bin_test/test_reorder_c_topdown.py`。対策元 BL-003 を完了時に更新)
    - ✅ 4.2. 混在の検出と規範 (最終仕様の項目 3。判定を `check_c_topdown.py` へ移す。`app/general/bin/check_c_topdown.py`、`reorder_c_topdown.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/docs/coding-guideline.md` の「条件付きコンパイル」と「検証」。対策元 BL-004 を完了時に更新)
    - ✅ 4.3. 停止のメッセージの表記 (最終仕様の項目 4。4.2 で `check_c_topdown.py` へ移した `mixed_group_message`、単体テストの期待値。対策元 BL-008 を完了時に更新)
    - ✅ 4.4. 明示して指定した、追跡されていないファイルの検査 (最終仕様の項目 6。`app/general/bin/check_c_topdown.py` の `TargetSelector`、`collect_targets`、`main`、`app/general/bin_test/test_check_c_topdown.py`、`test_reorder_c_topdown.py`、`coding-guideline.md` の「適用範囲」。4.1 から 4.3 と同じコミット 1 に含める。決定は LADR-006)
    - ✅ 4.5. 空行を挟む `comment-before-else` の検出 (最終仕様の項目 5。別のコミットにする。`app/general/bin/check_c_blank_lines.py`、`app/general/bin_test/test_check_c_blank_lines.py`。案件 261205-blank-line-migration の第 3 ゲートの後に着手。対策元 BL-001 を完了時に更新)
    - ✅ 4.6. 正本ドキュメントおよびコード コメントへの永続的知見の反映
    - ✅ 4.7. 局所テスト (`app/general` の bin-test の該当分)、全対象への 3 つのチェッカーの実行 (指摘の増減の確認)、`text_style_jp.py` の実施
    - ✅ 4.8. 受入条件への適合確認
    - ✅ 4.9. 簡易 ADR の最終確認
    - ✅ 4.10. 残課題一覧の再構築と整理、対策元 backlog の最終状態の確定
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (2026-12-06 18:29 にユーザーが承認)

## 対象と参照資料

対象成果物: `app/general/bin/reorder_c_topdown.py`、`app/general/bin/check_c_topdown.py`、`app/general/bin/check_c_blank_lines.py`、対応する `app/general/bin_test/` の単体テスト、`app/general/docs/coding-guideline.md` の「関数の記載順と前方宣言」の「適用範囲」、「条件付きコンパイル」、「検証」と、「処理を区切る空行」の「検証」の表。

今回の対象範囲: `261128-reorder-topdown-conditional-blocks-backlog.md` の BL-003、BL-004、BL-008 と、`261205-blank-line-migration-backlog.md` の BL-001。チェッカーを実行する運用 (同 backlog の BL-005、BL-006、BL-007) は、案件 `261205-checker-run-workflow` で扱います。あわせて、案件 `261205-checker-run-workflow` の Q-007 の回答で決まった、`check_c_topdown.py` が明示して指定した追跡されていない `.c` を検査する変更 (ツール、単体テスト、規範の「適用範囲」) を、この案件の範囲に加えます (LADR-006)。

着手の前提:

- 実装の着手は、いまのイテレーション (案件 261205-makefw-windows-long-path と 261205-blank-line-migration) の完了後です。
- `261205-blank-line-migration-backlog.md` は、第 3 ゲートの前で「随時追記中」です。BL-001 に対応する作業 (WBS 4.5) は、案件 261205-blank-line-migration の第 3 ゲートの後に着手します。整理で課題 ID や内容が変わった場合は、この文書と検討用 Markdown の参照を合わせて更新します。

自走の前提: 対象は Python のスクリプトと文書で、特別な実機、管理者権限、別のユーザーは不要です。Linux (WSL) で単体テストと全対象への実行を確認できます。Windows での確認は、CI の Windows のジョブの `make bin-test` で行います。Windows 側のセッションでの局所確認は必須にしません。

並行する案件との書き込み先の関係:

- 案件 `261205-checker-run-workflow` と、`app/general/docs/coding-guideline.md` を別の節で共有します (この案件は「適用範囲」、「条件付きコンパイル」、「検証」と、「処理を区切る空行」の「検証」の表。相手は「実施の規則」と Doxygen の句読点の節)。同じファイルへの書き込みは直列にし、同時に編集しません。この案件のコミット 1 (最終仕様の項目 1 から 4 と項目 6) を先にし、案件 `261205-checker-run-workflow` の着手はその後にします。相手が定める編集の時点の検査が、新規に作成したファイルにも働くには、項目 6 が必要なためです。
- 案件 `261205-test-hang-and-bin-test-skip` と、`app/general/bin_test/test_check_c_topdown.py` を共有します (この案件はテストの追加、相手は既存のスキップの理由の 1 行の変更)。書き込みは直列にし、順序は問いません。
- `app/general/bin/` のチェッカーと `app/general/bin_test/` の該当のテストは、この案件だけが変更します。ただし `app/general/bin_test/test_check_c_topdown.py` は、案件 `261205-test-hang-and-bin-test-skip` がスキップの理由の 1 行を変更するため、書き込みを直列にします (順序は問いません)。進行中の案件 261205-makefw-windows-long-path が追加する `app/general/bin/check-utf8-bom.py` とは別のファイルです。

書き込み可能な検討文書: この文書、検討用 Markdown (`261205-c-checker-followup-discussion.md`)、簡易 ADR (`261205-c-checker-followup-lightadr.md`)

参照資料と版: 検討の時点はルート 6284ce14 (2026-12-05)、最終仕様の作成の時点はルート 5b6312c5 (2026-12-05。app/cplat 55a19892、app/cjson 9a2d518)。検討の時点のサブモジュールは app/cplat 797d22a3、app/cjson 9a2d5188、app/porter 93bb7ca5、framework/docsfw 336659ea。規範は `app/general/docs/coding-guideline.md` の「処理を区切る空行」と「関数の記載順と前方宣言」。

2026-12-05 の事前の確認 (読み取りと、一時ファイルへのチェッカーの実行だけ):

- `check_c_topdown.py` の全対象は 278 ファイルで、エラー 0 件、警告 0 件です。
- 全 278 ファイルへの `mixed_partial_groups` の実行で、混在は 0 件です。
- 閉じ波括弧、空行、コメント、`else` の形は、Git 管理下の `app/*/prod` の `.c` と `.h` に見つかりません (簡易な走査)。
- 閉じ波括弧とコメントの間に空行を置いた一時ファイルで、`check_c_blank_lines.py` の指摘が 0 件になることを再現しました。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | C ソースを編集する担当とエージェントが使うチェッカーと並べ替えツールの、検出の漏れと誤った移動を直す (対策元の 4 項目) |
| 範囲・境界 | 確認済み | [Q-001](261205-c-checker-followup-discussion.md#q-001-関数定義を生成するマクロ呼び出しの扱い)、[Q-003](261205-c-checker-followup-discussion.md#q-003-混在する部分的な分岐の規範化と検出)、[Q-006](261205-c-checker-followup-discussion.md#q-006-空行を挟むコメントと-else-の検出) の回答により、ツールの変更に加えて、規範の「条件付きコンパイル」と「検証」の更新までを範囲とする。チェッカーを実行する運用は案件 261205-checker-run-workflow の範囲 |
| 入力・根拠 | 確認済み | 対策元の「着手前の調査」と、2026-12-05 の事前の確認 |
| 整合性・依存関係 | 確認済み | [Q-002](261205-c-checker-followup-discussion.md#q-002-等価性の検証でのマクロ呼び出しの移動の扱い)、[Q-004](261205-c-checker-followup-discussion.md#q-004-混在の検出の水準)、[Q-005](261205-c-checker-followup-discussion.md#q-005-停止のメッセージの要素の表記) の回答により、既存の水準 (警告) と表記の規則に合わせる。案件 261205-checker-run-workflow とは規範のファイルを別の節で共有し、書き込みを直列にする |
| 実現性・例外 | 確認済み | [Q-001](261205-c-checker-followup-discussion.md#q-001-関数定義を生成するマクロ呼び出しの扱い) の回答により、マクロを展開せずに判定できる範囲 (停止) にとどめる。安全な入力でも停止する場合があることを容認 |
| 受入条件・検証 | 確認済み | 最終仕様の「受入条件」で確定 (単体テスト、全対象への実行での指摘の増減の確認、CI の Windows のジョブ) |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261205-c-checker-followup-discussion.md#q-001-関数定義を生成するマクロ呼び出しの扱い) | 関数定義を生成するマクロ呼び出しの扱い (BL-003) | 解決済み | Q-002 | LADR-001 |
| [Q-002](261205-c-checker-followup-discussion.md#q-002-等価性の検証でのマクロ呼び出しの移動の扱い) | 等価性の検証でのマクロ呼び出しの移動の扱い (BL-003) | 解決済み | Q-001 の回答に依存 | LADR-002 |
| [Q-003](261205-c-checker-followup-discussion.md#q-003-混在する部分的な分岐の規範化と検出) | 混在する部分的な分岐の規範化と検出 (BL-004) | 解決済み | Q-004、Q-005 | LADR-003 |
| [Q-004](261205-c-checker-followup-discussion.md#q-004-混在の検出の水準) | 混在の検出の水準 (BL-004) | 解決済み | Q-003 の回答に依存 | LADR-003 |
| [Q-005](261205-c-checker-followup-discussion.md#q-005-停止のメッセージの要素の表記) | 停止のメッセージの要素の表記 (BL-008) | 解決済み | Q-003 | LADR-004 |
| [Q-006](261205-c-checker-followup-discussion.md#q-006-空行を挟むコメントと-else-の検出) | 空行を挟むコメントと else の検出 (空行の移行の BL-001) | 解決済み | なし | LADR-005 |
| [Q-007](261205-c-checker-followup-discussion.md#q-007-並べ替えのツールでの追跡されていないファイルの扱い) | 並べ替えのツールでの、追跡されていないファイルの扱い | 解決済み | なし | LADR-006 |
| [Q-008](261205-c-checker-followup-discussion.md#q-008-混在だけがあるファイルへの並べ替えのツールの動作) | 混在だけがあるファイルへの並べ替えのツールの動作 | 解決済み | Q-003、Q-004 | LADR-003 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261205-c-checker-followup-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 1 (2026-12-05 12:39 に残懸念なしを確認)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認 (2026-12-06 11:33 に Q-008 の回答を反映した版の承認待ち)

更新予定の成果物: `app/general/bin/check_c_topdown.py`、`app/general/bin/reorder_c_topdown.py`、`app/general/bin/check_c_blank_lines.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/bin_test/test_reorder_c_topdown.py`、`app/general/bin_test/test_check_c_blank_lines.py`、`app/general/docs/coding-guideline.md` (「関数の記載順と前方宣言」の「適用範囲」、「条件付きコンパイル」、「検証」と、「処理を区切る空行」の「検証」の表)。サブモジュールへの書き込みはありません。

受入条件: 最終仕様の「受入条件」の AC-01 から AC-14。単体テストの追加分と既存分の合格 (Linux の局所テスト)、全対象への `check_c_topdown.py` の実行でエラー 0 件・警告 0 件、`check_c_blank_lines.py` の変更の前後で規範の対象のソースに増えた指摘がないこと、規範の更新と `text_style_jp.py` の指摘 0 件、明示して指定した追跡されていない `.c` の検査 (ignore 対象とシンボリック リンクは対象外。ディレクトリの指定と引数の省略の対象は不変。`reorder_c_topdown.py` の対象は不変)、CI の Linux と Windows のジョブの `make bin-test` の合格。Windows 側のセッションへの依頼は不要です。

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-05 08:28 | 案件の開始 | 次のイテレーションに向けて、統括の指示で全体管理文書と検討用 Markdown を先行して作成。実装の着手は、いまのイテレーションの完了後 |
| 2026-12-05 09:13 | ユーザーの回答の記録 | 全問とも推奨案。全 Q を解決済みとして記録 |
| 2026-12-05 12:38 | 決定事項の記録 | 簡易 ADR (`261205-c-checker-followup-lightadr.md`) を作成し、LADR-001 から LADR-005 を記録。対策元の BL-003、BL-004、BL-008 へ合意した方針を反映 |
| 2026-12-05 12:39 | 第 1 ゲートの通過 | 全 Q が解決済みで、未解決の懸念がないことを確認。最終仕様の作成に着手 |
| 2026-12-05 12:41 | 最終仕様の作成 | `261205-c-checker-followup-design.md` を作成。作業 WBS の項目 4 に最終仕様の項目の番号を対応づけた。対策元の BL-003、BL-004、BL-008 を「対応中」へ更新。第 2 ゲートの承認待ち |
| 2026-12-05 16:39 | 最終仕様の改版 (承認の前) | 統括の指示により、案件 261205-checker-run-workflow の Q-007 の回答 (2026-12-05 16:27、A) で決まった変更を、最終仕様の項目 6 として追加。簡易 ADR に LADR-006 を追加。受入条件に AC-12 から AC-14 を追加し、作業 WBS に 4.4 を追加して以降の番号を繰り下げた。改版した最終仕様が第 2 ゲートの承認待ち |
| 2026-12-05 16:52 | 追加の Q | 項目 6 の追加で、`reorder_c_topdown.py` が同じ対象の判定を使うことから、並べ替えのツールの扱いを確かめる必要があると分かったため、Q-007 を追加し、検討用 Markdown を版 2 にした (ユーザーが追加を許可) |
| 2026-12-05 17:05 | 追加の Q の回答の記録 | Q-007 A (並べ替えない)。最終仕様の案のとおりで、簡易 ADR へ記録する |
| 2026-12-05 22:15 | 決定事項の記録 | Q-007 の回答を、簡易 ADR の LADR-006 の決定と経緯へ反映。最終仕様の「reorder_c_topdown.py の扱い」は回答と一致しており、変更なし |
| 2026-12-05 23:32 | 追加の Q (最終仕様の案の監査) | 統括の指示により、最終仕様の案に、Q の回答で決まっていない自明でない判断が残っていないかを監査。並べ替えの要否の判定から `mixed-partial-group` を除く点を Q-008 として追加し、検討用 Markdown を版 3 にした。最終仕様の該当の項に未決定の注記を付けた。あわせて、最終仕様の項目 5 を、既存の判定と報告の単位をそのまま空行の後のコメントへ適用する形に改め、既存のソースへの影響を数え直した (27 件、すべて外部 OSS) |
| 2026-12-06 11:30 | 追加の Q の回答の記録 | 追加の Q 1 件の回答を記録した。簡易 ADR と最終仕様へ反映する |
| 2026-12-06 11:35 | 決定事項の記録と最終仕様の改版 (承認の前) | Q-008 A を簡易 ADR の LADR-003 の決定と経緯へ反映。最終仕様の「並べ替えの要否の判定」の未決定の注記を除き、受入条件 AC-02 に混在だけがあるファイルを明記した。最終仕様と簡易 ADR に、回答や規範から一意に導けない判断が残っていないことを点検し、追加の Q はなし。最終仕様の承認待ち (承認の依頼は統括が行う) |
| 2026-12-06 12:14 | 最終仕様の承認 (第 2 ゲート) | ユーザーが最終仕様を承認。先行して着手する。実装は kiro-cli (コミット 1: 項目 1〜4、6) と grok (項目 5 のスクリプトと単体テスト) へ委譲し、統括がレビュー、検証、文書の更新、コミットを行う |
| 2026-12-06 12:23 | 項目 1〜4、6 の実装 (コミット 1) | kiro-cli (auto) が実装し、統括がレビュー。単体テスト `test_check_c_topdown` と `test_reorder_c_topdown` の 85 件、`app/general/bin_test` 全体が Linux で合格。`check_c_topdown.py` の全対象の実行は 278 ファイル、エラー 0 件、警告 0 件 (AC-08)。対策元の BL-003、BL-004、BL-008 を対策済みへ更新 |
| 2026-12-06 12:24 | 項目 5 の実装 (コミット 2) | grok (grok コマンド) が実装し、統括がレビュー。`test_check_c_blank_lines` の 32 件が合格。`comment-before-else` の増分は 27 件で、すべて外部 OSS (`sqlite3.c` 21 件、`gzread.c` 6 件)。それ以外の 763 ファイルの指摘は変化なし (AC-09)。`coding-guideline.md` の「処理を区切る空行」の表を更新 |
| 2026-12-06 12:25 | 知見の反映と局所検証 | 知見の反映計画の全行を反映済みと確認 (4.6)。局所テスト、3 つのチェッカーの実行、`text_style_jp.py` を実施 (4.7)。残課題一覧を作成 (範囲外の気付きなし)。AC-11 の Windows の確認のため CI を起動 |
| 2026-12-06 17:17 | 受入条件の確認と成果物の提示 | CI (run 47603167195) が全ジョブ成功。注釈と `*-warns` の成果物はなし (AC-11)。受入条件 AC-01 から AC-14 をすべて満たすことを確認。簡易 ADR の LADR-001 から LADR-006 が成果物と一致することを確認。残課題一覧は範囲外の気付きなしで整理済み。第 3 ゲートの承認待ち |
| 2026-12-06 18:29 | 成果物の承認 | ユーザーが成果物を承認 (第 3 ゲート)。残課題一覧に項目はなく、対策元の BL-003、BL-004、BL-008 と、空行の案件の BL-001 はすべて対策済み。案件の文書を `past/` へ移した |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
