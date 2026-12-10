<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-09 06:26:23 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QX58Mr98Ysb42caFt
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧 `261130-consumable-backlog-items-phase2-backlog.md` (BL-004)、`261203-past-backlog-inventory-backlog.md` (BL-001)。削除されている場合があります。
下流文書: `261205-test-tag-placement-discussion.md` (検討用 Markdown)、`261205-test-tag-placement-lightadr.md` (簡易 ADR)、`261205-test-tag-placement-design.md` (最終仕様)、`261205-test-tag-placement-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261205 確認タグの置き場所の拡張 全体管理

ファイル名: `261205-test-tag-placement-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261205-test-tag-placement-discussion.md`) に、決定事項は簡易 ADR (`261205-test-tag-placement-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261205-test-tag-placement

検討用 Markdown の版: 8

状態: 完了 (第 3 ゲートで成果物を承認。今回対策しなかった項目は残課題一覧に記載)

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前と完了直後にこの文書を更新します。決定事項は簡易 ADR に、見送り事項や範囲外の気付きは残課題一覧 (`261205-test-tag-placement-backlog.md`) に記録します。対策元の残課題一覧 (phase2 の BL-004、general 棚卸しの BL-001) の状態と経緯も、進行に応じて随時更新します。

項目 4 の作業対象は、2026-12-05 の回答 (Q-007 を含む) に合わせて見直しました。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (docsfw のタグの検査、testfw のエビデンスの抽出、折り返された確認の文の件数の概算、`()` の診断の対象外の条件。対策元の BL-004 と BL-001 を「検討中」へ更新し、継続案件の開始を記録)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261205-test-tag-placement-discussion.md#q-001-確認のタグの置き場所の方式) から [Q-006](261205-test-tag-placement-discussion.md#q-006-診断を広げる場合の調査の対象)) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名) (09:13 に回答を記録。全 Q が解決済み)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、WBS の見直し、対策元 backlog への合意方針の反映 (LADR-001 から LADR-005 を記録。項目 4 を回答に合わせて見直し)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (Q-001 から Q-006 がすべて解決済み。Q-002 の補足は選択 A と同じ内容であることを確認)
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の 5 件の決定が各 Q の回答と一致。合意版は検討用 Markdown の版 1)
- ✅ 3. 最終仕様の作成と承認の受付
    - ✅ 3.1. `261205-test-tag-placement-design.md` の作成 (対策元 backlog の状態を「対応中」へ更新)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (改版後の受入条件 AC-01 から AC-15 を検証の手段と対応づけ。簡易 ADR の 5 件の決定と一致)
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート) (2026-12-07 08:25 にユーザーが対話で承認)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. タグの検査の変更 (`framework/docsfw/bin_internal/text_style_jp_frontends.py` の `_find_cpp_test_comment_findings`、`_find_cpp_phase_comment_findings`、`_find_associated_test_comment_end` の置き換え。`EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` のすべてで、直前のコメントの塊、文内、文末と同じ行だけを数える) と、docsfw の単体テスト (`bin_test/test_test_comment_tag_placement.py` の新設、`bin_test/test_test_comment_subprocedures.py` と `bin/text_style_jp.py` の組み込みのテストの書き換え) (16:52 委譲 (kiro opus、4.1、4.2、4.3.1 の列挙)) (17:03 委譲先が完了。検査を直前のコメントの塊、文の中、文の末尾の行へ変更。組み込みテストを書き換え、test_test_comment_tag_placement.py (14 件) を新設。docsfw の bin-test は 11 グループすべて成功)
    - ✅ 4.2. 規則の正本と例の更新 (`framework/docsfw/docs/text_style_jp.md` のタグの置き場所の段落と `test-comment-function-paren` の保証範囲、`framework/testfw/docs/about-test-phase.md` の置き場所の規則と 4 か所の例、`app/general/docs/testing-tutorial.md` の 2 か所の例) (17:06 委譲先が完了。text_style_jp.md、about-test-phase.md (「タグの置き場所」の節と 4 か所の例)、testing-tutorial.md (2 か所の例) を更新。直後の行にタグを置く例は 0 件)
    - ✅ 4.3. 既存のテストの移行 (折り返された確認の文の行末のタグと、`EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` の直後のコメント行のタグ、連鎖の途中の行のタグ (移行 4) を、文の直前の行へ移す一時スクリプトの適用と clang-format。行末のタグに続く 67 か所 (移行 3) は判断の結果に従って移す。リポジトリごとに適用する)
        - ✅ 4.3.1. 移行 3 の 67 か所の列挙と判断 (`agy --dangerously-skip-permissions` の `gemini-4-hydrogen-high` へ判断だけを委譲。委譲の前に select-delegation-agent スキルで残量を確認。統括が全件を確かめ、判断が異なる箇所はユーザーに確認。一覧を「反映と検証の記録」に残す) (17:06 委譲先が列挙中) (17:09 委譲先が 67 か所を列挙 (deleg/ttp-move3.md。最終仕様の件数と一致)。agy の残量を確認 (Gemini の週 87%、5 時間 97%) し、gemini-4-hydrogen-high に判断だけを委譲) (17:12 agy の判断を受け、統括が 67 か所を確認。63 か所で一致 (移す 9、変更しない 54)。M3-56〜59 の 4 か所は統括の判断が異なり (前の文の説明でも次のコードの説明でもない)、適用せずに第 3 ゲートでユーザーに確認する。9 か所の適用は ttp2 の完了後に統括が行う) (18:06 9 か所の適用を委譲 (kiro auto、ttp3)) (18:08 委譲先が 6 か所 (M3-04、05、M3-60〜63) を適用 (コメントを除く差分 0、clang-format の違反 0、test_summary の出力の不一致 0)。M3-01〜03 は適用するとエビデンスの出力が 2 テストで変わるため元に戻した (報告対象)。M3-56〜59 は第 3 ゲートでユーザーに確認) (22:12 手直し: porter-test-diagnostics の受入条件の確認で、移行が .cc だけを対象にしヘッダーのタグを取りこぼしていたと判明。ヘッダー 3 本 (etwSessionIntegrationTestSupport.h、pinnedPromptTestSupport.h、stringCatalogFilterSourceTestSupport.h) を移行 (cplat 20344811。Linux の 2 ディレクトリで results.md の内容と件数が一致)。traceFileRegistryTest.h の 1 文は、確認のタグがなく文言を新しく書く必要があるため未移行 (未移行の文は 56 文)) (06:26 第 3 ゲートでユーザーが承認。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れ)
        - ✅ 4.3.2. ルートのリポジトリの app (案件 261205-porter-test-diagnostics の改名のコミットの後) (17:09 移行 1、2、4 の適用と 4.4 を委譲 (kiro opus、ttp2)。移行 3 の 67 か所は除外) (17:20 委譲先が完了。58 ファイル、981 文を移行 (移行 1 が 543、移行 2 が 438。行末へ戻した文 14)。struct-meta の patchTest.cc:90 の 1 文は、移すとエビデンスの出力が変わるため未適用 (最終仕様の手順 6 により報告対象))
        - ✅ 4.3.3. porter (同上) (17:23 委譲先が完了。83 ファイル、3,113 文を移行 (移行 1 が 925、移行 2 が 2,188。行末へ戻した文 217)。文の中にタグを持つ 6 文は、移すとエビデンスの出力が変わるため未適用 (報告対象))
        - ✅ 4.3.4. cplat (案件 261204-managed-system と、案件 261205-porter-test-diagnostics の cplat の改名のコミットの後) (17:27 委譲先が実施中 (4.3.5 を先に完了)) (17:37 委譲先が完了。224 ファイル、10,443 文を移行 (移行 1 が 6,392、移行 2 が 4,039、移行 4 が 12。行末へ戻した文 499)。文の中にタグまたはサブ手順参照を持つ 47 文は、移すとエビデンスの出力が変わるため未適用 (報告対象)。移行 4 は最終仕様の 5 文に加え、着手時の列挙で増えた processTest.cc の同じ形の 7 文を移した)
        - ✅ 4.3.5. cjson、lua、sqlite、zlib、openssl、testfw (17:27 委譲先が完了。17 ファイル、217 文を移行 (移行 1 が 137、移行 2 が 80。行末へ戻した文 5)。exportCheckTest.cc:19 の 1 文は、移すとエビデンスの出力が変わるため未適用 (行末のタグで検査は合格。報告対象))
    - ✅ 4.4. 機械的な確認 (コメントを除く差分が空、clang-format、`text_style_jp.py --mode cpp --dry-run`、`test_summary.py` の出力の前後の一致) を、変更した全ファイルに実施 (17:37 委譲先が機械的な確認を実施中) (18:06 委譲先が完了。変更した 382 ファイルで、コメントを除く差分 0、clang-format の違反 0、test_summary の出力の不一致 0 (241 ディレクトリ、Linux と Windows の 7,813 組)。新しい検査の指摘は 1,255 本で 52 件 (未適用の 55 文とその隣の文。一覧は scratchpad の ttp2-unmigrated.md)。移行 3 の 9 か所の適用の後に再確認する) (18:08 移行 3 の適用の後も、変更したファイルでコメントを除く差分 0、clang-format の違反 0、test_summary の出力の不一致 0。新しい検査の指摘 52 件は未適用の文によるもの (第 3 ゲートで報告))
    - ✅ 4.5. Linux の局所テスト (docsfw の単体テスト、app ごとの `make test`。cplat は実施の前に所要時間を報告) と `.warn` の確認、CI (Linux と Windows) の確認 (18:09 コミット (docsfw 6466701、testfw 4a6f65a、cplat d5aa2b03、porter 56b843b、cjson、lua、openssl、sqlite、zlib、ルート e7972254) し、CI を起動。docsfw の単体テストは 4.1 で成功。app のテストは、エビデンスの出力の一致 (4.4) と CI の Linux と Windows で確認) (23:02 CI 47787163133 (ルート e7972254) が全ジョブ成功 (Linux の ol8、ol9、ol10、Windows、docs)。警告のアーティファクトなし、注釈 0 件。ヘッダーの手直し (cplat 20344811) は次の CI で確認する)
    - ✅ 4.6. 受入条件への適合確認 (23:59 AC-05 合格 (docsfw の bin_test 162 件、text_style_jp --test)。AC-06 は .cc の 52 件 (既知の未移行)。全件の走査でヘッダーの取りこぼしをさらに 3 本 (fileTestCommon.h、mmapTestCommon.h、porter_handle_test.h、6 件) 見つけ、移行した (results.md の一致を確認)) (00:05 委譲先の確認 (scratchpad/deleg/ttp8-result.md): AC-13、AC-14、AC-15、AC-17 は合格。AC-10 は、直後のコメント行に頼る 48 文 (すべて既知の未移行) と、移行 1 の取りこぼし 68 文 (porterSendRecvTest 22、process-orchestration-sample の 4 ファイル 44、sqlite 2) が残る。68 文の移行を委譲 (kiro auto、ttp9)) (00:13 68 文の移行を完了 (コメントを除く差分 0、clang-format の違反 0、test_summary の出力の不一致 0、make test 成功、再計数 0 文)。合格: AC-01 から AC-05、AC-07 から AC-09、AC-11 から AC-15、AC-17。未達: AC-06 と AC-10 (既知の未移行の文。.cc の 52 件の指摘、直後のコメント行に頼る 48 文、traceFileRegistryTest.h の 1 文)、AC-16 (M3-56 から M3-59 は Q-012 の回答待ち)。第 3 ゲートで提示する。手直しの CI は次の CI で確認する) (05:29 GitHub Actions の障害中の代わりに、c-mod-win が Windows でルート 5445de4a の手直しの対象 (cplat fileTest、mmapTest、porter potrServiceCloseTest、porterSendRecvTest、sqlite sqliteIntegrationTest) の make と make test を実行し、すべて合格、警告 0。CI 47869662717 の結果で閉じる) (06:03 ユーザーの指示 (同じ形のまとまりを説明するコメント行も、この作業内で直す) により、候補 196 件 (機械的な抽出) の判断と移動、エビデンスの出力の確認を ttp10 (kiro opus) へ委譲) (07:44 同じ形の候補 196 か所のうち 2 か所を移した (packetTest、porterSendRecvTcpMultipathTest。make test 合格、エビデンスは順序の違いだけ)。35 か所は移すと ON_CALL の [状態] がなくなるため、Q-013 の回答待ち) (07:54 Q-013 の回答 (A) により、35 か所と移し先の未確定の箇所の移動を ttp11 (kiro opus) へ委譲) (10:01 ttp11 の結果を確認した (scratchpad の ttp11-result.md)。39 か所を移した (取り残される ON_CALL の 36 か所には機械的な [状態] を新しく書いた。Q-013)。エビデンスの確認の回数と項目数は不変、clang-format の違反 0、check_test_comments の指摘は 4 件のまま、porter の 7 ディレクトリの make test 182 件合格、.warn なし。これで AC-16 は合格。M3-56 から M3-59 と同じ形の行末のタグを持つ文の直前に置いた C105 は、M3-56/57 にそろえて行末のタグを残した。未達は AC-06 と AC-10 (既知の未移行、BL-001) で、第 3 ゲートで提示する。CI はこのコミットの後に確認) (06:26 第 3 ゲートでユーザーが承認。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れ)
    - ✅ 4.7. 簡易 ADR の最終確認 (00:14 LADR-001 から 008 の決定と実施を照合。移していない文を LADR-003 の経緯に、M3-56 から M3-59 を LADR-008 の経緯に記録)
    - ✅ 4.8. 残課題一覧の再構築と整理、対策元 backlog の最終状態の確定 (00:17 残課題一覧を新設し整理済みにした (BL-001 移していない文、BL-002 折り返しを検査が指摘しない、BL-003 check_test_comments.py がヘッダーを検査しない。文章は agy、統括が事実とパスを確認)。対策元の BL-004 (phase2) と BL-001 (general の inventory) を対応済みにした)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示 (全案件の完了時に一覧で提示する (一括進行の第 3 ゲート)。Q-012 の回答もあわせて受ける) (全案件の完了時に一覧で提示する (一括進行の第 3 ゲート)。Q-012 の回答もあわせて受ける。01:41 受入条件の確認での手直し (ヘッダーのタグと移行 1 の 68 文) の CI を、ルートの最新で起動) (10:01 第 3 ゲートの一括提示を待つ) (16:20 CI 47959235885 (3a53557c) は Linux 3 種と Windows を含め全ジョブ成功、*-warns と注釈なし) (06:26 一括提示を実施)
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (06:26 ユーザーが対話で「承認」と回答)

## 対象と参照資料

対象成果物 (見込み): `framework/docsfw/bin_internal/text_style_jp_frontends.py` と docsfw の単体テスト、`framework/docsfw/docs/text_style_jp.md`、`framework/testfw/docs/about-test-phase.md`、Git 管理下の第一者のテストの `.cc` (ルートの app、cplat、porter、cjson、lua、sqlite、zlib、openssl、testfw)。

今回の対象範囲: phase2 の BL-004 (確認のタグの置き場所と折り返し) と、general 棚卸しの BL-001 (関数名の `()` の診断の保証範囲)。どちらも `text_style_jp_frontends.py` の C++ のテスト コメントの診断に関わるため、1 案件にまとめます。エビデンスの抽出 (`framework/testfw/bin_internal/test_summary.py`) は、タグの位置に依存しないため、変更の対象外の見込みです。

書き込み可能な検討文書: この文書、検討用 Markdown (`261205-test-tag-placement-discussion.md`)、簡易 ADR (`261205-test-tag-placement-lightadr.md`)

参照資料と版: ルート 6284ce14、docsfw 336659e、testfw 7d70776、cplat 797d22a3、porter 93bb7ca (2026-12-05 の作業ツリー)。規則の正本は `framework/docsfw/docs/text_style_jp.md` (462 行目付近) と `framework/testfw/docs/about-test-phase.md`。

自走の前提:

- 特別な実機、管理者権限、別のユーザーは不要です。道具の変更、単体テスト、機械的な確認、Linux の局所テストは、この WSL で完結します。
- Windows の確認は、CI の Windows のジョブで行います (コードのトークンを変えない変更のため)。Windows 側のセッションでの局所テストを加えるかは、[Q-004](261205-test-tag-placement-discussion.md#q-004-一括の変更の検証の範囲) で決めます。
- 実装の着手は、いまのイテレーション (案件 `261205-makefw-windows-long-path` と `261205-blank-line-migration`) の完了後です。

並行する案件との書き込み先の関係:

- cplat のテスト (`app/cplat/test`) は、案件 `261204-managed-system` (Windows 側のセッション) と重なる可能性があります。cplat への一括の適用は、相手のコミットの後に行います。
- `framework/testfw/bin_test` と `framework/makefw` は変更しない見込みで、案件 `261205-makefw-windows-long-path` とは重なりません。testfw の `test/` 配下のテスト ソースは、既存の折り返しの解消で変更します。
- 同時に作成した案件 `261205-test-hang-and-bin-test-skip` は、`app/string-catalog-sample/test` の 1 ファイルを変更します。このファイルは、この案件の一括の適用の対象でもあるため、相手の変更の後に適用します。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | テストを読む開発者とレビュー担当。置き場所の方式は [Q-001](261205-test-tag-placement-discussion.md#q-001-確認のタグの置き場所の方式) の A (直前のコメント行を認める)、`()` の診断の完了条件は [Q-005](261205-test-tag-placement-discussion.md#q-005-関数名の括弧の診断の完了条件) の A (現在の範囲) |
| 範囲・境界 | 確認済み | 既存の文は [Q-003](261205-test-tag-placement-discussion.md#q-003-既存の折り返しを戻す範囲) の A (全第一者のテストを一括)。診断は広げないため [Q-006](261205-test-tag-placement-discussion.md#q-006-診断を広げる場合の調査の対象) は使わない。`EXPECT_CALL` と `ON_CALL` も直後のコメント行を認めず、移行の対象に含める ([Q-007](261205-test-tag-placement-discussion.md#q-007-直後のコメント行を認めない規則の適用範囲) の B) |
| 入力・根拠 | 確認済み | 検査の実装、規則の正本、エビデンスの抽出の実装を 2026-12-05 に確認 (検討用 Markdown の各 Context)。件数は同日に検査と同じ関数で数え直し、簡易 ADR の「得られた事実」に記録 |
| 整合性・依存関係 | 確認済み | 直前の行と直後の行の併用による見逃しは [Q-002](261205-test-tag-placement-discussion.md#q-002-文の直後のコメント行に置く形式の扱い) の A と [Q-007](261205-test-tag-placement-discussion.md#q-007-直後のコメント行を認めない規則の適用範囲) の B (すべての対象のマクロで直後のコメント行を数えない) で解消。規範の変更と既存の一括の移行は [Q-003](261205-test-tag-placement-discussion.md#q-003-既存の折り返しを戻す範囲) の A。並行する案件とのコミットの順序は最終仕様に記載 |
| 実現性・例外 | 確認済み | エビデンスの抽出はタグの位置に依存せず、変更不要。発行 (Pandoc と MkDocs) の経路には影響しない。どのマクロも直後のコメント行を取り込まないため、1 つのコメント行を 2 つの文で共有する形は生じない。行末と次の行に 2 つのタグを置く `EXPECT_CALL` の形 (1,914 文) は、2 つとも直前の行へ移す (最終仕様に記載) |
| 受入条件・検証 | 確認済み | [Q-004](261205-test-tag-placement-discussion.md#q-004-一括の変更の検証の範囲) の A (機械的な確認を全ファイル、Linux の局所テスト、Windows は CI) |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261205-test-tag-placement-discussion.md#q-001-確認のタグの置き場所の方式) | 確認のタグの置き場所の方式 | 解決済み | Q-002、Q-003 の前提 | LADR-001 |
| [Q-002](261205-test-tag-placement-discussion.md#q-002-文の直後のコメント行に置く形式の扱い) | 文の直後のコメント行に置く形式の扱い | 解決済み | Q-001 が案 A の場合だけ有効 | LADR-002 |
| [Q-003](261205-test-tag-placement-discussion.md#q-003-既存の折り返しを戻す範囲) | 既存の折り返しを戻す範囲 | 解決済み | Q-001 が案 A または案 B の場合に有効 | LADR-003 |
| [Q-004](261205-test-tag-placement-discussion.md#q-004-一括の変更の検証の範囲) | 一括の変更の検証の範囲 | 解決済み | Q-003 | LADR-004 |
| [Q-005](261205-test-tag-placement-discussion.md#q-005-関数名の括弧の診断の完了条件) | 関数名の括弧の診断の完了条件 | 解決済み | Q-006 の前提 | LADR-005 |
| [Q-006](261205-test-tag-placement-discussion.md#q-006-診断を広げる場合の調査の対象) | 診断を広げる場合の調査の対象 | 解決済み | Q-005 が案 B の場合だけ有効 | LADR-005 |
| [Q-007](261205-test-tag-placement-discussion.md#q-007-直後のコメント行を認めない規則の適用範囲) | 直後のコメント行を認めない規則の適用範囲 | 解決済み | Q-002 の補足の解釈 | LADR-001、LADR-002、LADR-003 |
| [Q-008](261205-test-tag-placement-discussion.md#q-008-1-つの文に複数のタグを付ける場合の置き場所) | 1 つの文に複数のタグを付ける場合の置き場所 | 解決済み | Q-002、Q-007 | LADR-006 |
| [Q-009](261205-test-tag-placement-discussion.md#q-009-行末に収まるタグの置き場所の定め方) | 行末に収まるタグの置き場所の定め方 | 解決済み | Q-001、Q-008 | LADR-007 |
| [Q-010](261205-test-tag-placement-discussion.md#q-010-行末にタグを持つ文の直後に続くタグ付きのコメント行の扱い) | 行末にタグを持つ文の直後に続くタグ付きのコメント行の扱い | 解決済み | Q-002、Q-007、Q-008 | LADR-008 |
| [Q-011](261205-test-tag-placement-discussion.md#q-011-連鎖の途中の行に置いたタグの扱い) | 連鎖の途中の行に置いたタグの扱い | 解決済み | Q-002、Q-008 | LADR-006 |
| [Q-012](261205-test-tag-placement-discussion.md#q-012-前の文の説明でも次のコードの説明でもないコメント行の置き場所) | 前の文の説明でも次のコードの説明でもないコメント行の置き場所 (M3-56 から M3-59) | 解決済み | Q-010 | LADR-008 |
| [Q-013](261205-test-tag-placement-discussion.md#q-013-まとまりを説明するコメント行を移すと状態のタグがなくなる-on_call-の扱い) | まとまりを説明するコメント行を移すと状態のタグがなくなる ON_CALL の扱い (35 か所) | 解決済み | Q-010、Q-012 | LADR-008 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261205-test-tag-placement-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (2026-12-05 12:41 に版 1 で残懸念なしを確認。Q-007 の追加と回答の後、2026-12-05 16:42 に版 2 で残懸念なしを再確認)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認 (2026-12-06 12:30 に Q-009 から Q-011 の回答を反映して改版した版を承認待ち)

更新予定の成果物: docsfw の `bin_internal/text_style_jp_frontends.py`、`bin/text_style_jp.py` (組み込みのテスト)、`bin_test/test_test_comment_tag_placement.py` (新設)、`bin_test/test_test_comment_subprocedures.py`、`docs/text_style_jp.md`。testfw の `docs/about-test-phase.md` と `test/` の 4 本。ルートの `app/general/docs/testing-tutorial.md` と、app のテストの `.cc` 55 本。cplat 208 本、porter 74 本、cjson 5 本、lua 2 本、sqlite 2 本、zlib 3 本、openssl 1 本 (合わせて 354 本。件数は 2026-12-05 の走査。着手の時点で数え直す)。一覧は最終仕様の「書き込み先のファイル」

受入条件: 最終仕様の AC-01 から AC-17。検査の単体テスト (AC-01 から AC-05。`EXPECT_CALL` と `ON_CALL` の直後のコメント行の指摘と、Cleanup の `EXPECT_CALL` の扱いを含む)、全件の検査の 0 件 (AC-06)、移行の機械的な確認 (AC-07 から AC-10)、Linux の局所テスト (AC-11)、CI (AC-12)、正本と例と実装の照合 (AC-13 から AC-15)、行末のタグに続く 67 か所の判断と適用 (AC-16)、連鎖の途中の行のタグの移行 (AC-17)。Windows 側のセッションへの依頼はなし

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-05 08:30 | 案件の開始 | 次のイテレーションに向けて、統括の指示で全体管理文書と検討用 Markdown を先行して作成。対策元は phase2 の BL-004 と general 棚卸しの BL-001。実装の着手は、いまのイテレーションの完了後 |
| 2026-12-05 09:13 | ユーザーの回答の記録 | 全問とも推奨案。Q-006 は Q-005 が A のため使わない。一括の変更は案件 261205-porter-test-diagnostics の改名とコミットの順序を調整する。全 Q を解決済みとして記録 |
| 2026-12-05 12:40 | 簡易 ADR の作成と作業 WBS の見直し | `261205-test-tag-placement-lightadr.md` に LADR-001 から LADR-005 を記録。件数を検査と同じ関数で数え直した (直後のコメント行だけにタグがある確認の文は 2,592 文)。項目 4 を回答に合わせて見直し |
| 2026-12-05 12:41 | 第 1 ゲートの通過 | 全 Q が解決済みで、未解決の懸念がないことを確認。合意版は検討用 Markdown の版 1。最終仕様の作成に着手 |
| 2026-12-05 12:42 | 最終仕様の作成 | `261205-test-tag-placement-design.md` を作成。対策元の残課題一覧 (phase2 の BL-004、general 棚卸しの BL-001) を「対応中」へ更新。並行する案件とのコミットの順序は統括の定めた既定に従って記載。第 2 ゲートの承認待ち |
| 2026-12-05 15:53 | Q-007 の追加 | 統括の依頼で、Q-002 の補足の適用範囲を確かめる [Q-007](261205-test-tag-placement-discussion.md#q-007-直後のコメント行を認めない規則の適用範囲) を検討用 Markdown へ追記 (版 2)。最終仕様は A の解釈で作成済みのままとし、回答しだいで改める |
| 2026-12-05 16:33 | Q-007 の回答の記録 | Q-007 B (`EXPECT_CALL` と `ON_CALL` も直後のコメント行を認めない)。推奨と異なるため、最終仕様と簡易 ADR を改版する |
| 2026-12-05 16:42 | 最終仕様の改版 | Q-007 の回答 B を簡易 ADR (LADR-001、LADR-002、LADR-003) と最終仕様へ反映。検査と移行の対象に `EXPECT_CALL` (3,691 文) と `ON_CALL` (447 文) を加え、対象のファイルは 354 本、受入条件は AC-01 から AC-15。合意版は検討用 Markdown の版 2。項目 4 を見直し。改版後の最終仕様の承認待ち |
| 2026-12-05 16:52 | 追加の Q | Q-007 の回答 B の反映で、いまの正本の例の形 (行末のタグに続く桁をそろえた継続行) が認められなくなり、複数のタグの置き場所を確かめる必要があると分かったため、Q-008 を追加し、検討用 Markdown を版 3 にした (ユーザーが追加を許可) |
| 2026-12-05 17:05 | 追加の Q の回答の記録 | Q-008 A (すべて直前の行)。最終仕様の案のとおりで、簡易 ADR へ記録する (LADR-006 を新設。最終仕様は、継続行の形の廃止の注記を補った) |
| 2026-12-05 23:28 | 追加の Q (最終仕様の監査) | 統括の依頼で、最終仕様の案に残る、回答で決まっていない判断を監査。行末に収まるタグの置き場所の定め方、行末にタグを持つ文の直後に続くタグ付きのコメント行 (67 か所) の扱い、連鎖の途中の行のタグ (5 文) の扱いを、Q-009 から Q-011 として検討用 Markdown へ追記 (版 4)。最終仕様の該当箇所に未決定の注記を置いた。回答を最終仕様に反映してから承認を依頼する |
| 2026-12-06 11:30 | 追加の Q の回答の記録 | 追加の Q 3 件の回答を記録した。簡易 ADR と最終仕様へ反映する |
| 2026-12-06 12:30 | 決定事項の記録と最終仕様の改版 (承認の前)、WBS の見直し | Q-009 A を LADR-007、Q-010 B を LADR-008 として追加し、Q-011 B を LADR-006 へ反映。最終仕様の未決定の注記を除き、移行 3 (67 か所を判断して移す。判断は agy の `gemini-4-hydrogen-high` に委譲し、統括が確かめる) と移行 4 (連鎖の途中の行のタグの 5 文) を加え、受入条件に AC-16 と AC-17 を追加。作業 WBS に 4.3.1 (移行 3 の判断) を加え、以降の番号を繰り下げた。回答や規範から一意に導けない判断が残っていないことを点検し、追加の Q はなし。最終仕様の承認待ち (承認の依頼は統括が行う) |
| 2026-12-07 08:25 | 最終仕様の承認 (第 2 ゲート) | ユーザーが対話で、承認待ちの案件をすべて承認した (「承認待ちの案件をすべて承認します。Windows, wsl で分担して順次進めてください」)。統括 (WSL 側の c-mod-wsl) が作業順を立て、委譲先と Windows 側のセッション (c-mod-win) と連携して進める |
| 2026-12-08 00:00 | 確認項目の追加 (移行 3) | 統括の判断が agy と異なった M3-56 から M3-59 の扱いを、[Q-012](261205-test-tag-placement-discussion.md#q-012-前の文の説明でも次のコードの説明でもないコメント行の置き場所) として追加。検討用 Markdown の版を 5 に更新。回答は第 3 ゲートの提示とあわせて受ける |
| 2026-12-08 05:58 | 回答の反映 (Q-012) | [Q-012](261205-test-tag-placement-discussion.md#q-012-前の文の説明でも次のコードの説明でもないコメント行の置き場所) の回答 (A) を LADR-008 に反映し、M3-56 から M3-59 のコメント行を、説明の対象のまとまりの先頭の直前へ移した (porter の `potrConnectThreadTest.cc`、`potrFlowControlBufferTest.cc`)。検討用 Markdown の版を 6 に更新 |
| 2026-12-08 07:50 | 確認項目の追加 (同じ形のコメント) | ユーザーの指示 (同じ形のコメントもこの作業内で直す) により、候補 196 か所を判断し (委譲先 kiro-cli の claude-opus-5.5)、2 か所を移した。移すと `ON_CALL` の `[状態]` がなくなる 35 か所の扱いを、[Q-013](261205-test-tag-placement-discussion.md#q-013-まとまりを説明するコメント行を移すと状態のタグがなくなる-on_call-の扱い) として追加。検討用 Markdown の版を 7 に更新 |
| 2026-12-09 06:26 | 第 3 ゲートの通過 | 全案件の一括提示に対し、ユーザーが対話で「承認」と回答した。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れた |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
