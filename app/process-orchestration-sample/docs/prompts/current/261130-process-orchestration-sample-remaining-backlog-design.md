<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-11-30 20:40:00 JST
最終更新エージェント: claude code (指揮役の Claude Code から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。実装は、この文書の「作業の単位」ごとに、指揮役の Claude Code がサブエージェントと Windows 側の Claude Code のセッションへ委譲します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 プロセス サンプル残課題対策 最終仕様

## 概要

process-orchestration-sample の汎用 IPC 層について、次の 6 件を対策します。

Table: 対策する項目

| 項目 | 内容 | 対策元の課題 |
| --- | --- | --- |
| 1. 名前付きパイプのリアクターの破棄 | 取り消した入出力の完了通知をすべて受け取ってから、領域を解放します | review-fix BL-007、当該作業の BL-001 |
| 2. 名前付きパイプの保護のテスト | DACL、リモート接続の拒否、サーバーの作成ユーザーの確認を、直接確かめます | review-fix BL-010 |
| 3. メモリ確保の失敗のテスト | 28 か所の確保を 1 か所ずつ失敗させ、結果コードと資源の解放を確かめます | 261130 BL-001 |
| 4. Windows の AF_UNIX の接続相手の確認 | `SIO_AF_UNIX_GETPEERPID` を実機で調べ、使える場合は両側で SID を照合します | review-fix BL-003 |
| 5. Windows の既定のトランスポート | 保護の水準を比べ、同等なら性能の計測の結果で既定を決めます | review-fix BL-009 の前半 |
| 6. 過去の課題 ID の参照の整理 | テストと検証手順書から課題 ID を消し、機能仕様の ID へ置き換えます | 当該作業の BL-002 |

課題の名前の「review-fix」は `docs/prompts/past/261128-process-orchestration-sample-review-fix-backlog.md`、「261130」は `docs/prompts/current/261130-process-orchestration-sample-backlog.md` の課題を指します。

共通サービス空間 (`POS_IPC_SCOPE_SYSTEM`、アクセス権ポリシーの拡張、受信バッファーの合計の上限) と、`app/cplat` への汎用 IPC の統合は、この仕様の対象外です。

この文書の行番号は、2026-11-30 20:00 JST のワーク ツリーのものです。実装の時点で行がずれている場合は、関数名で位置を特定してください。

> [!NOTE]
> 作業ツリーには、別のセッション (現在時刻の型の見直し) の未コミットの変更が、`prod/include/process_orchestration/ipc.h`、`prod/include/process_orchestration/orchestrator.h`、`prod/src/cmd/orchestrator-bench/main.c` にあります。いずれも Doxygen コメントの記述だけの変更で、行数は変わりません。`ipc.h` の `pos_ipc_server_stop` の Doxygen コメント (317 行目の `timeout` の説明) が変更の対象に含まれるため、この仕様で同じコメントを直すときは、変更後の記述を基にしてください。

## 共通の方針

### OS が書き込みうる領域を解放しない

非同期の入出力に渡した OVERLAPPED を含む領域は、その入出力の完了通知を受け取るまで解放しません。期限までに完了通知が届かない場合は、領域を解放せずに残し、`CPLAT_ERR_TIMEOUT` を返します。解放した領域への OS の書き込みより、リークを選びます。

see: <https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func>

### 確保の失敗は CPLAT_ERR_OUT_OF_MEMORY で返す

メモリ確保の失敗は、[コーディング規範](../../../../general/docs/coding-guideline.md) の「確保失敗の検査」に従い、`CPLAT_ERR_OUT_OF_MEMORY` で返します。別の結果コード (たとえば `CPLAT_ERR_PERMISSION_DENIED`) へ変えません。

### 単体テストの構成

単体テストは、[テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の「テストの構成単位」に従い、対象のソース 1 本につきテストのディレクトリを 1 つ設けます。ディレクトリ名は、対象のソースのファイル名を lowerCamelCase にして `Test` を付けた名前です。OS 専用のソースのテストは、テストのファイル全体を `#if defined(PLATFORM_WINDOWS)` または `#if defined(PLATFORM_LINUX)` で囲みます (`app/cplat/test/src/libcplatTest/win32/fileApiTest/` と同じ形)。

> [!IMPORTANT]
> 現在の `test/src/libprocess_orchestrationTest/ipcTransportTest/` は、2 本のソース (`ipc_transport_unix_linux.c` と `ipc_transport_pipe_windows.c`) を `TEST_SRCS` に指定しています。Windows の `AF_UNIX` (`ipc_transport_unix_windows.c`) のテストを追加するため、規範に合わせて、ソースごとの 3 つのディレクトリへ分けます ([作業の単位](#作業の単位) の U2)。

## 名前付きパイプのリアクターの破棄

### 現状の不具合

対象: `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c`

- `pipe_win_reactor_destroy` (801 〜 827 行目) は、受け付けのパイプに `CancelIoEx` を呼んで閉じた直後に、受け付けの OVERLAPPED (`reactor->accept_ov`) を含むリアクターを `free` します。`CancelIoEx` は完了を待たないため、OS が完了の状態を、解放した領域へ書き込む可能性があります。
- `pipe_win_conn_close` (485 〜 507 行目) は、読み込みの完了通知が届いていない接続 (`POS_IPC_PIPE_STATE_READ_PENDING`) の解放を、完了通知を受け取るリアクターへ任せます。サーバーの停止では、I/O スレッドの終了後に `close_all_connections` (`ipc_server.c` の 1087 〜 1112 行目) が接続を閉じるため、完了通知を受け取る者がいなくなり、接続の領域がリークします。

### トランスポートの操作の追加

`prod/include_internal/process_orchestration/ipc_transport.h` の `pos_ipc_transport_ops` (89 〜 116 行目) に、`reactor_destroy` の直前へ、次の操作を加えます。

```c
int (*reactor_drain)(pos_ipc_transport_reactor *reactor, pos_ipc_deadline deadline, cplat_error *detail_out);
```

Table: reactor_drain の契約

| 項目 | 内容 |
| --- | --- |
| 呼ぶ時点 | I/O スレッドが終了し、リアクターへ登録したすべての接続を `conn_close` で閉じた後。`reactor_wait` と同時に呼びません |
| 処理 | 待ち受けの受け付けを取り消し、取り消した受け付けと、閉じた接続の読み込みの完了通知を、期限まで受け取ります。閉じた接続の領域は、完了通知を受け取った時点で解放します |
| 戻り値 | 未完了の入出力が残っていなければ `CPLAT_OK`。期限までに受け取れなければ `CPLAT_ERR_TIMEOUT`。完了通知の取得そのものが失敗した場合は、その失敗に対応する `CPLAT_ERR_*` |
| 再度の呼び出し | `CPLAT_OK` 以外を返した後も、再度呼べます。続きから受け取ります |
| `CPLAT_OK` の後 | `reactor_destroy` を呼べます |

`reactor_destroy` の契約を、「`reactor_drain` が `CPLAT_OK` を返した後、または非同期の入出力を 1 つも開始していないリアクターに対して呼ぶ」に改めます。Doxygen コメントを、スキル `maintain-doxygen-comment` に従って、操作テーブルの直前のコメント (83 〜 88 行目) へ追記します。

Table: 各トランスポートの reactor_drain

| トランスポート | 関数 | 内容 |
| --- | --- | --- |
| Linux の AF_UNIX | `unix_linux_reactor_drain` (新設、`ipc_transport_unix_linux.c`) | 非同期の入出力がないため、何もせず `CPLAT_OK` を返します |
| Windows の AF_UNIX | `unix_win_reactor_drain` (新設、`ipc_transport_unix_windows.c`) | `WSAPoll` による待機で、非同期の入出力がないため、何もせず `CPLAT_OK` を返します |
| Windows の名前付きパイプ | `pipe_win_reactor_drain` (新設、`ipc_transport_pipe_windows.c`) | 次の節のとおりです |

各ファイルの操作テーブル (`g_unix_linux_ops`、`g_unix_win_ops`、`g_pipe_win_ops`) に、`reactor_wakeup` と `reactor_destroy` の間へ新しい関数を加えます。関数の前方宣言と Doxygen コメントは、既存の `reactor_destroy` の前方宣言の直前に置きます (トップ ダウン記載規則)。

### 名前付きパイプのリアクターの状態

`struct pos_ipc_transport_reactor` (64 〜 73 行目) に、次のメンバーを加えます。

Table: リアクターに加えるメンバー

| メンバー | 型 | 意味 |
| --- | --- | --- |
| `pending_reads` | `volatile LONG` | IOCP へ完了通知が届く読み込みのうち、まだ完了通知を受け取っていない数 |
| `draining` | `int` | `reactor_drain` を開始したら 1。受け付けを再開しません |

既存の `pad` メンバーは、構造体のパディングの規則 ([コーディング規範](../../../../general/docs/coding-guideline.md) の「構造体のパディングと予約フィールド」) に合わせて調整します。

`pending_reads` は次の時点で増減します。

- `pipe_win_reactor_add_conn` (616 〜 658 行目): `POS_IPC_PIPE_STATE_READ_PENDING` を立てる 640 行目の直後に `InterlockedIncrement` します。`ReadFile` が `ERROR_IO_PENDING` 以外で同期的に失敗した場合 (645 〜 652 行目) は、`InterlockedDecrement` で戻します。`ReadFile` が同期的に成功した場合も、完了通知は IOCP に届くため、戻しません。
- `pipe_win_reactor_wait` (673 〜 791 行目) と `pipe_win_reactor_drain`: 接続の読み込みの完了通知 (`ov != &reactor->accept_ov`) を受け取ったら、`InterlockedDecrement` します。

> [!NOTE]
> パイプのハンドルには `FILE_SKIP_COMPLETION_PORT_ON_SUCCESS` を設定していないため、同期的に成功した重ね合わせの入出力にも、完了通知が IOCP に届きます。
> see: <https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-setfilecompletionnotificationmodes>

### pipe_win_reactor_drain の手順

1. `draining` を 1 にします。
2. 受け付けが未完了 (`accept_pending != 0`) で、まだ取り消していなければ、`CancelIoEx(reactor->accept_pipe, &reactor->accept_ov)` を呼びます。この時点では、受け付けのパイプのハンドルを閉じません。完了通知を受け取った後に閉じます。
3. `accept_pending == 0` かつ `pending_reads == 0` になるまで、次を繰り返します。
    1. 期限の残りを `pos_ipc_deadline_remaining_ms` でミリ秒にし、`GetQueuedCompletionStatus` で待ちます。
    2. 戻り値が偽で `ov == NULL` の場合: `GetLastError()` が `WAIT_TIMEOUT` なら `CPLAT_ERR_TIMEOUT` を返します。それ以外は `map_win32_result` の結果を返します。
    3. 起床の通知 (`key == POS_IPC_IOCP_KEY_WAKEUP`、または `ov == NULL`) は読み捨てます。
    4. `ov == &reactor->accept_ov` の場合: `accept_pending` を 0 にし、受け付けのパイプのハンドルを `CloseHandle` で閉じて `INVALID_HANDLE_VALUE` にします。受け付けが接続を確立していた場合も、受け付けを再開しません。
    5. それ以外 (接続の読み込み) の場合: `CONTAINING_RECORD` で接続を求め、`POS_IPC_PIPE_STATE_READ_PENDING` を落とし、`pending_reads` を減らします。`POS_IPC_PIPE_STATE_CLOSING` が立っていれば、接続を `free` します。立っていない場合は、契約違反 (閉じていない接続が残っている) です。`read_armed` を 0 にして読み捨てます。
4. `CPLAT_OK` を返します。

`pipe_win_reactor_wait` の受け付けの完了の処理 (716 〜 746 行目) は、`draining` が 1 の場合に `start_async_accept` を呼びません。

`GetQueuedCompletionStatus` の戻り値と `lpOverlapped` の組み合わせの意味は、Microsoft Learn の記載に従います。

see: <https://learn.microsoft.com/en-us/windows/win32/api/ioapiset/nf-ioapiset-getqueuedcompletionstatus>

`start_async_accept` が `ERROR_PIPE_CONNECTED` で `PostQueuedCompletionStatus` した通知 (904 行目) も、`ov == &reactor->accept_ov` として手順 3.4 で受け取ります。

### pipe_win_reactor_destroy の変更

- 受け付けの `CancelIoEx` と `CloseHandle` (808 〜 813 行目) を削除します。受け付けの取り消しは `reactor_drain` が行います。
- `accept_pending != 0` または `pending_reads != 0` の場合は、IOCP とロックを含め、何も解放せずに戻ります (契約違反の呼び出しでも、OS が書き込みうる領域を解放しないため)。
- 上記以外は、受け付けのパイプが残っていれば閉じ、IOCP とロックを閉じ、リアクターを解放します。

`pipe_win_reactor_create` (567 〜 614 行目) の失敗の経路 (607 行目) は、非同期の受け付けを開始していないため、`pipe_win_reactor_destroy` をそのまま呼べます。

### サーバーの停止の手順

対象: `prod/libsrc/process_orchestration/ipc/ipc_server.c`

`pos_ipc_server_stop` (477 〜 551 行目) を、次の順にします。

1. 引数と期限を検証します (現状どおり)。
2. `started == 0` なら `CPLAT_OK` を返します (現状どおり)。
3. `stopping` を 1 にし、ワーカーと I/O スレッドを起こします (現状どおり)。
4. I/O スレッドとワーカー スレッドの終了を期限まで待ちます。期限切れなら `CPLAT_ERR_TIMEOUT` を返します (現状どおり)。
5. `close_all_connections` で、残った接続を閉じます。`close_all_connections` からは、`server->started = 0;` (1110 行目) を削除します。
6. リアクターが残っていれば、`server->ops->reactor_drain(server->reactor, deadline, detail_out)` を呼びます。`CPLAT_OK` 以外なら、その値を返します。リアクター、リスナー、作業用バッファーは解放せず、`started` は 1 のままです。
7. `reactor_destroy`、`listener_close`、`free_worker_buffers` を呼びます (現状どおり)。
8. ロックを取って `started` を 0 にし、`CPLAT_OK` を返します。

再度の停止では、手順 4 のスレッドのハンドルが `NULL` のため待たずに進み、手順 5 は空きスロットだけのため何もせず、手順 6 で続きの完了通知を受け取ります。

`pos_ipc_server_dispose` (555 〜 583 行目) は、`started != 0` の場合に呼ぶ `pos_ipc_server_stop` の戻り値を確かめます。`CPLAT_OK` 以外なら、サーバーの領域を含め何も解放せずに戻ります。スレッドまたは OS が参照しうる領域を、解放しないためです。

`pos_ipc_server_start` の失敗の経路 (460 行目と 468 行目) は、現状どおり期限なしの停止を呼びます。

### 公開 API の Doxygen コメント

`prod/include/process_orchestration/ipc.h` の `pos_ipc_server_stop` (314 〜 335 行目) の Doxygen コメントを、次の内容に改めます。

- `@return` の期限切れの説明: 「期限までに、スレッドの終了、または取り消した入出力の完了を確認できなかった場合は `CPLAT_ERR_TIMEOUT` を返します。」
- 本文: 「`CPLAT_ERR_TIMEOUT` の場合、サーバーは停止が未完了の状態で残り、再度この関数を呼んで続きを待てます。」

`pos_ipc_server_dispose` (337 〜 344 行目) の Doxygen コメントに、「停止が完了しなかった場合は、資源を解放せずに戻ります。」を加えます。

> [!NOTE]
> 停止の期限と未完了の状態の保持は、機能仕様の `POS-IPC-FUNC-006` <!-- pos-req: uuid=2da5bf82-b153-4fcf-b007-f3665891eb22 --> の範囲内です。機能仕様は変更しません。

### テスト

Table: リアクターの破棄のテスト

| テスト | 場所 | OS | 確かめる内容 |
| --- | --- | --- | --- |
| `DrainReleasesClosedConnectionAfterCancelledRead` | `ipcTransportPipeWindowsTest` | Windows | 受け付けた接続を `reactor_add_conn` で監視した後に `conn_close` で閉じると、その時点では解放されないこと。`reactor_drain` が `CPLAT_OK` を返し、その中で接続が 1 回だけ `free` されること |
| `DrainWaitsForCancelledAccept` | `ipcTransportPipeWindowsTest` | Windows | 受け付けの待ちが残るリアクターで、`reactor_drain` が `CPLAT_OK` を返した後、2 回目の `reactor_drain` も `CPLAT_OK` を返すこと。`reactor_destroy` の後に、同じ名前で `listener_open` が成功すること |
| `DrainTimesOutThenResumes` | `ipcTransportPipeWindowsTest` | Windows | `GetQueuedCompletionStatus` の mock が 1 回目に期限切れを返すと、`reactor_drain` が `CPLAT_ERR_TIMEOUT` を返し、接続が解放されないこと。2 回目の `reactor_drain` が `CPLAT_OK` を返し、接続が解放されること |
| `StopReturnsTimeoutWhileDrainIsIncompleteThenCompletes` | `ipcServerTest` | Linux と Windows | 1 回目に `CPLAT_ERR_TIMEOUT` を返す `reactor_drain` を持つ操作テーブルへ差し替えると、`pos_ipc_server_stop` が `CPLAT_ERR_TIMEOUT` を返し、2 回目の `pos_ipc_server_stop` が `CPLAT_OK` を返すこと。その後、`pos_ipc_server_start` が成功すること |

`free` の呼び出しを確かめるテストは、`makepart.mk` の `DEFINES` に `TESTFW_MOCK_STDLIB_FREE` を加えます (`app/cjson/test/src/cmd/cjsonTest/makepart.mk` と同じ形)。

`ipcServerTest` の操作テーブルの差し替えには、inject 機能を使います。`ipc_server.inject.c` に、サーバーの `ops` を差し替えるアクセサーを置き、宣言を `ipc_server.inject.h` に置きます ([テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の「ファイル内に閉じた関数は inject で到達させる」)。差し替える操作テーブルは、`pos_ipc_transport_get_ops` で得た実際の操作テーブルを写し、`reactor_drain` だけを、1 回目に `CPLAT_ERR_TIMEOUT` を返し 2 回目以降は実際の関数へ委ねる関数にします。

既存の `ipcUnitTest` (Windows では `POS_IPC_BACKEND_NAMED_PIPE` を含むパラメーター化テスト) が、変更後もすべて合格することを確かめます。

## 名前付きパイプの保護のテスト

`ipcTransportPipeWindowsTest` に、次の 3 つのテストを加えます。テストのファイルは、既存の `ipcTransportPipeWindowsTest.cc` と分け、`ipcTransportPipeWindowsProtectionTest.cc` (スイート名 `ipcTransportPipeWindowsProtectionTest`) にします。

Table: 名前付きパイプの保護のテスト

| テスト | 確かめる内容 | 確かめ方 |
| --- | --- | --- |
| `PipeDaclAllowsOnlyCreatorAndLocalSystem` | DACL が、作成ユーザーと LocalSystem だけを許可すること | `listener_open` でパイプを作り、テストから `CreateFileW` (`GENERIC_READ`) で開いたハンドルに `GetSecurityInfo` (`SE_KERNEL_OBJECT`、`DACL_SECURITY_INFORMATION`) を呼びます。ACE が 2 つだけで、どちらも `ACCESS_ALLOWED_ACE_TYPE` であり、SID の組が「呼び出しプロセスのユーザーの SID」と「`WinLocalSystemSid`」に一致することを確かめます。セキュリティ記述子の制御フラグに `SE_DACL_PROTECTED` が立っていることも確かめます |
| `PipeRejectsRemoteClients` | パイプの全インスタンスを `PIPE_REJECT_REMOTE_CLIENTS` 付きで作ること | `mock_cplat` の `CreateNamedPipeU` を `EXPECT_CALL` で捕らえ、実体へ委ねます。`listener_open` (最初のインスタンス) と `reactor_create` (2 つ目のインスタンス) のすべての呼び出しで、`dwPipeMode` に `PIPE_REJECT_REMOTE_CLIENTS` が含まれることを確かめます |
| `ClientRejectsServerOfDifferentUser` | クライアントが、別のユーザーのサーバーへの接続を拒否すること | testfw の `GetNamedPipeServerProcessId` の mock で、PID 4 (System プロセス) を返します。`client_connect` が `CPLAT_ERR_PERMISSION_DENIED` を返し、`conn_out` が `NULL` であることを確かめます。mock が `FALSE` を返す場合も、同じ結果になることを確かめます |

根拠の URL は、テストのコメントに `see: <URL>` で残します。

- `GetSecurityInfo`: <https://learn.microsoft.com/en-us/windows/win32/api/aclapi/nf-aclapi-getsecurityinfo>
- `PIPE_REJECT_REMOTE_CLIENTS`: <https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createnamedpipea>
- `GetNamedPipeServerProcessId`: <https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-getnamedpipeserverprocessid>

> [!NOTE]
> PID 4 の System プロセスは、テストを LocalSystem で実行しない限り、呼び出しプロセスと異なるユーザーです。`pos_ipc_win_verify_process_user` は、プロセスを開けない場合、トークンを開けない場合、SID が異なる場合のいずれでも `CPLAT_ERR_PERMISSION_DENIED` を返すため、権限の有無に関わらず結果が定まります。

`mock_cplat` をこの app のテストでリンクする方法は、`app/struct-meta/test/src/structMetaIndexFailureTest/makepart.mk` にならいます。`LIBS += mock_cplat mock_libc` とし、Windows では `CFLAGS` と `CXXFLAGS` に `/DCPLAT_STATIC` を加えます。テストの翻訳単位で `mock_cplat.h` をインクルードします ([テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の「GoogleTest / GoogleMock は testfw.h 経由で取り込む」の注記)。

## testfw の mock の追加

対象: `framework/testfw/include/mock_windows.h`、`framework/testfw/libsrc/mock_libc/`

スキル `create-testfw-mock` の手順で、次の mock を追加します。いずれも実体へ委ねる既定動作を持たせます。

Table: 追加する testfw の mock

| 関数 | 使う単位 | 用途 |
| --- | --- | --- |
| `GetNamedPipeServerProcessId` | U4 | サーバーの作成ユーザーの確認の失敗の注入 |
| `GetQueuedCompletionStatus` | U3b | リアクターの完了通知の待ちの期限切れの注入 |
| `WSAIoctl` (`mock_winsock.h`) | U8 (使える場合だけ) | `SIO_AF_UNIX_GETPEERPID` の失敗と、別のプロセスの PID の注入 |

## メモリ確保の失敗のテスト

### 失敗の注入の方式

- `TEST_SRCS` に指定したソースの `malloc` と `calloc` は、testfw の override ヘッダーにより `mock_malloc` と `mock_calloc` へ置き換わります。既定の動作は実体への委譲です (`framework/testfw/libsrc/mock_libc/mock_stdlib.cc`)。
- 失敗させる確保は、mock の第 3 引数 (呼び出し元の関数名) と、その関数の中での呼び出しの順序で選びます。行番号では選びません。行が動くとテストが壊れるためです。

```cpp
// pos_ipc_server_create の 2 回目の calloc (slots) だけを失敗させる例
EXPECT_CALL(mock_stdlib, calloc(_, _, StrEq("pos_ipc_server_create"), _, _))
    .WillOnce(Invoke(delegate_real_calloc))
    .WillOnce(Return(nullptr))
    .WillRepeatedly(Invoke(delegate_real_calloc));
```

- 確保済みの領域の解放は、`DEFINES += TESTFW_MOCK_STDLIB_FREE` で `free` も mock にし、委譲した `calloc` と `malloc` が返したポインターが、それぞれ 1 回ずつ `free` に渡ることで確かめます。
- ハンドルとソケットの解放は、確保の失敗の後に同じ名前で `listener_open` が成功すること、または接続した相手が切断を観測することで確かめます。
- 動作中の確保 (受け付けごとの接続、要求ごとのペイロード) は、失敗の後もサーバーやリアクターが動き続けることを確かめます。

### テストのディレクトリ

`test/src/libprocess_orchestrationTest/` の配下に、次のディレクトリを設けます。各ディレクトリは、テンプレートの `makefile` と `makepart.mk` を持ちます。`makepart.mk` は、`TEST_SRCS` に対象のソース 1 本を指定し、`LIBS += mock_libc` と `DEFINES += TESTFW_MOCK_STDLIB_FREE` を指定します。対象以外の IPC 層のソースは、`test/makepart.mk` が指定する `process_orchestration` ライブラリの実体を使います (既存の `ipcTransportTest` と同じ構成)。

Table: メモリ確保の失敗のテストの配置

| ディレクトリ | `TEST_SRCS` | 確保の数 | 実行する OS |
| --- | --- | --- | --- |
| `ipcServerTest` (新設) | `ipc/ipc_server.c` | 7 | Linux と Windows |
| `ipcClientTest` (新設) | `ipc/ipc_client.c` | 1 | Linux と Windows |
| `orchestratorClientTest` (新設) | `orchestrator/orchestrator_client.c` | 1 | Linux と Windows |
| `ipcTransportUnixLinuxTest` (分割) | `ipc/ipc_transport_unix_linux.c` | 7 | Linux |
| `ipcTransportUnixWindowsTest` (新設) | `ipc/ipc_transport_unix_windows.c` | 7 | Windows |
| `ipcTransportPipeWindowsTest` (分割) | `ipc/ipc_transport_pipe_windows.c` | 4 | Windows |
| `ipcWinSecurityTest` (新設) | `ipc/ipc_win_security.c` | 1 (呼び出しの経路は 3) | Windows |

### 確保の一覧と期待する結果

ソースのパスは `prod/libsrc/process_orchestration/` からの相対パスです。

Table: ipc_server.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 260 | `pos_ipc_server_create` | サーバー (1 回目の `calloc`) | `CPLAT_ERR_OUT_OF_MEMORY`、`*server_out == NULL` |
| 334 | `pos_ipc_server_create` | `slots` (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`、`*server_out == NULL`。成功した他の 3 つの `calloc` とサーバーが `free` されること |
| 335 | `pos_ipc_server_create` | `work_queue` (3 回目) | 同上 |
| 337 | `pos_ipc_server_create` | `worker_threads` (4 回目) | 同上 |
| 339 | `pos_ipc_server_create` | `worker_ctxs` (5 回目) | 同上 |
| 427 | `pos_ipc_server_start` | ワーカーの応答バッファー (`malloc`) | `worker_count = 2` で、2 回目を失敗させます。`CPLAT_ERR_OUT_OF_MEMORY`、1 回目のバッファーが `free` されること。リスナーを開かないこと (同じエンドポイントで別のサーバーが起動できること)。次の `pos_ipc_server_start` が成功すること |
| 859 | `finish_header` | 要求のペイロード (`malloc`) | `max_connections = 1` のサーバーへ、ペイロードが 1 バイト以上の要求を送ります。クライアントの呼び出しが `CPLAT_ERR_OUT_OF_MEMORY` (IPC 層の判定) を返すこと。次の要求が成功すること (スロットが解放されていること) |

Table: ipc_client.c と orchestrator_client.c の確保

| ファイル | 行 | 関数 | 期待する結果 |
| --- | --- | --- | --- |
| `ipc/ipc_client.c` | 164 | `pos_ipc_client_open` | `CPLAT_ERR_OUT_OF_MEMORY`、`*client_out == NULL`。サーバーへの接続が起きないこと (テストのサーバーのハンドラーが呼ばれないこと) |
| `orchestrator/orchestrator_client.c` | 219 | `pos_orch_child_echo_with_client` | スタックのバッファーを超える長さのメッセージで呼びます。`CPLAT_ERR_OUT_OF_MEMORY`。要求を送らないこと (テストのサーバーのハンドラーが呼ばれないこと)。同じクライアントで、次の呼び出しが成功すること |

Table: ipc_transport_unix_linux.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 322 | `unix_linux_client_connect` | 接続 | `CPLAT_ERR_OUT_OF_MEMORY`、`*conn_out == NULL`。サーバー側で受け付けた接続が切断を観測すること |
| 559 | `unix_linux_listener_open` | リスナー | `CPLAT_ERR_OUT_OF_MEMORY`。同じ名前で次の `listener_open` が成功すること (ソケットが閉じられていること) |
| 596 | `unix_linux_reactor_create` | リアクター (1 回目) | `CPLAT_ERR_OUT_OF_MEMORY`、`*reactor_out == NULL` |
| 620 | `unix_linux_reactor_create` | `entries` (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`。成功した `calloc` がすべて `free` されること |
| 621 | `unix_linux_reactor_create` | `poll_fds` (3 回目) | 同上 |
| 622 | `unix_linux_reactor_create` | `poll_map` (4 回目) | 同上 |
| 930 | `accept_peer` | 受け付けた接続 | `reactor_wait` が `ACCEPT` のイベントを返さないこと。クライアントが切断を観測すること。次の接続は受け付けること |

Table: ipc_transport_unix_windows.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 400 | `unix_win_client_connect` | 接続 | `CPLAT_ERR_OUT_OF_MEMORY`、`*conn_out == NULL`。サーバー側で受け付けた接続が切断を観測すること |
| 647 | `unix_win_listener_open` | リスナー | `CPLAT_ERR_OUT_OF_MEMORY`。同じ宛先で次の `listener_open` が成功すること (ソケット、ソケット ファイル、名前付きミューテックスが解放されていること) |
| 709 | `unix_win_reactor_create` | リアクター (1 回目) | `CPLAT_ERR_OUT_OF_MEMORY`、`*reactor_out == NULL` |
| 734 | `unix_win_reactor_create` | `entries` (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`。成功した `calloc` がすべて `free` されること |
| 735 | `unix_win_reactor_create` | `poll_fds` (3 回目) | 同上 |
| 736 | `unix_win_reactor_create` | `poll_map` (4 回目) | 同上 |
| 879 | `unix_win_reactor_wait` | 受け付けた接続 | `reactor_wait` が `ACCEPT` のイベントを返さないこと。クライアントが切断を観測すること。次の `reactor_wait` で、次の接続を受け付けること |

Table: ipc_transport_pipe_windows.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 330 | `pipe_win_client_connect` | 接続 | `CPLAT_ERR_OUT_OF_MEMORY`、`*conn_out == NULL` |
| 530 | `pipe_win_listener_open` | リスナー | `CPLAT_ERR_OUT_OF_MEMORY`。同じ名前で次の `listener_open` が成功すること (最初のインスタンスが閉じられていること) |
| 577 | `pipe_win_reactor_create` | リアクター | `CPLAT_ERR_OUT_OF_MEMORY`、`*reactor_out == NULL` |
| 724 | `pipe_win_reactor_wait` | 受け付けた接続 | `reactor_wait` が `ACCEPT` のイベントを返さないこと。クライアントが切断を観測すること。次の接続を受け付けること |

Table: ipc_win_security.c の確保

| 行 | 関数 | 経路 | 期待する結果 |
| --- | --- | --- | --- |
| 204 | `read_token_user` | `pos_ipc_win_get_current_user_sid_string` から | `CPLAT_ERR_OUT_OF_MEMORY` |
| 204 | `read_token_user` | `pos_ipc_win_make_owner_security` から (上の経路を通る) | `CPLAT_ERR_OUT_OF_MEMORY`、`*descriptor_out == NULL` |
| 204 | `read_token_user` | `pos_ipc_win_verify_process_user` の自身のトークン (1 回目) | `CPLAT_ERR_OUT_OF_MEMORY` |
| 204 | `read_token_user` | `pos_ipc_win_verify_process_user` の相手のトークン (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`。1 回目のバッファーが `free` されること |

### pos_ipc_win_verify_process_user の変更

対象: `prod/libsrc/process_orchestration/ipc/ipc_win_security.c` の `pos_ipc_win_verify_process_user` (151 〜 192 行目)、`prod/include_internal/process_orchestration/ipc_win_security.h` の宣言 (61 〜 67 行目)

- `read_token_user` が `CPLAT_ERR_OUT_OF_MEMORY` を返した場合は、`CPLAT_ERR_OUT_OF_MEMORY` を返します。現状は、176 〜 182 行目の条件式が失敗をまとめて `CPLAT_ERR_PERMISSION_DENIED` にしています。条件式を分け、`read_token_user` の結果を順に判定します。
- それ以外の失敗 (プロセスやトークンを開けない、トークンの読み取りが失敗した、SID が異なる) は、現状どおり `CPLAT_ERR_PERMISSION_DENIED` を返します。
- ヘッダーの `@return` を「同じなら `CPLAT_OK`、メモリ確保に失敗した場合は `CPLAT_ERR_OUT_OF_MEMORY`、異なる場合や確認できない場合は `CPLAT_ERR_PERMISSION_DENIED` を返します。」に改めます。

呼び出し元の `pipe_win_client_connect` (323 〜 328 行目) は、戻り値をそのまま返すため変更しません。

### テストの説明と要件コメント

各テストは、[テスト方法](../../../../../framework/testfw/docs/how-to-test.md) と [機能仕様の記載規範](../../../../general/docs/functional-spec-guideline.md) の「下流成果物での参照記法」に従い、説明コメントの直後に要件コメントを置きます。確保の失敗は、各関数の契約 (結果コード) の確認であり、対応する機能要件がない場合は要件コメントを置きません。

## Windows の AF_UNIX の接続相手の確認

### 調査の手順

Windows の実機で、次の順に調べます。リポジトリへは、調査のためのコードを置きません。調査のプログラムは、セッションの一時ディレクトリに置きます。

1. 環境を記録します。Windows のビルド番号 (`[System.Environment]::OSVersion.Version` と `(Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion').DisplayVersion`)、Visual Studio と Windows SDK の版。
2. インストールした Windows SDK の `afunix.h` (`C:\Program Files (x86)\Windows Kits\10\Include\<版>\shared\afunix.h`) に、`SIO_AF_UNIX_GETPEERPID` の定義があるかを確かめ、定義の内容を記録します。
3. サーバーとクライアントを別のプロセスで動かす調査のプログラムを作ります。サーバーは `AF_UNIX` で待ち受け、クライアントは接続します。両側で、接続したソケットに次の呼び出しを行います。

    ```c
    ULONG peer_pid = 0;
    DWORD bytes = 0;
    int rc = WSAIoctl(sock, SIO_AF_UNIX_GETPEERPID, NULL, 0, &peer_pid, sizeof(peer_pid), &bytes, NULL, NULL);
    ```

4. 各側で、`rc`、`WSAGetLastError()`、`peer_pid`、`bytes` を記録し、`peer_pid` が相手のプロセスの `GetCurrentProcessId()` と一致するかを確かめます。接続を 100 回繰り返します。
5. 非ブロッキングのソケット (`ioctlsocket` の `FIONBIO`) でも同じ結果になるかを確かめます。製品のソケットは非ブロッキングです。

### 判定と分岐

次の条件をすべて満たす場合に「使える」と判定します。

- 手順 2 で、Windows SDK の `afunix.h` に定義があります。
- 手順 4 と 5 で、クライアントとサーバーの両側の 100 回すべてで、`rc == 0` かつ `peer_pid` が相手の PID と一致します。`bytes` は判定に使いません ([WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676) の報告のため)。

> [!IMPORTANT]
> Windows SDK に定義がなく、動作だけが条件を満たす場合は、記載のない値を自前で定義して使うかの判断が新たに必要です。この場合は U8 に進まず、調査の結果を示してユーザーに確認します。

```mermaid
flowchart TD
    A["U7: 実機で調査"] --> B{"SDK に定義があり<br/>両側で 100 回とも正しい PID"}
    B -- "はい (使える)" --> C["U8: 両側で SID を照合する処理を実装"]
    B -- "SDK に定義がなく<br/>動作は条件を満たす" --> D["実装を止めてユーザーに確認"]
    B -- "いいえ (使えない)" --> E["結果を verification-guide.md に記録し<br/>review-fix BL-003 を閉じる"]
    C --> F["U9: 性能の計測"]
    E --> F
```

Figure: Windows の AF_UNIX の接続相手の確認の分岐

### 使える場合の実装

対象: `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c`

- ファイル内の補助関数 `verify_peer_user` を新設します。`WSAIoctl` で `SIO_AF_UNIX_GETPEERPID` を呼び、失敗した場合は `cplat_error_capture_windows_error` で記録して `CPLAT_ERR_PERMISSION_DENIED` を返します。成功した場合は `pos_ipc_win_verify_process_user((DWORD)peer_pid, detail_out)` の結果を返します。戻りの長さ (`bytes`) は使いません。
- `unix_win_client_connect` (326 〜 411 行目): 接続の完了の後 (`connect` の即時成功と、`SO_ERROR` の確認の後の両方)、接続の領域の確保 (400 行目) の前に `verify_peer_user` を呼びます。失敗した場合は `closesocket` して、その結果コードを返します。
- `unix_win_reactor_wait` の受け付けの繰り返し (863 〜 892 行目): `set_nonblocking` の後、接続の領域の確保 (879 行目) の前に `verify_peer_user` を呼びます。失敗した場合は `closesocket` して、次の受け付けへ進みます (`continue`)。Linux の `accept_peer` と同じ扱いです。
- `#include <ipc_win_security.h>` が未取り込みなら加えます。
- 根拠のコメントとして、`see:` に調査の結果を記録した `docs/verification-guide.md` の節と、[WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676) を残します。Microsoft の公式文書に記載がない値であることを、コメントに明記します。

テストは `ipcTransportUnixWindowsTest` に加えます。testfw の `WSAIoctl` の mock で、PID 4 を返す場合と、`SOCKET_ERROR` を返す場合を注入し、次を確かめます。

- クライアント: `client_connect` が `CPLAT_ERR_PERMISSION_DENIED` を返し、`*conn_out == NULL` であること。
- サーバー: `reactor_wait` が `ACCEPT` のイベントを返さず、クライアントが切断を観測すること。

機能仕様の `POS-IPC-FUNC-004` <!-- pos-req: uuid=21dd1a57-0e06-4ec1-9d5f-ee91940e0706 --> (作成ユーザーと異なるユーザーのプロセスからの接続を許可しない) の範囲内のため、機能仕様は変更しません。テストの要件コメントには、この要件を記載します。

### 使えない場合の記録

`docs/verification-guide.md` の「Windows でだけ確認できる項目」の後に、「Windows の AF_UNIX の接続相手の確認」の節を設け、調査の環境、手順、結果を記録します。結果の要旨は「`SIO_AF_UNIX_GETPEERPID` は使えないため、Windows の `AF_UNIX` の保護は、ソケットを置くディレクトリの ACL だけである」です。review-fix BL-003 は、この記録をもって閉じます。

## Windows の既定のトランスポート

### 保護の水準の比較

Table: Windows のトランスポートの保護の水準

| トランスポート | クライアントがサーバーを確かめる | サーバーがクライアントを拒否する | 判定 |
| --- | --- | --- | --- |
| 名前付きパイプ | する (サーバーの PID のユーザーの SID) | する (DACL で作成ユーザーと LocalSystem だけを許可) | 確かめられる |
| `AF_UNIX` (U7 で使える場合) | する (U8 で実装) | する (U8 で実装) | 確かめられる |
| `AF_UNIX` (U7 で使えない場合) | しない | しない (ディレクトリの ACL だけ) | 確かめられない |

### 決定の規則

- U7 で使えないと判定した場合は、Windows の既定を名前付きパイプにします。計測の結果は、記録だけに使います。
- U7 で使えると判定した場合は、計測の結果で決めます。計測の 3 条件 (256 バイトの単一接続、256 バイトの 4 並列接続、64 KiB の単一接続) のすべてで、持続接続 (`persistent`) の p50 が小さく、かつスループットが大きいトランスポートを既定にします。
- 条件または指標で結果が分かれた場合は、既定を決めずに作業を止め、計測の結果を示してユーザーに確認します。

### 計測の手順

`docs/verification-guide.md` の「Windows でのトランスポート性能比較ベンチマーク」の 3 つのコマンド (各 2 つのトランスポート) を、Release 構成のビルドで、ほかの負荷のない状態で実行します。各コマンドを 3 回実行し、スループットが中央値の回の値を、同節の記録の表へ記入します。表の前に、計測の環境 (Windows のビルド番号、CPU、メモリ、ビルド構成、計測日) を記録します。計測は U8 の後 (使えない場合は U7 の後) に行います。U8 で接続ごとの確認を加えると、`AF_UNIX` の単発接続の性能が変わるためです。

### 既定を名前付きパイプにする場合の変更

Table: 既定を名前付きパイプにする場合の変更箇所

| ファイル | 箇所 | 変更 |
| --- | --- | --- |
| `prod/libsrc/process_orchestration/ipc/ipc_endpoint.c` | `pos_ipc_endpoint_resolve` の `switch` (112 〜 125 行目) | Windows では `POS_IPC_BACKEND_DEFAULT` を `POS_IPC_BACKEND_NAMED_PIPE` へ解決します。Linux は `POS_IPC_BACKEND_AF_UNIX` のままです |
| 同上 | `pos_ipc_transport_get_ops` の `switch` (208 〜 229 行目) | `POS_IPC_BACKEND_DEFAULT` を受け取った場合も、上と同じ対応にします |
| `prod/include/process_orchestration/ipc.h` | `POS_IPC_BACKEND_DEFAULT` のコメント (89 行目) | 「各 OS の既定 (Linux は AF_UNIX、Windows は名前付きパイプ)。」 |
| `docs/functional-spec/ipc.md` | `POS-IPC-COMP-002` の要件文 (39 行目) | 「Linux では Unix ドメイン ソケットを提供し、Windows では名前付きパイプを既定としつつ Unix ドメイン ソケットも選択できるトランスポート構成を提供します。」。各 OS のトランスポート構成という論理要件は変わらないため、要件 ID と UUID を維持します。同文書の「選択の指針」など、既定に触れる記述もそろえます |
| `README.md`、`docs/verification-guide.md` | 既定のトランスポートに触れる記述 | 新しい既定に合わせます |
| `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc` | `ScopeAndAddressLimit` (693 行目〜) など、`POS_IPC_BACKEND_DEFAULT` を使うテスト | 既定の解決先を確かめるテストを加えます (Windows では名前付きパイプ、Linux では `AF_UNIX`) |

`AF_UNIX` が既定のままと決まった場合は、コードと機能仕様を変更せず、`docs/verification-guide.md` に計測の結果と判定を記録します。

`orchestrationE2ETest` (187 行目と 343 行目) は `POS_IPC_BACKEND_DEFAULT` を使います。既定を変えた場合は、Windows で合格することを確かめます。

## 過去の課題 ID の参照の整理

Table: 課題 ID の参照の変更

| ファイル | 行 | 変更 |
| --- | --- | --- |
| `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc` | 421、456、551、581、630、818、918 | 説明コメントの末尾の ` (BL-xxx)` を削除します。直後の要件コメントはそのまま残します |
| `test/src/libprocess_orchestrationTest/ipcTransportTest/ipcTransportPipeWindowsTest.cc` (U2 の後は `ipcTransportPipeWindowsTest/` へ移動) | 79 | 同上 (`BL-005`) |
| `test/src/integration/orchestrationE2ETest/orchestrationE2ETest.cc` | 306 〜 307、427 | 同上 (`BL-017、BL-006`、`BL-019`)。306 〜 307 行目は、2 行目が ` (BL-017、BL-006)。` だけになるため、1 行目の末尾に句点を付けて 2 行目を削除します |
| `docs/verification-guide.md` | 90 | 文を「計測結果は、Windows の既定のトランスポートを決める根拠です (要件 `POS-IPC-COMP-002` <!-- pos-req: uuid=f19f4f3c-4976-490e-9f05-852ed5f9bfb2 -->)。」に改めます。U10 の結果で、決めた既定と判定の理由を追記します |
| `docs/verification-guide.md` | 94 | 括弧書きの `BL-001` を、要件 `POS-IPC-FUNC-005` <!-- pos-req: uuid=43af31c0-aa54-4957-b18f-b22da8bc0ea8 --> の参照に置き換えます |

テストの結果の Markdown (`results/`) は、テストの再実行で作り直されるため、手で直しません。

置き換えた後、`docs/prompts/` を除く app の配下で、`grep -rn "BL-[0-9]" --include=*.cc --include=*.c --include=*.h --include=*.md` の結果が、`results/` の配下だけになることを確かめます。

## 作業の単位

### 一覧と依存

Table: 作業の単位

| 単位 | 内容 | 主な対象 | 規模 | 検証する OS | 依存 |
| --- | --- | --- | --- | --- | --- |
| U1 | testfw の mock の追加 (`GetNamedPipeServerProcessId`、`GetQueuedCompletionStatus`) | `framework/testfw/include/mock_windows.h`、`framework/testfw/libsrc/mock_libc/` | 小 | Windows (作成は Linux でも可) | なし |
| U2 | `ipcTransportTest` の分割 | `test/src/libprocess_orchestrationTest/` | 小 | Linux (Windows の 2 つは U3b で確認) | なし |
| U3a | `reactor_drain` の操作の追加とサーバーの停止の手順 | `ipc_transport.h`、`ipc_server.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc.h`、`ipcServerTest` (新設) | 中 | Linux | U2 |
| U3b | 名前付きパイプの `reactor_drain` と破棄 | `ipc_transport_pipe_windows.c`、`ipcTransportPipeWindowsTest` | 中 | Windows | U1、U3a |
| U4 | 名前付きパイプの保護の 3 テスト | `ipcTransportPipeWindowsTest` | 小 | Windows | U1、U3b |
| U5 | 確保の失敗のテスト (Linux で実行できる 16 か所) | `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest` | 中 | Linux (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest` は U6 で Windows でも実行) | U3a |
| U6 | 確保の失敗のテスト (Windows の 12 か所) と `pos_ipc_win_verify_process_user` の変更 | `ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`、`ipc_win_security.c`、`ipc_win_security.h` | 中 | Windows | U2、U4 |
| U7 | `SIO_AF_UNIX_GETPEERPID` の調査 | セッションの一時ディレクトリ (リポジトリは変更しない) | 小 | Windows | なし |
| U8 | `AF_UNIX` の接続相手の確認の実装 (U7 で使える場合だけ) | `ipc_transport_unix_windows.c`、testfw の `WSAIoctl` の mock、`ipcTransportUnixWindowsTest` | 中 | Windows | U6、U7 |
| U9 | 性能の計測 | `docs/verification-guide.md` | 小 | Windows | U3b、U8 (使えない場合は U7) |
| U10 | 既定のトランスポートの確定と反映 | `ipc_endpoint.c`、`ipc.h`、`docs/functional-spec/ipc.md`、`README.md`、`docs/verification-guide.md`、`ipcUnitTest.cc` | 小 | Linux と Windows | U9 |
| U11 | 過去の課題 ID の参照の整理 | テスト 3 本、`docs/verification-guide.md` | 小 | Linux | U2 |
| U12 | 全体の確認 | app の全体 | 小 | Linux と Windows | すべて |

```mermaid
flowchart LR
    U1 --> U3b
    U2 --> U3a --> U3b --> U4 --> U6
    U3a --> U5
    U2 --> U6
    U2 --> U11
    U6 --> U8
    U7 --> U8 --> U9
    U3b --> U9 --> U10
    U5 --> U12
    U10 --> U12
    U11 --> U12
```

Figure: 作業の単位の依存

並行して進められるのは、Linux の U5 と U11、Windows の U7 です。同じ app の `make` は同時に 1 本だけ実行します。サブエージェントへ委譲する場合は、担当の範囲 (ディレクトリ) を限定し、`make clean` を禁止します。

### 各単位の手順と受入条件

#### U1 testfw の mock の追加

- 手順: スキル `create-testfw-mock` に従い、`GetNamedPipeServerProcessId` と `GetQueuedCompletionStatus` を `mock_windows.h` と `framework/testfw/libsrc/mock_libc/mock_<関数名>.cc` に追加します。既定の動作は実体への委譲です。
- 受入条件: Windows で `framework/testfw` のビルドが成功し、内容のある `.warn` ファイルがないこと。U3b と U4 のテストから使えること。
- 検証のコマンド (Windows): `cd framework/testfw && make`

#### U2 ipcTransportTest の分割

- 手順: `ipcTransportTest/` を、`ipcTransportUnixLinuxTest/` (`ipcTransportLinuxTest.cc` を `ipcTransportUnixLinuxTest.cc` に改名し、スイート名を `ipcTransportUnixLinuxTest` にそろえる) と `ipcTransportPipeWindowsTest/` (`ipcTransportPipeWindowsTest.cc` を移し、スイート名を `ipcTransportPipeWindowsTest` にそろえる) に分けます。各ディレクトリの `makepart.mk` は、`TEST_SRCS` に対象のソース 1 本を指定し、`LIBS += mock_libc` を指定します。テンプレートの `makefile` を置きます。古い `ipcTransportTest/` は削除します (`git rm` ではなく `rm` を使います)。`docs/verification-guide.md` の `ipcTransportTest` の記述 (44 行目付近) を、新しいディレクトリ名に改めます。
- 受入条件: Linux で `ipcTransportUnixLinuxTest` の既存の 8 つのテストがすべて合格すること。`ipcTransportPipeWindowsTest` が Linux でビルドでき、テストが 0 件であること。
- 検証のコマンド (Linux): `cd app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest && make && make test`

#### U3a reactor_drain の操作の追加とサーバーの停止の手順

- 手順: [トランスポートの操作の追加](#トランスポートの操作の追加) と [サーバーの停止の手順](#サーバーの停止の手順) を実装します。Linux と Windows の `AF_UNIX` は、何もしない `reactor_drain` を加えます。名前付きパイプは、この単位では、何もせず `CPLAT_OK` を返す仮の `pipe_win_reactor_drain` を操作テーブルへ加え、Windows でビルドが通る状態を保ちます (U3b で置き換えます)。`ipcServerTest` を新設し、`StopReturnsTimeoutWhileDrainIsIncompleteThenCompletes` を加えます。`ipc.h` の Doxygen コメントを改めます。
- 受入条件: Linux で `ipcServerTest`、`ipcUnitTest`、`ipcTransportUnixLinuxTest`、`orchestrationE2ETest` がすべて合格すること。`clang-format` と `python3 app/general/bin/check_c_topdown.py` が変更したソースで違反を出さないこと。
- 検証のコマンド (Linux): `cd app/process-orchestration-sample && make && make test`

#### U3b 名前付きパイプの reactor_drain と破棄

- 手順: [名前付きパイプのリアクターの状態](#名前付きパイプのリアクターの状態)、[pipe_win_reactor_drain の手順](#pipe_win_reactor_drain-の手順)、[pipe_win_reactor_destroy の変更](#pipe_win_reactor_destroy-の変更) を実装し、[テスト](#テスト) の Windows の 3 つのテストを加えます。
- 受入条件: Windows で `ipcTransportPipeWindowsTest` (既存の 1 件と新しい 3 件) と `ipcUnitTest` (両方のトランスポート) と `ipcServerTest` が合格すること。
- 検証のコマンド (Windows): `cd app/process-orchestration-sample && make`、続けて `test/src/libprocess_orchestrationTest/` の `ipcTransportPipeWindowsTest`、`ipcUnitTest`、`ipcServerTest` の各ディレクトリで `make test`

#### U4 名前付きパイプの保護の 3 テスト

- 手順: [名前付きパイプの保護のテスト](#名前付きパイプの保護のテスト) を実装します。
- 受入条件: Windows で 3 つのテストが合格すること。DACL のテストで、試しに `ipc_win_security.c` の SDDL から `(A;;GA;;;SY)` を除くとテストが失敗することを、作業中に一度確かめ、元に戻すこと (テストが保護の誤りを検出できることの確認)。
- 検証のコマンド (Windows): `ipcTransportPipeWindowsTest` のディレクトリで `make test`

#### U5 確保の失敗のテスト (Linux)

- 手順: [メモリ確保の失敗のテスト](#メモリ確保の失敗のテスト) のうち、`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest` の 16 か所を実装します。
- 受入条件: Linux で 4 つのディレクトリのテストが合格すること。16 か所の各確保について、失敗させるテストが 1 つ以上あること。
- 検証のコマンド (Linux): 各ディレクトリで `make test`、続けて app のディレクトリで `make test`

#### U6 確保の失敗のテスト (Windows)

- 手順: `ipcTransportUnixWindowsTest` と `ipcWinSecurityTest` を新設し、`ipcTransportPipeWindowsTest` に追加して、Windows の 12 か所を実装します。[pos_ipc_win_verify_process_user の変更](#pos_ipc_win_verify_process_user-の変更) を実装します。U5 で作った `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest` を Windows でも実行します。
- 受入条件: Windows で 6 つのディレクトリのテストが合格すること。12 か所の各確保 (`ipc_win_security.c` は 4 つの経路) について、失敗させるテストが 1 つ以上あること。
- 検証のコマンド (Windows): 各ディレクトリで `make test`

#### U7 SIO_AF_UNIX_GETPEERPID の調査

- 手順: [調査の手順](#調査の手順) を行い、[判定と分岐](#判定と分岐) で判定します。
- 受入条件: 環境、手順、各回の結果、判定が記録されていること。記録は、使えない場合は `docs/verification-guide.md` へ、使える場合は U8 の作業の報告と `docs/verification-guide.md` へ残します。

#### U8 AF_UNIX の接続相手の確認の実装

- 手順: [使える場合の実装](#使える場合の実装) を行い、testfw に `WSAIoctl` の mock を追加します。
- 受入条件: Windows で `ipcTransportUnixWindowsTest` と `ipcUnitTest` (`AF_UNIX`) と `orchestrationE2ETest` が合格すること。
- 検証のコマンド (Windows): app のディレクトリで `make`、各ディレクトリで `make test`

#### U9 性能の計測

- 手順: [計測の手順](#計測の手順) を行います。
- 受入条件: `docs/verification-guide.md` の記録の表に、`-` が残っていないこと。計測の環境が記録されていること。

#### U10 既定のトランスポートの確定と反映

- 手順: [決定の規則](#決定の規則) で既定を決めます。規則で決まらない場合は、作業を止めてユーザーに確認します。決まった既定に応じて、[既定を名前付きパイプにする場合の変更](#既定を名前付きパイプにする場合の変更) を行うか、計測の結果と判定だけを記録します。
- 受入条件: `python3 app/general/bin/check_functional_spec.py` が成功すること (機能仕様を変えた場合)。Linux と Windows で app の `make test` が合格すること。
- 検証のコマンド: ワークスペースのルートで `python3 app/general/bin/check_functional_spec.py`。app のディレクトリで `make && make test` (Linux と Windows)

#### U11 過去の課題 ID の参照の整理

- 手順: [過去の課題 ID の参照の整理](#過去の課題-id-の参照の整理) を行います。
- 受入条件: 同節の `grep` の結果が `results/` の配下だけであること。変更した Markdown に `text_style_jp.py` の指摘がないこと。
- 検証のコマンド (Linux): `python3 framework/docsfw/bin/text_style_jp.py --dry-run app/process-orchestration-sample/docs/verification-guide.md`

#### U12 全体の確認

- Linux: app のディレクトリで `make && make test`。内容のある `.warn` ファイルがないこと。変更した C のソースで `clang-format` と `python3 app/general/bin/check_c_topdown.py` が違反を出さないこと。変更した Markdown で `text_style_jp.py --dry-run` の指摘がないこと。
- Windows: app のディレクトリで `make && make test`。内容のある `.warn` ファイルがないこと。
- `app/cplat` の全体のテストは行いません。`cplat` のソースは変更しないためです。

### Windows 側の Claude Code のセッションへの依頼

Windows の実機が必要な単位は、Windows 側の Claude Code のセッション (Remote Control) へ、次の 3 回に分けて依頼します。各依頼には、この文書のパスと対象の単位の節を示し、作業の後に `git status` と変更の差分、テストの結果の要約、内容のある `.warn` ファイルの有無を報告するよう求めます。Git の書き込み操作は依頼しません。検証は app 限定の `make test` を基本にし、`app/cplat` の全体のテスト (約 2 時間) は行いません。

Table: Windows 側への依頼

| 依頼 | 単位 | 前提 (Linux 側で済ませておくこと) | 依頼の内容 | 報告してもらう内容 |
| --- | --- | --- | --- | --- |
| W1 | U1、U3b、U4、U6 | U2、U3a、U5 が Linux で合格していること | testfw の mock の追加、名前付きパイプの `reactor_drain` と破棄、保護の 3 テスト、Windows の確保の失敗のテストと `pos_ipc_win_verify_process_user` の変更を、この順に実装し検証する | 各単位の受入条件の合否、`ipcUnitTest` の両トランスポートの結果、DACL のテストが SDDL の誤りを検出したこと |
| W2 | U7 (使える場合は U8 も) | なし (W1 と並行可。ただし同じ作業ツリーで `make` を同時に実行しない) | 調査の手順と判定を行う。使えると判定した場合は、続けて U8 を実装し検証する。SDK に定義がなく動作だけが条件を満たす場合は、実装せずに報告する | 環境、各回の結果、判定。U8 を行った場合は受入条件の合否 |
| W3 | U9 (U10 の Windows の検証を含む) | W1 と W2 の完了 | 計測の手順で計測し、記録の表を埋める。規則で既定が決まる場合は U10 の変更を行い、Windows で app の `make test` を実行する | 計測の環境と結果、規則による判定。規則で決まらない場合は、その旨と計測の結果 |

## 作業対象 (更新予定の成果物)

Table: 更新予定の成果物

| 区分 | パス |
| --- | --- |
| 製品のソース | `prod/libsrc/process_orchestration/ipc/ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc_win_security.c`、`ipc_endpoint.c` (U10 で既定を変える場合) |
| 製品のヘッダー | `prod/include/process_orchestration/ipc.h`、`prod/include_internal/process_orchestration/ipc_transport.h`、`prod/include_internal/process_orchestration/ipc_win_security.h` |
| テスト | `test/src/libprocess_orchestrationTest/` の `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest` (`ipcTransportTest` は分割して削除)、`ipcUnitTest/ipcUnitTest.cc`、`test/src/integration/orchestrationE2ETest/orchestrationE2ETest.cc` |
| testfw | `framework/testfw/include/mock_windows.h`、`framework/testfw/include/mock_winsock.h` (U8 を行う場合)、`framework/testfw/libsrc/mock_libc/` |
| 文書 | `docs/verification-guide.md`、`docs/functional-spec/ipc.md` と `README.md` (U10 で既定を変える場合) |
| 対策元の残課題一覧 | `docs/prompts/current/261130-process-orchestration-sample-backlog.md`、`docs/prompts/past/261128-process-orchestration-sample-review-fix-backlog.md`、`docs/prompts/past/261127-process-orchestration-sample-backlog.md` (状態と経緯の更新) |

パスは、`framework/` で始まるものを除き、`app/process-orchestration-sample/` からの相対パスです。

## 知見の反映計画

Table: 正本とコード コメントへの反映

| 知見 | 反映先 |
| --- | --- |
| 取り消した入出力の完了通知を受け取るまで、OVERLAPPED を含む領域を解放しない。期限切れでは解放せずに `CPLAT_ERR_TIMEOUT` を返す | `ipc_transport.h` の `reactor_drain` と `reactor_destroy` の Doxygen コメント、`pipe_win_reactor_drain` の実装コメント (`see:` に `CancelIoEx` と `GetQueuedCompletionStatus` の URL) |
| 停止の未完了には、取り消した入出力の完了待ちも含まれる | `ipc.h` の `pos_ipc_server_stop` と `pos_ipc_server_dispose` の Doxygen コメント |
| 確保の失敗を、権限の拒否と区別して返す | `ipc_win_security.h` の `pos_ipc_win_verify_process_user` の `@return` |
| Windows の `AF_UNIX` の接続相手の確認の可否と根拠 | `docs/verification-guide.md` の新しい節。使える場合は `ipc_transport_unix_windows.c` の `verify_peer_user` の実装コメント |
| Windows の既定のトランスポートと、その根拠 (保護の水準と計測の結果) | `docs/verification-guide.md`。既定を変える場合は `docs/functional-spec/ipc.md` と `ipc.h` |
| 名前付きパイプの保護を直接確かめるテストの構成 | `docs/verification-guide.md` の「自動テスト実行」の節のテストの説明 |

作業の経緯や、個々の修正の理由は、正本へ書きません。

## 受入条件

- [作業の単位](#作業の単位) の U1 〜 U12 の受入条件を、すべて満たすこと (U8 は U7 で使えると判定した場合だけ)。
- 28 か所の確保のすべてについて、失敗させるテストがあること。
- 名前付きパイプの停止で、閉じている途中の接続と受け付けの領域が、完了通知を受け取った後に解放されること。期限切れの停止の後に、再度の停止で完了できること。
- テストと `docs/verification-guide.md` に、過去の案件の課題 ID の参照が残っていないこと (`results/` の配下を除く)。
- Windows の既定のトランスポートが、[決定の規則](#決定の規則) で決まり、その根拠が `docs/verification-guide.md` に記録されていること。
- 対策元の 3 つの残課題一覧に、各課題の最終状態と対処が記録されていること。今回の範囲外の課題 (共通サービス空間と `cplat` への統合) が、当該作業の残課題一覧へ転記されていること。

## 対象外

- 共通サービス空間 (`POS_IPC_SCOPE_SYSTEM` のアドレス方式、受信バッファーの合計の上限、アクセス権ポリシーの `GROUP` と `AUTHENTICATED_USERS`)。次の案件で扱います。
- `app/cplat` への汎用 IPC の統合。共通サービス空間の案件の後に扱います。
- `cplat` のソースの変更。
- 新設する単体テストのディレクトリで、対象のソース全体の条件網羅 (C2) を満たすこと。今回は、確保の失敗の経路と、今回変更した分岐を対象にします。残る未到達の条件は、当該作業の残課題一覧に記録します。
