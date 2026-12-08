<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-08 12:05:32 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QX58Mr98Ysb42caFt
稼働 OS: Linux (WSL)
上流文書: `261130-consumable-backlog-items-phase2-overview.md` (全体管理文書)、`261130-consumable-backlog-items-phase2-discussion.md` (検討用 Markdown)、`261130-consumable-backlog-items-phase2-lightadr.md` (簡易 ADR)、`261130-consumable-backlog-items-phase2-design.md` (最終仕様)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。継続案件 (BL-007、BL-008、BL-009): `../../../../../framework/makefw/docs/prompts/past/261205-makefw-windows-long-path-overview.md` (全体管理文書)、`../../../../../framework/makefw/docs/prompts/past/261205-makefw-windows-long-path-discussion.md` (検討用 Markdown)、`../../../../../framework/makefw/docs/prompts/past/261205-makefw-windows-long-path-design.md` (最終仕様)。 継続案件 (BL-002): `../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-overview.md` (全体管理文書)、`../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-discussion.md` (検討用 Markdown)、`../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-design.md` (最終仕様)。 継続案件 (BL-004): `261205-test-tag-placement-overview.md` (全体管理文書)、`261205-test-tag-placement-discussion.md` (検討用 Markdown)、`261205-test-tag-placement-lightadr.md` (簡易 ADR)、`261205-test-tag-placement-design.md` (最終仕様)。 継続案件 (BL-005、BL-006): `261205-test-hang-and-bin-test-skip-overview.md` (全体管理文書)、`261205-test-hang-and-bin-test-skip-discussion.md` (検討用 Markdown)、`261205-test-hang-and-bin-test-skip-lightadr.md` (簡易 ADR)、`261205-test-hang-and-bin-test-skip-design.md` (最終仕様)。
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
| BL-002 | porterSendRecvTest の tcp_allocation_failure_test.cc のファイル名とスイート名が lowerCamelCase でない | 作業中摘出 | 低 | 対応済み (継続案件 261205-porter-test-diagnostics) |
| BL-003 | Windows で inject ファイルやフィルター ファイルを削除しても、古いコピーが使われ続ける可能性がある (makefw の案件へ移管) | 過去 backlog からの転記 | 低 | 移管先で対策済み (makefw df3c627、記録 8eb591d) |
| BL-004 | 確認のタグを行末に置く規則のため、120 桁を超える確認の文が不自然に折り返される | 作業中摘出 | 低 | 対応済み (継続案件 261205-test-tag-placement) |
| BL-005 | string-catalog-filter-sampleTest の worker_stops_when_wait_fails は、mock が呼び出しを横取りしないと終わらない | 作業中摘出 | 中 | 対応済み (継続案件 261205-test-hang-and-bin-test-skip。第 3 ゲート待ち) |
| BL-006 | Windows の bin-test で、環境に依存するスキップが想定外のスキップとして失敗に数えられる | 作業中摘出 | 低 | 対応済み (継続案件 261205-test-hang-and-bin-test-skip。第 3 ゲート待ち) |
| BL-007 | BOM のない PowerShell のスクリプトが残っている | 作業中摘出 | 低 | 対策済み (継続案件 261205-makefw-windows-long-path) |
| BL-008 | cjson、lua、sqlite の test が libsrc と src の順序を定めず、clean の直後の make -j で mock のライブラリのリンクに失敗する | 作業中摘出 | 低 | 対策済み (継続案件 261205-makefw-windows-long-path) |
| BL-009 | Windows で一時ディレクトリのパスが長いと、testfw の test_long_add_srcs_keeps_recipes_short が MAX_PATH の制約で失敗する | 作業中摘出 | 中 | 対策済み (継続案件 261205-makefw-windows-long-path) |

## BL-002 porterSendRecvTest の tcp_allocation_failure_test.cc のファイル名とスイート名が lowerCamelCase でない

### 概要と問題点

- **現状の事象**: `app/porter/test/src/integration/porterSendRecvTest/tcp_allocation_failure_test.cc` は、スイート名が `tcp_allocation_failure_test` で、ファイル名と一致しますが、同じディレクトリのほかのファイル (`handleConcurrencyTest.cc` など) と異なり lowerCamelCase ではありません。
- **本来あるべき姿**: [テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の例 (`sampleFooTest.cc` と `TEST_F(sampleFooTest, ...)`) と同じく、ファイル名とスイート名が lowerCamelCase で一致する状態です (例: `tcpAllocationFailureTest`)。

### 経緯と見送り理由

- **摘出契機**: この案件の BL-008 (`certificateTest.cc` のスイートの分割) のために、porter の結合テストのファイルとスイートの対応を調べた際に気付きました。
- **今回の見送り理由**: この案件の対象の 11 件に含まれません。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-porter-test-diagnostics` (全体管理文書 `../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 09:05 の回答で、porter の 4 か所に加えて cplat とルートの app の不適合も直し、命名の規則を `framework/testfw/docs/how-to-test.md` に明記すると合意しました (簡易 ADR `../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-lightadr.md` の LADR-001 と LADR-002)。その後の全件の走査で、質問の時点で件数を示していない形 (ハイフンを含む名前、先頭が大文字のスイート名、名前が適合していて複数のスイートを持つファイル) が見つかったため、直す範囲を追加の確認項目で確かめます。最終仕様は未作成です (状態: 検討中)。 2026-12-05 16:26 の追加の回答で、ハイフンを含むコマンドのテストは改名せず規則を明記すること、先頭が大文字のスイート名、複数のスイートを持つファイル、例示用のテストもこの案件で直すことが決まりました。2026-12-05 の最終仕様 (`../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-design.md`) で、`tcp_allocation_failure_test.cc` を `tcpAllocationFailureTest.cc` (スイートも同名) に改めることを含め、10 ディレクトリとスイート 25 個の改名、20 本の分割、`how-to-test.md` への規則の明記を決めました。最終仕様の承認待ちです (状態: 対応中)。 2026-12-07: 継続案件 261205-porter-test-diagnostics で、porterSendRecvTest のファイル名とスイート名を命名の規則に合わせて改名した (porter 684be75 ほか)。CI (ルート 98512ca9) で確認済み。

### 影響範囲とリスク

- **影響対象**: `tcp_allocation_failure_test.cc` と、テスト エビデンスのスイート名。
- **放置した場合のリスク**: 命名の不統一が残り、`--gtest_filter` の指定やエビデンスの検索で名前の規則を推測できません。動作への影響はありません。

### 推奨される対応策

- **恒久対応案**: ファイル名を `tcpAllocationFailureTest.cc`、スイート名を `tcpAllocationFailureTest` に改めます。テスト名の命名規則 (lowerCamelCase) を `how-to-test.md` に明記するかもあわせて判断します。
- **参考情報**: `framework/testfw/docs/how-to-test.md` の「ディレクトリ名を対象ソースに一致させる」と「テスト ファイルとスイート名を一致させる」。

### 着手前の調査 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- **前提の確認結果**: 前提は成り立ちます (porter 93bb7ca)。`tcp_allocation_failure_test.cc` は、クラス名、`TEST_P`、`INSTANTIATE_TEST_SUITE_P` (2 か所)、サブ手順の名前 (`tcp_allocation_failure_test.SetUp` と `.TearDown`) が snake_case です。このファイル名は、makefile、makepart、CI、正本文書のどこからも参照されていません。
- `how-to-test.md` (88〜105 行目) が明記するのは、ディレクトリ名の lowerCamelCase と、ファイル名とスイート名の一致です。ファイル名とスイート名の lowerCamelCase は、例から読み取れるだけです。
- porter には、同じ形の不適合がほかに 3 か所あります。`test/src/libporter/auth_test/` (1 ファイルに 4 スイート。`data/` を `certificate_test_support.h`、`bin/interop_matrix.py`、`bin_test/test_interop_matrix.py`、`docs/interop-test.md` が参照)、`potr_peer_disconnect_test/` (スイート名 `potrDisconnectPeerTest` がファイル名と不一致)、`potr_service_send_test/` (スイート名 `potrSendTest` がファイル名と不一致) です。cplat に 4 件 (`trace_etwTest` など)、ルートの app にも (`libbase_lifecycleTest`、`param-test1.cc` など)、`_` や `-` を含む名前があります。
- **対策の選択肢**: 案 A は porter の 4 か所をすべて直す。案 B は対象の 1 ファイルだけを直す。案 C は cplat とルートの app も直す。あわせて、`how-to-test.md` に規則を明記するかを決めます。
- **検証の環境と方法**: Linux (WSL) で porter の該当のテストを局所ビルドして実行し、エビデンスのスイート名とサブ手順の検査 (`text_style_jp.py --mode cpp`) を確かめます。Windows は CI で確かめます。専用の実機は不要です。

## BL-003 Windows で inject ファイルやフィルター ファイルを削除しても、古いコピーが使われ続ける可能性がある (makefw の案件へ移管)

### 概要と問題点

- **現状の事象 (読解による推定、未検証)**: Windows は、テスト ディレクトリへ引き込むソースをすべてコピーで引き込みます。コピーの規則 (`framework/makefw/makefiles/makesrc_c_cpp.mk` と `makelibsrc_c_cpp.mk` の `generate_cp_src_rule`) の前提条件は、コピー元と、存在する inject ファイルとフィルター ファイルだけです。inject ファイルやフィルター ファイルを削除しても、コピーが最新と判定され、作り直されないと考えられます (makefw 432f29a)。inject ファイルを削除した場合はコンパイルが失敗し、フィルター ファイルを削除した場合はフィルターを通した古い内容のままコンパイルされます。
- **本来あるべき姿**: inject ファイルやフィルター ファイルを追加または削除した次のビルドで、コピーがその時点の構成で作り直される状態です。

### 経緯と見送り理由

- **摘出契機**: 過去 backlog からの転記 ([261125-makefw-backlog](../../../../../framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md) の BL-002)。この案件の対象の 11 件の 1 つです。
- **今回の見送り理由**: makefw の別の案件 [261201 テスト ソース複製の再生成](../../../../../framework/makefw/docs/prompts/past/261201-makefw-test-src-copy-regeneration-overview.md) が、同じ `generate_cp_src_rule` と `_collect_srcs.mk` の `_MAKEFW_FORCED_COPY_TARGETS` を作り直します。同じ規則を 2 つの案件で別の方式に作り直さないため、ユーザーの回答 (検討用 Markdown の Q-013、選択肢 A、2026-12-01 19:01:33) により、対策を makefw の案件へ移管しました。この案件では、Windows での再現の確認と対策を行っていません。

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
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-test-tag-placement` (全体管理文書 `261205-test-tag-placement-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 09:04 に方針を合意しました。確認のタグを文の直前のコメント行にも置けるよう検査と規則を拡張し、確認の文では直後のコメント行のタグを数えないことにします。すべての第一者のテストをこの案件で一括して移行し、機械的な確認を全ファイル、Linux の局所テスト、CI の Windows で検証します。エビデンスの抽出は変更しません。同日に最終仕様 `261205-test-tag-placement-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち。実装の着手は、いまのイテレーションの完了と、案件 261204-managed-system および案件 261205-porter-test-diagnostics の該当のコミットの後です)。 2026-12-05 16:32 の追加の回答で、`EXPECT_CALL` と `ON_CALL` も直後のコメント行を認めず、直前の行または行末へ移すことになりました。最終仕様を改版し、移行の対象に `EXPECT_CALL` 3,691 文と `ON_CALL` 447 文を加えました (状態: 対応中。改版後の最終仕様の承認待ち)。 2026-12-08: 継続案件 261205-test-tag-placement で、確認のタグを文の直前のコメント行にも置ける規則にし (about-test-phase.md と docsfw の検査)、行末のタグのために折り返された確認の文を移行した (testfw 4a6f65a、docsfw 6466701 ほか)。移すとエビデンスの要約が変わる文と、検査が折り返しを指摘しない点は、同案件の残課題 BL-001 と BL-002 に記録。

### 影響範囲とリスク

- **影響対象**: 行末にタグを置く確認の文のうち、タグと合わせて 120 桁を超えるもの (cplat、porter、ルートの app、cjson、lua、sqlite、zlib のテスト)。
- **放置した場合のリスク**: テストのコードが読みにくくなります。テストの成否とエビデンスの集計には影響しません。

### 推奨される対応策

- **恒久対応案**: 確認のタグを、確認の文の直前の独立したコメント行にも置けるよう、検査の規則とエビデンスの抽出 (`test_subprocedures.py` などのタグの対応付け) を拡張し、[テスト フェーズ](../../../../../framework/testfw/docs/about-test-phase.md) に置き場所の規則を記載します。拡張の後、折り返された確認の文のタグを前の行へ移し、文を 1 行に戻します。
- **参考情報**: タグの移動に使った手順 (この案件の作業記録)。確認のマクロを含まない文で、120 桁を超えるものと、複数行に折り返されたものの行末のタグを、文の直前の行へ移しました。

### 着手前の調査 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- **前提の確認結果**: 折り返しは現在も成り立ちます。Git 管理下のテストの `.cc` と `.cpp` 1,221 本の走査 (概算) で、`EXPECT_*` または `ASSERT_*` (`EXPECT_CALL` を除く) で始まり、複数行に折り返され、最後の行の `;` の後ろに確認のタグがある文は約 7,930 文です。このうち、タグを除けば 120 桁以内の 1 行に収まる文は約 7,850 文です (cplat 約 6,260、porter 約 910、struct-meta 約 270、string-catalog-sample 約 170、cjson 約 70、process-orchestration-sample 約 50、そのほか約 110)。
- 検査 (`framework/docsfw/bin_internal/text_style_jp_frontends.py` の `_find_cpp_test_comment_findings` 1482 行目から、`_find_associated_test_comment_end` 1199 行目から) は、文内、文末と同じ行、空行やコードを挟まない直後のコメント行のタグを数えます。直前の行のタグは数えません。正本は `framework/docsfw/docs/text_style_jp.md` の 462 行目です。
- エビデンスの抽出 (`framework/testfw/bin_internal/test_summary.py` の `render_summary` 217 行目から) は、コメントを行ごとに読み、タグを出現順に並べるだけで、タグと文の対応は見ません。このため、恒久対応案の「エビデンスの抽出の拡張」は不要です。
- **対策の選択肢**: 案 A は、直前のコメント行を検査が認めるよう拡張する。案 B は、すでに認められている直後のコメント行を使う (道具の変更なし)。案 C は現状維持。直前と直後の両方を認めると、連続する 2 つの確認が 1 つのタグを共有しても合格する見逃しが生じます。
- **検証の環境と方法**: コメントを除いた差分が空であること、clang-format、`text_style_jp.py --mode cpp --dry-run` の 0 件、`test_summary.py` の出力の前後の一致を全ファイルで確かめます。Linux の局所テストと CI の Windows で確認でき、専用の実機は不要です。

## BL-005 string-catalog-filter-sampleTest の worker_stops_when_wait_fails は、mock が呼び出しを横取りしないと終わらない

### 概要と問題点

- **現状の事象**: `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc` の `worker_stops_when_wait_fails` は、`NiceMock<Mock_cplat>` の `cplat_condvar_wait` が間隔 500 ms の呼び出しで `CPLAT_ERR_UNKNOWN` を返すことを前提に、ワーカーが待機の失敗で止まることを確かめます。mock が呼び出しを横取りしないと、実際の待機が 500 ms ごとに成功し続け、ワーカーが止まりません。2026-12-02 14:08 から約 5 時間、このテストがロックを持ったまま止まり、統括がプロセス グループを停止しました。当時は、別の案件が `mock_cplat` を変更した直後で、古い `libmock_cplat` とリンクしていたと考えられます。
- **本来あるべき姿**: 期待が外れた場合や mock が効かない場合も、テストが有限の時間で失敗として終わる状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の段階 4 の検証で、string-catalog-sample の `make test` が止まり、原因を調べました。この案件の変更 (タグのコメントと clang-format) は、コメントと空白を除くとコードが同じです。
- **今回の見送り理由**: テストの作りの変更で、この案件の対象の 11 件に含まれません。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-test-hang-and-bin-test-skip` (全体管理文書 `261205-test-hang-and-bin-test-skip-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 09:06 の回答で、方針を合意しました (簡易 ADR `261205-test-hang-and-bin-test-skip-lightadr.md` の LADR-001 と LADR-002)。このテストに見張りのスレッドと停止用の関数を加える対策と、testfw の実行スクリプトにテスト 1 件あたりの上限時間を設ける対策の、両方を行います。上限時間は既定で有効にし、変数で延長と無効化ができるようにします。 2026-12-05 に最終仕様 (`261205-test-hang-and-bin-test-skip-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち)。確定した方針は、テストに上限時間 10 秒の見張りのスレッドを置き、inject に停止用の関数 `test_filter_sample_request_worker_stop()` を追加することと、testfw の `exec_test_c_cpp.sh` に変数 `TESTFW_TEST_TIMEOUT` (既定で 300 秒、0 で無効) による上限時間を設けることです。 2026-12-08 12:20 に対処を完了しました。テストの実行に上限時間 (既定 300 秒、`TESTFW_TEST_TIMEOUT_SEC`) を設け、上限を超えたテストを FAILED として記録して後続のテストを続けます (`framework/testfw`)。Linux の局所テストと、CI 47911256388 の Linux の bin-test、CI 47837139636 の Windows の bin-test で確かめました。

### 影響範囲とリスク

- **影響対象**: string-catalog-sample の `make test`。mock_cplat を変更した後に、利用側の app を作り直さずにテストした場合。
- **放置した場合のリスク**: テストが終わらず、ロックを持ったまま、ほかの担当の make を止めます。CI では、ジョブの時間の上限まで待ちます。

### 推奨される対応策

- **恒久対応案**: 待機の呼び出しの既定の動作を、一定の回数の後に失敗を返すものにするか、テストの側で上限の時間を設けてワーカーを止め、失敗として報告します。
- **参考情報**: mock のヘッダーを変更した後の運用 (mock_cplat を変えたら、提供元の app を make してから利用側の app をテストする)。
- **確認済みの事項**: 2026-12-03 に origin/main の一時ワークスペースで cplat を作り直した後は、このテストは成功しました (string-catalog-filter-sampleTest、約 35 秒)。止まるのは mock が呼び出しを横取りしない場合に限られます。

### 着手前の調査 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- **前提の確認結果**: 現在も成り立ちます。テスト (`string-catalog-filter-sampleTest.cc` の 66 行目から) は、inject の `test_filter_sample_run_worker()` (`string-catalog-filter-sample.inject.c` の 17 行目から) で、ワーカーの本体 `filter_sample_worker_thread_proc` (`string-catalog-filter-sample.c` の 1090 行目から) をテストのスレッドで直接実行します。本体は、停止要求が立つか、`cplat_condvar_wait()` が `CPLAT_OK` と `CPLAT_ERR_TIMEOUT` 以外を返すまでループします。
- 恒久対応案の「待機の既定の動作を、一定の回数の後に失敗を返すものにする」は、mock そのものが呼ばれない場合には効きません。mock に頼らない手段が必要です。
- testfw の実行スクリプト (`framework/testfw/bin_internal/exec_test_c_cpp.sh`) には、テスト 1 件あたりの上限時間の仕組みがありません。
- **対策の選択肢**: 案 A は、テストに見張りのスレッドを置き、上限時間の後に inject の停止用の関数 (新設) で停止要求を立て、失敗として報告する。案 B は、testfw の実行スクリプトにテスト 1 件あたりの上限時間を設ける (全 app に効く)。案 C は両方。
- **検証の環境と方法**: 案 A は、mock の期待を外した一時的な変形で、有限の時間で失敗することを Linux で確かめます。案 B は、止まるテストを testfw の単体テストで模擬し、Linux と CI の Windows で確かめます。既定の値は、全テストの所要時間の最大値を集計して決めます (未測定)。専用の実機は不要です。

## BL-006 Windows の bin-test で、環境に依存するスキップが想定外のスキップとして失敗に数えられる

### 概要と問題点

- **現状の事象**: Windows 側のセッションで `make bin-test` を実行すると (2026-12-03)、次の 2 つが想定外のスキップ (unexpected skip) になり、`run-bin-tests.py` が群を失敗として数えます。
    - makefw の `bin_test/test_ident_batch.py` の `test_linux` と `test_windows_rules`。テスト用の makefile が `cc` を直接呼ぶため、`cc` のない環境ではスキップします (makefw 56c0f49、2026-11-12 から)。
    - testfw の `test_subprocedure_reports` のシンボリック リンクの試験。開発者モードのない Windows では、シンボリック リンクの作成が WinError 1314 (特権なし) になります。
- **本来あるべき姿**: OS や権限に依存して実行できない試験は、想定どおりのスキップとして扱われ、bin-test の結果が環境の差だけで失敗にならない状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の U11、U12、U18 の Windows 側の検証で見つかりました。どちらも、この案件で変えていないファイルで起きています。
- **今回の見送り理由**: 以前からの問題で、この案件の対象の 11 件に含まれません。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-test-hang-and-bin-test-skip` (全体管理文書 `261205-test-hang-and-bin-test-skip-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 09:06 の回答で、方針を合意しました (簡易 ADR `261205-test-hang-and-bin-test-skip-lightadr.md` の LADR-003 から LADR-005)。`test_ident_batch.py` は、偽のコンパイルへ置き換えて `cc` への依存とスキップをなくします。シンボリック リンクのスキップは、`run-bin-tests.py` に権限に依存するスキップのタグを加え、手元では想定どおり、CI では失敗として扱います。受入には、Windows 側のセッションでの実行の確認を必須にします。着手は、案件 `261205-makefw-windows-long-path` の完了の後です。 2026-12-05 に最終仕様 (`261205-test-hang-and-bin-test-skip-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち)。確定した方針は、`test_ident_batch.py` のコンパイルの行を偽のコンパイルへ置き換えることと、`run-bin-tests.py` に `[Privilege]` のタグ (環境変数 `CI` が空でなければ失敗、手元では想定どおり) を加え、`test_subprocedure_reports.py` と `app/general/bin_test/test_check_c_topdown.py` のシンボリック リンクのスキップに適用することです。 2026-12-08 12:20 に対処を完了しました。環境に依存するテストに `[Privilege]` の印を付け、CI ではスキップが起きないことを確かめました (CI 47837139636 の Windows、CI 47911256388 の Linux の bin-test で、スキップ 0 件)。

### 影響範囲とリスク

- **影響対象**: Windows での makefw と testfw の `make bin-test`。
- **放置した場合のリスク**: Windows の bin-test が常に失敗し、本当の失敗との区別に手間がかかります。

### 推奨される対応策

- **恒久対応案**: `cc` を使う試験は、Windows では MSVC の `cl` を使うか、`BIN_TEST_PLATFORM` に相当する宣言で Linux だけの試験にします。シンボリック リンクの試験は、作成できない場合に想定どおりのスキップとして扱う仕組み (run-bin-tests.py の許可の一覧など) を検討します。
- **参考情報**: `app/general/bin_internal/run-bin-tests.py` の想定外のスキップの判定。

### 着手前の調査 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- **前提の確認結果**: 現在も成り立ちます。`run-bin-tests.py` の `is_expected_skip` (142 行目から) は、理由が `[Linux]` または `[Windows]` で始まり、別の OS で起きたスキップだけを想定どおりとします。`test_ident_batch.py` は `setUp` で `cc` がなければ `skipTest('cc is not found')` (16〜17 行目) を呼びます。`test_subprocedure_reports.py` は、シンボリック リンクの作成が `OSError` なら `skipTest` (196〜200 行目) を呼びます。どちらもタグのない理由のため、想定外になります。
- CI の Windows では失敗していません。run 47219446999 (2026-12-03) の Windows のログで、makefw は 68 件で成功 (スキップ 2 件)、testfw は 133 件で成功 (スキップ 2 件) で、想定外のスキップの記録はありません。ランナーに `cc` があり、シンボリック リンクを作れるためと見ています (`cc` の出どころは未確認)。問題は、`cc` も権限もない手元の Windows に限られ、CI では再現も効果の確認もできません。
- `test_ident_batch.py` が確かめているのは `_ident.mk` の規則で、コンパイルの結果ではありません。`cc -MMD -c` は、オブジェクトと `.d` を書き出す偽のコンパイルに置き換えられます。
- 手元でツールが不足する場合の回避として、`BIN_TEST_ARGS=--allow-skips` がすでにあります (ルートの `makefile` 124 行目、`workspace-agent-workflow.md` 92 行目)。ただし、すべての想定外のスキップを認めます。
- ほかの bin_test (makefw の `subdir_build_selftest.py`、`link_objects_selftest.py`、`source_classification_selftest.py` など) にも、シンボリック リンクを使うテストがあります。手元の Windows での扱いは確かめていません。
- **対策の選択肢**: `cc` の依存は、案 A: 偽のコンパイルへ置き換える、案 B: Windows は `cl` を使う、案 C: `--allow-skips` の運用のまま。シンボリック リンクは、案 A: 権限のタグを `run-bin-tests.py` に加え、手元は想定どおり、CI は失敗として扱う、案 B: `[Linux]` 限定にする、案 C: `--allow-skips` の運用のまま。
- **検証の環境と方法**: Linux では `cc` を `PATH` から外した実行と、スキップの判定の単体テストで模擬します。効果の確認には、`cc` と権限のない Windows (Windows 側のセッション) での `make bin-test` の実行が要ります。CI の Windows は回帰の確認に使います。

## BL-007 BOM のない PowerShell のスクリプトが残っている

### 概要と問題点

- **現状の事象**: `.editorconfig` は PowerShell のスクリプトを UTF-8 BOM 付きと定めています。しかし、`framework/makefw/bin_internal/msvc_output_filter.ps1` (日本語のコメント 1 行) と `framework/testfw/.github/scripts/Add-VSBT-Env-x64.ps1` (日本語 7 行) には BOM がありません (2026-12-03)。Windows PowerShell 5.1 は、BOM のない ps1 をシステム コード ページ (cp932) で読みます。同じ原因で `msvc_warning_selftest.ps1` が構文エラーになっていたため、この案件で BOM を付けました (makefw b6defc6)。
- **本来あるべき姿**: 第一者の ps1 がすべて UTF-8 BOM 付きで、Windows PowerShell 5.1 でも日本語を正しく読める状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の Windows 側の検証で、`msvc_warning_selftest.ps1` の構文エラーの原因を調べた際に、ほかの ps1 も調べました。
- **今回の見送り理由**: `msvc_output_filter.ps1` は、全 app のビルドとテストの署名の入力 (`list_signature_inputs.sh`) です。変えると全 app のビルドとテストが省略されずに再実行されるため、ほかの変更とまとめて行う時期を選びます。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-makefw-windows-long-path` (`framework/makefw`) で検討を開始しました (状態: 検討中)。 2026-12-05 の最終仕様 (`../../../../../framework/makefw/docs/prompts/past/261205-makefw-windows-long-path-design.md`) で、BOM のない第一者の ps1 (4 本) に BOM を付け、`.editorconfig` が BOM 付きと定める拡張子の BOM の検査を CI に加えると決めました (状態: 対応中)。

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
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-makefw-windows-long-path` (`framework/makefw`) で検討を開始しました (状態: 検討中)。 2026-12-05 の最終仕様 (`../../../../../framework/makefw/docs/prompts/past/261205-makefw-windows-long-path-design.md`) で、makefw の `makemain.mk` で、`SUBDIRS` が未指定でも `libsrc` を `src` より先に処理すると決めました (状態: 対応中)。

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
- **優先度の見直し**: 2026-12-04 の第 3 ゲートで、ユーザーが優先度を低から中へ上げました。CI のワークスペースのパスは 45 文字で、上限までの余裕が 18 文字しかないためです。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-makefw-windows-long-path` (`framework/makefw`) で検討を開始しました (状態: 検討中)。 2026-12-05 の最終仕様 (`../../../../../framework/makefw/docs/prompts/past/261205-makefw-windows-long-path-design.md`) で、Windows で INCDIR などを畳んだ絶対パスで渡し (空白を含むワークスペースは相対パスのまま)、ルートの長さ 100 文字を保証する検査と、260 文字以上のソースを止める検査を加え、testfw の試験のファイル名を短くすると決めました (状態: 対応中)。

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
    - 調査の結果 (2026-12-04、z8g4、Windows ビルド 26300、LongPathsEnabled は 1):
        - 確定した根因: Windows の Win32 API は、長いパスを宣言していない (マニフェストに `longPathAware` がない) プロセスでは、相対パスを「作業ディレクトリ + `\` + 相対パス」に連結した文字列が 260 文字以上になると、`..` を畳む前の長さで開くことを拒みます。絶対パスも 260 文字以上で拒みます。make.exe は、前提条件の有無を `name_mtime` の `stat` で調べ、与えられた相対パスをそのまま渡すため、この制約を受けます。makefw は、ワークスペース内のパスを作業ディレクトリからの相対パス (`../` を含む形) に正規化して make と MSVC へ渡すので、畳んだ後が 260 文字未満でも失敗します。  
          see: https://learn.microsoft.com/en-us/windows/win32/fileio/maximum-file-path-limitation (相対パスは常に MAX_PATH まで。長いパスにはレジストリとマニフェストの両方が必要)  
          see: https://raw.githubusercontent.com/mirror/make/4.4.1/src/remake.c (`name_mtime`。`char tem[MAX_PATH+1]` へ長さを確かめずに複写してから `stat` を呼ぶ)  
          see: https://raw.githubusercontent.com/mirror/make/4.4.1/src/dir.c (`find_directory`、`local_stat`)  
          see: https://raw.githubusercontent.com/mirror/make/master/src/w32/utf8.manifest (上流の最新のマニフェストも `activeCodePage` だけで、`longPathAware` を持たない)
        - マニフェストの実測: devbin-win の make.exe (GNU Make 4.4.1、x86_64-w64-mingw32、msvcrt.dll を使用) の埋め込みマニフェストは、mingw の既定のもの (`requestedExecutionLevel` と `supportedOS` だけ) で、`longPathAware` を持ちません。MSVC 14.44 の cl.exe、link.exe、lib.exe と、MSYS の sh.exe、cp.exe も持ちません。python.exe、cmd.exe、powershell.exe は持ちます。devbin-win の Git には make.exe が同梱されていません。CI の Windows のランナーの make も GNU Make 4.4.1 (x86_64-w64-mingw32) です (マニフェストは未確認)。
        - 境界の実測 (小さな再現。ファイルの有無を各ツールで確かめた):

          | 与え方 | 連結した長さ | 畳んだ長さ | make、cl (ソース、`/I`、`/Fo`) | link (入力) | Python、cmd、PowerShell、MSYS の sh |
          |---|---|---|---|---|---|
          | `../sib/<名前>` (相対) | 259 | 225 | 成功 | 成功 | 成功 |
          | `../sib/<名前>` (相対) | 260 | 226 | 失敗 | 失敗 | 成功 |
          | 同じファイルを畳んだ絶対パスで指定 | - | 226 から 236 | 成功 | 成功 | 成功 |
          | 絶対パス (`..` なし) | - | 259 | 成功 | 成功 | 成功 |
          | 絶対パス (`..` なし) | - | 260 | 失敗 | 成功 | 成功 |

          境界は、畳む前の長さの 260 文字です (259 文字までは成功)。make の `$(wildcard)` も同じ長さで見つけられなくなります。MSYS のツールは NT のパスを直接使うため、制約を受けません。
        - テストでの境界の実測 (ルート 264f49a7、makefw fadf311、testfw f1550a4。単独の実行): TEMP が 79 文字と 80 文字では合格し、81 文字と 82 文字では「No rule to make target」で失敗しました。連結した長さは「TEMP の長さ + 179」で、80 文字で 259、81 文字で 260 になり、上の境界と一致します。既定の TEMP (`C:\Users\<ユーザー名>\AppData\Local\Temp`) では、ユーザー名が 52 文字以上のときだけ失敗する計算です。
        - 長いパスに対応させた make.exe の実測: make.exe の一時的な複製の埋め込みマニフェストを `longPathAware` 付きに書き換えると、連結した長さが 260 文字以上でも前提条件を見つけ、TEMP が 85 文字のテストも合格しました。ただし、TEMP が 100 文字では、ADD_SRCS の一覧の表示に「bash.exe: warning: could not find /tmp, please create!」が混ざって失敗しました (原因は未特定)。また、相対パスの文字列そのものが 259 から 262 文字のときに、書き換えた make.exe がアクセス違反 (0xc0000005) で止まりました。cl.exe と link.exe は Microsoft の署名付きの配布物で、同じ対応はできません。
        - 影響範囲の見積もり (作業ツリーの makepart.mk とヘッダーの配置からの概算。Windows だけ): 実際の app では、make の前提条件より先に、cl.exe のインクルードが上限に当たります。Google Test のインクルード パスは `../../../../../../framework/testfw/gtest/include` の形で渡り、最も深いヘッダー (`gmock/internal/custom/gmock-generated-actions.h`) を連結した長さが最大になります。`process-orchestration-sample` の `ipcTransportUnixWindowsTest` と同じ配置で `#include <gmock/gmock.h>` を cl.exe に与えると、ワークスペースのルートが 63 文字までは成功し、64 文字から「C1083: Cannot open include file」で失敗しました。同じインクルード パスを畳んだ絶対パスで与えると、70 文字でも成功しました。

          | app | 現状で通るルートの長さの上限 (インクルード) | 同 (TEST_SRCS、ADD_SRCS) | 畳んだパスで渡した場合の上限 (インクルード、ソース) |
          |---|---|---|---|
          | process-orchestration-sample | 63 | 81 | 180、159 |
          | subfolder-sample | 72 | - | 180、- |
          | cplat | 83 | 97 | 180、162 |
          | string-catalog-sample | 89 | 99 | 180、158 |
          | override-sample | 103 | 145 | 180、192 |
          | porter、struct-meta | 106 | 136、140 | 180、193 と 185 |

          CI のルート (`D:\a\c-modernization-kit\c-modernization-kit`) は 45 文字で、余裕は 18 文字です。テスト ディレクトリの名前が長くなるか階層が深くなると、CI でも同じ失敗が起きます (階層が 1 つ増えると、名前の長さに加えて `../` の 3 文字も増えます)。LIBSDIR、OUTPUT_DIR、`obj/` 配下の成果物も相対パスで渡るため、同じ制約を受けます (長さは未計測)。
        - 選択肢の評価:

          | 選択肢 | 利用者が普通の深さで当たる可能性への効果 | CI | 根本性 | 副作用 |
          |---|---|---|---|---|
          | A | なし (テストだけの対処) | 影響なし (CI の TEMP は 39 文字) | 低い。既定の TEMP ではユーザー名が 52 文字以上でないと起きない | 本数が増え、MSVC のコンパイルの時間が延びる |
          | B | なし | 書き込める短い場所が環境ごとに異なる | 低い | テストが環境に依存する |
          | C | 原因は分かるが、ビルドはできないまま | 余裕の縮小に早く気付ける | 中。診断の改善 | インクルードは、ヘッダーの長さが解析時に分からず、検出できない。make には文字数を数える関数がなく、シェルを使うと Windows の解析が遅くなる |
          | D | なし。cl.exe と link.exe が先に上限に当たる | ランナーの make の差し替えが必要 | 低い | アクセス違反の事例があり、上流の対応もない。配布物の書き換えを保守することになる |
          | E | 大きい。最も厳しい app で、ルートの上限が 63 文字から 150 文字台へ広がる見込み | 余裕が 18 文字から 110 文字以上へ広がる見込み | 高い。make と MSVC の双方に効く | 空白を含むワークスペースでは絶対パスを使えず、相対パスのままになる。コマンド ラインとログが長くなる |
          | F (新規) | 上限を数値で示せる | 余裕の縮小を Linux の CI でも検出できる | 中。再発の防止 | 検査のスクリプトの保守 |

          F は、リポジトリ内の makepart.mk とヘッダーの配置から、連結した長さの最大値と、通るルートの長さの上限を計算する検査です。保証するルートの長さを決め、下回ったら失敗させます。
    - 推奨案 (調査後): E を主とし、F を加えます。C は、E の後も 260 文字以上になるソースを `$(error)` で止める形に絞ります。A は任意とし、D と B は採りません。
        - E: Windows で、ワークスペースのパスが空白を含まない場合に、INCDIR、SYSTEM_INCDIR、LIBSDIR、TEST_SRCS、ADD_SRCS を、畳んだ絶対パスで make と MSVC へ渡します。畳んだ絶対パスの長さは、連結した長さを上回ることがありません。空白を含む場合は相対パスのままとし、制約を文書に書きます。
        - このテスト自体は、ワークスペースのパスが空白を含むため、E では直りません。TEMP が 81 文字以上の環境を対象にする場合だけ、A (名前を 40 文字程度にし、本数を 135 本程度にする) を行います。
        - 優先度は、CI の余裕が 18 文字であることから、「低」から「中」への見直しを提案します。
    - 着手前に確かめる事項:
        - 相対パスに正規化している理由 (空白を含むワークスペース、ログの再現性、PCH の共有、コマンド ラインの長さ) のうち、絶対パスにすると損なわれるものがあるか。
        - 絶対パスにしたときの MSVC のコンパイルのレシピの長さが、MSYS の sh の切り詰め (約 8,186 文字) に達しないか。達する場合は、応答ファイルか環境変数 `INCLUDE` で渡す方法を検討します。
        - 実際のワークスペースを長いルート (64 文字以上、100 文字、150 文字) に置いたビルドとテストで、インクルードのほかに先に上限に当たる箇所 (LIBSDIR、OUTPUT_DIR、`obj/` 配下、カバレッジのツール) があるか。
        - CI のランナーの make.exe のマニフェスト。
        - TEMP が長いときの「could not find /tmp」の原因。Linux 側から起動した確認では、標準の make.exe でも TEMP が 81 文字以上で同じ警告が出ました (PowerShell から `git\bin\bash.exe` を経由して起動。z8g4 の通常の環境では、81 文字と 82 文字で出ていません)。
    - 検証の方法:
        - makefw の bin_test に、連結した長さが 260 文字以上で、畳んだ長さが 260 文字未満になる TEST_SRCS、ADD_SRCS、INCDIR を持つ一時的なワークスペースを加えます。Windows で、修正前は失敗し、修正後は成功することを確かめます。
        - Windows で、ルートが 64 文字以上のワークスペースに `process-orchestration-sample` を置き、`ipcTransportUnixWindowsTest` の make test が修正前は C1083 で失敗し、修正後は成功することを確かめます。
        - testfw の `test_long_add_srcs_keeps_recipes_short` を、TEMP が 80 文字と 81 文字の双方で実行します (空白を含むパスのため、81 文字は A を行った場合だけ成功します)。
        - Linux と Windows で、正規化後の INCDIR などの値と、既存の bin_test、全 app のビルドに差がないことを確かめます (全体のビルドは、コストを説明してから実行します)。
- **対策の選択肢**:
    - A: テストのファイル名を短くし、本数を増やして、一覧の長さ (8,192 文字超) を保ちます。テストは TEMP の長さに左右されにくくなりますが、長いパスの制約は残ります。
    - B: テストの一時ディレクトリを、短いパス (例: ドライブ直下) に作ります。CI とローカル環境で書き込める場所が異なる場合があります。
    - C: makefw が、Windows でソースの完全なパスが上限を超える場合を検出し、パスと長さを示す明確なエラーで止めます。動作は変わりませんが、原因がすぐ分かります。上限の値は、調査の結果 (make.exe の長いパスへの対応) で決めます。
    - D: 長いパスに対応した make.exe (マニフェストに `longPathAware` を持つもの) を使います。開発環境と CI コンテナー (Windows のランナー) の導入処理の変更になります。
    - E: makefw が、`ADD_SRCS` と `TEST_SRCS` の引き込みで、ワークスペース内のパスを `..` を含まない形に正規化してから make に渡します。`..` を畳んだ長さで上限にかかるかが改善の範囲を決めます。
    - F: リポジトリ内の配置から、Windows で通るワークスペースのルートの長さの上限を計算し、保証する長さを下回ったら失敗させる検査を加えます (調査で追加)。
- **推奨案**: 着手前の調査の「推奨案 (調査後)」のとおり、E を主とし、F と、対象を絞った C を加えます。調査の前は C と A の組み合わせを推奨していましたが、make.exe だけでなく cl.exe と link.exe も同じ制約を受け、実際の app ではインクルードが先に上限に当たると分かったため、改めました。
- **参考情報**: makefw fadf311 (`$(abspath)` をやめた修正)、この案件の全体管理文書の 4.8、porter の BL-014 の経緯。
