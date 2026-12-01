<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-01 19:10:00 JST
最終更新エージェント: claude code (指揮役の Claude Code から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。実装は、この文書の「作業の単位」ごとに、指揮役の Claude Code がサブエージェントと Windows 側の Claude Code のセッションへ委譲します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 プロセス サンプル残課題対策 最終仕様

## 概要

process-orchestration-sample の汎用 IPC 層と親プロセスのコマンドについて、次の 7 件を対策します。

Table: 対策する項目

| 項目 | 内容 | 対策元の課題 |
| --- | --- | --- |
| 1. 名前付きパイプのリアクターの破棄 | 取り消した入出力の完了通知をすべて受け取ってから、領域を解放します | review-fix BL-007、当該作業の BL-001 |
| 2. 名前付きパイプの保護のテスト | DACL、リモート接続の拒否、サーバーの作成ユーザーの確認を、直接確かめます | review-fix BL-010 |
| 3. メモリ確保の失敗のテスト | 28 か所の確保を 1 か所ずつ失敗させ、結果コードと資源の解放を確かめます | 261130 BL-001 |
| 4. Windows の AF_UNIX の接続相手の確認 | `SIO_AF_UNIX_GETPEERPID` を実機で調べ、使える場合は両側で SID を照合します | review-fix BL-003 |
| 5. Windows の既定のトランスポート | 保護の水準を比べ、同等なら性能の計測の結果で既定を決めます | review-fix BL-009 の前半 |
| 6. 過去の課題 ID の参照の整理 | テストと検証手順書から課題 ID を消し、機能仕様の ID へ置き換えます | 当該作業の BL-002 |
| 7. 既存の空行の規則の指摘の修正 | 製品のソースにすでにある 11 件の指摘を、ほかの項目より先に直します。以後は、空行の規則の検査を「指摘が 0 件」で判定します | 当該作業の BL-006 |

課題の名前の「review-fix」は `docs/prompts/past/261128-process-orchestration-sample-review-fix-backlog.md`、「261130」は `docs/prompts/current/261130-process-orchestration-sample-backlog.md` の課題を指します。

共通サービス空間 (`POS_IPC_SCOPE_SYSTEM`、アクセス権ポリシーの拡張、受信バッファーの合計の上限) と、`app/cplat` への汎用 IPC の統合は、この仕様の対象外です。

この文書の行番号は、2026-12-01 の `main` (ワークスペースのルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`framework/testfw` `5778b41`) のものです。実装の時点で行がずれている場合は、関数名で位置を特定してください。[作業の単位](#作業の単位) の U0 は、6 つのファイルに空行を合計 11 行入れます。U0 の後は、挿入した位置より後ろの行番号が、その数だけ大きくなります。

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

### Doxygen コメントと誘導マーカー

製品のソース (`prod/`) で新設または変更する関数のコメントは、[app 向け Doxygen コメント](../../../../general/docs/doxygen-comment-guideline.md) の「定義側の誘導マーカー」と「静的関数とファイル内シンボル」に従います。

- `static` 関数の Doxygen コメント (`@brief`、`@param`、`@return`) は、前方宣言に置きます。
- 定義の直前には、誘導マーカー `/* Doxygen コメントは、宣言に記載 */` と空行 1 行を置きます。マーカーの直前に、関数の説明のコメントを置きません。
- 定義側に置ける Doxygen コメントは、マーカーと空行の後の、`@details` で始まるコメントだけです。処理の理由と根拠の URL (`see: <URL>`) は、関数の本体の中の通常のコメントに書きます。
- この仕様で新設する `static` 関数は、`unix_linux_reactor_drain`、`unix_win_reactor_drain`、`pipe_win_reactor_drain`、`verify_peer_user` (U8 を行う場合) です。いずれも前方宣言に Doxygen コメントを置き、定義にマーカーを置きます。
- `test/` 配下のソースは、この規則の対象外です。

```c
/**
 *  @brief          取り消した入出力の完了通知を、期限まで受け取ります。
 *  @param[in]      reactor    対象のリアクター。
 *  @param[in]      deadline   単調時計の期限。期限なしの場合は `deadline.infinite` が 1。
 *  @param[out]     detail_out 詳細エラーの格納先。NULL 可。
 *  @return         `CPLAT_OK` または `CPLAT_ERR_*` を返します。
 */
static int pipe_win_reactor_drain(pos_ipc_transport_reactor *reactor, pos_ipc_deadline deadline,
                                  cplat_error *detail_out);

/* (中略) */

/* Doxygen コメントは、宣言に記載 */

static int pipe_win_reactor_drain(pos_ipc_transport_reactor *reactor, pos_ipc_deadline deadline,
                                  cplat_error *detail_out)
{
```

製品のソースを変更した単位では、ワークスペースのルートで次の 4 つを実行します。

```bash
# 1. 誘導マーカーと宣言側のコメントの対応。0 件であること
python3 app/general/bin/check_c_doxygen_marker.py app/process-orchestration-sample

# 2. トップ ダウンの記載順。0 件であること
python3 app/general/bin/check_c_topdown.py app/process-orchestration-sample/prod

# 3. 整形。指摘がないこと
clang-format --dry-run --Werror <変更した prod/ 配下の .c と .h>

# 4. 空行の規則。0 件であること (何も表示されず、終了コードが 0)
python3 app/general/bin/check_c_blank_lines.py app/process-orchestration-sample/prod
```

4 は、[作業の単位](#作業の単位) の U0 で既存の指摘を直した後の状態を前提にします。U0 の後は、どの単位でも 0 件です。指摘が出た場合は、その単位で加えた行か変えた行が原因です。次の手順で直します。

1. 指摘が出たファイルを指定して、`python3 app/general/bin/check_c_blank_lines.py --fix <指摘が出たファイル>` を実行します。
2. 種別が `comment-before-else` と `comment-before-marker` の指摘は、`--fix` では直りません。[コーディング規範](../../../../general/docs/coding-guideline.md) の「処理を区切る空行」と、[app 向け Doxygen コメント](../../../../general/docs/doxygen-comment-guideline.md) の「定義側の誘導マーカー」に従って、コメントの位置を手で直します。
3. 3 と 4 のコマンドをやり直し、どちらも指摘がないことを確かめます。

### 時間の型

待機時間と期限は、次の型と関数で扱います。整数のミリ秒を、関数の引数や構造体のメンバーとして新設しません。

Table: 時間の型と関数

| 用途 | 型と関数 | ヘッダー |
| --- | --- | --- |
| 待機時間 | `cplat_timespan`。無期限は `cplat_timespan_infinity()`、ゼロは `cplat_timespan_zero()`、有限の値は `cplat_timespan_from_milliseconds(ms, &span)` (戻り値が `CPLAT_OK` であることを確かめる) | `<cplat/clock/timespan.h>` |
| 期限 | `pos_ipc_deadline`。`pos_ipc_deadline_from_timeout(timeout, &deadline)` で待機時間から作る | `<process_orchestration/ipc_transport.h>` |
| OS のミリ秒待機 API へ渡す値 | `pos_ipc_deadline_remaining_ms(deadline)`。期限なしは -1、期限切れは 0 | 同上 |

- 公開 API (`pos_ipc_server_stop` など) とトランスポートの `reactor_wait` は `cplat_timespan` を、`client_connect`、`conn_send_all`、`conn_recv_all`、`reactor_drain` は `pos_ipc_deadline` を受け取ります。
- テストでは、既存の `ipcTransportPipeWindowsTest.cc` (28 〜 40 行目) の `span_ms` と `deadline_after_ms` と同じ補助関数を、各テスト ファイルの無名名前空間に置いて使います。
- `mock_cplat` をリンクするテスト (U4 以降の `ipcTransportPipeWindowsTest`) では、`cplat_timespan_from_milliseconds` などの `cplat` の関数も mock になります。gmock のマッチャー (`Truly` など) の判定の中から `cplat` の関数を呼ぶと、gmock が保持中の排他を取り直そうとして止まります。時間幅や期限は `EXPECT_CALL` の前に変数へ作り、マッチャーの中では `cplat` の関数を呼びません。

### テストのディレクトリへ取り込まれる製品のソース

`TEST_SRCS` に指定した製品のソースは、ビルド時にテストのディレクトリへ取り込まれます。Linux で inject ファイルがない場合はシンボリック リンク、Windows の場合と inject ファイルがある場合は複製です ([makeparts](../../../../../framework/makefw/docs/makeparts.md) の「ビルド システムによるソース ファイルの分類」)。

- 変更するのは、`prod/` 配下のソースだけです。テストのディレクトリの中の同名のファイルは編集しません。
- 製品のソースを変えた後に、テストのディレクトリの複製が古いままの場合は、その複製のファイルだけを削除してから `make` をやり直します。`make clean` は使いません。
- テストのディレクトリの `.gitignore` は、ビルドが `TEST_SRCS` に合わせて自動で作ります。手で作らず、生成された `.gitignore` をそのまま残します。

## 名前付きパイプのリアクターの破棄

### 現状の不具合

対象: `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c`

- `pipe_win_reactor_destroy` (835 〜 861 行目) は、受け付けのパイプに `CancelIoEx` を呼んで閉じた直後に、受け付けの OVERLAPPED (`reactor->accept_ov`) を含むリアクターを `free` します。`CancelIoEx` は完了を待たないため、OS が完了の状態を、解放した領域へ書き込む可能性があります。
- `pipe_win_conn_close` (503 〜 525 行目) は、読み込みの完了通知が届いていない接続 (`POS_IPC_PIPE_STATE_READ_PENDING`) の解放を、完了通知を受け取るリアクターへ任せます。サーバーの停止では、I/O スレッドの終了後に `close_all_connections` (`ipc_server.c` の 1119 〜 1144 行目) が接続を閉じるため、完了通知を受け取る者がいなくなり、接続の領域がリークします。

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

`reactor_destroy` の契約を、「`reactor_drain` が `CPLAT_OK` を返した後、または非同期の入出力を 1 つも開始していないリアクターに対して呼ぶ」に改めます。2 つの操作の契約を、スキル `maintain-doxygen-comment` に従って、操作テーブルの直前の Doxygen コメント (83 〜 88 行目) へ追記します。

Table: 各トランスポートの reactor_drain

| トランスポート | 関数 | 内容 |
| --- | --- | --- |
| Linux の AF_UNIX | `unix_linux_reactor_drain` (新設、`ipc_transport_unix_linux.c`) | 非同期の入出力がないため、何もせず `CPLAT_OK` を返します |
| Windows の AF_UNIX | `unix_win_reactor_drain` (新設、`ipc_transport_unix_windows.c`) | `WSAPoll` による待機で、非同期の入出力がないため、何もせず `CPLAT_OK` を返します |
| Windows の名前付きパイプ | `pipe_win_reactor_drain` (新設、`ipc_transport_pipe_windows.c`) | 次の節のとおりです |

各ファイルの操作テーブルに、`reactor_wakeup` と `reactor_destroy` の間へ新しい関数を加えます。関数の前方宣言と Doxygen コメントは、既存の `reactor_destroy` の前方宣言の直前に置きます。関数の定義は、既存の `reactor_wakeup` の定義と `reactor_destroy` の定義の間に置き、定義の直前に誘導マーカーを置きます ([Doxygen コメントと誘導マーカー](#doxygen-コメントと誘導マーカー))。

Table: reactor_drain を加える位置

| ファイル | 操作テーブル | `reactor_destroy` の前方宣言 | `reactor_destroy` の定義 |
| --- | --- | --- | --- |
| `ipc_transport_unix_linux.c` | `g_unix_linux_ops` (251 〜 255 行目) | 192 〜 196 行目 | 875 行目〜 |
| `ipc_transport_unix_windows.c` | `g_unix_win_ops` (329 〜 333 行目) | 208 〜 212 行目 | 998 行目〜 |
| `ipc_transport_pipe_windows.c` | `g_pipe_win_ops` (274 〜 278 行目) | 209 〜 213 行目 | 835 行目〜 |

### 名前付きパイプのリアクターの状態

`struct pos_ipc_transport_reactor` (64 〜 73 行目) に、次のメンバーを加えます。

Table: リアクターに加えるメンバー

| メンバー | 型 | 意味 |
| --- | --- | --- |
| `pending_reads` | `volatile LONG` | IOCP へ完了通知が届く読み込みのうち、まだ完了通知を受け取っていない数 |
| `draining` | `int` | `reactor_drain` を開始したら 1。受け付けを再開しません |

既存の `pad` メンバーは、構造体のパディングの規則 ([コーディング規範](../../../../general/docs/coding-guideline.md) の「構造体のパディングと予約フィールド」) に合わせて調整します。

`pending_reads` は次の時点で増減します。

- `pipe_win_reactor_add_conn` (642 〜 684 行目): `POS_IPC_PIPE_STATE_READ_PENDING` を立てる 666 行目の直後に `InterlockedIncrement` します。`ReadFile` が `ERROR_IO_PENDING` 以外で同期的に失敗した場合 (671 〜 678 行目) は、`InterlockedDecrement` で戻します。`ReadFile` が同期的に成功した場合も、完了通知は IOCP に届くため、戻しません。
- `pipe_win_reactor_wait` (703 〜 821 行目) と `pipe_win_reactor_drain`: 接続の読み込みの完了通知 (`ov != &reactor->accept_ov`) を受け取ったら、`InterlockedDecrement` します。

> [!NOTE]
> パイプのハンドルには `FILE_SKIP_COMPLETION_PORT_ON_SUCCESS` を設定していないため、同期的に成功した重ね合わせの入出力にも、完了通知が IOCP に届きます。
> see: <https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-setfilecompletionnotificationmodes>

### pipe_win_reactor_drain の手順

1. `draining` を 1 にします。
2. 受け付けが未完了 (`accept_pending != 0`) で、まだ取り消していなければ、`CancelIoEx(reactor->accept_pipe, &reactor->accept_ov)` を呼びます。この時点では、受け付けのパイプのハンドルを閉じません。完了通知を受け取った後に閉じます。
3. `accept_pending == 0` かつ `pending_reads == 0` になるまで、次を繰り返します。
    1. 期限の残りを `pos_ipc_deadline_remaining_ms(deadline)` でミリ秒にし、`GetQueuedCompletionStatus` で待ちます。戻り値が負 (期限なし) の場合は `INFINITE` を、それ以外はその値を `DWORD` にして渡します。期限切れ (0) の場合も、待たずに 1 回だけ `GetQueuedCompletionStatus` を呼びます。
    2. 戻り値が偽で `ov == NULL` の場合: `GetLastError()` が `WAIT_TIMEOUT` なら `CPLAT_ERR_TIMEOUT` を返します。それ以外は `map_win32_result` の結果を返します。
    3. 起床の通知 (`key == POS_IPC_IOCP_KEY_WAKEUP`、または `ov == NULL`) は読み捨てます。
    4. `ov == &reactor->accept_ov` の場合: `accept_pending` を 0 にし、受け付けのパイプのハンドルを `CloseHandle` で閉じて `INVALID_HANDLE_VALUE` にします。受け付けが接続を確立していた場合も、受け付けを再開しません。
    5. それ以外 (接続の読み込み) の場合: `CONTAINING_RECORD` で接続を求め、`POS_IPC_PIPE_STATE_READ_PENDING` を落とし、`pending_reads` を減らします。`POS_IPC_PIPE_STATE_CLOSING` が立っていれば、接続を `free` します。立っていない場合は、契約違反 (閉じていない接続が残っている) です。`read_armed` を 0 にして読み捨てます。
4. `CPLAT_OK` を返します。

`pipe_win_reactor_wait` の受け付けの完了の処理 (746 〜 776 行目) は、`draining` が 1 の場合に `start_async_accept` を呼びません。

`GetQueuedCompletionStatus` の戻り値と `lpOverlapped` の組み合わせの意味は、Microsoft Learn の記載に従います。

see: <https://learn.microsoft.com/en-us/windows/win32/api/ioapiset/nf-ioapiset-getqueuedcompletionstatus>

`start_async_accept` が `ERROR_PIPE_CONNECTED` で `PostQueuedCompletionStatus` した通知 (942 行目) も、`ov == &reactor->accept_ov` として手順 3.4 で受け取ります。

### pipe_win_reactor_destroy の変更

- 受け付けの `CancelIoEx` と `CloseHandle` (842 〜 847 行目) を削除します。受け付けの取り消しは `reactor_drain` が行います。
- `accept_pending != 0` または `pending_reads != 0` の場合は、IOCP とロックを含め、何も解放せずに戻ります (契約違反の呼び出しでも、OS が書き込みうる領域を解放しないため)。
- 上記以外は、受け付けのパイプが残っていれば閉じ、IOCP とロックを閉じ、リアクターを解放します。

`pipe_win_reactor_create` (591 〜 638 行目) の失敗の経路 (631 行目) は、非同期の受け付けを開始していないため、`pipe_win_reactor_destroy` をそのまま呼べます。

### サーバーの停止の手順

対象: `prod/libsrc/process_orchestration/ipc/ipc_server.c`

`pos_ipc_server_stop` (494 〜 568 行目) を、次の順にします。

1. 引数と期限を検証します (現状どおり)。
2. `started == 0` なら `CPLAT_OK` を返します (現状どおり)。
3. `stopping` を 1 にし、ワーカーと I/O スレッドを起こします (現状どおり)。
4. I/O スレッドとワーカー スレッドの終了を期限まで待ちます。期限切れなら `CPLAT_ERR_TIMEOUT` を返します (現状どおり)。
5. `close_all_connections` で、残った接続を閉じます。`close_all_connections` からは、`server->started = 0;` (1142 行目) を削除します。
6. リアクターが残っていれば、`server->ops->reactor_drain(server->reactor, deadline, detail_out)` を呼びます。`CPLAT_OK` 以外なら、その値を返します。リアクター、リスナー、作業用バッファーは解放せず、`started` は 1 のままです。
7. `reactor_destroy`、`listener_close`、`free_worker_buffers` を呼びます (現状どおり)。
8. ロックを取って `started` を 0 にし、`CPLAT_OK` を返します。

再度の停止では、手順 4 のスレッドのハンドルが `NULL` のため待たずに進み、手順 5 は空きスロットだけのため何もせず、手順 6 で続きの完了通知を受け取ります。

`pos_ipc_server_dispose` (572 〜 600 行目) は、`started != 0` の場合に呼ぶ `pos_ipc_server_stop` の戻り値を確かめます。`CPLAT_OK` 以外なら、サーバーの領域を含め何も解放せずに戻ります。スレッドまたは OS が参照しうる領域を、解放しないためです。

`pos_ipc_server_start` の失敗の経路 (477 行目と 485 行目) は、現状どおり期限なしの停止を呼びます。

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
| 277 | `pos_ipc_server_create` | サーバー (1 回目の `calloc`) | `CPLAT_ERR_OUT_OF_MEMORY`、`*server_out == NULL` |
| 351 | `pos_ipc_server_create` | `slots` (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`、`*server_out == NULL`。成功した他の 3 つの `calloc` とサーバーが `free` されること |
| 352 | `pos_ipc_server_create` | `work_queue` (3 回目) | 同上 |
| 354 | `pos_ipc_server_create` | `worker_threads` (4 回目) | 同上 |
| 356 | `pos_ipc_server_create` | `worker_ctxs` (5 回目) | 同上 |
| 444 | `pos_ipc_server_start` | ワーカーの応答バッファー (`malloc`) | `worker_count = 2` で、2 回目を失敗させます。`CPLAT_ERR_OUT_OF_MEMORY`、1 回目のバッファーが `free` されること。リスナーを開かないこと (同じエンドポイントで別のサーバーが起動できること)。次の `pos_ipc_server_start` が成功すること |
| 882 | `finish_header` | 要求のペイロード (`malloc`) | `max_connections = 1` のサーバーへ、ペイロードが 1 バイト以上の要求を送ります。クライアントの呼び出しが `CPLAT_ERR_OUT_OF_MEMORY` (IPC 層の判定) を返すこと。次の要求が成功すること (スロットが解放されていること) |

Table: ipc_client.c と orchestrator_client.c の確保

| ファイル | 行 | 関数 | 期待する結果 |
| --- | --- | --- | --- |
| `ipc/ipc_client.c` | 166 | `pos_ipc_client_open` | `CPLAT_ERR_OUT_OF_MEMORY`、`*client_out == NULL`。サーバーへの接続が起きないこと (テストのサーバーのハンドラーが呼ばれないこと) |
| `orchestrator/orchestrator_client.c` | 219 | `pos_orch_child_echo_with_client` | スタックのバッファーを超える長さのメッセージで呼びます。`CPLAT_ERR_OUT_OF_MEMORY`。要求を送らないこと (テストのサーバーのハンドラーが呼ばれないこと)。同じクライアントで、次の呼び出しが成功すること |

Table: ipc_transport_unix_linux.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 335 | `unix_linux_client_connect` | 接続 | `CPLAT_ERR_OUT_OF_MEMORY`、`*conn_out == NULL`。サーバー側で受け付けた接続が切断を観測すること |
| 584 | `unix_linux_listener_open` | リスナー | `CPLAT_ERR_OUT_OF_MEMORY`。同じ名前で次の `listener_open` が成功すること (ソケットが閉じられていること) |
| 625 | `unix_linux_reactor_create` | リアクター (1 回目) | `CPLAT_ERR_OUT_OF_MEMORY`、`*reactor_out == NULL` |
| 649 | `unix_linux_reactor_create` | `entries` (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`。成功した `calloc` がすべて `free` されること |
| 650 | `unix_linux_reactor_create` | `poll_fds` (3 回目) | 同上 |
| 651 | `unix_linux_reactor_create` | `poll_map` (4 回目) | 同上 |
| 961 | `accept_peer` | 受け付けた接続 | `reactor_wait` が `ACCEPT` のイベントを返さないこと。クライアントが切断を観測すること。次の接続は受け付けること |

Table: ipc_transport_unix_windows.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 418 | `unix_win_client_connect` | 接続 | `CPLAT_ERR_OUT_OF_MEMORY`、`*conn_out == NULL`。サーバー側で受け付けた接続が切断を観測すること |
| 676 | `unix_win_listener_open` | リスナー | `CPLAT_ERR_OUT_OF_MEMORY`。同じ宛先で次の `listener_open` が成功すること (ソケット、ソケット ファイル、名前付きミューテックスが解放されていること) |
| 742 | `unix_win_reactor_create` | リアクター (1 回目) | `CPLAT_ERR_OUT_OF_MEMORY`、`*reactor_out == NULL` |
| 767 | `unix_win_reactor_create` | `entries` (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`。成功した `calloc` がすべて `free` されること |
| 768 | `unix_win_reactor_create` | `poll_fds` (3 回目) | 同上 |
| 769 | `unix_win_reactor_create` | `poll_map` (4 回目) | 同上 |
| 918 | `unix_win_reactor_wait` | 受け付けた接続 | `reactor_wait` が `ACCEPT` のイベントを返さないこと。クライアントが切断を観測すること。次の `reactor_wait` で、次の接続を受け付けること |

Table: ipc_transport_pipe_windows.c の確保

| 行 | 関数 | 確保 | 期待する結果 |
| --- | --- | --- | --- |
| 347 | `pipe_win_client_connect` | 接続 | `CPLAT_ERR_OUT_OF_MEMORY`、`*conn_out == NULL` |
| 550 | `pipe_win_listener_open` | リスナー | `CPLAT_ERR_OUT_OF_MEMORY`。同じ名前で次の `listener_open` が成功すること (最初のインスタンスが閉じられていること) |
| 601 | `pipe_win_reactor_create` | リアクター | `CPLAT_ERR_OUT_OF_MEMORY`、`*reactor_out == NULL` |
| 754 | `pipe_win_reactor_wait` | 受け付けた接続 | `reactor_wait` が `ACCEPT` のイベントを返さないこと。クライアントが切断を観測すること。次の接続を受け付けること |

Table: ipc_win_security.c の確保

| 行 | 関数 | 経路 | 期待する結果 |
| --- | --- | --- | --- |
| 205 | `read_token_user` | `pos_ipc_win_get_current_user_sid_string` から | `CPLAT_ERR_OUT_OF_MEMORY` |
| 205 | `read_token_user` | `pos_ipc_win_make_owner_security` から (上の経路を通る) | `CPLAT_ERR_OUT_OF_MEMORY`、`*descriptor_out == NULL` |
| 205 | `read_token_user` | `pos_ipc_win_verify_process_user` の自身のトークン (1 回目) | `CPLAT_ERR_OUT_OF_MEMORY` |
| 205 | `read_token_user` | `pos_ipc_win_verify_process_user` の相手のトークン (2 回目) | `CPLAT_ERR_OUT_OF_MEMORY`。1 回目のバッファーが `free` されること |

### pos_ipc_win_verify_process_user の変更

対象: `prod/libsrc/process_orchestration/ipc/ipc_win_security.c` の `pos_ipc_win_verify_process_user` (143 〜 187 行目)、`prod/include_internal/process_orchestration/ipc_win_security.h` の宣言 (61 〜 67 行目)

- `read_token_user` が `CPLAT_ERR_OUT_OF_MEMORY` を返した場合は、`CPLAT_ERR_OUT_OF_MEMORY` を返します。現状は、167 〜 173 行目の条件式が失敗をまとめて `CPLAT_ERR_PERMISSION_DENIED` にしています。条件式を分け、`read_token_user` の結果を順に判定します。
- それ以外の失敗 (プロセスやトークンを開けない、トークンの読み取りが失敗した、SID が異なる) は、現状どおり `CPLAT_ERR_PERMISSION_DENIED` を返します。
- ヘッダーの `@return` を「同じなら `CPLAT_OK`、メモリ確保に失敗した場合は `CPLAT_ERR_OUT_OF_MEMORY`、異なる場合や確認できない場合は `CPLAT_ERR_PERMISSION_DENIED` を返します。」に改めます。

呼び出し元の `pipe_win_client_connect` (340 〜 345 行目) は、戻り値をそのまま返すため変更しません。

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

- ファイル内の補助関数 `static int verify_peer_user(SOCKET sock, cplat_error *detail_out);` を新設します。前方宣言と Doxygen コメントは `set_nonblocking` の前方宣言 (230 行目) の直後に、定義は `set_nonblocking` の定義 (1053 〜 1062 行目) の直後に置きます。`WSAIoctl` で `SIO_AF_UNIX_GETPEERPID` を呼び、失敗した場合は `cplat_error_capture_windows_error(detail_out, (unsigned long)WSAGetLastError())` で記録して `CPLAT_ERR_PERMISSION_DENIED` を返します。成功した場合は `pos_ipc_win_verify_process_user((DWORD)peer_pid, detail_out)` の結果を返します。戻りの長さ (`bytes`) は使いません。
- `unix_win_client_connect` (344 〜 429 行目): 接続の完了の後 (`connect` の即時成功と、`SO_ERROR` の確認の後の両方)、接続の領域の確保 (418 行目) の前に `verify_peer_user` を呼びます。失敗した場合は `closesocket` して、その結果コードを返します。
- `unix_win_reactor_wait` の受け付けの繰り返し (898 〜 932 行目): `set_nonblocking` の後、接続の領域の確保 (918 行目) の前に `verify_peer_user(client_sock, NULL)` を呼びます。失敗した場合は `closesocket` して、次の受け付けへ進みます (`continue`)。Linux の `accept_peer` と同じ扱いです。
- `<process_orchestration/ipc_win_security.h>` は取り込み済み (31 行目) のため、`#include` は加えません。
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

`docs/verification-guide.md` の「Windows でのトランスポート性能比較ベンチマーク」の「計測コマンド例」の 3 つの条件 (各 2 つのトランスポート、計 6 コマンド) を、次の手順で実行します。

1. ほかの `make` が動いていないことを確かめ、この app の `prod` だけを Release 構成でビルドし直します。構成を切り替えると古い構成のオブジェクトが混ざるため、この app の `prod` に限って `clean` します ([ビルド構成](../../../../../framework/makefw/docs/build-configurations.md) の「運用上の注意」)。

    ```powershell
    make -C app/process-orchestration-sample/prod CONFIG=Release clean
    make -C app/process-orchestration-sample/prod CONFIG=Release
    ```

2. ほかの負荷のない状態で、6 つのコマンドをそれぞれ 3 回実行します。各コマンドは、`oneshot` と `persistent` の 2 行を出力します。モードごとに、3 回のうちスループットが中央値の回の行 (avg、p50、p95、p99、スループット) を採用します。
3. 「計測結果の記録テンプレート」の表へ、採用した値を記入します。表には、並列 4 接続の条件の行がないため、256 [byte] の単一接続の 4 行の直後に、次の 4 行を加えてから記入します。

    ```markdown
    | `af_unix` | `oneshot` | 256 | 4 | 4000 | - | - | - | - | - |
    | `af_unix` | `persistent` | 256 | 4 | 4000 | - | - | - | - | - |
    | `named_pipe` | `oneshot` | 256 | 4 | 4000 | - | - | - | - | - |
    | `named_pipe` | `persistent` | 256 | 4 | 4000 | - | - | - | - | - |
    ```

4. 節の見出し「計測結果の記録テンプレート」を「計測結果」に、表のキャプションを「Table: Windows トランスポート性能比較結果」に改めます。表の前に、計測の環境 (Windows のビルド番号、CPU、メモリ、ビルド構成 `Release`、計測日) を箇条書きで記録します。
5. 計測の後、この app の `prod` を既定の構成へ戻します。

    ```powershell
    make -C app/process-orchestration-sample/prod CONFIG=Release clean
    make -C app/process-orchestration-sample
    ```

計測は U8 の後 (使えない場合は U7 の後) に行います。U8 で接続ごとの確認を加えると、`AF_UNIX` の単発接続の性能が変わるためです。

### 既定を名前付きパイプにする場合の変更

Table: 既定を名前付きパイプにする場合の変更箇所

| ファイル | 箇所 | 変更 |
| --- | --- | --- |
| `prod/libsrc/process_orchestration/ipc/ipc_endpoint.c` | `pos_ipc_endpoint_resolve` の `switch` (119 〜 134 行目) | Windows では `POS_IPC_BACKEND_DEFAULT` を `POS_IPC_BACKEND_NAMED_PIPE` へ解決します。Linux は `POS_IPC_BACKEND_AF_UNIX` のままです |
| 同上 | `pos_ipc_transport_get_ops` の `switch` (215 〜 237 行目) | `POS_IPC_BACKEND_DEFAULT` を受け取った場合も、上と同じ対応にします |
| `prod/include/process_orchestration/ipc.h` | `POS_IPC_BACKEND_DEFAULT` のコメント (89 行目) | 「各 OS の既定 (Linux は AF_UNIX、Windows は名前付きパイプ)。」 |
| `docs/functional-spec/ipc.md` | `POS-IPC-COMP-002` の要件文 (39 行目) | 「Linux では Unix ドメイン ソケットを提供し、Windows では名前付きパイプを既定としつつ Unix ドメイン ソケットも選択できるトランスポート構成を提供します。」。各 OS のトランスポート構成という論理要件は変わらないため、要件 ID と UUID を維持します。同文書の「選択の指針」の 111 行目は、「Windows 環境では既定の名前付きパイプを優先し、Unix ドメイン ソケットとの互換検証を行う場合に限り Unix ドメイン ソケットを明示選択します。」に改めます |
| `README.md` | 18 行目の「Windows は `AF_UNIX` 既定 + 名前付きパイプ」 | 「Windows は名前付きパイプ既定 + `AF_UNIX`」に改めます |
| `docs/verification-guide.md` | 「計測結果」の表の直後の文 (90 行目) | [過去の課題 ID の参照の整理](#過去の課題-id-の参照の整理) の文に続けて、決めた既定と判定の理由を 1 〜 2 文で記録します |
| `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc` | `ScopeAndAddressLimit` (693 行目〜) など、`POS_IPC_BACKEND_DEFAULT` を使うテスト | `ipcUnitTest.cc` に `#include <process_orchestration/ipc_transport.h>` を加え、`ipcUnitTest` スイートに `DefaultBackendResolvesPerPlatform` を加えます。`POS_IPC_SCOPE_CUSTOM` と `POS_IPC_BACKEND_DEFAULT` のエンドポイントを `pos_ipc_endpoint_resolve` で解決し、`resolved.backend` が Windows では `POS_IPC_BACKEND_NAMED_PIPE`、Linux では `POS_IPC_BACKEND_AF_UNIX` であることを確かめます。`pos_ipc_transport_get_ops(POS_IPC_BACKEND_DEFAULT, ...)` が返す操作テーブルが、Windows では `pos_ipc_transport_pipe_windows_ops()`、Linux では `pos_ipc_transport_unix_linux_ops()` と同じアドレスであることも確かめます。要件コメントは `POS-IPC-COMP-002` です |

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
| U0 | 既存の空行の規則の指摘 11 件の修正 | `ipc_deadline.c`、`ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`orchestrator-parent/main.c` | 小 | Linux (Windows のビルドは U1 と U3b で確認) | なし |
| U1 | testfw の mock の追加 (`GetNamedPipeServerProcessId`、`GetQueuedCompletionStatus`) | `framework/testfw/include/mock_windows.h`、`framework/testfw/libsrc/mock_libc/` | 小 | Windows (作成は Linux でも可) | なし |
| U2 | `ipcTransportTest` の分割 | `test/src/libprocess_orchestrationTest/` | 小 | Linux (Windows の 2 つは U3b で確認) | U0 |
| U3a | `reactor_drain` の操作の追加とサーバーの停止の手順 | `ipc_transport.h`、`ipc_server.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc.h`、`ipcServerTest` (新設) | 中 | Linux | U0、U2 |
| U3b | 名前付きパイプの `reactor_drain` と破棄 | `ipc_transport_pipe_windows.c`、`ipcTransportPipeWindowsTest` | 中 | Windows | U1、U3a |
| U4 | 名前付きパイプの保護の 3 テスト | `ipcTransportPipeWindowsTest` | 小 | Windows | U1、U3b |
| U5 | 確保の失敗のテスト (Linux で実行できる 16 か所) | `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest` | 中 | Linux (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest` は U6 で Windows でも実行) | U3a |
| U6 | 確保の失敗のテスト (Windows の 12 か所) と `pos_ipc_win_verify_process_user` の変更 | `ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`、`ipc_win_security.c`、`ipc_win_security.h` | 中 | Windows | U2、U4、U5 |
| U7 | `SIO_AF_UNIX_GETPEERPID` の調査 | セッションの一時ディレクトリ (リポジトリは変更しない) | 小 | Windows | なし |
| U8 | `AF_UNIX` の接続相手の確認の実装 (U7 で使える場合だけ) | `ipc_transport_unix_windows.c`、testfw の `WSAIoctl` の mock、`ipcTransportUnixWindowsTest` | 中 | Windows | U6、U7 |
| U9 | 性能の計測 | `docs/verification-guide.md` | 小 | Windows | U3b、U8 (使えない場合は U7) |
| U10 | 既定のトランスポートの確定と反映 | `ipc_endpoint.c`、`ipc.h`、`docs/functional-spec/ipc.md`、`README.md`、`docs/verification-guide.md`、`ipcUnitTest.cc` | 小 | Linux と Windows | U9 |
| U11 | 過去の課題 ID の参照の整理 | テスト 3 本、`docs/verification-guide.md` | 小 | Linux | U2 |
| U12 | 全体の確認 | app の全体 | 小 | Linux と Windows | すべて |

```mermaid
flowchart LR
    U0 --> U2
    U0 --> U3a
    U1 --> U3b
    U2 --> U3a --> U3b --> U4 --> U6
    U3a --> U5 --> U6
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

U0 は、ほかのどの単位よりも先に、単独で行います。製品のソースを変える単位 (U3a、U3b、U6、U8、U10) は、U0 の後の、空行の規則の指摘が 0 件の状態から始めます。並行して進められるのは、Linux の U5 と U11、Windows の U7 です。U6 は、U5 で作るテストを Windows でも実行するため、U5 の後に行います。同じ app の `make` は同時に 1 本だけ実行します。サブエージェントへ委譲する場合は、担当の範囲 (ディレクトリ) を限定し、`make clean` を禁止します。

### 各単位の手順と受入条件

各単位の「対象ファイル」のパスは、`framework/` で始まるものを除き、`app/process-orchestration-sample/` からの相対パスです。「検証のコマンド」は、ワークスペースのルートで実行します。`<共通の確認>` は、[Doxygen コメントと誘導マーカー](#doxygen-コメントと誘導マーカー) の 4 つのコマンドを指します。ビルドの後は、内容のある `.warn` ファイルがないことを確かめます。

```bash
# 内容のある .warn ファイルの確認 (Linux)。何も表示されないこと
find app/process-orchestration-sample framework/testfw -type f -name '*.warn' -size +0 -print
```

#### U0 既存の空行の規則の指摘の修正

- 依存: なし。ほかのどの単位よりも先に行います。
- 対象ファイル: `prod/libsrc/process_orchestration/ipc/ipc_deadline.c`、`prod/libsrc/process_orchestration/ipc/ipc_server.c`、`prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c`、`prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c`、`prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c`、`prod/src/cmd/orchestrator-parent/main.c`。この 6 つのほかのファイルは変更しません。
- 変更の内容: 次の表の 11 か所に、空行を 1 行ずつ入れます。入れる位置は、表の「指摘の行」の直前です。空行のほかの変更 (字下げ、コメント、文の順序) は行いません。手で編集せず、検査のスクリプトの `--fix` で入れます。

Table: 空行を入れる 11 か所

| 番号 | ファイル | 指摘の行 | 種別 | 関数 | 指摘の行の内容 (この行の直前に空行を入れる) |
| --- | --- | --- | --- | --- | --- |
| 1 | `ipc/ipc_deadline.c` | 62 | `final-return` | `pos_ipc_deadline_from_timeout` | `return CPLAT_OK;` |
| 2 | `ipc/ipc_deadline.c` | 102 | `final-return` | `pos_ipc_deadline_remaining` | `return CPLAT_OK;` |
| 3 | `ipc/ipc_server.c` | 913 | `before-block` | `send_ipc_result` | `if (pos_ipc_deadline_from_timeout(cplat_timespan_zero(), &deadline) == CPLAT_OK)` |
| 4 | `ipc/ipc_server.c` | 1108 | `after-block` | `join_thread_until` | `rc = cplat_thread_join(*thread, timeout);` |
| 5 | `ipc/ipc_server.c` | 1185 | `final-return` | `monotonic_now` | `return now;` |
| 6 | `ipc/ipc_transport_pipe_windows.c` | 720 | `after-block` | `pipe_win_reactor_wait` | `{` (`const int timeout_ms` を宣言するブロックの開き波括弧) |
| 7 | `ipc/ipc_transport_unix_linux.c` | 728 | `after-block` | `unix_linux_reactor_wait` | `timeout_ms = pos_ipc_timespan_to_wait_ms(timeout);` |
| 8 | `ipc/ipc_transport_unix_windows.c` | 848 | `after-block` | `unix_win_reactor_wait` | `timeout_ms = pos_ipc_timespan_to_wait_ms(timeout);` |
| 9 | `src/cmd/orchestrator-parent/main.c` | 268 | `after-block` | `main` | `rc = cplat_timespan_add(&k_parent_child_start_timeout, &state.child_stop_timeout, &retry_window);` |
| 10 | `src/cmd/orchestrator-parent/main.c` | 275 | `after-block` | `main` | `state.stop_attempt_count = (int)(retry_window_ns / retry_interval_ns) + 1;` |
| 11 | `src/cmd/orchestrator-parent/main.c` | 928 | `before-block` | `wait_for_child_ping` | `if ((pos_ipc_deadline_remaining(deadline, &remaining) != CPLAT_OK) \|\| cplat_timespan_is_zero(remaining))` |

表の「ファイル」は、`ipc/` で始まるものが `prod/libsrc/process_orchestration/ipc/`、`src/` で始まるものが `prod/src/` の配下です。「指摘の行」は、修正の前の行番号です (ワークスペースのルート `d9201f97`)。同じファイルに複数の指摘がある場合、`--fix` の後は、2 か所目より後ろの行が、前に入れた空行の数だけ後ろへずれます。

```c
/* 修正の前 (番号 1) */
    *deadline_out = deadline;
    return CPLAT_OK;
}

/* 修正の後 */
    *deadline_out = deadline;

    return CPLAT_OK;
}
```

- 手順 (Linux。コマンドは、ワークスペースのルートで実行します):
    1. 製品のソースに、未コミットの変更がないことを確かめます。次のコマンドが何かを表示した場合は、作業を止めて報告します。

        ```bash
        git status --short app/process-orchestration-sample/prod
        ```

    2. 修正の前の指摘を確かめます。出力が 11 行で、ファイル、行番号、種別が上の表と一致することを確かめます。件数、ファイル、種別のどれかが表と違う場合は、`--fix` を実行せずに作業を止め、出力を添えて報告します。行番号だけが違い、関数と行の内容が表と一致する場合は、そのまま進めます。

        ```bash
        python3 app/general/bin/check_c_blank_lines.py app/process-orchestration-sample/prod
        ```

    3. 空行を入れます。6 つのファイルについて「N 件の空行を挿入しました」と表示され、N の合計が 11 であることを確かめます。

        ```bash
        python3 app/general/bin/check_c_blank_lines.py --fix app/process-orchestration-sample/prod
        ```

    4. 下の「検証のコマンド」を、上から順に実行します。
    5. `TEST_SRCS` で取り込まれるソースは、Linux ではシンボリック リンクです (`test/src/libprocess_orchestrationTest/ipcTransportTest/` の 2 本)。テストのディレクトリの中のファイルの削除や編集は行いません。
- 受入条件:
    - `check_c_blank_lines.py app/process-orchestration-sample/prod` が何も表示せず、終了コードが 0 であること。
    - `git diff --numstat` の結果が、下の 6 行と一致すること (追加が合計 11 行、削除が 0 行)。
    - `git diff` の追加の行が、すべて空行であること。
    - 6 つのファイルに、`clang-format --dry-run --Werror` の指摘がないこと。
    - `check_c_doxygen_marker.py` と `check_c_topdown.py` の指摘が 0 件であること。
    - Linux で app のビルドとテスト (`make`、`make test`) が成功し、内容のある `.warn` ファイルがないこと。
    - Windows でしかコンパイルされない 2 つのファイル (`ipc_transport_pipe_windows.c`、`ipc_transport_unix_windows.c`) は、この単位では上の 5 つの条件で確かめます。Windows でのビルドとテストは、U1 と U3b の `make -C app/process-orchestration-sample` と、U12 で確かめます。
- 検証のコマンド (Linux):

    ```bash
    # 1. 空行の規則。何も表示されず、exit=0 と表示されること
    python3 app/general/bin/check_c_blank_lines.py app/process-orchestration-sample/prod; echo "exit=$?"

    # 2. 変更の行数。下の 6 行と一致すること
    git diff --numstat -- app/process-orchestration-sample/prod

    # 3. 追加と削除の行のうち、空行の追加でないもの。何も表示されないこと
    git diff -- app/process-orchestration-sample/prod | grep '^[+-]' | grep -v -e '^+++ ' -e '^--- ' -e '^+$' || true

    # 4. 整形。指摘がないこと
    clang-format --dry-run --Werror \
        app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_deadline.c \
        app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_server.c \
        app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c \
        app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c \
        app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c \
        app/process-orchestration-sample/prod/src/cmd/orchestrator-parent/main.c

    # 5. 誘導マーカーとトップ ダウンの記載順。どちらも 0 件であること
    python3 app/general/bin/check_c_doxygen_marker.py app/process-orchestration-sample
    python3 app/general/bin/check_c_topdown.py app/process-orchestration-sample/prod

    # 6. ビルドとテスト。成功すること
    make -C app/process-orchestration-sample
    make -C app/process-orchestration-sample test

    # 7. 内容のある .warn ファイル。何も表示されないこと
    find app/process-orchestration-sample -type f -name '*.warn' -size +0 -print
    ```

    2 の期待する出力は、次のとおりです (列は、追加の行数、削除の行数、パス)。

    ```text
    2	0	app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_deadline.c
    3	0	app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_server.c
    1	0	app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c
    1	0	app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c
    1	0	app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c
    3	0	app/process-orchestration-sample/prod/src/cmd/orchestrator-parent/main.c
    ```

- 検証が失敗した場合: 1 〜 7 のどれかが期待と違う場合は、ソースをそれ以上変えずに作業を止め、コマンドの出力を添えて報告します。変更の取り消し (`git checkout`、`git restore`、`git stash`) は行いません。

> [!NOTE]
> 11 か所は、時刻の型の移行で入った行です。振る舞いは変わりません。先に 0 件にしておくと、以後の単位で、新しい指摘を件数の比較なしに見分けられます。

#### U1 testfw の mock の追加

- 依存: なし。
- 対象ファイル: `framework/testfw/include/mock_windows.h`、`framework/testfw/libsrc/mock_libc/mock_windows.cc`、`framework/testfw/libsrc/mock_libc/mock_GetNamedPipeServerProcessId.cc` (新設)、`framework/testfw/libsrc/mock_libc/mock_GetQueuedCompletionStatus.cc` (新設)。
- 手順:
    1. スキル `create-testfw-mock` を読み込みます。
    2. 既存の `GetNamedPipeClientProcessId` の mock を手本にします。`mock_windows.h` の 4 か所 (105 行目の `mock_` 関数の宣言、264 〜 265 行目の置換マクロ、387 行目の `delegate_real_` 関数の宣言、499 行目の `MOCK_METHOD`)、`mock_windows.cc` の 91 〜 92 行目の `ON_CALL`、`mock_GetNamedPipeClientProcessId.cc` の実装と、同じ形で 2 つの関数を加えます。
    3. シグネチャは次のとおりです。置換マクロは、既存の規則どおり `__FILE__`、`__LINE__`、`__func__` を先頭に渡します。

        ```cpp
        BOOL mock_GetNamedPipeServerProcessId(const char *, const int, const char *, HANDLE, PULONG);
        BOOL mock_GetQueuedCompletionStatus(const char *, const int, const char *, HANDLE, LPDWORD, PULONG_PTR,
                                            LPOVERLAPPED *, DWORD);
        ```

    4. 既定の動作は、実体への委譲 (`delegate_real_` 関数) です。
- 影響の範囲: 2 つの関数を呼ぶ製品のソースは、ワークスペースの中で `ipc/ipc_transport_pipe_windows.c` だけです。このソースを `TEST_SRCS` に指定するテストは `mock_libc` をリンクしているため、ほかの app のテストへの `LIBS` の追加は要りません。
- 受入条件: Windows で `framework/testfw` のビルドが成功し、内容のある `.warn` ファイルがないこと。U3b と U4 のテストから `EXPECT_CALL` で使えること。
- 検証のコマンド (Windows): `make -C framework/testfw`。続けて `make -C app/process-orchestration-sample` (mock のヘッダーを変えた後は、提供元の testfw をビルドしてから、利用側の app をビルドします)。

#### U2 ipcTransportTest の分割

- 依存: U0。
- 対象ファイル: `test/src/libprocess_orchestrationTest/ipcTransportTest/` (削除)、`test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest/` (新設)、`test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/` (新設)、`docs/verification-guide.md`。
- 手順:
    1. `ipcTransportUnixLinuxTest/` を作り、`ipcTransportTest/makefile` を複製し、`ipcTransportTest/ipcTransportLinuxTest.cc` を `ipcTransportUnixLinuxTest.cc` の名前で移します。フィクスチャのクラス名とスイート名 `IpcTransportLinuxTest` を、すべて `ipcTransportUnixLinuxTest` に置き換えます。
    2. `ipcTransportPipeWindowsTest/` を作り、`ipcTransportTest/makefile` を複製し、`ipcTransportTest/ipcTransportPipeWindowsTest.cc` を同じ名前で移します。フィクスチャのクラス名とスイート名 `IpcTransportPipeWindowsTest` を、すべて `ipcTransportPipeWindowsTest` に置き換えます。
    3. 各ディレクトリに `makepart.mk` を置きます。内容は次のとおりです (`<ソース>` は `ipc_transport_unix_linux.c` または `ipc_transport_pipe_windows.c`)。

        ```makefile
        # テスト対象のソース ファイル
        TEST_SRCS := \
        	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/<ソース>

        # OS API の失敗と遅延を注入するため、testfw の mock をリンクする
        LIBS += mock_libc
        ```

    4. 古い `ipcTransportTest/` を、ビルドの生成物 (`bin/`、`obj/`、`results/`、`test.stamp`、シンボリック リンク、`.gitignore`) を含めて `rm -r` で削除します。`git rm` と `git mv` は使いません。
    5. `docs/verification-guide.md` の 44 行目の `ipcTransportTest` の箇条を、「`ipcTransportUnixLinuxTest` (Linux) と `ipcTransportPipeWindowsTest` (Windows) は、」で始まる文に改めます。残りの文は変えません。
- 受入条件: Linux で `ipcTransportUnixLinuxTest` の 8 つのテストがすべて合格すること。`ipcTransportPipeWindowsTest` が Linux でビルドでき、テストが 0 件であること。`text_style_jp.py --dry-run` が `docs/verification-guide.md` に指摘を出さないこと。
- 検証のコマンド (Linux):

    ```bash
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest test
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest test
    python3 framework/docsfw/bin/text_style_jp.py --dry-run app/process-orchestration-sample/docs/verification-guide.md
    ```

#### U3a reactor_drain の操作の追加とサーバーの停止の手順

- 依存: U0、U2。
- 対象ファイル: `prod/include_internal/process_orchestration/ipc_transport.h`、`prod/libsrc/process_orchestration/ipc/ipc_server.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc_transport_pipe_windows.c` (仮の関数だけ)、`prod/include/process_orchestration/ipc.h`、`test/src/libprocess_orchestrationTest/ipcServerTest/` (新設: `makefile`、`makepart.mk`、`ipcServerTest.cc`、`ipc_server.inject.c`、`ipc_server.inject.h`)。
- 手順:
    1. [トランスポートの操作の追加](#トランスポートの操作の追加) のとおり、`pos_ipc_transport_ops` に `reactor_drain` を加え、操作テーブルの Doxygen コメントに契約を追記します。
    2. `ipc_transport_unix_linux.c` と `ipc_transport_unix_windows.c` に、引数を `(void)` で受けて `CPLAT_OK` を返すだけの `unix_linux_reactor_drain` と `unix_win_reactor_drain` を加えます。
    3. `ipc_transport_pipe_windows.c` に、同じく `CPLAT_OK` を返すだけの `pipe_win_reactor_drain` を加えます。この単位では、Windows でビルドが通る状態を保つための仮の実装です (U3b で置き換えます)。Linux ではコンパイルされないため、書式は `clang-format` で確かめます。
    4. [サーバーの停止の手順](#サーバーの停止の手順) のとおり、`pos_ipc_server_stop`、`close_all_connections`、`pos_ipc_server_dispose` を変更します。
    5. [公開 API の Doxygen コメント](#公開-api-の-doxygen-コメント) のとおり、`ipc.h` を改めます。
    6. `ipcServerTest/` を新設します。`makefile` は `ipcUnitTest/makefile` の複製です。`makepart.mk` は次のとおりです。

        ```makefile
        # テスト対象のソース ファイル
        TEST_SRCS := \
        	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_server.c

        # メモリ確保の失敗を注入し、解放を確かめるため、testfw の mock をリンクする
        DEFINES += TESTFW_MOCK_STDLIB_FREE
        LIBS += mock_libc
        ```

    7. `ipc_server.inject.c` に、次の関数を定義し、宣言を `ipc_server.inject.h` に置きます。`.inject.c` の先頭の自己インクルードのガードは、`app/struct-meta/test/src/structMetaIndexFailureTest/` の inject ファイルと同じ形にします。

        ```c
        /* サーバーが使うトランスポートの操作テーブルを差し替える。差し替える前の操作テーブルを返す。 */
        const pos_ipc_transport_ops *ipc_server_inject_swap_ops(pos_ipc_server *server, const pos_ipc_transport_ops *ops);
        ```

    8. `ipcServerTest.cc` (スイート名 `ipcServerTest`) に、[テスト](#テスト) の `StopReturnsTimeoutWhileDrainIsIncompleteThenCompletes` を加えます。エンドポイントは `ipcUnitTest.cc` のフィクスチャと同じく `POS_IPC_SCOPE_CUSTOM` と一時ディレクトリで作り、バックエンドは `POS_IPC_BACKEND_AF_UNIX` にします。`pos_ipc_server_start` の後、`pos_ipc_server_stop` の前に、操作テーブルを差し替えます。
- 受入条件: Linux で `ipcServerTest`、`ipcUnitTest`、`ipcTransportUnixLinuxTest`、`orchestrationE2ETest` がすべて合格すること。`<共通の確認>` を満たすこと。
- 検証のコマンド (Linux):

    ```bash
    make -C app/process-orchestration-sample
    make -C app/process-orchestration-sample test
    ```

    続けて `<共通の確認>` を実行します。

#### U3b 名前付きパイプの reactor_drain と破棄

- 依存: U1、U3a。
- 対象ファイル: `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c`、`test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/ipcTransportPipeWindowsTest.cc`、`test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/makepart.mk`。
- 手順:
    1. [名前付きパイプのリアクターの状態](#名前付きパイプのリアクターの状態) のメンバーと増減を実装します。
    2. U3a の仮の `pipe_win_reactor_drain` を、[pipe_win_reactor_drain の手順](#pipe_win_reactor_drain-の手順) の実装に置き換えます。
    3. [pipe_win_reactor_destroy の変更](#pipe_win_reactor_destroy-の変更) を実装します。
    4. `makepart.mk` に `DEFINES += TESTFW_MOCK_STDLIB_FREE` を加えます。
    5. [テスト](#テスト) の Windows の 3 つのテスト (`DrainReleasesClosedConnectionAfterCancelledRead`、`DrainWaitsForCancelledAccept`、`DrainTimesOutThenResumes`) を `ipcTransportPipeWindowsTest.cc` に加えます。
- 受入条件: Windows で `ipcTransportPipeWindowsTest` (既存の 1 件と新しい 3 件)、`ipcUnitTest` (両方のトランスポート)、`ipcServerTest` が合格すること。`<共通の確認>` を満たすこと。
- 検証のコマンド (Windows):

    ```powershell
    make -C app/process-orchestration-sample
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest test
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcUnitTest test
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcServerTest test
    ```

#### U4 名前付きパイプの保護の 3 テスト

- 依存: U1、U3b。
- 対象ファイル: `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/ipcTransportPipeWindowsProtectionTest.cc` (新設)、同ディレクトリの `makepart.mk`。
- 手順:
    1. `makepart.mk` を、[名前付きパイプの保護のテスト](#名前付きパイプの保護のテスト) のとおり、`LIBS += mock_cplat mock_libc` と、Windows の `/DCPLAT_STATIC` を指定する形に改めます。
    2. `ipcTransportPipeWindowsProtectionTest.cc` に 3 つのテストを加えます。ファイルの全体を `#if defined(PLATFORM_WINDOWS)` で囲み、`<testfw.h>`、`<mock_windows.h>`、`<mock_cplat.h>` を取り込みます。mock のインスタンスは `NiceMock<Mock_cplat>` と `NiceMock<Mock_windows>` にします。
    3. 既存の `ipcTransportPipeWindowsTest.cc` のテストが、`mock_cplat` をリンクした後も合格することを確かめます ([時間の型](#時間の型) の注意に従います)。
- 受入条件: Windows で 3 つのテストと、同じディレクトリの既存のテストが合格すること。DACL のテストで、試しに `ipc_win_security.c` の SDDL から `(A;;GA;;;SY)` を除くとテストが失敗することを、作業中に一度確かめ、元に戻すこと (テストが保護の誤りを検出できることの確認)。元に戻した後、`git diff -- app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_win_security.c` に差分がないこと。
- 検証のコマンド (Windows): `make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest test`

#### U5 確保の失敗のテスト (Linux)

- 依存: U3a。
- 対象ファイル: `test/src/libprocess_orchestrationTest/ipcServerTest/ipcServerTest.cc`、`ipcClientTest/` (新設: `makefile`、`makepart.mk`、`ipcClientTest.cc`)、`orchestratorClientTest/` (新設: `makefile`、`makepart.mk`、`orchestratorClientTest.cc`)、`ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` と `makepart.mk`。
- 手順:
    1. `ipcClientTest/` と `orchestratorClientTest/` を新設します。`makefile` は `ipcUnitTest/makefile` の複製、`makepart.mk` は U3a の `ipcServerTest/makepart.mk` と同じ形で、`TEST_SRCS` だけを `ipc/ipc_client.c`、`orchestrator/orchestrator_client.c` に変えます。
    2. `ipcTransportUnixLinuxTest/makepart.mk` に `DEFINES += TESTFW_MOCK_STDLIB_FREE` を加えます。
    3. [確保の一覧と期待する結果](#確保の一覧と期待する結果) の `ipc_server.c` の 7 か所、`ipc_client.c` の 1 か所、`orchestrator_client.c` の 1 か所、`ipc_transport_unix_linux.c` の 7 か所について、1 か所につき 1 つのテストを加えます。失敗の注入は [失敗の注入の方式](#失敗の注入の方式) に従います。
    4. テスト名は `<関数名を UpperCamelCase にした名前><確保の対象>AllocationFailure` の形にします (例: `ServerCreateSlotsAllocationFailure`、`ReactorCreatePollMapAllocationFailure`)。
- 受入条件: Linux で 4 つのディレクトリのテストが合格すること。16 か所の各確保について、失敗させるテストが 1 つあること。
- 検証のコマンド (Linux):

    ```bash
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcServerTest test
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcClientTest test
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/orchestratorClientTest test
    make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportUnixLinuxTest test
    make -C app/process-orchestration-sample test
    ```

#### U6 確保の失敗のテスト (Windows)

- 依存: U2、U4、U5。
- 対象ファイル: `prod/libsrc/process_orchestration/ipc/ipc_win_security.c`、`prod/include_internal/process_orchestration/ipc_win_security.h`、`test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/` (新設: `makefile`、`makepart.mk`、`ipcTransportUnixWindowsTest.cc`)、`ipcWinSecurityTest/` (新設: `makefile`、`makepart.mk`、`ipcWinSecurityTest.cc`)、`ipcTransportPipeWindowsTest/ipcTransportPipeWindowsTest.cc`。
- 手順:
    1. [pos_ipc_win_verify_process_user の変更](#pos_ipc_win_verify_process_user-の変更) を実装します。
    2. `ipcTransportUnixWindowsTest/` と `ipcWinSecurityTest/` を新設します。`makefile` と `makepart.mk` は U5 と同じ形で、`TEST_SRCS` だけを `ipc/ipc_transport_unix_windows.c`、`ipc/ipc_win_security.c` に変えます。テストのファイルは、全体を `#if defined(PLATFORM_WINDOWS)` で囲みます。
    3. [確保の一覧と期待する結果](#確保の一覧と期待する結果) の `ipc_transport_unix_windows.c` の 7 か所、`ipc_transport_pipe_windows.c` の 4 か所、`ipc_win_security.c` の 1 か所 (4 つの経路) について、1 か所 (1 経路) につき 1 つのテストを加えます。テスト名の形は U5 と同じです。
    4. U5 で作った `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest` を Windows でも実行します。
- 受入条件: Windows で 6 つのディレクトリのテストが合格すること。12 か所の各確保 (`ipc_win_security.c` は 4 つの経路) について、失敗させるテストが 1 つあること。`<共通の確認>` を満たすこと。
- 検証のコマンド (Windows): `make -C app/process-orchestration-sample` の後、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest`、`ipcTransportPipeWindowsTest`、`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest` の各ディレクトリについて `make -C app/process-orchestration-sample/test/src/libprocess_orchestrationTest/<ディレクトリ> test`

#### U7 SIO_AF_UNIX_GETPEERPID の調査

- 依存: なし。
- 対象ファイル: なし (リポジトリは変更しません。調査のプログラムは、セッションの一時ディレクトリに置きます)。
- 手順: [調査の手順](#調査の手順) を行い、[判定と分岐](#判定と分岐) で判定します。
- 受入条件: 環境、手順、各回の結果、判定が、作業の報告に記録されていること。使えないと判定した場合は、[使えない場合の記録](#使えない場合の記録) のとおり `docs/verification-guide.md` に節を加え、`text_style_jp.py --dry-run` が指摘を出さないこと。使えると判定した場合の `docs/verification-guide.md` への記録は、U8 で行います。
- 検証のコマンド: `python3 framework/docsfw/bin/text_style_jp.py --dry-run app/process-orchestration-sample/docs/verification-guide.md` (文書を変えた場合)

#### U8 AF_UNIX の接続相手の確認の実装

- 依存: U6、U7 (使えると判定した場合だけ行います)。
- 対象ファイル: `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c`、`framework/testfw/include/mock_winsock.h`、`framework/testfw/libsrc/mock_libc/mock_winsock.cc`、`test/src/libprocess_orchestrationTest/ipcTransportUnixWindowsTest/ipcTransportUnixWindowsTest.cc`、`docs/verification-guide.md`。
- 手順:
    1. スキル `create-testfw-mock` に従い、既存の `WSAPoll` の mock (`mock_winsock.h` の 24、68、114、154 行目と、`mock_winsock.cc` の 18 行目と 162 〜 173 行目付近) と同じ形で、`WSAIoctl` の mock を加えます。既定の動作は実体への委譲です。

        ```cpp
        int mock_WSAIoctl(const char *, const int, const char *, SOCKET, DWORD, LPVOID, DWORD, LPVOID, DWORD, LPDWORD,
                          LPWSAOVERLAPPED, LPWSAOVERLAPPED_COMPLETION_ROUTINE);
        ```

    2. [使える場合の実装](#使える場合の実装) を行います。
    3. `docs/verification-guide.md` の「Windows でだけ確認できる項目」の後に、「Windows の AF_UNIX の接続相手の確認」の節を設け、U7 の環境、手順、結果と、「クライアントとサーバーの両方で、接続相手のユーザーの SID を確かめる」ことを記録します。
- 受入条件: Windows で `ipcTransportUnixWindowsTest`、`ipcUnitTest` (`AF_UNIX`)、`orchestrationE2ETest` が合格すること。`<共通の確認>` を満たすこと。`text_style_jp.py --dry-run` が `docs/verification-guide.md` に指摘を出さないこと。
- 検証のコマンド (Windows): `make -C framework/testfw`、`make -C app/process-orchestration-sample`、`make -C app/process-orchestration-sample test`

#### U9 性能の計測

- 依存: U3b、U8 (U7 で使えないと判定した場合は U7)。
- 対象ファイル: `docs/verification-guide.md`。
- 手順: [計測の手順](#計測の手順) を行います。
- 受入条件: `docs/verification-guide.md` の計測結果の表が 12 行で、`-` が残っていないこと。計測の環境が記録されていること。計測の後、この app の `prod` が既定の構成でビルドし直されていること。`text_style_jp.py --dry-run` が指摘を出さないこと。
- 検証のコマンド: `python3 framework/docsfw/bin/text_style_jp.py --dry-run app/process-orchestration-sample/docs/verification-guide.md`

#### U10 既定のトランスポートの確定と反映

- 依存: U9。
- 対象ファイル (既定を名前付きパイプにする場合): `prod/libsrc/process_orchestration/ipc/ipc_endpoint.c`、`prod/include/process_orchestration/ipc.h`、`docs/functional-spec/ipc.md`、`README.md`、`docs/verification-guide.md`、`test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc`。
- 対象ファイル (`AF_UNIX` が既定のままの場合): `docs/verification-guide.md` だけ。
- 手順: [決定の規則](#決定の規則) で既定を決めます。規則で決まらない場合は、作業を止めてユーザーに確認します。決まった既定に応じて、[既定を名前付きパイプにする場合の変更](#既定を名前付きパイプにする場合の変更) を行うか、計測の結果と判定だけを `docs/verification-guide.md` に記録します。
- 受入条件: `python3 app/general/bin/check_functional_spec.py` が成功すること (機能仕様を変えた場合)。Linux と Windows で app の `make test` が合格すること。製品のソースを変えた場合は `<共通の確認>` を満たすこと。変更した Markdown に `text_style_jp.py --dry-run` の指摘がないこと。
- 検証のコマンド (Linux と Windows):

    ```bash
    python3 app/general/bin/check_functional_spec.py
    make -C app/process-orchestration-sample
    make -C app/process-orchestration-sample test
    ```

#### U11 過去の課題 ID の参照の整理

- 依存: U2。
- 対象ファイル: `test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc`、`test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/ipcTransportPipeWindowsTest.cc`、`test/src/integration/orchestrationE2ETest/orchestrationE2ETest.cc`、`docs/verification-guide.md`。
- 手順: [過去の課題 ID の参照の整理](#過去の課題-id-の参照の整理) を行います。
- 受入条件: 同節の `grep` の結果が `results/` の配下だけであること。変更した Markdown に `text_style_jp.py` の指摘がないこと。コメントだけの変更のため、テストの再実行は U12 にまとめます。
- 検証のコマンド (Linux):

    ```bash
    grep -rn "BL-[0-9]" --include=*.cc --include=*.c --include=*.h --include=*.md app/process-orchestration-sample | grep -v -e '/docs/prompts/' -e '/results/'
    python3 framework/docsfw/bin/text_style_jp.py --dry-run app/process-orchestration-sample/docs/verification-guide.md
    ```

    1 つ目のコマンドは、何も表示しないこと。

#### U12 全体の確認

- 依存: U0 〜 U11 のすべて (U8 は行った場合)。
- 対象ファイル: なし (確認だけ)。
- Linux: `make -C app/process-orchestration-sample`、`make -C app/process-orchestration-sample test`。内容のある `.warn` ファイルがないこと。`<共通の確認>` を満たすこと。変更した Markdown (`docs/verification-guide.md`、変えた場合は `docs/functional-spec/ipc.md` と `README.md`) で `text_style_jp.py --dry-run` の指摘がないこと。
- Windows: `make -C framework/testfw`、`make -C app/process-orchestration-sample`、`make -C app/process-orchestration-sample test`。内容のある `.warn` ファイルがないこと。
- `app/cplat` の全体のテストは行いません。`cplat` のソースは変更しないためです。

### Windows 側の Claude Code のセッションへの依頼

Windows の実機が必要な単位は、Windows 側の Claude Code のセッション (Remote Control) へ、次の 3 回に分けて依頼します。各依頼には、この文書のパスと対象の単位の節を示し、作業の後に `git status` と変更の差分、テストの結果の要約、内容のある `.warn` ファイルの有無を報告するよう求めます。Git の書き込み操作は依頼しません。検証は app 限定の `make test` を基本にし、`app/cplat` の全体のテスト (約 2 時間) は行いません。

Table: Windows 側への依頼

| 依頼 | 単位 | 前提 (Linux 側で済ませておくこと) | 依頼の内容 | 報告してもらう内容 |
| --- | --- | --- | --- | --- |
| W1 | U1、U3b、U4、U6 | U0、U2、U3a、U5 が Linux で合格していること | testfw の mock の追加、名前付きパイプの `reactor_drain` と破棄、保護の 3 テスト、Windows の確保の失敗のテストと `pos_ipc_win_verify_process_user` の変更を、この順に実装し検証する | 各単位の受入条件の合否、`ipcUnitTest` の両トランスポートの結果、DACL のテストが SDDL の誤りを検出したこと |
| W2 | U7 (使える場合は U8 も) | なし (W1 と並行可。ただし同じ作業ツリーで `make` を同時に実行しない) | 調査の手順と判定を行う。使えると判定した場合は、続けて U8 を実装し検証する。SDK に定義がなく動作だけが条件を満たす場合は、実装せずに報告する | 環境、各回の結果、判定。U8 を行った場合は受入条件の合否 |
| W3 | U9 (U10 の Windows の検証を含む) | W1 と W2 の完了 | 計測の手順で計測し、記録の表を埋める。規則で既定が決まる場合は U10 の変更を行い、Windows で app の `make test` を実行する | 計測の環境と結果、規則による判定。規則で決まらない場合は、その旨と計測の結果 |

## 作業対象 (更新予定の成果物)

Table: 更新予定の成果物

| 区分 | パス |
| --- | --- |
| 製品のソース | `prod/libsrc/process_orchestration/ipc/ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc_win_security.c`、`ipc_endpoint.c` (U10 で既定を変える場合)、`ipc_deadline.c` (U0 の空行の挿入だけ)、`prod/src/cmd/orchestrator-parent/main.c` (U0 の空行の挿入だけ) |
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

- [作業の単位](#作業の単位) の U0 〜 U12 の受入条件を、すべて満たすこと (U8 は U7 で使えると判定した場合だけ)。
- 28 か所の確保のすべてについて、失敗させるテストがあること。
- 名前付きパイプの停止で、閉じている途中の接続と受け付けの領域が、完了通知を受け取った後に解放されること。期限切れの停止の後に、再度の停止で完了できること。
- 変更した製品のソースが、[Doxygen コメントと誘導マーカー](#doxygen-コメントと誘導マーカー) の 4 つの確認を満たすこと。
- `python3 app/general/bin/check_c_blank_lines.py app/process-orchestration-sample/prod` の指摘が 0 件であること。
- テストと `docs/verification-guide.md` に、過去の案件の課題 ID の参照が残っていないこと (`results/` の配下を除く)。
- Windows の既定のトランスポートが、[決定の規則](#決定の規則) で決まり、その根拠が `docs/verification-guide.md` に記録されていること。
- 対策元の 3 つの残課題一覧に、各課題の最終状態と対処が記録されていること。今回の範囲外の課題 (共通サービス空間と `cplat` への統合) が、当該作業の残課題一覧へ転記されていること。

## 対象外

- 共通サービス空間 (`POS_IPC_SCOPE_SYSTEM` のアドレス方式、受信バッファーの合計の上限、アクセス権ポリシーの `GROUP` と `AUTHENTICATED_USERS`)。次の案件で扱います。
- `app/cplat` への汎用 IPC の統合。共通サービス空間の案件の後に扱います。
- `cplat` のソースの変更。
- 新設する単体テストのディレクトリで、対象のソース全体の条件網羅 (C2) を満たすこと。今回は、確保の失敗の経路と、今回変更した分岐を対象にします。残る未到達の条件は、当該作業の残課題一覧に記録します。
