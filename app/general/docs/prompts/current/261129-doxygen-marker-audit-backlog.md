<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-11-30 08:29:41 JST
最終更新エージェント: grok (セッション ID: 01a22996-30aa-7271-b1ac-177c673520cb)
稼働 OS: Windows
上流文書: `../past/261125-topdown-function-order-backlog.md` (BL-005 の対策元)、`261129-doxygen-marker-audit-overview.md`、`261129-doxygen-marker-audit-design.md`、`261129-doxygen-marker-audit-lightadr.md`。いずれも削除されている場合があります。
下流文書: BL-001〜BL-005 の対処として、`261130-doxygen-marker-followup-overview.md`、`261130-doxygen-marker-followup-discussion.md`、`261130-doxygen-marker-followup-lightadr.md`、`261130-doxygen-marker-followup-design.md`、`261130-doxygen-marker-followup-backlog.md` を作成済みです。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書を単体の残課題一覧として扱います。この文書の残課題から新たな成果物の作成または更新を始める場合は、元案件の再開とは別の作業として扱い、新しい全体管理文書と検討用 Markdown から開始してください。
-->

# 261129 Doxygen マーカー精査 残課題一覧

ファイル名: `261129-doxygen-marker-audit-backlog.md`

## 案件の識別

案件名: `261129-doxygen-marker-audit`  
作成日: `2026-11-29`  
整理状態: 整理済み

この文書は、BL-005 の継続案件で対策しなかった残課題を記録します。BL-005 の本体 (誘導マーカーと定義側コメントの精査、static 関数の前方宣言への Doxygen コメントの付与) は、この案件で対処しました。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | grok が補った契約記述の正確性レビュー | 作業中判明 | 中 | 対応済み (継続案件 261130-doxygen-marker-followup) |
| BL-002 | タグを持たない 1 行の Doxygen コメントを定義側に残す扱い | 作業中判明 | 低 | 対応済み (継続案件 261130-doxygen-marker-followup) |
| BL-003 | Windows で `make` が `hashtable_create.c` のコピーに失敗する事象 | 作業中判明 | 低 | 対応済み (継続案件 261130-doxygen-marker-followup) |
| BL-004 | 移した説明が実装と食い違う既存の記述 | 作業中判明 | 低 | 対応済み (継続案件 261130-doxygen-marker-followup) |
| BL-005 | テスト コードの誘導マーカーの除去と、検出スクリプトの対象の限定 | 作業後判明 | 中 | 対応済み (継続案件 261130-doxygen-marker-followup) |

## BL-001 grok が補った契約記述の正確性レビュー

### 概要と問題点

- **現状の事象**: `static` 関数の説明を前方宣言へ移す際に、grok が、元の `@brief` だけの説明へ `@param`、`@return`、単位 (`[byte]`) を補った。補った内容は、grok が実装から読み取ったものであり、人手のレビューを経ていない。対象は `app/struct-meta` (`catalog` など)、`app/cjson` の `cJSON_Integer.c` ほか、`app/cplat` の一部である。
- **本来あるべき姿**: 補った契約が実装と一致していることが確認されている。

### 経緯と見送り理由

- **摘出契機**: grok の完了報告 (バッチ b18、b19、b21 など)。
- **今回の見送り理由**: 全 266 ファイルの内容の正確性を、機械的に検証できない。コメントの移動の正しさ (コードが変わっていないこと、検出が 0 件であること) は確認した。
- **継続作業での経緯と対処**: 2026-11-30 に継続案件 `261130-doxygen-marker-followup` の作業 4.3 で対処した。前案件の `HEAD~1` から `HEAD` で、前方宣言の Doxygen コメントに `@param`、`@return`、`@retval`、単位が純増した関数は 173 件 (追加行の合計 483。root 80、`app/cplat` 88、`app/cjson` 5。`app/porter` は 0) である。`test/` 配下は対象外である。記録は `261130-doxygen-marker-followup-review.md`。作業 4.3 の時点では、一致 169、コメントの修正 3 (`socket_watch_linux.c` の `poll_with_cancel`、`wait_one_with_deadline`、Linux の `send_once`)、報告 1 (`process_shared_event`) だった。作業 4.6 で、その報告の `wait_error` への書き込み 2 か所を `if (wait_error != NULL)` で囲み、実装に NULL の確認を足した。前方宣言のコメント (NULL 可) は変えていない。review の最終集計は、一致 169、修正 4、報告 0 である。`process_shared_event` 以外の対象関数は、本体、シグネチャ、並び順を変えていない。作業 4.5 で `check_c_doxygen_marker.py` を前案件と同じ 12 app に実行し、終了コードは 0、指摘は 0 件である。`make` と `make doxy` の結果は、この更新では確認していない。

### 影響範囲とリスク

- **影響対象**: 前方宣言の Doxygen コメントのうち、`@param`、`@return` を補った箇所 (差分から `+ *  @param` の行で抽出できる)。
- **放置した場合のリスク**: 誤った NULL の可否や戻り値の説明が、Doxygen の出力に載る。

### 推奨される対応策

- **恒久対応案**: 次の差分を抽出して、保守者がレビューする。`git diff -U0 | grep '^+.*@param\|^+.*@return'`。重要度の高い app (`cplat`、`porter`) から、サンプリングで確認する。
- **参考情報**: `261129-doxygen-marker-audit-overview.md` の反映と検証の記録

## BL-002 タグを持たない 1 行の Doxygen コメントを定義側に残す扱い

### 概要と問題点

- **現状の事象**: `check_c_doxygen_marker.py` は、`@brief`、`@param`、`@return` を持つ定義側の Doxygen コメントだけを `static-doc-on-definition` と判定する。`/** 説明。 */` のようにタグを持たない 1 行のコメントや、`/** @copydoc ... */` は定義側に残り、検出されない (例: `string-catalog-sample` の `trim_newline`、`app/cjson` の `create_unsigned_integer`)。
- **本来あるべき姿**: 規範 (前方宣言に Doxygen コメントを置く) と、タグなしの 1 行コメントの扱いが一致している。

### 経緯と見送り理由

- **摘出契機**: grok の完了報告 (バッチ b13、b21、b25)。
- **今回の見送り理由**: 規範が、タグなしの 1 行コメントを対象にするか明示していない。前方宣言へ移すと、書いていない仮引数の契約を新たに足す必要がある。
- **継続作業での経緯と対処**: 2026-11-30 に継続案件 `261130-doxygen-marker-followup` の作業 4.2 で対処した。`doxygen-comment-guideline.md` に、前方宣言を持つ関数の定義側には `@details` で始まる Doxygen コメントだけを置けることを追記した。`check_c_doxygen_marker.py` は、宣言側があり、定義側の Doxygen コメントが `@details` で始まらない場合を `static-doc-on-definition` または `doc-duplicate` として検出する。単体テストにタグなしの 1 行コメントと `@copydoc` を加え、26 件合格した。12 app の検出 44 件 (13 ファイル、うち `@copydoc` 2 件) は、いずれも前方宣言に Doxygen コメントがなかった。コメントを文言のまま前方宣言へ移し、定義側には `/* Doxygen コメントは、宣言に記載 */` と空行を置いた。`@param` は足していない。移動後の検出は 0 件である。変更した 13 ファイルのコード トークンは HEAD と一致し、改行は LF のままである。作業 4.5 で、同じ 12 app に対する `check_c_doxygen_marker.py` の指摘は 0 件である。`make` と `make doxy` の結果は、この更新では確認していない。

### 影響範囲とリスク

- **影響対象**: 一部の static 関数の定義側のコメント。
- **放置した場合のリスク**: Doxygen は、前方宣言と定義側の説明を連結する。説明が分かれて出力される。

### 推奨される対応策

- **恒久対応案**: 規範で扱いを決め、決めた扱いを `check_c_doxygen_marker.py` の検出へ加える。

## BL-003 Windows で make が hashtable_create.c のコピーに失敗する事象

### 概要と問題点

- **現状の事象**: `make -C app/cplat` の `test/src/libcplatTest/hashtable/hashtableTest` で、`hashtable_create.c` のコピーのコマンドが `CreateProcess(sh.exe ...) failed、make (e=5)` (アクセスが拒否されました) で失敗する。同じコマンドを手作業で `sh.exe -c` から実行すると成功し、ほかのファイルのコピーも成功する。コピーを手作業で作ると、`make` は成功した。
- **本来あるべき姿**: `make` が、手作業なしで成功する。

### 経緯と見送り理由

- **摘出契機**: 作業 WBS 4.6 の `make -C app/cplat` (2 回、同じ位置で再現)。
- **今回の見送り理由**: コメントだけの変更で起きる理由がなく、環境要因 (ファイル名または Windows のセキュリティ機能) の疑いがある。作業前の状態での再現確認は、していない。
- **継続作業での経緯と対処**: 2026-11-30 に原因が判明した。Microsoft Defender が、`sh.exe -c if [ -f "hashtable_create.c.filter.sh" ]; ...` のコマンド行を「トロイの木馬」(重大) として検出し、プロセスをブロックしていた (`Get-MpThreatDetection` の履歴に 02:11、02:46、05:40 の 3 回)。ユーザーが Defender で許可し、`make hashtable_create.c` が成功した。コメント変更とは無関係。同日、継続案件 `261130-doxygen-marker-followup` の作業 4.4 で、この原因と対処を `workspace-agent-workflow.md` の「ビルドとテスト」へ記載し、状態を対応済みにした。記載した対処は、通知の内容を確認し、ブロックされたのが `make` の実行するコマンドであることを確かめてから、Defender で許可することである。

### 影響範囲とリスク

- **影響対象**: Windows での `app/cplat` のフル ビルド。
- **放置した場合のリスク**: ビルドの検証で、同じ手作業が必要になる。

### 推奨される対応策

- **恒久対応案**: 作業前の状態 (別のクローン) で再現するかを確認し、再現する場合は、makefw のコピー規則と、ウイルス対策ソフトの除外を調べる。

## BL-004 移した説明が実装と食い違う既存の記述

### 概要と問題点

- **現状の事象**: grok が、元の説明を変えずに前方宣言へ移した際に、実装と食い違う記述に気付いた。例を示す。
    - `socket_watch_linux.c` の `poll_with_cancel` は、解除時に -2 を返すが、説明は「失敗は -1」。
    - `socket_watch_windows.c` の `process_shared_event` の `wait_error` は、説明が NULL 可、実装は NULL を検査しない。
    - Linux の `send_once` の概要は、実装と異なる。
- **本来あるべき姿**: 説明が実装と一致している。

### 経緯と見送り理由

- **摘出契機**: grok の完了報告 (バッチ b10)。
- **今回の見送り理由**: 今回は、コメントの置き場所の統一であり、内容の修正は範囲外である。
- **継続作業での経緯と対処**: 2026-11-30 に継続案件 `261130-doxygen-marker-followup` の作業 4.3 で、挙げられていた 3 例を実装と照合した。`poll_with_cancel` は解除時に -2 を返すため、戻り値の説明へ -2 を足し、`fds` を `[in,out]` にし、`timeout_ms` と `deadline_ms` へ `[ms]` を足した。Linux の `send_once` は、実装にない「送信可能の競合状態を報告します」を概要から除いた。`process_shared_event` の `wait_error` は、コメントが NULL 可で、実装は待機失敗のときに NULL 検査をしない。実装が欠けるように見えるため、その時点ではコメントも本体も変えていない。報告は `261130-doxygen-marker-followup-review.md` に記録した。同日の作業 4.6 で、この関数の `wait_error` への書き込み 2 か所を `if (wait_error != NULL)` で囲み、実装に NULL の確認を足して対処した。前方宣言のコメント (NULL 可) は変えていない。`make` は未実行である。

### 影響範囲とリスク

- **影響対象**: `app/cplat` の `socket_watch_linux.c`、`socket_watch_windows.c` ほか。
- **放置した場合のリスク**: 誤った契約が、Doxygen の出力に載る。

### 推奨される対応策

- **恒久対応案**: 各関数の実装を確認し、コメントまたは実装を修正する。

## BL-005 テスト コードの誘導マーカーの除去と、検出スクリプトの対象の限定

### 概要と問題点

- **現状の事象**: `app/*/test/` 配下の `.c`、`.cc`、`.cpp` に、誘導マーカー `/* Doxygen コメントは、宣言に記載 */` が計 80 件 (29 ファイル) ある。内訳は、本案件の作業 (コミット `f98cda40` と、サブモジュールの `7dba478`、`20efdee1`、`9fe4f05`) で新たに付与された 61 件と、本案件より前からあった 19 件 (旧文言を新しい文言へ置き換えたもの) である。
    - 付与された箇所は、テストが prod の関数を置き換える fake、stub、mock の定義 (例: `app/cplat/test/src/libcplatTest/prompt/promptPlatformTest/promptPlatformTest.cc` の `prompt_platform_os_get_size`)。prod のヘッダーに Doxygen コメントがあるため、`check_c_doxygen_marker.py` が `marker-missing` と判定し、grok がマーカーを追加した。
    - テスト コードでは、static 関数の前方宣言への Doxygen コメントの移動と、前方宣言の新設は行われていない (差分を確認済み)。
- **本来あるべき姿**: テスト コード (`test/` 配下) は、誘導マーカーと static 関数の前方宣言の Doxygen コメントの対象外である。テスト コードにマーカーがなく、検出スクリプトも `test/` 配下を対象にしない。

### 経緯と見送り理由

- **摘出契機**: ユーザーの確認 (2026-11-30、コミット後)。`promptPlatformTest.cc` にマーカーがあることを指摘された。
- **原因**: 検討で、対象範囲を「第一者管理のすべての app」と決めたが、`test/` 配下を対象に含めるかを確認しなかった。規範 (`doxygen-comment-guideline.md`) もテスト コードの扱いを定めていない。`check_c_doxygen_marker.py` は、ディレクトリを指定すると追跡対象の `test/` 配下も走査する。
- **今回の見送り理由**: コミットの後に判明したため。除去は、規範の追記と検出スクリプトの変更を伴う。
- **継続作業での経緯と対処**: 2026-11-30 に継続案件 `261130-doxygen-marker-followup` の作業 4.1 で対処した。`doxygen-comment-guideline.md` の「定義側の誘導マーカー」へ、`app/<name>/test/` 配下を対象外と追記した。`check_c_doxygen_marker.py` は、`app/<name>/` からの相対パスの先頭が `test` のファイルを、ディレクトリ指定でもファイルの直接指定でも検査しない。単体テストを追加し、`python -X utf8 -m unittest discover -s app/general/bin_test -p test_check_c_doxygen_marker.py` は 21 件合格した。前案件のコミットで変更された `app/<name>/test/` 配下の C/C++ 28 ファイルを `HEAD~1` の内容へ戻し、旧文言 `/* Doxygen コメントは、ヘッダーに記載 */` 18 件とその直後の空行を削除した。除去したマーカーは、前案件で付与した 61 件と合わせて 79 件である。削除の直後に、この 28 ファイルが `HEAD~1` からそのマーカーと直後の空行だけを除いた内容と一致することを確かめた。当初数えた 29 ファイル、80 件には、パス要素に `test` を含む `app/cplat/prod/libsrc/cplat/test/syslog_test.c` が入っていた。このファイルは相対パスの先頭が `prod` で規範の対象のため、作業の中で除去を取り消し、マーカーを残した。作業 4.1 では、マーカーを除くと `marker-missing` (`cplat_syslog_test_fd_write`) になることを確認し、マーカーを残した。作業 4.5 の時点で、このファイルの Linux 分岐の定義の直前に `/* Doxygen コメントは、宣言に記載 */` があり、前案件と同じ 12 app の `check_c_doxygen_marker.py` は指摘 0 件である。作業 4.7 で、`test/` 配下の 5 ファイル (`app/struct-meta/test/src/structMetaSampleIoTest/structMetaSampleIoTest.cc`、`app/porter/test/src/cmd/tcpServerTest/tcpServerTest.cc`、`app/porter/test/src/libporter/potrConnectedThreadsTest/potrConnectedThreadsTest.cc`、`app/cplat/test/src/libcplatTest/base/platformFeatureTest/platformFeatureProbe.c`、`app/cplat/test/src/libcplatTest/runtime/elevatedProcessTest/elevatedProcessTest.cc`) をファイル全体で clang-format した。`HEAD~1` との一致は、整形の前に確認したものである。`make` と `make doxy` の結果は、この更新では確認していない。

### 影響範囲とリスク

- **影響対象**: 次のファイルのテスト コード (マーカーの件数)。

| ファイル | マーカー数 |
| --- | --- |
| `app/porter/test/src/cmd/porterTestOutputTracerTest/porter-test.inject.c` | 3 |
| `app/porter/test/src/cmd/tcpServerTest/tcpServerTest.cc` | 5 |
| `app/porter/test/src/libporter/potrConnectedThreadsTest/potrConnectedThreadsTest.cc` | 1 |
| `app/cplat/prod/libsrc/cplat/test/syslog_test.c` | 1 |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_etw_provider_dispose_on_unload.cc` | 1 |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_eventlog_sink_dispose_on_unload.cc` | 1 |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_syslog_sink_dispose_on_unload.cc` | 1 |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_trace_file_sink_dispose_on_unload.cc` | 1 |
| `app/cplat/test/libsrc/stub_cplat/stub_path_format.c` | 1 |
| `app/cplat/test/libsrc/stub_cplat/stub_prompt_edit.c` | 6 |
| `app/cplat/test/libsrc/stub_cplat/stub_sync_descriptor.c` | 2 |
| `app/cplat/test/libsrc/stub_cplat/stub_trace_common.c` | 3 |
| `app/cplat/test/src/benchIoFailureTest/benchIoFailureTest.cc` | 1 |
| `app/cplat/test/src/benchReportTest/benchReportTest.cc` | 2 |
| `app/cplat/test/src/libcplatTest/base/platformFeatureTest/platformFeatureProbe.c` | 2 |
| `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc` | 1 |
| `app/cplat/test/src/libcplatTest/prompt/pinnedPromptTest/promptPlatformFake.c` | 4 |
| `app/cplat/test/src/libcplatTest/prompt/promptPlatformTest/promptPlatformTest.cc` | 3 |
| `app/cplat/test/src/libcplatTest/prompt/promptTest/promptPlatformFake.cc` | 7 |
| `app/cplat/test/src/libcplatTest/regex/regexTest/regexUtf8Fake.cc` | 2 |
| `app/cplat/test/src/libcplatTest/runtime/elevatedProcessTest/elevatedProcessTest.cc` | 1 |
| `app/cplat/test/src/libcplatTest/service/serviceCommonTest/serviceCommonTest.cc` | 8 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/filter_test_catalog.c` | 2 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/filter_test_context.c` | 1 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFormatTest/fake_catalog.c` | 14 |
| `app/cplat/test/src/libcplatTest/trace/traceTest/trace_file_internal_stub.c` | 1 |
| `app/struct-meta/test/src/structMetaCatalogIndexFailureTest/catalog_unreferenced_stubs.c` | 3 |
| `app/struct-meta/test/src/structMetaSampleIoTest/structMetaSampleIoTest.cc` | 1 |
| `app/tutorial/test/src/static-access/sample-static-lib/samplestatic.c` | 1 |

- **放置した場合のリスク**: テスト コードに、規範の対象外のマーカーが残る。fake の定義の説明が、prod の宣言と同じ内容を指すと誤解される。`check_c_doxygen_marker.py` が、テスト コードを毎回検出し、検出 0 件の確認が、テスト コードの有無に左右される。

### 推奨される対応策

- **恒久対応案**:
    - `doxygen-comment-guideline.md` に、`test/` 配下を誘導マーカーと static 関数の前方宣言の対象外とすることを明記する。トップ ダウン配置の規範の適用範囲 (`coding-guideline.md`) に合わせる。
    - `check_c_doxygen_marker.py` が、パスに `test` の要素を含むファイルを走査しないようにし、テストを追加する。
    - 上の表のファイルから、マーカーと、その後の空行を削除する。コメントとマーカーだけの変更であり、`check_c_topdown.py` と `make` で確認する。
    - 本案件より前からあった 19 件も、同じ扱いで削除するかを、ユーザーに確認する。
- **参考情報**: `coding-guideline.md` の「関数の記載順と前方宣言」の適用範囲、`261129-doxygen-marker-audit-design.md`
