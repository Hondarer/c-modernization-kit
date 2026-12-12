# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (porter)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/porter.h` | 不備なし |
| `prod/include/porter/porter_const.h` | 不備 3 件 (内容の食い違い 2 件、実装側の誤りの可能性 1 件。うち要確認 1 件) |
| `prod/include/porter/porter_export.h` | 不備なし |
| `prod/include/porter/porter_result.h` | 不備なし |
| `prod/include/porter/porter_spec.h` | 不備 4 件 (内容の食い違い 4 件。うち要確認 3 件) |
| `prod/include/porter/porter_type.h` | 不備 3 件 (内容の食い違い 1 件、欠落 (形式) 2 件。うち要確認 2 件) |

`make doxy` を実行しました (`Doxyfile.part.public` と `Doxyfile.part.internal` の 2 回)。`doxy_public.warn` と `doxy_internal.warn` は作られず、警告は 0 件でした。

`porter_spec.h` の 10 関数はすべて、`@brief`、全引数の `@param`、戻り値の説明、`@par スレッド セーフ` を持っています。上の不備は、実装との突き合わせで見つけた内容の食い違いです。

## 不備

Table: porter の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/porter/porter_const.h:64` | マクロ `POTR_FLAG_ENCRYPTED` | 内容の食い違い | 「72 [byte] のヘッダー全体が AAD として認証されます」とありますが、AAD の長さは `POTR_PACKET_HEADER_SIZE`、すなわち 88 [byte] です (`prod/libsrc/porter/protocol/packet_seal.c:145-146` の暗号化、`255-256` の復号。`POTR_PACKET_HEADER_SIZE` は `prod/include_internal/porter/protocol/packet.h:34` の `offsetof(potr_packet, payload)`、`POTR_PACKET_HEADER_WIRE_SIZE` は `porter_const.h:175` で 88)。72 は elapsed_sec のオフセットです (`porter_type.h:336`)。 | `いずれの場合も 72 [byte] のヘッダー全体が AAD として認証されます。` を `いずれの場合も 88 [byte] のヘッダー全体が AAD として認証されます。` に変更します。 |
| `prod/include/porter/porter_const.h:160` | マクロ `POTR_CRYPTO_NONCE_SIZE` | 内容の食い違い | 上と同じく、「72 [byte] のヘッダー全体を AAD に使用します」は 88 [byte] の誤りです。 | `72 [byte] のヘッダー全体を AAD に使用します。` を `88 [byte] のヘッダー全体を AAD に使用します。` に変更します。 |
| `prod/include/porter/porter_const.h:142-143` | マクロ `POTR_DEFAULT_TCP_FIRST_PKT_TIMEOUT_MS` | 実装側の誤りの可能性 (要確認) | 「tcp_health_timeout が disabled の場合に使用します」とありますが、実装はこのマクロを使わず、30 秒を直接書いています (`prod/libsrc/porter/thread/potr_connect_thread.c:691`、`702`)。値は一致していて、動作の食い違いはありません。宣言の側は変えず、実装を残課題として記録するかどうかを判断してください。 | 宣言の変更は不要です。 |
| `prod/include/porter/porter_spec.h:42-196` | 関数 `potr_service_open` の `global`、`service`、`handle`、`callback` | 内容の食い違い (要確認) | (1) `global`、`service`、`handle` が NULL の場合は `POTR_ERR_INVALID_ARGUMENT` を返します (`prod/libsrc/porter/api/potr_service_open.c:466-471`)。`@retval` には NULL がありますが、各 `@param` に契約がありません。(2) `callback` の「POTR_ROLE_SENDER の場合は通常 NULL を指定すること」は弱い表現です。`POTR_TYPE_UNICAST_BIDIR` と `POTR_TYPE_TCP_BIDIR` 以外の送信者に NULL 以外を渡すと、`POTR_ERR_INVALID_ARGUMENT` を返します (`potr_service_open.c:150-160`)。 | `@param[in] global` を `グローバル設定構造体へのポインター。NULL を渡してはなりません。` に、`@param[in] service` を `サービス定義構造体へのポインター。NULL を渡してはなりません。` に、`@param[out] handle` を `成功時にセッション ハンドルを格納するポインター。NULL を渡してはなりません。` に変更します。<br>`@param[in] callback` の `POTR_ROLE_SENDER の場合は通常 NULL を指定すること。` を `POTR_ROLE_SENDER の場合は NULL を指定します。NULL 以外を指定すると POTR_ERR_INVALID_ARGUMENT を返します。` に変更します。 |
| `prod/include/porter/porter_spec.h:198-273` | 関数 `potr_service_open_from_config` の `config_path`、`handle`、`callback` | 内容の食い違い (要確認) | `config_path` と `handle` が NULL の場合は `POTR_ERR_INVALID_ARGUMENT` を返します (`prod/libsrc/porter/api/potr_service_open_from_config.c:56`)。`callback` の SENDER の扱いは `potr_service_open` と同じです。 | `@param[in] config_path` を `設定ファイルのパス (UTF-8)。NULL を渡してはなりません。` に、`@param[out] handle` を `成功時にセッション ハンドルを格納するポインター。NULL を渡してはなりません。` に変更します。`callback` は上の行と同じ文面にします。 |
| `prod/include/porter/porter_spec.h:42-71`、`198-233` | 関数 `potr_service_open`、`potr_service_open_from_config` のソケット設定の表 | 内容の食い違い (要確認) | 表は `POTR_TYPE_UNICAST`、`POTR_TYPE_MULTICAST`、`POTR_TYPE_BROADCAST` の 3 種別だけです。この関数は RAW、`POTR_TYPE_UNICAST_BIDIR`、`POTR_TYPE_UNICAST_BIDIR_N1`、TCP 系の 7 種別も開きますが (`potr_service_open.c:530`)、これらの bind は表にも本文にもありません。 | 表の後に `表にない通信種別 (RAW 系、POTR_TYPE_UNICAST_BIDIR、POTR_TYPE_UNICAST_BIDIR_N1、POTR_TYPE_TCP、POTR_TYPE_TCP_BIDIR) の bind は、@ref potr_type の説明と設定ファイルの項目の説明に従います。` を追加します。表に行を足す場合は、`prod/libsrc/porter/api/api_open_paths_udp.c` と `api_open_paths_tcp.c` の実装で確かめてください。 |
| `prod/include/porter/porter_spec.h:275-364` | 関数 `potr_service_send` の `data`、`len`、`flags` と本文 | 内容の食い違い | (1) `data` が NULL、`len` が 0、`len` が `max_message_size` を超える場合は `POTR_ERR_INVALID_ARGUMENT` を返します (`prod/libsrc/porter/api/potr_service_send.c:474-488`)。`@param` には書かれていません。(2) RAW 系の通信種別は、`flags` の指定によらず常にブロッキング送信です (`potr_service_send.c:550-554`)。`@param[in] flags` の「0 を指定すると非圧縮・非ブロッキング送信になります」と食い違います。(3) 「通信種別ごとの UDP パケット送信先」の表は、4 種別だけです。 | `@param[in] data` を `送信するメッセージへのポインター。NULL を渡してはなりません。` に、`@param[in] len` を `送信するメッセージのバイト数。1 以上、かつ global の max_message_size 以下。範囲外の場合は POTR_ERR_INVALID_ARGUMENT を返します。` に変更します。<br>`@param[in] flags` の `0 を指定すると非圧縮・非ブロッキング送信になります。` の後に `ただし RAW 系の通信種別は、指定によらず常にブロッキング送信です。` を追加します。 |
| `prod/include/porter/porter_type.h:56-57` | 型 `potr_type` の本文 (`POTR_TYPE_UNICAST` など 3 種別) | 内容の食い違い | 「potr_service_send は送信ウィンドウに空きがある場合は非同期、満杯の場合はブロッキング」とありますが、`POTR_SEND_BLOCKING` を指定しない送信は、キューに空きがなければ待機せず `POTR_ERR_FULL` を返します (`prod/libsrc/porter/api/potr_service_send.c:260`、`321`、`345`)。`porter_spec.h:325-335` の記述とも食い違います。 | `potr_service_send は送信ウィンドウに空きがある場合は非同期、満杯の場合はブロッキング。\n` を `potr_service_send は、POTR_SEND_BLOCKING を指定しない場合、送信キューに空きがなければ POTR_ERR_FULL を返します。POTR_SEND_BLOCKING を指定した場合は、空きが生じるまで待機します。\n` に変更します。 |
| `prod/include/porter/porter_type.h:467`、`469`、`471` | マクロ `POTR_CONFIG_ROLE_SENDER`、`POTR_CONFIG_ROLE_RECEIVER`、`POTR_CONFIG_ROLE_ALL` | 欠落 (形式) (要確認) | 前置コメント `/** 検証で、... */` に `@brief` がありません。`JAVADOC_AUTOBRIEF` により Doxygen は先頭の文を概要とみなすため、警告は出ません。判定の基準の表は、マクロに `@brief` または後置コメントを求めています。 | 3 つとも `/** @brief 検証で、送信側の役割に依存する条件を検査します。 */` の形に変更します (`RECEIVER`、`ALL` は既存の文を `@brief` の後に置きます)。 |
| `prod/include/porter/porter_type.h:525`、`528`、`531` | 型 `potr_config_issue_fn`、`potr_config_service_fn`、`potr_config_file_fn` | 欠落 (形式) (要確認) | 上と同じ理由です。前置コメントに `@brief` がありません。 | 3 つとも `/** @brief 設定の誤り 1 件を受け取るコールバックです。 */` の形に変更します (残りの 2 つは既存の文を `@brief` の後に置きます)。 |
