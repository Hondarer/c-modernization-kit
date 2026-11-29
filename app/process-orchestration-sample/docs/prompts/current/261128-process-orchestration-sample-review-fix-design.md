<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-11-29 12:48:36 JST
最終更新エージェント: kiro / セッション ID: sess_99d7c6d5-982e-4a6a-8329-a2bba4f14201
稼働 OS: Linux (WSL)
上流文書: `261128-process-orchestration-sample-review-fix-overview.md` (全体管理文書)、`261128-process-orchestration-sample-review-fix-discussion.md` (検討用 Markdown)、`261128-process-orchestration-sample-review-fix-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。作業の実推進 (実装と Windows 側の検証) は Claude Code が担当します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# process-orchestration-sample レビュー指摘の対処 最終仕様

ファイル名: `261128-process-orchestration-sample-review-fix-design.md`

## 概要

`app/process-orchestration-sample` の汎用 IPC 層 (`process_orchestration/ipc.h`) と、その上のプロセスとりまとめサンプル (親 1・子 1〜3・第三者制御) について、レビューで摘出された残課題 BL-003 〜 BL-019 の全件を対策します。BL-001 (SYSTEM スコープの異ユーザー権限) と BL-002 (Windows の性能比較と cplat への統合) は対象外です。

製造中の PoC であり、互換性の維持よりも、最終形として正しく、単純で、両 OS で等価な設計を優先します。不具合は対症療法ではなく、構造的に起きない設計で解消します。

### 変更の全体像

| 領域 | 変更の要点 | 対応する課題 |
| --- | --- | --- |
| 期限 | `timeout_ms` を呼び出し全体の期限にする | BL-011 |
| 持続接続 | 失敗した接続を閉じ、次の呼び出しで接続し直す | BL-003 |
| プロトコル | 版 2 (32 バイトのヘッダー、64 ビットの要求番号)。不正なフレームの扱いを定める。IPC 層の結果と処理側の結果を区別する | BL-003 |
| サーバーの構造 | I/O スレッドでフレームを組み立て、そろったフレームだけをワーカーへ渡す | BL-016 |
| サーバー停止 | 期限付きの停止にする | BL-012 |
| Linux のエンドポイント | 抽象名前空間の `AF_UNIX` にし、`SO_PEERCRED` で相手を確認する | BL-008、BL-010、BL-015 |
| Windows の `AF_UNIX` | ファイル操作を cplat の既存 API で実装し、名前付きミューテックスで排他する | BL-010、BL-018 |
| Windows の名前付きパイプ | 完了待ちの修正、DACL、サーバー確認 | BL-004、BL-005、BL-009 |
| 親・子の制御 | 起動中と停止中の子への操作を拒否し、`EXITED` を追加する | BL-006、BL-017 |
| ビルドと規範 | Windows のビルド修正、文字列コピー、リポジトリ規範との差の解消 | BL-013、BL-018、BL-019 |
| cplat | NUL デバイスのハンドルの継承の修正、子プロセスの PID を取得する関数の追加 | BL-006 |
| テスト | OS API の mock を `framework/testfw` に追加し、不具合ごとに再現テストを追加する | BL-014 |
| 検証 | Windows 側の Claude Code と調停して Windows で検証する | BL-007 |

## 共通の方針

### 結果コード

- 結果コードは cplat の `CPLAT_OK` と `CPLAT_ERR_*` を使います。
- 資源の確保に失敗した場合は `CPLAT_ERR_OUT_OF_MEMORY` を返します。
- 呼び出し側の指定が不正な場合は `CPLAT_ERR_INVALID_ARGUMENT` を返します。

### 規則の適用範囲

- 汎用 IPC 層 (`prod/include/process_orchestration/ipc.h` と `prod/libsrc/process_orchestration/ipc/`) に、親・子制御の概念を持ち込みません。
- `prod/libsrc/process_orchestration/` 配下のサブディレクトリ分割は、テンプレート `makefile` による走査方式を維持し、`ADD_SRCS` を使いません。
- cplat (`app/cplat`) は、次の 2 点に限って変更します。それ以外の cplat にない機能は、この app が既存の cplat の API と OS API で実装します。
    - Windows の子プロセスの起動で、標準入出力に指定した NUL デバイスのハンドルを継承可能にする (不具合の修正)。
    - 起動した子プロセスの PID を取得する公開関数 `cplat_process_get_child_pid` を追加する。

## 公開 API の仕様 (ipc.h)

### 期限 (timeout_ms)

- `pos_ipc_call` と `pos_ipc_client_call` の `timeout_ms` は、関数の呼び出しから戻るまで全体の期限です。
- 呼び出しの開始時に、単調時計で期限の時刻を 1 回だけ計算し、接続、送信、受信の各段階へ期限を渡します。
- 持続接続で接続し直す場合は、接続し直す時間も同じ期限に含めます。
- `CPLAT_WAIT_FOREVER` と `CPLAT_NO_WAIT` の扱いは、cplat の待機規約 (`cplat/base/wait.h`) に従います。
- 内部のトランスポートの送受信は、期限 (単調時計の時刻) を受け取る形に変更します。

### 要求の呼び出し

`pos_ipc_call` と `pos_ipc_client_call` に、処理側の結果を受け取る引数 `int *status_out` を、`timeout_ms` の直前に追加します。

```c
int pos_ipc_call(const pos_ipc_endpoint *endpoint, uint32_t method_id, const void *request_data,
                 size_t request_size, void *response_buffer, size_t response_capacity,
                 size_t *response_size_out, int *status_out, int timeout_ms, cplat_error *detail_out);
```

(`pos_ipc_client_call` も、クライアント ハンドルを先頭にして、同じ位置へ `status_out` を追加します。引数の並びは、現在の関数宣言に `status_out` を挿入した形とします。)

- 戻り値は、IPC 層の結果だけです。正しい応答を受け取った場合は、処理側の結果にかかわらず `CPLAT_OK` を返します。
- 処理側の関数が返した結果は、`*status_out` に格納します。戻り値が `CPLAT_OK` の場合だけ書き込みます。`status_out` は NULL でもよく、その場合は処理側の結果を受け取りません。
- サーバーの IPC 層が、処理側の関数を呼ばずに返した結果 (未登録のメソッドの `CPLAT_ERR_NOT_FOUND`、応答が大きすぎる場合の `CPLAT_ERR_LIMIT_EXCEEDED`) は、関数の戻り値として返します。
- 応答ペイロードが `response_capacity` を超える場合は、`CPLAT_ERR_BUFFER_TOO_SMALL` を返し、必要な長さを `*response_size_out` に格納します。この場合も、接続は使い続けられます。

### 持続接続 (pos_ipc_client)

- 呼び出しが IPC 層の失敗で終わった場合 (期限切れ、接続の切断、不正なフレームの受信、版の不一致を含む)、そのクライアントが持つ接続を閉じます。失敗の原因の結果コードを、そのまま戻り値として返します。
- 次の呼び出しは、送信の前に接続し直します。接続が生きているように見えても、送信の前に、相手の切断を待ち時間 0 で確かめ、切断されていれば接続し直します。
- 失敗した要求を再送しません。
- 送信の直後に相手が切断した場合は、要求が処理されたかを判断できないため、`CPLAT_ERR_EOF` を返します。この場合も再送しません。サーバーのアイドル切断 (既定 30 秒) の境界では、まれに 1 回失敗する場合があります。この契約を公開ヘッダーに明記します。
- `CPLAT_ERR_BUFFER_TOO_SMALL` と、処理側の結果の失敗は、IPC 層の失敗ではないため、接続を閉じません。

### サーバーの停止

```c
#define POS_IPC_DEFAULT_STOP_TIMEOUT_MS 10000

int pos_ipc_server_stop(pos_ipc_server *server, int timeout_ms, cplat_error *detail_out);
void pos_ipc_server_dispose(pos_ipc_server *server);
```

- `pos_ipc_server_stop` は、待ち受けとすべての接続を閉じ、I/O スレッドとワーカー スレッドの終了を `cplat_thread_timed_join` で期限付きで待ちます。
- 期限を過ぎた場合は `CPLAT_ERR_TIMEOUT` を返します。サーバーは「停止が未完了」の状態で残り、再度 `pos_ipc_server_stop` を呼べます。
- 期限を過ぎた後は、スレッドがサーバーを参照し続けるため、呼び出し側は資源を解放できません。
- `pos_ipc_server_dispose` は、期限なしで終了を待つ契約のままです。
- `POS_IPC_DEFAULT_STOP_TIMEOUT_MS` を、公開ヘッダーに定義します (10000 ms)。

> [!IMPORTANT]
> 終了処理が処理側の関数のハングで停止しないことを、資源のリークよりも優先します。`orchestrator-parent`、`orchestrator-child`、`orchestrator-bench` の終了処理は、`POS_IPC_DEFAULT_STOP_TIMEOUT_MS` を渡して `pos_ipc_server_stop` を呼びます。`CPLAT_ERR_TIMEOUT` の場合は、ログを残し、`pos_ipc_server_dispose` を呼ばずにプロセスを終了します (意図的なリーク)。

### 処理側の関数の契約

- 処理側の関数 (`pos_ipc_handler_fn`) は、有限の時間で戻ることを契約とします。
- 処理側の関数の戻り値は、任意の `CPLAT_ERR_*` でよく、IPC 層の判断に影響しません。

### スコープとアクセス権

| スコープ | 対象 | 保護 |
| --- | --- | --- |
| `POS_IPC_SCOPE_USER` | 同じ実効ユーザーのプロセス | OS ごとの保護 (後述) |
| `POS_IPC_SCOPE_CUSTOM` | テスト隔離向けの任意のベース ディレクトリ | OS ごとの保護 (後述)。Windows の `AF_UNIX` は、呼び出し側が適切な場所を指定する責任を持つ |
| `POS_IPC_SCOPE_SYSTEM` | 未対応 | `CPLAT_ERR_UNSUPPORTED` を返す (現状のまま) |

公開ヘッダーと機能仕様に、次の差を明記します。

- Linux の USER スコープと CUSTOM スコープは、接続の両側で `SO_PEERCRED` により、相手の実効 uid が自身と一致することを確かめます。root も例外ではありません。
- Windows の名前付きパイプは、作成ユーザーと LocalSystem に接続を許可します。USER スコープのパイプ名は、呼び出し側のユーザーの一時ディレクトリから決まるため、LocalSystem は別の名前を計算します。CUSTOM スコープでは、同じ `custom_dir` を指定すれば、LocalSystem も同じ名前を計算できます。
- Windows は OS の仕様上、Linux より広い範囲を利用できます。両プラットフォームで同一の仕様範囲を使うか、Windows の広い権限の部分を使うかは、アプリケーション開発者の判断とします。
- Windows の `AF_UNIX` は、サーバーの作成ユーザーを確かめません。保護は、ソケット ファイルを置くディレクトリの ACL によります。USER スコープは、作成ユーザーの一時ディレクトリの ACL に依存します。

### 資源の上限

- 同時に受信中の接続の数だけ、ペイロードの領域が必要です。合計の受信バイト数の上限は設けません。
- 最悪値 (`max_connections` × `max_payload_size`、既定で 128 MiB) を、公開ヘッダーに明記します。

## プロトコル版 2

### フレーム ヘッダー

ヘッダーは 32 バイトで、ネットワーク バイト オーダーです。`POS_IPC_FRAME_VERSION` は 2、`POS_IPC_FRAME_HEADER_SIZE` は 32 です。

| オフセット | 長さ [byte] | 名前 | 内容 |
| --- | --- | --- | --- |
| 0 | 4 | `magic` | `POS_IPC_FRAME_MAGIC` |
| 4 | 2 | `version` | 2 |
| 6 | 2 | `flags` | 後述 |
| 8 | 8 | `request_id` | 要求番号 |
| 16 | 4 | `method_id` | 操作識別子 |
| 20 | 4 | `status_code` | 要求は 0。応答は結果コード |
| 24 | 4 | `payload_size` | 後続のペイロードのバイト数 |
| 28 | 4 | `reserved` | 0 固定 |

- `magic` と `version` は、将来の版でも、先頭の同じ位置に置きます。
- CRC とヘッダー長の欄は設けません。

### フラグ

| 値 | 名前 | 意味 |
| --- | --- | --- |
| 0x0001 | `POS_IPC_FRAME_FLAG_REQUEST` | 要求 |
| 0x0002 | `POS_IPC_FRAME_FLAG_RESPONSE` | 応答 |
| 0x0004 | `POS_IPC_FRAME_FLAG_IPC_RESULT` | 応答の `status_code` が、サーバーの IPC 層の判定であることを示す |

- 要求のフラグは `REQUEST` だけです。
- 応答のフラグは `RESPONSE` だけ、または `RESPONSE | IPC_RESULT` です。
- `IPC_RESULT` が付いた応答の `status_code` は、クライアントが関数の戻り値として返します。付かない応答の `status_code` は、処理側の結果として `*status_out` に格納します。

### 要求番号

- クライアントは、接続ごとに 1 から 1 ずつ増える要求番号を、要求に付けます。接続し直した場合は、1 から数え直します。単発接続の `pos_ipc_call` は 1 を使います。
- サーバーは、要求の `request_id` を、応答へそのまま写します。
- クライアントは、応答の `request_id` と `method_id` が、送った要求と一致することを確かめます。
- 要求番号 0 は、版の不一致の応答だけが使います。クライアントは、要求番号 0 を許容するのは、この応答だけです。

### 検証

受信側は、ヘッダーについて次を検証します。

- `magic` が一致すること。
- `version` が 2 であること。
- `flags` が、要求または応答の許可された組み合わせであること。
- `reserved` が 0 であること。
- `payload_size` が、上限 (`max_payload_size`) 以内であること。
- 要求の `status_code` が 0 であること。
- クライアントが受ける応答は、上記に加えて、要求番号と `method_id` が一致すること。

### 不正なフレームの扱い

- ヘッダーの検証に失敗した接続は、受信側がそれ以上読まずに閉じます。以後のバイト列のどこがフレームの境界かが分からないためです。
- サーバーは、ヘッダーの先頭の 8 バイト (`magic`、`version`、`flags`) を受信した時点で、`magic` と `version` を検証します。`magic` が正しく `version` だけが異なる場合は、自身の版 (2) で、`RESPONSE | IPC_RESULT`、要求番号 0、`status_code` が `CPLAT_ERR_VERSION_MISMATCH`、ペイロードなしの応答を 1 つ返してから、接続を閉じます。それ以外の不正は、応答せずに閉じます。
- クライアントは、`magic` が正しく `version` が異なる応答を受けたら、`CPLAT_ERR_VERSION_MISMATCH` を返し、接続を閉じます。それ以外の不正は `CPLAT_ERR_CORRUPT_DATA` を返し、接続を閉じます。
- 応答のペイロードが呼び出し側のバッファーより大きいだけの場合は、フレームとして正しいため、残りを読み捨てて `CPLAT_ERR_BUFFER_TOO_SMALL` を返します。接続は使い続けます。

## サーバーの構造

### 受信とワーカー

I/O スレッドが、接続ごとの受信状態 (ヘッダーの受信中、ペイロードの受信中、フレーム完成) を持ち、非ブロッキングで受信します。ワーカーは、フレームがそろった接続の要求だけを受け取ります。

- ヘッダーを受信し、検証してから、ペイロードの領域を確保します。確保する長さは、検証済みの `payload_size` です。
- ペイロードの領域を確保できない場合は、`IPC_RESULT` 付きで `CPLAT_ERR_OUT_OF_MEMORY` の応答を返してから、接続を閉じます。
- フレームがそろった接続は、ワーカーが処理している間、I/O スレッドの監視対象から外します。1 つの接続は、同時に 1 つの要求だけを処理します。
- ワーカーは、処理側の関数を呼び、応答を送信します。応答の送信が完了したら、接続を I/O スレッドの監視対象へ戻します。
- 応答の送信は、最大 `io_timeout_ms` の間、ワーカーを占有します。
- 未登録のメソッドは `IPC_RESULT` 付きの `CPLAT_ERR_NOT_FOUND`、応答が `max_payload_size` を超える場合は `IPC_RESULT` 付きの `CPLAT_ERR_LIMIT_EXCEEDED` を返します。

### 期限

- 接続が受信を始めてから (ヘッダーの最初のバイトを受信してから) `io_timeout_ms` を過ぎてもフレームがそろわない接続は、I/O スレッドが閉じます。
- 受信中でない接続 (要求を待っている持続接続) は、`idle_timeout_ms` で閉じます。
- 受信を I/O スレッドで行うため、受信途中の接続がワーカーを占有しません。

### 両バックエンドで共通の構造

- `AF_UNIX` と名前付きパイプの両バックエンドで、同じ構造 (I/O スレッドで受信し、ワーカーは処理と応答だけを行う) にします。
- トランスポートの操作表に、非ブロッキングで読める分だけ受信する操作を加えます。フレームの組み立てと検証は、トランスポートに依存しない共通のコードで行います。
- 内部のトランスポートの送受信の操作は、期限 (単調時計の時刻) を受け取ります。

### メモリ確保

ワーカーの作業用バッファーは、`pos_ipc_server_start` で確保し、失敗を戻り値で返します。スレッドが通知せずに終了することはありません。

## エンドポイントとトランスポート

### エンドポイントの解決

| バックエンド | スコープ | アドレス |
| --- | --- | --- |
| Linux の `AF_UNIX` | USER | 抽象名前空間の `pos-u<euid>-<ns>-<inst>-<target>` |
| Linux の `AF_UNIX` | CUSTOM | 抽象名前空間の `pos-c-<hash>-<ns>-<target>` (`<hash>` は `custom_dir` の FNV-1a 64 ビットのハッシュ) |
| Linux | SYSTEM | `CPLAT_ERR_UNSUPPORTED` |
| Windows の `AF_UNIX` | USER | 作成ユーザーの一時ディレクトリの配下 (現状のパスの規則を維持。長さの超過は `CPLAT_ERR_INVALID_ARGUMENT`) |
| Windows の `AF_UNIX` | CUSTOM | `custom_dir` の配下 (現状のパスの規則を維持。長さの超過は `CPLAT_ERR_INVALID_ARGUMENT`) |
| Windows の名前付きパイプ | USER、CUSTOM | 現状のパイプ名の規則を維持 |
| Windows | SYSTEM | `CPLAT_ERR_UNSUPPORTED` |

- Windows の既定のバックエンドは `AF_UNIX` のままです。名前付きパイプは、明示的に選んだ場合のバックエンドです。
- Linux では、ディレクトリとファイルを作りません。Linux の代替配置先 (`/tmp/pos-u<uid>`) と、その検証は廃止します。

### Linux の AF_UNIX

- 抽象アドレスの名前は、107 バイト以内です。超える場合は `CPLAT_ERR_INVALID_ARGUMENT` で失敗します。サーバーとクライアントは、`addrlen` を、名前の長さちょうど (`offsetof(sun_path) + 1 + 名前の長さ`) にそろえます。
- サーバーは、`bind` で排他します。同じ名前が使われている場合は `CPLAT_ERR_BUSY` で失敗します。他のユーザーが先に同じ名前を `bind` した場合の起動の妨害は、許容します。
- サーバーは、受け付けた接続の `SO_PEERCRED` の uid が、自身の実効 uid と一致しない場合は、接続を閉じます。
- クライアントは、接続後に `SO_PEERCRED` で、接続先の uid が自身の実効 uid と一致することを確かめます。一致しない場合は、接続を閉じて `CPLAT_ERR_PERMISSION_DENIED` を返します。
- 接続の受け付けは、`accept4` で `SOCK_NONBLOCK | SOCK_CLOEXEC` を指定します。根拠 URL を `see:` で残します。
- 抽象名前空間は、ネットワーク名前空間ごとに分かれます。ネットワーク名前空間が異なる環境 (別のネットワーク名前空間のコンテナー、`PrivateNetwork=yes` のサービス、`AF_UNIX` を除外するサービスなど) とは通信できません。機能仕様の前提と制約に記載します。

> [!NOTE]
> systemd のサービスと一般ユーザーの CLI は、同じ実効 uid で、同じネットワーク名前空間であれば通信できます (`User=<CLI と同じユーザー>` の system サービス、`systemctl --user` のサービスなど)。root で動くサービスと一般ユーザーの CLI は、USER スコープでは通信できません。異なるユーザー間の通信は、SYSTEM スコープ (BL-001) の役割です。

### Windows の AF_UNIX

- ディレクトリは、cplat の `cplat_makedirs` で作ります。権限を指定せず、親ディレクトリの ACL を継承します。所有者の検証は行いません。
- 二重起動は、名前付きミューテックスで防ぎます。
    - 名前は `Global\pos-<ハッシュ>` の形で、ハッシュの入力に、作成ユーザーの SID と、解決したアドレスを含めます。
    - DACL は、作成ユーザーだけに許可します。
    - `ERROR_ALREADY_EXISTS` は `CPLAT_ERR_BUSY`、`ERROR_ACCESS_DENIED` は `CPLAT_ERR_PERMISSION_DENIED` に対応づけます。
    - ハンドルは、リスナーを閉じるまで保持します。所有 (`WaitForSingleObject`) は使いません。
    - 排他のためのロック ファイルは作りません。
- 排他を得てから、残ったソケット ファイルを削除し、`bind` します。削除は、次の手順で、確認と削除を同じハンドルで行います。
    1. `CreateFileU` で、`DELETE | FILE_READ_ATTRIBUTES`、共有モードに `FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE`、`OPEN_EXISTING`、`FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS` を指定して開く。
    2. `GetFileInformationByHandleEx` の `FileAttributeTagInfo` で、リパース タグが `IO_REPARSE_TAG_AF_UNIX` であることを確かめる。ソケットでない場合は、削除せずに `CPLAT_ERR_BUSY` で失敗する。
    3. 同じハンドルに、`SetFileInformationByHandle` の `FileDispositionInfo` で削除を指示する。
- 稼働中のサーバーのソケットを、接続の確認の打ち切りで削除することはしません (排他は、ミューテックスだけで決めます)。
- 受け付けたソケットが子プロセスへ継承されないことを確認します (`HANDLE_FLAG_INHERIT`)。
- `g_wsa_once` は、`cplat_once_flag` と `cplat_call_once` を使います。
- サーバーの作成ユーザーは確かめません (前掲のスコープとアクセス権のとおり)。

### Windows の名前付きパイプ

- 排他は、最初のインスタンスの `FILE_FLAG_FIRST_PIPE_INSTANCE` で行います。
- `POS_IPC_ACCESS_CURRENT_USER` のパイプには、DACL (SDDL `D:P(A;;GA;;;<作成ユーザーの SID>)(A;;GA;;;SY)`) を設定します。`PIPE_REJECT_REMOTE_CLIENTS` でリモートからの接続を拒否します。根拠 URL を `see:` で残します。
- クライアントは、`SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION` で、偽装レベルを識別に制限します。
- クライアントは、接続後に `GetNamedPipeServerProcessId` でサーバーのプロセス ID を取得し、そのプロセスのトークンのユーザーの SID が自身と一致しない場合は、接続を閉じて `CPLAT_ERR_PERMISSION_DENIED` を返します。

### Windows の入出力の完了待ち (BL-004、BL-005)

- 取り消した入出力 (`CancelIoEx`) は、完了を待ってから、関連するメモリ (OVERLAPPED 構造体、バッファー、接続) を解放し、または関数から戻ります。
- 期限を過ぎた分岐と、待機の失敗の分岐は、`CancelIoEx` の後に `GetOverlappedResult(..., TRUE)` で完了を待ちます。取り消しより先に入出力が完了していた場合は、その転送量を結果に反映します。取り消しに失敗した場合や、完了を待てない場合は、接続を破損として扱い、呼び出し側に `CPLAT_ERR_*` を返します。
- アイドル切断は、取り消した読み込みの完了通知を、リアクターが受け取った時点で、接続を解放します。接続は、取り消し中の状態を持ちます。サーバー側の `release_slot_locked` が、接続を直接閉じる設計は、この順序に合わせて見直します。

## 親・子のプロセス制御

### 起動中と停止中の子への操作 (BL-006)

- `child-start` と `child-stop` は、状態が `STARTING` または `STOPPING` の子に対して、`CPLAT_ERR_BUSY` を返します。呼び出し側が再試行します。
- 起動確認 (`wait_for_child_ping`) は、応答した子のプロセス ID を、起動したプロセスのプロセス ID (`cplat_process_get_child_pid` で取得) と照合します。一致しない応答は、起動の確認として扱いません。
- `stop_child` は、停止要求と終了待ちを合わせて 1 つの期限 (`child_stop_timeout_ms`) に収めます。

### 子の終了の記録 (BL-017)

- 子の状態 `pos_child_state` に `EXITED` を追加します。親が要求していない終了のうち、終了コードが 0 の場合に記録します。それ以外の終了コードと異常終了は `CRASHED` と記録します。
- 状態の値を範囲確認する `pos_orch_decode_status` と、機能仕様 (`orchestration.md`) を更新します。
- 使っていない `g_parent_for_signal` を削除します。
- 同じ内容で重複している `parse_scope_arg` と `parse_backend_arg` を、ライブラリの共通関数 (`orchestrator_client.c` など) にまとめます。

### 引数のコピー (BL-019)

- `strncpy` を `cplat_strcpy` に置き換えます。収まらない場合はエラーにします。対象は、`ipc_transport_unix_windows.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_linux.c`、`orchestrator-parent/main.c` です。
- `orchestrator-parent` は、`--instance` と `--base-dir` などが長すぎる場合は、そのことを表示して、終了コード 2 で終了します。

## cplat の変更

### NUL デバイスのハンドルの継承

Windows の `cplat_process_start` は、子プロセスへ継承させるハンドルを `PROC_THREAD_ATTRIBUTE_HANDLE_LIST` で明示します。この属性に渡すハンドルは継承可能である必要があります。標準入出力に NUL デバイスを指定した場合に開くハンドルも、継承可能なセキュリティ属性 (`bInheritHandle = TRUE`) で開きます。根拠 URL を `see:` で残します。

### 子プロセスの PID の取得

```c
CPLAT_EXPORT int CPLAT_API cplat_process_get_child_pid(cplat_process *process, uint32_t *pid_out);
```

- 起動した子プロセスの PID を `*pid_out` へ格納し、`CPLAT_OK` を返します。
- `process` または `pid_out` が NULL の場合は `CPLAT_ERR_INVALID_ARGUMENT` を返します。
- 子プロセスが終了した後も、ハンドルを破棄するまでは起動時の PID を返します (OS が後で同じ値を別のプロセスへ割り当てる場合があります)。
- 公開ヘッダーの Doxygen、機能仕様、`exportTest`、`mock_cplat`、単体テスト、`api-cheatsheet.md` を同じ変更で整えます。

## ビルドと規範 (BL-013、BL-018、BL-019)

- Windows/MSVC で、ライブラリ、実行ファイル 4 本、テストのビルドが通り、対象範囲の `.warn` に C4013、C4996、LNK2019 を含む警告がないようにします。
- `prod/` の `.c` ファイルに、`@file` コメントを追加します。ヘッダーで宣言した関数の定義前に、誘導マーカーを追加します。今回の変更範囲の `.c` (この app の `prod/` のすべての `.c` と、cplat の `prod/libsrc/cplat/runtime/process.c`) の static 関数の前方宣言には、原則として Doxygen コメント (`@brief`) を付けます。
- `check_c_blank_lines.py --fix` で空行の不足を自動修正し、差分を確認してから、対象外の箇所を手作業で直します。修正後に `clang-format` の確認、ビルド、テストを行います。
- この app は Git で追跡済みのため、`check_c_topdown.py` を実行して、トップ ダウン順を確認します。
- 機能仕様の要件 ID の参照 (`pos-req`) は、今回追加または変更するテストにだけ付けます。
- `app/c-modernization-kit/docs/demo-app-composition.md` の app 一覧に、この app を追加します。

## テスト

### OS API の mock

`framework/testfw` に、版 2 のトランスポートが使う OS API の mock を追加します。`create-testfw-mock` スキルの規則 (呼び出し元情報、real と fake の委譲規則) に従います。

- Linux: `socket`、`bind`、`listen`、`accept4`、`connect`、`send`、`recv`、`poll`、`getsockopt` (`SO_PEERCRED`)、`eventfd` など、トランスポートが直接呼ぶ OS API。
- Windows: `CreateNamedPipe`、`ConnectNamedPipe`、IOCP の API、`CancelIoEx`、`GetOverlappedResult`、`WSAPoll`、`CreateMutexW`、`CreateFileU` など、トランスポートが直接呼ぶ OS API。
- mock は、既定で real へ委譲し、テストが失敗や遅延を注入できるようにします。
- 主要な失敗経路 (部分送信、`EINTR`、`accept` の失敗、`SO_PEERCRED` の不一致、メモリ確保の失敗) を、単体テストで確認します。

### 再現テスト

不具合ごとに、再現テストを既存の `ipcUnitTest` と `orchestrationE2ETest` へ追加します。testfw の規則 (`[確認_正常系]`、`[確認_異常系]` のコメントなど) に従います。

| 課題 | 再現テスト | 実行する OS |
| --- | --- | --- |
| BL-003 | 持続接続のタイムアウト後に、次の呼び出しが正しい応答を受け取る、または失敗する。接続を閉じて接続し直す。要求番号の不一致を検出する | 両 OS |
| BL-004 | 名前付きパイプでアイドル切断を繰り返しても、解放済みの接続を参照しない | Windows |
| BL-005 | 期限超過で取り消した入出力の完了を待つ。OS API の mock で完了を遅らせ、確定的に再現する | Windows |
| BL-006 | `child-start` と `child-stop` を同時に送る。`STARTING` と `STOPPING` の子への操作が `CPLAT_ERR_BUSY` になる | 両 OS |
| BL-008 | Linux でディレクトリとファイルが作られない。抽象名前空間のアドレスを使う | Linux |
| BL-009 | 名前付きパイプの DACL が作成ユーザーと LocalSystem だけ。リモート接続の拒否。サーバーの作成ユーザーの確認 | Windows |
| BL-010 | 同じ宛先のサーバーを同時に 2 つ起動して、1 つだけが成功する | 両 OS |
| BL-011 | 呼び出し全体が `timeout_ms` 以内に戻る | 両 OS |
| BL-012 | 処理側の関数が戻らない場合に、`pos_ipc_server_stop` が期限で `CPLAT_ERR_TIMEOUT` を返す。再度の stop で完了する | 両 OS |
| BL-016 | 受信途中で止まった接続が、ワーカーの数だけあっても、他の要求を処理できる | 両 OS |
| BL-017 | 親が要求していない終了コード 0 の終了が `EXITED` になる。`CRASHED` との区別 | 両 OS |
| BL-019 | 長すぎる `--instance` と `--base-dir` で、終了コード 2 になる | 両 OS |
| プロトコル | 不正なフレーム (magic、version、flags、reserved、payload_size) を検出して接続を閉じる。版の不一致で `CPLAT_ERR_VERSION_MISMATCH`。`status_out` と `IPC_RESULT` の区別 | 両 OS |
| アドレス | 抽象アドレス (Linux) またはパス (Windows) の長さが 107 バイトを超える場合に `CPLAT_ERR_INVALID_ARGUMENT`。`SO_PEERCRED` の不一致で接続を閉じる | 両 OS (`SO_PEERCRED` は Linux) |
| cplat の NUL デバイス | 標準入出力に NUL デバイスを指定して子プロセスを起動できる | Windows (cplat の単体テスト) |
| cplat の子の PID | `cplat_process_get_child_pid` が、起動した子の PID を返す。NULL 引数は `CPLAT_ERR_INVALID_ARGUMENT` | 両 OS (cplat の単体テスト) |

BL-013、BL-015、BL-018 は、再現テストを追加しません (規範との差、`accept4` への置き換え、ビルドが通ること自体が確認になるため)。

## Windows での検証 (BL-007)

- 待機している Windows 側の Claude Code と、Claude Code 組み込みのセッション間通信で調停し、自動で進めます。実推進は Claude Code が担当します。
- Windows 側のクローンは、Linux 側と同じコミットにそろえます。
- 修正の渡し方:
    1. Windows 側が、WSL のワーク ツリー (`\\wsl.localhost\<ディストリビューション>\home\user\c-modernization-kit`) から、Linux 側で差分のあるファイルをすべて複製します。サブモジュール内の変更 (`framework/testfw` など) と、追跡されていない新しいファイルを含み、`.gitignore` の対象 (ビルド成果物) は除きます。
    2. 差分は、Linux 側の `git status` (サブモジュールごと) で列挙します。
    3. Windows 側は、ビルドの成果物を複製せず、Git の書き込み操作を行いません。
- Windows 側への依頼内容: 依存する app を含むビルド (`make`)、この app の `make test`、`.warn` の確認、`ipcUnitTest` の `AF_UNIX` と名前付きパイプの両パラメーターでの実行、BL-004 と BL-005 のテストの実行、`results/` の集計と `.warn` の内容の返送。
- Windows 側は、修正の判断をせず、結果と、複製したファイルの一覧を返します。失敗は、Linux 側で修正し、局所確認を行ってから、再度渡します。
- Windows 側に複製するのは、先に BL-018 と BL-019 (ビルドを通す修正) を済ませた状態を最初とし、段階ごとに検証を挟みます。

## 作業対象 (更新予定の成果物)

| 対象 | 内容 |
| --- | --- |
| `app/process-orchestration-sample/prod/include/process_orchestration/ipc.h` | 公開 API の変更、Doxygen の契約、`POS_IPC_DEFAULT_STOP_TIMEOUT_MS` |
| `app/process-orchestration-sample/prod/include_internal/process_orchestration/` | プロトコル版 2、トランスポートの操作表 |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/` | プロトコル、サーバー、クライアント、エンドポイント、Linux と Windows のトランスポート |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/orchestrator/` | 状態 `EXITED`、引数の変換の共通化 |
| `app/process-orchestration-sample/prod/src/cmd/` | 4 つのコマンド (終了処理、引数のコピー、使っていない変数の削除) |
| `app/process-orchestration-sample/test/src/` | 再現テストの追加、既存テストの更新、`pos-req` 参照 |
| `framework/testfw` | OS API の mock |
| `app/process-orchestration-sample/docs/functional-spec/` | 機能仕様 (ipc、orchestration、cli_tools) の更新 |
| `app/process-orchestration-sample/README.md`、`docs/verification-guide.md` | 変更の反映 |
| `app/c-modernization-kit/docs/demo-app-composition.md` | この app の追加 |
| `app/cplat/prod/include/cplat/runtime/process.h`、`prod/libsrc/cplat/runtime/process.c` | `cplat_process_get_child_pid` の追加、NUL デバイスのハンドルの継承の修正 |
| `app/cplat/test/` | `mock_cplat`、`exportTest`、process の単体テスト |
| `app/cplat/docs/` | 機能仕様 (runtime) と `api-cheatsheet.md` |

## 知見の反映計画

作業後に、永続的に必要な仕様を、次の場所へ反映します。

| 反映先 | 内容 |
| --- | --- |
| `ipc.h` の Doxygen | 期限の意味、`status_out`、持続接続の契約 (再接続、`CPLAT_ERR_EOF` の境界)、サーバー停止の契約、処理側の関数の契約、スコープごとの保護、資源の上限 |
| 機能仕様 `ipc.md` | 要求と応答の照合、不正なフレームの扱い、エンドポイントの空間とアクセス権 (両 OS の差と前提)、同時接続と資源保護 |
| 機能仕様 `orchestration.md` | 状態 `EXITED`、起動中と停止中の子への操作 |
| 機能仕様 `cli_tools.md` | 引数が長すぎる場合の終了コード 2 |
| ソースのコメント | 非自明な OS の仕様の根拠 URL (`see: <URL>`)。抽象名前空間の `addrlen`、取り消した入出力の完了待ちの理由 |
| `README.md`、`docs/verification-guide.md` | Linux のエンドポイントが抽象名前空間になったこと、Windows 検証の手順 |

作業誤りの訂正経緯や、逸脱を補正した個々の経緯は、正本に反映しません。

## 受入条件

### Linux

- `app/process-orchestration-sample` の `make` が通り、対象範囲の `.warn` に内容がないこと。
- `make test` が合格すること (`ipcUnitTest`、`orchestrationE2ETest`)。
- `check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format` の確認が合格すること。
- 変更した Markdown が、`text_style_jp.py` の確認に合格すること。
- 公開ヘッダーの Doxygen と機能仕様が、本仕様と一致すること。

### Windows

- Windows/MSVC で、ライブラリ、実行ファイル 4 本、テストのビルドが通り、対象範囲の `.warn` に C4013、C4996、LNK2019 を含む警告がないこと。
- `ipcUnitTest` が、`AF_UNIX` と名前付きパイプの両バックエンドで全件合格し、`orchestrationE2ETest` が既定のバックエンド (`AF_UNIX`) で合格すること。
- BL-004 と BL-005 の再現テストが合格すること。

### 課題ごとの完了

- BL-003 〜 BL-019 の各課題が、前掲の再現テスト (対象のもの) と、規範との差の解消で確認できること。
- 対策元の `261127-process-orchestration-sample-backlog.md` の全対象項目の最終状態と対処結果が記録されていること。

## 対象外

- BL-001 (SYSTEM スコープの異ユーザー権限)。Linux の SYSTEM スコープのアドレス方式と、受信バッファーの合計上限の設計を含みます。
- BL-002 (Windows の性能比較と cplat への統合)。
- Windows の `AF_UNIX` で、接続相手のプロセスを確かめる処理 (`SIO_AF_UNIX_GETPEERPID` の調査)。
- 機能仕様の要件 ID の参照の全件への付与。

これらは、当該作業の残課題一覧 (`261128-process-orchestration-sample-review-fix-backlog.md`) に記録しています。
