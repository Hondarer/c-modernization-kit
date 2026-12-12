# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (process-orchestration-sample)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/process_orchestration/export.h` | 不備 2 件 (欠落 (形式) 2 件。うち要確認 2 件) |
| `prod/include/process_orchestration/orchestrator.h` | 不備 8 件 (内容の食い違い 8 件。うち要確認 4 件) |

`make doxy` を実行しました。`doxy.warn` は作られず、警告は 0 件でした。ただし、本体を持たない `#define` (`POS_EXPORT`、`POS_API` の空の定義) は、Doxygen が説明の欠落を警告しないため、判定の基準に照らして目視で点検しました。

## 不備

Table: process-orchestration-sample の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/process_orchestration/export.h:24` (同 `26`、`29`、`34`、`36`) | マクロ `POS_EXPORT` | 欠落 (形式) (要確認) | `@brief` も後置コメントもありません。本体が空の定義を Doxygen が警告しないため、`make doxy` では検出されません。 | 各定義の直前に `/** @brief 共有ライブラリのシンボルの公開方法を指定するマクロです。Windows の DLL では dllexport または dllimport、Linux の共有ライブラリでは visibility default に展開し、それ以外では空に展開します。 */` を置きます。分岐ごとに定義が分かれているため、`subfolder-sample` のように `#ifdef DOXYGEN` で説明用の定義を 1 つにまとめる方法も選べます。 |
| `prod/include/process_orchestration/export.h:31` (同 `38`) | マクロ `POS_API` | 欠落 (形式) (要確認) | `@brief` も後置コメントもありません。 | 各定義の直前に `/** @brief 呼び出し規約を指定するマクロです。Windows では __cdecl に展開し、Linux では空に展開します。 */` を置きます。 |
| `prod/include/process_orchestration/orchestrator.h:93-103` | 関数 `pos_orch_make_parent_endpoint` | 内容の食い違い (要確認) | `endpoint_out` は `config` の `namespace_name`、`instance_name`、`custom_dir` のポインターをそのまま保持し、文字列を複製しません (`prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c:58-63`)。寿命の契約が書かれていません。 | `@param[out]` を次に変更します。<br>`構築先エンドポイント。NULL 不可。@p config が指す文字列を複製しないため、@p endpoint_out を使い終えるまで、それらの文字列を有効にしてください。` |
| `prod/include/process_orchestration/orchestrator.h:105-116` | 関数 `pos_orch_make_child_endpoint` | 内容の食い違い (要確認) | 上と同じく、`endpoint_out` は `config` の文字列を複製しません (`orchestrator_client.c:86-91`)。また `child_id` が範囲外の場合は `CPLAT_ERR_INVALID_ARGUMENT` を返しますが (`orchestrator_client.c:80-83`)、`@param` に範囲外の扱いがありません。 | `@param[in] child_id` を `子 ID (1〜3)。範囲外の場合は CPLAT_ERR_INVALID_ARGUMENT を返します。` に変更します。`@param[out] endpoint_out` は上の関数と同じ文面にします。 |
| `prod/include/process_orchestration/orchestrator.h:133-147` | 関数 `pos_orch_child_start` | 内容の食い違い | `@return` は `CPLAT_ERR_BUSY` を「すでに稼働中」の場合としていますが、親は起動中 (`STARTING`)、稼働中 (`RUNNING`)、停止中 (`STOPPING`) の子の起動を拒否し、`CPLAT_ERR_BUSY` を返します (`prod/src/cmd/orchestrator-parent/main.c:598-603`)。ファイル先頭の説明 (`orchestrator.h:14-15`) とも食い違います。 | `@return` を次に変更します。<br>`CPLAT_OK、CPLAT_ERR_BUSY (子が起動中、稼働中、または停止中)、CPLAT_ERR_INVALID_ARGUMENT (child_id が範囲外)、またはその他の CPLAT_ERR_* を返します。` |
| `prod/include/process_orchestration/orchestrator.h:149-163` | 関数 `pos_orch_child_stop` | 内容の食い違い | `@return` に `CPLAT_ERR_BUSY` がありません。親は起動中 (`STARTING`) と停止中 (`STOPPING`) の子の停止を `CPLAT_ERR_BUSY` で拒否します (`main.c:735-739`)。 | `@return` を次に変更します。<br>`CPLAT_OK、CPLAT_ERR_BUSY (子が起動中または停止中)、CPLAT_ERR_INVALID_ARGUMENT (child_id が範囲外)、またはその他の CPLAT_ERR_* を返します。` |
| `prod/include/process_orchestration/orchestrator.h:181-199` | 関数 `pos_orch_child_echo` | 内容の食い違い (要確認) | (1) `echo_buffer_size` が 1 以上で `echo_buffer` が NULL の場合は `CPLAT_ERR_INVALID_ARGUMENT` を返します (`orchestrator_client.c:204-207`)。(2) 応答が `echo_buffer_size - 1` byte を超える場合は `CPLAT_ERR_BUFFER_TOO_SMALL` を返しますが、その前に `result_out` へ応答のメタ情報を格納します (`orchestrator_client.c:390-402`)。(3) `message` が長すぎる場合は `CPLAT_ERR_LIMIT_EXCEEDED` を返します (`orchestrator_client.c:209-213`)。(4) `timeout` は接続 (`cplat_ipc_client_open`) と要求 (`cplat_ipc_client_call`) のそれぞれに渡されます (`orchestrator_client.c:164`、`170`、`228`)。いずれも宣言に書かれていません。 | `@param[in] message` を `送信する UTF-8 文字列。NULL 不可 (空文字列可)。長さは 1048568 [byte] (CPLAT_IPC_DEFAULT_MAX_PAYLOAD_SIZE から応答の識別情報 8 [byte] を引いた値) 以下とし、超える場合は CPLAT_ERR_LIMIT_EXCEEDED を返します。` に変更します。<br>`@param[out] echo_buffer` を `応答文字列格納先 (NUL 終端)。echo_buffer_size が 1 以上の場合は NULL 不可。` に変更します。<br>`@param[out] result_out` を `応答メタ情報 (子 ID、子 PID、メッセージ長) の格納先。NULL 可。CPLAT_OK または CPLAT_ERR_BUFFER_TOO_SMALL を返した場合に格納します。` に変更します。<br>`@param[in] timeout` の末尾に `子エンドポイントへの接続と要求のそれぞれに適用します。` を加えます。<br>`@return` を `CPLAT_OK、CPLAT_ERR_BUFFER_TOO_SMALL (応答文字列と終端 NUL が echo_buffer_size [byte] に収まらない)、またはその他の CPLAT_ERR_* を返します。` に変更します。 |
| `prod/include/process_orchestration/orchestrator.h:201-218` | 関数 `pos_orch_child_echo_with_client` | 内容の食い違い | `@brief` の「開済みの」は誤字です。そのほか、`pos_orch_child_echo` と同じく、`echo_buffer` が NULL を許す条件、`result_out` の格納条件、`message` の長さの上限、`CPLAT_ERR_BUFFER_TOO_SMALL` の条件の記述が不足しています (`orchestrator_client.c:194-213`、`390-402`)。 | `@brief` を `接続済みの持続接続クライアント経由で子プロセスへ直接エコー バック要求を送ります。` に変更します。`@param[in] message`、`@param[out] echo_buffer`、`@param[out] result_out`、`@return` は、`pos_orch_child_echo` と同じ文面にします (`timeout` の追記は不要です。接続は呼び出し側で済んでいます)。 |
| `prod/include/process_orchestration/orchestrator.h:220-228` | 関数 `pos_orch_child_state_name` | 内容の食い違い (要確認) | 戻り値は関数内の文字列リテラルで、解放も変更もできません (`orchestrator_client.c:247-266`)。所有権の契約が書かれていません。 | `@return` を次に変更します。<br>`"STOPPED" などの固定文字列 (不正値は "UNKNOWN") を返します。返す文字列は静的領域にあるため、解放しないでください。` |
| `prod/include/process_orchestration/orchestrator.h:69` | 構造体メンバー `pos_child_status::pid` | 内容の食い違い | 「稼働中または起動中の PID。STOPPED / CRASHED 時は 0」とありますが、起動中 (`STARTING`) は `pid` を 0 にし (`main.c:606`)、疎通を確認した後の `RUNNING` で子の PID を設定します (`main.c:700-701`)。`EXITED` でも 0 にします (`main.c:866`)。停止中 (`STOPPING`) は直前の値を保持し、停止の完了後に 0 にします (`main.c:755`、`795`)。 | 後置コメントを `/**< 稼働中 (RUNNING) と停止処理中 (STOPPING) の PID。それ以外の状態 (STOPPED、STARTING、CRASHED、EXITED) では 0。 */` に変更します。 |
