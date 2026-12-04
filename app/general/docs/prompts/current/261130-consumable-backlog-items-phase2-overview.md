<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-04 14:04:00 JST
最終更新エージェント: claude code (Opus 5.5。一括進行の統括 session_01KJc53RVYNGgfcitng7LYAm)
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

検討用 Markdown の版: 3

状態: 完了 (2026-12-04、第 3 ゲート通過。ユーザーが対話で一括進行の 8 案件の成果物を承認)

## 作業 WBS と進捗管理

この案件の作業 WBS です。対象は、ユーザーが選んだ 3 群 11 件の残課題と、その調査で広げた第一者のテスト ファイルのタグの補完 (121 本) と任意実行の検査です。群 3 の 2 件は対策済みで、記録だけを更新します。群 2 の makefw の BL-002 は、makefw の別の案件へ移管し、記録だけを更新します。4 章は、最終仕様の「作業の単位」(U01 から U40) を段階ごとにまとめています。  
小項目 (末端項目) 1 件ごとに、着手直前 (🔄 への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態の再判定) に、この文書を更新します。決定事項は簡易 ADR に、見送り事項と範囲外の気付きは残課題一覧 (`261130-consumable-backlog-items-phase2-backlog.md`) に記録します。

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (11 件の現状の確認、対策の選択肢と規模の調査。2026-12-01 に、ユーザーの許可を受け、対策元の 7 つの残課題一覧の対象項目 (makefw の BL-002 を除く 8 件) を「検討中」へ更新し、継続案件の経緯とメタ情報を記録した)。対策元の「対策済み」への更新 (followup3 の BL-003、followup4 の BL-002) と BL-006 の前提の記録は、許可の範囲 (「検討中」への遷移) の外のため、最終仕様の U40 で行う
    - ✅ 1.2. 課題・論点の抽出と、明確化のための確認項目 ([Q-001](261130-consumable-backlog-items-phase2-discussion.md#q-001-sockettest-のタグの補完範囲) から [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法)) の作成、初期の簡易 ADR と残課題一覧の作成
    - ✅ 1.3. 版 1 の回答の受付と記録 (2026-11-30 19:42:57 に保存。回答者 Tetsuo Honda。Q-001 A、Q-002 A、Q-003 A、Q-004 A、Q-005 B、Q-006 A、Q-007 A、Q-008 A、Q-009 B、Q-010 A。補足なし)
    - ✅ 1.4. 版 1 の回答の検証 (各 Q の **Assessment**)、簡易 ADR の [LADR-004](261130-consumable-backlog-items-phase2-lightadr.md#ladr-004-テストのタグの補完範囲) から [LADR-012](261130-consumable-backlog-items-phase2-lightadr.md#ladr-012-windows-での検証の方法) の作成、残課題一覧の BL-001 の扱いの変更、作業 WBS の見直し (Q-002 の A による対象の拡大)。対策元の残課題一覧の「検討中」への更新は、1.1 のとおり 2026-12-01 にユーザーの許可を受けて実施した。それ以外の合意方針の反映は、最終仕様の U40 で行う
    - ✅ 1.5. 版 2 の確認項目 ([Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用)、[Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査)) の作成 (Q-002 の A で新しく生じた論点)
    - ✅ 1.6. 版 2 の回答の受付と記録 (2026-11-30 19:56:49 に保存。回答者 Tetsuo Honda。Q-011 A。Q-012 C、補足「指摘があれば失敗する検査を加えますが、CI で毎回実施すると時間がかかるため任意実行とします。」)
    - ✅ 1.7. 版 2 の回答の検証 (各 Q の **Assessment**)、簡易 ADR の [LADR-005](261130-consumable-backlog-items-phase2-lightadr.md#ladr-005-テスト-ファイルへの-clang-format-の適用) の変更と [LADR-013](261130-consumable-backlog-items-phase2-lightadr.md#ladr-013-テストのタグの不足を検出する任意実行の検査) の追加、作業 WBS の見直し
    - ✅ 1.8. Windows のマージ後の前提の再確認 (親リポジトリ d9201f97、cplat 8a6caad2、porter 672da04、cjson 02d5fab。結果は「Windows のマージ後の前提の再確認 (2026-12-01)」) と、版 3 の確認項目 ([Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件)) の作成
    - ✅ 1.9. 版 3 の回答の受付と記録 (2026-12-01 19:01:33 に保存。回答者 Tetsuo Honda。[Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) A。補足なし)
    - ✅ 1.10. 版 3 の回答の検証 (Q-013 の **Assessment**)、簡易 ADR の [LADR-009](261130-consumable-backlog-items-phase2-lightadr.md#ladr-009-windows-の引き込みのコピーの作り直し) と [LADR-003](261130-consumable-backlog-items-phase2-lightadr.md#ladr-003-対策済みの課題の扱い) への反映、作業 WBS の見直し (4.4 から U17 を除いた)。この案件の残課題一覧へ BL-003 (移管の記録) を追加し、対策元の makefw の残課題一覧の BL-002 に移管を記録した
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (Q-001 から Q-012 はすべて解決済み。6 観点はすべて確認済み)
    - ✅ 2.2. 方針・前提条件の合意確定 (LADR-001 から LADR-013 と、解決済み Q の回答および初期依頼との一致を確認)
    - ✅ 2.3. 版 3 の Q-013 の解決の確認と、合意版の再確定 (Q-001 から Q-013 はすべて解決済み。6 観点はすべて確認済み。LADR-001 から LADR-013 と、解決済み Q の回答および初期依頼との一致を確認。合意版は版 3。U17 以外の単位は、版 2 の合意のまま変わらない)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261130-consumable-backlog-items-phase2-design.md` の作成 (課題ごとの対策、共通の規則、作業の単位 U01 から U40、統合の順序、受入条件、知見の反映計画)。対策元の残課題一覧の「対応中」への更新は、ユーザーの指示により保留し、最終仕様の U40 で承認の後に行うと定めた
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (LADR-001 から LADR-013 との照合。単位のファイル数の合計が 121 本と一致することを確認)
    - ✅ 3.3. 最終仕様の改訂 (2026-12-01。Windows のマージ後の前提の再確認の結果を反映。件数と行番号の更新、衝突の解消による段階の見直し、`check_c_doxygen_marker.py` の `errors=` の追加、単位ごとの手順と検証コマンドの詳細化、U17 の保留)
    - ✅ 3.4. Q-013 の回答による最終仕様の改訂 (U17 の節と単位の表の行の削除、保留の注記の解消、「対象が重なる別の案件」の表、U40、統合の順序、受入条件 8、知見の反映計画の整合。LADR-001 から LADR-013 との照合と、U17 に依存する単位がないことを確認)
    - ✅ 3.5. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート: 作業着手の合意。2026-12-02 に対話で承認。Git の書き込み操作 (パスを明示したコミットと push) は、統括の一括進行の規則として許可済み)
- ✅ 4. 承認された最終仕様に従った作業の実施 (単位と段階は最終仕様の「作業の単位」と「統合の順序」)
    - ✅ 4.1. 対策元の 7 つの残課題一覧の「対応中」の記録 (U40 の前半。2026-12-02 に、対象の 8 件を「対応中」へ、followup3 の BL-003 と followup4 の BL-002 を「対策済み」へ更新し、経緯とメタ情報を記録した)
    - ✅ 4.2. 段階 1
        - ✅ 4.2.1. U01 docsfw の辞書の重複 (`90_local-katakana.json`、`test_text_style_jp_dictionaries.py`)。同じ分類の中の重複の削除と検出のテストは docsfw 068a148。[Q-014](261130-consumable-backlog-items-phase2-discussion.md#q-014-生成された辞書の-no_space-と-add_space-の両方にある語) の回答 (A、2026-12-02 06:05) により、分類をまたぐ重複の検査を手作業の辞書へ適用 (生成された `10_microsoft.json` は対象外で、修正しない)。docsfw a56c030
        - ✅ 4.2.2. U02 docsfw の引用の中のキャプション (`stage_livedocs.py`、`livedocs_quote_figure_hook.py`、`mkdocs.yml.in`、テスト、`codeblock-caption.md`)。docsfw 57184a3。docsfw の `make bin-test` は 11 群すべて成功
        - ✅ 4.2.3. U03 assert の検証コマンド (`app/general/docs/coding-guideline.md`)。topdown の案件のコミット (a3baf21b) の後に実施し、ルート 5700010e でコミット。2 本のコマンドはどちらも 0 件
        - ✅ 4.2.4. U04 テストのタグの検査 (`check_test_comments.py`、`test_check_test_comments.py`、`about-test-phase.md`)。ルート 50a718be、testfw 9ba4335。`text_style_jp.py` の辞書の規則の指摘 (規則名の後に辞書のファイル名が続く行) も読めるようにし、テストを加えた
    - ✅ 4.3. 段階 2: `errors=` の解消
        - ✅ 4.3.1. U11 makefw。`bin_test` の 17 か所と `bin_internal` の 4 か所。makefw fe44317 (ルート 01035e05、CI 46934953287 は取り消し、確認は 47019868629)。makefw の `make bin-test` は Linux と Windows で成功 (Windows は 2026-12-03。以前からの `msvc_warning_selftest.ps1` の BOM の欠落を makefw b6defc6 で直した。cc のない環境のスキップは残課題 BL-006)
        - ✅ 4.3.2. U12 testfw。testfw fd9f702。`make bin-test` で Shift_JIS の出力を扱う 3 件が失敗したため、該当する 2 か所は理由のコメント付きで `errors="replace"` に戻し (分類 3)、Linux と Windows で成功 (Windows のシンボリック リンクの試験のスキップは残課題 BL-006)
        - ✅ 4.3.3. U13 docsfw。docsfw 4c68269。`pip cache dir` は分類 2 (OS の既定の文字コードで厳密に読む)。docsfw の `make bin-test` は成功
        - ✅ 4.3.4. U14 doxyfw。doxyfw bbb34d0。doxyfw の `make bin-test` は成功
        - ✅ 4.3.5. U15 親の `app/general`。ルート 5af33ba7。テスト、`check-nbsp.py` と `check_c_doxygen_marker.py app` の変更前後の一致を確認
        - ✅ 4.3.6. U16 cjson と porter。cjson 2e95d58、porter 3b92b21。各テストの成功を確認
    - ✅ 4.4. 段階 3: U18 テストの実行の省略の判定。testfw と makefw の一時 worktree で実装 (kiro-cli) し、差分を確認。testfw c8ed7b7、makefw 693a6b8 (ルート 78e52fde、CI 46937326970 は取り消し、確認は 47019868629)。Windows で記録の位置 (obj/md) を前提にしていなかったテストを testfw 49a2c39 で直した (ルート e402b5d9、CI 46955316126 は取り消し、確認は 47019868629)。Linux と Windows で、`make test` の 2 回目の省略、再リンクの後に省略しないこと、`test_build_input_signature.py` の成功を確認
    - ✅ 4.5. 段階 4: テスト ファイルのタグの補完と整形。cplat の整形とタグの補完は、統括が cplat 2cbf0b78 として push した。cjson、openssl、sqlite、lua、zlib、porter、ルートの U28 は push 済み
        - ✅ 4.5.1. U19 testfw の `mockSystemdTest`。タグの補完 (7 件)。testfw 93db160
        - ✅ 4.5.2. U20 cplat の `socketTest.cc` (BL-006)。整形は cplat 4596433c、タグの補完と TearDown の参照 (86 件) は cplat 5fab17be。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.3. U21 cplat の prompt、string_catalog、argparser、hashtable、crypto、compress。整形は cplat f4800fb3、タグの補完は cplat 832cc277。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.4. U22 cplat の runtime、service、sync。整形は cplat 21b63f8b と 9447bca5 (service)、タグの補完は cplat a78ebc99 と 2cbf0b78 (service)。[Q-015](261130-consumable-backlog-items-phase2-discussion.md#q-015-dodefault-だけを渡す-expect_call-の書き換え) の置き換え 4 か所を含む。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.5. U23 cplat の trace、crt、console。整形は cplat 265e97ce、タグの補完は cplat 27464f78 (Q-015 の置き換え 10 か所を含む)。置き換えで `consoleWriteDiagTest.cc` の 2 か所に `.Times(AnyNumber())` が二重に残り、Windows のビルドが失敗したため、cplat 45fda2fe で 1 つにした (ルート 998b2f3d、CI 46958258111 は取り消し、確認は 47019868629)。Windows で consoleTest の 36 件 (consoleWriteDiagTest の 2 件を含む) の成功と、内容のある `.warn` がないことを確認 (2026-12-03)。ほかの Windows 専用のファイルに同じ崩れがないことも確認した。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.6. U24 cplat の bench 系と `compress-cliTest.cc`。整形は cplat 12cd496e、タグの補完は cplat 203b2fda。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.7. U25 cplat の clock。整形は cplat ed6bfcf1、タグの補完は cplat 5152d7e1。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.8. U26 cplat の `etw-viewerTest.cc`。整形は cplat 3f460f7b、タグの補完は cplat 229a6a09。origin/main の一時ワークスペース (cplat 45fda2fe) で、cplat の Linux の `make test` が成功し (2,516 件、2026-12-03)、内容のある `.warn` はない
        - ✅ 4.5.9. U27 cjson、openssl、sqlite、lua、zlib。整形は cjson d1ff31f、openssl 231d488、sqlite 1f4300a、lua ec9b63f、zlib af0981e。タグの補完は cjson 6966d44、openssl 7524793、sqlite 158272f、lua 3bdc85e、zlib f7de5ff。5 つの app のビルドとテストは成功
        - ✅ 4.5.10. U28 service-sample、string-catalog-sample、struct-meta。整形はルート 4e10b663、タグの補完はルート 97d3c03d。service-sample と struct-meta のテストは成功。string-catalog-sample は、origin/main の一時ワークスペースで cplat を作り直した後に `string-catalog-filter-sampleTest` を実行し、成功 (停止の原因は残課題 BL-005)
        - ✅ 4.5.11. 統括の CI 外のチェックで見つかった clang-format の違反 (184 本) の解消 (2026-12-03)。タグの補完の後の行末のタグのコメントの不揃いが主因。origin/main の一時 worktree で整形し、確認のマクロを含まない文の行末のタグを文の直前の行へ移した。API 表は `clang-format off` で表の形を保ち、生成物の `*_overrides.h` と、別の案件の未コミットの変更と重なる 5 本は対象外とした。sqlite b940ac4、lua cd84249、zlib a70413c、cjson 70b908b、openssl 7472a46、cplat 4b966274、porter 5633735、testfw ce1a866、ルート a972b46e と b69a8613 (CI 46933363867。Linux、docs、warnings-summary は成功し、警告の注釈はない。Windows は consoleWriteDiagTest の `.Times()` の重複で失敗し、998b2f3d で修正済み。最新の確認は 47019868629)。確認のタグの行末の規則による折り返しは残課題 BL-004
    - ✅ 4.6. 段階 5: porter のテスト ファイル。タグの補完は kiro-cli 5 本で実施し、指摘 0 件、clang-format 済み、コードの不変を確認。porter 09a26f8 で push
        - ✅ 4.6.1. U31 porter の integration (BL-008、BL-009)。整形は porter c4e657e。`certificateTest.cc` をスイートごとの 6 本と共通の補助 (`certificate_test_support.h`、`.cc`) へ分割し、テストの総数 (33) と名前の一致を `--gtest_list_tests` で確認。タグの補完と合わせて porter f16921c。porter の clean、build、test (Linux) は成功
        - ✅ 4.6.2. U32 porter の libporter (a から o)。整形は porter b1464dc、タグの補完は porter 554eb8d。porter の clean、build、test (Linux) は成功
        - ✅ 4.6.3. U33 porter の libporter (`potr*`)。整形は porter 1afe99c、タグの補完は porter 0685127。porter の clean、build、test (Linux) は成功
        - ✅ 4.6.4. U34 porter の libporter (p から z)。整形は porter f610787、タグの補完は porter 0513ee1。porter の clean、build、test (Linux) は成功
        - ✅ 4.6.5. U35 porter の cmd。整形は porter d010660、タグの補完は porter 09a26f8。porter の clean、build、test (Linux) は成功
    - ✅ 4.7. 段階 6: U36 process-orchestration-sample。6 本、101 件を kiro-cli で補完。指摘 0 件、clang-format の差分なし、origin/main とのコードの一致を確認。ルート 327eda35 で push (CI 46924780334。Linux と warnings-summary は成功。Windows は、この案件の U23 による consoleWriteDiagTest の `.Times()` の重複で失敗し、998b2f3d で修正済み。最新の確認は 47019868629)
    - ✅ 4.8. 統合ごとの CI の確認 (`build-and-test-linux`、`build-and-test-windows`、`warnings-summary`、警告のまとめ)。CI の実行を同時に 1 本までとする統括の指示 (2026-12-03) により、この案件の確認は 47019868629 (ルート f38532b5) にまとめる。47019868629 では、ol9 と ol10 が成功した。Windows は porter の certificateTest の make test が、引用符の対応が取れないという sh の構文エラーで失敗し、porter より後の app は実行されなかった。原因は U18 (makefw 693a6b8) で、署名の照合のために `_test_main ` のレシピに TEST_SRCS、ADD_SRCS、LIBSFILES が 2 回展開され、レシピが 8,536 文字になったことである。Windows のネイティブの make はレシピを MSYS の sh.exe へ -c の引数として渡し、MSYS のランタイム (3.6.10) はこれを約 8,186 文字で切り詰める (Windows 側の実測。make は切り詰めない)。一覧を target-specific の export (MAKEFW_IN_*) で環境変数として渡し、レシピの長さを入力の数に依存させないように直した (makefw 1b03060)。ADD_SRCS が 8,192 文字を超えるテストでも、レシピに一覧が現れず短いことを確かめるテストを加えた (testfw 48a277b。修正前の makefw では失敗することを確認)。Linux では、certificateTest の make test (33 件成功、2 回目は省略)、testfw と makefw の ` make bin-test` が成功した。Windows では、certificateTest の make test が成功し、2 回目は省略されることを確認した (ルート 69b9bcb3)。ただし、新しいテストが Windows で失敗し、ソースの一覧をレシピの 1 行に展開するレシピがほかにもあることが分かった。MSVC のコンパイル (`_msvc_compile.mk`) は失敗し、`.gitignore_stamp` は .gitignore を作らずにスタンプだけを更新していた。makefw のレシピを棚卸しし、MSVC のコンパイル、`.gitignore_stamp`、clean の一覧を、環境変数 (MAKEFW_IN_*) またはレシピ行の分割で渡すように直した (makefw ac815a8)。リンクはオブジェクトの一覧をリスト ファイルで渡しており、レシピに展開するのはライブラリと生成物の一覧だけのため、変えていない。テストを、コンパイル、.gitignore、テストの実行、clean が通ること (Linux では sh へ渡す -c の文字列が 8,000 文字未満であること) を確かめるものに広げた (testfw bb286d3。修正前の makefw では失敗することを確認)。Linux では、新しいテスト、testfw と makefw の `make bin-test`、cjson の clean とテスト、certificateTest の make test が成功した。Windows (ルート 23ff352d) でも、testfw の bin_test が 133 件 OK (省略 3 件は既知の WinError 1314 など)、新しいテストが単独でも成功し、certificateTest の make test が 33 件成功した。certificateTest の .gitignore は、引き込んだ 53 本をすべて含み、内容のある .warn はない。47074586021 (ルート 23ff352d) では、Windows のビルドで string-catalog-sample と struct-meta の生成されるソース (メッセージ表、flex と bison の出力) がコンパイルされず、リンクが失敗した。ac815a8 の target-specific の export は、前提条件のレシピの環境を作る時点で評価され、ソースの一覧 (SRCS_*_DIRTY) が生成の前に固定されたためである。一覧はレシピの展開時に $(file) でリスト ファイルへ書き、シェルが読むように直した (makefw 2b646b9)。生成されるソースと 8,192 文字を超える一覧の双方がコンパイルされ、sh へ渡す -c が 8,000 文字未満であることを、Linux で Windows のルールを動かして確かめるテストを加えた (makefw の bin_test/test_msvc_compile_sources.py。ac815a8 と、その前の makefw では失敗することを確認)。Linux では、makefw の bin_test (65 件 OK、省略 3 件) と Python の selftest が成功した。Windows (ルート ae8425ef。samplecatalog と struct_meta だけを clean) では、string-catalog-sample の make (生成される 2 本もコンパイル)、struct-meta の make、certificateTest の make test (33 件成功)、testfw の test_long_add_srcs_keeps_recipes_short が成功し、4 つの対象に内容のある .warn はない。新しいテストは、記録用のスクリプトのパスを引用せずに sh へ渡していたため、Windows でバックスラッシュが消えて失敗した。/ 区切りにして引用するように直した (makefw ff2ff7d。Windows の写しで同じ変更が成功することを確認済み)。CI 47112585492 (ルート 8dcf52ed) では、ol8、ol9、ol10、docs、verify-gen と Windows のビルドが成功し、生成されるソースの退行は解消した。Windows の testfw の bin_test では 2 件が失敗した。1 件目は test_record_is_not_touched_by_dry_run で、make -n でもレシピは展開されるため、2b646b9 の $(file) が未作成の OBJDIR へ書こうとして make が止まった。-n のときは書かないように直した (makefw fdc9786)。2 件目は test_long_add_srcs_keeps_recipes_short で、ADD_SRCS の一覧を表示するテスト自体のレシピ (@echo) が 8,186 文字を超え、CI の sh で出力が空になった。一覧を sh を通さずに $(info) で表示するように直した (testfw 9cc0c7d)。makefw のテストに、未作成の OBJDIR からの make -n が止まらず副作用を残さないこと、空白を含むワークスペースのパスでも動くことを加えた (2b646b9 の makefw では make -n のテストが失敗することを確認)。Linux では、makefw の bin_test (67 件 OK、省略 3 件) と testfw の test_build_input_signature.py (8 件) が成功した。Windows (ルート f24fd513) でも、testfw の bin_test の一括の実行 (133 件 OK、省略 3 件)、makefw の test_msvc_compile_sources.py (3 件 OK)、porter の make と certificateTest の make test (33 件成功) が成功し、porter と testfw に内容のある .warn はない。CI 47164785105 (ルート f24fd513) では、Windows だけが失敗した。testfw の test_long_add_srcs_keeps_recipes_short で ADD_SRCS が空になった。原因は makefw のパスの正規化 (_path_functions.mk) が使う GNU make の $(abspath) で、PATH_MAX (mingw の make では 260) 以上の長さの語を黙って捨てる。CI の一時ディレクトリでは、空白を符号化して長くなった語が 263 文字になった (統括の調査)。47112585492 の同じテストの失敗も、MSYS の切り詰めではなくこの原因だった。$(abspath) を使わず、make の関数で . と .. を字句的に畳むようにした。ルートは /、// (UNC。サーバー名と共有名を残す)、ドライブとし、ルートより上の .. はルートで止める。結果が空になったら $(error) で止め、_makefw_path_abspath も同じ関数へ寄せた (makefw fadf311)。makefw のテストに、./ を 2,100 個前置して Linux の PATH_MAX (4096) も超える ADD_SRCS が消えないことを加えた (修正前の makefw では件数 0 で失敗することを確認)。testfw のテストには、一覧の件数を比べる確認を加えた (testfw f1550a4)。Linux では、makefw の bin_test (68 件 OK、省略 3 件)、Python の selftest、testfw の test_build_input_signature.py (8 件) が成功した。ws20 の 514 の末端で、正規化後の MAKEFW_HOME、TESTFW_HOME、WORKSPACE_DIR、INCDIR、SYSTEM_INCDIR、LIBSDIR、OUTPUT_DIR、TEST_SRCS、ADD_SRCS が修正の前後で一致した。Windows (z8g4) でも、修正を確かめた。TEMP を CI とほぼ同じ 40 文字にすると、修正前 (fdc9786、9cc0c7d) は CI と同じ IndexError で失敗し、修正後 (fadf311、f1550a4) は後半 (120 件の配置、MSVC のコンパイル、--trace test、clean) も含めて合格した。通常の TEMP での単独実行、makefw の test_path_spaces (9 件 OK、Linux 専用の省略 1 件)、porter の make と certificateTest の make test (33 件成功) も成功し、内容のある .warn はない。TEMP を 85 文字にすると、修正後もこのテストが「No rule to make target」で失敗する。../ を含むパスが 260 文字を超え、mingw の make.exe が見つけられないと考えられる。CI の TEMP では 218 文字で影響しないため、残課題 BL-009 とした。修正を含む CI 47219446999 (ルート 7f2932c0、内容は 90b12dec) は、ol8、ol9、ol10、Windows、docs、warnings-summary、verify-gen、deploy-pages がすべて成功した。warnings-summary の注釈は 0 件で、*-warns の成果物はない。Windows の make quicktest では、testfw の bin_test (133 件 OK、省略 2 件。test_long_add_srcs_keeps_recipes_short を含む) と、gtest の実行ファイル 239 本 (すべて Failed 0。cplat、porter の certificateTest (33 件)、process-orchestration-sample を含む) が実行された (統括の確認)
    - ✅ 4.9. 正本ドキュメントおよびコード コメントへの永続的知見の反映の確認 (最終仕様の「知見の反映計画」)。2026-12-03 に origin/main で、`about-test-phase.md` (`check_test_comments.py` の使い方、make と CI に組み込まないこと)、`coding-guideline.md` (assert の検証の 2 つのコマンド)、`codeblock-caption.md` (引用の中のキャプション)、`build-configurations.md` (入力の署名と実行ファイルのハッシュによる省略の判定) への反映を確認した。第一者の Python に残る `errors=` の 23 か所には、すべて直前に理由のコメントがある
    - ✅ 4.10. 受入条件への適合確認 (全作業の完了確認)。2026-12-03 に origin/main で、条件 1 (origin/main で、タグの指摘は 0 件。別の案件 account-session の 9ae398c8 で加わった cplat の 6 本の 86 件は、同じ案件の cplat ee5d8dec (ルート 59a0e0d7) で解消済み)、条件 7 (`errors=` の 23 か所はすべて理由のコメント付き)、条件 10 (assert の検証の 2 つのコマンドはどちらも 0 件)、条件 3 (cplat、string-catalog-sample を含むすべての対象の Linux のテストが成功) を確認。条件 11 は、4.8 の CI 47219446999 (ルート 7f2932c0) がすべて成功し、警告のまとめも 0 件であることで確認した (2026-12-04)
    - ✅ 4.11. 簡易 ADR の最終確認 (2026-12-03。LADR-001 から LADR-015 と、Q-001 から Q-015 の回答、最終仕様、実施の結果が一致することを確認)
    - ✅ 4.12. 残課題一覧の再構築と整理、および対策元の 7 つの残課題一覧の最終状態の確定 (U40 の後半)。この案件の残課題一覧から、この案件で対策した BL-001 を除き、整理状態を「整理済み」にした。BL-003 は、受入条件 8 により移管の記録として残した。対策元の 10 件 (consumable の BL-006、BL-008、BL-009、docsfw の BL-001、BL-002、cjson の BL-001、makefw の BL-001、porter の BL-014、followup3 の BL-003、followup4 の BL-002) は「対策済み」、makefw の BL-002 は移管済み
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示 (統括が、一括進行の全案件の完了時に一覧で提示する)
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了) (2026-12-04、ユーザーが対話で承認)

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

参照資料と版 (検討の時点は 2026-11-30 の作業ツリー: 親リポジトリ f3728a03、cplat 4fba2fb8、porter 093fb5e、cjson afee5a2、docsfw 953f961、makefw 432f29a、testfw 5778b41。最終仕様の改訂の時点は 2026-12-01 の作業ツリー: 親リポジトリ d9201f97、cplat 8a6caad2、porter 672da04、cjson 02d5fab、docsfw 953f961、makefw 432f29a、testfw 5778b41、doxyfw d42b7d3):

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

### Windows のマージ後の前提の再確認 (2026-12-01)

Windows 側の変更のマージ (親リポジトリ d9201f97) と、cplat と porter の時刻型の移行の後に、最終仕様の前提を現在のソースで確かめました。docsfw、makefw、testfw、doxyfw のサブモジュールは、検討の時点から変わっていません。

Table: 前提のずれと最終仕様への反映

| 項目 | 検討の時点 (2026-11-30) | 現在 (2026-12-01) | 根拠 | 最終仕様への反映 |
| --- | --- | --- | --- | --- |
| 別のセッションの未コミットの変更 (cplat の 2 本、porter の `porter_test_helper.h` と integration の 7 本、process-orchestration-sample の `prod/` の 3 本) | あり | なし (すべてコミット済み) | `git -C app/cplat status --short`、`git -C app/porter status --short`、`git status --short` | 衝突の表を削除。U25、U26 を段階 4 へ、U31 を段階 5 へ移し、porter の make の待ちを削除 |
| タグの指摘の合計 | 121 本、3,817 件 | 121 本、3,826 件 | 全 1,181 本への `text_style_jp.py --mode cpp --dry-run` | 件数の表を更新 |
| U33 (porter の `potr*`) | 814 件、4,106 行 | 820 件、4,089 行 | 同上と clang-format 23.1.1 の差分 | 同上 |
| U34 (porter の p から z) | 299 件 | 302 件 | 同上 | 同上 |
| U23、U28、U31 の clang-format の差分 | 1,102 行、115 行、431 行 | 1,089 行、113 行、419 行 | 同上 | 同上 |
| 117 本の clang-format の差分 | 92 本、11,996 行 | 90 本、11,952 行 | 同上 | 単位の表の合計として反映 |
| `errors=` の指定 | 34 ファイル 78 か所 | 82 か所 (`errors="strict"` を明示する makefw の `emit_utf8_console.py` の 1 か所は、隠蔽ではないため数えない) | `app/general/bin/check_c_doxygen_marker.py` の 381、408、482、502 行目 (Doxygen マーカーの案件で追加) | U15 を 9 か所から 13 か所へ。箇所ごとの既定の分類の表を追加 |
| assert の検証コマンドの位置 | `coding-guideline.md` の 3030 行目付近 | 「検証」は 3038 行目、コマンドは 3041 行目から 3045 行目。結果は 83 件のまま | `app/general/docs/coding-guideline.md` の 3038 行目 | U03 の行番号を更新し、置き換え後のコマンドを明記 |
| U04 の「指摘のないファイル」の例 | `configFileLoadTest.cc` | `configFileLoadTest.cc` は 8 件の指摘がある | `app/porter/test/src/integration/configFileLoadTest/configFileLoadTest.cc` | 例を `tcpServerPreforkTest.cc` (0 件) へ変更 |
| `certificateTest.cc` の共通の補助 | 30 行目から 166 行目 | 31 行目から 169 行目。時刻の設定は `porter_test_init_service_time_settings()` と `porter_test_time_setting_ms()` を使う | `app/porter/test/src/integration/certificateTest/certificateTest.cc` の 31、128 から 130、153 から 163 行目 | U31 の分割の表と、補助の切り出しの手順を追加 |
| `socketTest.cc` | 86 件のテスト、指摘 449 件、Windows の節は 2086 行目から 4349 行目 | 変更なし (ab87e317 で Windows のテストを直した後も同じ) | `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc` | 変更なし (行番号を明記) |
| `check_test_comments.py` の実行時間 | 記載なし | 全 1,181 本は 12 並列で約 2 分 30 秒 (CPU 時間は約 29 分) | 2026-12-01 の計測 | U04 に並列実行 (`--jobs`) を追加 |
| makefw の BL-002 (U17) | この案件で対策 (構成を記録する方式) | makefw の別の案件が、同じ規則を「毎回生成して比べる」方式で作り直す | `framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-lightadr.md` の LADR-001 | U17 を保留し、[Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) を追加。回答 (A、2026-12-01 19:01:33) により U17 を取りやめ、対策を makefw の案件へ移管 |
| U36 (process-orchestration-sample のテスト) | `prod/` の未コミットの変更の解消を待つ | 別の案件 (検討中。2026-12-01 15:25 の時点で質問の回答待ち) が、同じ 3 本の移動と変更を計画している | `app/process-orchestration-sample/docs/prompts/current/261130-process-orchestration-sample-remaining-backlog-design.md` の 453 行目から 455 行目、472 行目 | 着手の条件を「別の案件の完了」へ変更 (段階 6 のまま) |

対策元の過去の残課題一覧の対象の 11 件は、いずれも別の案件で解消されておらず、状態は「未着手」のままです (`261123-porter-remaining-backlog-phase2-backlog.md` は 2026-12-01 に BL-001 だけが完了へ更新されています)。群 1 の 4 ファイルの指摘 (449、5、28、46 件) も変わっていません。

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
| 整合性・依存関係 | 確認済み | [Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) (A: makefw の別の案件との対象の重なりは、BL-002 の対策を makefw の案件へ移管して解消)、[Q-003](261130-consumable-backlog-items-phase2-discussion.md#q-003-変更するテスト-ファイルへの-clang-format-の適用) (A)、[Q-005](261130-consumable-backlog-items-phase2-discussion.md#q-005-mkdocs-の引用の中の-figure-の変換方式) (B)、[Q-009](261130-consumable-backlog-items-phase2-discussion.md#q-009-assert-の検証コマンドの直し方) (B)、[Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) (A)。並行するセッションの未コミットの変更との衝突は、最終仕様の「着手前の確認」と段階 6 の後回しで扱う |
| 実現性・例外 | 確認済み | [Q-004](261130-consumable-backlog-items-phase2-discussion.md#q-004-カタカナ辞書の重複の検出方法) (A)、[Q-007](261130-consumable-backlog-items-phase2-discussion.md#q-007-windows-の引き込みのコピーの作り直しの方式) (A)、[Q-008](261130-consumable-backlog-items-phase2-discussion.md#q-008-テストの実行の省略の判定の直し方) (A) |
| 受入条件・検証 | 確認済み | [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法) (A。makefw の BL-002 の Windows での確認は、Q-013 の A により移管先の案件で行う)、[Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) (C: 任意実行の検査)。検証の方法は最終仕様の「テストのソースを変更した後の検証」と各単位の完了の判定 |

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
| [Q-007](261130-consumable-backlog-items-phase2-discussion.md#q-007-windows-の引き込みのコピーの作り直しの方式) | Windows の引き込みのコピーの作り直しの方式 (makefw の BL-002) | A: 再現の確認後、構成を記録 | 解決済み (A。決定は Q-013 の A で置き換え) | Q-010、Q-013 | [LADR-009](261130-consumable-backlog-items-phase2-lightadr.md#ladr-009-windows-の引き込みのコピーの作り直し) |
| [Q-008](261130-consumable-backlog-items-phase2-discussion.md#q-008-テストの実行の省略の判定の直し方) | テストの実行の省略の判定の直し方 (porter の BL-014) | A: ビルド時の署名を記録 | 解決済み (A) | Q-010 | [LADR-010](261130-consumable-backlog-items-phase2-lightadr.md#ladr-010-テストの実行の省略の判定) |
| [Q-009](261130-consumable-backlog-items-phase2-discussion.md#q-009-assert-の検証コマンドの直し方) | assert の検証コマンドの直し方 (cjson の BL-001) | B: 2 つのコマンド | 解決済み (B) | なし | [LADR-011](261130-consumable-backlog-items-phase2-lightadr.md#ladr-011-assert-の検証コマンド) |
| [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法) | Windows での検証の方法 | A: Windows 側のセッションへ依頼 | 解決済み (A) | Q-006、Q-007、Q-008、Q-013 | [LADR-012](261130-consumable-backlog-items-phase2-lightadr.md#ladr-012-windows-での検証の方法) |
| [Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) | 広げたテスト ファイルへの clang-format の適用 | A: 117 本にも適用し、別のコミット | 解決済み (A) | Q-002、Q-003 | [LADR-005](261130-consumable-backlog-items-phase2-lightadr.md#ladr-005-テスト-ファイルへの-clang-format-の適用) |
| [Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) | テストのタグの不足の再発を防ぐ検査 | A: 検査を加えて CI で実行 | 解決済み (C: 検査を加え、任意実行) | Q-002、Q-004 | [LADR-013](261130-consumable-backlog-items-phase2-lightadr.md#ladr-013-テストのタグの不足を検出する任意実行の検査) |
| [Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) | makefw の BL-002 を対策する案件 | A: makefw の案件へ移し、U17 を取りやめる | 解決済み (A) | Q-007、Q-010 | [LADR-009](261130-consumable-backlog-items-phase2-lightadr.md#ladr-009-windows-の引き込みのコピーの作り直し)、[LADR-003](261130-consumable-backlog-items-phase2-lightadr.md#ladr-003-対策済みの課題の扱い) |
| [Q-014](261130-consumable-backlog-items-phase2-discussion.md#q-014-生成された辞書の-no_space-と-add_space-の両方にある語) | 生成された辞書の no_space と add_space の両方にある語 (U01) | A: 手作業の辞書だけに求める | 解決済み (A) | Q-004 | [LADR-006](261130-consumable-backlog-items-phase2-lightadr.md#ladr-006-カタカナ辞書の重複の削除と検出) |
| [Q-015](261130-consumable-backlog-items-phase2-discussion.md#q-015-dodefault-だけを渡す-expect_call-の書き換え) | DoDefault() だけを渡す EXPECT_CALL の書き換え (段階 4、5) | A: 規範どおり .Times(n) へ書き換える | 解決済み (A) | Q-012 | [LADR-014](261130-consumable-backlog-items-phase2-lightadr.md#ladr-014-dodefault-だけを渡す-expect_call-の書き換え) |

## 対策元の残課題一覧へ反映が必要な事項

当初のユーザーの指示により、対策元の残課題一覧は変更していませんでした。2026-12-01 に、ユーザーから「対策元の backlog への検討中への遷移は記録してもよい」との許可を受け、次の「検討中」への更新と、メタ情報 (最終更新日時、最終更新エージェント、稼働 OS、下流文書) の更新を反映しました。それ以外の更新は、許可の範囲の外のため、次のとおり未反映です。`261125-makefw-backlog-backlog.md` の BL-002 の移管の記録 (状態、経緯、メタ情報の下流文書) は、Q-013 の解決に伴い、主エージェントを経由した指示により 2026-12-01 に反映済みです。

- 7 つの対策元の残課題一覧の先頭のメタ情報の「下流文書」に、この文書と検討用 Markdown のパスを追記します (2026-12-01 に反映済み。makefw の BL-002 は移管の記録に含まれ、`261022-test-assert-comment-followup3-backlog.md` と `261024-test-assert-comment-followup4-backlog.md` は許可の範囲の外のため未反映)。
- 次の 9 件の状態を「未着手」から「検討中」にし、「継続作業での経緯と対処」に、継続案件 `261130-consumable-backlog-items-phase2` で検討を開始したことを記録します: `261125-consumable-backlog-items-backlog.md` の BL-006、BL-008、BL-009、`261125-docsfw-table-caption-backlog-backlog.md` の BL-001、BL-002、`261125-makefw-backlog-backlog.md` の BL-001、BL-002、`261128-cjson-patch-marker-backlog.md` の BL-001、`261123-porter-remaining-backlog-phase2-backlog.md` の BL-014。このうち makefw の BL-002 は、移管の記録により「次フェーズへ転記」へ更新済みのため、「検討中」にはしません。残る 8 件は、2026-12-01 に「検討中」へ更新済みです。
- `261125-consumable-backlog-items-backlog.md` の BL-006 の「現状の事象」の前提 (Linux と共通の部分は記載済み) が現在は成り立たないことを、経緯に記録します。
- `261022-test-assert-comment-followup3-backlog.md` の BL-003 と `261024-test-assert-comment-followup4-backlog.md` の BL-002 は、対策済みであること (makefw 5cc57da、5a72b0c、2026-10-24) を経緯に記録し、状態を「対策済み」にします。

2026-12-02 の最終仕様の承認の後、作業 WBS 4.1 で、上記の 8 件を「対応中」へ、followup3 の BL-003 と followup4 の BL-002 を「対策済み」へ更新し、2 つの残課題一覧のメタ情報に下流文書を追記しました。

## makefw の案件への移管

Q-013 の回答 (A) により、makefw の BL-002 (Windows で inject ファイルやフィルター ファイルを削除した後に古いコピーが使われる問題) の対策を、makefw の案件 [261201 テスト ソース複製の再生成](../../../../../framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md) へ移管しました。決定は [LADR-009](261130-consumable-backlog-items-phase2-lightadr.md#ladr-009-windows-の引き込みのコピーの作り直し) に記載しています。

- この案件が行うこと: 最終仕様から U17 を取り除きます。対策元の残課題一覧の BL-002 と、この案件の残課題一覧の BL-003 に、移管を記録します (2026-12-01 に実施済み)。
- 移管先の案件が行うこと: BL-002 の対策と確認 (inject ファイルとフィルター ファイルの削除の後に、Linux と Windows で複製が置き換わること) を、受入条件と局所テストに加えます。移管先の案件の文書の更新は、移管先の案件の担当が行います。この案件は移管先の文書を変更しません。
- 移管先で確かめる事項: 移管先の案件の検討用 Markdown (2026-12-01 18:52:56 に保存。回答の記録と検証は未了) の Q-001 には、C (その他) と補足「日付とサイズの不一致を判定する。」が記入されています。Q-013 の Context は「ビルドのたびに複製を生成して内容を比べる」方式を前提に、BL-002 の事象が解消すると説明していました。日付とサイズの比較で inject ファイルとフィルター ファイルの削除を検出できるかは、移管先の案件の設計で確かめる必要があります。

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261130-consumable-backlog-items-phase2-design.md` (2026-12-01 に改訂済み。Q-013 の回答 (A) により U17 を取りやめた版)

検討用 Markdown の合意版 (第 1 ゲート): 版 3 (2026-12-01 再確定。版 2 は 2026-11-30 に確定)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-01 19:09:25 JST の版 (2026-12-02 に対話で承認)

更新予定の成果物: 最終仕様の「作業の単位」の各単位の対象

受入条件: 最終仕様の「受入条件」の 1 から 12

## 経緯

案件の進行上の出来事を、発生順に末尾へ追記します。個々の決定の内容は簡易 ADR に記載し、ここには出来事と参照先だけを記載します。

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-30 18:40 | 案件の開始 | 11 件の現状を調査し (対策済み 2 件、一部 1 件、残る 8 件)、全体管理文書、検討用 Markdown (版 1、Q-001 から Q-010)、簡易 ADR ([LADR-001](261130-consumable-backlog-items-phase2-lightadr.md#ladr-001-案件の開始と対象の-11-件) から [LADR-003](261130-consumable-backlog-items-phase2-lightadr.md#ladr-003-対策済みの課題の扱い))、残課題一覧を作成。対策元の残課題一覧の更新は、ユーザーの指示により保留。作業 WBS 1.3 (版 1 の回答の受付) で停止 |
| 2026-11-30 19:55 | 版 1 の回答の記録と検証、版 2 の質問の追加 | Tetsuo Honda の回答 (2026-11-30 19:42:57 JST。Q-001 A、Q-002 A、Q-003 A、Q-004 A、Q-005 B、Q-006 A、Q-007 A、Q-008 A、Q-009 B、Q-010 A) を検討用 Markdown へ記録して検証し、簡易 ADR に [LADR-004](261130-consumable-backlog-items-phase2-lightadr.md#ladr-004-テストのタグの補完範囲) から [LADR-012](261130-consumable-backlog-items-phase2-lightadr.md#ladr-012-windows-での検証の方法) を追加。Q-002 の A (推奨の B と異なる) で対象が 121 本に広がったため、作業 WBS 4 章を見直し、残課題一覧の BL-001 を対策対象へ変更。新しく生じた論点を版 2 の [Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用)、[Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) として追加し、作業 WBS 1.6 で停止 |
| 2026-11-30 20:05 | 版 2 の回答の記録と検証、第 1 ゲートの通過、最終仕様の作成 | Tetsuo Honda の回答 (2026-11-30 19:56:49 JST。Q-011 A、Q-012 C と補足) を記録して検証し、簡易 ADR の LADR-005 を変更、LADR-013 を追加。Q-001 から Q-012 がすべて解決済みで、6 観点がすべて確認済みのため、版 2 を合意版として第 1 ゲートを通過。最終仕様 (`261130-consumable-backlog-items-phase2-design.md`) を作成し、作業 WBS 3.3 (第 2 ゲート: 最終仕様の承認待ち) で停止 |
| 2026-12-01 15:28 | Windows のマージ後の前提の再確認、最終仕様の改訂、版 3 の質問の追加 | Windows 側の変更のマージ (親リポジトリ d9201f97、cplat 8a6caad2、porter 672da04、cjson 02d5fab) と時刻型の移行の後に、最終仕様の前提を現在のソースで確認。結果は「Windows のマージ後の前提の再確認 (2026-12-01)」。最終仕様を改訂 (件数と行番号、衝突の解消による段階の見直し、`errors=` の 4 か所の追加、単位ごとの手順と検証コマンドの詳細化)。makefw の別の案件 (`261201-makefw-test-src-copy-regeneration`) と U17 の対象が重なるため、版 3 の [Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) を追加し、U17 を保留。第 2 ゲートの承認の受付は Q-013 の解決後へ変更。作業 WBS 1.9 で停止 |
| 2026-12-01 19:09 | 版 3 の回答の記録と検証、第 1 ゲートの再確定、最終仕様の改訂 | Tetsuo Honda の回答 (2026-12-01 19:01:33 JST。[Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) A、補足なし) を記録して検証し、簡易 ADR の [LADR-009](261130-consumable-backlog-items-phase2-lightadr.md#ladr-009-windows-の引き込みのコピーの作り直し) と [LADR-003](261130-consumable-backlog-items-phase2-lightadr.md#ladr-003-対策済みの課題の扱い) を変更。makefw の BL-002 の対策を makefw の案件 (`261201-makefw-test-src-copy-regeneration`) へ移管 (「makefw の案件への移管」)。Q-001 から Q-013 がすべて解決済みで、6 観点がすべて確認済みのため、版 3 を合意版として第 1 ゲートを再確定。最終仕様から U17 を取り除き、関連する表、U40、統合の順序、受入条件 8 を整合。この案件の残課題一覧に BL-003 を追加し、対策元の makefw の残課題一覧の BL-002 に移管を記録。作業 WBS 3.5 (第 2 ゲート: 最終仕様の承認待ち) で停止 |
| 2026-12-01 19:35 | 対策元の残課題一覧の「検討中」への更新 | ユーザーの許可を受け、対策元の残課題一覧の対象項目を「検討中」へ更新 (`261125-consumable-backlog-items-backlog.md` の BL-006、BL-008、BL-009、`261125-docsfw-table-caption-backlog-backlog.md` の BL-001、BL-002、`261125-makefw-backlog-backlog.md` の BL-001、`261128-cjson-patch-marker-backlog.md` の BL-001、`261123-porter-remaining-backlog-phase2-backlog.md` の BL-014)。経緯、メタ情報、下流文書を記録。BL-006 の経緯には、前提 (Linux と共通の部分はタグ済み) が成り立たないことも記録。makefw の BL-002 は移管の記録のまま変更せず。followup3 の BL-003 と followup4 の BL-002 の「対策済み」への更新は許可の範囲の外のため、未反映 |
| 2026-12-02 10:00 | 第 2 ゲートの通過と作業の着手 | ユーザーが最終仕様を承認 (2026-12-02、対話。統括の主セッションを経由)。作業 WBS 4 章を単位ごとの小項目へ詳細化。並行する別の案件 (clock-time-types の継続、makefw のテスト ソース複製、process-orchestration-sample の残課題、topdown) との重なりにより、該当する単位 (U03、U18、U22 と U33、U34 の一部、U36) は相手のコミットの後に着手する |
| 2026-12-02 05:37 | 担当の引き継ぎと U01 の実施、Q-014 の追加 | 前の担当 (05:28 頃に停止) から引き継ぎ。docsfw に未コミットの変更はなく、U01 は未着手と判定。`90_local-katakana.json` の重複 2 語を削除し、`test_text_style_jp_dictionaries.py` を追加。生成された `10_microsoft.json` に分類をまたぐ重複が 69 語あり、最終仕様の U01 の手順 2 の前提と異なるため、[Q-014](261130-consumable-backlog-items-phase2-discussion.md#q-014-生成された辞書の-no_space-と-add_space-の両方にある語) を追加し、実辞書への分類をまたぐ検査を保留 |
| 2026-12-02 06:10 | Q-014 の回答の記録と反映 | Tetsuo Honda の対話での回答 (2026-12-02 06:05 JST、統括を経由。A と補足「Microsoft の原本から生成される辞書は修正してはならない」) を検討用 Markdown へ記録して検証し、簡易 ADR の [LADR-006](261130-consumable-backlog-items-phase2-lightadr.md#ladr-006-カタカナ辞書の重複の削除と検出) に反映。U01 の保留部分 (手作業の辞書への分類をまたぐ検査) を実施 |
| 2026-12-02 06:12 | Q-015 の追加と回答の反映 | 段階 4 のタグの補完で、`DoDefault()` だけを渡す `EXPECT_CALL` の指摘がコメントでは解消しないため [Q-015](261130-consumable-backlog-items-phase2-discussion.md#q-015-dodefault-だけを渡す-expect_call-の書き換え) を追加。Tetsuo Honda の対話での回答 (2026-12-02 06:10 JST、統括を経由。A) を記録し、簡易 ADR の [LADR-014](261130-consumable-backlog-items-phase2-lightadr.md#ladr-014-dodefault-だけを渡す-expect_call-の書き換え) を追加、最終仕様の「タグの補完の規則」に例外を追記 |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
