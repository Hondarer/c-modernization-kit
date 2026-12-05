<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-05 12:36:42 JST
最終更新エージェント: claude code (Fable 5.2) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 簡易 ADR

ファイル名: `261205-process-orchestration-sample-backlog-phase3-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

パスは、断りがない限り `app/process-orchestration-sample/` からの相対パスです。行番号は、ルート 5b6312c5 (2026-12-05) の内容で確かめたものです。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-名前付きパイプの受け付けの再開の失敗からの回復) | 名前付きパイプの受け付けの再開の失敗からの回復 | 2026-12-05 | [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針)、[Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い)、[Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段) |
| [LADR-002](#ladr-002-テストのリンクの構成) | テストのリンクの構成 | 2026-12-05 | [Q-004](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-004-mock-を使うテストと実ライブラリのリンクの構成)、[Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲) |
| [LADR-003](#ladr-003-接続相手の確認が使えない-windows-の版の扱い) | 接続相手の確認が使えない Windows の版の扱い | 2026-12-05 | [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い)、[Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載)、[Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード)、[Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) |
| [LADR-004](#ladr-004-版の不一致の応答の届け方) | 版の不一致の応答の届け方 | 2026-12-05 | [Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式)、[Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) |
| [LADR-005](#ladr-005-単体テストの条件網羅の充足の範囲) | 単体テストの条件網羅の充足の範囲 | 2026-12-05 | [Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲)、[Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い) |
| [LADR-006](#ladr-006-汎用-ipc-の-cplat_ipc-への移設) | 汎用 IPC の cplat_ipc への移設 | 2026-12-05 | [Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先)、[Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲)、[Q-016](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-016-別の-dll-の名前)、[Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲) |
| [LADR-007](#ladr-007-移設の進め方と検証の範囲) | 移設の進め方と検証の範囲 | 2026-12-05 | [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序)、[Q-019](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-019-機能仕様の要件-id-と-uuid-の扱い)、[Q-020](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-020-テストの分け方)、[Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲) |

## LADR-001 名前付きパイプの受け付けの再開の失敗からの回復

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

Windows の名前付きパイプのサーバーは、接続を 1 つ受け付けるたびに、次の接続のためのパイプのインスタンスを作り、受け付けを開始し直します。この開始に失敗しても戻り値を捨てるため、サーバーは動いたまま、以後の接続を受け付けません (対策元の BL-003)。回復の方式、同じ関数の中の別の未検査の失敗を範囲に含めるか、失敗を利用側へ知らせるかを決める必要がありました。

### 得られた事実

- 受け付けの再開の呼び出しは `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` の 797 行で、`start_async_accept` の戻り値を `(void)` で捨てています。`reactor_drain` の開始後 (`reactor->draining` が 0 でない場合) は再開しません。
- 同じ関数の `ERROR_PIPE_CONNECTED` の経路 (同 1062 行) は、`PostQueuedCompletionStatus` の戻り値を検査しません。この投入が失敗した場合に受け付けが止まることは、コードの読み取りからの推測で、実際の発生は未確認です。
- I/O スレッドは、`reactor_wait` を 100 ミリ秒の区切り (`k_idle_sweep_slice`) で繰り返し呼びます (`prod/libsrc/process_orchestration/ipc/ipc_server.c` の 640 行)。詳細エラーの受け取り先には `NULL` を渡します。
- IPC 層 (`ipc_server.c`、`ipc_transport_pipe_windows.c`) には、トレースやログを出力する経路がありません。公開ヘッダー `prod/include/process_orchestration/ipc.h` のサーバーのオプションは、エラーを通知するコールバックを持ちません。

### 決定

- リアクターに「受け付けが止まっている」状態を持たせ、次の `reactor_wait` の先頭で受け付けの再開を再試行します。既存の接続は維持します。`reactor_drain` の開始後は受け付けを再開しない、という既存の契約は維持します。
- `PostQueuedCompletionStatus` の失敗も、この案件の範囲に含めます。失敗を検査し、受け付けの再開の失敗と同じ回復の経路 (パイプを閉じ、受け付けが止まった状態として再試行する) で扱います。
- 受け付けの失敗は、利用側へ知らせません。公開 API は変えません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針) | A: 受け付けの停止を記録し、次の `reactor_wait` で再試行する。既存の接続は維持する (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い) | A: この案件に含め、受け付けの再開の失敗と同じ回復の経路で扱う (推奨) | なし | 決定を補足 (完了通知の投入の失敗を範囲に追加) |
| 2026-12-05 09:23 | [Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段) | A: 利用側へは知らせず、再試行による回復だけにする。公開 API は変えない (この Q に推奨はなし) | なし | 決定を補足 (通知の手段を追加しないことを追加) |

## LADR-002 テストのリンクの構成

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

Windows では `mock_cplat` の実装が弱リンクのため、cplat のインポート ライブラリを同時にリンクすると、cplat の関数がすべて DLL の実体へ解決され、mock を経由しません。テスト共通の設定がすべてのテストに実ライブラリを加えるため、mock を使うテストが個別に除いています (対策元の BL-007)。構成の改め方と、変更の範囲を決める必要がありました。

### 得られた事実

- `test/makepart.mk` の 2 行目が、すべてのテストに `LIBS += process_orchestration cplat` を加えます。
- `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/makepart.mk` だけが `mock_cplat` を使い、Windows で `LIBS := $(filter-out process_orchestration cplat,$(LIBS))` により除いています。
- テストのディレクトリは 9 個 (`libprocess_orchestrationTest` の 8 個と `integration/orchestrationE2ETest`) で、`makepart.mk` を持たないのは `ipcUnitTest` と `orchestrationE2ETest` の 2 個です。
- 対策元の着手前の調査では、makefw の `LIBS` の順序に誤りを示す根拠はありませんでした。

### 決定

- `test/makepart.mk` から実ライブラリ (`process_orchestration`、`cplat`) の指定を外し、実ライブラリが要るテストの `makepart.mk` で個別に指定します。`makepart.mk` を持たないテストには、`makepart.mk` を加えます。
- `ipcTransportPipeWindowsTest` の `ADD_SRCS` と `/DCPLAT_STATIC` は、役割が別のため維持します。
- 変更は、この app のテストの設定の中に限ります。makefw とほかの app は変更しません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-004](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-004-mock-を使うテストと実ライブラリのリンクの構成) | A: 共通の指定を外し、実ライブラリが要るテストごとに指定する (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲) | A: この app のテストの設定の中に限る (推奨) | なし | 決定を補足 (範囲をこの app に限定) |

## LADR-003 接続相手の確認が使えない Windows の版の扱い

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

Windows の既定のトランスポートは Unix ドメイン ソケットで、接続の両側が `SIO_AF_UNIX_GETPEERPID` で相手のユーザーを確かめます。この確認が使えない版では、既定のトランスポートの接続がすべて拒否されます (対策元の BL-008)。その場合の扱い、対応する版の記載、失敗の結果コード、古い版での実機の確認の要否を決める必要がありました。

### 得られた事実

- `verify_peer_user` は `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` の 1114 行にあり、`WSAIoctl` (同 1126 行) の失敗で `CPLAT_ERR_PERMISSION_DENIED` を返します。相手が別のユーザーだった場合も同じ結果コードです。
- サーバー側の呼び出し (同 946 行) は、詳細エラーの受け取り先に `NULL` を渡します。
- 機能仕様の「前提と制約」は「Windows 10 (1803 以降) または Windows 11 が必要です」と記載しています (`docs/functional-spec/ipc.md` の 105 行)。
- 実機で確認済みの版は 10.0.26300 だけです。公開の第三者の報告 ([WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676)) は、1903、1909、2004 で PID を取得できたことを示します。1803 と 1809 での可否、使えない版が実在するか、その版で `WSAIoctl` が返すエラー番号は、未確認です。
- 利用できる Windows は 10.0.26300 だけで、古い版の実機や仮想マシンはありません。

### 決定

- 確認が使えない場合の接続の拒否を維持します。既定のトランスポートは変えず、名前付きパイプへの自動の切り替えも行いません。名前付きパイプを明示的に指定する回避策を案内します。
- `SIO_AF_UNIX_GETPEERPID` の `WSAIoctl` のすべての失敗で、`CPLAT_ERR_UNSUPPORTED` を返します。相手が別のユーザーだった場合の `CPLAT_ERR_PERMISSION_DENIED` と区別します。一時的な失敗も `CPLAT_ERR_UNSUPPORTED` になることを、結果コードの説明に明記します。
- 機能仕様には、対象を Windows 10 (1903 以降) または Windows 11 とし、実機で確認した版 (10.0.26300)、公開の報告による確認 (1903、1909、2004)、未確認の版 (1803、1809) を分けて記載します。
- 古い版での実機の確認は行わず、未確認と明記して進めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い) | A: 拒否を維持し、診断と手動の回避策の案内を整える (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載) | A: 1903 以降を対象とし、実機の確認、公開の報告、未確認の版を分けて記載する (推奨) | なし | 決定を補足 (版の記載を追加) |
| 2026-12-05 09:23 | [Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード) | B: `WSAIoctl` のすべての失敗で `CPLAT_ERR_UNSUPPORTED` にする (推奨) | なし | 決定を補足 (結果コードを追加) |
| 2026-12-05 09:23 | [Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) | A: 実機の確認は行わず、未確認と明記して進める (推奨) | なし | 決定を補足 (実機の確認を行わないことを追加) |

## LADR-004 版の不一致の応答の届け方

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

サーバーは、版だけが異なる要求に「版の不一致」の応答を 1 つ返し、要求の残りを読まずに接続を閉じます。Windows のソケットは、未読のデータを残して閉じると接続のリセットになり、先に送った応答が相手で失われる場合があります (対策元の BL-010)。対策の方式と、応答の後に受信を読み捨てる時間の上限を決める必要がありました。

### 得られた事実

- 版の不一致の応答は `prod/libsrc/process_orchestration/ipc/ipc_server.c` の 829 行から 843 行で、先頭の 8 バイト (`POS_IPC_FRAME_PREFIX_SIZE`) を読んだ時点で返します。要求の残りは未読で残ります。
- 同じ原因の別の経路 (ペイロードの確保の失敗) は、Windows の CI (run 46913374712) でテストが失敗し、読み捨ててから応答する形に修正済みです。版の不一致の経路は、相手の版のヘッダーを信頼できないため、読み捨てる量を決められません。
- 版の不一致のテスト (`IpcLinuxRawTest.VersionMismatchIsReportedThenClosed`) は Linux だけで、Windows での失敗は観測していません。名前付きパイプで同じ事象が起きるかは未確認です。
- トランスポートの操作の表 (`prod/include_internal/process_orchestration/ipc_transport.h`) には、送信側だけを閉じる操作がありません。
- サーバーには、1 要求の送受信の期限 `io_timeout` (既定 5 秒) があり、超えた接続は I/O スレッドの見回りで閉じられます。
- 未読のデータを残して閉じた場合の動作の根拠は、[RFC 2525 の 2.17](https://www.rfc-editor.org/rfc/rfc2525#section-2.17) と [Graceful Shutdown, Linger Options, and Socket Closure](https://learn.microsoft.com/en-us/windows/win32/winsock/graceful-shutdown-linger-options-and-socket-closure-2) です。

### 決定

- 版の不一致の応答の後に、送信側だけを閉じ、相手が閉じるか期限が来るまで受信を読み捨ててから、接続を閉じます。
- トランスポートの操作の表に、送信側を閉じる操作を追加し、3 つのトランスポート (Linux の Unix ドメイン ソケット、Windows の Unix ドメイン ソケット、名前付きパイプ) に実装します。
- 読み捨ての期限は、既存の `io_timeout` を使います。新しい設定と公開 API の変更は加えません。
- Windows の版の不一致のテストを加えて確かめます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式) | A: 応答の後に送信側を閉じ、期限付きで読み捨ててから閉じる。3 つのトランスポートに実装する (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) | A: 既存の `io_timeout` を使う (推奨) | なし | 決定を補足 (読み捨ての期限を追加) |

## LADR-005 単体テストの条件網羅の充足の範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

前の案件で新設または分割した 7 つの単体テストのディレクトリは、対象のソースの全体の条件網羅 (C2) を満たしていません (対策元の BL-009)。この案件の範囲に含めるかと、テストから到達できない条件の扱いを決める必要がありました。

### 得られた事実

- 2026-12-02 の Linux の計測の未到達の分岐は、`ipcServerTest` が 251 のうち 105、`ipcClientTest` が 90 のうち 84、`orchestratorClientTest` が 95 のうち 77、`ipcTransportUnixLinuxTest` が 212 のうち 128 です (対策元の着手前の調査)。この案件の検討では、計測をやり直していません。
- 条件網羅の計測の正本は、Linux の gcov と gcovr です。Windows の OpenCppCoverage は行の網羅だけのため、Windows 専用の 3 つ (`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`) は、実測で完了を判定する手段がありません。
- `framework/testfw/docs/how-to-test.md` の「到達できない条件への対処」は、inject、mock の順に試し、それでも到達できない条件は理由をテスト コードのコメントに残すと定めています。

### 決定

- Linux で計測できる 4 つ (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`) の条件網羅を、この案件で充足します。Windows 専用の 3 つは、残課題に残します。
- 到達できない条件が見つかった場合は、製品のソースを変えず、条件ごとに理由を確かめて、規範の定める場所に記録します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲) | A: Linux で計測できる 4 つを充足し、Windows 専用の 3 つは残課題に残す (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い) | A: 製品のソースは変えず、理由を確かめて記録する (推奨) | なし | 決定を補足 (到達できない条件の扱いを追加) |

## LADR-006 汎用 IPC の cplat_ipc への移設

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

汎用 IPC 層 (`pos_ipc_*`) を cplat へ移す件 (対策元の BL-005) は、共通サービス空間 (対策元の BL-004) の API の確定の後に libcplat へ統合すると、過去の案件で決まっていました。2026-12-05 に、ユーザーから「このサブ機能は、libcplat から分離し、libcplat_service などの別 DLL にしたほうが何かと良い」という提案があり、格納先、収める範囲、名前、この案件で扱うかを決める必要がありました。

### 得られた事実

- 汎用 IPC は、この app の静的ライブラリ `libprocess_orchestration` の中の `prod/libsrc/process_orchestration/ipc/` にあります (`.c` が 9 ファイル)。同じライブラリに、オーケストレーターの部分 (`orchestrator/` の 2 ファイル) があります。
- IPC のソースとヘッダーが取り込む cplat のヘッダーは、すべて公開ヘッダー (`cplat/base`、`cplat/clock`、`cplat/crt`、`cplat/net/byteorder.h`、`cplat/sync`、`cplat/win32`) です。cplat の内部ヘッダー (`app/cplat/prod/include_internal/`) には依存していません。
- libcplat は 1 つの共有ライブラリです (`app/cplat/prod/libsrc/cplat/`。Windows は `CPLAT_EXPORTS` の DLL、Linux は `exports.map` で公開シンボルを限定)。`app/cplat/prod/libsrc/makelocal.mk` の `SUBDIRS` には、`cplat` と `cplat_eventlog_messages` があります。
- cplat のサービスの機能 (`app/cplat/prod/libsrc/cplat/service/`) は、cplat の内部ヘッダーに依存しています。
- 現在の IPC の公開関数は 9 個で、接頭辞は `pos_ipc_*`、公開ヘッダーは `prod/include/process_orchestration/ipc.h` です。

### 決定

- 汎用 IPC を、cplat のリポジトリの中の、libcplat とは別の DLL へ移します。cplat の `prod/libsrc/` のサブフォルダーとして、別のコンポーネントにします。
- 別の DLL には、汎用 IPC だけを収めます。cplat のサービスの機能は libcplat に残し、オーケストレーターはこの app に残します。
- ライブラリの名前は `cplat_ipc` (`libcplat_ipc.so`、`cplat_ipc.dll`)、公開 API の接頭辞は `cplat_ipc_*`、公開ヘッダーは `cplat/ipc/ipc.h` とします。
- 移設は、この案件で行います。共通サービス空間 (対策元の BL-004) の確定の後に統合するという過去の決定 (`261130-process-orchestration-sample-remaining-backlog-discussion.md` の Q-002 の回答 A) を変更します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:26 | 対話での提案 ([Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先) の Context に転記) | 選択なし (提案) | 「このサブ機能は、libcplat から分離し、libcplat_service などの別 DLL にしたほうが何かと良い」 | 提案を Q-014 から Q-017 に分けて確認 |
| 2026-12-05 09:32 | [Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先) | A: cplat のリポジトリの中の、libcplat とは別の DLL にする (推奨) | 「libsrc のサブフォルダーはサポート済みであり、抽象化ではあるが、ややアプリケーション寄りの ipc は別のコンポーネントにしておいたほうがよいだろう。」 | 新規に決定 |
| 2026-12-05 09:32 | [Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲) | A: 汎用 IPC だけを収める (推奨) | なし | 決定を補足 (収める範囲を追加) |
| 2026-12-05 09:32 | [Q-016](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-016-別の-dll-の名前) | A: `cplat_ipc` (接頭辞 `cplat_ipc_*`、ヘッダー `cplat/ipc/ipc.h`) にする (推奨) | なし | 決定を補足 (名前を追加) |
| 2026-12-05 09:32 | [Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲) | B: この案件で、別の DLL への移設まで行う (推奨は A: この案件では移設せず、方針を改めるだけにする) | なし | 決定を補足 (この案件で移設すること、過去の決定の変更を追加) |

## LADR-007 移設の進め方と検証の範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

この案件で汎用 IPC を `cplat_ipc` へ移すと決まったため、不具合の修正との順序、機能仕様の要件 ID と UUID の扱い、テストの移し方、移設の後の Windows の検証の範囲を決める必要がありました。

### 得られた事実

- 不具合の修正の対象の 3 ファイル (`ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_windows.c`) は、すべて移設の対象です。
- IPC の要件は `docs/functional-spec/ipc.md` にあります。cplat の機能仕様は `app/cplat/docs/functional-spec/` に、機能のカテゴリごとのファイルがあります。cplat の要件 ID は `CPLAT-<CATEGORY>-<TYPE>-NNN` の形式で、カテゴリはファイル名と一対一で対応します (`app/cplat/docs/functional-spec-guideline.md`)。
- この app の `test/src/libprocess_orchestrationTest/` には、IPC のテストが 7 ディレクトリ (`ipcClientTest`、`ipcServerTest`、`ipcTransportPipeWindowsTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcUnitTest`、`ipcWinSecurityTest`) と、オーケストレーターのテスト (`orchestratorClientTest`) があります。結合テストは `test/src/integration/` にあります。
- cplat の単体テストは `app/cplat/test/src/libcplatTest/` にあり、公開シンボルの確認は `libcplatTest/exportTest` です。
- cplat の Windows の全体テストは、約 2 時間かかります。IPC の Windows のテストは、WSL ではコンパイルできません。

### 決定

- 先に、この app の中で不具合を直し、テストの合格を確かめます。その後に、振る舞いを変えずに `cplat_ipc` へ移します。
- 全体としては cplat であり、カテゴリ ipc だけが cplat のサブ DLL である、という概念で扱います。
- 機能仕様の要件 ID と UUID は、cplat の側で新しく採番します。この app の仕様は、cplat の仕様を参照する形にします。
- IPC のテストの 7 ディレクトリを cplat の `test/src/libcplat_ipcTest/` へ移し、`cplat_ipc` の公開シンボルの確認を加えます。この app には、`orchestratorClientTest` と結合テストを残します。
- 移設の後の Windows の検証は、Windows 側のセッションで、`cplat_ipc` のテスト、cplat の `exportTest`、この app のテストだけを実行します。libcplat の全体テストは CI に任せます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:38 | [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序) | A: 先に、この app の中で不具合を直し、その後に振る舞いを変えずに移す (推奨) | なし | 新規に決定 |
| 2026-12-05 09:38 | [Q-019](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-019-機能仕様の要件-id-と-uuid-の扱い) | A: cplat の側で新しく採番し、この app の仕様は cplat の仕様を参照する (推奨) | 「全体としては cplat であり、カテゴリ ipc のみ cplat のサブ DLL である。という概念で扱うこと。」 | 決定を補足 (要件 ID と UUID の扱い、cplat のカテゴリとして扱う概念を追加) |
| 2026-12-05 09:38 | [Q-020](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-020-テストの分け方) | A: IPC のテストを cplat の `libcplat_ipcTest` へ移し、この app にはオーケストレーターと結合のテストを残す (推奨) | なし | 決定を補足 (テストの分け方を追加) |
| 2026-12-05 09:38 | [Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲) | A: `cplat_ipc` のテスト、`exportTest`、この app のテストだけを実行し、全体は CI に任せる (推奨) | なし | 決定を補足 (Windows の検証の範囲を追加) |
