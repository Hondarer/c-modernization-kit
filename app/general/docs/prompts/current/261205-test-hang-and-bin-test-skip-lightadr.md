<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-08 00:52:17 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QX58Mr98Ysb42caFt
稼働 OS: Linux (WSL)
上流文書: `261205-test-hang-and-bin-test-skip-overview.md` (全体管理文書)、`261205-test-hang-and-bin-test-skip-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 テストの停止と想定外スキップの対策 簡易 ADR

ファイル名: `261205-test-hang-and-bin-test-skip-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-終わらないテストを有限の時間で失敗させる手段) | 終わらないテストを有限の時間で失敗させる手段 | 2026-12-06 | [Q-001](261205-test-hang-and-bin-test-skip-discussion.md#q-001-終わらないテストを有限の時間で失敗させる手段)、[Q-012](261205-test-hang-and-bin-test-skip-discussion.md#q-012-見張りのスレッドの上限時間) |
| [LADR-002](#ladr-002-testfw-の上限時間の既定の扱い) | testfw の上限時間の既定の扱い | 2026-12-06 | [Q-002](261205-test-hang-and-bin-test-skip-discussion.md#q-002-testfw-の上限時間の既定の扱い)、[Q-006](261205-test-hang-and-bin-test-skip-discussion.md#q-006-上限時間の既定の値)、[Q-009](261205-test-hang-and-bin-test-skip-discussion.md#q-009-上限時間を指定する単位) |
| [LADR-003](#ladr-003-test_ident_batch-の-cc-への依存の除去) | test_ident_batch の cc への依存の除去 | 2026-12-05 | [Q-003](261205-test-hang-and-bin-test-skip-discussion.md#q-003-test_ident_batch-の-cc-への依存の扱い) |
| [LADR-004](#ladr-004-権限に依存するスキップの扱い) | 権限に依存するスキップの扱い | 2026-12-06 | [Q-004](261205-test-hang-and-bin-test-skip-discussion.md#q-004-シンボリック-リンクを作れない環境のスキップの扱い)、[Q-013](261205-test-hang-and-bin-test-skip-discussion.md#q-013-権限に依存するスキップのタグの名前)、[Q-014](261205-test-hang-and-bin-test-skip-discussion.md#q-014-ci-の実行の判定の手段)、[Q-015](261205-test-hang-and-bin-test-skip-discussion.md#q-015-想定どおりとした権限のスキップの表示) |
| [LADR-005](#ladr-005-手元の-windows-での確認) | 手元の Windows での確認 | 2026-12-05 | [Q-005](261205-test-hang-and-bin-test-skip-discussion.md#q-005-手元の-windows-での確認の要否) |
| [LADR-006](#ladr-006-上限時間の変数の名前と不正な値) | 上限時間の変数の名前と不正な値 | 2026-12-06 | [Q-010](261205-test-hang-and-bin-test-skip-discussion.md#q-010-上限時間の変数の名前)、[Q-011](261205-test-hang-and-bin-test-skip-discussion.md#q-011-上限時間の不正な値の扱い) |
| [LADR-007](#ladr-007-一括実行への上限時間の適用) | 一括実行への上限時間の適用 | 2026-12-06 | [Q-007](261205-test-hang-and-bin-test-skip-discussion.md#q-007-一括実行への上限時間の適用) |
| [LADR-008](#ladr-008-net-のテストへの上限時間の適用) | .NET のテストへの上限時間の適用 | 2026-12-06 | [Q-008](261205-test-hang-and-bin-test-skip-discussion.md#q-008-dotnet-のテストへの上限時間の適用)、[Q-016](261205-test-hang-and-bin-test-skip-discussion.md#q-016-dotnet-のテストへの上限時間の適用の方法) |

## LADR-001 終わらないテストを有限の時間で失敗させる手段

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

string-catalog-sample のテスト `worker_stops_when_wait_fails` は、mock が呼び出しを横取りしないと終わりません。2026-12-02 に、このテストがロックを持ったまま約 5 時間止まり、ほかの担当の make を止めました (対策元は `261130-consumable-backlog-items-phase2-backlog.md` の BL-005)。このテストだけを直すか、testfw の共通の処理で止めるか、両方を行うかを決める必要がありました。

### 得られた事実

- テスト (`app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc` の 66 行目から) は、inject の `test_filter_sample_run_worker()` で、ワーカーの本体 `filter_sample_worker_thread_proc` (`string-catalog-filter-sample.c` の 1090 行目から) をテストのスレッドで直接実行します (2026-12-05 にソースで確認)。
- ワーカーの本体は、停止要求 (`s_worker_stop_requested`) が立つか、`cplat_condvar_wait()` が `CPLAT_OK` と `CPLAT_ERR_TIMEOUT` 以外を返すまでループします。mock が横取りしないと、実際の待機が 500 ms ごとに期限切れになり、停止要求を立てる者がいないため、ループが終わりません (同上)。
- 対策元の BL-005 が挙げた「mock の既定の動作を、一定の回数の後に失敗を返すものにする」案は、mock そのものが呼ばれない場合には働きません (同上)。
- testfw の実行スクリプト (`framework/testfw/bin_internal/exec_test_c_cpp.sh`) には、テスト 1 件あたりの上限時間の仕組みがありません (同上)。

### 決定

次の 2 つを両方とも行います。

- `worker_stops_when_wait_fails` に見張りのスレッドを置きます。見張りの上限時間は 10 秒です。上限時間を過ぎたら、inject に追加する停止用の関数でワーカーを止め、テストを失敗にします。
- testfw の実行スクリプトに、テスト 1 件あたりの上限時間を設けます。上限を超えたテストのプロセスを止め、失敗として記録します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:06 | [Q-001](261205-test-hang-and-bin-test-skip-discussion.md#q-001-終わらないテストを有限の時間で失敗させる手段) | C: このテストだけを見張りのスレッドと停止用の関数で直す案と、testfw の実行スクリプトにテスト 1 件あたりの上限時間を設ける案の、両方を行う | なし | 新規に決定 |
| 2026-12-06 11:19 | [Q-012](261205-test-hang-and-bin-test-skip-discussion.md#q-012-見張りのスレッドの上限時間) | A: 見張りのスレッドの上限時間を 10 秒にする | なし | 決定を補足 (見張りの上限時間を 10 秒とした) |

## LADR-002 testfw の上限時間の既定の扱い

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

testfw の上限時間を既定で有効にすると、指定を忘れた実行でも停止を防げます。一方、正常でも時間のかかるテストが上限を超えると、誤って失敗になります。既定で有効にするか、指定した場合だけ有効にするかを決める必要がありました。

### 得られた事実

- 2026-12-02 の停止は、上限時間の指定のない通常の `make test` で起きました (対策元の BL-005)。
- 回答の時点では、全 app のテスト 1 件あたりの所要時間の最大値を測っていませんでした。値は、Linux と CI の Windows の結果から最大値を集計し、最終仕様で提示して第 2 ゲートで承認を受ける前提で質問しました (検討用 Markdown の Q-002 の Context)。
- 最終仕様の作成時 (2026-12-05) に、CI の run 47219446999 (2026-12-03) の成果物 `windows-test-results` と `linux-ol9-test-results` の `results.md` から、Google Test が出力するテスト 1 件の所要時間を集計しました。最大値は、Windows が 18,474 ms (porter の `potrFlowControlTest.ready_peer_cache_load_returns_only_complete_time_pairs_during_concurrent_writes`)、Linux が 3,012 ms (porter の `certificateRejectionTest.rejects_untrusted_authority`) です。10 秒以上のテストは、Windows の 1 件だけです。

### 決定

testfw のテスト 1 件あたりの上限時間を、既定で有効にします。既定の値は 300 秒です。延長と無効化 (0 の指定) は、実行ごと (make の引数または環境変数) と、テスト ディレクトリごと (そのディレクトリの `makepart.mk` の `export`) の 2 つの単位で指定できます。テスト ケース 1 件の単位の指定は設けません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:06 | [Q-002](261205-test-hang-and-bin-test-skip-discussion.md#q-002-testfw-の上限時間の既定の扱い) | A: 既定で有効にする (値は実測に基づき最終仕様で提示し、変数で延長と無効化ができる) | なし | 新規に決定 |
| 2026-12-06 11:19 | [Q-006](261205-test-hang-and-bin-test-skip-discussion.md#q-006-上限時間の既定の値) | A: 既定の値を 300 秒にする | なし | 決定を補足 (既定の値を 300 秒とした) |
| 2026-12-06 11:19 | [Q-009](261205-test-hang-and-bin-test-skip-discussion.md#q-009-上限時間を指定する単位) | A: 延長と無効化を、実行ごとと、テスト ディレクトリごとの 2 つの単位で指定できるようにする | なし | 決定を変更 (指定の単位を「テストごと、または実行ごと」から「実行ごとと、テスト ディレクトリごと」に改めた) |

## LADR-003 test_ident_batch の cc への依存の除去

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

makefw の `bin_test/test_ident_batch.py` は、`cc` のない環境でスキップします。`run-bin-tests.py` は、このスキップを想定外のスキップとして失敗に数えます (対策元は `261130-consumable-backlog-items-phase2-backlog.md` の BL-006)。テストから `cc` への依存をなくすか、OS でコンパイラを分けるか、既存の `--allow-skips` の運用のままにするかを決める必要がありました。

### 得られた事実

- `test_ident_batch.py` の `setUp` は、`shutil.which('cc')` が `None` なら `skipTest('cc is not found')` を呼びます (16〜17 行目)。テスト用の makefile は、`cc -MMD -c $< -o $@` でオブジェクトと `.d` を作ります (55 行目)。2026-12-05 にソースで確認しました。
- このテストが確かめているのは `_ident.mk` の規則 (`.ident` の一括の生成、Python の起動が 1 回であること、差分の再生成、失敗時にリンクへ進まないこと) で、コンパイルの結果は確かめていません (同上)。
- `app/general/bin_internal/run-bin-tests.py` の `is_expected_skip` (142 行目から) は、理由が `[Linux]` または `[Windows]` で始まり、別の OS で起きたスキップだけを想定どおりとします (同上)。
- 2026-12-03 の CI (run 47219446999) の Windows のログでは、makefw の `test_*.py` は 68 件を実行して成功し、想定外のスキップの記録はありません。問題が起きるのは、`cc` のない手元の Windows です (検討用 Markdown の Q-003 の Context)。

### 決定

`test_ident_batch.py` のテスト用の makefile のコンパイルの行を、シェルでオブジェクトと `.d` を書き出す偽のコンパイルへ置き換えます。`cc` への依存と、`cc` がない場合のスキップをなくします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:06 | [Q-003](261205-test-hang-and-bin-test-skip-discussion.md#q-003-test_ident_batch-の-cc-への依存の扱い) | A: 偽のコンパイルへ置き換え、cc への依存とスキップをなくす | なし | 新規に決定 |

## LADR-004 権限に依存するスキップの扱い

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

testfw の `bin_test/test_subprocedure_reports.py` は、シンボリック リンクを作れない Windows でスキップします。このスキップも、想定外のスキップとして失敗に数えられます (対策元は BL-006)。権限に依存するスキップを `run-bin-tests.py` でどう扱うかを決める必要がありました。

### 得られた事実

- `test_cross_file_definition_and_relative_header_and_symlink_dedup` (`test_subprocedure_reports.py` の 188 行目から) は、シンボリック リンクの作成が `OSError` になると、`skipTest("シンボリック リンクを作成できない: ...")` を呼びます (196〜200 行目)。理由が `[Linux]` や `[Windows]` で始まらないため、想定外のスキップになります (2026-12-05 にソースで確認)。
- 2026-12-03 の CI (run 47219446999) の Windows のログでは、testfw の `test_*.py` は 133 件を実行して成功し、想定外のスキップの記録はありません。CI のランナーは管理者のアカウントで動き、シンボリック リンクを作れます (検討用 Markdown の Q-004 の Context)。
- 同じ形のスキップが、`app/general/bin_test/test_check_c_topdown.py` の `test_symbolic_link_is_excluded` にもあります (752〜754 行目)。理由は `[Windows] シンボリック リンクを作成できません: ...` で、Windows で起きるため、`is_expected_skip` は想定外と判定します (2026-12-05 に全 `bin_test/` を検索して確認)。
- makefw の `subdir_build_selftest.py`、`link_objects_selftest.py`、`gcc_pch_selftest.py` は `BIN_TEST_PLATFORM = "linux"` を宣言し、Windows では実行されません。`source_classification_selftest.py` は `os.name != "nt"` の場合だけシンボリック リンクを作ります。testfw の `test_build_input_signature.py` は、作成に失敗するとコピーへ切り替えます。これらは、権限によるスキップを起こしません (同上)。

### 決定

`run-bin-tests.py` に、権限に依存するスキップを表す理由のタグ `[Privilege]` を加えます。このタグで始まる理由のスキップは、手元の実行では想定どおりとして扱い、CI では従来どおり失敗にします。CI の実行かどうかは、環境変数 `CI` が空でないことで判定します。手元の実行で想定どおりとして扱ったスキップは、群の結果に行を出して示します。同じ形のスキップを洗い出し、同じタグを適用します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:06 | [Q-004](261205-test-hang-and-bin-test-skip-discussion.md#q-004-シンボリック-リンクを作れない環境のスキップの扱い) | A: 権限に依存するスキップのタグを加え、手元では想定どおり、CI では失敗として扱う | なし | 新規に決定 |
| 2026-12-06 11:19 | [Q-013](261205-test-hang-and-bin-test-skip-discussion.md#q-013-権限に依存するスキップのタグの名前) | A: タグの名前を `[Privilege]` にする | なし | 決定を補足 (タグの名前を確定) |
| 2026-12-06 11:19 | [Q-014](261205-test-hang-and-bin-test-skip-discussion.md#q-014-ci-の実行の判定の手段) | A: 環境変数 `CI` が空でない場合を、CI の実行とする | なし | 決定を補足 (CI の判定の手段を確定) |
| 2026-12-06 11:19 | [Q-015](261205-test-hang-and-bin-test-skip-discussion.md#q-015-想定どおりとした権限のスキップの表示) | A: 想定どおりとした権限のスキップを、群の結果に行として出す | なし | 決定を補足 (表示を追記) |
| 2026-12-08 00:52 | 実施の結果 (作業 4.4、4.6) | なし (ユーザーの判断を要しない記録) | なし | 決定は変えない。最終仕様の作成の後に案件 261205-c-checker-followup (ルート 1122439c) が追加した `test_untracked_symbolic_link_is_excluded` の同じ形のスキップにも、決定の「同じ形のスキップに同じタグを適用する」に従って `[Privilege]` を付けた。最終仕様が列挙した 2 件より 1 件多い (第 3 ゲートで提示する) |

## LADR-005 手元の Windows での確認

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

BL-006 の問題は、`cc` がなく、シンボリック リンクを作る権限もない Windows だけで起きます。CI の Windows のランナーには両方があるため、CI では対策の効果を直接は確かめられません。受入に、手元の Windows での実行の確認を必須にするかを決める必要がありました。

### 得られた事実

- CI の Windows のランナーでは、`test_ident_batch.py` と `test_subprocedure_reports.py` の該当のテストが実行され、スキップになりません (run 47219446999 のログ。検討用 Markdown の Q-003 と Q-004 の Context)。
- 対象の `bin_test` だけの実行 (`make bin-test BIN_TEST_ARGS=framework/makefw` と `framework/testfw`) は、合わせて 10 分程度の見込みです (検討用 Markdown の Q-005 の Context。実測ではありません)。

### 決定

BL-006 の対策の受入に、Windows 側のセッションでの実行の確認を必須にします。Windows 側のセッションに対象の `bin_test` の実行を依頼し、想定外のスキップが 0 件になることを確かめます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:06 | [Q-005](261205-test-hang-and-bin-test-skip-discussion.md#q-005-手元の-windows-での確認の要否) | A: Windows 側のセッションでの実行の確認を必須にする | なし | 新規に決定 |

## LADR-006 上限時間の変数の名前と不正な値

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

testfw の上限時間を指定する変数の名前と、変数に不正な値が指定された場合の扱いを決める必要がありました。

### 得られた事実

- testfw の既存の変数は、接頭辞 `TESTFW_` を使います (`TESTFW_QUICKTEST`、`TESTFW_HOME`)。既存の時間の変数は、単位を `_MS` の形で末尾に付けています (検討用 Markdown の Q-010 の Context)。
- 実行スクリプトは、テストの実行ファイルがない場合なども、エラーとして終了します (検討用 Markdown の Q-011 の Recommendation)。

### 決定

変数の名前は `TESTFW_TEST_TIMEOUT_SEC` とし、値は秒の単位の 0 以上の整数とします。0 以上の整数として解釈できない値が指定された場合は、テストを実行せずに、エラーとして終了します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-06 11:19 | [Q-010](261205-test-hang-and-bin-test-skip-discussion.md#q-010-上限時間の変数の名前) | B: `TESTFW_TEST_TIMEOUT_SEC` にする | なし | 新規に決定 |
| 2026-12-06 11:19 | [Q-011](261205-test-hang-and-bin-test-skip-discussion.md#q-011-上限時間の不正な値の扱い) | A: テストを実行せずに、エラーとして終了する | なし | 決定を補足 (不正な値の扱いを追記) |

## LADR-007 一括実行への上限時間の適用

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

`make quicktest` (一括実行) は、テストの実行ファイルを 1 回だけ起動するため、テスト 1 件ごとのプロセスがありません。一括実行に上限時間をどう適用するかを決める必要がありました。

### 得られた事実

- `exec_test_c_cpp.sh` の `run_all_tests_quick` (432 行目から) は、テストの実行ファイルを 1 回だけ起動します (2026-12-05 にソースで確認)。
- CI は `make quicktest` で動きます。CI の run 47219446999 で一括実行の合計が最も長い Windows の `potrFlowControlTest` は、168 件で約 71 秒 (1 件あたり約 0.43 秒) です (検討用 Markdown の Q-007 の Context)。

### 決定

一括実行では、実行の全体に「`TESTFW_TEST_TIMEOUT_SEC` + 選択したテストの件数 × 1 秒」の上限時間を適用します。`TESTFW_TEST_TIMEOUT_SEC` が 0 の場合は、一括実行にも上限時間を設けません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-06 11:19 | [Q-007](261205-test-hang-and-bin-test-skip-discussion.md#q-007-一括実行への上限時間の適用) | A: 実行の全体に「上限時間 + 選択したテストの件数 × 1 秒」を適用する | なし | 新規に決定 |

## LADR-008 .NET のテストへの上限時間の適用

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

testfw の上限時間を、C/C++ のテストだけでなく .NET のテストにも設けるかを決める必要がありました。

### 得られた事実

- .NET のテストは、`framework/makefw/makefiles/makesrc_dotnet.mk` の `_test_main` (78 行目から) が起動する `framework/testfw/bin_internal/exec_test_dotnet.sh` で実行されます。`make test` と `make quicktest` を区別せず、`dotnet test` を 1 回だけ一括で実行します (98〜102 行目)。上限時間の仕組みはありません (2026-12-06 にソースで確認)。
- テストのプロジェクトは、`app/calc.net/test/src/CalcLib.Tests` の 1 件です (同上)。
- 2026-12-02 の停止は C/C++ のテストで起き、.NET のテストが止まった記録は対策元の残課題一覧にありません (検討用 Markdown の Q-008 の Context)。

### 決定

.NET のテストにも、C/C++ と同じ変数 (`TESTFW_TEST_TIMEOUT_SEC`) で上限時間を設けます。対象に、`exec_test_dotnet.sh` による `dotnet test` の実行の経路を加えます。

適用の方法は、C/C++ の一括実行 (LADR-007) と同じです。`dotnet test` の 1 回の実行の全体に「`TESTFW_TEST_TIMEOUT_SEC` + `dotnet test --list-tests` が列挙したテストの件数 × 1 秒」の上限時間を適用し、超えた場合は C/C++ と同じ手段で、`dotnet` とその子孫のプロセス (テストのホスト `testhost` など) をプロセス ツリーごと止めます。止めた後の記録は、`dotnet test` が非 0 で終わった場合の既存の動作に従い、サマリーに上限時間を超えたことを示す行を加えます。テストの一覧の取得 (`dotnet test --list-tests`) には上限時間を適用しません。`dotnet test` の `--blame-hang-timeout` は使いません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-06 11:19 | [Q-008](261205-test-hang-and-bin-test-skip-discussion.md#q-008-dotnet-のテストへの上限時間の適用) | B: .NET にも上限時間を設ける (推奨の A とは異なる) | なし | 新規に決定 |
| 2026-12-06 13:05 | [Q-016](261205-test-hang-and-bin-test-skip-discussion.md#q-016-dotnet-のテストへの上限時間の適用の方法) | A: `dotnet test` の実行の全体に、C/C++ の一括実行と同じ式の上限時間を適用し、プロセス ツリーごと止める | なし | 決定を補足 (適用の方法を確定) |
