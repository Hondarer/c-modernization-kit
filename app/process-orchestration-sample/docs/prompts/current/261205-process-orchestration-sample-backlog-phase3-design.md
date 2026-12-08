<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-08 22:49:44 JST
最終更新エージェント: agy / セッション ID: 112ed069-7434-475d-86b1-00a9d9af4653
稼働 OS: Linux (WSL)
上流文書: `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 最終仕様

ファイル名: `261205-process-orchestration-sample-backlog-phase3-design.md`

この文書は、案件の 2 つの段階の最終仕様です。「修正の段階」は F1 から F6 と受入条件 AC-01 から AC-21、「移設の段階」は M1 から M10 と受入条件 AC-22 から AC-47 です。最終仕様の承認 (第 2 ゲート) は段階ごとに受けます。成果物の承認 (第 3 ゲート) は、段階ごとには受けず、移設の段階の完了時に案件全体について 1 回だけ受けます。

パスは、断りがない限り `app/process-orchestration-sample/` からの相対パスです。`app/cplat/` の中のパスは、`app/cplat/` から書きます。

- 修正の段階の行番号は、ルート 71e500cb、`app/cplat` 55a19892、`framework/testfw` の同時点の内容で確かめたものです。
- 移設の段階の行番号は、ルート b751da7f、`app/cplat` d636e2fa、`framework/testfw` c1e7575、`framework/makefw` ccc0c25 の内容で確かめたものです。この app の `prod/` は、ルート 281657a5 まで b751da7f と同じです。M3 の内部の期限の計算の統合の対象 (呼び出しの数と行) と、M6 の電文の署名の値のテストの箇所は、ルート 3a53557c、`app/cplat` d636e2fa で確かめたものです。行番号は目安で、着手の時点の内容で確かめ直します。

## 目的

汎用の同期要求応答 IPC 層 (`pos_ipc_*`) に残る不具合とテストの構成の問題を解消し、その後に、汎用 IPC を cplat の別の共有ライブラリ `cplat_ipc` へ移します。

修正の段階では、次のことを実現します。

- Windows の名前付きパイプのサーバーが、次の接続の受け付けの開始に失敗しても、以後の接続を受け付けられるようにします。
- mock を使うテストが、テスト共通の設定から実ライブラリを除かなくても、mock を経由するようにします。
- Windows の Unix ドメイン ソケットで接続相手を確認できない場合に、利用者が原因と回避策を特定できるようにします。
- 版の不一致の応答が、OS によらずクライアントへ届くようにします。
- 汎用 IPC のメモリの確保の関数を、cplat の規範の関数 (`cplat_*`) へ置き換えます。
- Linux で計測できる単体テストの条件網羅 (C2) を充足します。

移設の段階では、次のことを実現します。

- 確保の失敗の注入を、呼び出し元の関数名と回数を指定したまま `mock_cplat` で行えるようにし、この app の中で確保の関数を `cplat_*` へ置き換えます。
- cplat の時計の機能に、待機の期限を計算する公開関数を加え、汎用 IPC とこの app の親プロセスが同じ公開関数を使うようにします。cplat の内部の期限の計算 (`wait_deadline.h`) は削除し、libcplat の待機の機能も同じ公開関数を使って、cplat の中の期限の計算を 1 つにします。
- 汎用 IPC を、cplat の機能のカテゴリ `ipc` として、libcplat とは別の共有ライブラリ `libcplat_ipc` へ移します。公開 API は `cplat_ipc_*`、公開ヘッダーは `cplat/ipc/ipc.h` です。
- 移す際に、cplat の規範に合わない記述を直し、cplat の公開関数で置き換えられる処理を置き換えます。
- OS から見える名前と、電文の署名の値から、この PoC の略称 `pos` を除きます。
- IPC のテストを cplat へ移し、この app には、オーケストレーターのテストと、オーケストレーター全体の結合テストだけを残します。IPC 固有の実機検証の記録と観点も cplat の文書へ移します。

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
| F6 | 汎用 IPC のメモリの確保の関数の `cplat_*` への置き換え | BL-005 の移設の前提 |

対策元は `261130-process-orchestration-sample-remaining-backlog-backlog.md` です。

書き込み先は、`app/process-orchestration-sample/` と、サブモジュール `framework/testfw` (OS の API の mock の追加) です。サブモジュール `app/cplat` には書き込みません。

### この最終仕様の対象 (移設の段階)

Table: 移設の段階の対象

| 項目 | 内容 | 対策元の課題 |
| --- | --- | --- |
| M1 | `mock_cplat` の呼び出し元の情報を渡す確保の関数、確保の注入の共通のテストのヘッダー、スキルの更新 | BL-011 (この案件の残課題) |
| M2 | この app の中での確保の関数の置き換え (F6 の実施) と、条件網羅の残りの分岐のテスト | BL-011、BL-009 |
| M3 | cplat の時計の機能への、待機の期限を計算する公開関数の追加と、cplat の内部の期限の計算の統合 | BL-001 (この案件の残課題) |
| M4 | `cplat_ipc` の新設と、汎用 IPC のソースとヘッダーの移設と改名 | BL-005 |
| M5 | 移設の際の cplat の規範への適合と、cplat の公開関数による置き換え | BL-005 |
| M6 | OS から見える名前と電文の署名の値の変更 | BL-005 |
| M7 | `runtime-bundle.mk` による `libcplat_ipc` の選択と複製 | BL-005 |
| M8 | IPC のテストの移設と、`mock_cplat_ipc` と `exportTest` の新設 | BL-005 |
| M9 | この app に残るオーケストレーター、コマンド、テストの追従 | BL-005 |
| M10 | 機能仕様、チート シート、実機検証手順、AGENTS.md、README の更新 | BL-005 |

書き込み先は、サブモジュール `app/cplat`、`app/process-orchestration-sample/`、ルートの `.vscode/c_cpp_properties.json` (生成器が差分を出す場合だけ) です。ルートの `.agents/skills/` と `.claude/skills/` は、`make skills` が作る射影先で、手で書き込みません。`framework/testfw` と `framework/makefw` には書き込みません。

### 対象外

- **共通サービス空間** (対策元の BL-004): 対象外です。
- **Windows 専用の 3 つの単体テストの条件網羅** (`ipcTransportUnixWindowsTest`、`ipcTransportPipeTest`、`ipcWinSecurityTest`): 対象外です。実測で完了を判定する手段がないため、残課題に残します。
- **古い Windows の版 (1803、1809 など) での実機の確認**: 行いません。未確認と明記します。
- **修正の段階の公開 API の変更**: 修正の段階では、`prod/include/process_orchestration/ipc.h` の関数と型のシグネチャは変えません。変更は Doxygen コメントだけです。移設の段階の改名と呼び出し規約の変更は、M4 のとおりです。
- **makefw とほかの app の変更**: 行いません。例外は、M7 の `runtime-bundle.mk` (cplat の断片) と、M1 の `mock_cplat` の追加 (既存のシグネチャを変えないため、ほかの app のテストは変わらない) です。
- **別のプロセスや接続相手のアカウントの取得** (残課題 BL-002) と、**所有者だけに許可するセキュリティ属性の作成** (残課題 BL-003): 移設の段階でも残課題のままにし、`cplat_ipc` の中の現在の処理をそのまま移します。
- **事前の条件で値が常に決まる製品のソースの条件** (残課題 BL-012): 製品のソースの条件は整理せず、そのまま `cplat_ipc` へ移します。テストのファイル末尾の理由のコメントも一緒に移します。
- **libcplat の Windows の全体テスト**: Windows 側のセッションでは実行しません。CI に任せます。

## 仕様

### F1 テストのリンクの構成の変更

テスト共通の設定から実ライブラリの指定を外し、実ライブラリが要るテストが自分で指定します。

- `test/makepart.mk` の `LIBS += process_orchestration cplat` (2 行) を削除します。Windows の `LIBS += ws2_32` は残します。
- 実ライブラリを使う 8 つのテストのディレクトリの `makepart.mk` に、`LIBS += process_orchestration cplat` を加えます。
    - 既存の `makepart.mk` へ追記: `test/src/libprocess_orchestrationTest/ipcClientTest`、`ipcServerTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`、`orchestratorClientTest`
    - `makepart.mk` を新設: `test/src/integration/ipcIntegrationTest`、`test/src/integration/orchestrationE2ETest`
- `test/src/libprocess_orchestrationTest/ipcTransportPipeTest/makepart.mk` から、Windows の `LIBS := $(filter-out process_orchestration cplat,$(LIBS))` と、その説明のコメントのうち除外に関する部分を削除します。Windows 以外では、現在と同じ実ライブラリをリンクします。`ADD_SRCS` と `/DCPLAT_STATIC` は維持します。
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

テストは `test/src/libprocess_orchestrationTest/ipcTransportPipeTest/` に加えます。

- パイプのインスタンスの作成の失敗は、`mock_cplat` の `CreateNamedPipeU` で注入します。
- `ERROR_PIPE_CONNECTED` と `PostQueuedCompletionStatus` の失敗は、testfw の `mock_windows` に `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加して注入します。いまの testfw に、この 2 つの mock はありません。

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
| Windows の名前付きパイプ | `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` | 何もせずに成功を返す。OS に送信側だけを閉じる操作がないため、読み捨てだけを行う。`FlushFileBuffers` による相手の読み取りの待機は、I/O スレッドを止めるため行わない |

- サーバー (`prod/libsrc/process_orchestration/ipc/ipc_server.c`) は、版だけが異なる要求 (829 行から 843 行) に版の不一致の応答を返した後、接続をすぐに閉じず、次のとおり扱います。
    1. 送信側を閉じます。
    2. 接続を「読み捨て中」の状態にし、受信したデータを解釈せずに捨てます。処理スレッドへは渡しません。
    3. 相手が接続を閉じたこと、または受信の失敗を検出した時点で、接続を閉じてスロットを解放します。
    4. 相手が閉じない場合は、要求の受信の開始から `io_timeout` (既定 5 秒) が過ぎた時点で、既存の見回り (`sweep_idle_connections`、1095 行) が接続を閉じます。新しい設定と定数は設けません。
- 読み捨て中の接続は、最大接続数のスロットを 1 つ占有します。
- サーバーの停止 (`pos_ipc_server_stop`) は、読み捨て中の接続を、ほかの接続と同じく閉じます。
- 署名が異なるなど、版の不一致のほかの理由で拒否する要求の扱いは変えません。

テストは次のとおりです。

- `test/src/integration/ipcIntegrationTest/` (`ipcIntegrationLinuxRawTest.cc`、`ipcIntegrationWindowsRawTest.cc`): 既存の Linux のテスト (`ipcIntegrationLinuxRawTest.VersionMismatchIsReportedThenClosed`) を維持し、`ipcIntegrationWindowsRawTest.cc` に、Windows の Unix ドメイン ソケットと名前付きパイプで、版の異なる要求の全体を送り、版の不一致の応答を受け取れることを確かめるテストを加えます。
- `test/src/libprocess_orchestrationTest/ipcServerTest/`: 読み捨ての後に相手が閉じた場合の解放と、相手が閉じない場合の `io_timeout` による解放を確かめます。

### F6 メモリの確保の関数の置き換え

F6 は、移設の段階の M1 (`mock_cplat` の拡張) の後に、M2 として、移設の前にこの app の中で実施します。確保の失敗の注入の手段と、テストのリンクの構成は、M1 と M2 の記載に従います。

- 対象は、汎用 IPC の 6 つのソースの、確保の関数の呼び出しを含む 72 行です (`ipc_server.c` 18、`ipc_transport_unix_linux.c` 15、`ipc_transport_unix_windows.c` 15、`ipc_transport_pipe_windows.c` 12、`ipc_win_security.c` 7、`ipc_client.c` 5。いずれも `prod/libsrc/process_orchestration/ipc/`)。
- `malloc` を `cplat_malloc`、`calloc` を `cplat_calloc`、`free` を `cplat_free` へ置き換えます。対応は、`app/cplat/docs/coding-guideline.md` の標準関数の代替の表のとおりです。`realloc` の呼び出しはありません。
- 確保した領域は、すべて IPC の内部で解放します。公開ヘッダー `ipc.h` に、利用側が解放する領域を返す関数はないため、公開 API の契約は変わりません。
- オーケストレーターのソース (`prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c` の 2 行) は置き換えません。オーケストレーターは移設せずにこの app に残り、この app の規範 (`app/general/docs/coding-guideline.md`) は標準の確保の関数の使用を認めているためです。
- テストの確保の失敗の注入先を、testfw の `mock_libc` (`malloc`、`calloc`、`free`) から `mock_cplat` へ変えます。対象は、IPC のソースを `TEST_SRCS` に持ち、確保の失敗を注入する 6 つのディレクトリ (`ipcClientTest`、`ipcServerTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`、`ipcTransportPipeTest`) です。注入の値と確認の内容は変えません。
- 注入先を変えるテストの `makepart.mk` は、`LIBS += mock_cplat mock_libc` を指定し、`cplat` を並べません (`app/override-sample/test/src/cmd/override-sampleIoTest/makepart.mk` と同じ形。cplat の実体は `mock_cplat` の既定の委譲で呼びます)。F1 で加えた `cplat` の指定は、このとき外します。Windows では、`ipcTransportPipeTest` と同じく、`/DCPLAT_STATIC` を指定し、`process_orchestration` の静的ライブラリをリンクせず、対象のソースが使うほかの IPC のソースを `ADD_SRCS` で取り込みます。testfw の置き換えのヘッダーが `TEST_SRCS` に常に適用されるため、すべてのテストで `mock_libc` も指定します。確保の関数の mock のためだけの指定 (`TESTFW_MOCK_STDLIB_FREE` など) は、使われなくなった場合に外します。
- `orchestratorClientTest` と結合テスト (`ipcIntegrationTest`、`orchestrationE2ETest`) は、注入先を変えません。

### F5 単体テストの条件網羅の充足

- 対象は、Linux で計測できる 4 つのディレクトリです: `test/src/libprocess_orchestrationTest/ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`。
- F1 から F4 の実装と検証を終えた後に行います。対象のソースの変更が落ち着いてから計測するためです。
- 確保の失敗は、F5 の時点では `mock_libc` で注入します。cplat の関数の失敗を起こさないと到達できない分岐のテストは、M2 で `mock_cplat` を使って加えます。
- OS の API の失敗の注入に足りない mock が見つかった場合は、testfw の mock の規則に従って testfw へ追加します。
- 計測は、Linux の gcov と gcovr で行います (`framework/testfw/docs/how-to-test.md`)。
- 到達できない条件は、同文書の「到達できない条件への対処」の順 (inject、mock、理由のコメント) で扱います。製品のソースの条件は、整理や削除をしません。
- 整理したほうがよい条件が見つかった場合は、残課題一覧に記録します。
- 2026-12-02 の計測では、未到達の分岐は `ipcServerTest` が 251 のうち 105、`ipcClientTest` が 90 のうち 84、`orchestratorClientTest` が 95 のうち 77、`ipcTransportUnixLinuxTest` が 212 のうち 128 でした。着手の時点で計測し直します。

### M1 mock_cplat の呼び出し元の情報を渡す確保の関数

既存のテストは、確保の失敗を「呼び出し元の関数名」と「その関数の中の n 回目」で注入しています。`mock_cplat` に、呼び出し元の情報を受け取る確保の関数を加え、この注入の値と確認の内容を変えずに `mock_cplat` で注入できるようにします。testfw の `mock_libc` と、`app/cjson/test/include_override/` の `MOCK_CJSON_ENABLE_CALLER` と同じ仕組みです。

#### 変更の対象

Table: M1 の変更の対象

| ファイル (`app/cplat/` から) | 操作 | 内容 |
| --- | --- | --- |
| `test/include_override/cplat/crt/stdlib.h` | 新設 | 置き換えのヘッダー |
| `test/include/mock_cplat.h` (確保の関数の宣言は 1283 行付近、`MOCK_METHOD` は 2266 行から 2271 行付近) | 変更 | `mock_cplat_<関数>_caller` の宣言と `MOCK_METHOD` の追加 |
| `test/libsrc/mock_cplat/mock_cplat.cc` | 変更 | 新しい `MOCK_METHOD` の `ON_CALL` の既定 |
| `test/libsrc/mock_cplat/crt/mock_cplat_<関数>_caller.cc` (6 ファイル) | 新設 | ラッパーの定義 |
| `docs/mock-cplat-guideline.md` | 変更 | 呼び出し元の情報を渡す確保の関数の節 |
| `.agents/skills/create-mock-cplat-mock/SKILL.md` | 変更 | 呼び出し元の情報を渡す確保の関数の扱いと参照先 |

Table: M1 の変更の対象 (この app)

| ファイル | 操作 | 内容 |
| --- | --- | --- |
| `test/src/libprocess_orchestrationTest/ipc_test_alloc_inject.h` | 新設 | 確保の注入の共通のテストのヘッダー |

#### 変更の内容

- **対象の関数**: `cplat_malloc`、`cplat_malloc_zerofill`、`cplat_calloc`、`cplat_realloc`、`cplat_realloc_zerofill`、`cplat_free` の 6 つです。cplat の公開ヘッダー (`prod/include/cplat/crt/stdlib.h`) は変えません。
- **新しい関数**: 各関数の先頭に、ファイル名、行番号、関数名の 3 つの引数を加えた `extern "C"` の関数を設けます。

    ```c
    void *mock_cplat_calloc_caller(const char *file, int line, const char *func, size_t count, size_t size);
    void mock_cplat_free_caller(const char *file, int line, const char *func, void *ptr);
    ```

    ほかの 4 つも同じ形です (`mock_cplat_malloc_caller`、`mock_cplat_malloc_zerofill_caller`、`mock_cplat_realloc_caller`、`mock_cplat_realloc_zerofill_caller`)。
- **`MOCK_METHOD`**: `Mock_cplat` に `cplat_<関数>_caller` を加えます (例: `MOCK_METHOD(void *, cplat_calloc_caller, (const char *, int, const char *, size_t, size_t))`)。既存の `cplat_<関数>` の `MOCK_METHOD` のシグネチャは変えません。cplat と porter に、既存の確保の関数の `EXPECT_CALL` と `ON_CALL` が合計 238 か所あるためです。
- **既定の動作**: 新しい `MOCK_METHOD` の `ON_CALL` の既定は、既存の `cplat_<関数>` の `MOCK_METHOD` を呼びます。既存の `cplat_<関数>` の既定は実 libcplat への委譲 (`delegate_real_cplat_<関数>`) のため、注入しない場合は実体の確保になります。既存の `cplat_<関数>` に設定した期待値も、引き続き働きます。
- **ラッパー**: `mock_cplat_<関数>_caller` は、弱定義 (`MOCK_WEAK_IMPL`) ではない通常の関数として定義します。cplat の製品の関数を置き換える関数ではなく、テストの翻訳単位から直接参照されるためです。
- **置き換えのヘッダー** (`test/include_override/cplat/crt/stdlib.h`):
    - 実際の `cplat/crt/stdlib.h` を取り込みます。Linux は `#include_next <cplat/crt/stdlib.h>`、Windows は `../../../../prod/include/cplat/crt/stdlib.h` の相対パスです。
    - `MOCK_CPLAT_ENABLE_CALLER` が定義されている場合だけ、実際のヘッダーを取り込んだ後に、`#define cplat_calloc(count, size) mock_cplat_calloc_caller(__FILE__, __LINE__, __func__, (count), (size))` などの 6 つのマクロを定義します。
    - makefw は、依存先の app の `test/include_override` も `TEST_SRCS` のコンパイルに適用します。`MOCK_CPLAT_ENABLE_CALLER` を定義しないテストには、置き換えが起きません。
- **制約**: cplat の確保の関数の実装のソース (`prod/libsrc/cplat/crt/` の確保の実装) を `TEST_SRCS` に持つテストで `MOCK_CPLAT_ENABLE_CALLER` を定義すると、関数の定義の名前がマクロで展開されて壊れます。この制約を `docs/mock-cplat-guideline.md` に記載します。
- **作り直し**: 置き換えのヘッダーを新設すると、既存の依存関係のファイル (`.d`) が追従しません。影響するテストの `obj/` を消してから作り直します (`framework/testfw/docs/how-to-mock.md` の 236 行から 245 行)。
- **共通のテストのヘッダー** (`test/src/libprocess_orchestrationTest/ipc_test_alloc_inject.h`):
    - 6 つのテストに重複している確保の注入の補助関数 (`record_free`、`fail_nth_calloc`、`fail_nth_malloc`) と、記録の型を 1 つにまとめます。記録の型は、現在の `AllocationRecord` と `FreeRecord` (`ipcTransportPipeTest.cc` の 53 行) を 1 つの型へまとめます。
    - 補助関数は `NiceMock<Mock_cplat>` を受け取り、`cplat_calloc_caller`、`cplat_malloc_caller`、`cplat_free_caller` に期待値を設定します。判定の論理 (関数名で絞る、n 回目だけ失敗させる、解放を記録する) は、現在の各テストの定義と同じです。
    - 各テストは `#include "../ipc_test_alloc_inject.h"` で取り込みます (`app/cplat/test/src/cplat_test_timespan.h` と同じ、相対パスの取り込み)。

#### スキル

- `create-mock-cplat-mock` スキルの正本 `app/cplat/.agents/skills/create-mock-cplat-mock/SKILL.md` に、呼び出し元の情報を渡す確保の関数 (`mock_cplat_<関数>_caller`) は `MOCK_WEAK_IMPL` を使わない通常の関数であり、詳細は `app/cplat/docs/mock-cplat-guideline.md` を参照することを、1 文で加えます。
- 変更の後、`app/general/docs/skill-sync.md` の「追加と更新」の手順に従い、frontmatter を検証してから、ルートで `make skills` を実行します。ルートの `.agents/skills/create-mock-cplat-mock` と `.claude/skills/create-mock-cplat-mock` (Linux では正本へのシンボリック リンク) が、変更後の正本を指すことを確かめます。生成されたルート側のファイルは、手で変えません。

#### 確認の方法

- Linux で `app/cplat` の `test/libsrc` を作り直し、`mock_cplat` の確保の関数を使う cplat の既存の単体テストが、テストを変えずに合格することを確かめます。
- 新しい関数の動作は、M2 のテストで両 OS について確かめます。

### M2 この app の中での確保の関数の置き換え

F6 の内容を、M1 の手段で、移設の前にこの app の中で実施し、テストを通します。

#### 変更の対象

- 製品のソース: F6 の 6 ファイル (72 行)。
- テスト: 確保の失敗を注入する 6 つのディレクトリの `makepart.mk` とテストのソース。現在のディレクトリ名は、`ipcClientTest`、`ipcServerTest` (`ipcServerTest.cc`、`ipcServerApiTest.cc`、`ipcServerEventTest.cc`)、`ipcTransportUnixLinuxTest` (`ipcTransportUnixLinuxTest.cc`、`ipcTransportUnixLinuxErrnoTest.cc`、`ipcTransportUnixLinuxReventsTest.cc`、`ipcTransportUnixLinuxTestSupport.h`)、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`、`ipcTransportPipeTest` (`ipcTransportPipeTest.cc`、`ipcTransportPipeProtectionTest.cc`) です。いずれも `test/src/libprocess_orchestrationTest/` の下です。
- inject: `test/src/libprocess_orchestrationTest/ipcClientTest/ipc_client.inject.c` の 8 行の `calloc` を `cplat_calloc` へ替えます。製品が `cplat_free` で解放するためです。

#### 変更の内容

- **製品のソース**: F6 のとおり、`malloc`、`calloc`、`free` を `cplat_malloc`、`cplat_calloc`、`cplat_free` へ置き換えます。
- **注入**: 確保の失敗の注入 (M2 の時点では 31 か所: `fail_nth_calloc` 23 か所、`cplat_calloc_caller` の `EXPECT_CALL` 2 か所、`fail_nth_malloc` 6 か所。M5 で `ipcWinSecurityTest` の 2 件を `cplat_account_get_current` の失敗の注入へ書き直した後は 29 か所: `fail_nth_calloc` 23 か所、`cplat_calloc_caller` の `EXPECT_CALL` 2 か所、`fail_nth_malloc` 4 か所) を、M1 の共通のテストのヘッダーの補助関数へ替えます。呼び出し元の関数名 (`pos_ipc_server_create`、`pos_ipc_server_start`、`finish_header`、`accept_peer`、`unix_linux_*`、`unix_win_*`、`pipe_win_*`、`read_token_user`) と n 回目は変えません。
- **`makepart.mk`**: 6 つのディレクトリを、両 OS で次の形にします。
    - `DEFINES += MOCK_CPLAT_ENABLE_CALLER` を加えます。
    - 実ライブラリ (`process_orchestration`、`cplat`) をリンクしません。`LIBS := process_orchestration cplat $(LIBS)` を消し、`LIBS += mock_cplat mock_libc` を指定します (testfw の置き換えのヘッダーが `TEST_SRCS` に常に適用されるため、すべての単体テストで `mock_libc` も指定します)。
    - 対象のソースが使うほかの IPC のソースを `ADD_SRCS` で取り込みます。`ADD_SRCS` のソースには置き換えのヘッダーが適用されないため、その中の確保は `*_caller` の注入の対象になりません。
    - Windows では `/DCPLAT_STATIC` を指定します (`ipcTransportPipeTest/makepart.mk` と同じ)。
    - 確保の関数の mock のためだけの指定 (`TESTFW_MOCK_STDLIB_FREE`) は外します。
    - Linux でも実ライブラリをリンクしないため、テストの実行体は `cplat_*` を動的シンボル表へ出さず、`libcplat.so` の内部の確保はテストの `mock_cplat` を通りません。確保の回数は OS によらず同じです。
- **条件網羅の残りの分岐**: F5 の時点で、cplat の関数の失敗を起こさないと到達できない分岐が 13 個残っています (`ipcServerTest` 11、`ipcClientTest` 1、`ipcTransportUnixLinuxTest` 1)。`mock_cplat` で該当の cplat の関数の失敗を注入するテストを加え、AC-13 を満たします。

#### 確認の方法

- Linux で、この app の `make` と `make test` を実行し、6 つのディレクトリのテストが合格することを確かめます。注入の値と確認の内容が変更の前と同じであることを、テストの差分で確かめます。
- Linux で、6 つのディレクトリの実行体の `readelf -d` に `libcplat.so` の `NEEDED` がないことを確かめます。
- Linux の gcov と gcovr で、AC-13 を確かめます。
- Windows 側のセッションで、6 つのディレクトリのテストの合格と、実行体が `libcplat.dll` をインポートしないこと (`dumpbin /imports`) を確かめます (AC-21)。
- この時点で、修正の段階の AC-13、AC-20、AC-21 を確かめます。

### M3 待機の期限を計算する公開関数

cplat の時計の機能に、待機の期限を表す型と、期限を計算する公開関数を 5 つ加えます。汎用 IPC の `ipc_deadline.c` (5 つの関数) と、この app の `prod/src/cmd/orchestrator-parent/main.c` は、これを使います (M4、M9)。cplat の内部ヘッダー `prod/include_internal/cplat/base/wait_deadline.h` は削除し、libcplat の呼び出し元は公開の型と関数を直接使います (「cplat の内部の期限の計算の統合」)。関数の名前は、cplat の時計の既存の API (`cplat_timespan_is_zero`、`cplat_timespan_to_milliseconds`、`cplat_monotonic_time_add_timespan` など) の命名と引数の形に倣います。

#### 変更の対象

Table: M3 の変更の対象 (`app/cplat/`)

| ファイル | 操作 | 内容 |
| --- | --- | --- |
| `prod/include/cplat/clock/deadline.h` | 新設 | 型と 5 つの関数の宣言、Doxygen (`@ingroup CPLAT_CLOCK`) |
| `prod/include/cplat/clock/clock.h` (19 行から 22 行) | 変更 | `#include <cplat/clock/deadline.h>` の追加 |
| `prod/include/cplat.h` (206 行から 210 行) | 変更 | `#include <cplat/clock/deadline.h>` の追加 |
| `prod/libsrc/cplat/clock/deadline.c` | 新設 | 実装 (OS に依存しない 1 つの実装) |
| `test/include/mock_cplat.h`、`test/libsrc/mock_cplat/mock_cplat.cc` | 変更 | 5 つの関数の宣言、`MOCK_METHOD`、`ON_CALL`、real delegate、`MOCK_CPLAT_LINK_IMPL` |
| `test/libsrc/mock_cplat/clock/mock_cplat_<関数>.cc` (5 ファイル) | 新設 | `MOCK_WEAK_IMPL` のラッパー |
| `test/src/libcplatTest/exportTest/exportTest.cc` (`CPLAT_EXPORT_TABLE_COMMON`、80 行) | 変更 | 5 つの関数の追加 |
| `test/src/libcplatTest/clock/deadlineTest/` (`makefile`、`makepart.mk`、`deadlineTest.cc`) | 新設 | 単体テスト |
| `prod/include_internal/cplat/base/wait_deadline.h` | 削除 | 呼び出しを公開の型と関数へ置き換えた後に削除する |
| `prod/libsrc/cplat/` の 8 つのソース (下の「呼び出しを置き換えるソース」の表) | 変更 | 内部の型と関数の呼び出しを、公開の型と関数へ置き換える |
| 取り込むだけの 9 つのファイル (`prod/libsrc/cplat/` の 7 つと `prod/src/cmd/` の 2 つ) | 変更 | `#include <cplat/base/wait_deadline.h>` の削除 |
| `test/src/libcplatTest/sync/syncTest/syncBoundaryTest.cc`、`syncClockFailureTest.cc` | 変更 | 公開の型と関数への書き直し |
| `docs/api-cheatsheet.md` の「クロック」(298 行) | 変更 | 5 つの関数の追加 |
| `docs/functional-spec/clock.md` | 変更 | 要件の追加と、振る舞いの節の追加 |

#### 型と関数

```c
typedef struct cplat_deadline
{
    cplat_monotonic_time monotonic; /**< 有限の期限の単調時刻です。無期限と、待たない期限では参照しません。 */
    int32_t infinite;               /**< 無期限なら 1、それ以外は 0 です。 */
    int32_t no_wait;                /**< 時間幅 0 から作った、待たない期限なら 1、それ以外は 0 です。 */
} cplat_deadline;

CPLAT_EXPORT bool CPLAT_API cplat_timespan_is_valid_timeout(cplat_timespan value);
CPLAT_EXPORT int CPLAT_API cplat_timespan_to_wait_milliseconds(const cplat_timespan *span, int32_t *wait_ms_out);
CPLAT_EXPORT int CPLAT_API cplat_deadline_from_timespan(const cplat_timespan *timeout, cplat_deadline *deadline_out);
CPLAT_EXPORT int CPLAT_API cplat_deadline_remaining(const cplat_deadline *deadline, cplat_timespan *remaining_out);
CPLAT_EXPORT int CPLAT_API cplat_deadline_remaining_wait_milliseconds(const cplat_deadline *deadline,
                                                                      int32_t *wait_ms_out);
```

- `cplat_deadline` の大きさは 24 [byte] です (`monotonic` の 16 [byte] と、2 つの `int32_t`)。8 [byte] アラインメントの末尾に隙間がないため、明示パディングのメンバーは置きません。
- メンバーの名前 (`monotonic`、`infinite`、`no_wait`) は、libcplat の呼び出し元と 2 つのテストが内部の型で使っている名前と同じです。このため、呼び出しの置き換えで、メンバーを参照する行は変わりません。
- `no_wait` の Doxygen コメントには、この期限では時計を読まないことを記載します。

Table: 追加する関数と、置き換える IPC の関数

| 追加する関数 | 振る舞い | 置き換える関数 (`ipc_deadline.c`) |
| --- | --- | --- |
| `cplat_timespan_is_valid_timeout` | 無期限、または `tv_sec` が 0 以上で `tv_nsec` が 0 以上 999,999,999 以下なら真を返す | `pos_ipc_timespan_is_valid_timeout` (19 行) |
| `cplat_deadline_from_timespan` | 無期限なら無期限の期限を返す。時間幅 0 なら、時計を読まずに待たない期限 (`no_wait` が 1) を返す。正の時間幅なら、現在の単調時刻に時間幅を加えた期限を返す | `pos_ipc_deadline_from_timeout` (31 行) |
| `cplat_deadline_remaining` | 無期限なら無期限を返す。待たない期限なら、時計を読まずに 0 を返す。そのほかの有限の期限なら期限までの残り時間を返し、期限を過ぎていれば 0 を返す | `pos_ipc_deadline_remaining` (68 行) |
| `cplat_timespan_to_wait_milliseconds` | 無期限なら -1 を返す。有限ならミリ秒の端数を切り上げ、`INT32_MAX` で飽和させる | `pos_ipc_timespan_to_wait_ms` (109 行) |
| `cplat_deadline_remaining_wait_milliseconds` | `cplat_deadline_remaining` の結果を `cplat_timespan_to_wait_milliseconds` で変換する。上限の引数は持たない。無期限なら -1、待たない期限と期限切れなら 0、期限の前なら 1 以上 `INT32_MAX` 以下を返す | `pos_ipc_deadline_remaining_ms` (145 行) |

- 結果コードを返す 4 つの関数は、引数が `NULL` の場合と時間幅が不正な場合に `CPLAT_ERR_INVALID_ARGUMENT` を返し、時計の取得と演算の失敗はその結果コードを返します。失敗時は出力を変更しません (要件 `CPLAT-CLOCK-FUNC-006` の振る舞い)。
- 現在の IPC の `pos_ipc_timespan_to_wait_ms` と `pos_ipc_deadline_remaining_ms` は、不正な値と失敗で 0 を返します。`cplat_ipc` の呼び出し側は、失敗の場合に 0 を使い、待機の振る舞いを変えません。
- 時間幅 0 の期限は、作った時点で期限切れの、待たない期限です。この期限の作成と残り時間の計算 (3 つの関数) は時計を読まないため、時計の取得の失敗を返しません。
- 期限の前の残り時間のミリ秒は、端数を切り上げるため 1 以上です。このため、`cplat_deadline_remaining_wait_milliseconds` の結果が 0 であることは、期限切れ (待たない期限を含む) と同じです。`cplat_deadline_remaining` の結果が 0 であることも、期限切れと同じです。無期限の結果 (-1 と、無期限の時間幅) は、期限切れを表しません。
- `INT32_MAX` より小さい上限が要る呼び出し元は、`cplat_deadline_remaining_wait_milliseconds` の結果を自分の上限と比べ、小さいほうを使います。無期限の結果 (-1) は、上限を超えるものとして扱います。
- `cplat_ipc` と `orchestrator-parent` では、時間幅 0 の期限の作成で時計を読まなくなります。違いが出るのは時計の取得に失敗する場合だけです。`ipcServerTest` の、時間幅 0 の期限の作成に時計の失敗を注入するテスト (`IpcResultIsNotSentWhenDeadlineFails`) は、注入が当たらなくなるため削除し、`send_ipc_result` の期限の作成の失敗の分岐に、到達できない理由のコメントを置きます。ほかのテストの期待値は変わりません。

> [!NOTE]
> 待機のミリ秒の端数を切り上げる理由 (要求より早く期限切れにしないため) と、根拠の URL (`poll`、`WSAPoll`、`GetQueuedCompletionStatus`) は、`ipc_deadline.c` の 113 行から 116 行のコメントを `deadline.c` へ移して残します。

> [!NOTE]
> 残り時間のミリ秒を `INT32_MAX` (約 24.8 日) で飽和させても、libcplat の待機の合計の時間は変わりません。現在、内部の関数に `INFINITE - 1U` または `UINT32_MAX - 1U` の上限を渡している 8 か所 (`socket_watch_windows.c` 1 か所、`socket_windows.c` 1 か所、`process.c` 4 か所、`sync_windows.c` 2 か所) は、いずれも待機が時間切れで戻ると、残り時間を求め直して待ち直します。1 回に OS へ渡す値が小さくなると、約 24.8 日ごとの待ち直しが 1 回増えるだけです。

#### 機能仕様とチート シート

- `docs/functional-spec/clock.md` の「機能要件」に、要件 `CPLAT-CLOCK-FUNC-011` (新しい UUID) を加えます。要件文は「cplat の時計・時刻機能は、時間幅から単調時刻の期限を求め、期限までの残り時間と、OS の待機に渡す端数を切り上げたミリ秒を提供します。無期限の期限も表します。」とします。番号は、Git の履歴を含めて `CPLAT-CLOCK-FUNC-` の最大の番号より大きいことを、着手の時点で確かめます。
- `clock.md` に、期限の振る舞い (無期限、時間幅 0 の期限は時刻を取得せずに期限切れとすること、期限切れの後の残り時間 0、ミリ秒の切り上げと飽和) の節を加え、「適用範囲外」を見直します。関数名は記載しません。
- `docs/api-cheatsheet.md` の「クロック」の表と「公開関数名の補助索引」に、5 つの関数を加えます。

#### cplat の内部の期限の計算の統合

cplat の内部ヘッダー `prod/include_internal/cplat/base/wait_deadline.h` は、libcplat の待機の機能が使う期限の計算を、型 `cplat_internal_wait_deadline` と 4 つの `static inline` の関数として持ちます。このヘッダーを削除し、呼び出し元を M3 の公開の型と関数へ直接置き換えます。期限の計算の実装は `prod/libsrc/cplat/clock/deadline.c` の 1 か所だけになり、期限の型は `cplat_deadline` だけになります。

Table: 呼び出しを置き換えるソース (`app/cplat/prod/libsrc/cplat/`、呼び出しの数)

| ソース | `cplat_internal_wait_timeout_validate` | `cplat_internal_wait_deadline_initialize` | `cplat_internal_wait_deadline_remaining` | `cplat_internal_wait_deadline_remaining_ms` | `no_wait` を参照する行 (コメントを除く) |
| --- | --- | --- | --- | --- | --- |
| `net/socket_linux.c` | 0 | 2 | 0 | 2 | 0 |
| `net/socket_watch_linux.c` | 4 | 4 | 2 | 2 | 3 |
| `net/socket_watch_windows.c` | 5 | 4 | 0 | 1 | 5 |
| `net/socket_windows.c` | 0 | 2 | 0 | 3 | 1 |
| `runtime/process.c` | 2 | 6 | 0 | 7 | 1 |
| `service/service.c` | 0 | 1 | 1 | 0 | 0 |
| `sync/sync_linux.c` | 0 | 9 | 7 | 0 | 9 |
| `sync/sync_windows.c` | 0 | 9 | 0 | 2 | 7 |
| 計 | 11 | 37 | 10 | 17 | 26 |

- 8 つのソースは、いずれも型 `cplat_internal_wait_deadline` を使います。`sync_linux.c` は、期限の単調時刻 (`monotonic`) を絶対時刻の待機 (`pthread_cond_timedwait` など) へ渡します (310 行、311 行、1309 行、1310 行、1367 行、1368 行)。
- テストでは、`test/src/libcplatTest/sync/syncTest/syncBoundaryTest.cc` と `syncClockFailureTest.cc` が、内部の型と関数を直接使い、メンバーの値を確かめます。
- `wait_deadline.h` を取り込むだけで、型と関数を使わないファイルが 9 つあります (`prod/libsrc/cplat/prompt/prompt_windows.c`、`runtime/abort.c`、`runtime/elevated_process.c`、`service/service_linux_events.c`、`trace/backends/etw/trace_etw_session.c`、`trace/backends/file/trace_file.c`、`trace/tracer.c`、`prod/src/cmd/etw-viewer/etw-viewer.c`、`prod/src/cmd/pinned-prompt/pinned-prompt.c`)。

Table: 内部の型と関数の置き換え

| 内部の型と関数 | 置き換え先 | 期限切れの判定 |
| --- | --- | --- |
| 型 `cplat_internal_wait_deadline` | 型 `cplat_deadline` | なし |
| `cplat_internal_wait_timeout_validate(timeout) != CPLAT_OK` | `!cplat_timespan_is_valid_timeout(timeout)` | なし |
| `cplat_internal_wait_deadline_initialize(timeout, &deadline)` | `cplat_deadline_from_timespan(&timeout, &deadline)` | なし |
| `cplat_internal_wait_deadline_remaining(deadline, &remaining, &expired)` | `cplat_deadline_remaining(deadline, &remaining)` | `expired != 0` を `cplat_timespan_is_zero(remaining)` に替える |
| `cplat_internal_wait_deadline_remaining_ms(deadline, maximum_ms, &remaining_ms, &expired)` | `cplat_deadline_remaining_wait_milliseconds(deadline, &wait_ms)` (`wait_ms` は `int32_t`) | `expired != 0` を `wait_ms == 0` に替える |

- 置き換えの前後で、結果コードと時計を読む回数は変わりません。無期限と時間幅 0 の期限では時計を読まず、正の時間幅の期限の作成と、そのほかの有限の期限の残り時間の計算では 1 回読みます。
- 期限切れの判定の置き換えは、「型と関数」に記載した性質 (結果が 0 であることは期限切れと同じ) によります。無期限の期限の結果は -1 と無期限の時間幅のため、期限切れと判定されません。
- 残り時間のミリ秒の型は `uint32_t` から `int32_t` に替わります。無期限の期限に対して、内部の関数は上限の値を返し、公開関数は -1 を返します。17 か所の呼び出しの扱いは、次の表のとおりです。

Table: 残り時間のミリ秒の呼び出しの置き換え (行は `app/cplat` d636e2fa)

| ソースと行 | 内部の関数に渡す上限 | 無期限の期限 | 置き換えの後の扱い |
| --- | --- | --- | --- |
| `net/socket_linux.c` 928 行、949 行 | `INT_MAX` | 届かない (922 行と 944 行で分岐) | 928 行は `wait_ms` を `poll` へ渡す。949 行は `wait_ms == 0` で期限切れとする |
| `net/socket_watch_linux.c` 693 行 | `INT_MAX` | 届く (703 行で -1 にする) | `wait_ms` をそのまま使う。703 行の分岐と、708 行の 50 ms (`SOCKET_WATCH_CANCEL_CHECK_MS`) との比較 (負の値を含む) は変えない |
| `net/socket_watch_linux.c` 738 行 | `INT_MAX` | 届く | `wait_ms == 0` で期限切れとする (745 行) |
| `net/socket_watch_windows.c` 1119 行 (ファイル内の `get_deadline_remaining`。呼び出しは 1137 行、1366 行、1491 行、1679 行、1761 行) | `INFINITE - 1U` | 届く | `get_deadline_remaining` は上限を渡すだけの関数のため削除し、5 か所で公開関数を直接呼ぶ。5 か所とも `wait_ms == 0` で期限切れとする。1148 行の 50 ms (`SOCKET_WATCH_CANCEL_CHECK_MS`) との比較は、負の値 (無期限) も 50 ms にする |
| `net/socket_windows.c` 1017 行、1038 行 | `INT_MAX` | 届かない (1011 行と 1033 行で分岐) | 1017 行は `wait_ms` を `WSAPoll` へ渡す。1038 行は `wait_ms == 0` で期限切れとする |
| `net/socket_windows.c` 1059 行 (`sleep_until_deadline`) | `INFINITE - 1U` | 届かない (呼び出し元の 827 行で無期限を拒否) | `wait_ms == 0` で期限切れとし、`Sleep((DWORD)wait_ms)` で待つ |
| `runtime/process.c` 3940 行、3963 行 | `INT_MAX` | 届かない (3931 行で分岐。無期限の `poll` は 0 を返さない) | 3940 行は `wait_ms` を `poll` へ渡す。3963 行は `wait_ms == 0` で期限切れとする |
| `runtime/process.c` 4005 行 | `1U` | 届かない (4001 行で分岐) | `wait_ms == 0` で期限切れとする。結果のミリ秒は待機に使わないため、上限との比較は要らない |
| `runtime/process.c` 4119 行、4138 行 | `INFINITE - 1U` | 届かない (4111 行と 4130 行で分岐) | 4119 行は `(DWORD)wait_ms` を待機へ渡す。4138 行は `wait_ms == 0` で期限切れとする |
| `runtime/process.c` 4751 行、4802 行 | `UINT32_MAX - 1U` | 届かない (4747 行で分岐。4802 行の期限は有限) | `wait_ms == 0` で期限切れとする。`managed_poll_once` の `uint32_t` の引数へは、`int32_t` の結果を変換して渡す。4735 行の無期限の値 (`UINT32_MAX`) は変えない |
| `sync/sync_windows.c` 849 行 | `INFINITE - 1U` | 届かない (842 行で分岐) | `wait_ms == 0` で期限切れとし、`Sleep((DWORD)wait_ms)` で待つ |
| `sync/sync_windows.c` 1301 行 (ファイル内の `wait_deadline_timeout`。呼び出しは 14 か所) | `INFINITE - 1U` | 届かない (1294 行で分岐) | `wait_deadline_timeout` は、無期限を `INFINITE` に、残り時間を `DWORD` にする変換のため残す。中で公開関数を呼び、`*expired_out` を `wait_ms == 0` から求める |

- 内部の関数に `INT32_MAX` より小さい上限を渡す呼び出しは、`runtime/process.c` の 4005 行 (`1U`) だけです。この呼び出しは結果を期限切れの判定だけに使うため、上限との比較は要りません。呼び出しの後に自分の上限と比べる箇所は、`net/socket_watch_linux.c` の 708 行と `net/socket_watch_windows.c` の 1148 行です (どちらも 50 ms)。
- 残り時間 (`cplat_timespan`) の 10 か所の呼び出し (`net/socket_watch_linux.c` の 934 行と 983 行、`service/service.c` の 648 行、`sync/sync_linux.c` の 173 行、199 行、607 行、629 行、973 行、1229 行、1252 行) は、`cplat_timespan_is_zero(remaining)` で期限切れとします。残り時間を使う処理 (`sync_linux.c` の 1 ms と 86,400 秒との比較、`service.c` の 660 行の条件変数の待機) は変えません。
- 取り込むだけの 9 つのファイルは、`#include <cplat/base/wait_deadline.h>` を削除します。`wait_deadline.h` が取り込んでいた宣言 (`<stdint.h>`、`<stddef.h>`、`cplat/base/result.h`、`cplat/clock/monotonic_time.h`、`cplat/clock/timespan.h`) をそのファイルが使う場合は、その宣言のヘッダーを直接取り込みます。
- 2 つのテストは、`#include <cplat/base/wait_deadline.h>` を `#include <cplat/clock/deadline.h>` に替え、公開の型と関数で書き直します。
    - `syncBoundaryTest.cc` (`wait_deadline_normalizes_nanoseconds`): `cplat_deadline_from_timespan` で期限を作り、確認の内容 (`infinite`、`no_wait`、`monotonic` の値) は変えません。
    - `syncClockFailureTest.cc` (`failed_clock_preserves_wait_deadline_outputs`): `cplat_deadline_from_timespan` と `cplat_deadline_remaining` を呼びます。公開の残り時間の関数は期限切れの出力を持たないため、`expired` の変数と、その値が変わらないことの確認を削除します。ほかの確認と、`cplat_monotonic_time_now` の呼び出しの回数 (2 回) は変えません。
    - テストの名前は変えません。
- 8 つのソースを試すテストは `mock_cplat` をリンクします。テストの実行体は実 libcplat をリンクせず、`mock_cplat` の既定の委譲で読み込まれた libcplat の中の呼び出しは、テストの `mock_cplat` を通りません。そのため、`cplat_monotonic_time_now` に時刻や失敗を注入する既存のテスト (`sync/syncTest`、`net/socketTest`、`runtime/processTest`) は、`deadline.c` を `ADD_SRCS` で取り込みます。`deadline.c` の中の時計の呼び出しはテストの `mock_cplat` を通り、注入の経路は内部ヘッダーの `static inline` の関数のときと同じになります。

#### 確認の方法

- Linux と Windows で `test/src/libcplatTest/clock/deadlineTest` を実行します。時計の取得の失敗は、`mock_cplat` の `cplat_monotonic_time_now` で注入します。次を確かめます。
    - 時間幅 0 の期限の作成、残り時間、残り時間のミリ秒で、`cplat_monotonic_time_now` が呼ばれず (`Times(0)`)、`no_wait` が 1、残り時間が 0、ミリ秒が 0 であること。
    - 無期限のミリ秒が -1 であること、期限の前のミリ秒が切り上げで 1 以上であること、`INT32_MAX` を超える残り時間が `INT32_MAX` に飽和すること。
    - `sizeof(cplat_deadline)` が 24 であること。
- Linux と Windows で `test/src/libcplatTest/exportTest` を実行し、5 つの関数の公開とシグネチャを確かめます。
- 置き換えの後、Linux で `prod/libsrc/cplat`、`prod/src/cmd/etw-viewer`、`prod/src/cmd/pinned-prompt` の `make` を実行し、取り込みの削除でビルドが壊れていないことを確かめます。
- 置き換えの後、Linux で、置き換えたソースを試すテストのディレクトリ (`test/src/libcplatTest/sync/syncTest`、`net/socketTest`、`runtime/processTest`、`service/serviceTest`、`service/serviceLinuxTest`) の `make` と `make test` を実行し、合格することを確かめます。既存のテストの期待値は変えません。例外は、`syncClockFailureTest.cc` の `expired` の確認の削除だけです。
- Windows 側のセッションで、同じビルドと、同じディレクトリ (`service/serviceLinuxTest` に代えて `service/serviceWindowsTest`) のテストを実行します。libcplat の全体テストは CI で確かめます。
- `git grep` で、`app/cplat` に `wait_deadline.h` のファイルがなく、`prod/` と `test/` に `cplat/base/wait_deadline.h` と `cplat_internal_wait_` がないことを確かめます。
- `python3 app/general/bin/check_functional_spec.py` に指摘がないことを確かめます。

### M4 cplat_ipc の新設と、汎用 IPC の移設と改名

汎用 IPC を、cplat の機能のカテゴリ `ipc` として、`app/cplat/prod/libsrc/cplat_ipc/` の共有ライブラリへ移します。全体としては cplat であり、カテゴリ `ipc` だけが cplat の別の共有ライブラリにある、という扱いです。

#### ライブラリ

- 名前は `cplat_ipc` です。出力は Linux が `app/cplat/prod/lib/libcplat_ipc.so`、Windows が `app/cplat/prod/lib/libcplat_ipc.dll` (makefw の既定の命名) です。
- `app/cplat/prod/libsrc/cplat_ipc/` に、テンプレートの `makefile`、`makepart.mk`、`exports.map` を置きます。
- `makepart.mk` には、次を書きます。
    - `LIB_TYPE = shared`、`LIBS += cplat`。
    - Windows: `CFLAGS` と `CXXFLAGS` に `/DCPLAT_IPC_EXPORTS` を指定します。`ws2_32` は `prod/include/cplat/base/windows_sdk.h` の `#pragma comment(lib, "ws2_32.lib")` でリンクするため、`makepart.mk` には書きません。
    - Linux: `LDFLAGS += -Wl,-z,origin -Wl,-rpath,'$$ORIGIN'` (`libcplat.so` を同じディレクトリから解決する) と、`LDFLAGS += -Wl,--version-script="$(CURDIR)/exports.map"`。
- `exports.map` は、公開する 9 つの関数の名前を明示し、ほかを `local: *;` にします。`cplat_ipc_*` の型の指定にしない理由は、内部の識別子 (`cplat_ipc_internal_*`) も同じ型に合うためです。
- `app/cplat/prod/libsrc/makelocal.mk` の `SUBDIRS` に、`cplat` の後へ `cplat_ipc` を加えます。`SUBDIRS` を指定すると、その順に 1 つずつ処理します (`framework/makefw/docs/subfolder-compilation.md` の 88 行)。
- ソースのディレクトリは分けません。8 つのソースを `prod/libsrc/cplat_ipc/` の直下に置きます。

#### ファイルの移動先

Table: 移すファイルと移動先

| 現在 (`app/process-orchestration-sample/`) | 移動先 (`app/cplat/`) | 備考 |
| --- | --- | --- |
| `prod/include/process_orchestration/ipc.h` | `prod/include/cplat/ipc/ipc.h` | 公開ヘッダー。インクルード ガードは `CPLAT_IPC_IPC_H` |
| (新設) | `prod/include/cplat/ipc/ipc_export.h` | 公開の修飾子 `CPLAT_IPC_EXPORT` と `CPLAT_IPC_API` |
| `prod/include_internal/process_orchestration/ipc_protocol.h` | `prod/include_internal/cplat_ipc/ipc_protocol.h` | 内部ヘッダー |
| `prod/include_internal/process_orchestration/ipc_transport.h` | `prod/include_internal/cplat_ipc/ipc_transport.h` | 内部ヘッダー。期限の型と関数の宣言 (32 行から 37 行、148 行から 186 行) は削除し、`cplat/clock/deadline.h` を取り込む |
| `prod/include_internal/process_orchestration/ipc_win_security.h` | `prod/include_internal/cplat_ipc/ipc_win_security.h` | 内部ヘッダー (Windows) |
| (新設) | `prod/include_internal/cplat_ipc_internal.h` | 集約のヘッダー。`<cplat/ipc/ipc.h>` と、`cplat_ipc/` の 3 つのヘッダーを取り込む (`prod/include_internal/cplat_internal.h` と同じ形) |
| `prod/libsrc/process_orchestration/ipc/ipc_client.c` | `prod/libsrc/cplat_ipc/ipc_client.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_endpoint.c` | `prod/libsrc/cplat_ipc/ipc_endpoint.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_protocol.c` | `prod/libsrc/cplat_ipc/ipc_protocol.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_server.c` | `prod/libsrc/cplat_ipc/ipc_server.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` | `prod/libsrc/cplat_ipc/ipc_transport_pipe_windows.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c` | `prod/libsrc/cplat_ipc/ipc_transport_unix_linux.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` | `prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_win_security.c` | `prod/libsrc/cplat_ipc/ipc_win_security.c` | |
| `prod/libsrc/process_orchestration/ipc/ipc_deadline.c` | (移さずに削除) | M3 の公開関数へ置き換える |
| `prod/libsrc/process_orchestration/ipc/makefile` | (削除) | `prod/libsrc/cplat_ipc/makefile` はテンプレートから作る |

- ソースのファイル名 (`ipc_*.c`) は変えません。テストのディレクトリ名とスイート名は、ソースのファイル名から導かれるためです。
- 内部ヘッダーのインクルード ガードは、`CPLAT_IPC_INTERNAL_IPC_PROTOCOL_H`、`CPLAT_IPC_INTERNAL_IPC_TRANSPORT_H`、`CPLAT_IPC_INTERNAL_IPC_WIN_SECURITY_H`、`CPLAT_IPC_INTERNAL_H` (集約) とします。
- ソースとヘッダーの `#include <process_orchestration/ipc*.h>` は、`<cplat/ipc/ipc.h>` と `<cplat_ipc/ipc_*.h>` へ替えます。
- `cplat_ipc` は、cplat の公開ヘッダーだけを取り込みます。cplat の内部ヘッダー (`prod/include_internal/cplat/`、`cplat_internal.h`) は使いません。

#### 公開の修飾子と呼び出し規約

- `prod/include/cplat/ipc/ipc_export.h` は、`cplat/base/dll_exports.h` の `CPLAT_DLL_EXPORT(CPLAT_IPC)` と `CPLAT_DLL_API(CPLAT_IPC)` で、`CPLAT_IPC_EXPORT` と `CPLAT_IPC_API` を定義します。形は `app/override-sample/prod/include/override/override_export.h` の 56 行から 69 行と同じで、`CPLAT_IPC_STATIC` と `CPLAT_IPC_EXPORTS` の既定値 0 と、Doxygen 用の `#ifdef DOXYGEN` の分岐を持ちます。
- `cplat/cplat_export.h` の `CPLAT_EXPORT` は再利用しません。`cplat_ipc` を `/DCPLAT_EXPORTS` でビルドすると、`cplat_*` の宣言まで `dllexport` になるためです。
- 公開関数の Windows の呼び出し規約は、`CPLAT_IPC_API` (`__stdcall`) です。現在の `POS_API` (`__cdecl`) から変わります。ハンドラーのコールバックの型 (`cplat_ipc_handler_fn`) は、cplat の公開のコールバックの型と同じく、呼び出し規約を付けません。
- この app の `prod/include/process_orchestration/export.h` (`POS_EXPORT`、`POS_API`) は、オーケストレーターの公開ヘッダーが使うため、この app に残します。

#### 公開 API の改名

Table: 公開 API の識別子の改名

| 種類 | 現在 | 変更後 |
| --- | --- | --- |
| 関数 (9 個) | `pos_ipc_call`、`pos_ipc_client_open`、`pos_ipc_client_call`、`pos_ipc_client_close`、`pos_ipc_server_create`、`pos_ipc_server_register_handler`、`pos_ipc_server_start`、`pos_ipc_server_stop`、`pos_ipc_server_dispose` | `cplat_ipc_call`、`cplat_ipc_client_open`、`cplat_ipc_client_call`、`cplat_ipc_client_close`、`cplat_ipc_server_create`、`cplat_ipc_server_register_handler`、`cplat_ipc_server_start`、`cplat_ipc_server_stop`、`cplat_ipc_server_dispose` |
| 型 | `pos_ipc_scope`、`pos_ipc_backend`、`pos_ipc_access_mode`、`pos_ipc_access_policy`、`pos_ipc_endpoint`、`pos_ipc_client`、`pos_ipc_server`、`pos_ipc_handler_fn`、`pos_ipc_server_options` | `cplat_ipc_` を接頭辞とする同じ名前 (`cplat_ipc_scope` など) |
| 列挙子 | `POS_IPC_SCOPE_*`、`POS_IPC_BACKEND_*`、`POS_IPC_ACCESS_*` | `CPLAT_IPC_SCOPE_*`、`CPLAT_IPC_BACKEND_*`、`CPLAT_IPC_ACCESS_*` |
| マクロ | `POS_IPC_DEFAULT_MAX_PAYLOAD_SIZE`、`POS_IPC_DEFAULT_WORKER_COUNT`、`POS_IPC_DEFAULT_MAX_CONNECTIONS`、`POS_IPC_DEFAULT_IDLE_TIMEOUT_SECONDS`、`POS_IPC_DEFAULT_IO_TIMEOUT_SECONDS`、`POS_IPC_DEFAULT_STOP_TIMEOUT_SECONDS`、`POS_IPC_MAX_HANDLERS` | `CPLAT_IPC_` を接頭辞とする同じ名前 |

関数のシグネチャは、改名と呼び出し規約のほかは変えません。

#### 内部の識別子の改名

内部の関数、型、マクロの接頭辞は `cplat_ipc_internal_*`、マクロは `CPLAT_IPC_INTERNAL_*` です。

Table: 内部の識別子の改名の例

| 現在 | 変更後 |
| --- | --- |
| `pos_ipc_transport_ops`、`pos_ipc_transport_conn`、`struct pos_ipc_transport_reactor`、`pos_ipc_transport_get_ops`、`pos_ipc_transport_unix_linux_ops` など | `cplat_ipc_internal_transport_ops`、`cplat_ipc_internal_transport_conn`、`struct cplat_ipc_internal_transport_reactor`、`cplat_ipc_internal_transport_get_ops`、`cplat_ipc_internal_transport_unix_linux_ops` など |
| `pos_ipc_resolved_endpoint`、`pos_ipc_endpoint_resolve` | `cplat_ipc_internal_resolved_endpoint`、`cplat_ipc_internal_endpoint_resolve` |
| `pos_ipc_frame_*` | `cplat_ipc_internal_frame_*` |
| `pos_ipc_win_*` | `cplat_ipc_internal_win_*` |
| `POS_IPC_FRAME_*`、`POS_IPC_UNIX_PATH_MAX`、`POS_IPC_ABSTRACT_NAME_MAX`、`POS_IPC_RESOLVED_ADDR_MAX`、`POS_IPC_WIN_SID_STRING_MAX` | `CPLAT_IPC_INTERNAL_FRAME_*`、`CPLAT_IPC_INTERNAL_UNIX_PATH_MAX`、`CPLAT_IPC_INTERNAL_ABSTRACT_NAME_MAX`、`CPLAT_IPC_INTERNAL_RESOLVED_ADDR_MAX` など |
| ソースの中だけのマクロ (`POS_IPC_DEFAULT_NAMESPACE`、`POS_IPC_DEFAULT_INSTANCE`、`POS_IPC_MAX_EVENT_BATCH`、`POS_IPC_DISCARD_CHUNK_SIZE`、`POS_IPC_PIPE_*`、`POS_IPC_IOCP_KEY_*`) | `CPLAT_IPC_INTERNAL_` を接頭辞とする同じ名前 |
| `pos_ipc_deadline` と、`pos_ipc_deadline_*`、`pos_ipc_timespan_*` の 5 つの関数 | M3 の `cplat_deadline` と公開関数 (内部の識別子は残さない) |

- ファイルの中だけの `static` の関数 (`resolve_abstract_name`、`finish_header`、`accept_peer` など) は改名しません。
- テストの inject のアクセサーの名前 (`ipc_*_inject_*`) は、ソースのファイル名に従うため変えません。
- `CPLAT_IPC_INTERNAL_WIN_SID_STRING_MAX` は、M5 の置き換えで使われなくなる場合は削除します。

#### Doxygen

- `cplat/ipc/ipc.h` の公開の宣言に `@ingroup CPLAT_IPC` を付けます。
- `prod/include/cplat.h` のグループの一覧のコメント (51 行から 187 行) の、`CPLAT_HASHTABLE` と `CPLAT_LOCALE` の間に、`@defgroup CPLAT_IPC プロセス間通信 (ipc)` を加えます。説明には、別の共有ライブラリ `libcplat_ipc` で提供し、`cplat.h` は取り込まないため `#include <cplat/ipc/ipc.h>` を個別に取り込むことを書きます。`cplat.h` の `#include` の一覧には加えません。
- cplat の Doxygen の入力 (`prod/Doxyfile.part.public` の `INPUT = include ./README.md`、`prod/Doxyfile.part.internal` の `INPUT = .`) は、変えずに新しいファイルを含みます。

#### 確認の方法

- Linux で `app/cplat` の `make` を実行し、`libcplat_ipc.so` ができることと、`nm -D --defined-only` の公開シンボルが 9 つの関数だけであること、`readelf -d` の `RPATH` が `$ORIGIN` であることを確かめます。
- `git grep` で、`app/cplat` に `pos_ipc`、`POS_IPC`、`POS_API`、`POS_EXPORT`、`process_orchestration` がないことを確かめます。
- Windows 側のセッションで `app/cplat` の `make` を実行し、`libcplat_ipc.dll` ができることを確かめます。

### M5 移設の際の cplat の規範への適合

移す 8 つのソースを、cplat の規範 (`app/cplat/docs/coding-guideline.md`) に合わせ、cplat の公開関数で置き換えられる処理を置き換えます。行番号は、移す前のファイル (`prod/libsrc/process_orchestration/ipc/`) のものです。

#### cplat_snprintf の戻り値の誤用の修正

- 対象は `ipc_endpoint.c` の 5 か所です (170 行と 172 行、190 行と 193 行、299 行と 304 行と 308 行、360 行と 362 行と 367 行と 374 行、396 行と 397 行)。いずれも `cplat_snprintf` の戻り値を書き込んだ文字数として扱っています。`cplat_snprintf` の戻り値は `CPLAT_OK` (0) か負の結果コードです (`app/cplat/prod/include/cplat/crt/stdio.h` の 126 行から 146 行)。
- 各箇所を、`cplat_snprintf` の結果コードを判定し、`CPLAT_OK` でなければ、その箇所が現在返している結果コード (名前付きパイプの名前とディレクトリは `CPLAT_ERR_BUFFER_TOO_SMALL`、抽象名と Windows のソケットのパスは `CPLAT_ERR_INVALID_ARGUMENT`) を返す形へ改めます。
- 長さが要る箇所は、成功の後に `strlen` で長さを求めます (`app/cplat/docs/coding-guideline.md` の 599 行)。
    - Linux の抽象名 (308 行): `strlen` の長さが `CPLAT_IPC_INTERNAL_ABSTRACT_NAME_MAX` (107) を超える場合に `CPLAT_ERR_INVALID_ARGUMENT` を返します。
    - Windows のソケットのパス (374 行): `strlen` の長さが `CPLAT_IPC_INTERNAL_UNIX_PATH_MAX` (108) 以上の場合に `CPLAT_ERR_INVALID_ARGUMENT` を返します。
- この修正で、名前の長さの検査が働きます。Windows の待ち受けは、長すぎる名前を、ディレクトリの作成 (`cplat_makedirs`、`ipc_transport_unix_windows.c` の 687 行) とミューテックスの取得の前に拒否します。外から見える結果コードは変わりません。

#### 規範の違反と、移設に伴う整理

- **戻り値の破棄**: `ipc_endpoint.c` の 341、342、358 行の `(void)cplat_snprintf(...)` の戻り値を検査し、`CPLAT_OK` でなければその結果コードを返します。`cplat_path_normalize_sep(...)` は引数のポインターを返し、失敗を表さないため、共通の規範の「戻り値が失敗を表さない関数」に従って `(void)` を外し、戻り値を受け取らずに呼びます。直前の `strlen` の検査により実際には失敗しないため、テストは `mock_cplat` で失敗を注入するか、到達できない理由をテストのコメントに残します。
- **アトミック操作**: `ipc_transport_pipe_windows.c` の `volatile LONG` (50、72 行) を `cplat_atomic_i32` に、`Interlocked*` の呼び出し (546、700、701、714、715、847、849、921、969、971、998 行) を `cplat/sync/atomic.h` の `cplat_atomic_load_i32`、`cplat_atomic_store_i32`、`cplat_atomic_fetch_add_i32`、`cplat_atomic_fetch_sub_i32`、`cplat_atomic_compare_exchange_i32` へ置き換えます。
    - cplat に `fetch_or` と `fetch_and` がないため、`InterlockedOr` と `InterlockedAnd` (5 か所) は、ファイルの中の `static` の関数で、比較交換のループとして書き直します。
    - メモリ順序は、`Interlocked*` が完全な障壁であることに合わせて `CPLAT_MEMORY_ORDER_SEQ_CST` を使います。順序の理由のコメントを付けます (`app/cplat/docs/coding-guideline.md` の 907 行から 931 行)。
- **バイト順の変換**: `ipc_transport_unix_windows.c` の 1273 行の `htonl(INADDR_LOOPBACK)` を `cplat_hton32(INADDR_LOOPBACK)` へ置き換えます。
- **`*W` の API の理由のコメント**: `CreateEventW` (`ipc_transport_pipe_windows.c` の 1135 行)、`WSASocketW` (`ipc_transport_unix_windows.c` の 1348 行)、`CreateMutexW` (同 1382 行)、`ConvertStringSecurityDescriptorToSecurityDescriptorW` (`ipc_win_security.c` の 127 行) に、`*U` 版を使わない理由のコメントを付けます (`app/cplat/docs/coding-guideline.md` の 851 行)。理由は、cplat に該当の `*U` 版がないことと、文字列が関与しないか、ワイド文字列のまま完結することです。`ConvertSidToStringSidW` (`ipc_win_security.c` の 65 行) は、下の現在のユーザーの取得の置き換えで呼び出しがなくなります。
- **非ブロッキングの `connect` の `EINTR`**: `ipc_transport_unix_linux.c` の 312 行から 345 行は、`connect` が `EINPROGRESS` または `EAGAIN` を返した場合だけ、書き込み可能の待機 (`wait_fd_ready` の `POLLOUT`) と `getsockopt` の `SO_ERROR` で完了を判定し、`EINTR` はエラーとしてソケットを閉じます。315 行の条件に `EINTR` を加え、`EINTR` の場合も `connect` を呼び直さず、同じ書き込み可能の待機と `SO_ERROR` で完了を判定します (`app/cplat/docs/coding-guideline.md` の 426 行から 432 行)。
- **`_GNU_SOURCE`**: `ipc_transport_unix_linux.c` の 13 行から 15 行の `#define _GNU_SOURCE` を削除します。`app/cplat/makepart.mk` が cplat の全翻訳単位に `_GNU_SOURCE` を与えるためです。

#### 規範との差のうち、任意の 4 件

- **`Sleep`**: `ipc_transport_pipe_windows.c` の 345 行の `Sleep(5U)` (`ERROR_PIPE_BUSY` の再試行) を、`cplat_timespan_from_milliseconds` で作った 5 ミリ秒の時間幅を渡す `cplat_sleep` へ置き換えます。テストが `Sleep` の mock に期待値を設定している場合は、`mock_cplat` の `cplat_sleep` へ替えます。
- **リアクターの `poll` の `EINTR`**: `ipc_transport_unix_linux.c` の 793 行から 802 行は、`EINTR` で事象 0 件として早く戻ります。`EINTR` の場合は、期限から残り時間を計算し直して待ち続ける形へ改めます (`app/cplat/docs/coding-guideline.md` の 428 行)。
- **ワイド文字の書式化**: `_snwprintf_s(..., _TRUNCATE, ...)` (`ipc_win_security.c` の 118、122 行、`ipc_transport_unix_windows.c` の 1372 行) を、UTF-8 の領域への `cplat_snprintf` と、`cplat_utf8_to_wstr` (`app/cplat/prod/include/cplat/crt/wchar_conv.h` の 89 行) によるワイド文字への変換へ置き換えます。どちらの結果コードも検査し、切り詰めを失敗として扱います。
- **`windows.h` の取り込み**: `ipc_transport_pipe_windows.c` の 22 行、`ipc_win_security.h` の 27 行の `#include <windows.h>` と、`ipc_transport_unix_windows.c` の 22 行から 25 行の `winsock2.h`、`ws2tcpip.h`、`windows.h` の取り込みを、`#include <cplat/base/windows_sdk.h>` へ置き換えます。`afunix.h` と `sddl.h` は、その後に個別に取り込みます。`ipc_win_security.c` の 25 行の `#pragma comment(lib, "advapi32.lib")` は、`windows_sdk.h` と重複するため削除します。

#### cplat の公開関数による置き換え

- **期限の計算**: IPC のソースの `pos_ipc_deadline` と 5 つの関数の呼び出しを、M3 の `cplat_deadline` と公開関数へ置き換えます。トランスポートの操作の表の引数の期限の型も `cplat_deadline` にします。
- **現在のユーザーの取得 (Linux)**: `ipc_endpoint.c` の 304 行から 305 行の `geteuid()` を、`cplat_account_get_current(CPLAT_ACCOUNT_KIND_USER, CPLAT_ACCOUNT_CURRENT_EFFECTIVE, ...)` と `cplat_account_id_to_string` へ置き換えます。書式は `%lu` から、変換した文字列の `%s` になります。Linux の `uid_t` は 32 ビットの符号なしのため、名前は変わりません。`resolve_abstract_name` に詳細エラーの引数を加え、取得の失敗の結果コードを返します。`<unistd.h>` と `<sys/types.h>` は、使われなくなれば取り込みを外します。
- **現在のユーザーの取得 (Windows)**: `ipc_win_security.c` の 38 行の `pos_ipc_win_get_current_user_sid_string` の取得を、`cplat_account_get_current(CPLAT_ACCOUNT_KIND_USER, CPLAT_ACCOUNT_CURRENT_REAL, ...)` と `cplat_account_id_to_string` へ置き換えます。結果は UTF-8 になります。
    - 呼び出し元のミューテックスの名前のハッシュ (`ipc_transport_unix_windows.c` の 1365 行、1402 行の `fnv1a_64_wide`) は、UTF-8 のバイトごとのハッシュへ替えます。SID の文字列は ASCII のため、ハッシュの値は変わりません。
    - SDDL の組み立て (`ipc_win_security.c` の 105 行) は、UTF-8 で組み立ててからワイド文字へ変換します (上の「ワイド文字の書式化」)。
    - SID の文字列の領域は、`CPLAT_ACCOUNT_ID_TEXT_SIZE` (192 バイト) を使います。
    - 確保を行わなくなるため、この取得の `CPLAT_ERR_OUT_OF_MEMORY` の経路はなくなります。`ipcWinSecurityTest` の 2 つのテスト (`GetCurrentUserSidStringTokenUserAllocationFailure` の 95 行、`MakeOwnerSecurityTokenUserAllocationFailure` の 116 行) は、`mock_cplat` の `cplat_account_get_current` の失敗の注入へ書き直します。
- 置き換えない処理 (別のプロセスのユーザーの確認、接続相手の uid の確認、所有者だけに許可するセキュリティ属性の作成) は、現在の処理を改名だけで移します (残課題 BL-002、BL-003)。
- 事前の条件で値が常に決まる条件 (残課題 BL-012。`ipc_server.c` の 3 か所と、`ipc_transport_unix_linux.c` の `EWOULDBLOCK` の比較 4 か所と `entry == NULL`) は、そのまま移します。

#### 確認の方法

- Linux で、`cplat_ipc` の単体テスト (M8) と `ipcIntegrationTest` を実行します。名前の長さの境界 (107 バイトの抽象名を受け付け、108 バイトを拒否する) と、リアクターの `poll` の `EINTR` の後も期限まで待ち続けること (`mock_libc` の `poll`) を、テストで確かめます。
- Linux の `ipcTransportUnixLinuxTest` に、`connect` が `EINTR` を返すテストを 1 件加えます。`EINPROGRESS` と `EAGAIN` の既存のテスト (`ipcTransportUnixLinuxTest.cc` の 458 行から 511 行の `ClientConnectCompletesInProgressConnection` と `ClientConnectCompletesAfterEagain`) と同じ形で、testfw の `mock_socket` の `connect` が実際に接続した後に `EINTR` を返し、`connect` を 1 回だけ呼んで接続が完了することを確かめます。
- Windows 側のセッションで、次を確かめます。
    - 長すぎるソケットのパスを、`cplat_makedirs` を呼ぶ前に `CPLAT_ERR_INVALID_ARGUMENT` で拒否すること (`ipcTransportUnixWindowsTest`)。
    - 実際のユーザーで、`cplat_account_id_to_string` の SID の文字列が `ConvertSidToStringSidW` の結果と一致すること。一時的な確認のプログラムまたはテストで比べます。
    - 置き換えの前後で、同じユーザーとエンドポイントのミューテックスの名前のハッシュの部分が同じであること。
    - SDDL による名前付きパイプとディレクトリの保護が変わらないこと (`ipcTransportPipeProtectionTest`、`ipcWinSecurityTest`)。
- `app/cplat/docs/coding-guideline.md` の 962 行から 966 行の検証の検索で、`cplat_ipc` に `volatile` と `Interlocked` の直接の使用がないことを確かめます。

#### ipc_endpoint.c の単体テストと ws2_32 のリンクの指定

M5 の作業の後、M6 の後に、次の 2 つを行います。

- **`ipcEndpointTest`**: `app/cplat/test/src/libcplat_ipcTest/ipcEndpointTest/` (`makefile`、`makepart.mk`、`ipcEndpointTest.cc`) を新設し、`prod/libsrc/cplat_ipc/ipc_endpoint.c` を `TEST_SRCS` に置きます。`makepart.mk` の形は、ほかの 6 つの単体テストと同じです (実ライブラリをリンクせず `mock_cplat` と `mock_libc` を使い、対象のソースが参照するほかの `cplat_ipc` のソースを `ADD_SRCS` に並べる)。ほかのテストの `ADD_SRCS` は変えません。
    - 確かめる内容: `cplat_ipc_internal_endpoint_resolve` の名前の解決 (Linux の抽象名、Windows のソケットのパスと名前付きパイプの名前) の正常系、名前の長さの境界、引数の検査、`mock_cplat` による `cplat_snprintf` と `cplat_account_*` の失敗の注入。`cplat_ipc_internal_transport_get_ops` の通信方式ごとの結果。
    - 到達できない分岐は、テストのファイルの末尾に理由のコメントを置きます。
- **`ws2_32` のリンクの指定**: `prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` の `#pragma comment(lib, "ws2_32.lib")` を削除します。`ws2_32` は、libcplat 本体と同じく `prod/include/cplat/base/windows_sdk.h` の `#pragma comment(lib, "ws2_32.lib")` でリンクし、`cplat_ipc` とそのテストの `makepart.mk` には `LIBS += ws2_32` を書きません。

### M6 OS から見える名前と電文の署名の値の変更

OS から見える既定の名前と接頭辞に含まれる `pos` を、`cplat-ipc` へ変えます。名前の組み立ての形は変えず、文字列だけを変えます。汎用 IPC には、ログやイベントの名前はありません。

Table: OS から見える名前の変更

| 名前 | 場所 (移す前) | 現在 | 変更後 |
| --- | --- | --- | --- |
| 既定の名前空間 | `ipc_endpoint.c` の 29 行 (`POS_IPC_DEFAULT_NAMESPACE`)、`ipc.h` の 123 行のコメント | `pos` | `cplat-ipc` |
| Linux の抽象名 (USER スコープ) | `ipc_endpoint.c` の 304 行 | `pos-u<uid>-<ns>-<inst>-<target>` | `cplat-ipc-u<uid>-<ns>-<inst>-<target>` |
| Linux の抽象名 (CUSTOM スコープ) | `ipc_endpoint.c` の 299 行 | `pos-c-<hash>-<ns>-<target>` | `cplat-ipc-c-<hash>-<ns>-<target>` |
| Windows の二重起動の検出のミューテックス | `ipc_transport_unix_windows.c` の 1372 行 | `Global\pos-<hash>` | `Global\cplat-ipc-<hash>` |
| Windows の名前付きパイプ (USER スコープ) | `ipc_endpoint.c` の 190 行 | `\\.\pipe\<ns>-u-<hash>-<inst>-<target>` | 形は変えない。既定の名前空間では `\\.\pipe\cplat-ipc-u-<hash>-<inst>-<target>` |
| Windows の名前付きパイプ (CUSTOM スコープ) | `ipc_endpoint.c` の 170 行 | `\\.\pipe\<ns>-c-<hash>-<target>` | 形は変えない。既定の名前空間では `\\.\pipe\cplat-ipc-c-<hash>-<target>` |
| Windows の Unix ドメイン ソケットのディレクトリ (USER スコープ) | `ipc_endpoint.c` の 396 行 | `<一時ディレクトリ>/<ns>/<inst>/<target>.sock` | 形は変えない。既定の名前空間では `<一時ディレクトリ>/cplat-ipc/<inst>/<target>.sock` |

- `<uid>`、`<hash>`、`<ns>`、`<inst>`、`<target>` は、それぞれ実効ユーザーの uid、FNV-1a の 64 ビットのハッシュ (16 桁の 16 進)、名前空間、インスタンス名、宛先名です。
- 既定の名前空間の Linux の抽象名は、`pos-u1000-pos-default-` (22 バイト) から `cplat-ipc-u1000-cplat-ipc-default-` (34 バイト) になり、宛先名に使える長さが 12 バイト短くなります。上限 (107 バイト) は変えません。
- 移すテスト (M8) が名前空間に明示している `"pos"` (9 つのファイルの 11 か所) は、既定の名前空間と同じ `"cplat-ipc"` へ替えます。テスト専用の名前空間は設けません。対象は、`ipcClientTest.cc` の 322 行、`ipcServerTest.cc` の 289 行、`ipcServerApiTest.cc` の 122 行、`ipcServerEventTest.cc` の 644 行、`ipcTransportUnixWindowsTest.cc` の 153 行と M5 で追加する `TooLongSocketPathIsRejectedBeforeMakedirs`、`ipcIntegrationTest.cc` の 65 行と 87 行、`ipcIntegrationBackendTest.cc` の 117 行、`ipcIntegrationLinuxRawTest.cc` の 92 行、`ipcIntegrationWindowsRawTest.cc` の 204 行です。名前の期待値 (`ipcIntegrationTest.cc` の 73 行の `"pos-u"`、`ipcIntegrationLinuxRawTest.cc` の 49 行の `"pos-c-..."` など) と、名前の形を説明するコメントも合わせて替えます。
- 移すテストが自分で作る一時ディレクトリの接頭辞 (7 か所: `ipcClientTest.cc` の `"pos_c_"`、`ipcServerTest.cc` の `"pos_s_"`、`ipcServerApiTest.cc` の `"pos_a_"`、`ipcTransportUnixWindowsTest.cc` の `"pos_uw_"`、`ipcIntegrationBackendTest.cc` の `"pos_u_"`、`ipcIntegrationLinuxRawTest.cc` の `"pos_raw_"`、`ipcIntegrationWindowsRawTest.cc` の `"pos_wraw_"`) を `cplat_ipc_` 接頭辞 (`"cplat_ipc_c_"` など) へ替えます。また、トランスポートのテストが直接組み立てるアドレス (3 か所: `ipcTransportUnixLinuxTestSupport.h` の `"pos-transport-test-%u-%u"`、`ipcTransportPipeTest.cc` の `"\\\\.\\pipe\\pos-transport-test-%u-%u"`、`ipcTransportPipeProtectionTest.cc` の `"\\\\.\\pipe\\pos-protection-test-%u-%u"`) を `cplat-ipc-` 接頭辞へ替えます。
- この app のコマンドとテストが明示している名前空間 `"pos"` (`prod/src/cmd/orchestrator-*/main.c` の 4 か所、`orchestratorClientTest.cc`、`orchestrationE2ETest.cc`) は、この app の名前空間のため変えません。
- `ipc.h` と `ipc_endpoint.c` の Doxygen コメントの名前の形の説明を、変更後の名前に合わせます。

#### 電文の署名の値

電文のヘッダーの署名 (`CPLAT_IPC_INTERNAL_FRAME_MAGIC`) の値を、PoC の略称に由来する `0x504F5349U` (ASCII の `"POSI"`) から、`0x43504943U` (ASCII の `"CPIC"`) へ変えます。署名は OS から見える名前ではなく、接続の相手に見える電文の値です。

- 定義は `prod/include_internal/cplat_ipc/ipc_protocol.h` の 1 か所です (移す前は `ipc_protocol.h` の 38 行から 39 行)。定義のコメントの `"POSI"` も `"CPIC"` へ替えます。
- プロトコルの版 (`CPLAT_IPC_INTERNAL_FRAME_VERSION`) は、現在の値 `2U` のまま変えません。版の不一致の判定と応答 (F4) の扱いも変えません。
- 署名の値を変えると、移す前の PoC の版との電文の互換性はなくなります。OS から見える名前も変わるため、移す前の版とは接続しません。互換の処理は設けません。
- 製品のソースとテストは、署名をマクロの名前で参照します。マクロを使わずに署名のバイト列を書いている、移すテストの 4 か所を、新しい値 (`0x43U, 0x50U, 0x49U, 0x43U`) へ替えます。
    - `ipcIntegrationLinuxRawTest.cc` の 120 行 (署名の先頭の 3 バイトの部分的な電文) と 171 行 (版の異なる要求のヘッダー)
    - `ipcIntegrationWindowsRawTest.cc` の 238 行 (版の異なる要求のヘッダー)
    - `ipcServerTest.cc` の 60 行 (`kV1RequestHeader`)

確認の方法:

- Linux の `ipcIntegrationTest` で、抽象名の接頭辞と長さの境界の期待値が、変更後の名前で合格することを確かめます。
- Linux の `ipcIntegrationTest` と `ipcServerTest` で、新しい署名のバイト列を使うテスト (版の不一致と、部分的な電文) が合格することを確かめます。
- `git grep` で、`app/cplat/prod/` と `app/cplat/test/src/libcplat_ipcTest/`、`app/cplat/test/src/integration/ipc/` に、`0x504F5349`、`0x50U, 0x4FU, 0x53U`、`"POSI"` がないことを確かめます。
- `git grep` で、`app/cplat/prod/libsrc/cplat_ipc/` と `app/cplat/prod/include/cplat/ipc/` に、`"pos`、`L"Global\\pos` の文字列がないことを確かめます。
- Windows 側のセッションで、名前付きパイプと Unix ドメイン ソケットのテストが合格することを確かめます。

### M7 runtime-bundle.mk による libcplat_ipc の選択

`libcplat_ipc` は、利用する app だけが選んで、実行ファイルのディレクトリへ複製します。

- `app/cplat/prod/runtime-bundle.mk` (1 行から 52 行) に、変数 `CPLAT_RUNTIME_BUNDLE_IPC` が `1` の場合だけ働く記述を加えます。
    - Linux は `libcplat_ipc.so`、Windows は `libcplat_ipc.dll` を、`$(APP_DIR)/cplat/prod/lib/` から `$(CPLAT_RUNTIME_OUTPUT_DIR)` へ複製する手順を、`cplat-runtime-bundle` に加えます。
    - 同じファイルを削除する手順を、`cplat-runtime-clean` に加えます。
    - 変数の意味と、取り込みの前に設定することを、ファイルの先頭のコメントに記載します。
- この app の `prod/makelocal.mk` の、`runtime-bundle.mk` の `include` の前に、`CPLAT_RUNTIME_BUNDLE_IPC := 1` を加えます。
- `runtime-bundle.mk` を取り込むほかの 4 つの app (`cplat`、`service-sample`、`struct-meta`、`tutorial`) は変えません。変数を設定しないため、複製は変わりません。

確認の方法:

- Linux で、この app の `make` の後に `prod/cbin/libcplat_ipc.so` があり、`make clean` の後にないことを確かめます。
- Linux で、`service-sample` の `make` の後に、その `prod/cbin` に `libcplat_ipc.so` がないことを確かめます。
- Windows 側のセッションで、この app の `prod/cbin/libcplat_ipc.dll` を確かめます。

### M8 IPC のテストの移設と、mock_cplat_ipc と exportTest の新設

#### テストの移動先

Table: 移すテストと移動先

| 現在 (`app/process-orchestration-sample/test/src/`) | 移動先 (`app/cplat/test/src/`) |
| --- | --- |
| `libprocess_orchestrationTest/ipcClientTest/` | `libcplat_ipcTest/ipcClientTest/` |
| `libprocess_orchestrationTest/ipcServerTest/` | `libcplat_ipcTest/ipcServerTest/` |
| `libprocess_orchestrationTest/ipcTransportPipeTest/` | `libcplat_ipcTest/ipcTransportPipeTest/` |
| `libprocess_orchestrationTest/ipcTransportUnixLinuxTest/` | `libcplat_ipcTest/ipcTransportUnixLinuxTest/` |
| `libprocess_orchestrationTest/ipcTransportUnixWindowsTest/` | `libcplat_ipcTest/ipcTransportUnixWindowsTest/` |
| `libprocess_orchestrationTest/ipcWinSecurityTest/` | `libcplat_ipcTest/ipcWinSecurityTest/` |
| `libprocess_orchestrationTest/ipc_test_alloc_inject.h` (M1) | `libcplat_ipcTest/cplat_ipc_test_alloc_inject.h` |
| `integration/ipcIntegrationTest/` | `integration/ipc/ipcIntegrationTest/` |
| (新設) | `libcplat_ipcTest/exportTest/` |

- 移すのは、管理対象のファイル (テストのソース、`*TestSupport.h`、inject の `.inject.c` と `.inject.h`、`makepart.mk`、テンプレートの `makefile`) です。テストのディレクトリへ取り込まれたソース (`ipc_server.c` など)、`bin/`、`obj/`、`results/` は、ビルドが生成する成果物のため移さず、移動先で作り直します。
- `app/cplat/test/src/libcplat_ipcTest/makefile` と `app/cplat/test/src/integration/ipc/makefile` は、テンプレートの `makefile` を置きます。
- makefw が生成する `.gitignore` は、移動先で生成し直して取り込み、移す前の場所の `.gitignore` は削除します。
- ディレクトリ名、テストのファイル名、スイート名は変えません。

#### テストの書き直し

- **識別子**: M4 の改名に合わせて、公開と内部の識別子、`#include` を替えます。文字列の中の関数名 (`StrEq("pos_ipc_server_create")` など) と、確認のタグのコメントの中の関数名も替えます。
- **共通のテストのヘッダー**: 各テストの取り込みを `#include "../cplat_ipc_test_alloc_inject.h"` へ替えます。
- **`makepart.mk`** (6 つの単体テスト):
    - `TEST_SRCS` を `$(MYAPP_DIR)/prod/libsrc/cplat_ipc/<ファイル>.c` へ替えます。
    - `cplat_ipc` の内部関数は共有ライブラリの外に見えないため、テストが使うほかの `cplat_ipc` のソースを `ADD_SRCS` に並べます。`ipcServerTest` は、`ipc_endpoint.c` がすべてのトランスポートの操作の表を参照するため、実質的に残りの 7 つのソースが要ります。`ipcServerTest` は、`cplat_monotonic_time_now` に時刻や失敗を注入するため、libcplat の `deadline.c` も `ADD_SRCS` で取り込みます (M3 の `syncTest` などと同じ理由)。
    - 実ライブラリ (`cplat_ipc`、`cplat`) はリンクせず、`LIBS += mock_cplat mock_libc` にします (testfw の置き換えのヘッダーが `TEST_SRCS` に常に適用されるため、`ipcEndpointTest` を含む 7 つの単体テストすべてで `mock_libc` を指定します)。`app/cplat/test/src/libcplatTest/account/accountLinuxTest/makepart.mk` と同じ形です。
    - `DEFINES += MOCK_CPLAT_ENABLE_CALLER` を指定します (確保の失敗を注入するテスト)。
    - Windows では、`app/cplat/test/makepart.mk` がすべてのテストに `/DCPLAT_STATIC` を与えます。それに加えて `/DCPLAT_IPC_STATIC` を指定します。`ws2_32` は `windows_sdk.h` の `#pragma comment(lib, "ws2_32.lib")` でリンクするため、`makepart.mk` には書きません。
- **`ipcIntegrationTest`**:
    - 結合テストのため `TEST_SRCS` を宣言しません (`app/cplat/test/src/integration/hashtable/hashtableIntegrationTest/makepart.mk` と同じ)。`LIBS += cplat_ipc cplat` を指定します。
    - 内部関数 `cplat_ipc_internal_endpoint_resolve` を 2 か所で呼ぶため、`ADD_SRCS` に `ipc_endpoint.c` と、その参照を満たすソースを並べます。Windows では、`ADD_SRCS` のソースのために `/DCPLAT_IPC_STATIC` を指定します。
- **要件の参照のコメント**: `// pos-req: id=POS-IPC-...; uuid=...` を、M10 で採番する `// cplat-req: id=CPLAT-IPC-...; uuid=...` へ替えます。
- **期待値を変えるテスト**: M5 と M6 で振る舞いを変える次のテストだけ、期待値を変えます。ほかのテストの期待値は変えません。
    - `ipcWinSecurityTest` の 2 つのテスト (確保の失敗から、アカウントの取得の失敗の注入へ)。
    - 名前の期待値 (M6)。
    - 署名のバイト列を直接書いているテスト (M6 の「電文の署名の値」)。
    - 名前の長さの検査 (M5 の `cplat_snprintf` の修正)。
    - リアクターの `poll` の `EINTR` (M5)。
    - `Sleep` の mock を使うテスト (M5)。
- **削除するテスト**: `ipcServerTest` の `IpcResultIsNotSentWhenDeadlineFails` は、M3 で時間幅 0 の期限の作成が時計を読まなくなり、注入する分岐に到達できないため削除します (M3 の「型と関数」)。`ipcTransportUnixLinuxTest` には、`wait_fd_ready` の残り時間のミリ秒の計算の失敗を注入するテストを 1 件加えます (M3 の公開関数への置き換えで、この app の期限の関数の中にあった分岐がテストの対象のソースへ移るため)。
- **BL-012**: テストのファイル末尾の、到達できない理由のコメントを、そのまま移します (ソースのパスと識別子は改名に合わせます)。

#### mock_cplat_ipc

- `app/cplat/test/libsrc/mock_cplat_ipc/` (テンプレートの `makefile`、`makepart.mk`、`mock_cplat_ipc.cc`、関数ごとのラッパー) と、`app/cplat/test/include/mock_cplat_ipc.h` を新設します。
- 対象は、`cplat_ipc` の公開の 9 つの関数です。形は `mock_cplat` に倣い (`app/cplat/docs/mock-cplat-guideline.md`)、宣言、`MOCK_METHOD`、`ON_CALL`、real delegate、`MOCK_WEAK_IMPL` のラッパー、Windows の `MOCK_CPLAT_IPC_LINK_IMPL` を設けます。
- 既定の動作は、実 `libcplat_ipc` の関数への委譲です。`mock_cplat` と同じく、共有ライブラリを動的に開いて関数を解決します。
- 既存の `mock_cplat` には加えません。
- 確認は、両 OS で `mock_cplat_ipc` のライブラリがビルドできることだけです。`mock_cplat_ipc` をリンクするテストはこの案件にないため、確認のためだけのテストは設けず、実行時の委譲 (共有ライブラリの関数の解決と、Windows の `MOCK_CPLAT_IPC_LINK_IMPL` によるリンクの保持) は確かめません。実行時の委譲が未確認であることは、残課題一覧の BL-013 に記録します。

#### exportTest

- `app/cplat/test/src/libcplat_ipcTest/exportTest/` (テンプレートの `makefile`、`makepart.mk`、`exportTest.cc`) を新設します。形は `app/cplat/test/src/libcplatTest/exportTest/` に倣います。
- 期待の表は、`cplat_ipc_*` の 9 つの関数の名前と、呼び出し規約を含むシグネチャの型です。Windows は、IDENT の manifest のシンボルを期待値に加えます (既存の `exportTest.cc` の 1302 行から 1305 行と同じ)。
- 共有ライブラリの全体の公開シンボルを、期待の表と完全に照合します。対象は `app/cplat/prod/lib/libcplat_ipc` に OS の拡張子を付けたものです。
- `makepart.mk` は `LIBS += cplat_ipc cplat` とし、`TEST_SRCS` は指定しません。

#### 確認の方法

- Linux で `app/cplat/test/src/libcplat_ipcTest/` と `app/cplat/test/src/integration/ipc/` の `make` と `make test` を実行し、すべて合格することを確かめます。各ディレクトリのテストの件数が、移す前より減っていないことを確かめます。
- Windows 側のセッションで、同じディレクトリのテストを実行します。
- `git grep` で、`app/process-orchestration-sample/test/` に、移したディレクトリが残っていないことを確かめます。

### M9 この app に残る部分の追従

#### 変更の対象と内容

- **ライブラリ**:
    - `prod/libsrc/process_orchestration/ipc/` を削除します。静的ライブラリ `libprocess_orchestration` は、`orchestrator/` の 2 つのソースだけになります。
    - `prod/libsrc/process_orchestration/makepart.mk` の `LIBS` に `cplat_ipc` を加えます (`LIBS += cplat_ipc cplat`)。
    - `prod/libsrc/process_orchestration/` の `SUBDIRS` の記載がある場合は、`ipc` を除きます。
- **オーケストレーターの公開ヘッダー**: `prod/include/process_orchestration/orchestrator.h` の 31 行の `#include <process_orchestration/ipc.h>` を `#include <cplat/ipc/ipc.h>` へ替え、`pos_ipc_*` の 12 か所を改名します。228 行と 239 行の `@ref pos_ipc_scope` と `@ref pos_ipc_backend` は、この app の Doxygen の入力の外の記号を指すため、`@ref` を使わずにバッククォートの表記 (`` `cplat_ipc_scope` ``) にします。
- **オーケストレーターのソース**: `prod/libsrc/process_orchestration/orchestrator/` の 20 か所の `pos_ipc_*` を改名します。`pos_orch_*` は変えません。
- **コマンド**:
    - `prod/src/cmd/` の 65 か所の `pos_ipc_*` と、`#include <process_orchestration/ipc.h>` の 4 行を改名します (`orchestrator-parent/main.c` の `#include <process_orchestration/ipc_transport.h>` 1 行は下のとおりです)。
    - `prod/src/cmd/makepart.mk` の `LIBS += process_orchestration cplat` に `cplat_ipc` を加えます (`LIBS += process_orchestration cplat_ipc cplat`)。
    - `prod/src/cmd/orchestrator-parent/main.c` の 14 行の `#include <process_orchestration/ipc_transport.h>` を `#include <cplat/clock/deadline.h>` へ替え、`pos_ipc_deadline`、`pos_ipc_deadline_from_timeout`、`pos_ipc_deadline_remaining` (720、761、773、880、884、931 行) を、`cplat_deadline`、`cplat_deadline_from_timespan`、`cplat_deadline_remaining` へ替えます。
- **テスト**:
    - `test/src/libprocess_orchestrationTest/orchestratorClientTest/` の 76 か所と、`test/src/integration/orchestrationE2ETest/` の 11 か所の `pos_ipc_*` を改名します (いずれも `pos_ipc` と `POS_IPC` の出現を大小文字を区別せずに数えた数)。
    - 両方の `makepart.mk` の `LIBS` に `cplat_ipc` を加えます (`process_orchestration cplat_ipc cplat` の順)。
    - `orchestrator_client.c` の確保の失敗の注入 (`mock_libc`) は変えません。
- **実行時の配置**: M7 のとおりです。
- **Doxygen**: `prod/Doxyfile.part` は変えません。生成し直すと IPC の頁は消えます。`docs/doxybook2/` は Git の管理外のため、手で変えません。

#### 確認の方法

- Linux で、この app の `make` と `make test` を実行し、`orchestratorClientTest` と `orchestrationE2ETest` が合格することを確かめます。
- `git grep` で、この app の `prod/`、`test/`、`README.md`、`AGENTS.md`、`docs/` (`docs/prompts/` を除く) に `pos_ipc`、`POS_IPC`、`process_orchestration/ipc` がないことを確かめます。
- `prod/src/cmd/orchestrator-parent/main.c` が IPC の内部ヘッダーを取り込んでいないことを確かめます。
- Windows 側のセッションで、この app の `make` と `make test` を実行します。

### M10 文書の更新

#### cplat の機能仕様

- `app/cplat/docs/functional-spec/ipc.md` を新設します。この app の `docs/functional-spec/ipc.md` の内容 (F3 の更新を含む) を、cplat の機能仕様の構成と記載規範に合わせて移します。
    - 要件文の主語は「cplat のプロセス間通信機能は」とします。
    - 要件 ID は `CPLAT-IPC-<種別>-NNN` とし、UUID はすべて新しく採番します。
    - 「概要」に、このカテゴリが別の共有ライブラリ `libcplat_ipc` で提供されることと、利用側がリンクと実行時の配置で選ぶことを記載します。関数名とヘッダー名は記載しません。
    - OS から見える名前の変更 (M6) に伴い、名前の上限の記載 (現在の `POS-IPC-CONS-002`) を見直します。

Table: 要件 ID の対応

| この app の要件 ID (廃止) | cplat の要件 ID (新規) |
| --- | --- |
| `POS-IPC-FUNC-001` から `POS-IPC-FUNC-010` | `CPLAT-IPC-FUNC-001` から `CPLAT-IPC-FUNC-010` (同じ順) |
| `POS-IPC-QUAL-001`、`POS-IPC-QUAL-002`、`POS-IPC-QUAL-003`、`POS-IPC-QUAL-005` | `CPLAT-IPC-QUAL-001`、`CPLAT-IPC-QUAL-002`、`CPLAT-IPC-QUAL-003`、`CPLAT-IPC-QUAL-004` |
| `POS-IPC-COMP-001`、`POS-IPC-COMP-002` | `CPLAT-IPC-COMP-001`、`CPLAT-IPC-COMP-002` |
| `POS-IPC-CONS-001`、`POS-IPC-CONS-002` | `CPLAT-IPC-CONS-001`、`CPLAT-IPC-CONS-002` |

- `app/cplat/docs/functional-spec/README.md` の文書の一覧 (29 行から 49 行) に、`[プロセス間通信 (ipc)](ipc.md)` の行を加えます。
- `app/cplat/docs/functional-spec-guideline.md` の「カテゴリごとの主語」の表に、`IPC` と「cplat のプロセス間通信機能」の行を加えます。

#### この app の機能仕様と文書

- この app の `docs/functional-spec/ipc.md` を削除し、`docs/functional-spec/README.md` の 24 行を削除します。`POS-IPC-*` の要件 ID と UUID は廃止し、再利用しません。
- `docs/functional-spec/orchestration.md` の 76 行と `docs/functional-spec/cli_tools.md` の 58 行の関連する機能仕様を、cplat の `ipc.md` (`../../../cplat/docs/functional-spec/ipc.md`) へ替えます。
- `docs/verification-guide.md` は、この app のオーケストレーターの手順の文書にします (下の「実機検証手順」)。
- `README.md` の 3 行と 18 行から 21 行の、IPC 層の説明とヘッダーのパスを、cplat の `cplat_ipc` を使う形へ替えます。

#### 実機検証手順

IPC 固有の実機検証の記録と観点を、cplat の新しい文書 `app/cplat/docs/ipc-manual-verification.md` (題名は「プロセス間通信の実機検証手順」) へ移します。名前は、cplat の既存の手順書 (`account-session-manual-verification.md`、`service-systemd-manual-verification.md`) に倣います。

Table: この app の `docs/verification-guide.md` の節の移し先

| 節 (移す前の行) | 移し先 | 内容の扱い |
| --- | --- | --- |
| 「Windows/MSVC でのビルドと自動テスト」(5 行から 55 行) | 両方に分ける | IPC のテスト (`ipcIntegrationTest`、`ipcTransportUnixLinuxTest`、`ipcTransportPipeTest`、`ipcServerTest`、`ipcClientTest`、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`) の説明と、「Windows でだけ確認できる項目」は cplat へ移す。この app のビルドの手順と、`orchestratorClientTest` と `orchestrationE2ETest` の説明は残す。cplat 側のビルドとテストの手順は、`app/cplat` の `cplat_ipc` のテストのディレクトリ (`test/src/libcplat_ipcTest/`、`test/src/integration/ipc/`) の手順に書き直す |
| 「Windows の AF_UNIX の接続相手の確認」(56 行から 80 行) | cplat | 調査の環境、手順、結果をそのまま移す |
| 「Windows でのトランスポート性能比較ベンチマーク」(81 行から 131 行) | 両方に分ける | 計測の結果の表と、Windows の既定のトランスポートを決める根拠 (要件 `CPLAT-IPC-COMP-002`) は cplat へ移す。計測のコマンド (`orchestrator-bench.exe`) の手順は、この app に残す |
| 「将来フェーズ向け: 共通サービス空間の検証観点」(132 行から 152 行) | cplat | 観点をそのまま移す (要件 `CPLAT-IPC-FUNC-005`) |

- 移す記載の識別子 (`POS_IPC_*`、`pos_ipc_*`)、テストのディレクトリの場所、要件の参照は、`cplat_ipc`、`CPLAT_IPC_*`、M8 の移動先、`CPLAT-IPC-*` (タグは `cplat-req`) へ替えます。
- cplat の手順書から、計測のコマンドの手順 (この app の `docs/verification-guide.md` の該当の節) へリンクします。この app の `docs/verification-guide.md` からは、移した節ごとに、cplat の手順書の該当の節へリンクします。
- この app の `docs/verification-guide.md` の題名と冒頭の説明は、オーケストレーターの Windows のビルド、テスト、性能の計測の手順の文書に合わせて替えます。`README.md` の 11 行のリンクの文言も合わせます。
- `ipc_transport_unix_windows.c` の 1144 行の `see: docs/verification-guide.md の「Windows の AF_UNIX の接続相手の確認」` は、移した後のソースで、cplat の手順書 (`docs/ipc-manual-verification.md`) の該当の節を指す記載に替えます。
- `app/cplat/docs/README.md` の手順書の一覧には、この案件では加えません。cplat の作業ツリーにある別の案件の未コミットの変更と衝突させないためです (「並行する案件との関係とコミットの順序」)。

#### チート シート

- `app/cplat/docs/api-cheatsheet.md` の「独自機能 API」に「プロセス間通信 (ipc)」の節を加え、9 つの関数と、公開ヘッダー、リンクするライブラリ (`cplat_ipc`)、実行時の配置の選択 (M7) を記載します。「公開関数名の補助索引」(1168 行) にも加えます。
- 時計の 5 つの関数は M3 のとおりです。

#### AGENTS.md と README

- `app/cplat/AGENTS.md`: 「公開 API と文書の同期」と「app 固有の規則」に、`cplat_ipc` の公開関数を追加・変更する場合は、`mock_cplat_ipc` と `test/src/libcplat_ipcTest/exportTest/exportTest.cc` を同じ変更で確認することを加えます。変更は [AGENTS とスキルの設計指針](../../../../general/docs/agents-and-skills-guideline.md) に従います。
- `app/process-orchestration-sample/AGENTS.md`: 「対象」を、汎用 IPC は cplat の `cplat_ipc` にあり、この app はその上に作ったプロセスとりまとめのサンプルである、という記載に替えます。「注意点」の汎用 IPC 層のパス (`prod/include/process_orchestration/ipc.h`、`prod/libsrc/process_orchestration/ipc/`) の記載は、この app から除きます。
- `app/cplat/docs/README.md` は変えません。

#### 確認の方法

- `python3 app/general/bin/check_functional_spec.py` に指摘がないことを確かめます。
- 変更した Markdown ごとに `python3 framework/docsfw/bin/text_style_jp.py --dry-run` を実行し、差分があれば `--in-place` を実行します。
- cplat の公開と内部、この app の Doxygen を生成し、`doxy.warn` に新しい内容がないことを確かめます。
- `git grep` で、`app/cplat/docs/ipc-manual-verification.md` に `POS_IPC`、`pos_ipc`、`POS-IPC`、`pos-req` がなく、この app の `docs/verification-guide.md` に IPC 固有の節 (接続相手の確認の調査、計測の結果の表、共通サービス空間の観点) が残っていないことを確かめます。
- 両方の文書の相互のリンクの先のファイルと見出しが存在することを確かめます。

### 作業の順序

#### 修正の段階

1. F1 (テストのリンクの構成)。ほかの項目のテストの追加より先に行います。
2. F2、F3、F4。`ipc_transport_pipe_windows.c` を F2 と F4 が、`ipc_transport_unix_windows.c` を F3 と F4 が変更するため、直列に進めます。
3. F5。`ipc_server.c` の変更 (F4) の後に行います。
4. 検証 (Linux の局所テスト、Windows 側のセッション、CI)。
5. F6 は、移設の段階の M2 で行います。

#### 移設の段階

1. 着手の前提: cplat へ書き込む先行の案件 (「並行する案件との関係とコミットの順序」の (1) から (4)) のコミットの後に着手します。M1 も cplat へ書き込むため、この前提に含みます。
2. M1 (`mock_cplat` の拡張と、共通のテストのヘッダー)。
3. M2 (この app の中での確保の関数の置き換え)。Linux と Windows で、この app のテストの合格を確かめてから先へ進みます。
4. M3 (時計の公開関数と、cplat の内部の期限の計算の統合)。公開関数を加えて `deadlineTest` と `exportTest` を確かめた後に、libcplat の 8 つのソースと 2 つのテストの呼び出しを公開関数へ置き換え、取り込むだけの 9 つのファイルから取り込みを削除し、`wait_deadline.h` を削除します。その後に、ビルドと、置き換えたソースを試す libcplat のテストを確かめます。どちらも Linux と Windows で確かめます。
5. M4、M7、M8、M9。ソースとテストを移し、改名し、期限の計算を M3 の公開関数へ替えます。M5 と M6 の変更は、まだ加えません。Linux で cplat とこの app のテストの合格を確かめ、移しただけで振る舞いが変わらないことを確かめます。期限の計算の置き換えで変わるのは、時間幅 0 の期限の作成で時計を読まなくなることだけです (M3)。
6. M5。項目ごとに Linux のテストを通します。Windows だけのコードの項目は、Windows 側のセッションで確かめます。
7. M6。
8. M10。
9. 検証 (Linux の局所テスト、Windows 側のセッション、機械的な検査、CI)。
10. 受入条件 (AC-01 から AC-47) への適合確認の後、案件全体の成果物の承認を受けます。

## 書き込み先のファイル

### ルートのリポジトリ (修正の段階、app/process-orchestration-sample/)

Table: 書き込み先のファイル (修正の段階、ルートのリポジトリ)

| ファイル | 操作 | 項目 |
| --- | --- | --- |
| `test/makepart.mk` | 変更 | F1 |
| `test/src/libprocess_orchestrationTest/ipcClientTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcServerTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/ipcWinSecurityTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/libprocess_orchestrationTest/orchestratorClientTest/makepart.mk` | 変更 | F1 |
| `test/src/libprocess_orchestrationTest/ipcTransportPipeTest/makepart.mk` | 変更 | F1、F6 |
| `test/src/integration/ipcIntegrationTest/makepart.mk` | 新設 | F1 |
| `test/src/integration/orchestrationE2ETest/makepart.mk` | 新設 | F1 |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` | 変更 | F2、F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` | 変更 | F3、F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c` | 変更 | F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_server.c` | 変更 | F4、F6 |
| `prod/libsrc/process_orchestration/ipc/ipc_client.c`、`ipc_win_security.c` | 変更 | F6 |
| `prod/include_internal/process_orchestration/ipc_transport.h` | 変更 | F4 |
| `prod/include/process_orchestration/ipc.h` | 変更 (Doxygen コメントだけ) | F3 |
| `test/src/libprocess_orchestrationTest/ipcTransportPipeTest/ipcTransportPipeTest.cc` | 変更 | F2、F6 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/ipcTransportUnixWindowsTest.cc` | 変更 | F3、F6 |
| `test/src/libprocess_orchestrationTest/ipcWinSecurityTest/ipcWinSecurityTest.cc` | 変更 | F6 |
| `test/src/integration/ipcIntegrationTest/ipcIntegrationLinuxRawTest.cc`、`ipcIntegrationWindowsRawTest.cc` | 変更 | F4 |
| `test/src/libprocess_orchestrationTest/ipcServerTest/ipcServerTest.cc` | 変更 | F4、F5、F6 |
| `test/src/libprocess_orchestrationTest/ipcServerTest/ipc_server.inject.c`、`ipc_server.inject.h` | 変更 (必要な場合) | F4、F5 |
| `test/src/libprocess_orchestrationTest/ipcClientTest/ipcClientTest.cc` | 変更 | F5、F6 |
| `test/src/libprocess_orchestrationTest/orchestratorClientTest/orchestratorClientTest.cc` | 変更 | F5 |
| `test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` | 変更 | F5、F6 |
| `docs/functional-spec/ipc.md` | 変更 | F3 |
| `docs/verification-guide.md` | 変更 | F3 |

`test/src/libprocess_orchestrationTest/ipcServerTest/ipc_server.c` などの、テストのディレクトリへ取り込まれたソースは、ビルドが生成する成果物のため、手で変更しません。F5 で inject のファイルを新設する場合は、対象のテストのディレクトリに置きます。

### サブモジュール framework/testfw (修正の段階)

Table: 書き込み先のファイル (修正の段階、framework/testfw)

| ファイル | 操作 | 項目 |
| --- | --- | --- |
| `include/mock_windows.h` と、対応する `libsrc/` の mock の実装 | `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加 | F2 |

追加は、testfw の mock の規則 (呼び出し元の情報、real と fake の delegate) に従います。F5 で、Linux の OS の API の失敗の注入に足りない mock が見つかった場合は、同じ規則で追加します。

### サブモジュール app/cplat、framework/makefw (修正の段階)

書き込みません。

### サブモジュール app/cplat (移設の段階)

パスは `app/cplat/` からです。

Table: 書き込み先のファイル (移設の段階、app/cplat)

| ファイル | 操作 | 項目 |
| --- | --- | --- |
| `test/include_override/cplat/crt/stdlib.h` | 新設 | M1 |
| `test/include/mock_cplat.h` | 変更 | M1、M3 |
| `test/libsrc/mock_cplat/mock_cplat.cc` | 変更 | M1、M3 |
| `test/libsrc/mock_cplat/crt/mock_cplat_*_caller.cc` (6 ファイル) | 新設 | M1 |
| `test/libsrc/mock_cplat/clock/mock_cplat_*.cc` (5 ファイル) | 新設 | M3 |
| `docs/mock-cplat-guideline.md` | 変更 | M1 |
| `.agents/skills/create-mock-cplat-mock/SKILL.md` | 変更 | M1 |
| `prod/include/cplat/clock/deadline.h` | 新設 | M3 |
| `prod/include/cplat/clock/clock.h` | 変更 | M3 |
| `prod/include/cplat.h` | 変更 (`#include` の追加と、`@defgroup CPLAT_IPC` のコメント) | M3、M4 |
| `prod/libsrc/cplat/clock/deadline.c` | 新設 | M3 |
| `prod/include_internal/cplat/base/wait_deadline.h` | 削除 | M3 |
| `prod/libsrc/cplat/` の 8 つのソース (`net/socket_linux.c`、`net/socket_watch_linux.c`、`net/socket_watch_windows.c`、`net/socket_windows.c`、`runtime/process.c`、`service/service.c`、`sync/sync_linux.c`、`sync/sync_windows.c`) | 変更 (呼び出しの置き換え) | M3 |
| `prod/libsrc/cplat/` の 7 つのファイル (`prompt/prompt_windows.c`、`runtime/abort.c`、`runtime/elevated_process.c`、`service/service_linux_events.c`、`trace/backends/etw/trace_etw_session.c`、`trace/backends/file/trace_file.c`、`trace/tracer.c`) と、`prod/src/cmd/etw-viewer/etw-viewer.c`、`prod/src/cmd/pinned-prompt/pinned-prompt.c` | 変更 (取り込みの削除) | M3 |
| `test/src/libcplatTest/sync/syncTest/syncBoundaryTest.cc`、`syncClockFailureTest.cc` | 変更 | M3 |
| `test/src/libcplatTest/clock/deadlineTest/` (`makefile`、`makepart.mk`、`deadlineTest.cc`) | 新設 | M3 |
| `test/src/libcplatTest/exportTest/exportTest.cc` | 変更 | M3 |
| `prod/include/cplat/ipc/ipc.h` | 新設 (移設) | M4、M5、M6 |
| `prod/include/cplat/ipc/ipc_export.h` | 新設 | M4 |
| `prod/include_internal/cplat_ipc_internal.h` | 新設 | M4 |
| `prod/include_internal/cplat_ipc/ipc_protocol.h`、`ipc_transport.h`、`ipc_win_security.h` | 新設 (移設) | M4、M5 |
| `prod/libsrc/cplat_ipc/` の 8 つのソース | 新設 (移設) | M4、M5、M6 |
| `prod/libsrc/cplat_ipc/makefile`、`makepart.mk`、`exports.map` | 新設 | M4 |
| `prod/libsrc/makelocal.mk` | 変更 | M4 |
| `prod/runtime-bundle.mk` | 変更 | M7 |
| `test/src/libcplat_ipcTest/` (`makefile`、6 つの単体テストのディレクトリ、`cplat_ipc_test_alloc_inject.h`、`exportTest/`) | 新設 (移設) | M8 |
| `test/src/integration/ipc/` (`makefile`、`ipcIntegrationTest/`) | 新設 (移設) | M8 |
| `test/include/mock_cplat_ipc.h` | 新設 | M8 |
| `test/libsrc/mock_cplat_ipc/` | 新設 | M8 |
| 新設したディレクトリの `.gitignore` (makefw が生成) | 新設 | M4、M8 |
| `docs/functional-spec/ipc.md` | 新設 | M10 |
| `docs/ipc-manual-verification.md` | 新設 | M10 |
| `docs/functional-spec/clock.md` | 変更 | M3 |
| `docs/functional-spec/README.md` | 変更 | M10 |
| `docs/functional-spec-guideline.md` | 変更 | M10 |
| `docs/api-cheatsheet.md` | 変更 | M3、M10 |
| `AGENTS.md` | 変更 | M10 |

`app/cplat/docs/README.md` と `app/cplat/docs/service-systemd-manual-verification.md` には書き込みません。

ルートの `.agents/skills/create-mock-cplat-mock` と `.claude/skills/create-mock-cplat-mock` は、`make skills` が作る射影先です。手で書き込まず、`make skills` で同期します。

### ルートのリポジトリ (移設の段階)

パスは、断りがない限り `app/process-orchestration-sample/` からです。

Table: 書き込み先のファイル (移設の段階、ルートのリポジトリ)

| ファイル | 操作 | 項目 |
| --- | --- | --- |
| `prod/libsrc/process_orchestration/ipc/` の 6 つのソース | 変更 (確保の関数の置き換え) | M2 |
| `test/src/libprocess_orchestrationTest/ipc_test_alloc_inject.h` | 新設 (M8 で cplat へ移す) | M1 |
| `test/src/libprocess_orchestrationTest/` の 6 つの IPC のテストの `makepart.mk`、テストのソース、`ipcClientTest/ipc_client.inject.c` | 変更 (M8 で cplat へ移す) | M2 |
| `prod/include/process_orchestration/ipc.h` | 削除 (移設) | M4 |
| `prod/include_internal/process_orchestration/ipc_protocol.h`、`ipc_transport.h`、`ipc_win_security.h` | 削除 (移設) | M4 |
| `prod/libsrc/process_orchestration/ipc/` (9 つのソース、`makefile`、生成された `.gitignore`) | 削除 (移設) | M4 |
| `prod/libsrc/process_orchestration/makepart.mk` (と、`SUBDIRS` の記載がある場合は `makelocal.mk`) | 変更 | M9 |
| `prod/include/process_orchestration/orchestrator.h` | 変更 | M9 |
| `prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c`、`orchestrator_protocol.c` | 変更 | M9 |
| `prod/src/cmd/makepart.mk` | 変更 | M9 |
| `prod/src/cmd/orchestrator-*/main.c` (4 ファイル) | 変更 | M9 |
| `prod/makelocal.mk` | 変更 | M7 |
| `test/src/libprocess_orchestrationTest/` の 6 つの IPC のテストのディレクトリ | 削除 (移設) | M8 |
| `test/src/integration/ipcIntegrationTest/` | 削除 (移設) | M8 |
| `test/src/libprocess_orchestrationTest/orchestratorClientTest/orchestratorClientTest.cc`、`makepart.mk` | 変更 | M9 |
| `test/src/integration/orchestrationE2ETest/orchestrationE2ETest.cc`、`makepart.mk` | 変更 | M9 |
| `docs/functional-spec/ipc.md` | 削除 | M10 |
| `docs/functional-spec/README.md`、`orchestration.md`、`cli_tools.md` | 変更 | M10 |
| `docs/verification-guide.md` | 変更 (IPC 固有の節を cplat へ移し、リンクに替える) | M10 |
| `README.md`、`AGENTS.md` | 変更 | M10 |
| ルートの `.vscode/c_cpp_properties.json` | 変更 (`sync_c_cpp_properties.sh --check` が差分を出す場合だけ、`--write` で生成) | M4、M9 |
| ルートのサブモジュール `app/cplat` の参照 | 変更 | M1 から M10 |

テストのディレクトリへ取り込まれたソース、`bin/`、`obj/`、`results/` は、ビルドが生成する成果物のため、手で変更しません。

### framework/testfw、framework/makefw (移設の段階)

書き込みません。

## 並行する案件との関係とコミットの順序

### 修正の段階

- **着手の前提**: 案件 261205-makefw-windows-long-path と 261205-blank-line-migration の完了とコミットの後に着手します。
- **`test/src/integration/ipcIntegrationTest/`**: 案件 porter-test-diagnostics によるテストのスイート名の修正と分割の後の構成 (`ipcIntegrationTest.cc`、`ipcIntegrationBackendTest.cc`、`ipcIntegrationLinuxRawTest.cc`、`ipcIntegrationWindowsRawTest.cc`) を前提とし、porter-test-diagnostics のコミットの後に編集します。F4 のテストは、`ipcIntegrationLinuxRawTest.cc` と `ipcIntegrationWindowsRawTest.cc` を対象とします。`makepart.mk` の新設 (F1) は、ディレクトリの単位のため、分割の影響を受けません。
- **テストの確認のタグ**: 案件 test-tag-placement が、確認のタグの置き場所の規則を変え、既存のテストのタグを一括で移します (`EXPECT_CALL` と `ON_CALL` のタグを含む)。この案件が追加・変更するテストは、test-tag-placement のコミットの後に書き、新しい規則に従います。
- **framework/testfw**: testfw への書き込みは、(1) 261204-managed-system、(2) porter-test-diagnostics、(3) test-tag-placement、(4) test-hang-and-bin-test-skip、(5) service-dispatcher-testfw-mock の後に、この案件の mock の追加を行います。最後に置く理由は、この案件の追加が新しい mock の 2 つだけで、ほかの案件の変更に依存されないことと、ほかの案件が同じファイルを変更した後の内容へ足すほうが、衝突の解消が要らないことです。`include/mock_windows.h` をほかの案件が変更する場合は、そのコミットの後の内容に対して追加します。
- **app/cplat**: 修正の段階は cplat に書き込まないため、cplat へ書き込む案件のコミットの順序を待ちません。ただし、テストは `libcplat` と `mock_cplat` をリンクします。ほかの案件が `mock_cplat.h` を変更した場合は、cplat を作り直してから、この app をテストします。cplat の make とこの app の make は、直列に行います。
- **コミットの単位**: testfw の mock の追加 (サブモジュール) を先にコミットし、ルートのリポジトリの参照の更新と、この app の変更を後にします。

### 移設の段階

- **cplat へのコミットの順序**: cplat へのコミットは、次の順に直列にします。この案件のコミットは (5) です。
    1. 261204-managed-system
    2. porter-test-diagnostics の cplat のテストの改名
    3. test-tag-placement の cplat への適用
    4. service-dispatcher-testfw-mock
    5. この案件 (M1 から M10 の cplat の変更)
    6. systemd-live-verification の手順書
- **先行の内容への追従**: この案件は、既存のファイル (`prod/libsrc/makelocal.mk`、`prod/include/cplat.h`、`test/include/mock_cplat.h`、`test/libsrc/mock_cplat/mock_cplat.cc`、`test/src/libcplatTest/exportTest/exportTest.cc`、`docs/api-cheatsheet.md`、`docs/functional-spec/README.md`、`docs/functional-spec-guideline.md` など) を変更します。(1) から (4) のコミットの後の内容に対して書き込みます。
- **作業ツリーの別案件の変更**: cplat の作業ツリーには、systemd-live-verification の未コミットの変更 (`docs/README.md` の変更と、未追跡の `docs/service-systemd-manual-verification.md`) があります。
    - この案件のコミットに、この 2 つのファイルを含めません。
    - ステージは、この案件の書き込み先のパスを明示して行います。`git add -A`、`git add .`、`git commit -a` は使いません。
    - コミットの前後に `git status` で、この 2 つのファイルがステージされず、変更が残っていることを確かめます。
    - この案件は、この 2 つのファイルを変更しません。
- **コミットの単位**: cplat のコミットを先にし、ルートのリポジトリの参照 (`app/cplat`) の更新と、この app の変更を後にします。M2 のこの app の変更は M1 の `mock_cplat` に依存するため、M1 の cplat のコミットの後にします。
- **Git の操作**: ステージとコミットは、ユーザーの個別の指示を受けて行います。
- **cplat の make とこの app の make**: 直列に行います。cplat を作り直してから、この app をテストします。

## 知見の反映計画

### 修正の段階

Table: 知見の反映先 (修正の段階)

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

修正の段階の反映先のうち、移設の段階で cplat へ移るファイル (`ipc.h`、`ipc_transport.h`、IPC のソース、`docs/functional-spec/ipc.md`) のコメントと記載は、移設の際に一緒に移します。

### 移設の段階

Table: 知見の反映先 (移設の段階)

| 知見 | 反映先 |
| --- | --- |
| 呼び出し元の情報を渡す確保の関数の使い方 (`MOCK_CPLAT_ENABLE_CALLER`、既定は従来の `cplat_<関数>` の mock を通ること)。確保の実装を `TEST_SRCS` に持つテストでは有効にできないこと | `app/cplat/docs/mock-cplat-guideline.md`、`test/include_override/cplat/crt/stdlib.h` の先頭のコメント |
| 呼び出し元の情報を渡す確保の関数は `MOCK_WEAK_IMPL` を使わない通常の関数であること (詳細は正本を参照) | `app/cplat/.agents/skills/create-mock-cplat-mock/SKILL.md` |
| 実ライブラリをリンクしない構成なら、Linux でも cplat の内部の確保がテストの mock を通らず、確保の回数が OS で一致する | `app/cplat/docs/mock-cplat-guideline.md` |
| 期限の振る舞い (無期限、時間幅 0 の期限は時計を読まずに待たない期限とすること、期限切れの後の残り 0、ミリ秒の切り上げと `INT32_MAX` での飽和) | `cplat/clock/deadline.h` の `cplat_deadline` と各関数の Doxygen コメント |
| 残り時間とミリ秒の結果が 0 であることは期限切れと同じであり、期限切れの判定に使えること。`INT32_MAX` より小さい上限が要る呼び出し元は結果を自分の上限と比べ、それより大きい値を渡せる OS の待機も、待ち直すため待つ時間の合計は変わらないこと | `cplat/clock/deadline.h` の `cplat_deadline_remaining` と `cplat_deadline_remaining_wait_milliseconds` の Doxygen コメント |
| 非ブロッキングの `connect` が `EINTR` を返した場合も、呼び直さずに書き込み可能の待機と `SO_ERROR` で完了を判定すること | `ipc_transport_unix_linux.c` の接続の関数のコメント |
| 電文の署名の値 (`"CPIC"`) と、プロトコルの版 | `ipc_protocol.h` の電文の形式のコメント |
| IPC 固有の実機検証の記録 (接続相手の確認の調査、Windows の既定のトランスポートを決めた計測、共通サービス空間の観点) | `app/cplat/docs/ipc-manual-verification.md` |
| `cplat_ipc` は cplat のカテゴリ `ipc` で、別の共有ライブラリにある。`cplat.h` は取り込まず、実行時の配置は利用側が選ぶ | `cplat.h` の `CPLAT_IPC` のグループのコメント、`app/cplat/docs/functional-spec/ipc.md` の「概要」、`app/cplat/docs/api-cheatsheet.md` |
| `CPLAT_RUNTIME_BUNDLE_IPC` の意味と、取り込みの前に設定すること | `app/cplat/prod/runtime-bundle.mk` の先頭のコメント |
| `exports.map` に公開関数を名前で列挙する理由 (内部の識別子も `cplat_ipc_*` に合うため) と、`CPLAT_EXPORT` を再利用しない理由 | `app/cplat/prod/libsrc/cplat_ipc/makepart.mk` と `exports.map` のコメント、`ipc_export.h` のコメント |
| `cplat_ipc` の公開関数の変更では、`mock_cplat_ipc` と `libcplat_ipcTest/exportTest` を同じ変更で確認する | `app/cplat/AGENTS.md` |
| cplat に `fetch_or` と `fetch_and` がないため、比較交換のループで書くことと、メモリ順序の理由 | `ipc_transport_pipe_windows.c` の該当の関数のコメント |
| OS から見える名前の形 (`cplat-ipc` の接頭辞と既定の名前空間) | `cplat/ipc/ipc.h` の Doxygen コメント、`ipc_endpoint.c` の `resolve_abstract_name` などのコメント |
| 汎用 IPC は cplat にあり、この app はその利用側である | `app/process-orchestration-sample/AGENTS.md`、`README.md` |

## 受入条件

検証の手段は、次の 3 つです。

- **Linux**: この WSL での局所ビルドと局所テスト (`app/process-orchestration-sample` と `app/cplat` の対象のディレクトリの `make` と `make test`)、機械的な検査。
- **Windows**: Windows 側のセッションへの依頼による、局所ビルドと局所テスト。
- **CI**: 両 OS のジョブ。

### 修正の段階

Table: 受入条件と検証の手段 (修正の段階)

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | `test/makepart.mk` に実ライブラリ (`process_orchestration`、`cplat`) の指定がなく、`ipcTransportPipeTest/makepart.mk` に `filter-out` がない | Linux (ファイルの検索) |
| AC-02 | Linux で、9 つのテストのディレクトリがすべてリンクでき、テストが合格する | Linux |
| AC-03 | Windows で、9 つのテストのディレクトリがすべてリンクでき、テストが合格する。`ipcTransportPipeTest` の実行体が `libcplat.dll` をインポートしない (`dumpbin /imports`) | Windows |
| AC-04 | パイプのインスタンスの作成の失敗を注入すると、受け付けが止まり、次の `reactor_wait` で再開されて、その後の接続を受け付ける。既存の接続は維持される | Windows (`ipcTransportPipeTest`) |
| AC-05 | `PostQueuedCompletionStatus` の失敗を注入した場合も、AC-04 と同じく回復する | Windows (`ipcTransportPipeTest`) |
| AC-06 | 受け付けが止まっている状態で `reactor_drain` を開始すると、受け付けを再開せず、期限内に完了する | Windows (`ipcTransportPipeTest`) |
| AC-07 | `SIO_AF_UNIX_GETPEERPID` の `WSAIoctl` の失敗を注入すると、クライアントの接続が `CPLAT_ERR_UNSUPPORTED` で失敗し、詳細エラーに WSA のエラー番号が残る。サーバー側は、その接続を閉じて受け付けを続ける | Windows (`ipcTransportUnixWindowsTest`) |
| AC-08 | 相手が別のユーザーの場合の結果コードが `CPLAT_ERR_PERMISSION_DENIED` のまま変わらない | Windows (`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`) |
| AC-09 | `ipc.h` の Doxygen コメント、`docs/functional-spec/ipc.md` の「前提と制約」、`docs/verification-guide.md` が、仕様の F3 のとおりに更新されている。`check_functional_spec.py` と `text_style_jp.py --dry-run` に指摘がない | Linux |
| AC-10 | Linux で、版の異なる要求の全体を送ったクライアントが、版の不一致の応答を受け取り、その後に切断を観測する | Linux (`ipcIntegrationTest`) |
| AC-11 | Windows の Unix ドメイン ソケットと名前付きパイプのそれぞれで、版の異なる要求の全体を送ったクライアントが、版の不一致の応答を受け取る | Windows (`ipcIntegrationTest`) |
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

AC-13、AC-20、AC-21 は、移設の段階の M2 の完了の時点で確かめます。AC-15 は、修正の段階の完了の時点の `ipc.h` について確かめます。

Windows 側のセッションへ依頼する範囲は、この app の局所ビルドと局所テスト、testfw の mock の追加に関わる局所テスト、`dumpbin /imports` の確認です。cplat の全体テストは依頼しません。

### 移設の段階

Table: 受入条件と検証の手段 (移設の段階)

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-22 | `mock_cplat` に 6 つの `mock_cplat_<関数>_caller` と、対応する `MOCK_METHOD` がある。既存の確保の関数の `MOCK_METHOD` のシグネチャに差分がない。`MOCK_CPLAT_ENABLE_CALLER` を定義しない cplat の既存のテストが、テストを変えずに合格する。`create-mock-cplat-mock` スキルの正本に `*_caller` の扱いと参照先があり、`make skills` の後のルートの射影先が正本と一致する | Linux (差分の確認と、`mock_cplat` の確保の関数を使う cplat の局所テスト)、CI (ほかの app) |
| AC-23 | 確保の失敗を注入する 6 つのテストが、`mock_cplat` の `*_caller` で、変更の前と同じ関数名と回数を注入し (M5 でアカウントの取得の失敗の注入へ書き直す `ipcWinSecurityTest` の 2 件を除く 29 か所: `fail_nth_calloc` 23 か所、`cplat_calloc_caller` の `EXPECT_CALL` 2 か所、`fail_nth_malloc` 4 か所)、変更の前と同じ件数以上のテストが合格する。Linux の実行体の `readelf -d` に `libcplat.so` がなく、Windows の実行体が `libcplat.dll` をインポートしない。移設の前 (M2、31 か所) と移設の後 (M8、M5 適用後は 29 か所) の両方で満たす | Linux、Windows |
| AC-24 | 確保の注入の補助関数 (`record_free`、`fail_nth_calloc`、`fail_nth_malloc`) の定義が、共通のテストのヘッダーの 1 か所だけにある | Linux (ファイルの検索) |
| AC-25 | M2 の完了の時点で、AC-13 と AC-20 を満たす。F5 で残った、cplat の関数の失敗を要する 13 の分岐に、テストがあるか、到達できない理由のコメントがある | Linux (gcov と gcovr、ファイルの検索) |
| AC-26 | `cplat/clock/deadline.h` に、`cplat_deadline` (`no_wait` のメンバーを持ち、大きさが 24 [byte]) と 5 つの関数が Doxygen コメントつきで宣言され、`deadlineTest` が両 OS で合格する。`deadlineTest` で、時間幅 0 の期限の作成と残り時間の計算が時計を読まないことと、残り時間のミリ秒が `INT32_MAX` で飽和することを確かめている。`mock_cplat`、`exportTest` の `CPLAT_EXPORT_TABLE_COMMON`、`api-cheatsheet.md`、`clock.md` に 5 つの関数 (機能仕様は要件) が反映されている | Linux、Windows |
| AC-27 | `ipc_deadline.c` がなく、`pos_ipc_deadline` と期限の内部関数の識別子が残っていない。`cplat_ipc` と `orchestrator-parent/main.c` が M3 の公開関数を使い、`main.c` が IPC の内部ヘッダーを取り込まない | Linux (ファイルの検索)、Linux と Windows (`orchestrationE2ETest`) |
| AC-28 | `libcplat_ipc.so` と `libcplat_ipc.dll` が `app/cplat/prod/lib/` にできる。Linux の公開シンボルが 9 つの関数だけで、`RPATH` が `$ORIGIN` である。`libcplat_ipcTest/exportTest` が両 OS で合格する | Linux (`nm -D`、`readelf -d`)、Windows |
| AC-29 | 公開ヘッダーが `cplat/ipc/ipc.h` にあり、宣言に `@ingroup CPLAT_IPC` がある。`cplat.h` のグループの一覧に `@defgroup CPLAT_IPC` があり、`cplat.h` は `cplat/ipc/ipc.h` を取り込まない。公開関数の呼び出し規約が `CPLAT_IPC_API` である | Linux (ファイルの検索)、Windows (`exportTest` の型の検査) |
| AC-30 | `app/cplat` に `pos_ipc`、`POS_IPC`、`POS_API`、`POS_EXPORT`、`process_orchestration` がない。`cplat_ipc` の内部の識別子の接頭辞が `cplat_ipc_internal_` と `CPLAT_IPC_INTERNAL_` である。この app の `prod/`、`test/`、`README.md`、`AGENTS.md`、`docs/` (`docs/prompts/` を除く) に `pos_ipc`、`POS_IPC`、`process_orchestration/ipc` がない | Linux (`git grep`) |
| AC-31 | 移したファイルが、M4 と M8 の表の移動先にある。この app に、IPC のヘッダー、`prod/libsrc/process_orchestration/ipc/`、移したテストのディレクトリが残っていない。`libprocess_orchestration` がオーケストレーターのソースだけを含む | Linux (ファイルの確認) |
| AC-32 | OS から見える名前が、M6 の表のとおりである。`cplat_ipc` のソースとヘッダーに、`pos` を含む名前の文字列がない。移したテストが明示する名前空間が `"cplat-ipc"` である。電文の署名の値が `0x43504943U` で、プロトコルの版が `2U` である。`cplat_ipc` と移したテストに、`0x504F5349` と、旧い署名のバイト列がない | Linux (`ipcIntegrationTest`、`git grep`)、Windows (名前付きパイプと Unix ドメイン ソケットのテスト) |
| AC-33 | `ipc_endpoint.c` が `cplat_snprintf` の戻り値を文字数として使わない。Linux で 107 バイトの抽象名を受け付け、108 バイトを `CPLAT_ERR_INVALID_ARGUMENT` で拒否する。Windows で、長すぎるソケットのパスを、`cplat_makedirs` を呼ぶ前に `CPLAT_ERR_INVALID_ARGUMENT` で拒否する | Linux、Windows |
| AC-34 | `cplat_ipc` に、`volatile` と `Interlocked` の直接の使用、`htonl(`、`Sleep(`、`_snwprintf_s`、`#include <windows.h>`、`#define _GNU_SOURCE`、`#pragma comment(lib, "advapi32.lib")` がなく、`(void)cplat_` のすべてに破棄の理由のコメントがある (`ipc_endpoint.c` には `(void)cplat_` がない)。`*W` の API の呼び出しに理由のコメントがある。Linux のリアクターの `poll` の `EINTR` の後も期限まで待ち続ける。Linux の非ブロッキングの `connect` が `EINTR` を返した場合に、呼び直さずに書き込み可能の待機と `SO_ERROR` で接続を完了する | Linux (ファイルの検索、`ipcTransportUnixLinuxTest`)、Windows (ビルドと `ipcTransportPipeTest`) |
| AC-35 | Linux の名前が実効 uid を使い、Windows の SID の文字列が `CPLAT_ACCOUNT_CURRENT_REAL` で取得される。Windows の実際のユーザーで、`cplat_account_id_to_string` の SID が `ConvertSidToStringSidW` の結果と一致し、ミューテックスの名前のハッシュが置き換えの前後で同じである。`ipcTransportPipeProtectionTest` と `ipcWinSecurityTest` が合格する | Linux、Windows |
| AC-36 | この app の `make` の後に `prod/cbin` に `libcplat_ipc` があり、`make clean` の後にない。`CPLAT_RUNTIME_BUNDLE_IPC` を設定しない app (`service-sample`) の `prod/cbin` に `libcplat_ipc` がない | Linux、Windows (この app) |
| AC-37 | `app/cplat/test/src/libcplat_ipcTest/` の 6 つの単体テストと `exportTest`、`app/cplat/test/src/integration/ipc/ipcIntegrationTest`、この app の `orchestratorClientTest` と `orchestrationE2ETest` が両 OS で合格する。各ディレクトリのテストの件数が移す前より減らない (M8 の「削除するテスト」の 1 件を除く)。期待値を変えたテストは、M8 の「期待値を変えるテスト」に挙げたものだけである | Linux、Windows |
| AC-38 | `mock_cplat_ipc` が 9 つの関数の mock を持ち、両 OS でビルドできる。既定の動作を実 `libcplat_ipc` へ委譲する実装 (real delegate と `ON_CALL`) がある。実行時の委譲は確かめず、未確認であることが残課題一覧の BL-013 にある | Linux、Windows (ビルド)、Linux (ファイルの確認) |
| AC-39 | `app/cplat/docs/functional-spec/ipc.md` が `CPLAT-IPC-*` の要件 ID と新しい UUID を持ち、cplat の機能仕様の一覧とカテゴリの表に `ipc` がある。この app の `ipc.md` がなく、参照が cplat の `ipc.md` へ替わっている。テストの要件の参照が `cplat-req` である。`check_functional_spec.py` に指摘がない | Linux |
| AC-40 | `api-cheatsheet.md` に、`cplat_ipc` の 9 つの関数と、時計の 5 つの関数があり、公開ヘッダーの宣言と一致する。`app/cplat/AGENTS.md` と、この app の `AGENTS.md` と `README.md` が M10 のとおりに更新されている。IPC 固有の検証の記録と観点が `app/cplat/docs/ipc-manual-verification.md` にあり、この app の `docs/verification-guide.md` がオーケストレーターの手順と cplat の手順書へのリンクだけを持つ | Linux (目視と検索) |
| AC-41 | 残課題 BL-012 の条件が、`cplat_ipc` のソースに、制御の流れを変えずに残り、テストのファイル末尾の理由のコメントが移動先にある | Linux (差分の確認) |
| AC-42 | 変更した製品の C のソース (cplat とこの app) が、`check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format` に適合する。変更した Markdown が `text_style_jp.py` に適合する。`sync_c_cpp_properties.sh --check`、`check-app-gitignore.py --check`、`check_windows_path_budget.py --root-length 100` に指摘がない | Linux |
| AC-43 | ビルドの後、cplat とこの app の、内容のある `.warn` ファイル (`doxy.warn` を含む) がない | Linux、Windows |
| AC-44 | CI の両 OS のジョブが成功し、警告のまとめに、この案件による新しい警告がない。libcplat の全体テストは CI で合格する | CI |
| AC-45 | cplat のこの案件のコミットが、cplat のコミットの順序の (5) にあり、`docs/README.md` と `docs/service-systemd-manual-verification.md` を含まない。この 2 つのファイルの未コミットの変更が、作業の後も作業ツリーに残っている | Linux (`git show --stat`、`git status`) |
| AC-46 | `app/cplat` に `prod/include_internal/cplat/base/wait_deadline.h` がなく、`prod/` と `test/` に `cplat/base/wait_deadline.h` と `cplat_internal_wait_` がない。libcplat の 8 つのソースが M3 の公開の型と関数を直接使い、`net/socket_watch_windows.c` に `get_deadline_remaining` がない。`prod/libsrc/cplat`、`prod/src/cmd/etw-viewer`、`prod/src/cmd/pinned-prompt` が両 OS でビルドできる。置き換えたソースを試す libcplat のテストのディレクトリ (M3 の「確認の方法」) が両 OS で合格し、期待値を変えたテストが M3 の記載のもの (`syncClockFailureTest.cc` の `expired` の確認の削除) だけである。libcplat の全体テストは CI で合格する | Linux (`git grep`)、Linux と Windows (ビルドとテスト)、CI |
| AC-47 | `libcplat_ipcTest/ipcEndpointTest` が `ipc_endpoint.c` を `TEST_SRCS` に持ち、両 OS で合格する。Linux の gcov と gcovr で、`ipc_endpoint.c` の未到達の条件がないか、残る条件のすべてに到達できない理由のコメントがある。`app/cplat` の `cplat_ipc` のソースと `makepart.mk` に `ws2_32` の指定がなく (`windows_sdk.h` を除く)、Windows で `cplat_ipc` と移したテストがリンクできる | Linux (gcov と gcovr、`git grep`)、Windows |

Windows 側のセッションへ依頼する範囲は、次のとおりです。libcplat の全体テストは依頼しません。

- この app の局所ビルドと局所テスト (M2 の時点と、移設の後)。
- `cplat_ipc` のテスト (`app/cplat/test/src/libcplat_ipcTest/` と `app/cplat/test/src/integration/ipc/`)。
- cplat の `exportTest` (`libcplatTest/exportTest` と `libcplat_ipcTest/exportTest`)。
- 時計の追加関数のテスト (`libcplatTest/clock/deadlineTest`)。
- 内部の期限の計算の統合で、取り込みを削除したファイルと置き換えたソースのビルド (`app/cplat/prod/libsrc/cplat`、`prod/src/cmd/etw-viewer`、`prod/src/cmd/pinned-prompt`) と、置き換えたソースを試すテスト (`libcplatTest/sync/syncTest`、`net/socketTest`、`runtime/processTest`、`service/serviceTest`、`service/serviceWindowsTest`)。
- `dumpbin /imports` の確認と、AC-35 の SID とミューテックスの名前の確認。

## 未確認の事項

### 修正の段階

- **`makepart.mk` の評価の順序**: テスト共通の `test/makepart.mk` と各テストの `makepart.mk` のどちらが先に評価されるかは、確かめていません。F1 で、リンクの順序が現在と同じになる書き方を、着手の時点で makefw の文書とビルドの出力で確かめます。
- **F2 の排他**: 受け付けの状態 (`accept_pending`、`accept_pipe`) を読み書きする箇所の排他の範囲は、行単位では確かめていません。追加する状態は、既存の受け付けの状態と同じ排他の下で読み書きします。
- **名前付きパイプでの版の不一致の応答の欠落**: 名前付きパイプで、未読のデータを残して閉じた場合に応答が失われるかは、未確認です。欠落が起きない保証を示す OS の文書も、確かめていません。AC-11 のテストで、読み捨ての後に応答が届くことだけを確かめます。
- **`conn_recv_some` が相手の切断を返す形**: 読み捨て中に相手の切断を検出する条件 (戻り値と受信の長さ) は、3 つのトランスポートで確かめていません。着手の時点で確かめ、F4 の実装に反映します。
- **確認が使えない Windows の版**: 実在するか、その版で `WSAIoctl` が返すエラー番号、1803 と 1809 での可否は、未確認です。実機がないため、この案件では確かめません。F3 は、`WSAIoctl` のすべての失敗を同じ結果コードにするため、この確認の結果で仕様は変わりません。
- **条件網羅の現在の値**: 2026-12-02 の計測の後、計測し直していません。F1 から F4 の変更で、未到達の分岐の数は変わります。
- **F5 で不足する mock**: Linux の OS の API の失敗の注入に、testfw の既存の mock で足りるかは、条件ごとに確かめていません。不足した場合は、testfw へ追加します。
- **F6 の Windows のテストのリンクの設定**: 注入先を `mock_cplat` へ変える Windows のテストで、`ADD_SRCS` で取り込む IPC のソースの組は、ディレクトリごとに確かめていません。着手の時点で、対象のソースが参照する IPC の関数から確定します。
- **porter-test-diagnostics と test-tag-placement の変更の内容**: porter-test-diagnostics の `ipcUnitTest.cc` の扱い (スイート名の修正と 3 本への分割) は、同案件の最終仕様で確かめました。test-tag-placement の変更の内容は、相手の案件の最終仕様で確かめていません (伝えられた範囲は、タグの規則の変更と一括の移動)。

### 移設の段階

着手の時点で事実を確かめる事項です。

- **`SUBDIRS` の記載の更新の手段**: `app/cplat/prod/libsrc/makelocal.mk` の `SUBDIRS` は `# BEGIN makefw-subdirs` と `# END makefw-subdirs` の間にあります。この範囲を手で編集するか、生成の手段があるかは、makefw の文書とスクリプトの検索では確かめられていません。
- **権限が 2^32 以上の SID**: 16 進の大文字と小文字が `ConvertSidToStringSidW` と `cplat_account_id_to_string` で一致するかは、実機で SID を作れないため未確認として記録します。ユーザーの SID には現れません。
- **`ADD_SRCS` の組**: M2 と M8 で、各テストの `ADD_SRCS` に並べるソースの組は、ディレクトリごとに確かめていません。対象のソースが参照する関数から確定します。`ipcIntegrationTest` で、`ADD_SRCS` の内部のソースと、リンクする `libcplat_ipc` が両 OS で衝突しないことも、着手の時点で確かめます。
- **`CPLAT-CLOCK-FUNC-011` の番号**: Git の履歴を含めて、`CPLAT-CLOCK-FUNC-` の最大の番号が 010 であるかを確かめます。
- **取り込みの削除で足りなくなる宣言**: 取り込むだけの 9 つのファイルのうち、`wait_deadline.h` が取り込んでいた宣言 (`<stdint.h>`、`<stddef.h>`、`cplat/base/result.h`、`cplat/clock/monotonic_time.h`、`cplat/clock/timespan.h`) を間接に使っているファイルは、確かめていません。取り込みを削除した後の両 OS のビルドで確かめ、足りない宣言のヘッダーを直接取り込みます。
- **libcplat の中の時計の呼び出しの mock**: 置き換えの後は、`deadline.c` (libcplat の中) が `cplat_monotonic_time_now` を呼びます。Linux のテストで、この呼び出しが `mock_cplat` を通り、時計の失敗の注入と呼び出しの回数の確認が変わらず働くかは、ビルドして確かめていません。置き換えの後の `syncTest`、`net/socketTest`、`runtime/processTest` の合格で確かめます。
- **実ライブラリをリンクしないテストでの期限の関数**: M8 で実ライブラリをリンクしない構成にする IPC の単体テストで、M3 の 5 つの期限の関数の既定の動作 (`mock_cplat` の実関数への委譲) がどう解決されるかは、確かめていません。M8 の構成でビルドとテストを行い、時間幅と期限の確認が実関数と同じ結果になることを確かめます。
- **`Sleep` の mock の使用**: 移すテストが `Sleep` の mock に期待値を設定しているかは、確かめていません。
