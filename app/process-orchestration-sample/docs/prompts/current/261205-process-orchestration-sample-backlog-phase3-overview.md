<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-09 06:26:23 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QX58Mr98Ysb42caFt
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧 `261130-process-orchestration-sample-remaining-backlog-backlog.md` (BL-003、BL-005、BL-007、BL-008、BL-009、BL-010)。削除されている場合があります。
下流文書: `261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)、`261205-process-orchestration-sample-backlog-phase3-design.md` (最終仕様)、`261205-process-orchestration-sample-backlog-phase3-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 全体管理

ファイル名: `261205-process-orchestration-sample-backlog-phase3-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261205-process-orchestration-sample-backlog-phase3-discussion.md`) に、決定事項は簡易 ADR (`261205-process-orchestration-sample-backlog-phase3-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261205-process-orchestration-sample-backlog-phase3

検討用 Markdown の版: 12

状態: 完了 (第 3 ゲートで成果物を承認。今回対策しなかった項目は残課題一覧に記載)

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前と完了直後にこの文書を更新します。決定事項は簡易 ADR に、見送り事項や範囲外の気付きは残課題一覧 (`261205-process-orchestration-sample-backlog-phase3-backlog.md`) に記録します。対策元の残課題一覧 (`261130-process-orchestration-sample-remaining-backlog-backlog.md`) の状態と経緯も、進行に応じて随時更新します。

作業 WBS は、Q-028 の回答 (最終仕様を修正の段階と移設の段階に分ける) に基づいて 2026-12-05 に見直し、Q-029 の回答 (メモリの確保の関数の置き換えを修正の段階の中で行う) と Q-032 の回答 (成果物の承認を移設の段階の完了時に 1 回で受ける) に基づいて 2026-12-06 に見直しました。項目 3 と 4 が修正の段階、項目 5 と 6 が移設の段階、項目 7 が案件全体の成果物の承認です。パスは、断りがない限り `app/process-orchestration-sample/` からの相対パスです。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対策元の BL-003、BL-007、BL-008、BL-009、BL-010 の読解と、現行のコードでの行と事実の確認。対策元の状態の「検討中」への更新と継続案件の開始の記録は、統括が行う)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針) から [Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い)) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (2026-12-05 09:23 から 09:38 に保存された Q-001 から Q-021 の回答を記録済み) (2026-12-05 16:33 に追加の Q の回答を記録。全 Q が解決済み)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261205-process-orchestration-sample-backlog-phase3-lightadr.md`) への決定事項の反映、WBS の見直し、対策元の残課題一覧への合意方針の反映 (簡易 ADR は LADR-001 から LADR-009。公開関数の不足は残課題一覧の BL-001 から BL-003 に記録)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (Q-001 から Q-028 がすべて解決済み。修正の段階に未解決の事項なし。移設の段階に残る確認は「観点別の確認」に記載)
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の LADR-001 から LADR-009 と、各 Q の回答の一致を確認)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付 (修正の段階)
    - ✅ 3.1. `261205-process-orchestration-sample-backlog-phase3-design.md` の作成 (修正の段階。対策元の BL-003、BL-007、BL-008、BL-009、BL-010 の状態を「対応中」へ更新)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (受入条件は AC-01 から AC-19。簡易 ADR の LADR-001 から LADR-005 と一致)
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート。修正の段階) (2026-12-07 08:25 にユーザーが対話で承認)
- ✅ 4. 承認された最終仕様に従った作業の実施 (修正の段階)
    - ✅ 4.1. テストのリンクの構成の変更 (F1、BL-007。`test/makepart.mk` と、各テストの `makepart.mk`。`ipcUnitTest` と `orchestrationE2ETest` には `makepart.mk` を新設)。ほかの項目のテストの追加より先に行う (18:34 委譲 (kiro opus、pos1。4.1 と 4.5)。テスト ディレクトリは porter-test-diagnostics の改名・分割の後の名前で読み替える) (18:38 委譲先が完了。test/makepart.mk から実ライブラリを外し、8 ディレクトリの makepart.mk の先頭へ追加。ipcTransportPipeTest の filter-out を削除し、実ライブラリは Linux だけ。Linux の test の make と make test が合格 (Windows は 4.10))
    - ✅ 4.2. testfw の mock の追加 (F2 の前提。`framework/testfw/include/mock_windows.h` と対応する実装へ、`ConnectNamedPipe` と `PostQueuedCompletionStatus` を追加)。testfw へ書き込むほかの案件のコミットの後に行う (18:49 4.1 と 4.5 をコミット (ルート d1ab45e1)。4.2〜4.4 と AC-11 の Windows のテストを c-mod-win に依頼 (THS と SDM の確認の後)) (c-mod-win が完了 (testfw c1e7575)。ConnectNamedPipe と PostQueuedCompletionStatus の mock。WEAK_ATR なし)
    - ✅ 4.3. 名前付きパイプの受け付けの再開の回復 (F2、BL-003。`prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c`、`test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/`) (c-mod-win が完了 (ルート 8d023e78)。accept_stalled と reactor_wait での再開、PostQueuedCompletionStatus の戻り値の検査。ipcTransportPipeTest 11 件から 14 件 (AC-04、05、06)、Windows で合格)
    - ✅ 4.4. 接続相手を確認できない場合の結果コードと案内 (F3、BL-008。`prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c`、`test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/`、`prod/include/process_orchestration/ipc.h` の Doxygen コメント、`docs/functional-spec/ipc.md` の「前提と制約」、`docs/verification-guide.md`) (c-mod-win が完了 (ルート 8d023e78)。WSAIoctl の失敗を CPLAT_ERR_UNSUPPORTED に。ipc.h の Doxygen、機能仕様、verification-guide.md を更新。ipcTransportUnixWindowsTest 9 件から 11 件 (AC-07)、Windows で合格)
    - ✅ 4.5. 版の不一致の応答の後の閉じ方の変更 (F4、BL-010。`prod/include_internal/process_orchestration/ipc_transport.h`、`prod/libsrc/process_orchestration/ipc/ipc_server.c`、3 つのトランスポートのソース、`test/src/libprocess_orchestrationTest/ipcUnitTest/` と `ipcServerTest/`)。`ipcUnitTest.cc` は、porter-test-diagnostics のコミットの後に編集する (18:48 委譲先が完了。トランスポートの操作に conn_shutdown_send を追加 (Linux と Windows の Unix ドメイン ソケットは shutdown、名前付きパイプは何もせず成功)、ipc_server.c で版の不一致の応答の後に送信側を閉じて読み捨てに入る。ipcServerTest に 2 件追加。Linux で合格。未了: AC-11 の Windows のテスト。旧 ipcUnitTest は integration/ipcIntegrationTest に改名・分割済みで、Linux の版の不一致のテストは ipcIntegrationLinuxRawTest.cc にあるため、統括の判断で、OS ごとに分ける命名の規則に従い同じディレクトリの ipcIntegrationWindowsRawTest.cc に置く。Windows の作成と試験は c-mod-win に依頼する (4.10 と合わせる)) (c-mod-win が AC-11 の ipcIntegrationWindowsRawTest.cc (AF_UNIX と名前付きパイプの 2 件) を追加し、Windows の ipcIntegrationTest 27 件が合格。app の test 全体が Windows で合格 (失敗 0、警告 0))
    - ✅ 4.6. メモリの確保の関数の `cplat_*` への置き換え (F6、Q-029 の回答。IPC の 6 つのソースの 72 行と、確保の失敗を注入する 6 つのテストのディレクトリの注入先と `makepart.mk`)。不具合の修正 (4.3 から 4.5) の後、条件網羅の充足の前に行う (19:27 委譲 (kiro opus、pos2。4.6 と 4.7)) (19:29 委譲先が停止 (ファイルは未変更)。mock_cplat の確保の関数に呼び出し元の情報がなく、Linux では cplat の内部の確保も mock を通るため、既存の注入の値と確認の内容のままでは移せない。注入先の選び方が最終仕様から決まらないため、自走の指示により問い合わせずに残課題 BL-011 へ送った。第 3 ゲート (修正の段階の完了時の提示) で報告する) (06:26 第 3 ゲートでユーザーが承認。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れ)
    - ✅ 4.7. 単体テストの条件網羅の充足 (F5、BL-009。`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`。到達できない条件は理由を記録) (19:30 F6 を残課題へ送ったため、F5 を現在の確保の関数のまま進める (統括の判断)。委譲 (kiro opus、pos3)) (20:43 委譲先が完了。未到達の分岐を ipcServerTest 94 から 19、ipcClientTest 84 から 2、orchestratorClientTest 77 から 0、ipcTransportUnixLinuxTest 130 から 6 へ。残りは到達できない理由のコメント (13) と、cplat の関数の失敗の注入に mock_cplat が要る 14 分岐 (BL-011 と重なるため未対処。AC-13 は未達)。事前の条件で値が決まる製品の条件は BL-012 へ。4 ディレクトリの make test が合格 (40、24、30、78 件)) (21:18 手直し: porter-test-diagnostics の AC-02 の走査で、4.7 で追加した ipcTransportUnixLinuxTest.cc が 3 スイートを持ち命名の規則に反すると判明。3 ファイルとサポート ヘッダーへの分割を委譲 (kiro auto、pos5)) (21:31 手直しを完了。ipcTransportUnixLinuxTest.cc を 3 つのファイル (Test、ErrnoTest、ReventsTest) と ipcTransportUnixLinuxTestSupport.h に分割 (78 件、テスト ID、results.md は一致)。ReventsTest の確認のコメントの「poll」を「poll()」に直した (text_style_jp の指摘)。残りは前回と同じ (14 分岐は BL-011 と重なり未対処、AC-13 未達)) (06:26 第 3 ゲートでユーザーが承認。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れ)
    - ✅ 4.8. 正本ドキュメントおよびコード コメントへの永続的知見の反映 (最終仕様の「知見の反映計画」) (20:44 反映計画の各項目が反映済みであることを確認 (pipe のリアクターの accept_stalled と ipc_transport.h の reactor_wait の契約、start_async_accept、ipc.h の CPLAT_ERR_UNSUPPORTED と PERMISSION_DENIED の区別、機能仕様と verification-guide.md、ipc_server.c の see: と送信側を閉じる操作のコメント、test/makepart.mk のコメント、到達できない条件の理由のコメント)。mock_cplat の注入の makepart.mk のコメントは F6 を残課題へ送ったため対象外)
    - ✅ 4.9. Linux の局所ビルドと局所テスト、`.warn` の確認、機械的検証 (`check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format`、`text_style_jp.py`、`check_functional_spec.py`) (20:51 Linux: app のテスト全体が合格 (失敗 0、内容のある .warn なし)。check_functional_spec と check_c_topdown は指摘 0。check_c_blank_lines の、この案件で増えた指摘 (4 ファイルの 39 件と orchestratorClientTest の 2 件) を空行だけの変更で解消 (app 全体は 246 件から 140 件)。clang-format と text_style_jp の指摘なし)
    - ✅ 4.10. Windows の局所ビルドと局所テスト (Windows 側のセッションへの依頼。`dumpbin /imports` の確認を含む) と、CI (20:51 c-mod-win へ Windows の確認を依頼。CI は枠が空いたら起動) (20:59 c-mod-win の Windows の確認が合格 (ルート 5346aa77。ipcIntegrationTest 27、orchestrationE2ETest 4、ipcClientTest 22、ipcServerTest 40、ipcTransportPipeTest 14、ipcTransportUnixWindowsTest 11、ipcWinSecurityTest 4、orchestratorClientTest 30。失敗 0、警告 0、内容のある .warn なし)。CI (5346aa77 は [skip ci]) は枠が空き次第起動して確認する) (21:31 4.7 の手直しで Linux だけのテストのファイルを分割したため、Windows の再確認は不要 (Windows では ipcTransportUnixLinuxTest は 0 件)。CI は枠が空き次第起動する) (23:02 CI 47837139636 (ルート 06cf8cc2) を起動) (03:09 CI 47837139636 (ルート 06cf8cc2) の Linux (ol10) で、4.7 で追加した ipcClientTest.CallRejectsIpcResultWithOkStatus が 1 回失敗 (fake.replied() が false)。偽のサーバーのスレッドが送信の結果を記録する前に確認していた競合で、replied() がスレッドの終了を待つように直した (500 回の反復で失敗 0、ipcClientTest 24 件が合格)) (04:21 CI 47837139636 は ol10 のジョブだけ失敗 (上の競合) し、ほかは成功。ol10 の GCC 14 で ipcClientTest.cc の偽のサーバーの std::vector に -Wfree-nonheap-object の誤検知の警告 (linux-ol10-warns)。要求の本体を固定長の領域へ読み捨てる形に直した。Linux (GCC 8) で 24 件が合格。修正の CI を起動) (05:25 GitHub Actions の障害 (04:29 から) の復旧を確認。修正 (be349305、5445de4a) を確かめる CI を起動。並行して ol10 をローカルのコンテナーで、Windows を c-mod-win で確認中) (05:29 c-mod-win が Windows でルート 5445de4a の ipcClientTest 22、ipcServerTest 40、orchestratorClientTest 30 を実行し、すべて合格、警告 0。残りは CI 47911256388) (07:03 ローカルの ol10 のコンテナー (oracle-linux-10-wsl-build、GCC 14.3.1、ルート 5445de4a の複製、CI=true) で CI の Linux のジョブと同じ順に実行し、前段の検査、make、パス長、quicktest、bin-test (30 群) がすべて合格、内容のある .warn 0 (ipcClientTest の GCC 14 の警告は解消)。残りは CI 47911256388) (12:06 CI 47911256388 (281657a5): Linux の 3 環境が成功し警告なし (ipcClientTest の競合と GCC 14 の警告の修正を確認)。Windows はビルドとテスト (ipc の 8 ディレクトリを含む) が成功し、bin-test の途中で 6 時間の上限に達して取り消された (THS の BL-001)。Windows の局所確認は c-mod-win で合格済み)
    - ✅ 4.11. 受入条件 (AC-01 から AC-21) への適合確認。修正の段階の完了時には成果物の承認を受けず、移設の段階へ進む (Q-032 の回答) (12:06 AC-01 から AC-21 の判定を pos411 (kiro auto) へ委譲 (第 2 ゲートの回答待ちの間に進める)) (12:14 判定 (scratchpad の pos411-result.md): 合格 17 (AC-01、02、04 から 12、14 から 19。Windows 側は c-mod-win の記録、AC-19 は CI 47911256388 の Linux と CI 47837139636 の Windows。Windows のビルドの警告はアーティファクトがなく 0 件)。AC-13、AC-20、AC-21 は F6 の見送り (BL-011、BL-012) により未達で、最終仕様のとおり移設の段階の M2 の完了時に確かめる。AC-03 の dumpbin /imports の記録がないため、c-mod-win へ確認を依頼した。テストのソースの空行の指摘 45 件は AC-16 (製品のソース) の対象外で、修正の段階の前の 90 件から減っている) (12:17 AC-03 の dumpbin を c-mod-win が確認 (ルート c284b13f、ipcTransportPipeTest 14 件合格、警告 0、インポートは ADVAPI32、USER32、KERNEL32、C/C++ のランタイムの 17 個で libcplat.dll なし)。AC-03 合格。残るのは移設の段階の M2 で確かめる AC-13、AC-20、AC-21 だけ) (M2 で AC-13 (Linux gcov)、AC-20 (検索)、AC-21 (両 OS、dumpbin) を確認)
- ✅ 5. 移設の段階の最終仕様の作成と承認の受付
    - ✅ 5.1. 移設の事前の調査 (cplat と重なる処理の網羅の調査、置き換えの候補の書式の一致の確認、`.vscode`、CI、Doxygen の設定への影響)。移設の段階の最終仕様の前に Q で確かめる判断: (1) cplat の公開関数で置き換える候補の 2 か所を、出力の書式の一致が確かめられない場合にも置き換えるか、(2) 修正の段階で書いたテストの移設の際の書き直しの範囲、(3) 残課題一覧の BL-001 から BL-003 (cplat の公開関数の不足) を、移設の段階で cplat に公開関数を追加して解消するか、残課題のままにするか (00:17 事前の調査を委譲 (kiro opus、pos6。調べるだけ)。4.10 と 4.11 は CI 47837139636 と次の CI の結果待ち) (00:51 事前の調査を完了し、判断の要る 16 点を Q-033 から Q-048 として追加。ユーザーの回答待ち (ほかの案件の成果物の提示とあわせて依頼する)) (05:56 Q-033 から Q-048 の回答を反映 (14 件解決済み)。Q-042 と Q-047 の食い違い (BL-001 の扱い) を確かめる Q-049 の回答待ち) (06:01 Q-033 から Q-049 がすべて解決済み)
    - ✅ 5.2. `261205-process-orchestration-sample-backlog-phase3-design.md` への移設の段階の追記 (LADR-006 から LADR-009 に基づく。対策元の BL-005 の状態を「対応中」へ更新) (06:01 移設の段階の最終仕様の作成に着手) (07:03 最終仕様の作成を pos7 (kiro opus) へ委譲中) (08:32 最終仕様の下書きを作成 (未コミット)。未確認の事項 7 点を Q-050 から Q-056 として追加し、回答待ち) (08:49 Q-050 から Q-056 を解決済みにし、簡易 ADR への反映を agy (posladr2) へ。Q-057 (時間幅 0 の扱い) の回答待ち) (10:04 Q-057 を待つ間に、Q-050 から Q-056 の決定の最終仕様への反映を pos8 (kiro opus) へ委譲した) (10:18 最終仕様へ Q-050 から Q-056 を反映した (pos8。BL-013 を追加)。統合の形と上限の扱いを Q-058、Q-059 として追加し、Q-057 から Q-059 の回答待ち) (10:55 Q-057 から Q-059 が解決 (A、B、A)。LADR-008 に反映し、最終仕様の仕上げを pos9 (kiro opus) へ委譲) (11:06 最終仕様の移設の段階を仕上げた (pos9。統括が M3、受入条件、未確認の事項を通読し、M8 の構成での期限の関数の委譲の確認を未確認の事項に追加)。対策元の BL-005 を「対応中」に更新)
    - ✅ 5.3. 最終仕様における受入条件と整合性の確認 (11:06 受入条件 AC-22 から AC-46 (移設の段階) が LADR-006 から LADR-009 の決定をすべて検証の対象に含み、番号の重複がないことを確かめた。未確認の事項は、着手の時点で事実を確かめる 8 項目だけ)
    - ✅ 5.4. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート。移設の段階) (11:06 第 2 ゲート (移設の段階の最終仕様の承認) を依頼) (12:14 第 2 ゲート (移設の段階の最終仕様の承認) の回答待ち) (2026-12-08 12:41 にユーザーが対話で承認)
- ✅ 6. 承認された最終仕様に従った作業の実施 (移設の段階)
    - ✅ 6.1. M1: `mock_cplat` の拡張 (`*_caller` と `MOCK_CPLAT_ENABLE_CALLER`) と、確保の注入の共通のテストのヘッダー (`app/cplat`) (12:41 着手 (前提の cplat のコミット (1) から (4) は済み)) (12:41 M1 を m1 (kiro opus) へ委譲 (create-mock-cplat-mock スキルの追記を含む)) (mock_cplat の 6 関数、置き換えのヘッダー、ガイドライン、スキル、ipc_test_alloc_inject.h。Linux の代表 5 テスト合格)
    - ✅ 6.2. M2: この app の中での確保の関数の `cplat_*` への置き換え (F6) と、Linux と Windows でのこの app のテスト (M2 を kiro opus へ委譲) (Linux 合格 (ipcClient 25、ipcServer 51、UnixLinux 79)、AC-13/20 確認、ルート 0a8ed602。Windows の 6 ディレクトリと dumpbin (AC-21) を c-mod-win に依頼中) (Windows で 6 ディレクトリ合格 (23/51/11/4/14/0)、dumpbin で libcplat.dll なし (AC-21)。ipcTransportUnixLinuxTest の Windows のリンクは /INCLUDE で修正 (512898a8)) (CI 48007358570 (5dad9325) は Linux 3 種と Windows を含め全ジョブ成功、*-warns と注釈なし)
    - ✅ 6.3. M3: 時計の公開関数 (`cplat/clock/deadline.h`、`deadlineTest`、`exportTest`) と、cplat の内部の `wait_deadline.h` の統合 (Linux と Windows) (M3 を kiro opus へ委譲 (6.2 の Windows の確認と並行)) (Linux 合格 (deadlineTest 13、exportTest、syncTest 93、socketTest 69、processTest 78、serviceTest 21、serviceLinuxTest 67)、cplat コミット。時計の注入のため sync/socket/process の 3 テストに deadline.c を ADD_SRCS (仕様の前提の誤りを訂正)。Windows の確認を c-mod-win に依頼中) (Windows で合格 (deadlineTest 13、exportTest 2、syncTest 24、socketTest 65、processTest 62、serviceTest 21、serviceWindowsTest 29)。警告とリンクの問題なし)
    - ✅ 6.4. M4、M7、M8、M9: `cplat_ipc` の新設、ソースとテストの移設と改名、`runtime-bundle.mk`、この app の追従 (Linux で振る舞いが変わらないことを確認) (M4/M7/M8/M9 を kiro opus へ委譲 (6.3 の Windows の確認と並行)) (19:20 Linux で移設を確認 (cplat の IPC テスト、ipcIntegrationTest 16、orchestratorClientTest 30、E2E 4)。仕様の事実の訂正: ipcServerTest に deadline.c を ADD_SRCS、時間幅 0 で到達できなくなった IpcResultIsNotSentWhenDeadlineFails を削除し理由のコメント (AC-37 の例外)、wait_fd_ready の失敗のテストを追加 (m4b、kiro auto)。第 3 ゲートで報告) (m4b 済み (ipcServerTest 50、ipcTransportUnixLinuxTest 80)。cplat 0776a24a、ルート afd17fe5。Windows の確認を c-mod-win に依頼中) (Windows で合格 (ipcClient 23、ipcServer 50、UnixWindows 11、WinSecurity 4、Pipe 14、UnixLinux 0、exportTest 1、ipcIntegrationTest 27、libcplat exportTest 2、orchestratorClientTest 30、E2E 4)。dumpbin で libcplat.dll と libcplat_ipc.dll なし、警告なし)
    - ✅ 6.5. M5: 移設の際の cplat の規範への適合 (項目ごとに Linux のテスト。Windows だけの項目は Windows 側のセッション) (M5 を kiro opus へ委譲 (6.4 の Windows の確認と並行)) (Linux 合格 (ipcClient 26、ipcServer 50、UnixLinux 83、ipcIntegrationTest 17、orchestratorClientTest 30、E2E 4)。仕様の訂正: cplat_path_normalize_sep は失敗を表さないため (void) を外すだけ、AC-34 の (void)cplat_ は理由のコメント付きを許す (ipc_server.c の 4 か所に理由を追加)。BL-014 (ipc_endpoint.c の網羅の計測)、BL-015 (ws2_32 の pragma の重複) を追加。Windows の確認と AC-35 の実機の確認を c-mod-win に依頼中) (Windows で合格 (ipcClient 23、ipcServer 50、Pipe 14、UnixWindows 12、WinSecurity 4、UnixLinux 0、exportTest 1、ipcIntegrationTest 27、orchestratorClientTest 30、E2E 4)。警告なし。AC-35 の実機の確認 (一時的なテスト。SID の文字列の一致と、ミューテックスの名前のハッシュの置き換えの前後の一致 (アドレス 3 通り)) に合格し、一時的なテストは元に戻した。権限が 2^32 以上の SID は未確認)
    - ✅ 6.6. M6: OS から見える名前と電文の署名の値の変更 (M6 を kiro opus へ委譲 (6.5 の Windows の確認と並行)) (Linux 合格 (件数は M5 と同じ)。AC-32 の Linux の部分を確認。名前空間は M5 の追加分を含め 11 か所を替えた。cplat 9b8a3e1e。Windows の確認を c-mod-win に依頼中) (Windows で合格 (件数は M5 と同じ。ipcIntegrationTest 27。新しい署名の版の不一致と、Global\cplat-ipc-<hash> での二重起動の検出を両バックエンドで確認。orchestratorClientTest 30、E2E 4)。警告なし)
    - ✅ 6.7. M10: 文書の更新 (cplat の機能仕様、チート シート、実機検証手順、AGENTS.md と README、スキル) (文書を agy (m10a) へ委譲。タグの置き換えなどのコードは後で kiro へ) (agy (m10a) で文書、統括がテストの要件の参照 60 か所を cplat-req へ置き換え、ソースの see: を cplat の手順書へ。check_functional_spec.py 合格、make doxy (cplat、この app) で警告なし。cplat a5803b1f)
    - ✅ 6.8. 移設の後の検証 (Linux の cplat とこの app の局所テスト、Windows 側のセッション、機械的な検査、CI) (CI を e3a3a1cd で起動) (CI を起動 (M3 から M10、6.12 を含む)) (06:26 CI 48080277647 (5a1eef60) で全ジョブ成功、警告なし (6.9 で確認))
    - ✅ 6.9. 受入条件 (AC-01 から AC-47。修正の段階の AC-13、AC-20、AC-21 を含む) への適合確認 (AC の証拠集めを kiro opus (pos69、調べるだけ) へ委譲。CI 48066587377 と並行) (AC の証拠を kiro (pos69) で集め、AC-42 の空行と ipc.h のコメントを修正 (cplat 821a0cef)、doxy 再生成で警告 0、最終仕様の事実の食い違い 10 件を訂正 (2cd437a0)。未確認: AC-19、AC-22、AC-44、AC-46 の CI 48073787171 の結果 (確認方法: 全ジョブ成功と *-warns の空、注釈なし)。条件付き: AC-16 (テストの既存の空行の指摘)、AC-30 (cplat の docs/prompts の別案件の記録) は第 3 ゲートで報告) (CI 48080277647 (5a1eef60) で全ジョブ成功、*-warns の成果物なし、注釈なし。AC-19、AC-22、AC-44、AC-46 を確認。AC-16、AC-30 の条件は第 3 ゲートで報告)
    - ✅ 6.10. 簡易 ADR の最終確認 (簡易 ADR と残課題一覧の整理を agy (pos611) へ委譲) (LADR-001〜010 を成果物と照合し、食い違いなし。LADR-006、007 の確定前の表現を最終の姿へ、決定事項一覧に LADR-010 を追記 (agy pos611))
    - ✅ 6.11. 残課題一覧 (`261205-process-orchestration-sample-backlog-phase3-backlog.md`) の再構築と整理 (対策元の BL-004 と、BL-009 の Windows 専用の 3 つ、古い Windows の版での未確認の事項の転記、対策元の最終状態の確定) (agy (pos611) の再構築を確認) (解消した BL-001、011、014、015 を削除。BL-002、003、012、013 を残し、BL-016〜018 を対策元から転記、BL-019〜022 を新規 (この app の ws2_32 の指定、2^32 以上の SID、cplat の手順書からこの app へのリンク、テストの空行の既存の指摘 124 件)。対策元の状態を最終化 (BL-003、005、007、010 対策済み、BL-004 移管済 BL-016、BL-008 と BL-009 は一部を移管))
    - ✅ 6.12. BL-014 と BL-015 の解消 (Q-060 の A、Q-061 の B。LADR-010): `libcplat_ipcTest/ipcEndpointTest` の新設と、`ws2_32` のリンクの指定の `windows_sdk.h` への集約。M6 の後、M10 の前に実施する (kiro auto へ委譲 (テストが自分で作る一時の名前の pos_ の接頭辞の置き換えを含む)) (Linux 合格 (ipcEndpointTest 19、ほかは件数不変)。ipc_endpoint.c の未到達は Windows の名前付きパイプの組み立てだけで、理由のコメントあり。ws2_32 の指定は windows_sdk.h だけ。テストの一時の名前の接頭辞を cplat_ipc_ に置き換え (統括の判断、第 3 ゲートで報告)。cplat 2778b1c9。Windows の確認を c-mod-win に依頼中) (Windows で ipcEndpointTest の 2 件が失敗 (mock の cplat_snprintf は展開後の文字列を受け取るのに、書式の文字列で照合していた)。照合を展開後の文字列の末尾に替えて修正 (cplat 27115204)、Windows の再確認を依頼中。ほかは合格 (UnixWindows 12 は cplat_ipc_uw_ でも前提を満たす、ipcIntegrationTest 27)) (ipcEndpointTest の 2 件の照合を直し (cplat 27115204、092ae02e)、Windows で 17/17 合格。ほかの libcplat_ipcTest と ipcIntegrationTest も Windows で前回と同じ件数で合格)
- ✅ 7. 成果物の承認の受付 (第 3 ゲート。修正の段階と移設の段階をまとめた案件全体。Q-032 の回答)
    - ✅ 7.1. 成果物・検証結果・残課題の提示 (修正の段階と移設の段階の両方) (第 3 ゲートの一括提示を待つ) (06:26 一括提示を実施)
    - ✅ 7.2. 対話セッションにおける成果物の承認の受付 (06:26 ユーザーが対話で「承認」と回答)

## 対象と参照資料

対象成果物: 修正の段階 (BL-003、BL-007、BL-008、BL-009、BL-010 と、移設の前提のメモリの確保の関数の置き換え) の対象は、最終仕様の「書き込み先のファイル」のとおりです (この app の 28 行のファイルと、`framework/testfw` の mock)。移設の段階 (BL-005) の対象は、移設の段階の最終仕様で確定します。

今回の対象範囲: 対策元 `261130-process-orchestration-sample-remaining-backlog-backlog.md` の、次の項目です。

Table: 対策元の項目と扱い

| 項目 | 題名 | 扱い | 関連 Q |
| --- | --- | --- | --- |
| BL-003 | 名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない | 対象 | Q-001、Q-002、Q-003 |
| BL-007 | テスト全体の LIBS が cplat のインポート ライブラリを加える | 対象 | Q-004、Q-005 |
| BL-008 | Windows の AF_UNIX の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される | 対象 | Q-006、Q-007、Q-008、Q-009 |
| BL-010 | 版の不一致の応答の後に未読のデータを残して閉じると Windows で応答が失われる場合がある | 対象 | Q-010、Q-011 |
| BL-009 | 新設した単体テストのディレクトリで条件網羅 (C2) を満たしていない | 対象 (Q-012 の回答 A)。Linux で計測できる 4 つを充足し、Windows 専用の 3 つは残課題に残す | Q-012、Q-013 |
| BL-004 | 共通サービス空間の実装と異ユーザーの実機検証 | 対象外。Windows の別の一般ユーザーと管理者権限が要り、現在の環境では検証できない | なし |
| BL-005 | cplat への汎用 IPC の統合 | 対象 (Q-017 の回答 B)。libcplat とは別の DLL `cplat_ipc` として cplat へ移す。BL-004 の確定の後に統合するという過去の決定を変更 | Q-014、Q-015、Q-016、Q-017 |

書き込み可能な検討文書: この文書、検討用 Markdown (`261205-process-orchestration-sample-backlog-phase3-discussion.md`)、簡易 ADR (`261205-process-orchestration-sample-backlog-phase3-lightadr.md`)

参照資料と版: ルート 6284ce14 (2026-12-05)。2026-12-05 の回答の検証では、ルート 5b6312c5、`app/cplat` 55a19892 で、検討用 Markdown の行番号が変わっていないことを確かめました。この app はルートのリポジトリに含まれます。依存するサブモジュールは `app/cplat` 797d22a3、`framework/makefw` 4102f3c、`framework/testfw` 7d70776 です。検討用 Markdown のパスは `app/process-orchestration-sample/` からの相対パスで、行番号はルート 6284ce14 の内容に対するものです。規範は `app/general/docs/coding-guideline.md`、`framework/testfw/docs/how-to-test.md`、`docs/functional-spec-guideline.md` です。

対策元の「着手前の調査 (2026-12-03)」からの変化 (2026-12-05 に確認):

- BL-003: 受け付けの再開の呼び出しは `ipc_transport_pipe_windows.c` の 797 行、`PostQueuedCompletionStatus` の戻り値を検査しない箇所は 1062 行 (調査の記載は 1060 行) です。I/O スレッドの `reactor_wait` の呼び出しは `ipc_server.c` の 640 行 (調査の記載は 634 行) です。
- BL-003: IPC 層 (`ipc_server.c`、`ipc_transport_pipe_windows.c`) には、トレースやログを出力する経路がありません。調査が推奨した「既存の診断経路へ出力する」は、そのままでは選べないため、Q-003 の選択肢を組み直しました。
- BL-008: `verify_peer_user` は `ipc_transport_unix_windows.c` の 1114 行、`WSAIoctl` は 1126 行、サーバー側の呼び出し (詳細エラーの受け取り先が `NULL`) は 946 行で、調査の記載と一致します。
- BL-010: 対策元に「着手前の調査」の節がないため、この案件で調べました。結果は Q-010 の Context に記載しています。

自走の前提:

- Linux だけで完結する範囲: BL-007 の Linux のリンクの確認、共通のサーバー処理 (`ipc_server.c`) と Linux のトランスポートの局所テスト、機能仕様と検証手順書の更新、BL-009 のうち Linux で計測できる 4 つのテストのディレクトリの条件網羅の計測。
- Windows の局所検証が要る範囲: BL-003 (パイプのトランスポート)、BL-008 (Windows の Unix ドメイン ソケット)、BL-010 の Windows の 2 つのトランスポート、BL-007 の Windows のリンク (`dumpbin /imports` による確認を含む)。これらは Windows 専用のコードのため、この WSL ではコンパイルも実行もできません。Windows 側のセッションへの依頼、または CI (Windows のジョブは 3 時間から 4 時間) で確認します。OS の API の失敗は mock で注入するため、管理者権限、別のユーザー、ドメインは要りません。
- 現在の環境で確認できない範囲: Windows 10.0.26300 以外の版での動作 (Q-009)。

並行する案件との関係:

- 修正の段階 (作業 WBS の項目 4) の書き込み先は、`app/process-orchestration-sample/` と、サブモジュール `framework/testfw` (`ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock の追加) です。testfw への書き込みは、261204-managed-system、porter-test-diagnostics、test-tag-placement、test-hang-and-bin-test-skip、service-dispatcher-testfw-mock のコミットの後に行います。
- `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc` は、porter-test-diagnostics がスイート名を直します。porter-test-diagnostics のコミットを先にします。
- この案件が追加・変更するテストは、test-tag-placement のタグの一括の移動 (`EXPECT_CALL` と `ON_CALL` のタグを含む) の後に書き、新しい規則に従います。
- 移設 (作業 WBS の 6.1) は、サブモジュール `app/cplat` へ書き込みます。cplat への書き込みは、(1) 261204-managed-system、(2) porter-test-diagnostics の cplat のテストの改名、(3) test-tag-placement の cplat への適用、(4) service-dispatcher-testfw-mock、(5) この案件の `cplat_ipc` の新設、(6) systemd-live-verification の手順書の順に、コミットを直列にします。この案件が加える新しいディレクトリのほかに、既存のファイル (`prod/libsrc/makelocal.mk`、`docs/api-cheatsheet.md`、`docs/functional-spec/README.md`、`docs/functional-spec-guideline.md` など) を変更するため、先行する案件のコミットの後の内容に対して書き込みます。
- 移設で cplat へ移すテストは、test-tag-placement のタグの一括の移動より後に書き込むため、新しいタグの規則で書きます。
- 実装の着手は、いまのイテレーション (261205-makefw-windows-long-path、261205-blank-line-migration) の完了とコミットの後です。
- テストは `libcplat` と `mock_cplat` をリンクします。並行する案件が cplat の `mock_cplat.h` を変更した場合は、cplat を作り直してから、この app をテストします。cplat の make とこの app の make は、直列に行います。
- この案件の中では、`ipc_server.c` を BL-010 と BL-009 が、`ipc_transport_pipe_windows.c` を BL-003 と BL-010 が変更するため、項目の間は直列に進めます。

回答の検証で見つかった未決の事項 (2026-12-05。事実はルート 5b6312c5、`app/cplat` 55a19892 で確認。検討用 Markdown の Q-022 から Q-027 として起票済み。最終仕様の段階の分け方は [Q-028](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-028-最終仕様の段階の分け方))。2026-12-05 16:31 の回答で、すべて解決済み:

Table: 移設に関する未決の事項

| 番号 | 確認項目 | 判断が要る事項 | 確かめた事実 |
| --- | --- | --- | --- |
| 1 | [Q-022](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-022-移設の際のメモリの確保の関数の扱い) | メモリの確保の関数を、移設の際に cplat の関数 (`cplat_calloc`、`cplat_free` など) へ置き換えるか | IPC の 6 つのソースに、`malloc`、`calloc`、`free` の呼び出しを含む行が 72 行あります。`app/cplat/docs/coding-guideline.md` の標準関数の代替の表は、これらを `cplat_malloc` 系へ置き換えると定めています。この app の IPC のテストは、testfw の `mock_libc` で確保の失敗を注入しています。置き換えは「振る舞いを変えずに移す」(Q-018 の回答 A) の範囲を超える可能性があります |
| 2 | [Q-023](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-023-公開関数の呼び出し規約) | 公開関数の呼び出し規約を、cplat の `CPLAT_API` (Windows は `__stdcall`) に合わせるか | 現在の `POS_API` は、Windows で `__cdecl` です (`prod/include/process_orchestration/export.h` の 31 行)。cplat の公開関数は `CPLAT_EXPORT` と `CPLAT_API` で宣言します (`app/cplat/prod/include/cplat/cplat_export.h`) |
| 3 | [Q-024](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-024-cplat-と重なる処理の整理) | cplat の内部の処理と重なる処理 (期限の計算、ユーザーの取得と比較) を、移設の際に整理するか | `ipc_deadline.c` は、`app/cplat/prod/include_internal/cplat/base/wait_deadline.h` と同じ目的の処理を持ちます。`ipc_win_security.c` は、トークンのユーザーを独自に取得して比べます。cplat には公開の `cplat/account/account.h` があります。Q-014 の前提は「IPC は libcplat の公開 API だけを使う」です |
| 4 | [Q-025](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-025-cplat_ipc-の公開関数の-mock-の置き場所) | `cplat_ipc` の公開関数の mock を、どこに用意するか | `app/cplat/AGENTS.md` は、公開関数の追加と同じ変更で `mock_cplat` へ mock を加えると定めています。`mock_cplat` は、未注入の場合に実 `libcplat` へ委譲します (`app/cplat/docs/mock-cplat-guideline.md`)。`cplat_ipc` の mock を `mock_cplat` に含めると、委譲先が別の DLL になります |
| 5 | [Q-026](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-026-libcplat_ipc-の実行時の配置) | `libcplat_ipc` を、cplat の実行時ライブラリの配置 (`app/cplat/prod/runtime-bundle.mk`) に常に含めるか | `runtime-bundle.mk` は、`app/cplat`、`app/process-orchestration-sample`、`app/service-sample`、`app/struct-meta`、`app/tutorial` の `prod/makelocal.mk` が取り込みます。含めると、IPC を使わない app の `prod/cbin` にも `libcplat_ipc` が複製されます |
| 6 | [Q-027](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-027-一括のヘッダーへの取り込み) | 一括のヘッダー `cplat.h` に、`cplat/ipc/ipc.h` を含めるか | `app/cplat/prod/include/cplat.h` は、cplat のカテゴリのヘッダーをまとめて取り込みます (`#include <cplat/...>` が 58 行)。Windows では、`cplat_ipc` の宣言は libcplat とは別のエクスポートの制御 (別のマクロ) が要ります |

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 対策元の各項目の「本来あるべき姿」。利用者は IPC 層の利用側と保守者。移設の後は cplat の利用者 ([Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先)) |
| 範囲・境界 | 確認済み | 修正の段階の範囲: [Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い)、[Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲)、[Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲)、[Q-030](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-030-完了通知の投入の失敗を注入する手段) (testfw への mock の追加)。段階の境界: [Q-028](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-028-最終仕様の段階の分け方)、[Q-022](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-022-移設の際のメモリの確保の関数の扱い) と [Q-029](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-029-メモリの確保の関数を置き換える時期) (確保の関数の置き換えは、修正の段階の中で、不具合の修正の後、条件網羅の充足の前に行う)、[Q-032](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-032-成果物の承認の単位) (成果物の承認は案件全体で 1 回)。移設の範囲: [Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲)、[Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲)、[Q-024](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-024-cplat-と重なる処理の整理) |
| 入力・根拠 | 確認済み | [Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) (古い版は未確認と明記して進める)。そのほかは、対策元の残課題一覧と現行のコードで確認済み。移設の段階では、cplat と重なる処理の網羅の調査と、置き換えの候補の書式の一致の確認を、最終仕様の作成の前に行う (作業 WBS の 5.1) |
| 整合性・依存関係 | 確認済み | [Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段)、[Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い)、[Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限)、[Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い)。cplat の規範との整合: [Q-022](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-022-移設の際のメモリの確保の関数の扱い)、[Q-023](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-023-公開関数の呼び出し規約)、[Q-025](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-025-cplat_ipc-の公開関数の-mock-の置き場所)。並行する案件とのコミットの順序は「並行する案件との関係」のとおり |
| 実現性・例外 | 確認済み | [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針)、[Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード)、[Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式)、[Q-026](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-026-libcplat_ipc-の実行時の配置)、[Q-027](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-027-一括のヘッダーへの取り込み)。cplat の公開関数の不足で置き換えられない処理は、残課題一覧の BL-001 から BL-003 ([Q-024](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-024-cplat-と重なる処理の整理) の補足)。修正の段階の実装の時点で確かめる事項は、最終仕様の「未確認の事項」 |
| 受入条件・検証 | 確認済み | [Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載)、[Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲)、[Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序)、[Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲)。修正の段階の受入条件は、最終仕様の AC-01 から AC-21。移設の段階の受入条件は、移設の段階の最終仕様で確定する |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針) | 受け付けの再開に失敗した場合の回復の方針 | 解決済み | Q-002、Q-003 | LADR-001 |
| [Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い) | 完了通知の投入の失敗の扱い | 解決済み | Q-001 | LADR-001 |
| [Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段) | 受け付けの失敗を利用側へ知らせる手段 | 解決済み | Q-001 | LADR-001 |
| [Q-004](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-004-mock-を使うテストと実ライブラリのリンクの構成) | mock を使うテストと実ライブラリのリンクの構成 | 解決済み | Q-005 | LADR-002 |
| [Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲) | リンクの構成の変更の範囲 | 解決済み | Q-004 | LADR-002 |
| [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い) | 接続相手の確認が使えない Windows の版での扱い | 解決済み | Q-007、Q-008、Q-009 | LADR-003 |
| [Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載) | 対応する Windows の版の記載 | 解決済み | Q-006、Q-009 | LADR-003 |
| [Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード) | 接続相手の確認の失敗の結果コード | 解決済み | Q-006 | LADR-003 |
| [Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) | 古い Windows の版での実機確認 | 解決済み | Q-006、Q-007 | LADR-003 |
| [Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式) | 版の不一致の応答を確実に届ける方式 | 解決済み | Q-011 | LADR-004 |
| [Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) | 版の不一致の応答の後の読み捨ての期限 | 解決済み | Q-010 | LADR-004 |
| [Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲) | 単体テストの条件網羅の充足の範囲 | 解決済み | Q-013 | LADR-005 |
| [Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い) | 到達できない条件の扱い | 解決済み | Q-012 | LADR-005 |
| [Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先) | 汎用 IPC を cplat へ移す際の格納先 | 解決済み | Q-015、Q-016、Q-017 | LADR-006 |
| [Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲) | 別の DLL に収める範囲 | 解決済み | Q-014、Q-016 | LADR-006 |
| [Q-016](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-016-別の-dll-の名前) | 別の DLL の名前 | 解決済み | Q-015 | LADR-006 |
| [Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲) | この案件で扱う範囲 | 解決済み | Q-014 | LADR-006 |
| [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序) | 移設と不具合の修正の順序 | 解決済み | Q-017、Q-020 | LADR-007 |
| [Q-019](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-019-機能仕様の要件-id-と-uuid-の扱い) | 機能仕様の要件 ID と UUID の扱い | 解決済み | Q-020 | LADR-007 |
| [Q-020](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-020-テストの分け方) | テストの分け方 | 解決済み | Q-018、Q-021 | LADR-007 |
| [Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲) | Windows の検証の範囲 | 解決済み | Q-020 | LADR-007 |
| [Q-022](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-022-移設の際のメモリの確保の関数の扱い) | 移設の際のメモリの確保の関数の扱い | 解決済み | Q-014、Q-018、Q-020 | LADR-008 |
| [Q-023](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-023-公開関数の呼び出し規約) | 公開関数の呼び出し規約 | 解決済み | Q-014、Q-019 | LADR-006 |
| [Q-024](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-024-cplat-と重なる処理の整理) | cplat と重なる処理の整理 | 解決済み | Q-014、Q-018 | LADR-008 |
| [Q-025](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-025-cplat_ipc-の公開関数の-mock-の置き場所) | cplat_ipc の公開関数の mock の置き場所 | 解決済み | Q-014、Q-019、Q-020 | LADR-009 |
| [Q-026](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-026-libcplat_ipc-の実行時の配置) | libcplat_ipc の実行時の配置 | 解決済み | Q-014、Q-027 | LADR-006 |
| [Q-027](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-027-一括のヘッダーへの取り込み) | 一括のヘッダーへの取り込み | 解決済み | Q-019、Q-026 | LADR-006 |
| [Q-028](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-028-最終仕様の段階の分け方) | 最終仕様の段階の分け方 | 解決済み | Q-017、Q-018、Q-022 から Q-027 | LADR-007 |
| [Q-029](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-029-メモリの確保の関数を置き換える時期) | メモリの確保の関数を置き換える時期 | 解決済み | Q-004、Q-012、Q-018、Q-022、Q-028 | LADR-008 |
| [Q-030](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-030-完了通知の投入の失敗を注入する手段) | 完了通知の投入の失敗を注入する手段 | 解決済み | Q-001、Q-002、Q-005 | LADR-001 |
| [Q-031](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-031-名前付きパイプで版の不一致の応答を届ける方法) | 名前付きパイプで版の不一致の応答を届ける方法 | 解決済み | Q-010、Q-011 | LADR-004 |
| [Q-032](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-032-成果物の承認の単位) | 成果物の承認の単位 | 解決済み | Q-028 | LADR-007 |
| [Q-033](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-033-確保の失敗の注入を-mock_cplat-へ移す方式) | 確保の失敗の注入を mock_cplat へ移す方式 | 解決済み | Q-022、Q-029、Q-034、Q-044 | LADR-008 |
| [Q-034](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-034-確保の関数の置き換えを行う時期) | 確保の関数の置き換えを行う時期 | 解決済み | Q-022、Q-029、Q-033 | LADR-008 |
| [Q-035](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-035-cplat_snprintf-の戻り値の誤用の扱い) | cplat_snprintf の戻り値の誤用の扱い | 解決済み | Q-018、Q-036 | LADR-007 |
| [Q-036](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-036-規範との差のうち任意の項目を移設で揃えるか) | 規範との差のうち任意の項目を移設で揃えるか | 解決済み | Q-018、Q-035 | LADR-008 |
| [Q-037](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-037-現在のユーザーの取得で-os-ごとに-real-と-effective-を分けるか) | 現在のユーザーの取得で OS ごとに REAL と EFFECTIVE を分けるか | 解決済み | Q-018、Q-021、Q-024 | LADR-008 |
| [Q-038](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-038-windows-の-dll-の名前) | Windows の DLL の名前 | 解決済み | Q-016 | LADR-006 |
| [Q-039](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-039-os-から見える名前に含まれる-pos-を変えるか) | OS から見える名前に含まれる pos を変えるか | 解決済み | Q-016、Q-018、Q-043 | LADR-006 |
| [Q-040](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-040-runtime-bundle-で-cplat_ipc-を選ぶ方式) | runtime-bundle で cplat_ipc を選ぶ方式 | 解決済み | Q-026 | LADR-006 |
| [Q-041](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-041-cplat_ipc-グループの定義の置き場所) | CPLAT_IPC グループの定義の置き場所 | 解決済み | Q-019、Q-027 | LADR-006 |
| [Q-042](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-042-orchestrator-parent-の期限の計算) | orchestrator-parent の期限の計算 | 解決済み | Q-047、Q-049 | LADR-008 |
| [Q-043](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-043-内部の識別子の接頭辞) | 内部の識別子の接頭辞 | 解決済み | Q-016、Q-039 | LADR-006 |
| [Q-044](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-044-確保の注入の補助の関数を共通のテストのヘッダーへまとめるか) | 確保の注入の補助の関数を共通のテストのヘッダーへまとめるか | 解決済み | Q-033 | LADR-008 |
| [Q-045](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-045-テストの分け方の読み替えと-ipcintegrationtest-の移し先) | テストの分け方の読み替えと ipcIntegrationTest の移し先 | 解決済み | Q-020 | LADR-007 |
| [Q-046](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-046-内部ヘッダーの置き場所) | 内部ヘッダーの置き場所 | 解決済み | Q-042 | LADR-006 |
| [Q-047](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-047-残課題-bl-001-から-bl-003-を移設の段階で解消するか) | 残課題 BL-001 から BL-003 を移設の段階で解消するか | 解決済み | Q-021、Q-024、Q-042、Q-049 | LADR-008 |
| [Q-048](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-048-残課題-bl-012-の到達できない条件の扱い) | 残課題 BL-012 の到達できない条件の扱い | 解決済み | Q-013、Q-018 | LADR-005 |
| [Q-049](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-049-bl-001-を移設の段階で解消するか) | BL-001 を移設の段階で解消するか | 解決済み | Q-042、Q-047 | LADR-008 |
| [Q-050](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-050-電文の署名の値-pos_ipc_frame_magic-を変えるか) | 電文の署名の値 (POS_IPC_FRAME_MAGIC) を変えるか | 解決済み | Q-039、Q-043 | LADR-006 |
| [Q-051](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-051-非ブロッキングの-connect-の-eintr-の扱いを移設で直すか) | 非ブロッキングの connect の EINTR の扱いを移設で直すか | 解決済み | Q-035、Q-036 | LADR-008 |
| [Q-052](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-052-mock_cplat-の-_caller-追加に合わせて-create-mock-cplat-mock-スキルを更新するか) | mock_cplat の *_caller 追加に合わせて create-mock-cplat-mock スキルを更新するか | 解決済み | Q-033 | LADR-008 |
| [Q-053](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-053-mock_cplat_ipc-の既定の委譲の動作をどう確かめるか) | mock_cplat_ipc の既定の委譲の動作をどう確かめるか | 解決済み | Q-004、Q-025 | LADR-009 |
| [Q-054](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-054-verification-guidemd-の-ipc-の検証手順の置き場所) | verification-guide.md の IPC の検証手順の置き場所 | 解決済み | Q-007、Q-019 | LADR-007 |
| [Q-055](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-055-bl-001-の解消の範囲と内部-wait_deadlineh-の統合の扱い) | BL-001 の解消の範囲と内部 wait_deadline.h の統合の扱い | 解決済み | Q-042、Q-047、Q-049 | LADR-008 |
| [Q-056](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-056-移すテストが明示している名前空間-pos-の置き換え先) | 移すテストが明示している名前空間 "pos" の置き換え先 | 解決済み | Q-039 | LADR-006 |
| [Q-057](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-057-期限の計算の統合での時間幅-0-の扱い) | 期限の計算の統合での時間幅 0 の扱い | 解決済み | Q-042、Q-049、Q-055 | LADR-008 |
| [Q-058](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-058-内部の期限の計算を統合する形) | 内部の期限の計算を統合する形 | 解決済み | Q-055、Q-057、Q-059 | LADR-008 |
| [Q-059](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-059-待機のミリ秒の上限を呼び出し元ごとに変える方法) | 待機のミリ秒の上限を呼び出し元ごとに変える方法 | 解決済み | Q-055、Q-058 | LADR-008 |
| [Q-060](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-060-bl-014-の-ipc_endpointc-の単体テストの置き方) | BL-014 の ipc_endpoint.c の単体テストの置き方 | 解決済み | Q-061 | LADR-010 |
| [Q-061](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-061-bl-015-の-ws2_32-のリンクの指定の整理の範囲) | BL-015 の ws2_32 のリンクの指定の整理の範囲 | 解決済み | Q-060 | LADR-010 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261205-process-orchestration-sample-backlog-phase3-design.md` (修正の段階と移設の段階)

検討用 Markdown の合意版 (第 1 ゲート): 版 4 (2026-12-05 16:33 に全 Q が解決済み。修正の段階について残懸念なし)

最終仕様 (design.md) の合意版 (第 2 ゲート): 修正の段階は 2026-12-07 08:25 に承認。移設の段階は 2026-12-08 12:41 に承認 (ルート d9c3bde9 の版)

更新予定の成果物 (修正の段階): `app/process-orchestration-sample/` の、テストの `makepart.mk` (変更 8、新設 2)、IPC の製品のソース 6 ファイルと内部ヘッダー 1 ファイル、公開ヘッダー `ipc.h` (Doxygen コメントだけ)、テストのソース 8 ファイル、`docs/functional-spec/ipc.md`、`docs/verification-guide.md`。`framework/testfw` の `mock_windows` (`ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock の追加)。一覧は最終仕様の「書き込み先のファイル」

受入条件 (修正の段階): 最終仕様の AC-01 から AC-21。要約は次のとおりです。

- テストのリンクの構成: 共通の設定に実ライブラリの指定がなく、両 OS で全テストがリンクでき合格する。Windows で、mock を使うテストが `libcplat.dll` をインポートしない (AC-01 から AC-03)
- 受け付けの再開: 失敗を注入しても、次の `reactor_wait` で回復する (AC-04 から AC-06)
- 接続相手の確認: `WSAIoctl` の失敗は `CPLAT_ERR_UNSUPPORTED`、別のユーザーは `CPLAT_ERR_PERMISSION_DENIED`。文書を更新する (AC-07 から AC-09)
- 版の不一致: 両 OS、3 つのトランスポートで応答が届き、相手が閉じない場合は `io_timeout` で閉じる (AC-10 から AC-12)
- 条件網羅: Linux の 4 つのディレクトリで充足する (AC-13)
- 退行と機械的な検査、`.warn`、testfw の mock、CI (AC-14 から AC-19)
- メモリの確保の関数の置き換え: IPC のソースに標準の確保の関数の呼び出しがなく、注入先を `mock_cplat` へ変えたテストが両 OS で合格する (AC-20、AC-21)

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-05 08:55 | 案件の開始 | 次のイテレーションに向けて、統括の指示で全体管理文書と検討用 Markdown を先行して作成。実装の着手は、いまのイテレーションの完了後 |
| 2026-12-05 09:26 | 回答の記録と追加の Q | Q-001 から Q-013 の回答 (Q-003 と Q-008 を含め、すべて A または推奨の B) を記録し、解決済みとした。ユーザーの提案「このサブ機能は libcplat から分離し、libcplat_service などの別 DLL にしたほうがよい」を受け、Q-014 (格納先)、Q-015 (収める範囲)、Q-016 (名前)、Q-017 (この案件で扱う範囲) を追加し、検討用 Markdown を版 2 にした |
| 2026-12-05 09:34 | 提案の Q の回答と追加の Q | Q-014 A (別の DLL。補足: libsrc のサブフォルダーで別のコンポーネントにする)、Q-015 A (IPC だけ)、Q-016 A (`cplat_ipc`)、Q-017 B (この案件で移設まで行う。推奨は A) を記録。BL-005 を対象に加え、過去の決定 (BL-004 の後に統合) を変更。移設の未決の事項として Q-018 から Q-021 を追加し、検討用 Markdown を版 3 にした。cplat への書き込みは、案件 261204-managed-system とコミットの順序を調整する |
| 2026-12-05 09:39 | 移設の Q の回答 | Q-018 A (修正の後に移す)、Q-019 A (補足: 全体としては cplat で、カテゴリ ipc だけが cplat のサブ DLL という概念で扱う)、Q-020 A、Q-021 A を記録。全 Q が解決済み |
| 2026-12-05 12:45 | 回答の検証と作業の中断 | 簡易 ADR を作成し、Q-001 から Q-021 を LADR-001 から LADR-007 に記録。作業 WBS の項目 4 を見直し、対策元の残課題一覧へ合意した方針を反映。回答の検証で、`cplat_ipc` への移設に、回答の範囲を超える判断が 6 件見つかったため (「対象と参照資料」の「回答の検証で見つかった未決の事項」)、第 1 ゲートを通過させず、最終仕様を作成せずに 1.4 で停止。追加の Q の文案を統括へ報告 |
| 2026-12-05 15:58 | 追加の Q の起票 | 統括の指示で、未決の事項の 6 件を Q-022 から Q-027 として、最終仕様の段階の分け方を Q-028 として検討用 Markdown の末尾へ追記し、版 4 にした。作業 WBS の停止位置を 1.3 (回答待ち) へ移した |
| 2026-12-05 16:33 | 追加の Q の回答の記録 | Q-022 C、Q-023 A、Q-024 B (補足あり)、Q-025 B、Q-026 B、Q-027 B、Q-028 A。修正の段階の最終仕様を先に作成する |
| 2026-12-05 16:50 | 追加の回答の検証 | Q-022 から Q-028 を簡易 ADR に反映 (LADR-006 と LADR-007 を補足、LADR-008 と LADR-009 を追加)。Q-024 の調査で、cplat の公開関数の不足を 3 件確かめ、残課題一覧 (`261205-process-orchestration-sample-backlog-phase3-backlog.md`) を作成して BL-001 から BL-003 に記録 |
| 2026-12-05 17:05 | 第 1 ゲートの通過 | 全 Q が解決済みで、修正の段階に残懸念がないことを確認。検討用 Markdown の合意版は版 4 |
| 2026-12-05 17:12 | 最終仕様の作成と作業 WBS の見直し | 修正の段階の最終仕様 (`261205-process-orchestration-sample-backlog-phase3-design.md`) を作成。作業 WBS を、修正の段階 (項目 3 から 5) と移設の段階 (項目 6 から 8) に分けた。修正の段階で `framework/testfw` に mock を 2 つ追加することが分かり、並行する案件との関係に反映。対策元の BL-003、BL-007、BL-008、BL-009、BL-010 を「対応中」に更新。第 2 ゲート (修正の段階) の承認待ち |
| 2026-12-05 23:50 | 最終仕様の監査と追加の Q | ユーザーの指示「自明なもののみ承認時に扱えます。Q の作成を」を受け、修正の段階の最終仕様の案を監査。回答から一意に決まらない判断を 4 件見つけ、Q-029 (メモリの確保の関数を置き換える時期)、Q-030 (完了通知の投入の失敗を注入する手段)、Q-031 (名前付きパイプで版の不一致の応答を届ける方法)、Q-032 (成果物の承認の単位) として追記し、検討用 Markdown を版 5 にした。最終仕様の該当箇所に、未決定の注記を付けた。案件 porter-test-diagnostics が `ipcUnitTest.cc` を 3 本に分割することを、最終仕様の並行する案件との関係に反映。移設の段階だけに関わる未決の判断は、作業 WBS の 6.1 に一覧で残した |
| 2026-12-06 11:31 | 追加の Q の回答の記録 | 追加の Q 4 件の回答を記録した。簡易 ADR と最終仕様へ反映する |
| 2026-12-06 11:55 | 回答の反映と作業 WBS の見直し | Q-029 から Q-032 の回答を簡易 ADR (LADR-001、LADR-004、LADR-007、LADR-008 に追記) と最終仕様に反映した。最終仕様に F6 (メモリの確保の関数の置き換え) と受入条件 AC-20、AC-21 を加え、未決定の注記を解消した。作業 WBS は、F6 を修正の段階の 4.6 に加え、修正の段階の成果物の承認 (旧項目 5) を除いて、移設の段階を項目 5 と 6、案件全体の成果物の承認を項目 7 に改めた。反映の後の点検で、自明でない判断は見つからず、追加の Q はない。第 2 ゲート (修正の段階) の承認待ち |
| 2026-12-07 08:25 | 最終仕様の承認 (第 2 ゲート) | ユーザーが対話で、承認待ちの案件をすべて承認した (「承認待ちの案件をすべて承認します。Windows, wsl で分担して順次進めてください」)。統括 (WSL 側の c-mod-wsl) が作業順を立て、委譲先と Windows 側のセッション (c-mod-win) と連携して進める |
| 2026-12-08 00:51 | 移設の段階の確認項目の追加 | 移設の事前の調査 (作業 5.1。委譲先 kiro-cli の claude-opus-5.5、調べるだけ) の結果から、Q-033 から Q-048 を追加 (下書きは agy、統括が事実とリンクを確認し、Q-039 の推奨を B に改めた)。検討用 Markdown の版を 6 に更新。回答は、ほかの案件の成果物の提示とあわせて受ける |
| 2026-12-08 05:55 | 回答の反映と追加の Q | Q-033 から Q-048 の回答を検証。14 件を解決済みにし、簡易 ADR (LADR-005 から 008) へ反映。Q-046 は補足の案 (`include_internal/cplat_ipc_internal.h` と `include_internal/cplat_ipc/`) を、cplat 本体の内部ヘッダーの配置と同じ形のため妥当と判断して採用。Q-042 (A: BL-001 を解消) と Q-047 (A: 3 件とも残課題) は BL-001 の扱いが食い違うため未解決とし、[Q-049](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-049-bl-001-を移設の段階で解消するか) を追加。検討用 Markdown の版を 7 に更新 |
| 2026-12-08 06:05 | 回答の反映 (Q-049) | [Q-049](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-049-bl-001-を移設の段階で解消するか) の回答 (A: BL-001 を移設の段階で解消) により、Q-042 と Q-047 も解決済みにし、LADR-008 に反映。移設の段階の質問はすべて解決済み。検討用 Markdown の版を 8 に更新 |
| 2026-12-08 08:40 | 確認項目の追加 (移設の段階の最終仕様の未確認の事項) | 移設の段階の最終仕様の下書き (作業 5.2。委譲先 kiro-cli の claude-opus-5.5) で、決定から一意に決まらない 7 点が挙がったため、Q-050 から Q-056 を追加 (下書きは agy、統括が事実とリンクを確認し、Q-055 に「移設の段階で内部の `wait_deadline.h` も統合する」案を加えて推奨とした)。検討用 Markdown の版を 9 に更新 |
| 2026-12-08 09:00 | 回答の反映と追加の Q | Q-050 から Q-056 の回答を検証し、解決済みにした。Q-056 の補足 (先例を参照して判断) は、現在のテストが既定の名前空間を明示していることと、cplat のテストが実在する名前を使っていることを確かめ、案 A のとおりとした。Q-055 の回答 (内部の期限計算も統合) を受け、時間幅 0 の扱いを [Q-057](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-057-期限の計算の統合での時間幅-0-の扱い) として追加。検討用 Markdown の版を 10 に更新 |
| 2026-12-08 10:18 | 確認項目の追加 (統合の形とミリ秒の上限) | Q-050 から Q-056 の決定の最終仕様への反映 (委譲先 kiro-cli の claude-opus-5.5) で、Q-055 の統合の形と、呼び出し元ごとのミリ秒の上限が決定から一意に決まらないと分かったため、[Q-058](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-058-内部の期限の計算を統合する形) と [Q-059](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-059-待機のミリ秒の上限を呼び出し元ごとに変える方法) を追加。[Q-057](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-057-期限の計算の統合での時間幅-0-の扱い) の Context のファイル数 (31) を、実際に使う libsrc の 8 ファイルに訂正し、案 A で公開の型に「待たない」印のメンバーが加わることを追記。検討用 Markdown の版を 11 に更新 |
| 2026-12-08 10:54 | 回答の反映 | Q-057 (A: 時間幅 0 は時計を読まず「待たない」)、Q-058 (B: wait_deadline.h を削除し公開関数へ直接置き換える)、Q-059 (A: 公開関数は INT32_MAX で飽和、小さい上限は呼び出し元で比べる) の回答を検証し、解決済みにした。LADR-008 に反映し、最終仕様の仕上げに進む |
| 2026-12-08 12:41 | 第 2 ゲートの通過 (移設の段階) | ユーザーが対話で移設の段階の最終仕様を承認した。作業 WBS の項目 6 を、最終仕様の「作業の順序」(移設の段階) に合わせて 6.1 から 6.11 に見直した |
| 2026-12-08 20:09 | 確認項目の追加 (BL-014 と BL-015 の解消) | ユーザーから、移設の段階の M5 で摘出した BL-014 と BL-015 をこの作業で解消できないかとの指示を受け、解消の方法を [Q-060](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-060-bl-014-の-ipc_endpointc-の単体テストの置き方) と [Q-061](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-061-bl-015-の-ws2_32-のリンクの指定の整理の範囲) として追加。検討用 Markdown の版を 12 に更新 |
| 2026-12-08 20:13 | 回答の反映 (Q-060、Q-061) | 対話での回答 (Q-060 は A、Q-061 は B。どちらも推奨) を記録して解決済みにし、簡易 ADR の LADR-010 に記録。最終仕様に BL-014 と BL-015 の解消を加え (M5 の追加の小節と AC-47)、作業 WBS に 6.12 を追加 |
| 2026-12-09 06:26 | 第 3 ゲートの通過 | 全案件の一括提示に対し、ユーザーが対話で「承認」と回答した。未確認の事項と未達の項目は、提示した扱い (残課題一覧) のまま受け入れた |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
