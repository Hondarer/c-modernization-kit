<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-09 06:26:23 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QX58Mr98Ysb42caFt
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧 `261130-consumable-backlog-items-phase2-backlog.md` (BL-005、BL-006)。削除されている場合があります。
下流文書: `261205-test-hang-and-bin-test-skip-discussion.md` (検討用 Markdown)、`261205-test-hang-and-bin-test-skip-lightadr.md` (簡易 ADR)、`261205-test-hang-and-bin-test-skip-design.md` (最終仕様)、`261205-test-hang-and-bin-test-skip-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261205 テストの停止と想定外スキップの対策 全体管理

ファイル名: `261205-test-hang-and-bin-test-skip-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261205-test-hang-and-bin-test-skip-discussion.md`) に、決定事項は簡易 ADR (`261205-test-hang-and-bin-test-skip-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261205-test-hang-and-bin-test-skip

検討用 Markdown の版: 3

状態: 完了 (第 3 ゲートで成果物を承認。今回対策しなかった項目は残課題一覧に記載)

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前と完了直後にこの文書を更新します。決定事項は簡易 ADR に、見送り事項や範囲外の気付きは残課題一覧 (`261205-test-hang-and-bin-test-skip-backlog.md`) に記録します。対策元の残課題一覧 (phase2 の BL-005 と BL-006) の状態と経緯も、進行に応じて随時更新します。

項目 4 の作業対象は、2026-12-05 の回答に合わせて見直しました。書き込み先のファイルの一覧は、最終仕様に記載します。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (止まるテストの作り、testfw の上限時間の有無、`run-bin-tests.py` のスキップの判定、2 つのテストのスキップの条件、CI の Windows のログ。対策元の BL-005 と BL-006 を「検討中」へ更新し、継続案件の開始を記録)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261205-test-hang-and-bin-test-skip-discussion.md#q-001-終わらないテストを有限の時間で失敗させる手段) から [Q-005](261205-test-hang-and-bin-test-skip-discussion.md#q-005-手元の-windows-での確認の要否)) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名) (09:13 に回答を記録。全 Q が解決済み)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、WBS の見直し、対策元 backlog への合意方針の反映 (LADR-001 から LADR-005 を記録。項目 4 を回答に合わせて見直し。対策元の BL-005 と BL-006 に合意した方針を追記)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (Q-001 から Q-005 がすべて解決済み。追加の質問なし)
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の 5 件の決定が、解決済みの Q の回答と一致することを確認。合意版は検討用 Markdown の版 1)
- ✅ 3. 最終仕様の作成と承認の受付
    - ✅ 3.1. `261205-test-hang-and-bin-test-skip-design.md` の作成 (CI の run 47219446999 の成果物から全テストの所要時間の最大値を集計し、既定の値として 300 秒を提示。対策元 backlog の状態を「対応中」へ更新)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (受入条件 AC-01 から AC-12 を、Linux の局所テスト、Windows 側のセッションへの依頼、CI に対応づけた。書き込み先のファイルと行番号を、ルート 5b6312c5、testfw ccd54c1、makefw c7c82ae の作業ツリーで確認)
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート) (2026-12-07 08:25 にユーザーが対話で承認)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. BL-005: `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/` の `string-catalog-filter-sampleTest.cc`、`string-catalog-filter-sample.inject.c`、`string-catalog-filter-sample.inject.h` の変更 (見張りのスレッドと停止用の関数) (test-tag-placement のタグの移動の後に着手) (停止理由: test-tag-placement のタグの移動のコミット待ち (最終仕様の重なるファイルの順序)) (18:10 test-tag-placement のコミット (ルート e7972254) の後に着手。委譲 (kiro opus、ths1)) (18:19 委譲先が完了。見張りのスレッド (10 秒) と test_filter_sample_request_worker_stop() を追加。make test 3 件合格、.warn は空。WillOnce を一時的に外して 10 秒で失敗することを確認し (AC-02)、元に戻した)
    - ✅ 4.2. BL-005: testfw のテスト 1 件あたりの上限時間 (`framework/testfw/bin_internal/exec_test_c_cpp.sh`、.NET のテストの `framework/testfw/bin_internal/exec_test_dotnet.sh`、testfw の単体テスト `framework/testfw/bin_test/test_exec_timeout.py` の新設、`framework/testfw/docs/how-to-test.md`) (委譲先 kiro opus。testfw のコミットは test-tag-placement の後) (09:32 委譲先 (kiro opus) が完了し、統括がレビュー。TESTFW_TEST_TIMEOUT_SEC (既定 300、0 で無効)。test_exec_timeout.py 9 件、app/calc の addTest が合格。Windows の動作は 4.6 で確認。testfw のコミットは test-tag-placement の後)
    - ✅ 4.3. BL-006: `framework/makefw/bin_test/test_ident_batch.py` の偽のコンパイルへの置き換え (案件 `261205-makefw-windows-long-path` の完了後) (08:32 委譲先 (kiro auto) が完了。統括がレビューし、test_ident_batch.py の合格を確認)
    - ✅ 4.4. BL-006: 権限に依存するスキップのタグ (`app/general/bin_internal/run-bin-tests.py`、`app/general/bin_test/test_run_bin_tests_python.py`、`framework/testfw/bin_test/test_subprocedure_reports.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/docs/workspace-agent-workflow.md`) (案件 `261205-makefw-windows-long-path` の完了後) (08:32 委譲先が完了。同じ形のスキップ 2 件目 (test_untracked_symbolic_link_is_excluded) にも適用 (最終仕様の洗い出しの方針どおり)。統括がレビューし、3 つの bin_test の合格を確認)
    - ✅ 4.5. 局所テスト (string-catalog-sample の `make test`、testfw の局所テスト、`make bin-test` の対象の群) と `.warn` の確認 (18:32 string-catalog-filter-sampleTest の make test 3 件合格、.warn は空 (4.1)。make bin-test (framework/testfw、framework/makefw、app/general) の 10 群がすべて PASSED (想定外のスキップ 0))
    - ✅ 4.6. Windows の確認 (Windows 側のセッションへの依頼による対象の `bin_test` の実行と、CI の Windows の bin-test と通常のテスト) (19:00 c-mod-win の報告: 権限のない Windows で makefw、testfw、app/general の bin-test がすべて PASSED、想定外のスキップ 0 (AC-10)。privilege skip は 3 件で、最終仕様の想定の 2 件より 1 件多い。増えた 1 件は、最終仕様の作成の後に案件 261205-c-checker-followup (1122439c) が追加した test_untracked_symbolic_link_is_excluded で、委譲先が同じ理由の [Windows] のタグを [Privilege] へ変えたもの (最終仕様の範囲を 1 行超える。第 3 ゲートで報告)。理由の文言の語尾の違い (できない、できません) は、最終仕様が元の文言を保つと定めたとおり。CI の bin-test (AC-03、04、11、13) は CI の枠が空き次第) (07:03 ローカルの ol10 のコンテナー (oracle-linux-10-wsl-build、GCC 14.3.1、ルート 5445de4a の複製、CI=true) で CI の Linux のジョブと同じ順に実行し、前段の検査、make、パス長、quicktest、bin-test (30 群) がすべて合格、内容のある .warn 0 (ipcClientTest の GCC 14 の警告は解消)。CI の Windows の bin-test は CI 47837139636 で合格済み。残りは CI での ol10 の確認) (06:26 第 3 ゲートでユーザーが承認。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れ)
    - ✅ 4.7. 受入条件への適合確認 (07:03 CI 47911256388 (ルート 281657a5) の結果待ち (AC-03、04、11、13 の CI の確認)) (12:05 CI 47911256388 (281657a5): Linux の ol8、ol9、ol10 の bin-test が 30 グループすべて合格し、[Privilege] のスキップなし、警告なし。Windows はビルドとテストが成功したが、bin-test の途中でジョブが 6 時間の上限に達して取り消された (ビルドが 4 時間 43 分かかった)。Windows の bin-test は、THS を含む CI 47837139636 (06cf8cc2) で 35 グループすべて合格し、[Privilege] のスキップなし。その後の変更は ipcClientTest だけで、スクリプトに影響しない。AC-03、04、11、13 は合格)
    - ✅ 4.8. 簡易 ADR の最終確認 (00:52 LADR-001 から 005 の決定と実施を照合。LADR-004 の経緯に、最終仕様の列挙より 1 件多く [Privilege] を付けたことを記録。4.7 と 4.9 は CI 47837139636 の結果の後)
    - ✅ 4.9. 残課題一覧の再構築と整理、対策元 backlog の最終状態の確定 (12:06 残課題一覧を新設し整理済みにした (BL-001: CI の Windows のジョブが 6 時間の上限に近い。CI 47911256388 で発覚)。対策元 phase2 の BL-005、BL-006 を対応済みにした)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示 (12:06 第 3 ゲートの一括提示を待つ) (06:26 一括提示を実施)
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (06:26 ユーザーが対話で「承認」と回答)

## 対象と参照資料

対象成果物: string-catalog-sample のテストの 3 ファイル、`framework/testfw/bin_internal/exec_test_c_cpp.sh`、`framework/testfw/bin_internal/exec_test_dotnet.sh`、`framework/testfw/bin_test/test_exec_timeout.py` (新規)、`framework/testfw/bin_test/test_subprocedure_reports.py`、`framework/testfw/docs/how-to-test.md`、`framework/makefw/bin_test/test_ident_batch.py`、`app/general/bin_internal/run-bin-tests.py`、`app/general/bin_test/test_run_bin_tests_python.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/docs/workspace-agent-workflow.md`。

今回の対象範囲: phase2 の BL-005 (mock が効かないと終わらないテスト) と BL-006 (Windows の bin-test の想定外のスキップ)。BL-005 の testfw の上限時間は、C/C++ のテストに加えて .NET のテスト (`exec_test_dotnet.sh` による `dotnet test` の実行の経路) にも設けます (LADR-008)。どちらも、テストの実行の結果が環境や構成の乱れで「終わらない」または「常に失敗」になる問題で、1 案件にまとめます。mock のヘッダーの変更の後に古いライブラリとリンクする原因そのもの (ビルドの依存関係) は、この案件の対象外です。

書き込み可能な検討文書: この文書、検討用 Markdown (`261205-test-hang-and-bin-test-skip-discussion.md`)、簡易 ADR (`261205-test-hang-and-bin-test-skip-lightadr.md`)

参照資料と版: ルート 6284ce14、makefw 4102f3c、testfw 7d70776、cplat 797d22a3 (2026-12-05 の作業ツリー。makefw と testfw は、進行中の案件の未コミットの変更を含む場合があります)。CI の Windows のログは、2026-12-03 の run 47219446999 (ルート 7f2932c0) の `windows-bin-test-logs` を参照しました。

自走の前提:

- 特別な実機、管理者権限、別のユーザーは不要です。BL-005 の対策と、BL-006 の実装と Linux での確認は、この WSL で完結します。
- Windows の確認は、CI の Windows の bin-test と通常のテストで行います。ただし、BL-006 の問題は CI のランナーでは再現しません (ランナーには `cc` があり、管理者のアカウントで動くため)。手元の Windows での確認を必須にするかは、[Q-005](261205-test-hang-and-bin-test-skip-discussion.md#q-005-手元の-windows-での確認の要否) で決めます。必須にする場合は、Windows 側のセッションへの依頼が前提になります。
- 実装の着手は、いまのイテレーションの完了後です。BL-006 の書き込み先 (`framework/makefw/bin_test`、`framework/testfw/bin_test`) は、進行中の案件 `261205-makefw-windows-long-path` の対象と重なるため、その案件の完了 (第 3 ゲートの通過) の後に着手します。BL-005 の string-catalog-sample のテストの変更は、この制約を受けません。

並行する案件との書き込み先の関係:

- 案件 `261205-makefw-windows-long-path`: `framework/makefw/bin_test` と `framework/testfw/bin_test` が重なります。上のとおり、完了後に着手します。
- 同時に作成した案件 `261205-test-tag-placement`: `string-catalog-filter-sampleTest.cc` が重なります (相手は確認のタグの一括の移動)。統括が定めた順序に従い、相手を先にします。この案件が加える確認の行は、新しいタグの規則で書きます。testfw の変更先は、ファイルが重なりません。
- 案件 `261205-porter-test-diagnostics`: `framework/testfw/docs/how-to-test.md` を別の節で共有します。相手を先にします。
- 案件 `261205-checker-run-workflow`: `app/general/docs/workspace-agent-workflow.md` を別の節で共有します。同時に編集せず、直列にします。
- 案件 `261205-c-checker-followup`: `app/general/bin_test/test_check_c_topdown.py` が重なります (この案件はスキップの理由の 1 行)。同時に編集せず、直列にします。
- 案件 `261204-managed-system` (cplat) とは、書き込み先が重なりません。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | make とテストを実行する開発者とエージェント。停止への対策の手段は [Q-001](261205-test-hang-and-bin-test-skip-discussion.md#q-001-終わらないテストを有限の時間で失敗させる手段) で決定 (LADR-001) |
| 範囲・境界 | 確認済み | .NET のテストにも上限時間を設ける ([Q-008](261205-test-hang-and-bin-test-skip-discussion.md#q-008-dotnet-のテストへの上限時間の適用)、LADR-008)。指定の単位は実行ごととテスト ディレクトリごと ([Q-009](261205-test-hang-and-bin-test-skip-discussion.md#q-009-上限時間を指定する単位)、LADR-002)。1 つのテストの修正と testfw の共通の対策の両方を行う ([Q-001](261205-test-hang-and-bin-test-skip-discussion.md#q-001-終わらないテストを有限の時間で失敗させる手段))。スキップの扱いは [Q-003](261205-test-hang-and-bin-test-skip-discussion.md#q-003-test_ident_batch-の-cc-への依存の扱い) と [Q-004](261205-test-hang-and-bin-test-skip-discussion.md#q-004-シンボリック-リンクを作れない環境のスキップの扱い) で決定 (LADR-003、LADR-004)。同じ形のスキップは、全 `bin_test/` の検索で 2 件 (簡易 ADR の LADR-004 の「得られた事実」) |
| 入力・根拠 | 確認済み | テストと製品のコード、`run-bin-tests.py`、2 つのテスト、CI のログを 2026-12-05 に確認 (検討用 Markdown の各 Context)。全テストの所要時間の最大値は、CI の run 47219446999 の成果物から集計 (簡易 ADR の LADR-002 の「得られた事実」) |
| 整合性・依存関係 | 確認済み | 変数の名前、タグ、CI の判定、表示は追加の確認項目で決定 (LADR-004、LADR-006。[Q-010](261205-test-hang-and-bin-test-skip-discussion.md#q-010-上限時間の変数の名前)、[Q-013](261205-test-hang-and-bin-test-skip-discussion.md#q-013-権限に依存するスキップのタグの名前)、[Q-014](261205-test-hang-and-bin-test-skip-discussion.md#q-014-ci-の実行の判定の手段)、[Q-015](261205-test-hang-and-bin-test-skip-discussion.md#q-015-想定どおりとした権限のスキップの表示))。「スキップを成功に見せない」方針 (`workspace-agent-workflow.md`) との整合は [Q-003](261205-test-hang-and-bin-test-skip-discussion.md#q-003-test_ident_batch-の-cc-への依存の扱い) と [Q-004](261205-test-hang-and-bin-test-skip-discussion.md#q-004-シンボリック-リンクを作れない環境のスキップの扱い) で決定。上限時間の既定は [Q-002](261205-test-hang-and-bin-test-skip-discussion.md#q-002-testfw-の上限時間の既定の扱い) で決定 (LADR-002)。並行する案件との書き込み先とコミットの順序は最終仕様に記載 |
| 実現性・例外 | 確認済み | .NET のテストへの上限時間の適用の方法は、`dotnet test` の実行の全体に C/C++ の一括実行と同じ式を適用すると決定 ([Q-016](261205-test-hang-and-bin-test-skip-discussion.md#q-016-dotnet-のテストへの上限時間の適用の方法)、LADR-008)。既定の値、一括実行、不正な値、見張りの上限時間は追加の確認項目で決定 (LADR-001、LADR-002、LADR-006、LADR-007。[Q-006](261205-test-hang-and-bin-test-skip-discussion.md#q-006-上限時間の既定の値)、[Q-007](261205-test-hang-and-bin-test-skip-discussion.md#q-007-一括実行への上限時間の適用)、[Q-011](261205-test-hang-and-bin-test-skip-discussion.md#q-011-上限時間の不正な値の扱い)、[Q-012](261205-test-hang-and-bin-test-skip-discussion.md#q-012-見張りのスレッドの上限時間))。正常でも時間のかかるテストは、既定の値の余裕と、変数による延長と無効化で扱う ([Q-002](261205-test-hang-and-bin-test-skip-discussion.md#q-002-testfw-の上限時間の既定の扱い))。CI では BL-006 が再現しない点は確認済み |
| 受入条件・検証 | 確認済み | Windows 側のセッションでの確認を必須とする ([Q-005](261205-test-hang-and-bin-test-skip-discussion.md#q-005-手元の-windows-での確認の要否)、LADR-005)。受入条件は最終仕様に記載 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261205-test-hang-and-bin-test-skip-discussion.md#q-001-終わらないテストを有限の時間で失敗させる手段) | 終わらないテストを有限の時間で失敗させる手段 | 解決済み | Q-002 の前提 | LADR-001 |
| [Q-002](261205-test-hang-and-bin-test-skip-discussion.md#q-002-testfw-の上限時間の既定の扱い) | testfw の上限時間の既定の扱い | 解決済み | Q-001 が案 B または案 C の場合だけ有効 | LADR-002 |
| [Q-003](261205-test-hang-and-bin-test-skip-discussion.md#q-003-test_ident_batch-の-cc-への依存の扱い) | test_ident_batch の cc への依存の扱い | 解決済み | Q-005 | LADR-003 |
| [Q-004](261205-test-hang-and-bin-test-skip-discussion.md#q-004-シンボリック-リンクを作れない環境のスキップの扱い) | シンボリック リンクを作れない環境のスキップの扱い | 解決済み | Q-005 | LADR-004 |
| [Q-005](261205-test-hang-and-bin-test-skip-discussion.md#q-005-手元の-windows-での確認の要否) | 手元の Windows での確認の要否 | 解決済み | Q-003、Q-004 | LADR-005 |
| [Q-006](261205-test-hang-and-bin-test-skip-discussion.md#q-006-上限時間の既定の値) | 上限時間の既定の値 | 解決済み | Q-002、Q-007 | LADR-002 |
| [Q-007](261205-test-hang-and-bin-test-skip-discussion.md#q-007-一括実行への上限時間の適用) | 一括実行への上限時間の適用 | 解決済み | Q-001、Q-002、Q-006 | LADR-007 |
| [Q-008](261205-test-hang-and-bin-test-skip-discussion.md#q-008-dotnet-のテストへの上限時間の適用) | dotnet のテストへの上限時間の適用 | 解決済み | Q-001 | LADR-008 |
| [Q-009](261205-test-hang-and-bin-test-skip-discussion.md#q-009-上限時間を指定する単位) | 上限時間を指定する単位 | 解決済み | Q-002、Q-007、Q-010 | LADR-002 |
| [Q-010](261205-test-hang-and-bin-test-skip-discussion.md#q-010-上限時間の変数の名前) | 上限時間の変数の名前 | 解決済み | Q-002、Q-011 | LADR-006 |
| [Q-011](261205-test-hang-and-bin-test-skip-discussion.md#q-011-上限時間の不正な値の扱い) | 上限時間の不正な値の扱い | 解決済み | Q-010 | LADR-006 |
| [Q-012](261205-test-hang-and-bin-test-skip-discussion.md#q-012-見張りのスレッドの上限時間) | 見張りのスレッドの上限時間 | 解決済み | Q-001、Q-006 | LADR-001 |
| [Q-013](261205-test-hang-and-bin-test-skip-discussion.md#q-013-権限に依存するスキップのタグの名前) | 権限に依存するスキップのタグの名前 | 解決済み | Q-004、Q-014 | LADR-004 |
| [Q-014](261205-test-hang-and-bin-test-skip-discussion.md#q-014-ci-の実行の判定の手段) | CI の実行の判定の手段 | 解決済み | Q-004、Q-013 | LADR-004 |
| [Q-015](261205-test-hang-and-bin-test-skip-discussion.md#q-015-想定どおりとした権限のスキップの表示) | 想定どおりとした権限のスキップの表示 | 解決済み | Q-004、Q-013 | LADR-004 |
| [Q-016](261205-test-hang-and-bin-test-skip-discussion.md#q-016-dotnet-のテストへの上限時間の適用の方法) | dotnet のテストへの上限時間の適用の方法 | 解決済み | Q-007、Q-008 | LADR-008 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261205-test-hang-and-bin-test-skip-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 1 (2026-12-05 に残懸念なしを確認)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認

更新予定の成果物: ルートは、string-catalog-sample のテストの 3 ファイル (`string-catalog-filter-sampleTest.cc`、`string-catalog-filter-sample.inject.c`、`string-catalog-filter-sample.inject.h`)、`app/general/bin_internal/run-bin-tests.py`、`app/general/bin_test/test_run_bin_tests_python.py`、`app/general/bin_test/test_check_c_topdown.py`、`app/general/docs/workspace-agent-workflow.md`。framework/testfw は、`bin_internal/exec_test_c_cpp.sh`、`bin_internal/exec_test_dotnet.sh`、`bin_test/test_exec_timeout.py` (新規)、`bin_test/test_subprocedure_reports.py`、`docs/how-to-test.md`。framework/makefw は、`bin_test/test_ident_batch.py`。詳細は最終仕様の「書き込み先のファイル」に記載

受入条件: 最終仕様の AC-01 から AC-13 (13 件)。Linux の局所テストが 10 件 (うち 3 件は CI でも確認)、Windows 側のセッションへの依頼が 1 件 (AC-10)、CI だけで確かめるものが 2 件 (AC-07、AC-11)

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-05 08:30 | 案件の開始 | 次のイテレーションに向けて、統括の指示で全体管理文書と検討用 Markdown を先行して作成。対策元は phase2 の BL-005 と BL-006。実装の着手は、いまのイテレーションの完了後 (BL-006 は案件 `261205-makefw-windows-long-path` の完了後) |
| 2026-12-05 09:13 | ユーザーの回答の記録 | 全問とも推奨案 (Q-001 は C)。Q-005 で Windows 側のセッションでの確認が必須。全 Q を解決済みとして記録 |
| 2026-12-05 12:42 | 簡易 ADR の作成と WBS の見直し | 回答の検証を終え、決定 5 件を `261205-test-hang-and-bin-test-skip-lightadr.md` に記録。項目 4 の作業対象を回答に合わせて見直し、対策元の BL-005 と BL-006 に合意した方針を追記 |
| 2026-12-05 12:43 | 第 1 ゲートの通過 | 全 Q が解決済みで、未解決の懸念がないことを確認。観点別の確認をすべて確認済みとし、検討用 Markdown の合意版を版 1 として記録。最終仕様の作成に着手 |
| 2026-12-05 12:46 | 最終仕様の作成 | `261205-test-hang-and-bin-test-skip-design.md` を作成。対策元の BL-005 と BL-006 を「対応中」へ更新 |
| 2026-12-05 12:46 | 最終仕様の承認の依頼の準備 | 受入条件と整合性の確認を終え、第 2 ゲートの承認待ち。並行する案件との書き込み先の関係を、統括が定めた順序に合わせて更新 |
| 2026-12-05 23:35 | 追加の確認項目の作成 | 最終仕様の案を監査し、回答から一意に決まらない判断 10 件を Q-006 から Q-015 として検討用 Markdown に追記 (版 2)。該当する 3 つの観点を未解決へ戻し、最終仕様の該当箇所に未決定の注記を追加。回答を最終仕様に反映してから、第 2 ゲートの承認を依頼する |
| 2026-12-06 11:30 | 追加の Q の回答の記録 | 追加の Q 10 件の回答を記録した。簡易 ADR と最終仕様へ反映する |
| 2026-12-06 12:05 | 決定事項の記録、最終仕様の改版 (承認の前)、追加の Q | Q-006 から Q-015 の回答を簡易 ADR へ反映 (LADR-001、LADR-002、LADR-004 を更新し、LADR-006 から LADR-008 を追加)。最終仕様の未決定の注記を除き、変数の表記を `TESTFW_TEST_TIMEOUT_SEC` に改め、Q-008 B に合わせて .NET のテストの実行の経路 (`makemain.mk` の `test` から `makesrc_dotnet.mk` の `_test_main`、`exec_test_dotnet.sh` の `dotnet test`) を対象に加え、受入条件に AC-13 を追加。適用の方法は回答から一意に導けないため Q-016 を追加し、検討用 Markdown を版 3 にした |
| 2026-12-06 13:08 | 追加の Q の回答の記録 | 追加の Q 1 件の回答を記録した。簡易 ADR と最終仕様へ反映する |
| 2026-12-06 13:20 | 追加の Q の回答の反映 | Q-016 A を簡易 ADR の LADR-008 に反映 (適用の方法を確定)。最終仕様の「.NET のテストの上限時間」の未決定の注記を、決定の記述に置き換えた。最終仕様と簡易 ADR に、回答や規範から一意に導けない判断が残っていないことを点検し、追加の Q はない。最終仕様の承認待ち |
| 2026-12-07 08:25 | 最終仕様の承認 (第 2 ゲート) | ユーザーが対話で、承認待ちの案件をすべて承認した (「承認待ちの案件をすべて承認します。Windows, wsl で分担して順次進めてください」)。統括 (WSL 側の c-mod-wsl) が作業順を立て、委譲先と Windows 側のセッション (c-mod-win) と連携して進める |
| 2026-12-09 06:26 | 第 3 ゲートの通過 | 全案件の一括提示に対し、ユーザーが対話で「承認」と回答した。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れた |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
