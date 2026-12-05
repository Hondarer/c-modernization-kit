<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-05 09:34:09 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧 `261130-process-orchestration-sample-remaining-backlog-backlog.md` (BL-003、BL-007、BL-008、BL-010。BL-009 は Q-012 の回答による)。削除されている場合があります。
下流文書: `261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)、`261205-process-orchestration-sample-backlog-phase3-design.md` (最終仕様)、`261205-process-orchestration-sample-backlog-phase3-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 全体管理

ファイル名: `261205-process-orchestration-sample-backlog-phase3-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261205-process-orchestration-sample-backlog-phase3-discussion.md`) に、決定事項は簡易 ADR (`261205-process-orchestration-sample-backlog-phase3-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261205-process-orchestration-sample-backlog-phase3

検討用 Markdown の版: 3

状態: 検討中

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前と完了直後にこの文書を更新します。決定事項は簡易 ADR に、見送り事項や範囲外の気付きは残課題一覧 (`261205-process-orchestration-sample-backlog-phase3-backlog.md`) に記録します。対策元の残課題一覧 (`261130-process-orchestration-sample-remaining-backlog-backlog.md`) の状態と経緯も、進行に応じて随時更新します。

項目 4 の作業対象は、検討用 Markdown の推奨案を前提にした、現時点の見込みです。Q&A の回答に応じて見直します。パスは `app/process-orchestration-sample/` からの相対パスです。

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- 🚫 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対策元の BL-003、BL-007、BL-008、BL-009、BL-010 の読解と、現行のコードでの行と事実の確認。対策元の状態の「検討中」への更新と継続案件の開始の記録は、統括が行う)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針) から [Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い)) の作成
    - 🚫 1.3. Q&A ターンごとのユーザー回答の受付と記録。停止理由: Q-001 から Q-017 は解決済み。Q-017 の回答 B (この案件で `cplat_ipc` へ移す) を受けて追加した [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序) から [Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲) の回答待ち ← **CURRENT**
    - ⏸️ 1.4. 回答に基づく前提・制約の検証、簡易 ADR (`261205-process-orchestration-sample-backlog-phase3-lightadr.md`) への決定事項の反映、WBS の見直し、対策元の残課題一覧への合意方針の反映
- ⏸️ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ⏸️ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ⏸️ 2.2. 方針・前提条件の合意確定
- ⏸️ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ⏸️ 3.1. `261205-process-orchestration-sample-backlog-phase3-design.md` の作成 (対策元の対象の項目の状態を「対応中」へ更新)
    - ⏸️ 3.2. 最終仕様における受入条件と整合性の確認
    - ⏸️ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート)
- ⏸️ 4. 承認された最終仕様に従った作業の実施
    - ⏸️ 4.1. テストのリンクの構成の変更 (BL-007。`test/makepart.mk` と、各テストの `makepart.mk`)。ほかの項目のテストの追加より先に行う
    - ⏸️ 4.2. 名前付きパイプの受け付けの再開の回復 (BL-003。`prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c`、`test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/`)
    - ⏸️ 4.3. 接続相手の確認が使えない場合の結果コードと診断 (BL-008。`prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c`、`test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/`、`prod/include/process_orchestration/ipc.h`)
    - ⏸️ 4.4. 版の不一致の応答の後の閉じ方の変更 (BL-010。`prod/include_internal/process_orchestration/ipc_transport.h`、`prod/libsrc/process_orchestration/ipc/ipc_server.c`、3 つのトランスポートのソース、`test/src/libprocess_orchestrationTest/ipcUnitTest/` と `ipcServerTest/`)
    - ⏸️ 4.5. 機能仕様と検証手順書の更新 (`docs/functional-spec/ipc.md` の「前提と制約」、`docs/verification-guide.md`)
    - ⏸️ 4.6. 単体テストの条件網羅の充足 (BL-009。[Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲) の回答で含める場合だけ。Linux で計測できる 4 つのテストのディレクトリ)
    - ⏸️ 4.7. 正本ドキュメントおよびコード コメントへの永続的知見の反映
    - ⏸️ 4.8. Linux の局所ビルドと局所テスト、`.warn` の確認、機械的検証 (`check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format`、`text_style_jp.py`)
    - ⏸️ 4.9. Windows の局所ビルドと局所テスト (Windows 側のセッションへの依頼、または CI)
    - ⏸️ 4.10. 受入条件への適合確認
    - ⏸️ 4.11. 簡易 ADR の最終確認
    - ⏸️ 4.12. 残課題一覧 (`261205-process-orchestration-sample-backlog-phase3-backlog.md`) の再構築と整理 (対策元の BL-004、BL-005 と、今回対処しない項目の転記、対策元の最終状態の確定)
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 対話セッションにおける成果物の承認の受付

## 対象と参照資料

対象成果物: 未確定 (Q&A の回答で確定します)。見込みは、作業 WBS の項目 4 のとおりです。

今回の対象範囲: 対策元 `261130-process-orchestration-sample-remaining-backlog-backlog.md` の、次の項目です。

Table: 対策元の項目と扱い

| 項目 | 題名 | 扱い | 関連 Q |
| --- | --- | --- | --- |
| BL-003 | 名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない | 対象 | Q-001、Q-002、Q-003 |
| BL-007 | テスト全体の LIBS が cplat のインポート ライブラリを加える | 対象 | Q-004、Q-005 |
| BL-008 | Windows の AF_UNIX の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される | 対象 | Q-006、Q-007、Q-008、Q-009 |
| BL-010 | 版の不一致の応答の後に未読のデータを残して閉じると Windows で応答が失われる場合がある | 対象 | Q-010、Q-011 |
| BL-009 | 新設した単体テストのディレクトリで条件網羅 (C2) を満たしていない | 範囲に含めるかを確認 | Q-012、Q-013 |
| BL-004 | 共通サービス空間の実装と異ユーザーの実機検証 | 対象外。Windows の別の一般ユーザーと管理者権限が要り、現在の環境では検証できない | なし |
| BL-005 | cplat への汎用 IPC の統合 | 対象 (Q-017 の回答 B)。libcplat とは別の DLL `cplat_ipc` として cplat へ移す。BL-004 の確定の後に統合するという過去の決定を変更 | Q-014、Q-015、Q-016、Q-017 |

書き込み可能な検討文書: この文書、検討用 Markdown (`261205-process-orchestration-sample-backlog-phase3-discussion.md`)、簡易 ADR (`261205-process-orchestration-sample-backlog-phase3-lightadr.md`)

参照資料と版: ルート 6284ce14 (2026-12-05)。この app はルートのリポジトリに含まれます。依存するサブモジュールは `app/cplat` 797d22a3、`framework/makefw` 4102f3c、`framework/testfw` 7d70776 です。検討用 Markdown のパスは `app/process-orchestration-sample/` からの相対パスで、行番号はルート 6284ce14 の内容に対するものです。規範は `app/general/docs/coding-guideline.md`、`framework/testfw/docs/how-to-test.md`、`docs/functional-spec-guideline.md` です。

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

- この案件の書き込み先は、`app/process-orchestration-sample/` の中に限る見込みです (Q-005 で makefw の拡張を選ぶ場合を除く)。`app/cplat` の案件 `261204-managed-system` と `261205-systemd-live-verification`、makefw の案件 `261205-makefw-windows-long-path` とは、書き込み先が重なりません。
- テストは `libcplat` と `mock_cplat` をリンクします。並行する案件が cplat の `mock_cplat.h` を変更した場合は、cplat を作り直してから、この app をテストします。cplat の make とこの app の make は、直列に行います。
- この案件の中では、`ipc_server.c` を BL-010 と BL-009 が、`ipc_transport_pipe_windows.c` を BL-003 と BL-010 が変更するため、項目の間は直列に進めます。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 対策元の各項目の「本来あるべき姿」。利用者は IPC 層の利用側と保守者 |
| 範囲・境界 | 未解決 | [Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い)、[Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲)、[Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲) |
| 入力・根拠 | 未解決 | [Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) (古い版での実機の確認の有無)。そのほかは、対策元の残課題一覧と現行のコードで確認済み |
| 整合性・依存関係 | 未解決 | [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い) (既定のトランスポートの過去の決定との整合)、[Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段) と [Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) (公開 API の変更の有無)、[Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い) (規範の到達できない条件の扱い) |
| 実現性・例外 | 未解決 | [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針)、[Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード)、[Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式)、[Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) |
| 受入条件・検証 | 未解決 | [Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載)、[Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲)。Windows の検証の手段 (Windows 側のセッションまたは CI) は上の「自走の前提」のとおり。受入条件は最終仕様で確定する |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針) | 受け付けの再開に失敗した場合の回復の方針 | 解決済み | Q-002、Q-003 | 未反映 |
| [Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い) | 完了通知の投入の失敗の扱い | 解決済み | Q-001 | 未反映 |
| [Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段) | 受け付けの失敗を利用側へ知らせる手段 | 解決済み | Q-001 | 未反映 |
| [Q-004](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-004-mock-を使うテストと実ライブラリのリンクの構成) | mock を使うテストと実ライブラリのリンクの構成 | 解決済み | Q-005 | 未反映 |
| [Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲) | リンクの構成の変更の範囲 | 解決済み | Q-004 | 未反映 |
| [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い) | 接続相手の確認が使えない Windows の版での扱い | 解決済み | Q-007、Q-008、Q-009 | 未反映 |
| [Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載) | 対応する Windows の版の記載 | 解決済み | Q-006、Q-009 | 未反映 |
| [Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード) | 接続相手の確認の失敗の結果コード | 解決済み | Q-006 | 未反映 |
| [Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) | 古い Windows の版での実機確認 | 解決済み | Q-006、Q-007 | 未反映 |
| [Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式) | 版の不一致の応答を確実に届ける方式 | 解決済み | Q-011 | 未反映 |
| [Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) | 版の不一致の応答の後の読み捨ての期限 | 解決済み | Q-010 | 未反映 |
| [Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲) | 単体テストの条件網羅の充足の範囲 | 解決済み | Q-013 | 未反映 |
| [Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い) | 到達できない条件の扱い | 解決済み | Q-012 | 未反映 |
| [Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先) | 汎用 IPC を cplat へ移す際の格納先 | 解決済み | Q-015、Q-016、Q-017 | 未反映 |
| [Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲) | 別の DLL に収める範囲 | 解決済み | Q-014、Q-016 | 未反映 |
| [Q-016](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-016-別の-dll-の名前) | 別の DLL の名前 | 解決済み | Q-015 | 未反映 |
| [Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲) | この案件で扱う範囲 | 解決済み | Q-014 | 未反映 |
| [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序) | 移設と不具合の修正の順序 | 未回答 | Q-017、Q-020 | 未反映 |
| [Q-019](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-019-機能仕様の要件-id-と-uuid-の扱い) | 機能仕様の要件 ID と UUID の扱い | 未回答 | Q-020 | 未反映 |
| [Q-020](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-020-テストの分け方) | テストの分け方 | 未回答 | Q-018、Q-021 | 未反映 |
| [Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲) | Windows の検証の範囲 | 未回答 | Q-020 | 未反映 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261205-process-orchestration-sample-backlog-phase3-design.md` (未作成)

検討用 Markdown の合意版 (第 1 ゲート): 未確定 (残懸念なし確認時に確定)

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-05 08:55 | 案件の開始 | 次のイテレーションに向けて、統括の指示で全体管理文書と検討用 Markdown を先行して作成。実装の着手は、いまのイテレーションの完了後 |
| 2026-12-05 09:26 | 回答の記録と追加の Q | Q-001 から Q-013 の回答 (Q-003 と Q-008 を含め、すべて A または推奨の B) を記録し、解決済みとした。ユーザーの提案「このサブ機能は libcplat から分離し、libcplat_service などの別 DLL にしたほうがよい」を受け、Q-014 (格納先)、Q-015 (収める範囲)、Q-016 (名前)、Q-017 (この案件で扱う範囲) を追加し、検討用 Markdown を版 2 にした |
| 2026-12-05 09:34 | 提案の Q の回答と追加の Q | Q-014 A (別の DLL。補足: libsrc のサブフォルダーで別のコンポーネントにする)、Q-015 A (IPC だけ)、Q-016 A (`cplat_ipc`)、Q-017 B (この案件で移設まで行う。推奨は A) を記録。BL-005 を対象に加え、過去の決定 (BL-004 の後に統合) を変更。移設の未決の事項として Q-018 から Q-021 を追加し、検討用 Markdown を版 3 にした。cplat への書き込みは、案件 261204-managed-system とコミットの順序を調整する |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
