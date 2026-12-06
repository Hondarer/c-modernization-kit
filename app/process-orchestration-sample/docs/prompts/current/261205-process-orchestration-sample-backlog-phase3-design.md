<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-06 11:55:00 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 最終仕様

ファイル名: `261205-process-orchestration-sample-backlog-phase3-design.md`

この文書は、案件の 2 つの段階のうち「修正の段階」の最終仕様です。「移設の段階」の最終仕様は、この文書の範囲外で、後で作成して別に承認を受けます。成果物の承認 (第 3 ゲート) は、段階ごとには受けず、移設の段階の完了時に案件全体について 1 回だけ受けます (検討用 Markdown の確認項目 Q-032 の回答)。

パスは、断りがない限り `app/process-orchestration-sample/` からの相対パスです。行番号は、ルート 71e500cb、`app/cplat` 55a19892、`framework/testfw` の同時点の内容で確かめたものです。

## 目的

汎用の同期要求応答 IPC 層 (`pos_ipc_*`) に残る不具合と、テストの構成の問題を解消します。

- Windows の名前付きパイプのサーバーが、次の接続の受け付けの開始に失敗しても、以後の接続を受け付けられるようにします。
- mock を使うテストが、テスト共通の設定から実ライブラリを除かなくても、mock を経由するようにします。
- Windows の Unix ドメイン ソケットで接続相手を確認できない場合に、利用者が原因と回避策を特定できるようにします。
- 版の不一致の応答が、OS によらずクライアントへ届くようにします。
- 汎用 IPC のメモリの確保の関数を、cplat の規範の関数 (`cplat_*`) へ置き換えます。
- Linux で計測できる単体テストの条件網羅 (C2) を充足します。

これらを終えた状態を、汎用 IPC を cplat の別の DLL `cplat_ipc` へ移す作業 (移設の段階) の出発点にします。

## 対象と範囲

### この最終仕様の対象 (修正の段階)

Table: 修正の段階の対象

| 項目 | 内容 | 対策元の課題 |
| --- | --- | --- |
| F1 | テストのリンクの構成の変更 | BL-007 |
| F2 | 名前付きパイプの受け付けの再開の失敗からの回復 | BL-003 |
| F3 | 接続相手を確認できない場合の結果コードと案内 | BL-008 |
| F4 | 版の不一致の応答の後の閉じ方の変更 | BL-010 |
| F5 | Linux で計測できる 4 つの単体テストの条件網羅の充足 | BL-009 |
| F6 | 汎用 IPC のメモリの確保の関数の `cplat_*` への置き換え | BL-005 の移設の前提 (簡易 ADR の LADR-008) |

対策元は `261130-process-orchestration-sample-remaining-backlog-backlog.md` です。

書き込み先は、`app/process-orchestration-sample/` と、サブモジュール `framework/testfw` (OS の API の mock の追加) です。サブモジュール `app/cplat` には書き込みません。

### 対象外

- **移設の段階**: 汎用 IPC の `cplat_ipc` への移設 (対策元の BL-005) は、この最終仕様の範囲外です。後で、この文書に移設の段階の仕様を追記し、あらためて承認を受けます (最終仕様の文書は、検討 ID ごとに 1 つのためです)。次の作業は、移設の段階に含めます。
    - cplat の公開関数で置き換えられる処理の置き換え。
    - 公開関数の改名 (`cplat_ipc_*`)、呼び出し規約の変更、機能仕様の要件 ID の採番、テストの移設、`mock_cplat_ipc` の新設、実行時の配置。
- **共通サービス空間** (対策元の BL-004): 対象外です。
- **Windows 専用の 3 つの単体テストの条件網羅** (`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`): 対象外です。実測で完了を判定する手段がないため、残課題に残します。
- **古い Windows の版 (1803、1809 など) での実機の確認**: 行いません。未確認と明記します。
- **公開 API の変更**: `prod/include/process_orchestration/ipc.h` の関数と型のシグネチャは変えません。変更は Doxygen コメントだけです。
- **makefw とほかの app の変更**: 行いません。

## 仕様

### F1 テストのリンクの構成の変更

テスト共通の設定から実ライブラリの指定を外し、実ライブラリが要るテストが自分で指定します。

- `test/makepart.mk` の `LIBS += process_orchestration cplat` (2 行) を削除します。Windows の `LIBS += ws2_32` は残します。
- 実ライブラリを使う 8 つのテストのディレクトリの `makepart.mk` に、`LIBS += process_orchestration cplat` を加えます。
    - 既存の `makepart.mk` へ追記: `test/src/libprocess_orchestrationTest/ipcClientTest`、`ipcServerTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`、`orchestratorClientTest`
    - `makepart.mk` を新設: `test/src/libprocess_orchestrationTest/ipcUnitTest`、`test/src/integration/orchestrationE2ETest`
- `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/makepart.mk` から、Windows の `LIBS := $(filter-out process_orchestration cplat,$(LIBS))` と、その説明のコメントのうち除外に関する部分を削除します。Windows 以外では、現在と同じ実ライブラリをリンクします。`ADD_SRCS` と `/DCPLAT_STATIC` は維持します。
- 各テストのリンクの順序は、現在と同じ (実ライブラリ、`ws2_32`、mock の順) を保ちます。
- 実ライブラリの指定を忘れたテストは、リンクの失敗として検出されます。

### F2 名前付きパイプの受け付けの再開の失敗からの回復

対象は `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` です。

- リアクター (`struct pos_ipc_transport_reactor`、64 行) に、受け付けが止まっていることを表す状態を 1 つ加えます。既存の `pad` を置き換え、構造体の大きさは変えません。
- 接続を受け付けた後の再開 (797 行) で `start_async_accept` が失敗した場合は、戻り値を捨てずに、受け付けが止まっている状態にします。
- `start_async_accept` (1028 行) の `ERROR_PIPE_CONNECTED` の経路 (1062 行) で、`PostQueuedCompletionStatus` の戻り値を検査します。失敗した場合は、`ConnectNamedPipe` の失敗の経路と同じ後始末 (パイプを閉じ、`accept_pipe` を無効にし、`accept_pending` を 0 にする) を行い、エラーを返します。
- `pipe_win_reactor_wait` (722 行) の先頭で、受け付けが止まっていて、`reactor_drain` を開始していない場合は、`start_async_accept` を呼んで再開を試みます。成功した場合は、止まっている状態を解除します。失敗した場合は、状態を保ったまま、通常の待機へ進みます。
- 再試行の間隔は、I/O スレッドが `reactor_wait` を呼ぶ区切り (100 ミリ秒以下) です。専用のタイマーは設けません。
- 既存の接続と、処理中の要求は維持します。
- `reactor_drain` の開始後は、受け付けを再開しません (既存の契約を維持)。受け付けが止まっている状態では `accept_pending` が 0 のため、`reactor_drain` は受け付けの完了通知を待ちません。
- 受け付けの失敗は、利用側へ通知しません。失敗が続く間、クライアントは接続の期限切れとして観測します。

テストは `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/` に加えます。

- パイプのインスタンスの作成の失敗は、`mock_cplat` の `CreateNamedPipeU` で注入します。
- `ERROR_PIPE_CONNECTED` と `PostQueuedCompletionStatus` の失敗は、testfw の `mock_windows` に `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加して注入します (確認項目 Q-030 の回答)。いまの testfw に、この 2 つの mock はありません。

### F3 接続相手を確認できない場合の結果コードと案内

対象は `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` の `verify_peer_user` (1114 行) です。

- `SIO_AF_UNIX_GETPEERPID` の `WSAIoctl` (1126 行) が失敗した場合は、エラー番号によらず `CPLAT_ERR_UNSUPPORTED` を返します。詳細エラーには、現在と同じく WSA のエラー番号を残します。
- 相手のプロセスが別のユーザーだった場合は、現在と同じ `CPLAT_ERR_PERMISSION_DENIED` を返します。
- どちらの場合も、接続は拒否します。既定のトランスポートは変えず、名前付きパイプへの自動の切り替えは行いません。
- サーバー側 (946 行) は、現在と同じく、確認できなかった接続を閉じて次の受け付けへ進みます。

Table: 接続相手の確認の結果とクライアントから見た結果コード

| 確認の結果 | 結果コード | 接続 |
| --- | --- | --- |
| 相手のユーザーが自身と同じ | `CPLAT_OK` | 確立 |
| 相手のユーザーを調べた結果、別のユーザーだった | `CPLAT_ERR_PERMISSION_DENIED` | 拒否 |
| 相手のユーザーを調べられなかった (`WSAIoctl` の失敗) | `CPLAT_ERR_UNSUPPORTED` | 拒否 |

> [!IMPORTANT]
> 資源の不足などの一時的な失敗も `CPLAT_ERR_UNSUPPORTED` になります。確認が使えない Windows の版が実在するかと、その版が返すエラー番号は未確認のため、エラー番号による区別は行いません。

文書は次のとおり更新します。

- `prod/include/process_orchestration/ipc.h`: `pos_ipc_call` と `pos_ipc_client_open` の Doxygen コメントに、接続相手を確認できない場合の `CPLAT_ERR_UNSUPPORTED` と、一時的な失敗も含むこと、名前付きパイプを明示的に指定する回避策を記載します。
- `docs/functional-spec/ipc.md` の「前提と制約」の 105 行を、次の内容に置き換えます。
    - Windows で Unix ドメイン ソケットを使用する場合は、接続相手の確認に対応する Windows 10 (1903 以降) または Windows 11 が必要であること。
    - 実機で確認した版は Windows 11 の 10.0.26300 であり、1903、1909、2004 は公開の報告による確認、1803 と 1809 は未確認であること。
    - 接続相手を確認できない版では接続を拒否するため、名前付きパイプを明示的に指定すること。
- `docs/verification-guide.md` の「Windows の AF_UNIX の接続相手の確認」に、確認が使えない場合の結果コードと、古い版が未確認であることを追記します。

テストは `test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/` で、testfw の `mock_winsock` の `WSAIoctl` で失敗を注入します。`WSAIoctl` の失敗を扱う既存のテストの期待値は、新しい結果コードに合わせて変更します。

### F4 版の不一致の応答の後の閉じ方の変更

- トランスポートの操作の表 (`prod/include_internal/process_orchestration/ipc_transport.h` の `pos_ipc_transport_ops`、102 行) に、接続の送信側だけを閉じる操作を 1 つ追加します。受信側は開いたままにします。

Table: 送信側を閉じる操作のトランスポートごとの実装

| トランスポート | ソース | 実装 |
| --- | --- | --- |
| Linux の Unix ドメイン ソケット | `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c` | ソケットの送信側の `shutdown` |
| Windows の Unix ドメイン ソケット | `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` | ソケットの送信側の `shutdown` |
| Windows の名前付きパイプ | `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` | 何もせずに成功を返す。OS に送信側だけを閉じる操作がないため、読み捨てだけを行う (確認項目 Q-031 の回答)。`FlushFileBuffers` による相手の読み取りの待機は、I/O スレッドを止めるため行わない |

- サーバー (`prod/libsrc/process_orchestration/ipc/ipc_server.c`) は、版だけが異なる要求 (829 行から 843 行) に版の不一致の応答を返した後、接続をすぐに閉じず、次のとおり扱います。
    1. 送信側を閉じます。
    2. 接続を「読み捨て中」の状態にし、受信したデータを解釈せずに捨てます。処理スレッドへは渡しません。
    3. 相手が接続を閉じたこと、または受信の失敗を検出した時点で、接続を閉じてスロットを解放します。
    4. 相手が閉じない場合は、要求の受信の開始から `io_timeout` (既定 5 秒) が過ぎた時点で、既存の見回り (`sweep_idle_connections`、1095 行) が接続を閉じます。新しい設定と定数は設けません。
- 読み捨て中の接続は、最大接続数のスロットを 1 つ占有します。
- サーバーの停止 (`pos_ipc_server_stop`) は、読み捨て中の接続を、ほかの接続と同じく閉じます。
- 署名が異なるなど、版の不一致のほかの理由で拒否する要求の扱いは変えません。

テストは次のとおりです。

- `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc`: 既存の Linux のテスト (`IpcLinuxRawTest.VersionMismatchIsReportedThenClosed`、960 行付近) を維持します。Windows の Unix ドメイン ソケットと名前付きパイプで、版の異なる要求の全体を送り、版の不一致の応答を受け取れることを確かめるテストを加えます。
- `test/src/libprocess_orchestrationTest/ipcServerTest/`: 読み捨ての後に相手が閉じた場合の解放と、相手が閉じない場合の `io_timeout` による解放を確かめます。

### F6 メモリの確保の関数の置き換え

F2 から F4 の後、F5 の前に行います (確認項目 Q-029 の回答)。不具合の修正を現在の構成のまま終えてから置き換えるため、不具合の修正と置き換えの失敗の原因を切り分けられます。

- 対象は、汎用 IPC の 6 つのソースの、確保の関数の呼び出しを含む 72 行です (`ipc_server.c` 18、`ipc_transport_unix_linux.c` 15、`ipc_transport_unix_windows.c` 15、`ipc_transport_pipe_windows.c` 12、`ipc_win_security.c` 7、`ipc_client.c` 5。いずれも `prod/libsrc/process_orchestration/ipc/`)。
- `malloc` を `cplat_malloc`、`calloc` を `cplat_calloc`、`free` を `cplat_free` へ置き換えます。対応は、`app/cplat/docs/coding-guideline.md` の標準関数の代替の表のとおりです。`realloc` の呼び出しはありません。
- 確保した領域は、すべて IPC の内部で解放します。公開ヘッダー `ipc.h` に、利用側が解放する領域を返す関数はないため、公開 API の契約は変わりません。
- オーケストレーターのソース (`prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c` の 2 行) は置き換えません。オーケストレーターは移設せずにこの app に残り (簡易 ADR の LADR-006)、この app の規範 (`app/general/docs/coding-guideline.md`) は標準の確保の関数の使用を認めているためです。
- テストの確保の失敗の注入先を、testfw の `mock_libc` (`malloc`、`calloc`、`free`) から `mock_cplat` (`cplat_malloc`、`cplat_calloc`、`cplat_free`) へ変えます。対象は、IPC のソースを `TEST_SRCS` に持ち、確保の失敗を注入する 6 つのディレクトリ (`ipcClientTest`、`ipcServerTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`、`ipcTransportPipeWindowsTest`) です。注入の値と確認の内容は変えません。
- 注入先を変えるテストの `makepart.mk` は、`LIBS += mock_cplat` を指定し、`cplat` を並べません (`app/override-sample/test/src/cmd/override-sampleIoTest/makepart.mk` と同じ形。cplat の実体は `mock_cplat` の既定の委譲で呼びます)。F1 で加えた `cplat` の指定は、このとき外します。Windows では、`ipcTransportPipeWindowsTest` と同じく、`/DCPLAT_STATIC` を指定し、`process_orchestration` の静的ライブラリをリンクせず、対象のソースが使うほかの IPC のソースを `ADD_SRCS` で取り込みます。OS の API の失敗の注入に `mock_libc` を使うテストは、`mock_libc` の指定を残します。確保の関数の mock のためだけの指定 (`TESTFW_MOCK_STDLIB_FREE` など) は、使われなくなった場合に外します。
- `orchestratorClientTest` と `ipcUnitTest`、結合テストは、注入先を変えません。

### F5 単体テストの条件網羅の充足

- 対象は、Linux で計測できる 4 つのディレクトリです: `test/src/libprocess_orchestrationTest/ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`。
- F1 から F4 と F6 の実装と検証を終えた後に行います。対象のソースの変更が落ち着いてから計測するためです。
- IPC のソースの確保の失敗は `mock_cplat` で、`orchestrator_client.c` の確保の失敗は `mock_libc` で注入します (F6)。
- OS の API の失敗の注入に足りない mock が見つかった場合は、testfw の mock の規則に従って testfw へ追加します (確認項目 Q-030 の回答)。
- 計測は、Linux の gcov と gcovr で行います (`framework/testfw/docs/how-to-test.md`)。
- 到達できない条件は、同文書の「到達できない条件への対処」の順 (inject、mock、理由のコメント) で扱います。製品のソースの条件は、整理や削除をしません。
- 整理したほうがよい条件が見つかった場合は、残課題一覧に記録します。
- 2026-12-02 の計測では、未到達の分岐は `ipcServerTest` が 251 のうち 105、`ipcClientTest` が 90 のうち 84、`orchestratorClientTest` が 95 のうち 77、`ipcTransportUnixLinuxTest` が 212 のうち 128 でした。着手の時点で計測し直します。

### 作業の順序

1. F1 (テストのリンクの構成)。ほかの項目のテストの追加より先に行います。
2. F2、F3、F4。`ipc_transport_pipe_windows.c` を F2 と F4 が、`ipc_transport_unix_windows.c` を F3 と F4 が変更するため、直列に進めます。
3. F6。不具合の修正 (F2 から F4) の後に行います。
4. F5。`ipc_server.c` の変更 (F4) と確保の関数の置き換え (F6) の後に行います。
5. 検証 (Linux の局所テスト、Windows 側のセッション、CI)。

## 書き込み先のファイル

### ルートのリポジトリ (app/process-orchestration-sample/)

Table: 書き込み先のファイル (ルートのリポジトリ)

| ファイル | 操作 | 項目 |
| --- | --- | --- |
| `test/makepart.mk` | 変更 | F1 |
| `test/src/libprocess_orchestrationTest/ipcClientTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcServerTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcWinSecurityTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/orchestratorClientTest/makepart.mk` | 変更 | F1 |
| `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcUnitTest/makepart.mk` | 新設 | F1 |
| `test/src/integration/orchestrationE2ETest/makepart.mk` | 新設 | F1 |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` | 変更 | F2、F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` | 変更 | F3、F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c` | 変更 | F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_server.c` | 変更 | F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_client.c`、`ipc_win_security.c` | 変更 | F6 |
| `prod/include_internal/process_orchestration/ipc_transport.h` | 変更 | F4 |
| `prod/include/process_orchestration/ipc.h` | 変更 (Doxygen コメントだけ) | F3 |
| `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/ipcTransportPipeWindowsTest.cc` | 変更 | F2、F6 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/ipcTransportUnixWindowsTest.cc` | 変更 | F3、F6 |
| `test/src/libprocess_orchestrationTest/ipcWinSecurityTest/ipcWinSecurityTest.cc` | 変更 | F6 |
| `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc` | 変更 | F4 |
| `test/src/libprocess_orchestrationTest/ipcServerTest/ipcServerTest.cc` | 変更 | F4、F5、F6 |
| `test/src/libprocess_orchestrationTest/ipcServerTest/ipc_server.inject.c`、`ipc_server.inject.h` | 変更 (必要な場合) | F4、F5 |
| `test/src/libprocess_orchestrationTest/ipcClientTest/ipcClientTest.cc` | 変更 | F5、F6 |
| `test/src/libprocess_orchestrationTest/orchestratorClientTest/orchestratorClientTest.cc` | 変更 | F5 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` | 変更 | F5、F6 |
| `docs/functional-spec/ipc.md` | 変更 | F3 |
| `docs/verification-guide.md` | 変更 | F3 |

`test/src/libprocess_orchestrationTest/ipcServerTest/ipc_server.c` などの、テストのディレクトリへ取り込まれたソースは、ビルドが生成する成果物のため、手で変更しません。F5 で inject のファイルを新設する場合は、対象のテストのディレクトリに置きます。

### サブモジュール framework/testfw

Table: 書き込み先のファイル (framework/testfw)

| ファイル | 操作 | 項目 |
| --- | --- | --- |
| `include/mock_windows.h` と、対応する `libsrc/` の mock の実装 | `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加 | F2 |

追加は、testfw の mock の規則 (呼び出し元の情報、real と fake の delegate) に従います。F5 で、Linux の OS の API の失敗の注入に足りない mock が見つかった場合は、同じ規則で追加します。

### サブモジュール app/cplat、framework/makefw

書き込みません。

## 並行する案件との関係とコミットの順序

- **着手の前提**: 案件 261205-makefw-windows-long-path と 261205-blank-line-migration の完了とコミットの後に着手します。
- **`test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc`**: 案件 porter-test-diagnostics が、このファイルのテストのスイート名を直し (`IpcBackendTest` を `ipcBackendTest`、`IpcLinuxRawTest` を `ipcLinuxRawTest`)、同じディレクトリの 3 本 (`ipcUnitTest.cc`、`ipcBackendTest.cc`、`ipcLinuxRawTest.cc`) に分割します。porter-test-diagnostics のコミットを先にし、この案件は、分割の後のファイルを編集します。この文書が `ipcUnitTest.cc` と書いている F4 のテストは、分割の後は、対象のスイートを収めるファイル (Linux の既存のテストは `ipcLinuxRawTest.cc`) に加えます。`makepart.mk` の新設 (F1) は、ディレクトリの単位のため、分割の影響を受けません。
- **テストの確認のタグ**: 案件 test-tag-placement が、確認のタグの置き場所の規則を変え、既存のテストのタグを一括で移します (`EXPECT_CALL` と `ON_CALL` のタグを含む)。この案件が追加・変更するテストは、test-tag-placement のコミットの後に書き、新しい規則に従います。
- **framework/testfw**: testfw への書き込みは、(1) 261204-managed-system、(2) porter-test-diagnostics、(3) test-tag-placement、(4) test-hang-and-bin-test-skip、(5) service-dispatcher-testfw-mock の後に、この案件の mock の追加を行います。最後に置く理由は、この案件の追加が新しい mock の 2 つだけで、ほかの案件の変更に依存されないことと、ほかの案件が同じファイルを変更した後の内容へ足すほうが、衝突の解消が要らないことです。`include/mock_windows.h` をほかの案件が変更する場合は、そのコミットの後の内容に対して追加します。
- **app/cplat**: 修正の段階は cplat に書き込まないため、cplat へ書き込む案件のコミットの順序を待ちません。ただし、テストは `libcplat` と `mock_cplat` をリンクします。ほかの案件が `mock_cplat.h` を変更した場合は、cplat を作り直してから、この app をテストします。cplat の make とこの app の make は、直列に行います。
- **コミットの単位**: testfw の mock の追加 (サブモジュール) を先にコミットし、ルートのリポジトリの参照の更新と、この app の変更を後にします。

## 知見の反映計画

Table: 知見の反映先

| 知見 | 反映先 |
| --- | --- |
| 受け付けの再開に失敗した場合は、次の `reactor_wait` で再試行する。`reactor_drain` の開始後は再開しない | `ipc_transport_pipe_windows.c` のリアクターの構造体のメンバーのコメントと、`ipc_transport.h` の `reactor_wait` の契約のコメント |
| `ERROR_PIPE_CONNECTED` の場合に自分で投入する完了通知が失敗すると、受け付けが止まる | `ipc_transport_pipe_windows.c` の `start_async_accept` のコメント |
| 接続相手を調べられなかった場合 (`CPLAT_ERR_UNSUPPORTED`) と、調べた結果が別のユーザーだった場合 (`CPLAT_ERR_PERMISSION_DENIED`) の区別。一時的な失敗も前者になる | `ipc.h` の Doxygen コメント、`ipc_transport_unix_windows.c` の `verify_peer_user` のコメント |
| Windows の Unix ドメイン ソケットの対応する版と、確認の根拠の種類 (実機、公開の報告、未確認) | `docs/functional-spec/ipc.md` の「前提と制約」、`docs/verification-guide.md` |
| 未読のデータを残して閉じると、先に送った応答が失われる場合がある。応答の後は、送信側を閉じ、期限付きで読み捨ててから閉じる。根拠の URL は `see:` で残す | `ipc_server.c` の版の不一致の経路のコメント、`ipc_transport.h` の送信側を閉じる操作のコメント |
| 名前付きパイプには、送信側だけを閉じる操作がない | `ipc_transport_pipe_windows.c` の該当の操作のコメント |
| 実ライブラリが要るテストは、各テストの `makepart.mk` で指定する | `test/makepart.mk` のコメント |
| `mock_cplat` で確保の失敗を注入するテストは、`cplat` を並べず、Windows では `/DCPLAT_STATIC` と IPC のソースの取り込みを使う | 注入先を変えたテストの `makepart.mk` のコメント |
| 到達できない条件の理由 | 各テストのコード (条件ごとのコメント) |

機能仕様には、関数名、型名、結果コードの名前を記載しません。結果コードの区別は、Doxygen コメントに記載します。

## 受入条件

検証の手段は、次の 3 つです。

- **Linux**: この WSL での局所ビルドと局所テスト (`app/process-orchestration-sample` の `make` と `make test`)、機械的な検査。
- **Windows**: Windows 側のセッションへの依頼による、局所ビルドと局所テスト。
- **CI**: 両 OS のジョブ。

Table: 受入条件と検証の手段

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | `test/makepart.mk` に実ライブラリ (`process_orchestration`、`cplat`) の指定がなく、`ipcTransportPipeWindowsTest/makepart.mk` に `filter-out` がない | Linux (ファイルの検索) |
| AC-02 | Linux で、9 つのテストのディレクトリがすべてリンクでき、テストが合格する | Linux |
| AC-03 | Windows で、9 つのテストのディレクトリがすべてリンクでき、テストが合格する。`ipcTransportPipeWindowsTest` の実行体が `libcplat.dll` をインポートしない (`dumpbin /imports`) | Windows |
| AC-04 | パイプのインスタンスの作成の失敗を注入すると、受け付けが止まり、次の `reactor_wait` で再開されて、その後の接続を受け付ける。既存の接続は維持される | Windows (`ipcTransportPipeWindowsTest`) |
| AC-05 | `PostQueuedCompletionStatus` の失敗を注入した場合も、AC-04 と同じく回復する | Windows (`ipcTransportPipeWindowsTest`) |
| AC-06 | 受け付けが止まっている状態で `reactor_drain` を開始すると、受け付けを再開せず、期限内に完了する | Windows (`ipcTransportPipeWindowsTest`) |
| AC-07 | `SIO_AF_UNIX_GETPEERPID` の `WSAIoctl` の失敗を注入すると、クライアントの接続が `CPLAT_ERR_UNSUPPORTED` で失敗し、詳細エラーに WSA のエラー番号が残る。サーバー側は、その接続を閉じて受け付けを続ける | Windows (`ipcTransportUnixWindowsTest`) |
| AC-08 | 相手が別のユーザーの場合の結果コードが `CPLAT_ERR_PERMISSION_DENIED` のまま変わらない | Windows (`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`) |
| AC-09 | `ipc.h` の Doxygen コメント、`docs/functional-spec/ipc.md` の「前提と制約」、`docs/verification-guide.md` が、仕様の F3 のとおりに更新されている。`check_functional_spec.py` と `text_style_jp.py --dry-run` に指摘がない | Linux |
| AC-10 | Linux で、版の異なる要求の全体を送ったクライアントが、版の不一致の応答を受け取り、その後に切断を観測する | Linux (`ipcUnitTest`) |
| AC-11 | Windows の Unix ドメイン ソケットと名前付きパイプのそれぞれで、版の異なる要求の全体を送ったクライアントが、版の不一致の応答を受け取る | Windows (`ipcUnitTest`) |
| AC-12 | 版の不一致の応答の後、相手が閉じない接続が、`io_timeout` の経過で閉じられ、スロットが解放される | Linux (`ipcServerTest`) |
| AC-13 | `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest` の対象のソースで、未到達の条件がないか、残る条件のすべてに、到達できない理由のコメントがある | Linux (gcov と gcovr) |
| AC-14 | F1 から F6 の前からあるテストが、期待値を変えずに合格する。例外は、`WSAIoctl` の失敗の結果コードを確かめる既存のテスト (F3) と、確保の失敗の注入先を `mock_cplat` へ変えたテスト (F6。注入の値と確認の内容は変えない) だけ | Linux、Windows |
| AC-15 | `ipc.h` の公開の関数と型のシグネチャに差分がない | Linux (差分の確認) |
| AC-16 | 変更した製品のソースが、`check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format` に適合する。変更した Markdown が `text_style_jp.py` に適合する | Linux |
| AC-17 | ビルドの後、この app と testfw の、内容のある `.warn` ファイルがない | Linux、Windows |
| AC-18 | testfw に追加した mock が、testfw の局所テストとこの app のテストで動く。testfw の既存のテストが合格する | Windows (mock の対象は Windows の API)、Linux (testfw のビルド) |
| AC-19 | CI の両 OS のジョブが成功し、警告のまとめ (注釈と `*-warns`) に、この案件による新しい警告がない | CI |
| AC-20 | `prod/libsrc/process_orchestration/ipc/` のソースに、`malloc`、`calloc`、`realloc`、`free` の呼び出しがない。`orchestrator_client.c` は変わらない | Linux (ファイルの検索) |
| AC-21 | F6 で注入先を変えたテストが、両 OS でリンクでき、確保の失敗の注入で変更の前と同じ件数のテストが合格する。Windows で、その実行体が `libcplat.dll` をインポートしない (`dumpbin /imports`) | Linux、Windows |

Windows 側のセッションへ依頼する範囲は、この app の局所ビルドと局所テスト、testfw の mock の追加に関わる局所テスト、`dumpbin /imports` の確認です。cplat の全体テストは依頼しません。

## 未確認の事項

- **`makepart.mk` の評価の順序**: テスト共通の `test/makepart.mk` と各テストの `makepart.mk` のどちらが先に評価されるかは、確かめていません。F1 で、リンクの順序が現在と同じになる書き方を、着手の時点で makefw の文書とビルドの出力で確かめます。
- **F2 の排他**: 受け付けの状態 (`accept_pending`、`accept_pipe`) を読み書きする箇所の排他の範囲は、行単位では確かめていません。追加する状態は、既存の受け付けの状態と同じ排他の下で読み書きします。
- **名前付きパイプでの版の不一致の応答の欠落**: 名前付きパイプで、未読のデータを残して閉じた場合に応答が失われるかは、未確認です。欠落が起きない保証を示す OS の文書も、確かめていません。AC-11 のテストで、読み捨ての後に応答が届くことだけを確かめます。
- **`conn_recv_some` が相手の切断を返す形**: 読み捨て中に相手の切断を検出する条件 (戻り値と受信の長さ) は、3 つのトランスポートで確かめていません。着手の時点で確かめ、F4 の実装に反映します。
- **確認が使えない Windows の版**: 実在するか、その版で `WSAIoctl` が返すエラー番号、1803 と 1809 での可否は、未確認です。実機がないため、この案件では確かめません。F3 は、`WSAIoctl` のすべての失敗を同じ結果コードにするため、この確認の結果で仕様は変わりません。
- **条件網羅の現在の値**: 2026-12-02 の計測の後、計測し直していません。F1 から F4 の変更で、未到達の分岐の数は変わります。
- **F5 で不足する mock**: Linux の OS の API の失敗の注入に、testfw の既存の mock で足りるかは、条件ごとに確かめていません。不足した場合は、testfw へ追加します (確認項目 Q-030 の回答)。
- **F6 の Windows のテストのリンクの設定**: 注入先を `mock_cplat` へ変える Windows のテストで、`ADD_SRCS` で取り込む IPC のソースの組は、ディレクトリごとに確かめていません。着手の時点で、対象のソースが参照する IPC の関数から確定します。
- **porter-test-diagnostics と test-tag-placement の変更の内容**: porter-test-diagnostics の `ipcUnitTest.cc` の扱い (スイート名の修正と 3 本への分割) は、同案件の最終仕様で確かめました。test-tag-placement の変更の内容は、相手の案件の最終仕様で確かめていません (伝えられた範囲は、タグの規則の変更と一括の移動)。
