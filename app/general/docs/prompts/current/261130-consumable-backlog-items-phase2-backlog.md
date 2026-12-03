<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-04 08:04:00 JST
最終更新エージェント: claude code (Opus 5.5。一括進行の統括 c-modernization-kit-9e から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-consumable-backlog-items-phase2-overview.md` (全体管理文書)、`261130-consumable-backlog-items-phase2-discussion.md` (検討用 Markdown)、`261130-consumable-backlog-items-phase2-lightadr.md` (簡易 ADR)、`261130-consumable-backlog-items-phase2-design.md` (最終仕様)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 消化可能な残課題 第 2 期 残課題一覧

ファイル名: `261130-consumable-backlog-items-phase2-backlog.md`

## 案件の識別

案件名: `261130-consumable-backlog-items-phase2`  
作成日: `2026-11-30`  
整理状態: 整理済み

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録したものです。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理しています。当該作業中に解消した問題や、仕様・制約として容認した問題点は整理時に除外しています。後続の継続作業でこの文書の残課題を対策する場合は、このファイルや記載を削除せず、継続作業の開始時から進行に応じて各項目の状態および経緯と対処を随時更新します。また、フェーズ分けした対策で未対処の項目がある場合は、最新作業の backlog にも転記します。各項目はチケット管理システム (GitHub Issues、Jira など) への起票にそのまま利用できる詳細度・具体性で記載されています。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-002 | porterSendRecvTest の tcp_allocation_failure_test.cc のファイル名とスイート名が lowerCamelCase でない | 作業中摘出 | 低 | 未着手 |
| BL-003 | Windows で inject ファイルやフィルター ファイルを削除しても、古いコピーが使われ続ける可能性がある (makefw の案件へ移管) | 過去 backlog からの転記 | 低 | 移管先で対策済み (makefw df3c627、記録 8eb591d) |
| BL-004 | 確認のタグを行末に置く規則のため、120 桁を超える確認の文が不自然に折り返される | 作業中摘出 | 低 | 未着手 |
| BL-005 | string-catalog-filter-sampleTest の worker_stops_when_wait_fails は、mock が呼び出しを横取りしないと終わらない | 作業中摘出 | 中 | 未着手 |
| BL-006 | Windows の bin-test で、環境に依存するスキップが想定外のスキップとして失敗に数えられる | 作業中摘出 | 低 | 未着手 |
| BL-007 | BOM のない PowerShell のスクリプトが残っている | 作業中摘出 | 低 | 未着手 |
| BL-008 | cjson、lua、sqlite の test が libsrc と src の順序を定めず、clean の直後の make -j で mock のライブラリのリンクに失敗する | 作業中摘出 | 低 | 未着手 |
| BL-009 | Windows で一時ディレクトリのパスが長いと、testfw の test_long_add_srcs_keeps_recipes_short が MAX_PATH の制約で失敗する | 作業中摘出 | 低 | 未着手 |

## BL-002 porterSendRecvTest の tcp_allocation_failure_test.cc のファイル名とスイート名が lowerCamelCase でない

### 概要と問題点

- **現状の事象**: `app/porter/test/src/integration/porterSendRecvTest/tcp_allocation_failure_test.cc` は、スイート名が `tcp_allocation_failure_test` で、ファイル名と一致しますが、同じディレクトリのほかのファイル (`handleConcurrencyTest.cc` など) と異なり lowerCamelCase ではありません。
- **本来あるべき姿**: [テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の例 (`sampleFooTest.cc` と `TEST_F(sampleFooTest, ...)`) と同じく、ファイル名とスイート名が lowerCamelCase で一致する状態です (例: `tcpAllocationFailureTest`)。

### 経緯と見送り理由

- **摘出契機**: この案件の BL-008 (`certificateTest.cc` のスイートの分割) のために、porter の結合テストのファイルとスイートの対応を調べた際に気付きました。
- **今回の見送り理由**: この案件の対象の 11 件に含まれません。

### 影響範囲とリスク

- **影響対象**: `tcp_allocation_failure_test.cc` と、テスト エビデンスのスイート名。
- **放置した場合のリスク**: 命名の不統一が残り、`--gtest_filter` の指定やエビデンスの検索で名前の規則を推測できません。動作への影響はありません。

### 推奨される対応策

- **恒久対応案**: ファイル名を `tcpAllocationFailureTest.cc`、スイート名を `tcpAllocationFailureTest` に改めます。テスト名の命名規則 (lowerCamelCase) を `how-to-test.md` に明記するかもあわせて判断します。
- **参考情報**: `framework/testfw/docs/how-to-test.md` の「ディレクトリ名を対象ソースに一致させる」と「テスト ファイルとスイート名を一致させる」。

## BL-003 Windows で inject ファイルやフィルター ファイルを削除しても、古いコピーが使われ続ける可能性がある (makefw の案件へ移管)

### 概要と問題点

- **現状の事象 (読解による推定、未検証)**: Windows は、テスト ディレクトリへ引き込むソースをすべてコピーで引き込みます。コピーの規則 (`framework/makefw/makefiles/makesrc_c_cpp.mk` と `makelibsrc_c_cpp.mk` の `generate_cp_src_rule`) の前提条件は、コピー元と、存在する inject ファイルとフィルター ファイルだけです。inject ファイルやフィルター ファイルを削除しても、コピーが最新と判定され、作り直されないと考えられます (makefw 432f29a)。inject ファイルを削除した場合はコンパイルが失敗し、フィルター ファイルを削除した場合はフィルターを通した古い内容のままコンパイルされます。
- **本来あるべき姿**: inject ファイルやフィルター ファイルを追加または削除した次のビルドで、コピーがその時点の構成で作り直される状態です。

### 経緯と見送り理由

- **摘出契機**: 過去 backlog からの転記 ([261125-makefw-backlog](../../../../../framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md) の BL-002)。この案件の対象の 11 件の 1 つです。
- **今回の見送り理由**: makefw の別の案件 [261201 テスト ソース複製の再生成](../../../../../framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md) が、同じ `generate_cp_src_rule` と `_collect_srcs.mk` の `_MAKEFW_FORCED_COPY_TARGETS` を作り直します。同じ規則を 2 つの案件で別の方式に作り直さないため、ユーザーの回答 (検討用 Markdown の Q-013、選択肢 A、2026-12-01 19:01:33) により、対策を makefw の案件へ移管しました。この案件では、Windows での再現の確認と対策を行っていません。

### 影響範囲とリスク

- **影響対象**: Windows の既存の作業ツリーで、テスト ディレクトリの inject ファイルやフィルター ファイルを削除する変更を取り込んだ利用者。新しく取得した作業ツリーと CI では起きません。
- **放置した場合のリスク**: 原因の分かりにくいコンパイルの失敗や、古い内容のままのテストの実行が起き、`make clean` を要します。

### 推奨される対応策

- **恒久対応案**: 移管先の makefw の案件で、inject ファイルとフィルター ファイルの削除の後に複製が置き換わることを、対策と確認 (Linux と Windows) の対象に含めます。移管先の案件が複製を作り直すかの判定方式を決める際に、この事象を検出できることを確かめます。移管先の案件の検討用 Markdown (2026-12-01 18:52:56 に保存) の Q-001 には「日付とサイズの不一致を判定する」という補足が記入されており、この方式で inject ファイルとフィルター ファイルの削除を検出できるかは、移管先の案件の設計で決まります。移管先の案件がこの事象を対象に含めない場合は、この項目を未着手の残課題として扱います。
- **参考情報**: 移管先の全体管理文書 `framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md`、対策元の `framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md` の BL-002、この案件の簡易 ADR の LADR-009。

### 継続作業での経緯と対処

- **2026-12-03**: 移管先の makefw の案件 `261201-makefw-test-src-copy-regeneration` が対策を完了しました。テスト用ソースの複製を記録と照合し、手で編集された複製や構成の変わった複製を、ビルドのたびに作り直します (makefw df3c627)。CI の結果は移管先の記録 (makefw 8eb591d) にあります。この案件は、複製の規則を変更していません。

## BL-004 確認のタグを行末に置く規則のため、120 桁を超える確認の文が不自然に折り返される

### 概要と問題点

- **現状の事象**: テストのタグの検査 (`text_style_jp.py --mode cpp` の `test-comment-assertion-check` と `test-comment-on-call-state`) は、`EXPECT_*`、`ASSERT_*`、`ON_CALL` のタグを、同じ文の中か行末に置くことを求めます。文とタグを合わせて 120 桁を超えると、clang-format は文の側を折り返します。その結果、`EXPECT_TRUE(\n    ok); // [確認_正常系] - ...` のように、短い文が引数の途中で折り返されます。2026-12-03 に、第一者の C/C++ へ clang-format を適用した際 (cplat 4b966274、porter 5633735、ルート a972b46e など) に多数生じました。
- **本来あるべき姿**: 文は 1 行のまま読め、タグも確認ごとに 1 つずつ対応する状態です。

### 経緯と見送り理由

- **摘出契機**: 統括の CI 外のチェックで clang-format の違反 (184 本) が見つかり、この案件で対処した際に気付きました。確認のマクロを含まない文は、タグを文の直前の行へ移して折り返しを避けました。確認のマクロを含む文は、検査の規則のため移せませんでした。
- **今回の見送り理由**: 検査の規則 (docsfw の `text_style_jp_frontends.py`) と testfw のタグの規範の変更を伴い、この案件の対象の 11 件に含まれません。

### 影響範囲とリスク

- **影響対象**: 行末にタグを置く確認の文のうち、タグと合わせて 120 桁を超えるもの (cplat、porter、ルートの app、cjson、lua、sqlite、zlib のテスト)。
- **放置した場合のリスク**: テストのコードが読みにくくなります。テストの成否とエビデンスの集計には影響しません。

### 推奨される対応策

- **恒久対応案**: 確認のタグを、確認の文の直前の独立したコメント行にも置けるよう、検査の規則とエビデンスの抽出 (`test_subprocedures.py` などのタグの対応付け) を拡張し、[テスト フェーズ](../../../../../framework/testfw/docs/about-test-phase.md) に置き場所の規則を記載します。拡張の後、折り返された確認の文のタグを前の行へ移し、文を 1 行に戻します。
- **参考情報**: タグの移動に使った手順 (この案件の作業記録)。確認のマクロを含まない文で、120 桁を超えるものと、複数行に折り返されたものの行末のタグを、文の直前の行へ移しました。

## BL-005 string-catalog-filter-sampleTest の worker_stops_when_wait_fails は、mock が呼び出しを横取りしないと終わらない

### 概要と問題点

- **現状の事象**: `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc` の `worker_stops_when_wait_fails` は、`NiceMock<Mock_cplat>` の `cplat_condvar_wait` が間隔 500 ms の呼び出しで `CPLAT_ERR_UNKNOWN` を返すことを前提に、ワーカーが待機の失敗で止まることを確かめます。mock が呼び出しを横取りしないと、実際の待機が 500 ms ごとに成功し続け、ワーカーが止まりません。2026-12-02 14:08 から約 5 時間、このテストがロックを持ったまま止まり、統括がプロセス グループを停止しました。当時は、別の案件が `mock_cplat` を変更した直後で、古い `libmock_cplat` とリンクしていたと考えられます。
- **本来あるべき姿**: 期待が外れた場合や mock が効かない場合も、テストが有限の時間で失敗として終わる状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の段階 4 の検証で、string-catalog-sample の `make test` が止まり、原因を調べました。この案件の変更 (タグのコメントと clang-format) は、コメントと空白を除くとコードが同じです。
- **今回の見送り理由**: テストの作りの変更で、この案件の対象の 11 件に含まれません。

### 影響範囲とリスク

- **影響対象**: string-catalog-sample の `make test`。mock_cplat を変更した後に、利用側の app を作り直さずにテストした場合。
- **放置した場合のリスク**: テストが終わらず、ロックを持ったまま、ほかの担当の make を止めます。CI では、ジョブの時間の上限まで待ちます。

### 推奨される対応策

- **恒久対応案**: 待機の呼び出しの既定の動作を、一定の回数の後に失敗を返すものにするか、テストの側で上限の時間を設けてワーカーを止め、失敗として報告します。
- **参考情報**: mock のヘッダーを変更した後の運用 (mock_cplat を変えたら、提供元の app を make してから利用側の app をテストする)。
- **確認済みの事項**: 2026-12-03 に origin/main の一時ワークスペースで cplat を作り直した後は、このテストは成功しました (string-catalog-filter-sampleTest、約 35 秒)。止まるのは mock が呼び出しを横取りしない場合に限られます。

## BL-006 Windows の bin-test で、環境に依存するスキップが想定外のスキップとして失敗に数えられる

### 概要と問題点

- **現状の事象**: Windows 側のセッションで `make bin-test` を実行すると (2026-12-03)、次の 2 つが想定外のスキップ (unexpected skip) になり、`run-bin-tests.py` が群を失敗として数えます。
    - makefw の `bin_test/test_ident_batch.py` の `test_linux` と `test_windows_rules`。テスト用の makefile が `cc` を直接呼ぶため、`cc` のない環境ではスキップします (makefw 56c0f49、2026-11-12 から)。
    - testfw の `test_subprocedure_reports` のシンボリック リンクの試験。開発者モードのない Windows では、シンボリック リンクの作成が WinError 1314 (特権なし) になります。
- **本来あるべき姿**: OS や権限に依存して実行できない試験は、想定どおりのスキップとして扱われ、bin-test の結果が環境の差だけで失敗にならない状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の U11、U12、U18 の Windows 側の検証で見つかりました。どちらも、この案件で変えていないファイルで起きています。
- **今回の見送り理由**: 以前からの問題で、この案件の対象の 11 件に含まれません。

### 影響範囲とリスク

- **影響対象**: Windows での makefw と testfw の `make bin-test`。
- **放置した場合のリスク**: Windows の bin-test が常に失敗し、本当の失敗との区別に手間がかかります。

### 推奨される対応策

- **恒久対応案**: `cc` を使う試験は、Windows では MSVC の `cl` を使うか、`BIN_TEST_PLATFORM` に相当する宣言で Linux だけの試験にします。シンボリック リンクの試験は、作成できない場合に想定どおりのスキップとして扱う仕組み (run-bin-tests.py の許可の一覧など) を検討します。
- **参考情報**: `app/general/bin_internal/run-bin-tests.py` の想定外のスキップの判定。

## BL-007 BOM のない PowerShell のスクリプトが残っている

### 概要と問題点

- **現状の事象**: `.editorconfig` は PowerShell のスクリプトを UTF-8 BOM 付きと定めています。しかし、`framework/makefw/bin_internal/msvc_output_filter.ps1` (日本語のコメント 1 行) と `framework/testfw/.github/scripts/Add-VSBT-Env-x64.ps1` (日本語 7 行) には BOM がありません (2026-12-03)。Windows PowerShell 5.1 は、BOM のない ps1 をシステム コード ページ (cp932) で読みます。同じ原因で `msvc_warning_selftest.ps1` が構文エラーになっていたため、この案件で BOM を付けました (makefw b6defc6)。
- **本来あるべき姿**: 第一者の ps1 がすべて UTF-8 BOM 付きで、Windows PowerShell 5.1 でも日本語を正しく読める状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の Windows 側の検証で、`msvc_warning_selftest.ps1` の構文エラーの原因を調べた際に、ほかの ps1 も調べました。
- **今回の見送り理由**: `msvc_output_filter.ps1` は、全 app のビルドとテストの署名の入力 (`list_signature_inputs.sh`) です。変えると全 app のビルドとテストが省略されずに再実行されるため、ほかの変更とまとめて行う時期を選びます。

### 影響範囲とリスク

- **影響対象**: 上記の 2 本。現在は、日本語の行がコメントだけのため、動作への影響は確認されていません。
- **放置した場合のリスク**: 日本語の行を加えたときに、Windows PowerShell 5.1 で構文エラーや文字化けが起きます。

### 推奨される対応策

- **恒久対応案**: 2 本に BOM を付けます。あわせて、BOM のない ps1 を検出する検査を、既存の文字コードの検査に加えるかを検討します。
- **参考情報**: `.editorconfig` の `[*.ps1]`、makefw b6defc6。

## BL-008 cjson、lua、sqlite の test が libsrc と src の順序を定めず、clean の直後の make -j で mock のライブラリのリンクに失敗する

### 概要と問題点

- **現状の事象**: `app/cjson` で `make clean` の直後に `make -j4` を実行すると、`test/src/libcjsonTest/mockCjsonTest` のリンクが「`-lmock_cjson` が見つかりません」で失敗します (2026-12-03、Linux)。続けて `make test` を実行すると、ライブラリができているため成功します。
- **本来あるべき姿**: clean の直後でも、`make -j` が 1 回で成功する状態です。

### 経緯と見送り理由

- **摘出契機**: この案件で makefw の clean のレシピを直した後の確認で、origin/main の一時ワークスペースで cjson の clean とビルドを実行しました。
- **修正前の版でも起きることの根拠**: 同じワークスペースで、makefw の 4 本の makefile (`_msvc_compile.mk`、`makesrc_c_cpp.mk`、`makelibsrc_c_cpp.mk`、`_place_srcs.mk`) を修正前の 1b03060 の内容に戻しました。そのうえで `make -C app/cjson clean` と `make -j4 -C app/cjson` を実行すると、同じ「見つかりません」で失敗しました (makefw ac815a8 の変更とは無関係)。
- **今回の見送り理由**: この案件の対象 (11 件) に含まれない、別の問題です。

### 影響範囲とリスク

- **影響対象**: `test/` に `makelocal.mk` がなく、`libsrc` と `src` の順序を定めていない app。2026-12-03 の時点では `app/cjson/test`、`app/lua/test`、`app/sqlite/test` です。いずれも `test/src` の末端が `LIBS += mock_*` で `test/libsrc` のライブラリをリンクします。
- **放置した場合のリスク**: clean の後や新しい環境での並列ビルドが、順序の偶然で失敗します。CI はキャッシュの状態によっては再現しにくく、原因の特定に時間がかかります。

### 推奨される対応策

- **着手前の調査**:
    - 推測される原因: `framework/makefw/makefiles/makemain.mk` は、`SUBDIRS` が未指定の場合、サブディレクトリを `$(wildcard */makefile)` で検出し、兄弟を独立とみなして並列に実行します。`SUBDIRS` を `makelocal.mk` または `makepart.mk` で明示した場合だけ、宣言の順に直列化します。`app/openssl/test` と `app/zlib/test` は `makelocal.mk` で `SUBDIRS := libsrc src` を明示していますが、cjson、lua、sqlite の `test/` には `makelocal.mk` がありません。そのため `libsrc` と `src` が並列に走り、`src` のリンクが `libsrc` のアーカイブの作成より先になることがあります。
    - 確かめること: cjson、lua、sqlite それぞれで、clean の直後の `make -j4` が失敗することと、`SUBDIRS := libsrc src` を加えると成功することを確かめます。Windows でも同じ順序の問題が起きるかを確かめます。
- **対策の選択肢**:
    - A: cjson、lua、sqlite の `test/makelocal.mk` に、openssl と zlib と同じ `SUBDIRS := libsrc src` を加えます (各 app の変更だけで済みます)。
    - B: makefw の `makemain.mk` で、`SUBDIRS` が未指定でも `libsrc` を `src` より先に処理する規則を設けます (同じ構成のすべての app に効きますが、makefw の変更になり、全 app のビルドの順序に影響します)。
    - C: A に加え、`test/libsrc` と `test/src` を持つのに順序を定めていない構成を検出する検査を加えます。
- **参考情報**: `app/zlib/test/makelocal.mk` (「ライブラリを先に構築し、並列 make でも利用側のリンクに間に合わせる。」)、`framework/makefw/makefiles/makemain.mk` の `_MAKEFW_SUBDIRS_ORDERED`。

## BL-009 Windows で一時ディレクトリのパスが長いと、testfw の test_long_add_srcs_keeps_recipes_short が MAX_PATH の制約で失敗する

### 概要と問題点

- **現状の事象**: Windows で TEMP を 85 文字のパスにすると、testfw の `bin_test/test_build_input_signature.py` の `test_long_add_srcs_keeps_recipes_short` が失敗します (2026-12-04、z8g4、makefw fadf311 と testfw f1550a4)。メッセージは「`make[1]: *** No rule to make target '../longAddSrcsInputs/long_add_srcs_input_..._000.c'`」です。testfw の bin_test を一括で実行すると、133 件のうちこの 1 件だけが失敗します。TEMP が 40 文字 (CI の 39 文字とほぼ同じ) の場合と、通常の TEMP の場合は成功します。
- **本来あるべき姿**: 一時ディレクトリの長さに左右されずにテストが成功するか、長すぎる場合に原因の分かるエラーで止まる状態です。

### 経緯と見送り理由

- **摘出契機**: CI 47164785105 の失敗 (makefw の `$(abspath)` が 260 文字以上の語を捨てる問題) を直した後、Windows で CI より長い TEMP を使って修正を確かめた際に見つかりました。
- **今回の見送り理由**: `$(abspath)` の問題とは別の制約です。CI の TEMP では、`../` を含む同じ形のパスは 218 文字で、いまの CI には影響しません。統括の指示 (2026-12-04) により、今回の承認の範囲に含めず、残課題として扱います。

### 影響範囲とリスク

- **影響対象**: Windows で、ワークスペースや一時ディレクトリが深い場所にある環境。このテストに限らず、`../` を含むソースのパスが長くなる app のビルドも、同じ制約を受ける可能性があります。
- **放置した場合のリスク**: 利用者の環境やランナーの TEMP が長くなると、ソースが見つからないという分かりにくいエラーで失敗します。原因がパスの長さだと気付くまでに時間がかかります。

### 推奨される対応策

- **着手前の調査**:
    - 事象と原因の推測: `../` を含むソースの完全なパスは 264 文字です (`..` を畳むと 246 文字)。mingw の make.exe が、260 文字 (MAX_PATH) を超えるパスのファイルを見つけられないと考えられます。Windows の LongPathsEnabled は 1 ですが、長いパスを扱うには、プロセスのマニフェストの `longPathAware` も必要です。make.exe のマニフェストにこの指定があるかは未確認です。なお、make は相対パスを作業ディレクトリと連結してから OS に渡すため、OS が `..` を畳む前の長さで制限にかかる可能性があります。  
      see: https://learn.microsoft.com/en-us/windows/win32/fileio/maximum-file-path-limitation
    - 確かめること:
        - make.exe (devbin-win と CI の Git for Windows の双方) のマニフェストに `longPathAware` があるか。`mt.exe -inputresource:make.exe;#1 -out:make.manifest` などで確認します。
        - 失敗する長さの境界が、`..` を含む文字列の長さで決まるか、畳んだ後の長さで決まるか。
        - MSVC の cl.exe と、PowerShell のスクリプトでも同じ長さで失敗するか。
- **対策の選択肢**:
    - A: テストのファイル名を短くし、本数を増やして、一覧の長さ (8,192 文字超) を保ちます。テストは TEMP の長さに左右されにくくなりますが、長いパスの制約は残ります。
    - B: テストの一時ディレクトリを、短いパス (例: ドライブ直下) に作ります。CI とローカル環境で書き込める場所が異なる場合があります。
    - C: makefw が、Windows でソースの完全なパスが上限を超える場合を検出し、パスと長さを示す明確なエラーで止めます。動作は変わりませんが、原因がすぐ分かります。上限の値は、調査の結果 (make.exe の長いパスへの対応) で決めます。
    - D: 長いパスに対応した make.exe (マニフェストに `longPathAware` を持つもの) を使います。開発環境と CI コンテナー (Windows のランナー) の導入処理の変更になります。
    - E: makefw が、`ADD_SRCS` と `TEST_SRCS` の引き込みで、ワークスペース内のパスを `..` を含まない形に正規化してから make に渡します。`..` を畳んだ長さで上限にかかるかが改善の範囲を決めます。
- **推奨案**: C と A の組み合わせを推奨します。C は、どの環境でも原因が分かる形にする根本の改善です。A は、テストの目的 (レシピの長さ) を TEMP の長さから切り離します。調査で make.exe の対応が分かり、D で解消できる場合は、D を C の代わりに検討します。
- **参考情報**: makefw fadf311 (`$(abspath)` をやめた修正)、この案件の全体管理文書の 4.8、porter の BL-014 の経緯。
