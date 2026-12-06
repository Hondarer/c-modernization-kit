<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-06 11:55:00 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-test-hang-and-bin-test-skip-overview.md` (全体管理文書)、`261205-test-hang-and-bin-test-skip-discussion.md` (検討用 Markdown)、`261205-test-hang-and-bin-test-skip-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 テストの停止と想定外スキップの対策 最終仕様

ファイル名: `261205-test-hang-and-bin-test-skip-design.md`

## 目的

テストの実行の結果が、環境や構成の乱れだけで「終わらない」または「常に失敗」になる 2 つの問題を解消します。

- mock が呼び出しを横取りしないと終わらないテストが、ロックを持ったまま止まり、ほかの担当の make を止める問題です。2026-12-02 に、string-catalog-sample の `worker_stops_when_wait_fails` が約 5 時間止まりました。
- `cc` がなく、シンボリック リンクを作る権限もない手元の Windows で、`make bin-test` が想定外のスキップによって常に失敗する問題です。

利用者は、make とテストを実行する開発者とエージェントです。

## 対象と範囲

### 対象

| 区分 | 対象 | 内容 |
| --- | --- | --- |
| 停止の対策 | `worker_stops_when_wait_fails` (string-catalog-sample) | 見張りのスレッドと停止用の関数で、有限の時間の失敗にする |
| 停止の対策 | testfw の C/C++ のテストの実行スクリプト | テスト 1 件あたりの上限時間を、既定で有効にして設ける |
| 停止の対策 | testfw の .NET のテストの実行スクリプト | C/C++ と同じ変数で、`dotnet test` の実行に上限時間を設ける |
| スキップの対策 | makefw の `test_ident_batch.py` | 偽のコンパイルへ置き換え、`cc` への依存とスキップをなくす |
| スキップの対策 | `run-bin-tests.py` と、シンボリック リンクを作れない場合にスキップするテスト | 権限に依存するスキップのタグを加え、手元では想定どおり、CI では失敗として扱う |

### 対象外

- mock のヘッダーを変更した後に、古いライブラリとリンクする原因そのもの (ビルドの依存関係)。
- 権限のほかの理由による想定外のスキップ (pandoc や node の不足、NuGet ソースへの到達の失敗など)。従来どおり失敗に数え、手元では `BIN_TEST_ARGS=--allow-skips` で回避します。
- 上限時間を超えたテストの原因の調査を助ける機能 (スタックの採取など)。

## 仕様

### 見張りのスレッドによるテストの停止 (string-catalog-sample)

#### 現状

`worker_stops_when_wait_fails` (`string-catalog-filter-sampleTest.cc` の 66 行目から) は、inject の `test_filter_sample_run_worker()` (`string-catalog-filter-sample.inject.c` の 17 行目から) で、ワーカーの本体 `filter_sample_worker_thread_proc` (`string-catalog-filter-sample.c` の 1090 行目から) をテストのスレッドで直接実行します。  
本体は、停止要求 `s_worker_stop_requested` が立つか、`cplat_condvar_wait()` が `CPLAT_OK` と `CPLAT_ERR_TIMEOUT` 以外を返すまでループします。  
テストは、`EXPECT_CALL` で `cplat_condvar_wait()` から `CPLAT_ERR_UNKNOWN` を返してループを抜けさせます。  
mock が呼び出しを横取りしないと、実際の待機が 500 ms ごとに期限切れになり、停止要求を立てる者がいないため、ループが終わりません。

#### inject に追加する停止用の関数

`string-catalog-filter-sample.inject.h` と `string-catalog-filter-sample.inject.c` に、次の関数を追加します。

```c
/* ワーカーへ停止を要求し、待機中のワーカーを起こす。 */
void test_filter_sample_request_worker_stop(void);
```

処理は、製品の `stop_all_workers()` が停止を要求する部分 (`string-catalog-filter-sample.c` の 1176 行目から 1179 行目) と同じです。  
`s_worker_lock` を取得し、`s_worker_stop_requested` を 1 にして、`cplat_condvar_broadcast(s_worker_condvar)` を呼び、ロックを解放します。  
ワーカーのスレッドの終了の待ち合わせは行いません。このテストは、ワーカーの本体をテストのスレッドで実行するためです。

#### テストの変更

`worker_stops_when_wait_fails` を、次のとおり変更します。

1. Act の前に、見張りのスレッドを開始します。見張りは、ワーカーの本体の終了の通知を、上限時間の 10 秒まで待ちます。
2. 上限時間までに通知がなければ、見張りは発動の記録を残し、`test_filter_sample_request_worker_stop()` を呼びます。
3. Act の `test_filter_sample_run_worker(3U, 500U)` が戻ったら、テストのスレッドは見張りへ終了を通知し、見張りのスレッドの終了を待ちます。
4. Assert に、見張りが発動していないことの確認を 1 件加えます。

見張りの待ち合わせには、C++ の標準ライブラリ (`std::thread`、`std::mutex`、`std::condition_variable`) を使います。  
cplat の同期の関数は `Mock_cplat` の差し替えの対象で、mock の状態に左右されない手段が必要なためです。

mock が呼び出しを横取りしない場合の動きは、次のとおりです。  
見張りが 10 秒後に停止を要求し、ワーカーの本体は次の周期までにループを抜けます。  
`EXPECT_CALL` の呼び出しの回数の不一致と、見張りの発動の確認の失敗によって、テストは 11 秒以内に失敗として終わります。

> [!NOTE]
> 上限時間の 10 秒は、このテストの正常な所要時間 (待機の 1 回の呼び出しが mock からすぐに戻る) に対する余裕として置いた値です。testfw の上限時間より先に発動し、失敗の理由がテストの出力に残ります。

停止用の関数の名前は、inject の既存の関数 (`test_filter_sample_prepare_worker_sync` など) と同じ接頭辞 `test_filter_sample_` に合わせています。  
見張りが加える確認の行のタグは、確認のタグの置き場所の規則に従い、行末または文の直前のコメント行に置きます。文の直後のコメント行には置きません。

### testfw のテスト 1 件あたりの上限時間

#### 変数

| 項目 | 内容 |
| --- | --- |
| 変数の名前 | `TESTFW_TEST_TIMEOUT_SEC` |
| 単位と形式 | 秒。0 以上の整数 |
| 既定の値 | 300 (変数が未設定、または空の場合) |
| 無効化 | 0 を指定すると、上限時間を設けない |
| 不正な値 | 整数として解釈できない値の場合は、テストを実行せずにエラーとして終了する |

接頭辞の `TESTFW_` は、testfw の既存の変数 (`TESTFW_QUICKTEST`、`TESTFW_HOME`) に合わせています。  
末尾の `_SEC` は、既存の時間の変数が単位を `_MS` の形で末尾に付けているのに合わせ、秒の単位を名前で示すものです。  
0 を無効の指定とするのは、GNU coreutils の `timeout` が 0 を上限なしとして扱うのと同じ形です。延長と無効化を 1 つの変数で指定できます。

変数は、環境変数として `exec_test_c_cpp.sh` へ渡します。makefw のテンプレートは変更しません。

- 実行ごとの指定は、`make test TESTFW_TEST_TIMEOUT_SEC=600` のように make の引数で行います。環境変数で指定することもできます。
- テスト ディレクトリごとの指定は、そのディレクトリの `makepart.mk` に `export TESTFW_TEST_TIMEOUT_SEC := 600` を書きます。
- 指定の単位は、この 2 つです。テスト ケース 1 件の単位の指定は設けません。
- 不正な値の検証は、変数を読む実行スクリプト (`exec_test_c_cpp.sh` と `exec_test_dotnet.sh`) の両方が、テストの実行の前に行います。

#### 既定の値の根拠

CI の run 47219446999 (2026-12-03、ルート 7f2932c0) の成果物の `results.md` から、Google Test が出力するテスト 1 件の所要時間を集計しました。

| 環境 | 集計した記録の数 | 1 件の最大値 | 最大値のテスト | 10 秒以上の件数 | 一括実行の合計の最大値 |
| --- | --- | --- | --- | --- | --- |
| Windows (`windows-test-results`) | 3,994 | 18,474 ms | porter の `potrFlowControlTest.ready_peer_cache_load_returns_only_complete_time_pairs_during_concurrent_writes` | 1 | 71,481 ms (porter の `potrFlowControlTest`、168 件) |
| Linux (`linux-ol9-test-results`) | 4,091 | 3,012 ms | porter の `certificateRejectionTest.rejects_untrusted_authority` | 0 | 13,360 ms (porter の `certificateTest`、33 件) |

既定の 300 秒は、Windows の最大値の約 16 倍、Linux の最大値の約 100 倍です。  
2026-12-02 のような停止は、テスト 1 件につき 5 分で失敗として終わります。

> [!NOTE]
> 集計した値は Google Test の内部の計測で、プロセスの起動と、Windows の OpenCppCoverage の計測の時間を含みません。CI は `make quicktest` (一括実行) で動くため、Windows の `make test` (個別実行) でのテスト 1 件の実時間は測れていません。余裕を大きく取ったのは、このためです。誤って失敗になるテストが見つかった場合は、そのテスト ディレクトリの `makepart.mk` で延長します。

#### 個別実行 (make test) の動作

`exec_test_c_cpp.sh` の `execute_test_case` (146 行目から) が起動するテストのプロセスに、上限時間を適用します。

- 上限時間を超えた場合は、テストのプロセスと、その子孫のプロセスを止めます。Windows では、テストの実行ファイルを `OpenCppCoverage.exe` の子として起動する場合があるため、プロセス ツリーごと止めます。
- 止めたテストは FAILED として記録します。実行結果には、上限時間を超えたことと、秒数、変数の名前を示す行を加えます。

  ```text
  [  FAILED  ] Timed out after 300 seconds (TESTFW_TEST_TIMEOUT_SEC).
  ```

- 後続のテストは、そのまま実行します。スクリプトの終了コードは、ほかの失敗と同じく非 0 です。
- 上限時間の対象は、テストのプロセスの実行だけです。エビデンスの生成とカバレッジの集計には適用しません。

#### 一括実行 (make quicktest) の動作

`run_all_tests_quick` (432 行目から) は、テストの実行ファイルを 1 回だけ起動します。  
テスト 1 件ごとのプロセスがないため、この 1 回の実行の全体に、次の上限時間を適用します。

```text
一括実行の上限時間 (秒) = TESTFW_TEST_TIMEOUT_SEC + 選択したテストの件数 × 1
```

- 上限時間を超えた場合は、個別実行と同じ方法でプロセスを止めます。
- 止めた後の記録は、テストの実行ファイルが途中で異常終了した場合の既存の動作に従います。実行中だったテストと、まだ実行されていなかったテストを FAILED として記録します。サマリーには、上限時間を超えたことを示す行を加えます。
- `TESTFW_TEST_TIMEOUT_SEC` が 0 の場合は、一括実行にも上限時間を設けません。

> [!NOTE]
> 件数に 1 秒を掛けて加えるのは、テストの件数が多い実行ファイルで、正常な合計の時間が `TESTFW_TEST_TIMEOUT_SEC` を超えないようにするためです。集計した範囲で合計が最も長い Windows の `potrFlowControlTest` は、168 件で約 71 秒 (1 件あたり約 0.43 秒) です。既定の値では、この実行ファイルの上限時間は 468 秒になります。

#### 再テストの判定への影響

再テストの判定の署名は、testfw の `bin_internal/` 直下のスクリプトを含みます。  
`exec_test_c_cpp.sh` の変更の後は、すべてのテスト ディレクトリで、次の `make test` がテストを再実行します。  
`TESTFW_TEST_TIMEOUT_SEC` の値は、署名に含めません。上限時間の値を変えても、合格したテストの結果は変わらないためです。

### .NET のテストの上限時間

#### 実行の経路

.NET のテストは、次の経路で実行されます。

1. `make test` と `make quicktest` は、どちらも `framework/makefw/makefiles/makemain.mk` の 2 フェーズの入口 (203 行目から) から、実行のフェーズ `_test_run` を呼びます。
2. .NET のテスト ディレクトリでは、`framework/makefw/makefiles/makesrc_dotnet.mk` の `_test_main` (78 行目から) が、`TESTSH` (14 行目で `$(TESTFW_HOME)/bin_internal/exec_test_dotnet.sh` を設定) を起動します。
3. `framework/testfw/bin_internal/exec_test_dotnet.sh` は、`make test` と `make quicktest` を区別せず、常に一括で実行します。`list_tests` (51 行目から) で `dotnet test --list-tests` を実行してテストの一覧を得た後、`run_all_tests_batch` の中で `dotnet test` を 1 回だけ実行し (98〜102 行目)、TRX を解析してテストごとの結果を記録します。

対象のテスト ディレクトリは、2026-12-06 の時点で `app/calc.net/test/src/CalcLib.Tests` の 1 件です。

`TESTFW_TEST_TIMEOUT_SEC` は、C/C++ と同じく環境変数として `exec_test_dotnet.sh` へ渡します。`makesrc_dotnet.mk` は変更しません。make の引数と環境変数、および `makepart.mk` の `export` による指定は、`_test_main` が起動するシェルの環境に届きます。

#### 適用の方法

> [!IMPORTANT]
> 未決定。.NET のテストへの上限時間の適用の方法は、検討用 Markdown の確認項目 Q-016 の回答で確定します。この文書は、`dotnet test` の実行の全体に C/C++ の一括実行と同じ式を適用する案で書いています。

`run_all_tests_batch` の `dotnet test` の 1 回の実行の全体に、次の上限時間を適用します。

```text
.NET のテストの上限時間 (秒) = TESTFW_TEST_TIMEOUT_SEC + dotnet test --list-tests が列挙したテストの件数 × 1
```

- 件数は、パラメーター付きテストの重複を除く前の、列挙された行の数です。C/C++ の一括実行で数える「選択したテストの件数」も、パラメーター付きテストのインスタンスを 1 件ずつ数えるためです。
- 上限時間を超えた場合は、C/C++ と同じ手段で、`dotnet` のプロセスと、その子孫のプロセス (テストのホスト `testhost` など) を止めます。
- 止めた後の記録は、`dotnet test` が非 0 で終わった場合の既存の動作 (106〜118 行目。出力の全体とエラーの行をサマリーへ残し、FAILED とする) に従います。サマリーには、上限時間を超えたことと、秒数、変数の名前を示す行を加えます。C/C++ の一括実行で、止めた後の記録を異常終了の既存の動作に従わせるのと同じ扱いです。

  ```text
  Error: dotnet test timed out after 305 seconds (TESTFW_TEST_TIMEOUT_SEC=300, 5 tests).
  ```

- `TESTFW_TEST_TIMEOUT_SEC` が 0 の場合は、上限時間を設けません。
- テストの一覧の取得 (`dotnet test --list-tests`) には、上限時間を適用しません。C/C++ でも、上限時間の対象はテストの実行だけで、一覧の取得 (`--gtest_list_tests`) には適用しないためです。
- `exec_test_dotnet.sh` には再テストの判定の署名がないため、署名への影響はありません。

### test_ident_batch の偽のコンパイル

`framework/makefw/bin_test/test_ident_batch.py` を、次のとおり変更します。

- `setUp` (14 行目から 17 行目) と、`shutil` の import (5 行目) を削除します。
- テスト用の makefile のコンパイルの行 (55 行目の `cc -MMD -c $< -o $@`) を、オブジェクトと `.d` をシェルで書き出す行へ置き換えます。

  ```make
  obj/%.{extension}: %.c
  	printf '%s: %s\n' '$@' '$<' > obj/$*.d; touch $@
  ```

  `{extension}` は、既存のテストと同じく、規則の切り替えに応じて `o` または `obj` になります。

確かめる内容 (`.ident` の一括の生成、Python の起動が 1 回であること、差分の再生成、失敗時にリンクへ進まないこと) は変えません。  
`test_linux` と `test_windows_rules` は、どの環境でも両方を実行します。

### 権限に依存するスキップのタグ

#### 判定

`app/general/bin_internal/run-bin-tests.py` の `is_expected_skip` (142 行目から) に、次の判定を加えます。

| スキップの理由の先頭 | 手元の実行 | CI の実行 |
| --- | --- | --- |
| `[Linux]` または `[Windows]` | 別の OS で起きた場合だけ、想定どおり (変更なし) | 同左 (変更なし) |
| `[Privilege]` | 想定どおり | 想定外 (失敗に数える) |
| 上記のほか | 想定外 (変更なし) | 想定外 (変更なし) |

- CI の実行かどうかは、環境変数 `CI` で判定します。値が空でなければ、CI の実行として扱います。GitHub Actions は、`CI=true` を常に設定します。
- `[Privilege]` のスキップを想定どおりとして扱った場合は、群の結果に `privilege skip: <テストの ID> (<理由>)` の行を出します。実行していないテストがあることを、結果から読み取れるようにするためです。群の合否は変えません。
- `--allow-skips` の動作は変えません。CI で `[Privilege]` のスキップが起きた場合も、ほかの想定外のスキップと同じく扱います。

#### タグを適用するテスト

全 `bin_test/` (14 ディレクトリ) を検索した結果、シンボリック リンクを作れない場合に `skipTest` を呼ぶテストは、次の 2 件です。

| ファイル | テスト | 現在の理由 | 変更後の理由 |
| --- | --- | --- | --- |
| `framework/testfw/bin_test/test_subprocedure_reports.py` (200 行目) | `test_cross_file_definition_and_relative_header_and_symlink_dedup` | `シンボリック リンクを作成できない: ...` | `[Privilege] シンボリック リンクを作成できない: ...` |
| `app/general/bin_test/test_check_c_topdown.py` (754 行目) | `test_symbolic_link_is_excluded` | `[Windows] シンボリック リンクを作成できません: ...` | `[Privilege] シンボリック リンクを作成できません: ...` |

2 件目の `[Windows]` のタグは、Windows で起きるスキップに付いているため、現在の判定では想定外になります。  
同じ形のスキップを洗い出して同じタグを適用することは、権限のタグを加える方針と合わせて合意済みです。2 件目は、その洗い出しで見つかった対象です。このため、Windows 側のセッションでの確認 (AC-10) の対象に `app/general` を加えています。

シンボリック リンクを使うほかのテストは、変更しません。  
makefw の `subdir_build_selftest.py`、`link_objects_selftest.py`、`gcc_pch_selftest.py` は `BIN_TEST_PLATFORM = "linux"` を宣言し、`source_classification_selftest.py` は Windows ではシンボリック リンクを作りません。  
testfw の `test_build_input_signature.py` は、作成に失敗するとコピーへ切り替えます。  
openssl の `test_build_openssl.py` の 2 件は、`[Linux]` のタグで Windows では実行しません。

## 書き込み先のファイル

### ルートのリポジトリ

| ファイル | 操作 | 内容 |
| --- | --- | --- |
| `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc` | 変更 | 見張りのスレッドと、発動していないことの確認 |
| `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sample.inject.c` | 変更 | `test_filter_sample_request_worker_stop()` の追加 |
| `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sample.inject.h` | 変更 | 同上の宣言 |
| `app/general/bin_internal/run-bin-tests.py` | 変更 | `[Privilege]` の判定、結果の行、冒頭の説明 |
| `app/general/bin_test/test_run_bin_tests_python.py` | 変更 | `is_expected_skip` の単体テストの追加 |
| `app/general/bin_test/test_check_c_topdown.py` | 変更 | 754 行目のスキップの理由のタグ |
| `app/general/docs/workspace-agent-workflow.md` | 変更 | 「ビルドとテスト」の節の、スキップの扱いの記載 |
| `framework/testfw`、`framework/makefw` の参照 | 変更 | サブモジュールのコミットの後に更新 |

### framework/testfw (サブモジュール)

| ファイル | 操作 | 内容 |
| --- | --- | --- |
| `bin_internal/exec_test_c_cpp.sh` | 変更 | 上限時間の適用 (`execute_test_case`、`run_all_tests_quick`、変数の検証) |
| `bin_internal/exec_test_dotnet.sh` | 変更 | 上限時間の適用 (`run_all_tests_batch` の `dotnet test`、変数の検証) |
| `bin_test/test_exec_timeout.py` | 新規 | 上限時間の単体テスト (C/C++ と .NET。.NET は、既存の `test_dotnet_path_spaces.py` と同じく偽の `dotnet` のスクリプトを `DOTNET` で指定して確かめる) |
| `bin_test/test_subprocedure_reports.py` | 変更 | 200 行目のスキップの理由のタグ |
| `docs/how-to-test.md` | 変更 | 「個別のテストを行う方法」に、上限時間の節を追加 |

### framework/makefw (サブモジュール)

| ファイル | 操作 | 内容 |
| --- | --- | --- |
| `bin_test/test_ident_batch.py` | 変更 | 偽のコンパイルへの置き換えと、スキップの削除 |

## 並行する案件との関係とコミットの順序

### 着手の前提

- 案件 `261205-makefw-windows-long-path` と `261205-blank-line-migration` の完了とコミットの後に着手します。
- スキップの対策の書き込み先 (`framework/makefw/bin_test`、`framework/testfw/bin_test`) は、案件 `261205-makefw-windows-long-path` の対象と重なります。

### 重なるファイルと順序

| 相手の案件 | 重なるファイル | 順序 |
| --- | --- | --- |
| `261205-test-tag-placement` | `string-catalog-filter-sampleTest.cc` (相手は確認のタグの一括の移動) | 相手を先にします。この案件が加える確認の行は、新しいタグの規則で書きます |
| `261205-porter-test-diagnostics` | `framework/testfw/docs/how-to-test.md` (相手は「テストの構成単位」の節、この案件は「個別のテストを行う方法」の節) | 相手を先にします。節は別ですが、同時に編集しません |
| `261205-checker-run-workflow` | `app/general/docs/workspace-agent-workflow.md` (相手は「ソースの変更」の節、この案件は「ビルドとテスト」の節) | 節は別です。同時に編集せず、直列にします。どちらが先でもかまいません |
| `261205-c-checker-followup` | `app/general/bin_test/test_check_c_topdown.py` (相手はチェッカーの単体テスト、この案件はスキップの理由の 1 行) | 同時に編集せず、直列にします。どちらが先でもかまいません |

testfw への書き込みは、`261204-managed-system`、`261205-porter-test-diagnostics`、`261205-test-tag-placement`、この案件、`261205-service-dispatcher-testfw-mock` の順に直列にします。  
cplat へは書き込みません。

### この案件の中のコミットの順序

1. framework/testfw のコミット (C/C++ と .NET の上限時間、スキップの理由のタグ、文書)。
2. framework/makefw のコミット (`test_ident_batch.py`)。
3. ルートのコミット (`run-bin-tests.py` とその単体テスト、`test_check_c_topdown.py`、`workspace-agent-workflow.md`、string-catalog-sample のテスト、サブモジュールの参照の更新)。

`test_subprocedure_reports.py` の `[Privilege]` のタグは、ルートの `run-bin-tests.py` の変更より前の版では、タグのない理由と同じく想定外として扱われます。  
1 と 3 の間で動作が悪化することはありません。

string-catalog-sample のテストの変更は、testfw の変更に依存しません。先に単独でコミットできます。

## 知見の反映計画

| 反映先 | 反映する内容 |
| --- | --- |
| `framework/testfw/docs/how-to-test.md` | テスト 1 件あたりの上限時間の仕様。変数の名前、既定の値、無効化、実行ごととテスト ディレクトリごとの指定の方法、個別実行と一括実行の違い、.NET のテストへの適用、上限時間を超えた場合の記録 |
| `app/general/docs/workspace-agent-workflow.md` | 権限に依存するスキップは理由を `[Privilege]` で始めること、手元では想定どおり、CI では失敗として扱うこと |
| `framework/testfw/bin_internal/exec_test_c_cpp.sh` と `exec_test_dotnet.sh` のコメント | Windows でプロセス ツリーごと止める理由。OS の仕様に基づく手段を使う場合は、根拠の URL を `see:` の形式で残す |
| `app/general/bin_internal/run-bin-tests.py` の冒頭の説明 | `[Privilege]` のタグと、`CI` による判定 |
| `string-catalog-filter-sampleTest.cc` のコメント | 見張りに C++ の標準ライブラリを使う理由 (mock の状態に左右されないため) |

mock が効かない場合にテストが終わらなくなった 2026-12-02 の経緯と、対策元の残課題一覧が挙げた別の案は、正本へ反映しません。

## 受入条件

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest` の `make test` が成功し、`worker_stops_when_wait_fails` が PASSED になる。対象範囲の `.warn` に内容がない | Linux の局所テスト |
| AC-02 | `worker_stops_when_wait_fails` の `EXPECT_CALL` の動作を一時的に外すと、テストが 15 秒以内に FAILED で終わり、見張りの発動の確認の失敗が出力に残る。確認の後、一時的な変更を元に戻す | Linux の局所テスト |
| AC-03 | 上限時間より長く動くテストを含む実行ファイルに、小さい `TESTFW_TEST_TIMEOUT_SEC` を指定すると、個別実行でそのテストが FAILED として記録され、上限時間を超えたことを示す行が出力され、後続のテストが実行される。テストのプロセスが残らない | Linux の局所テスト (`make bin-test BIN_TEST_ARGS=framework/testfw` の `test_exec_timeout.py`)、CI (Windows と Linux の bin-test) |
| AC-04 | 同じ実行ファイルの一括実行で、実行が上限時間で止まり、実行中だったテストと未実行のテストが FAILED として記録される | Linux の局所テスト (同上)、CI (Windows と Linux の bin-test) |
| AC-05 | `TESTFW_TEST_TIMEOUT_SEC=0` で上限時間が無効になる。整数でない値ではエラーとして終了する。`makepart.mk` の `export` による指定が有効になる | Linux の局所テスト (同上) |
| AC-06 | 既定の値のまま、`framework/testfw`、`app/string-catalog-sample`、`app/calc.net` の `make test` が成功する。対象範囲の `.warn` に内容がない | Linux の局所テスト |
| AC-07 | 既定の値のまま、全 app のテストが成功する | CI (Linux の 3 環境と Windows の `make quicktest`) |
| AC-08 | `test_ident_batch.py` に `cc` の呼び出しと `skipTest` がなく、`make bin-test BIN_TEST_ARGS=framework/makefw` が成功する | Linux の局所テスト |
| AC-09 | `is_expected_skip` の単体テストが、`[Privilege]` の手元と CI の判定、`[Linux]` と `[Windows]` の従来の判定を確かめ、`make bin-test BIN_TEST_ARGS=app/general` が成功する | Linux の局所テスト |
| AC-10 | `cc` と、シンボリック リンクを作る権限のない Windows で、`make bin-test BIN_TEST_ARGS=framework/makefw`、`framework/testfw`、`app/general` を実行すると、想定外のスキップが 0 件で、群がすべて PASSED になる。シンボリック リンクの 2 件は `privilege skip` の行に現れる | Windows 側のセッションへの依頼 |
| AC-11 | CI の `make bin-test` が、Windows と Linux の全環境で成功する。CI では `[Privilege]` のスキップが起きない | CI |
| AC-12 | 変更した Markdown (`how-to-test.md`、`workspace-agent-workflow.md`) の `text_style_jp.py --dry-run` に指摘がない | Linux の局所テスト |
| AC-13 | 応答しない偽の `dotnet` を `DOTNET` で指定し、小さい `TESTFW_TEST_TIMEOUT_SEC` で `exec_test_dotnet.sh` を実行すると、上限時間で `dotnet` とその子孫のプロセスが止まり、上限時間を超えたことを示す行がサマリーに残り、終了コードが非 0 になる。プロセスが残らない。`TESTFW_TEST_TIMEOUT_SEC=0` で上限時間が無効になり、整数でない値ではテストを実行せずにエラーとして終了する | Linux の局所テスト (`make bin-test BIN_TEST_ARGS=framework/testfw` の `test_exec_timeout.py`)、CI (Windows と Linux の bin-test) |

全 app のテストを手元で実行する確認は、受入条件に含めません。全体の確認は CI で行います。  
Windows の `make test` (個別実行) での上限時間の動作は、CI の bin-test の単体テスト (AC-03) で確かめます。

## 未確認の事項

| 事項 | 確かめる時点と方法 |
| --- | --- |
| Windows の Git Bash で、テストのプロセスと `OpenCppCoverage.exe` の子のプロセスを止める具体的な手段 (`timeout` コマンドの有無、プロセス ツリーの停止の方法) | 着手時に、Windows 側のセッションまたは CI の Windows で確かめる。AC-03 と AC-04 の単体テストが Windows で成功することで受け入れる。Linux と Windows の両方で停止を実装することは合意済みで、確かめるのは手段の選択だけである。Windows には、プロセス ツリーを止める標準のコマンド (`taskkill /T /F`) がある |
| Windows の `make test` (個別実行) で、テスト 1 件の実時間が 300 秒を超えるテストの有無 | 測定の手段がない (CI は一括実行)。見つかった場合は、そのテスト ディレクトリの `makepart.mk` で延長する |
| テスト ディレクトリの `makepart.mk` の `export` が、`exec_test_c_cpp.sh` の環境へ届くこと | 着手時に確かめる (AC-05) |
| 偽のコンパイルが書き出す `.d` で、`_ident.mk` の一括の生成が従来と同じ結果になること。MSYS のシェルでの `printf` と `touch` の動作 | 着手時に確かめる (AC-08、AC-10) |
| Windows の Git Bash で、`dotnet` とテストのホスト (`testhost`) のプロセス ツリーを、C/C++ と同じ手段で止められること | 着手時に、C/C++ の手段の選択とあわせて確かめる。AC-13 の単体テストが Windows の CI で成功することで受け入れる |
| `makepart.mk` の `export` と make の引数による指定が、`exec_test_dotnet.sh` の環境へ届くこと | 着手時に確かめる (`app/calc.net` のテスト ディレクトリで、一時的な指定によって確かめ、確認の後に元へ戻す) |
| Windows 側のセッションの環境で、環境変数 `CI` が設定されていないこと | AC-10 の依頼の際に確かめる |
| 対象の `bin_test` の Windows での所要時間 (合わせて 10 分程度の見込み) | AC-10 の実行で測る |
