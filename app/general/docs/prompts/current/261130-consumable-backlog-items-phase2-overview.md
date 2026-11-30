<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-11-30 20:05:00 JST
最終更新エージェント: claude code (Opus。主セッション session_01KJc53R3sHho3mKmprBhJmz から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧は次の 7 つです。`../past/261125-consumable-backlog-items-backlog.md` (BL-006、BL-008、BL-009)、`../../../../../framework/docsfw/docs/prompts/past/261125-docsfw-table-caption-backlog-backlog.md` (BL-001、BL-002)、`../../../../../framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md` (BL-001、BL-002)、`../../../../cjson/docs/prompts/past/261128-cjson-patch-marker-backlog.md` (BL-001)、`../past/261022-test-assert-comment-followup3-backlog.md` (BL-003)、`../past/261024-test-assert-comment-followup4-backlog.md` (BL-002)、`../../../../porter/docs/prompts/past/261123-porter-remaining-backlog-phase2-backlog.md` (BL-014)。削除されている場合があります。
下流文書: `261130-consumable-backlog-items-phase2-discussion.md` (検討用 Markdown)、`261130-consumable-backlog-items-phase2-lightadr.md` (簡易 ADR)、`261130-consumable-backlog-items-phase2-backlog.md` (残課題一覧)、`261130-consumable-backlog-items-phase2-design.md` (最終仕様)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261130 消化可能な残課題 第 2 期 全体管理

ファイル名: `261130-consumable-backlog-items-phase2-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261130-consumable-backlog-items-phase2-discussion.md`) に、決定事項は簡易 ADR (`261130-consumable-backlog-items-phase2-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: `261130-consumable-backlog-items-phase2`

検討用 Markdown の版: 2

状態: 最終仕様の承認待ち (第 2 ゲート)

## 作業 WBS と進捗管理

この案件の作業 WBS です。対象は、ユーザーが選んだ 3 群 11 件の残課題と、その調査で広げた第一者のテスト ファイルのタグの補完 (121 本) と任意実行の検査です。群 3 の 2 件は対策済みで、記録だけを更新します。4 章は、最終仕様の「作業の単位」(U01 から U40) を段階ごとにまとめています。  
小項目 (末端項目) 1 件ごとに、着手直前 (🔄 への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態の再判定) に、この文書を更新します。決定事項は簡易 ADR に、見送り事項と範囲外の気付きは残課題一覧 (`261130-consumable-backlog-items-phase2-backlog.md`) に記録します。

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ⚠️ 1. 検討用 Markdown のための情報収集と質問の実施
    - ⚠️ 1.1. 前提条件と要求事項の調査 (11 件の現状の確認、対策の選択肢と規模の調査)。未確認の事項: 対策元の 7 つの残課題一覧の状態の「検討中」への更新は、ユーザーの指示 (この段階では past の文書を変更しない) により行っていません。必要な更新は「対策元の残課題一覧へ反映が必要な事項」に列挙しています。確認方法: ユーザーの許可を得てから更新します。
    - ✅ 1.2. 課題・論点の抽出と、明確化のための確認項目 ([Q-001](261130-consumable-backlog-items-phase2-discussion.md#q-001-sockettest-のタグの補完範囲) から [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法)) の作成、初期の簡易 ADR と残課題一覧の作成
    - ✅ 1.3. 版 1 の回答の受付と記録 (2026-11-30 19:42:57 に保存。回答者 Tetsuo Honda。Q-001 A、Q-002 A、Q-003 A、Q-004 A、Q-005 B、Q-006 A、Q-007 A、Q-008 A、Q-009 B、Q-010 A。補足なし)
    - ✅ 1.4. 版 1 の回答の検証 (各 Q の **Assessment**)、簡易 ADR の [LADR-004](261130-consumable-backlog-items-phase2-lightadr.md#ladr-004-テストのタグの補完範囲) から [LADR-012](261130-consumable-backlog-items-phase2-lightadr.md#ladr-012-windows-での検証の方法) の作成、残課題一覧の BL-001 の扱いの変更、作業 WBS の見直し (Q-002 の A による対象の拡大)。対策元の残課題一覧への合意方針の反映は、1.1 と同じ理由で保留
    - ✅ 1.5. 版 2 の確認項目 ([Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用)、[Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査)) の作成 (Q-002 の A で新しく生じた論点)
    - ✅ 1.6. 版 2 の回答の受付と記録 (2026-11-30 19:56:49 に保存。回答者 Tetsuo Honda。Q-011 A。Q-012 C、補足「指摘があれば失敗する検査を加えますが、CI で毎回実施すると時間がかかるため任意実行とします。」)
    - ✅ 1.7. 版 2 の回答の検証 (各 Q の **Assessment**)、簡易 ADR の [LADR-005](261130-consumable-backlog-items-phase2-lightadr.md#ladr-005-テスト-ファイルへの-clang-format-の適用) の変更と [LADR-013](261130-consumable-backlog-items-phase2-lightadr.md#ladr-013-テストのタグの不足を検出する任意実行の検査) の追加、作業 WBS の見直し
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (Q-001 から Q-012 はすべて解決済み。6 観点はすべて確認済み)
    - ✅ 2.2. 方針・前提条件の合意確定 (LADR-001 から LADR-013 と、解決済み Q の回答および初期依頼との一致を確認)
- 🔄 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261130-consumable-backlog-items-phase2-design.md` の作成 (課題ごとの対策、共通の規則、作業の単位 U01 から U40、統合の順序、受入条件、知見の反映計画)。対策元の残課題一覧の「対応中」への更新は、ユーザーの指示により保留し、最終仕様の U40 で承認の後に行うと定めた
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (LADR-001 から LADR-013 との照合。単位のファイル数の合計が 121 本と一致することを確認)
    - 🔄 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート: 作業着手の合意。あわせて Git の書き込み操作の許可の範囲を確認) ← **CURRENT**
- ⏸️ 4. 承認された最終仕様に従った作業の実施 (単位と段階は最終仕様の「作業の単位」と「統合の順序」)
    - ⏸️ 4.1. 対策元の 7 つの残課題一覧の「対応中」の記録 (U40 の前半)
    - ⏸️ 4.2. 段階 1: U01 docsfw の辞書、U02 docsfw の引用の中のキャプション、U03 assert の検証コマンド、U04 テストのタグの検査
    - ⏸️ 4.3. 段階 2: U11 から U16 の `errors=` の解消 (makefw、testfw、docsfw、doxyfw、親、cjson と porter)
    - ⏸️ 4.4. 段階 3: U17 Windows の引き込みのコピー、U18 テストの実行の省略の判定 (Windows 側のセッションの検証を含む)
    - ⏸️ 4.5. 段階 4: U19 testfw、U20 cplat の socketTest、U21 から U24 cplat、U27 外部由来のライブラリを包む app、U28 親の app のテスト
    - ⏸️ 4.6. 段階 5: U32 から U35 porter の libporter と cmd (make による検証は `porter_test_helper.h` の衝突の解消後)
    - ⏸️ 4.7. 段階 6 (後回し): U25 cplat の clock、U26 cplat の etw-viewerTest、U31 porter の integration (BL-008、BL-009)、U36 process-orchestration-sample
    - ⏸️ 4.8. 統合ごとの CI の確認 (`build-and-test-linux`、`build-and-test-windows`、`warnings-summary`、警告のまとめ)
    - ⏸️ 4.9. 正本ドキュメントおよびコード コメントへの永続的知見の反映の確認 (最終仕様の「知見の反映計画」)
    - ⏸️ 4.10. 受入条件への適合確認 (全作業の完了確認)
    - ⏸️ 4.11. 簡易 ADR の最終確認
    - ⏸️ 4.12. 残課題一覧の再構築と整理、および対策元の 7 つの残課題一覧の最終状態の確定 (U40 の後半)
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了)

## 対象と参照資料

依頼の源泉: ユーザーの指示 (2026-11-30 の対話。主エージェントを経由)。新しい案件 `261130-consumable-backlog-items-phase2` の検討段階 (第 1 ゲートのための文書の作成) だけを行い、実装はしません。

今回の対象範囲 (ユーザーが選んだ 3 群 11 件):

Table: 対象の残課題と現状

| 群 | 対策元 | 課題 ID | 概要 | 現状 (2026-11-30) | 規模 |
| --- | --- | --- | --- | --- | --- |
| 1 | [261125-consumable-backlog-items](../past/261125-consumable-backlog-items-backlog.md) | BL-006 | socketTest の Windows 専用の待機のテストのタグと TearDown の参照 | 残っている。範囲は残課題の記載より広い | 中 (コメントの追加のみ。28 件のテスト) |
| 1 | 同上 | BL-008 | certificateTest.cc の複数のスイートとタグのないテスト | 残っている | 小から中 (5 ファイルへの分割と共通部分の移動) |
| 1 | 同上 | BL-009 | nonblockingStopIntegrationTest と porterCancelFailureTest のタグ | 残っている | 小 (6 件のテスト) |
| 2 | [261125-docsfw-table-caption-backlog](../../../../../framework/docsfw/docs/prompts/past/261125-docsfw-table-caption-backlog-backlog.md) | BL-001 | 90_local-katakana.json の no_space の重複 | 残っている | 小 |
| 2 | 同上 | BL-002 | 引用の中の CodeBlock: と Figure: の Pandoc と MkDocs の非対称 | 一部 (Pandoc 側は変換済み、MkDocs 側が未対応) | 中 |
| 2 | [261125-makefw-backlog](../../../../../framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md) | BL-001 | テストの errors="replace" によるデコード エラーの隠蔽 | 残っている。同じ指定がほかに 61 か所 | 小 (makefw の 17 か所) から中 (全体の 78 か所) |
| 2 | 同上 | BL-002 | Windows で inject やフィルターを削除しても古いコピーが残る | 残っている (読解で確認。Windows での再現は未確認) | 中 |
| 2 | [261128-cjson-patch-marker](../../../../cjson/docs/prompts/past/261128-cjson-patch-marker-backlog.md) | BL-001 | assert の検証コマンドが static_assert のための assert.h も検出する | 残っている (83 件を誤検出) | 小 |
| 3 | [261022-test-assert-comment-followup3](../past/261022-test-assert-comment-followup3-backlog.md) | BL-003 | testfw の変更が app 直下の make test の省略判定に反映されない | 対策済み (makefw 5cc57da) | なし (記録の更新のみ) |
| 3 | [261024-test-assert-comment-followup4](../past/261024-test-assert-comment-followup4-backlog.md) | BL-002 | makefw の変更が app 直下の make の省略判定に反映されない | 対策済み (makefw 5a72b0c) | なし (記録の更新のみ) |
| 3 | [261123-porter-remaining-backlog-phase2](../../../../porter/docs/prompts/past/261123-porter-remaining-backlog-phase2-backlog.md) | BL-014 | 省略の判定がテストの実行ファイルの古さを見ない | 残っている | 中 (testfw と makefw) |

対象成果物 (暫定。回答により確定): `app/cplat` と `app/porter` のテスト、`framework/docsfw` の辞書、`stage_livedocs.py`、MkDocs のフック、テスト、`framework/makefw` の make ファイルと Python、`framework/testfw` のスクリプト、`app/general/docs/coding-guideline.md`、および Q-006 の回答によっては testfw、docsfw、doxyfw、`app/general`、`app/cjson`、`app/porter` の Python。

書き込み可能な検討文書 (フェーズ 1 の範囲):

- この文書
- 検討用 Markdown (`261130-consumable-backlog-items-phase2-discussion.md`)
- 簡易 ADR (`261130-consumable-backlog-items-phase2-lightadr.md`)
- 残課題一覧 (`261130-consumable-backlog-items-phase2-backlog.md`)

対策元の残課題一覧への継続作業の開始の記録は、ユーザーの指示により、この段階では行いません。

参照資料と版 (いずれも 2026-11-30 の作業ツリー。親リポジトリ f3728a03、cplat 4fba2fb8、porter 093fb5e、cjson afee5a2、docsfw 953f961、makefw 432f29a、testfw 5778b41):

- `AGENTS.md` (リポジトリ ルート)
- `app/general/.agents/skills/agree-before-implement/SKILL.md` と `assets/` のテンプレート
- `framework/docsfw/docs/japanese-technical-writing-guideline.md`
- 上記の 7 つの対策元の残課題一覧
- `framework/testfw/docs/how-to-test.md` (「テスト ファイルとスイート名を一致させる」)、`framework/testfw/docs/about-test-phase.md`、`framework/testfw/docs/test-subprocedures.md`
- `app/general/docs/source-style-guideline.md` (「整形結果の確定と手作業修正の禁止」)
- `app/general/docs/python-text-encoding-guideline.md` (「安易なエラー抑制の禁止」)
- `app/general/docs/coding-guideline.md` (「assert を使用しない」、「異常状態の検出とプロセス終了」の「検証」)
- `framework/makefw/docs/build-configurations.md` (「ビルド署名に含まれる入力」)
- `framework/makefw/bin_internal/resolve_app_deps.sh`、`framework/makefw/makefiles/__each_app_template.mk`、`_collect_srcs.mk`、`makesrc_c_cpp.mk`、`makelibsrc_c_cpp.mk`
- `framework/testfw/bin_internal/exec_test_c_cpp.sh`
- `framework/docsfw/livedocs/bin/stage_livedocs.py`、`framework/docsfw/bin_internal/pandoc-filters/codeblock-caption-line.lua`、`framework/docsfw/bin_internal/text_style_jp_engine.py`

## 調査で判明した事実

### 群 1: テストのエビデンスのタグ

- `socketTest.cc` (86 件のテスト) に `python3 framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run` を実行すると、26 件のテストに 449 件の指摘が出ます (`test-comment-assertion-check` 271 件、`test-comment-expect-call-check` 81 件、`test-comment-expect-call-step` 84 件、`test-comment-pre-assert-phase` 12 件、`test-comment-function-paren` 1 件)。BL-006 の 6 件の指摘は 114 件です。TearDown の参照がないテストは 23 件です。不足のあるテストは、重複を除いて 28 件です。残課題一覧の「Linux と共通の部分のテストは確認ごとにタグを付けている」は、BL-006 の作成後に追加されたテスト (cplat 8252c026、4fba2fb8 など) を含め、現在は成り立ちません。
- `certificateTest.cc` は、5 つのスイート (`certificateTest`、`certificate_rejection_test`、`certificate_open_test`、`certificate_group_test`、`certificate_packet_test`) を 1 ファイルに置いています。指摘は末尾の `TEST(certificateTest, tcp_stop_during_certificate_exchange_completes_quickly)` の 5 件だけで、フェーズのコメントもありません。このテストは `TEST` で、同名の `TEST_P` のスイート (`transports_and_trust/certificateTest` として登録) とは別のスイートとして登録されます。
- `nonblockingStopIntegrationTest.cc` は 3 件のテストに 28 件、`porterCancelFailureTest.cc` は 3 件のテストに 46 件 (`test-comment-assertion-check` 27 件、`test-comment-on-call-state` 10 件など) の指摘があります。
- 4 ファイルとも、clang-format 23.1.1 の出力と差分があります (`socketTest.cc` 709 行、`certificateTest.cc` 186 行、`porterCancelFailureTest.cc` 134 行、`nonblockingStopIntegrationTest.cc` 9 行)。

### 群 1 の横断調査

`app/*/test/` と `framework/testfw/test/` の Git 管理下の `.cc` (1,181 ファイル) に `text_style_jp.py --mode cpp --dry-run` を実行し、`test-comment-*` の指摘を数えました。

Table: テストのタグの指摘の分布

| 場所 | 指摘のあるファイル | 指摘の件数 |
| --- | --- | --- |
| `app/porter` | 50 | 1,924 |
| `app/cplat` | 55 | 1,691 |
| `app/process-orchestration-sample` | 3 | 89 |
| `app/openssl` | 1 | 35 |
| `app/service-sample` | 1 | 20 |
| `app/string-catalog-sample` | 2 | 19 |
| `app/cjson` | 2 | 9 |
| `app/struct-meta` | 3 | 7 |
| `framework/testfw` | 1 | 7 |
| `app/sqlite`、`app/lua`、`app/zlib` | 各 1 | 6、6、4 |
| 合計 | 121 | 3,817 |

群 1 の 4 ファイル (546 件) を除くと、117 ファイルに 3,271 件が残ります。Q-002 の A により、この 117 本も対象に加えます。

117 本のうち 92 本は clang-format 23.1.1 の出力と差分があり、合計 11,996 行です (内訳は検討用 Markdown の Q-011)。2026-11-30 19:50 の時点で、別のセッションが `app/cplat` の `test/src/cmd/etw-viewerTest/etw-viewerTest.cc` と `test/src/libcplatTest/clock/localTimeTest/localTimeTest.cc` を未コミットで変更しています。どちらも 117 本に含まれます (指摘はそれぞれ 8 件と 22 件)。

### 群 2: framework などの小さな残課題

- docsfw の BL-001: `90_local-katakana.json` の `no_space` に `サブフォルダー` (11 行目と 26 行目) と `マッチング` (29 行目と 33 行目) が残っています。4 つの辞書のほかの分類に重複はありません。`load_dictionaries()` は語を集合に入れるため、動作への影響はありません。
- docsfw の BL-002: Pandoc 側の `codeblock-caption-line.lua` は、`Blocks` 関数が引用の中のブロックにも適用されるため、引用の中の `CodeBlock:`、図のフェンスの `Figure:`、画像の `Figure:` をキャプションへ変換します (scratchpad で `pandoc 3.11 -t native` により確認)。MkDocs 側の `convert_captions()` は、引用の中の `CodeBlock:` と `Figure:` を変換しません (docstring に明記)。Python-Markdown 3.11.3 の `md_in_html` は、引用の中の `<figure markdown="1">` を処理しません (scratchpad で確認)。
- makefw の BL-001: `framework/makefw/bin_test/` の 8 ファイル 17 か所の `errors="replace"` は残っています (`test_path_spaces.py` の行番号は 59 行目などから 64 行目などへ移動)。`bin_internal/` にも 4 か所あります。リポジトリ全体では、第一者の Python の 34 ファイル 78 か所に `errors=` の指定があります。makefw はコンパイラの出力を `$(ICONV)` で UTF-8 へ変換してから出力します。
- makefw の BL-002: `generate_cp_src_rule` の前提条件は、存在する inject とフィルターのファイルを `$(wildcard ...)` で列挙するだけです。`_MAKEFW_FORCED_COPY_TARGETS` は Linux だけで計算します (`_collect_srcs.mk` の 110 行目から 121 行目)。読解の上では、残課題一覧の推定どおり、Windows ではファイルの削除の後にコピーが作り直されません。
- cjson の BL-001: 規範の検証コマンド (`coding-guideline.md` の 3032 行目から) の結果は 83 件で、すべて `#include <assert.h>` の行です。`assert(` の使用は 0 件です。83 ファイルはすべて同じファイルの中で `static_assert` を使っています。

### 群 3: make test の省略の判定

- followup3 の BL-003 (testfw の入力): 対策済みです。`resolve_app_deps.sh` の `collect_testfw_signature_files` (944 行目から 976 行目) が、testfw の make ファイル、`libsrc/`、`include*/`、`gtest/TARGET_GTEST_VERSION`、`list_signature_scripts.sh` の出力を、テストを持つ app の `build` と `test` の署名に加えます。導入は makefw 5cc57da (2026-10-24) で、設計は `../past/261024-test-assert-comment-followup4-design.md` の「app 直下の署名に加える testfw の入力」です。対策元の残課題一覧の状態は「未着手」のままです。
- followup4 の BL-002 (makefw の入力): 対策済みです。`collect_makefw_signature_files` (924 行目から 942 行目) が、`list_signature_inputs.sh` の出力 (makefw の `makefiles/` と `bin_internal/` のスクリプト) を、すべての app の `build` と `test` の署名に加えます。テスト ディレクトリ単位の判定 (`exec_test_c_cpp.sh` の 206 行目から 216 行目) も同じ範囲を使います。導入は makefw 5a72b0c (2026-10-24) で、設計は `../past/261024-test-assert-comment-followup5-design.md` です。`framework/makefw/docs/build-configurations.md` の「ビルド署名に含まれる入力」にも記載があります。対策元の残課題一覧の状態は「未着手」のままです。
- porter の BL-014 (実行ファイルの古さ): 残っています。`exec_test_c_cpp.sh` の `compute_test_signature` (162 行目から) は、ソースなどの入力の内容だけを署名にし、テストの実行ファイルを含めません。署名はテストの実行の直前に計算し、成功時に `test.stamp` へ書きます (729 行目から 745 行目、916 行目から 924 行目)。
- 3 件の根の比較: followup3 の BL-003 と followup4 の BL-002 は、同じ根 (app 直下の署名の入力に framework のファイルが含まれていなかった) で、2026-10-24 に対策されています。porter の BL-014 は別の根で、署名が「今あるソースの内容」を表し、「実行ファイルがどの内容から作られたか」を表さない点にあります。BL-014 の事象は、framework の入力を署名に加えても防げません。

## 質問にしない前提

次の事項は、事実または規範から扱いが決まるため、質問にしていません。

- 群 3 の対策済みの 2 件は、作業 4.8 で、対策元の残課題一覧の状態を「対策済み」にし、対策したコミットと設計の文書を経緯に記録して閉じます。
- `certificateTest.cc` は、[テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の「テスト ファイルとスイート名を一致させる」に従い、スイートごとのファイルへ分けます。ファイル名とスイート名は lowerCamelCase にそろえます (`certificateRejectionTest.cc` など)。ファイルの先頭の共通の補助 (30 行目から 166 行目の無名の名前空間) は、同じディレクトリの共通のヘッダーまたはソースへ移します。具体的な名前と配置は最終仕様で定めます。
- BL-008 と BL-009 のタグは、[テスト フェーズ](../../../../../framework/testfw/docs/about-test-phase.md) の規則どおりに付け、`text_style_jp.py --mode cpp --dry-run` の指摘を 0 件にします。
- docsfw の BL-002 の `CodeBlock:` は、引用の外と同じ `.docsfw-caption` の段落に変換します。Pandoc 側は変換済みのため、Pandoc の変更は不要の見込みです。ただし、対称性を確かめるテストを Pandoc と MkDocs の双方に加えます。
- 振る舞いを変える変更は、影響する範囲の局所テストを実行します。全体テストが必要な場合は、コストを示してユーザーに確認します。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 依頼の源泉 (3 群 11 件の残課題の消化)。[LADR-001](261130-consumable-backlog-items-phase2-lightadr.md#ladr-001-案件の開始と対象の-11-件) |
| 範囲・境界 | 確認済み | [Q-001](261130-consumable-backlog-items-phase2-discussion.md#q-001-sockettest-のタグの補完範囲) (A)、[Q-002](261130-consumable-backlog-items-phase2-discussion.md#q-002-対象の-4-ファイル以外のテストの指摘の扱い) (A)、[Q-006](261130-consumable-backlog-items-phase2-discussion.md#q-006-errorsreplace-の解消の範囲) (A)、[Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) (A) |
| 入力・根拠 | 確認済み | 「参照資料と版」と「調査で判明した事実」 |
| 整合性・依存関係 | 確認済み | [Q-003](261130-consumable-backlog-items-phase2-discussion.md#q-003-変更するテスト-ファイルへの-clang-format-の適用) (A)、[Q-005](261130-consumable-backlog-items-phase2-discussion.md#q-005-mkdocs-の引用の中の-figure-の変換方式) (B)、[Q-009](261130-consumable-backlog-items-phase2-discussion.md#q-009-assert-の検証コマンドの直し方) (B)、[Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) (A)。並行するセッションの未コミットの変更との衝突は、最終仕様の「着手前の確認」と段階 6 の後回しで扱う |
| 実現性・例外 | 確認済み | [Q-004](261130-consumable-backlog-items-phase2-discussion.md#q-004-カタカナ辞書の重複の検出方法) (A)、[Q-007](261130-consumable-backlog-items-phase2-discussion.md#q-007-windows-の引き込みのコピーの作り直しの方式) (A)、[Q-008](261130-consumable-backlog-items-phase2-discussion.md#q-008-テストの実行の省略の判定の直し方) (A) |
| 受入条件・検証 | 確認済み | [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法) (A)、[Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) (C: 任意実行の検査)。検証の方法は最終仕様の「テストのソースを変更した後の検証」と各単位の完了の判定 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。Q-ID には検討用 Markdown の該当見出しへのリンクを設けます。

| Q-ID | 論点 | 推奨 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- | --- |
| [Q-001](261130-consumable-backlog-items-phase2-discussion.md#q-001-sockettest-のタグの補完範囲) | socketTest のタグの補完範囲 (BL-006) | A: ファイル全体 | 解決済み (A) | Q-002、Q-003 | [LADR-004](261130-consumable-backlog-items-phase2-lightadr.md#ladr-004-テストのタグの補完範囲) |
| [Q-002](261130-consumable-backlog-items-phase2-discussion.md#q-002-対象の-4-ファイル以外のテストの指摘の扱い) | 対象の 4 ファイル以外のテストの指摘の扱い | B: 残課題に記録 | 解決済み (A) | Q-001、Q-011、Q-012 | [LADR-004](261130-consumable-backlog-items-phase2-lightadr.md#ladr-004-テストのタグの補完範囲) |
| [Q-003](261130-consumable-backlog-items-phase2-discussion.md#q-003-変更するテスト-ファイルへの-clang-format-の適用) | 変更するテスト ファイルへの clang-format の適用 | A: 適用し、別のコミット | 解決済み (A) | Q-001、Q-011 | [LADR-005](261130-consumable-backlog-items-phase2-lightadr.md#ladr-005-テスト-ファイルへの-clang-format-の適用) |
| [Q-004](261130-consumable-backlog-items-phase2-discussion.md#q-004-カタカナ辞書の重複の検出方法) | カタカナ辞書の重複の検出方法 (docsfw の BL-001) | A: bin_test で検出 | 解決済み (A) | なし | [LADR-006](261130-consumable-backlog-items-phase2-lightadr.md#ladr-006-カタカナ辞書の重複の削除と検出) |
| [Q-005](261130-consumable-backlog-items-phase2-discussion.md#q-005-mkdocs-の引用の中の-figure-の変換方式) | MkDocs の引用の中の Figure: の変換方式 (docsfw の BL-002) | B: 引用の中だけ後処理で包む | 解決済み (B) | なし | [LADR-007](261130-consumable-backlog-items-phase2-lightadr.md#ladr-007-引用の中のキャプションの-mkdocs-の変換) |
| [Q-006](261130-consumable-backlog-items-phase2-discussion.md#q-006-errorsreplace-の解消の範囲) | errors="replace" の解消の範囲 (makefw の BL-001) | A: リポジトリ全体 | 解決済み (A) | Q-010 | [LADR-008](261130-consumable-backlog-items-phase2-lightadr.md#ladr-008-errors-によるデコード-エラーの隠蔽の解消) |
| [Q-007](261130-consumable-backlog-items-phase2-discussion.md#q-007-windows-の引き込みのコピーの作り直しの方式) | Windows の引き込みのコピーの作り直しの方式 (makefw の BL-002) | A: 再現の確認後、構成を記録 | 解決済み (A) | Q-010 | [LADR-009](261130-consumable-backlog-items-phase2-lightadr.md#ladr-009-windows-の引き込みのコピーの作り直し) |
| [Q-008](261130-consumable-backlog-items-phase2-discussion.md#q-008-テストの実行の省略の判定の直し方) | テストの実行の省略の判定の直し方 (porter の BL-014) | A: ビルド時の署名を記録 | 解決済み (A) | Q-010 | [LADR-010](261130-consumable-backlog-items-phase2-lightadr.md#ladr-010-テストの実行の省略の判定) |
| [Q-009](261130-consumable-backlog-items-phase2-discussion.md#q-009-assert-の検証コマンドの直し方) | assert の検証コマンドの直し方 (cjson の BL-001) | B: 2 つのコマンド | 解決済み (B) | なし | [LADR-011](261130-consumable-backlog-items-phase2-lightadr.md#ladr-011-assert-の検証コマンド) |
| [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法) | Windows での検証の方法 | A: Windows 側のセッションへ依頼 | 解決済み (A) | Q-006、Q-007、Q-008 | [LADR-012](261130-consumable-backlog-items-phase2-lightadr.md#ladr-012-windows-での検証の方法) |
| [Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) | 広げたテスト ファイルへの clang-format の適用 | A: 117 本にも適用し、別のコミット | 解決済み (A) | Q-002、Q-003 | [LADR-005](261130-consumable-backlog-items-phase2-lightadr.md#ladr-005-テスト-ファイルへの-clang-format-の適用) |
| [Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) | テストのタグの不足の再発を防ぐ検査 | A: 検査を加えて CI で実行 | 解決済み (C: 検査を加え、任意実行) | Q-002、Q-004 | [LADR-013](261130-consumable-backlog-items-phase2-lightadr.md#ladr-013-テストのタグの不足を検出する任意実行の検査) |

## 対策元の残課題一覧へ反映が必要な事項

ユーザーの指示により、この段階では対策元の残課題一覧を変更していません。許可を得た時点で、次を反映します。

- 7 つの対策元の残課題一覧の先頭のメタ情報の「下流文書」に、この文書と検討用 Markdown のパスを追記します。
- 次の 9 件の状態を「未着手」から「検討中」にし、「継続作業での経緯と対処」に、継続案件 `261130-consumable-backlog-items-phase2` で検討を開始したことを記録します: `261125-consumable-backlog-items-backlog.md` の BL-006、BL-008、BL-009、`261125-docsfw-table-caption-backlog-backlog.md` の BL-001、BL-002、`261125-makefw-backlog-backlog.md` の BL-001、BL-002、`261128-cjson-patch-marker-backlog.md` の BL-001、`261123-porter-remaining-backlog-phase2-backlog.md` の BL-014。
- `261125-consumable-backlog-items-backlog.md` の BL-006 の「現状の事象」の前提 (Linux と共通の部分は記載済み) が現在は成り立たないことを、経緯に記録します。
- `261022-test-assert-comment-followup3-backlog.md` の BL-003 と `261024-test-assert-comment-followup4-backlog.md` の BL-002 は、対策済みであること (makefw 5cc57da、5a72b0c、2026-10-24) を経緯に記録し、状態を「対策済み」にします。

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261130-consumable-backlog-items-phase2-design.md` (作成済み、第 2 ゲートの承認待ち)

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (2026-11-30 確定)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 最終仕様の「作業の単位」の各単位の対象

受入条件: 最終仕様の「受入条件」の 1 から 12

## 経緯

案件の進行上の出来事を、発生順に末尾へ追記します。個々の決定の内容は簡易 ADR に記載し、ここには出来事と参照先だけを記載します。

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-30 18:40 | 案件の開始 | 11 件の現状を調査し (対策済み 2 件、一部 1 件、残る 8 件)、全体管理文書、検討用 Markdown (版 1、Q-001 から Q-010)、簡易 ADR ([LADR-001](261130-consumable-backlog-items-phase2-lightadr.md#ladr-001-案件の開始と対象の-11-件) から [LADR-003](261130-consumable-backlog-items-phase2-lightadr.md#ladr-003-対策済みの課題の扱い))、残課題一覧を作成。対策元の残課題一覧の更新は、ユーザーの指示により保留。作業 WBS 1.3 (版 1 の回答の受付) で停止 |
| 2026-11-30 19:55 | 版 1 の回答の記録と検証、版 2 の質問の追加 | Tetsuo Honda の回答 (2026-11-30 19:42:57 JST。Q-001 A、Q-002 A、Q-003 A、Q-004 A、Q-005 B、Q-006 A、Q-007 A、Q-008 A、Q-009 B、Q-010 A) を検討用 Markdown へ記録して検証し、簡易 ADR に [LADR-004](261130-consumable-backlog-items-phase2-lightadr.md#ladr-004-テストのタグの補完範囲) から [LADR-012](261130-consumable-backlog-items-phase2-lightadr.md#ladr-012-windows-での検証の方法) を追加。Q-002 の A (推奨の B と異なる) で対象が 121 本に広がったため、作業 WBS 4 章を見直し、残課題一覧の BL-001 を対策対象へ変更。新しく生じた論点を版 2 の [Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用)、[Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) として追加し、作業 WBS 1.6 で停止 |
| 2026-11-30 20:05 | 版 2 の回答の記録と検証、第 1 ゲートの通過、最終仕様の作成 | Tetsuo Honda の回答 (2026-11-30 19:56:49 JST。Q-011 A、Q-012 C と補足) を記録して検証し、簡易 ADR の LADR-005 を変更、LADR-013 を追加。Q-001 から Q-012 がすべて解決済みで、6 観点がすべて確認済みのため、版 2 を合意版として第 1 ゲートを通過。最終仕様 (`261130-consumable-backlog-items-phase2-design.md`) を作成し、作業 WBS 3.3 (第 2 ゲート: 最終仕様の承認待ち) で停止 |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
