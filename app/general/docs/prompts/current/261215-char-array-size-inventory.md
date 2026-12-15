<!--
生成元: agree-before-implement スキルの案件 261215-char-array-size の調査で作成
文書種別: 調査記録 (inventory)
最終更新日時: 2026-12-15 20:54:59 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261215-char-array-size-overview.md`、`261215-char-array-size-discussion.md` (削除あり)
下流文書: なし
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書は調査時点の断面です。コードが変わった場合は、「調査の方法」の手順で取り直してください。
-->

# 261215 char 配列の容量と終端 NUL 調査記録

## 調査の範囲と方法

調査日は 2026-12-15 です。対象は、Git が管理する第一者の C/C++ のファイル 2,260 個です (拡張子が `.c`、`.h`、`.cc`、`.cpp`、`.hpp`、`.inc` のもの)。  
第三者ソース (`app/cjson`、`app/lua`、`app/openssl`、`app/sqlite`、`app/zlib`) と、ビルドが作る複製やリンクは含みません。`framework/testfw/gtest` は別のサブモジュールのため含みません。

`app/cplat` は、別の作業が並行して変更している最中の作業ツリーを読みました。行番号と件数は、調査時点の断面です。

次の 2 つの条件のどちらかに当てはまる定数を集めました。

- `#define` (オブジェクト形式)、`enum`、`static const`、`constexpr` の定義で、名前に `LEN`、`LENGTH`、`SIZE`、`MAX`、`CAPACITY`、`CAP`、`BUF`、`BYTES`、`CHARS`、`WIDTH`、`DIGITS`、`LIMIT`、`COUNT` を含むもの
- 名前に関わらず、配列の宣言の要素数に現れるもの

結果コード、フラグ、位置 (オフセット)、倍率、文字符号の範囲 (UTF-8 の先頭バイトの範囲など) は、名前が条件に当たっても大きさではないため除きました。

用途は、定義のコメントと、配列の宣言、比較、`+ 1`、`- 1` の使われ方から機械的に仮に分類し、文字列に関わるものを目視で確かめました。文字列以外に分類した定数は、名前とコメントからの判定が中心です。

## 用途の分類

Table: この調査で使う用途の分類

| 分類 | 意味 | 終端 NUL | 例 |
| --- | --- | --- | --- |
| 配列の容量 | 文字列を入れる配列の要素数。`sizeof` が返す値と同じ数え方 | 含む | `char text[CPLAT_ACCOUNT_ID_TEXT_SIZE]` |
| 本文の長さ | 決まった文字列の長さ。`strlen` が返す値と同じ数え方 | 含まない | `#define HEX_PREFIX_LEN (sizeof(HEX_PREFIX) - 1U)` |
| 許容の上限 | 受け付ける文字列の長さの上限 (または下限)。`strlen` の結果と比べる値 | 含まない | `if (len > CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN)` |
| 外部形式の長さ | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 | 対象外 | `POTR_PACKET_HEADER_WIRE_SIZE` |
| 文字列以外 (終端のない文字領域) | `char` の配列だが、長さを別の変数で持ち、終端 NUL を置かない領域 | 置かない | `char digits[DECIMAL_DIGITS_MAX]` |
| 文字列以外 (バイト列の大きさ) | 読み書きするバイト列や、ファイル、メモリの大きさ | 対象外 | `PROCESS_OUTPUT_CHUNK_SIZE` |
| 文字列以外 (個数) | 要素の個数、回数、件数の上限 | 対象外 | `POTR_MAX_PATH` (経路の数) |
| 文字列以外 (値の範囲など) | 値の上限、時間、整列の単位など | 対象外 | `PORT_MAX` |

「名前と用途」の列は、名前の末尾と用途の分類の関係です。

- 一致: 配列の容量で末尾が `_SIZE`、本文の長さで末尾が `_LEN` または `_LENGTH`、許容の上限で末尾が `_MAX_LEN` または `_MAX_LENGTH`
- 食い違い: 名前は長さ (`_LEN`、`STRLEN`) で、用途は終端を含む容量
- 曖昧: 名前が上限 (`_MAX`、`_LIMIT`) だけで、終端を含むかどうかが名前に出ない
- 別の語: 単位や別の語 (`_BYTES`、`_CHARS`、`_CAP`、`_CAPACITY`、`_BUF`、`_WIDTH`、`_DIGITS`) で大きさを表す

## 集計

Table: 用途の分類ごとの件数 (定義の数。同じ名前を別のファイルで定義している場合は別に数える)

| 対象 | 配列の容量 | 本文の長さ | 許容の上限 | 外部形式の長さ | 終端のない文字領域 | バイト列の大きさ | 個数 | 値の範囲など | その他 | 計 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| app/cplat | 90 | 42 | 21 | 21 | 2 | 39 | 69 | 27 | 4 | 315 |
| app/porter | 16 | 1 | 2 | 52 | 2 | 16 | 36 | 10 | 0 | 135 |
| app/struct-meta | 5 | 0 | 0 | 0 | 0 | 2 | 2 | 0 | 0 | 9 |
| app/string-catalog-sample | 9 | 1 | 0 | 0 | 0 | 5 | 13 | 2 | 0 | 30 |
| app/process-orchestration-sample | 0 | 0 | 0 | 3 | 0 | 2 | 1 | 1 | 0 | 7 |
| app/service-sample | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| app/override-sample | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| framework/testfw | 0 | 0 | 0 | 1 | 0 | 1 | 3 | 0 | 0 | 5 |
| framework/docsfw | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 3 | 0 | 4 |
| 計 | 122 | 44 | 23 | 77 | 4 | 66 | 124 | 43 | 4 | 507 |

`app/calc`、`app/doxygen-sample`、`app/subfolder-sample`、`app/tutorial` には、条件に当たる定数がありません。

Table: 定義の場所ごとの件数

| 定義の場所 | 配列の容量 | 本文の長さ | 許容の上限 | 外部形式の長さ | 終端のない文字領域 | バイト列の大きさ | 個数 | 値の範囲など | その他 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 公開 (`prod/include`) | 23 | 1 | 4 | 18 | 0 | 8 | 25 | 6 | 0 |
| 内部共有 (`prod/include_internal`) | 6 | 2 | 2 | 34 | 0 | 2 | 10 | 5 | 0 |
| モジュール内 (`libsrc` のヘッダー) | 2 | 0 | 0 | 2 | 0 | 0 | 2 | 2 | 0 |
| ファイル内 (`libsrc` の `.c`、`.cc`) | 56 | 38 | 15 | 15 | 4 | 22 | 40 | 19 | 1 |
| コマンド (`prod/src/cmd`) | 29 | 2 | 2 | 4 | 0 | 17 | 29 | 5 | 0 |
| 文書の例 (`docs`) | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| framework | 0 | 0 | 0 | 1 | 0 | 2 | 2 | 3 | 0 |
| テスト | 6 | 1 | 0 | 3 | 0 | 14 | 16 | 3 | 3 |

Table: 文字列に関わる定数の、名前と用途の関係 (テストを除く)

| 用途の分類 | 一致 | 食い違い | 曖昧 | 別の語 | 計 |
| --- | --- | --- | --- | --- | --- |
| 配列の容量 | 54 | 3 | 25 | 34 | 116 |
| 本文の長さ | 30 | 0 | 0 | 13 | 43 |
| 許容の上限 | 5 | 0 | 18 | 0 | 23 |
| 終端のない文字領域 | 0 | 0 | 4 | 0 | 4 |

Table: 配列の容量 (終端を含む) を表す定数の、名前の末尾ごとの件数 (テストを含む)

| 名前の末尾 | 件数 | 例 |
| --- | --- | --- |
| `_SIZE` (`_BUFFER_SIZE` と `_BUF_SIZE` を除く) | 36 | `CPLAT_ACCOUNT_ID_TEXT_SIZE`、`STRUCT_META_DIAGNOSTIC_MESSAGE_SIZE` |
| `_BUFFER_SIZE` | 8 | `CPLAT_CTIME_BUFFER_SIZE`、`CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` |
| `_BUF_SIZE` | 10 | `CPLAT_DLLMAIN_SYSLOG_BUF_SIZE`、`POTR_TRACE_MESSAGE_BUF_SIZE` |
| `_MAX`、`Max` | 23 | `PLATFORM_PATH_MAX`、`CPLAT_HOST_NAME_MAX`、`CPLAT_STRING_CATALOG_TEXT_MAX`、`TEXT_MAX` |
| `_MAX_BYTES`、`_MAX_BYTES_DEFAULT` | 2 | `CPLAT_TRACER_MESSAGE_MAX_BYTES`、`CPLAT_LINE_BUFFER_MAX_BYTES_DEFAULT` |
| `_BYTES`、`Bytes` | 13 | `STRUCT_META_GEN_EMIT_PATH_BYTES`、`ARGPARSER_ERROR_MESSAGE_BYTES`、`kParamsBufBytes` |
| `_CHARS` | 6 | `ACCOUNT_WINDOWS_NAME_CHARS`、`SVC_ACCOUNT_NAME_CHARS` |
| `_CAP`、`_WCHAR_CAP`、`_UTF8_CAP` | 8 | `CPLAT_ELEVATED_PIPE_NAME_CAP`、`PROCESS_ACCOUNT_NAME_WCHAR_CAP` |
| `_CAPACITY`、`Capacity` | 6 | `CRT_WMODES_CAPACITY`、`TEMP_DIR_STACK_CAPACITY` |
| `_WIDTH`、`Width` | 6 | `FILTER_SAMPLE_LINE_WIDTH`、`kLineWidth` |
| `_BUF` | 1 | `TRACE_FILE_LINE_BUF` |
| `_LEN`、`_BUF_LEN`、`STRLEN` | 3 | `POTR_MAX_ADDR_LEN`、`CPLAT_DLLMAIN_DEBUG_BUF_LEN`、`CPLAT_IPV4_ADDR_STRLEN` |

## 名前と用途が食い違う主な例

Table: 名前から受ける意味と、実際の用途が異なる定数

| 定数 | 名前から受ける意味 | 実際の用途 | 根拠 |
| --- | --- | --- | --- |
| `POTR_MAX_ADDR_LEN` (64、公開) | アドレス文字列の最大の長さ | 終端を含む容量。公開構造体 `potr_service_def` のメンバー 4 個の大きさ | `app/porter/prod/include/porter/porter_const.h:172`、`porter_type.h:181` |
| `CPLAT_DLLMAIN_DEBUG_BUF_LEN` (1024、公開ヘッダーの中の実装) | バッファーの長さ | 終端を含む `wchar_t` の要素数 | `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h:158` |
| `CPLAT_IPV4_ADDR_STRLEN` (16、公開) | `strlen` と同じ数え方の長さ | 終端を含む容量。POSIX の `INET_ADDRSTRLEN` をまねた名前 | `app/cplat/prod/include/cplat/net/endpoint.h:44` |
| `CPLAT_HOST_NAME_MAX` (256、公開) | ホスト名の長さの上限。POSIX の `HOST_NAME_MAX` は終端を含まない | 終端を含む容量。Windows の `DNS_MAX_NAME_BUFFER_LENGTH` に合わせた値 | `app/cplat/prod/include/cplat/runtime/host.h:39` |
| `CPLAT_SYM_LOADER_NAME_MAX` (256、公開) | 名前の長さの上限 | 終端を含む容量。名前の長さの上限は別の定数 `CONFIGURED_NAME_LIMIT` (255) | `app/cplat/prod/include/cplat/runtime/sym_loader.h:81`、`libsrc/cplat/runtime/sym_loader_resolve.c:41` |
| `CPLAT_STRING_CATALOG_TEXT_MAX` (512、公開) | 文字列の長さの上限 | 終端を含む推奨の容量。ライブラリの上限ではない。公開構造体と生成器のひな形にも現れる | `app/cplat/prod/include/cplat/string_catalog/catalog.h:146`、`bin_internal/string_catalog_gen.py:1678` |
| `CPLAT_TRACER_MESSAGE_MAX_BYTES` (1024、公開) | メッセージの最大のバイト数 | 終端を含む容量。本文の上限は 1,023 (`MAX_BODY`) | `app/cplat/prod/include/cplat/trace/tracer.h:135`、`libsrc/cplat/trace/tracer.c:179` |
| `CPLAT_LINE_BUFFER_MAX_BYTES_DEFAULT` (4096、公開) | 1 行の最大のバイト数 | 終端を含む上限 | `app/cplat/prod/include/cplat/crt/stdio.h:94` |
| `CPLAT_STRING_CATALOG_FILTER_PATTERN_SUBJECT_MAX` (512、公開) | `CPLAT_STRING_CATALOG_TEXT_MAX` と同じ流儀 | 終端を含まない長さの上限 (`subject_length > MAX` で拒否)。同じ機能の中で `_MAX` の意味が 2 通りある | `app/cplat/prod/include/cplat/string_catalog/filter.h:99` |
| `TRACE_FILE_SUFFIX_MAX` (ファイル内) | 接尾辞の最大の長さ | `sizeof(".lock")` のため終端を含む 6 | `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c:51` |
| `STRUCT_META_INDEX_FIELD_NAME_BYTES` (64、ファイル内) | 名前のバイト数 | 終端を含む容量。`name_length >= N` で拒否 | `app/struct-meta/prod/libsrc/struct_meta/meta/index.c:41` |
| `POTR_AUTH_PEM_LABEL_MAX` (64、ファイル内) | 文字列の容量と同じ形の宣言 `char current_label[N]` | 終端を置かない文字領域。長さは `current_label_len` が持ち、`label_len > N` で拒否 | `app/porter/prod/libsrc/porter/security/potr_auth.c:69` |
| `SESSION_WINDOWS_ID_MAX_DIGITS`、`DECIMAL_DIGITS_MAX` (ファイル内) | 桁数の上限 | `char digits[N]` は桁を逆順に置く終端のない作業領域 | `app/cplat/prod/libsrc/cplat/session/session_windows.c:55`、`string_catalog/string_catalog_render.c:36` |
| `POTR_MAX_PATH` (8、公開) | Windows の `MAX_PATH` と同じ、パスの長さの上限 | 経路 (path) の個数の上限 | `app/porter/prod/include/porter/porter_const.h:189` |
| `BURST_MAGIC_SIZE` (コマンド) | 大きさ | `sizeof(BURST_MAGIC) - 1U`。終端を除く識別子の長さ (通信データの形式) | `app/porter/prod/src/cmd/porter-test/porter-test.c:101` |
| `ARGPARSER_LONG_NAME_MIN_LENGTH` (ファイル内) | 長さの下限 | `sizeof(接頭辞)`。終端の 1 byte 分を「接頭辞の後ろの 1 文字」として使う | `app/cplat/prod/libsrc/cplat/argparser/argparser.c:56` |

## 終端の扱いを手で調整している箇所

Table: 製品コードと framework の、終端や余白を式で足している文字配列の宣言 (19 件)

| 場所 | 宣言 |
| --- | --- |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c:311` | `char suffix[(sizeof(size_t) * 3U) + 3U]` |
| `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c:262` | `WCHAR computer[MAX_COMPUTERNAME_LENGTH + 1U]` |
| `app/cplat/prod/libsrc/cplat/account/account_windows.c:175` | `WCHAR full_name[(ACCOUNT_WINDOWS_NAME_CHARS * 2U) + 1U]` |
| `app/cplat/prod/libsrc/cplat/crt/stdio_temp.c:83` | `char pfx_buf[(CPLAT_TEMP_PREFIX_MAX * CPLAT_UTF8_MAX_BYTES) + 1u]` |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:1128` | `char token[CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U]` |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:1379` | `char token[CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U]` |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:1650` | `char random_hex[(CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES * 2U) + 1U]` |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c:479` | `char lib_with_ext[CONFIGURED_NAME_LIMIT + (sizeof(k_module_ext) - 1u) + 1u]` |
| `app/cplat/prod/libsrc/cplat/service/service_linux.c:384` | `char exec_start_line[CPLAT_SERVICE_EXEC_PATH_MAX + 512U]` |
| `app/cplat/prod/libsrc/cplat/session/session_linux.c:493` | `char bus_path[SESSION_LINUX_RUNTIME_DIR_SIZE + 16U]` |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c:524` | `char timestamp_text[TRACE_FILE_TS_LEN + 1]` |
| `app/cplat/prod/libsrc/cplat/win32/file_api.c:271` | `wchar_t wvolume[MAX_PATH + 1]` |
| `app/cplat/prod/libsrc/cplat/win32/file_api.c:272` | `wchar_t wfs[MAX_PATH + 1]` |
| `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c:65` | `char sddl_text[CPLAT_ACCOUNT_ID_TEXT_SIZE + 64U]` |
| `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c:66` | `wchar_t sddl[CPLAT_ACCOUNT_ID_TEXT_SIZE + 64U]` |
| `app/cplat/prod/src/cmd/bench-io/bench_report.c:358` | `char fs_name[MAX_PATH + 1]` |
| `app/porter/prod/src/cmd/porter-test/porter-test.c:980` | `char buf[POTR_MAX_PAYLOAD + 1]` |
| `app/porter/prod/src/cmd/porter-test/porter-test.c:1022` | `char states[POTR_MAX_PATH * PATH_STATE_ENTRY_MAX_BYTES + 1U]` |
| `framework/testfw/libsrc/test_com/testPort_windows.cc:211` | `wchar_t dir[MAX_PATH + 1]` |

このうち `MAX_PATH + 1` の 4 件と `MAX_COMPUTERNAME_LENGTH + 1U` の 1 件は、OS の API の仕様に合わせた大きさです。`POTR_MAX_PAYLOAD + 1` は、受信したバイト列の後ろに終端を足して表示するための大きさです。

Table: 終端に関わる式の出現数 (コメントの行を除く行の数。出現の多い対象だけを示す)

| 対象 | `sizeof(...) - 1` | うち文字列リテラルの `sizeof` | `strlen(...) + 1` | 大文字の定数 `+ 1` | 大文字の定数 `- 1` | `strncpy` 系 |
| --- | --- | --- | --- | --- | --- | --- |
| app/cplat (製品) | 40 | 5 | 23 | 38 | 16 | 5 |
| app/cplat (テスト) | 119 | 0 | 21 | 34 | 16 | 40 |
| app/porter (製品) | 14 | 1 | 1 | 7 | 12 | 0 |
| app/porter (テスト) | 3 | 0 | 0 | 27 | 18 | 0 |
| app/struct-meta (製品) | 24 | 20 | 1 | 0 | 1 | 0 |
| app/struct-meta (テスト) | 6 | 0 | 2 | 0 | 0 | 0 |
| app/string-catalog-sample (製品とテスト) | 1 | 0 | 0 | 1 | 1 | 0 |
| framework/testfw | 5 | 0 | 0 | 11 | 1 | 0 |
| framework/docsfw | 0 | 0 | 0 | 6 | 0 | 0 |

「大文字の定数 `+ 1`」と「大文字の定数 `- 1`」は、個数や 2 のべき乗の検査など、文字列に関係しない式を含みます。製品コードの「大文字の定数 `- 1`」のうち、文字列の容量から本文の上限を求めている式は次の 5 件です。

- `CPLAT_DLLMAIN_DEBUG_TRUNCATE_MAX` の定義 (`CPLAT_DLLMAIN_DEBUG_BUF_LEN - CPLAT_DLLMAIN_TRUNCATE_SUFFIX_LEN - 1U`)
- `CPLAT_IPC_INTERNAL_ABSTRACT_NAME_MAX` の定義 (`CPLAT_IPC_INTERNAL_UNIX_PATH_MAX - 1U`)
- `MAX_BODY` の定義 (`CPLAT_TRACER_MESSAGE_MAX_BYTES - 1U`)
- `app/cplat/prod/libsrc/cplat/service/service_linux.c:101` の `static_assert` (`SVC_NAME_BUFFER_SIZE - 1U`)
- `TCPSERVER_WORKER_ARGS_UTF8_CAP` の定義 (`TCPSERVER_PIPE_NAME_SIZE - 1U`)

### 書式の幅と容量の関係

製品コードの書式文字列で、幅を付けた `%s` は 9 行あります。すべて `printf` 系の表示の桁そろえ (`%-8s`、`%-40s` など) で、格納先の容量とは関係しません。  
製品コードには、文字列を読み取る `scanf` 系の呼び出しがありません。`cplat_sscanf` の呼び出しは 1 か所 (`app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:535`) で、16 進数だけを読み取ります。  
書式の幅と配列の容量を 2 か所で管理している箇所は、製品コードでは見つかりませんでした。

### 要素数を直値で書いた文字配列

製品コードと framework には、要素数を直値で書いた `char`、`wchar_t` の配列の宣言が 63 件あります (テストを除く)。内訳は、パディングと予約領域が 16 件、ポインターの配列、バイトの配列、初期化子のデータが 8 件、文字列や作業領域が 39 件です。  
文字列や作業領域の 39 件は、`app/cplat` に 14 件、`app/porter` に 10 件、`app/process-orchestration-sample` に 5 件、`app/struct-meta` のサンプルに 4 件、`framework/testfw` に 6 件あります (例: `char start_limit_section[128]`、`char key_buf[32]`、`char instance_name[64]`)。  
現行の R5 は、配列の要素数へ意味を持つ数値を直接書くことを禁じています。framework は R5 の対象外です。

## 公開ヘッダー、構造体、通信データとの関係

Table: 構造体のメンバーの大きさに使われる、文字列に関わる定数

| 定数 | 構造体 | 構造体の範囲 | 補足 |
| --- | --- | --- | --- |
| `POTR_MAX_ADDR_LEN` | `potr_service_def` の `multicast_group`、`broadcast_addr`、`src_addr`、`dst_addr` | 公開 | 定数の値を変えると構造体の大きさが変わる |
| `CPLAT_SESSION_ID_TEXT_SIZE` | `cplat_session_id` の `text` | 公開 | |
| `CPLAT_STRING_CATALOG_TEXT_MAX` | `cplat/string_catalog/string_catalog.h:145` の `text` | 公開 | 生成器のひな形にも現れる |
| `STRUCT_META_DIAGNOSTIC_MESSAGE_SIZE` | `struct_meta/parse/parse.h:39` の `message` | 公開 | |
| `CPLAT_IPC_INTERNAL_RESOLVED_ADDR_MAX` | `ipc_transport.h` の `address`、`parent_dir` | 内部共有 | |
| `BENCH_ENV_TEXT_SIZE`、`LANGUAGE_TAG_LANG_SIZE`、`POTR_AUTH_PEM_LABEL_MAX`、`POTR_AUTH_PEM_LINE_CAP` など | ファイルの中の構造体 | ファイル内、コマンド | 一覧の「補足」の列を参照 |

通信、ファイル、共有メモリの形式に入る定数 (外部形式の長さ 77 件) に、終端 NUL を含む文字列の大きさはありません。porter のパケットと cplat の IPC のフレームは、長さを数値の欄で持つバイト列です。  
例外は、条件式フィルターの行幅 (`CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MIN`、`_MAX` と、利用側の `FILTER_SAMPLE_LINE_WIDTH`、テストの `kLineWidth`) です。行幅は終端を含む 1 行の領域のバイト数で、プロセス間で共有するフィルター オブジェクトの形式 (ヘッダーの `line_width`) にも入ります。

生成器のひな形に現れる定数は、`app/cplat/bin_internal/string_catalog_gen.py:1678` の `char text[CPLAT_STRING_CATALOG_TEXT_MAX];` の 1 件です。`app/struct-meta` の生成器 (`struct_meta_gen_emit.c`) が出力するコードには、大きさの定数と文字配列の宣言がありません。

## 現行の規範と実態のずれ

Table: コーディング規範の記載と、調査で分かった実態

| 規範の記載 | 実態 |
| --- | --- |
| R6 は、固定の書式の結果を収める公開 API について、終端を含む [byte] の定数を公開すると定める。定数の名前の付け方は定めない | R6 に当たる定数は `_BUFFER_SIZE` と `_TEXT_SIZE` が中心で、`CPLAT_IPV4_ADDR_STRLEN`、`CPLAT_HOST_NAME_MAX`、`CPLAT_UI_LANGUAGE_TAG_MAX` のように別の末尾もある |
| R6 の対象は固定の書式の出力領域だけ。それ以外の文字配列の容量、本文の長さ、許容の上限の名前は、どの規範にもない | 終端を含む容量を表す末尾が 12 通りある (集計の表を参照) |
| R4 は、単位を名前の接尾辞 (`_BYTES` など) またはコメントで示すと定める。終端を含むかどうかを示す方法は定めない | 終端の扱いをコメントに書いた定義と、書いていない定義が混在する (例: `CPLAT_SESSION_ID_TEXT_SIZE`、`CPLAT_IPC_INTERNAL_RESOLVED_ADDR_MAX` は記載なし) |
| R5 は、終端の 1 [byte] を直値で書くことを例外として認める | `N + 1U` の宣言と `N - 1U` の式が残り、容量と本文の上限のどちらが定数かを使用箇所ごとに読み取る必要がある。終端の 1 byte に名前を付けた例もある (`CPLAT_PROCESS_ARGUMENT_NUL_BYTES`) |
| R5 は、配列の要素数へ意味を持つ数値を直接書かないと定める | 文字列や作業領域の配列で、要素数が直値の宣言が製品コードに 33 件ある |
| マクロの命名の節の例は `SAMPLE_PATH_MAX 260` | `_MAX` を終端込みの容量に使う例になっている。cplat の規範も `PLATFORM_PATH_MAX` (要素数) と `PLATFORM_PATH_UTF8_MAX` ([byte]) を定める |
| 出力引数の節は、容量を表す引数を `{name}_size`、変換の書き込み先を `dest` と `dest_size` と定める | 引数の名前は `_size` で終端を含む容量を表す。定数の `_SIZE` と同じ語になる |
| 適用範囲は各 app の製品コード。テスト、framework、生成されたコード、生成器のひな形は対象外 | 生成器のひな形 (`string_catalog_gen.py`) は公開定数を参照するため、定数の名前を変えると影響を受ける |

## 世間の事例

Linux の値は、手元の `/usr/include` (glibc と Linux のヘッダー) で確かめました。Windows の値は手元で確かめられないため、Microsoft Learn の公開文書と、第一者のコードの `static_assert` の記載によります。

Table: C 標準、POSIX、Linux、Windows の大きさの定数と、終端の扱い

| 定数や関数 | 値 (手元) | 終端 NUL | 補足 |
| --- | --- | --- | --- |
| `sizeof` (C 標準) | - | 含む | `sizeof("abc")` は 4 |
| `strlen` (C 標準) | - | 含まない | `strlen("abc")` は 3 |
| `snprintf(buf, size, ...)` の `size` (C 標準) | - | 含む | 戻り値は終端を含まない長さ |
| `strcpy_s(dest, destsz, src)` (C11 附属書 K、Windows の CRT) | - | 含む | |
| `L_tmpnam`、`L_ctermid` (C 標準、POSIX) | 20、9 | 含む | 配列の宣言に使う大きさ |
| `FILENAME_MAX` (C 標準) | 4096 | 含む | 配列の宣言に使う大きさ |
| `BUFSIZ` (C 標準) | 8192 | 対象外 | バイト列の大きさ |
| `MB_LEN_MAX` (C 標準) | 16 | 含まない | 1 文字の最大のバイト数 |
| `PATH_MAX` (POSIX) | 4096 | 含む | ヘッダーのコメントは「including nul」 |
| `NAME_MAX` (POSIX) | 255 | 含まない | `struct dirent` の `d_name` は `char[256]` |
| `HOST_NAME_MAX` (POSIX) | 64 | 含まない | `gethostname` には `HOST_NAME_MAX + 1` の領域を渡す |
| `LOGIN_NAME_MAX`、`TTY_NAME_MAX` (POSIX) | 256、32 | 含む | `HOST_NAME_MAX` と同じ `_MAX` で扱いが逆 |
| `INET_ADDRSTRLEN`、`INET6_ADDRSTRLEN` (POSIX) | 16、46 | 含む | 名前は `STRLEN` だが `strlen` の数え方ではない |
| `NI_MAXHOST`、`NI_MAXSERV` (glibc) | 1025、32 | 含む | |
| `IFNAMSIZ`、`IF_NAMESIZE` (POSIX、Linux) | 16 | 含む | |
| `UNIX_PATH_MAX`、`sun_path` (Linux) | 108 | 含む (終端なしでも使える) | |
| `_UTSNAME_LENGTH` (glibc) | 65 | 含む | `struct utsname` の各メンバーの大きさ。名前は LENGTH |
| `MAXHOSTNAMELEN` (BSD 由来) | 64 | 含まない | |
| `UT_NAMESIZE`、`UT_LINESIZE` (glibc) | 32、32 | 終端なしの場合がある | 固定長の欄 |
| `MAX_PATH`、`_MAX_PATH` (Windows) | 260 | 含む | |
| `MAX_COMPUTERNAME_LENGTH` (Windows) | 15 | 含まない | 第一者のコードも `MAX_COMPUTERNAME_LENGTH + 1U` で宣言 |
| `UNLEN` (Windows) | 256 | 含まない | |
| `DNS_MAX_NAME_BUFFER_LENGTH` (Windows) | 256 | 含む | `CPLAT_HOST_NAME_MAX` の値の根拠 |
| `LOCALE_NAME_MAX_LENGTH` (Windows) | 85 | 含む | `CPLAT_UI_LANGUAGE_TAG_MAX` の値の根拠 |
| `_countof` (Windows の CRT) | - | 含む | 配列の要素数。`wchar_t` の配列ではバイト数と異なる |

この表から分かることは、次の 3 点です。

- C 標準の言語と関数は、`size` を「終端を含む領域の大きさ」、`len` (`strlen`) を「終端を含まない長さ」として一貫して使います。
- OS の定数の `_MAX`、`_LEN`、`LENGTH`、`STRLEN` は、終端を含むものと含まないものが混在します。名前の末尾から終端の扱いを判断できません。
- `SIZ`、`SIZE` を名前に持つ定数は、文字列では終端を含む領域の大きさを表します。

## 全件の一覧

### app/cplat

Table: app/cplat の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `CPLAT_ACCOUNT_ID_VALUE_SIZE` | `prod/include/cplat/account/account.h:56` | `68U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 2 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_ACCOUNT_ID_TEXT_SIZE` | `prod/include/cplat/account/account.h:59` | `192U` | 公開 | 配列の容量 | 含む | `char[N]` 29、`char[N を含む式]` 1、`wchar_t[N を含む式]` 1 | 一致 | - |
| `CPLAT_ACCOUNT_NAME_SIZE` | `prod/include/cplat/account/account.h:62` | `1540U` | 公開 | 配列の容量 | 含む | `char[N]` 23 | 一致 | - |
| `CPLAT_UTF8_MAX_BYTES` | `prod/include/cplat/base/char_code.h:82` | `4U` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N + 1]` 1、`unsigned char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列。構造体のメンバーの大きさ (内部共有) |
| `CPLAT_UTF8_MAX_CONT_BYTES` | `prod/include/cplat/base/char_code.h:85` | `3U` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CPLAT_DLLMAIN_SYSLOG_BUF_SIZE` | `prod/include/cplat/base/shared_lib_lifecycle.h:88` | `512U` | 公開 | 配列の容量 | 含む | `char[N]` 1 | 一致 | 送信するデータグラムの領域。末尾は NUL ではなく改行 |
| `CPLAT_DLLMAIN_DEBUG_BUF_LEN` | `prod/include/cplat/base/shared_lib_lifecycle.h:158` | `1024U` | 公開 | 配列の容量 | 含む | `wchar_t[N]` 1 | 食い違い (名前は長さ) | 単位は wchar_t の要素数 |
| `CPLAT_DLLMAIN_TRUNCATE_SUFFIX_LEN` | `prod/include/cplat/base/shared_lib_lifecycle.h:164` | `((sizeof(CPLAT_DLLMAIN_TRUNCATE_SUFFIX) / sizeof(wchar_t)) - 1U)` | 公開 | 本文の長さ | 含まない | - | 一致 | - |
| `CPLAT_DLLMAIN_DEBUG_TRUNCATE_MAX` | `prod/include/cplat/base/shared_lib_lifecycle.h:167` | `(CPLAT_DLLMAIN_DEBUG_BUF_LEN - CPLAT_DLLMAIN_TRUNCATE_SUFFIX_LEN - 1U)` | 公開 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_DLLMAIN_SURROGATE_WCHAR_COUNT` | `prod/include/cplat/base/shared_lib_lifecycle.h:170` | `2` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_LOCAL_TIME_RFC3339_BUFFER_SIZE` | `prod/include/cplat/clock/local_time.h:43` | `40U` | 公開 | 配列の容量 | 含む | `char[N]` 3 | 一致 | - |
| `CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` | `prod/include/cplat/clock/utc_time.h:41` | `32U` | 公開 | 配列の容量 | 含む | `char[N]` 4 | 一致 | - |
| `CPLAT_COMPRESS_HEADER_SIZE` | `prod/include/cplat/compress/compress.h:46` | `8U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 13 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_COMPRESS_MAX_UNCOMPRESSED_SIZE` | `prod/include/cplat/compress/compress.h:51` | `UINT32_MAX` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `PLATFORM_PATH_MAX` | `prod/include/cplat/crt/path.h:71` | `4096 / PATH_MAX / MAX_PATH` | 公開 | 配列の容量 | 含む | `char[N]` 151、`wchar_t[N]` 1、`char[N を含む式]` 1 | 曖昧 (名前は上限) | 単位は wchar_t の要素数。OS の PATH_MAX、MAX_PATH と同じく終端を含む |
| `PLATFORM_PATH_UTF8_MAX` | `prod/include/cplat/crt/path.h:80` | `4096U / (PATH_MAX * 1U) / (MAX_PATH * 3U)` | 公開 | 配列の容量 | 含む | `char[N]` 18 | 曖昧 (名前は上限) | OS の PATH_MAX、MAX_PATH と同じく終端を含む |
| `PLATFORM_LONG_PATH_MAX` | `prod/include/cplat/crt/path.h:91` | `32768 / PATH_MAX` | 公開 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | OS の PATH_MAX、MAX_PATH と同じく終端を含む |
| `PLATFORM_LONG_PATH_UTF8_MAX` | `prod/include/cplat/crt/path.h:102` | `4096U / (PATH_MAX * 1U) / (PLATFORM_LONG_PATH_MAX * 3U)` | 公開 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | OS の PATH_MAX、MAX_PATH と同じく終端を含む |
| `CPLAT_LINE_BUFFER_MAX_BYTES_DEFAULT` | `prod/include/cplat/crt/stdio.h:94` | `4096U` | 公開 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | - |
| `CPLAT_CTIME_BUFFER_SIZE` | `prod/include/cplat/crt/time.h:39` | `32U` | 公開 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `CPLAT_CRYPTO_KEY_SIZE` | `prod/include/cplat/crypto/crypto.h:55` | `32U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 16 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_CRYPTO_NONCE_SIZE` | `prod/include/cplat/crypto/crypto.h:56` | `12U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 5 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_CRYPTO_TAG_SIZE` | `prod/include/cplat/crypto/crypto.h:57` | `16U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 6 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_CRYPTO_RANDOM_MAX_BYTES` | `prod/include/cplat/crypto/random.h:41` | `((size_t)INT_MAX)` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CPLAT_HASHTABLE_VALUE_ALIGN_MAX` | `prod/include/cplat/hashtable/hashtable.h:149` | `16U` | 公開 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `CPLAT_IPC_DEFAULT_MAX_PAYLOAD_SIZE` | `prod/include/cplat/ipc/ipc.h:57` | `(1024U * 1024U)` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CPLAT_IPC_DEFAULT_WORKER_COUNT` | `prod/include/cplat/ipc/ipc.h:60` | `4U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_IPC_DEFAULT_MAX_CONNECTIONS` | `prod/include/cplat/ipc/ipc.h:63` | `128U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_IPC_MAX_HANDLERS` | `prod/include/cplat/ipc/ipc.h:75` | `64U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `CPLAT_UI_LANGUAGE_TAG_MAX` | `prod/include/cplat/locale/ui_language.h:42` | `85U` | 公開 | 配列の容量 | 含む | `char[N]` 33 | 曖昧 (名前は上限) | Windows の終端込みの定数に合わせた値。POSIX の HOST_NAME_MAX は終端を含まない |
| `CPLAT_IPV4_ADDR_STRLEN` | `prod/include/cplat/net/endpoint.h:44` | `16U` | 公開 | 配列の容量 | 含む | `char[N]` 7 | 食い違い (名前は長さ) | POSIX の INET_ADDRSTRLEN と同じ流儀 (終端を含む) |
| `CPLAT_SOCKET_MULTICAST_TTL_MAX` | `prod/include/cplat/net/socket.h:51` | `255U` | 公開 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `CPLAT_SOCKET_WAIT_MAX` | `prod/include/cplat/net/socket.h:54` | `16U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `CPLAT_SOCKET_WATCH_WAIT_MAX` | `prod/include/cplat/net/socket.h:57` | `CPLAT_SOCKET_WAIT_MAX` | 公開 | 文字列以外 (個数) | 対象外 | `unsigned char[N]` 1、ほかの型の配列 4 | - | - |
| `CPLAT_SOCKET_MAX_TRANSFER` | `prod/include/cplat/net/socket.h:60` | `((size_t)INT_MAX)` | 公開 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `CPLAT_SOCKET_SENDTO_MULTI_MAX` | `prod/include/cplat/net/socket.h:63` | `64U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 3 | - | - |
| `CPLAT_REGEX_MAX_LENGTH` | `prod/include/cplat/regex/regex.h:57` | `(1024U * 1024U)` | 公開 | 許容の上限 | 含まない | - | 一致 | - |
| `CPLAT_ELEVATED_PROCESS_RESULT_MESSAGE_SIZE` | `prod/include/cplat/runtime/elevated_process.h:34` | `4096U` | 公開 | 配列の容量 | 含む | - | 一致 | - |
| `CPLAT_HOST_NAME_MAX` | `prod/include/cplat/runtime/host.h:39` | `256U` | 公開 | 配列の容量 | 含む | `char[N]` 10、`wchar_t[N]` 1 | 曖昧 (名前は上限) | 単位は wchar_t の要素数。Windows の終端込みの定数に合わせた値。POSIX の HOST_NAME_MAX は終端を含まない |
| `CPLAT_SYM_LOADER_NAME_MAX` | `prod/include/cplat/runtime/sym_loader.h:81` | `256U` | 公開 | 配列の容量 | 含む | `char[N]` 1、`char[N を含む式]` 1 | 曖昧 (名前は上限) | 解決できる名前の上限は別の定数 CONFIGURED_NAME_LIMIT (255、終端なし) |
| `CPLAT_SESSION_ID_TEXT_SIZE` | `prod/include/cplat/session/session_id.h:45` | `64U` | 公開 | 配列の容量 | 含む | `char[N]` 1 | 一致 | 構造体のメンバーの大きさ (公開) |
| `CPLAT_STRING_CATALOG_ARGUMENT_MAX` | `prod/include/cplat/string_catalog/argument.h:140` | `50U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 6 | - | - |
| `CPLAT_STRING_CATALOG_TEXT_MAX` | `prod/include/cplat/string_catalog/catalog.h:146` | `512U` | 公開 | 配列の容量 | 含む | `char[N]` 36 | 曖昧 (名前は上限) | 構造体のメンバーの大きさ (ファイル内)。生成器 string_catalog_gen.py のひな形にも現れる。推奨の容量で、ライブラリの上限ではない |
| `CPLAT_STRING_CATALOG_FILTER_LINE_MAX` | `prod/include/cplat/string_catalog/filter.h:65` | `1024U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX` | `prod/include/cplat/string_catalog/filter.h:71` | `1024U` | 公開 | 配列の容量 | 含む | `char[N を含む式]` 1、`unsigned char[N]` 2、`uint8_t[N]` 2、ほかの型の配列 6 | 曖昧 (名前は上限) | 行幅 (終端を含む 1 行の領域) に指定できる値の上限と下限。共有するイメージの形式にも入る。構造体のメンバーの大きさ (ファイル内) |
| `CPLAT_STRING_CATALOG_FILTER_PREDICATE_MAX` | `prod/include/cplat/string_catalog/filter.h:78` | `32U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_STRING_CATALOG_FILTER_NESTING_MAX` | `prod/include/cplat/string_catalog/filter.h:81` | `16U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_STRING_CATALOG_FILTER_ARGUMENT_REFERENCE_MAX` | `prod/include/cplat/string_catalog/filter.h:84` | `8U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 3 | - | - |
| `CPLAT_STRING_CATALOG_FILTER_IDENTIFIER_REFERENCE_MAX` | `prod/include/cplat/string_catalog/filter.h:87` | `16U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `CPLAT_STRING_CATALOG_FILTER_PATTERN_REFERENCE_MAX` | `prod/include/cplat/string_catalog/filter.h:90` | `4U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_STRING_CATALOG_FILTER_PATTERN_SUBJECT_MAX` | `prod/include/cplat/string_catalog/filter.h:99` | `512U` | 公開 | 許容の上限 | 含まない | `char[N を含む式]` 1 | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_STRING_CATALOG_FILTER_HEADER_SIZE` | `prod/include/cplat/string_catalog/filter.h:102` | `64U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_STRING_CATALOG_FILTER_RECORD_HEADER_SIZE` | `prod/include/cplat/string_catalog/filter.h:105` | `16U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_STRING_CATALOG_FILTER_INSTRUCTION_SIZE` | `prod/include/cplat/string_catalog/filter.h:108` | `8U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_STRING_CATALOG_FILTER_SOURCE_HEADER_SIZE` | `prod/include/cplat/string_catalog/filter.h:137` | `64U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_STRING_CATALOG_LANGUAGE_COUNT` | `prod/include/cplat/string_catalog/language.h:56` | `3` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `CPLAT_EVENTLOG_LEVEL_COUNT` | `prod/include/cplat/trace/eventlog.h:44` | `6U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_TRACE_FILE_SINK_DEFAULT_MAX_BYTES` | `prod/include/cplat/trace/trace_file.h:48` | `((size_t)(1 * 1024 * 1024))` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CPLAT_TRACER_MESSAGE_MAX_BYTES` | `prod/include/cplat/trace/tracer.h:135` | `1024U` | 公開 | 配列の容量 | 含む | `char[N]` 4 | 曖昧 (名前は上限) | 本文の上限は MAX_BODY (この値 - 1) |
| `CPLAT_TRACER_HEX_MAX_DATA_BYTES` | `prod/include/cplat/trace/tracer.h:146` | `(CPLAT_TRACER_MESSAGE_MAX_BYTES / 3U)` | 公開 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_CONSOLE_ATTACH_MAX_ATTEMPTS` | `prod/include_internal/cplat/console/console_internal.h:76` | `100` | 内部共有 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_INTERNAL_TEMP_FILE_PREFIX_MAX` | `prod/include_internal/cplat/crt/temp_file_internal.h:35` | `3U` | 内部共有 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_INTERNAL_TEMP_FILE_ATTEMPT_MAX` | `prod/include_internal/cplat/crt/temp_file_internal.h:38` | `16` | 内部共有 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_PROMPT_EDIT_CAPACITY_MIN_BYTES` | `prod/include_internal/cplat/prompt/prompt_edit.h:25` | `2U` | 内部共有 | 配列の容量 | 含む | - | 別の語 (BYTES) | - |
| `CPLAT_SERVICE_EXEC_PATH_MAX` | `prod/include_internal/cplat/service/service_internal.h:28` | `4096U` | 内部共有 | 配列の容量 | 含む | `char[N]` 2、`char[N を含む式]` 3 | 曖昧 (名前は上限) | - |
| `CPLAT_INTERPROCESS_SYNC_DESCRIPTOR_HEADER_SIZE` | `prod/include_internal/cplat/sync/sync_descriptor.h:36` | `20U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_INTERNAL_TRACE_TIMESTAMP_FRACTIONAL_DIGITS` | `prod/include_internal/cplat/trace/trace_common.h:21` | `((int)(sizeof(CPLAT_INTERNAL_TRACE_TIMESTAMP_FRACTION) - 1U))` | 内部共有 | 本文の長さ | 含まない | - | 別の語 (DIGITS) | - |
| `CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH` | `prod/include_internal/cplat/trace/trace_common.h:23` | `(sizeof(CPLAT_INTERNAL_TRACE_TIMESTAMP_FORMAT) - 1U)` | 内部共有 | 本文の長さ | 含まない | - | 一致 | - |
| `CPLAT_INTERNAL_TRACE_TIMESTAMP_BUFFER_SIZE` | `prod/include_internal/cplat/trace/trace_common.h:24` | `sizeof(CPLAT_INTERNAL_TRACE_TIMESTAMP_FORMAT)` | 内部共有 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `CPLAT_IPC_INTERNAL_FRAME_HEADER_SIZE` | `prod/include_internal/cplat_ipc/ipc_protocol.h:45` | `32U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 10 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_IPC_INTERNAL_FRAME_PREFIX_SIZE` | `prod/include_internal/cplat_ipc/ipc_protocol.h:48` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 2 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CPLAT_IPC_INTERNAL_UNIX_PATH_MAX` | `prod/include_internal/cplat_ipc/ipc_transport.h:26` | `108U` | 内部共有 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | - |
| `CPLAT_IPC_INTERNAL_ABSTRACT_NAME_MAX` | `prod/include_internal/cplat_ipc/ipc_transport.h:29` | `(CPLAT_IPC_INTERNAL_UNIX_PATH_MAX - 1U)` | 内部共有 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_IPC_INTERNAL_RESOLVED_ADDR_MAX` | `prod/include_internal/cplat_ipc/ipc_transport.h:32` | `512U` | 内部共有 | 配列の容量 | 含む | `char[N]` 7、`wchar_t[N]` 1 | 曖昧 (名前は上限) | 単位は wchar_t の要素数。構造体のメンバーの大きさ (ファイル内、内部共有) |
| `CRT_WMODES_CAPACITY` | `prod/libsrc/cplat/crt/crt.h:33` | `(64U)` | モジュール内 | 配列の容量 | 含む | `wchar_t[N]` 3 | 別の語 (CAPACITY) | 単位は wchar_t の要素数 |
| `STRING_CATALOG_FILTER_CONSTANT_HEADER_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter.h:52` | `8U` | モジュール内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `STRING_CATALOG_FILTER_CONSTANT_NUMBER_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter.h:55` | `8U` | モジュール内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `STRING_CATALOG_FILTER_CONSTANT_ALIGNMENT` | `prod/libsrc/cplat/string_catalog/filter/filter.h:58` | `8U` | モジュール内 | 文字列以外 (値の範囲など) | 対象外 | `char[N を含む式]` 1 | - | 構造体のメンバーの大きさ (ファイル内) |
| `STRING_CATALOG_FILTER_BETWEEN_OPERAND_COUNT` | `prod/libsrc/cplat/string_catalog/filter/filter.h:74` | `2U` | モジュール内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `STRING_CATALOG_FILTER_BINARY_OPERAND_COUNT` | `prod/libsrc/cplat/string_catalog/filter/filter.h:77` | `2U` | モジュール内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `STRING_CATALOG_FILTER_CONSTANT_BYTES_PER_WIDTH` | `prod/libsrc/cplat/string_catalog/filter/filter.h:80` | `CPLAT_STRING_CATALOG_FILTER_CONSTANT_AREA_SCALE` | モジュール内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `ACCOUNT_SID_HEADER_SIZE` | `prod/libsrc/cplat/account/account_id.c:35` | `8U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `ACCOUNT_SID_SUB_AUTHORITY_SIZE` | `prod/libsrc/cplat/account/account_id.c:38` | `4U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `ACCOUNT_SID_SUB_AUTHORITY_MAX` | `prod/libsrc/cplat/account/account_id.c:41` | `15U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `ACCOUNT_NUMBER_SIZE` | `prod/libsrc/cplat/account/account_id.c:44` | `4U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `ACCOUNT_SID_AUTHORITY_HEX_DIGITS` | `prod/libsrc/cplat/account/account_id.c:47` | `12U` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (DIGITS) | - |
| `ACCOUNT_LINUX_BUFFER_INITIAL_SIZE` | `prod/libsrc/cplat/account/account_linux.c:33` | `1024U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `ACCOUNT_LINUX_BUFFER_MAX_SIZE` | `prod/libsrc/cplat/account/account_linux.c:36` | `65536U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `ACCOUNT_LSA_NAME_CHARS` | `prod/libsrc/cplat/account/account_lsa_windows.c:50` | `257U` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 2 | 別の語 (CHARS) | 単位は wchar_t の要素数 |
| `ACCOUNT_LSA_MAX_STRING_CHARS` | `prod/libsrc/cplat/account/account_lsa_windows.c:53` | `32767U` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | 単位は wchar_t の要素数 |
| `ACCOUNT_TOKEN_LINUX_BUFFER_INITIAL_SIZE` | `prod/libsrc/cplat/account/account_token_linux.c:35` | `1024U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `ACCOUNT_TOKEN_LINUX_BUFFER_MAX_SIZE` | `prod/libsrc/cplat/account/account_token_linux.c:38` | `65536U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `ACCOUNT_TOKEN_LINUX_GROUPS_INITIAL_COUNT` | `prod/libsrc/cplat/account/account_token_linux.c:41` | `32` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `ACCOUNT_TOKEN_LINUX_GROUPS_MAX_COUNT` | `prod/libsrc/cplat/account/account_token_linux.c:44` | `65536` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `ACCOUNT_WINDOWS_NAME_CHARS` | `prod/libsrc/cplat/account/account_windows.c:33` | `257U` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 3、`wchar_t[N + 1]` 1 | 別の語 (CHARS) | 単位は wchar_t の要素数 |
| `ARGPARSER_INITIAL_CAPACITY` | `prod/libsrc/cplat/argparser/argparser.c:31` | `(8U)` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `ARGPARSER_USAGE_SHORT_NAME_WIDTH` | `prod/libsrc/cplat/argparser/argparser.c:44` | `(4U)` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (WIDTH) | - |
| `ARGPARSER_SHORT_NAME_LENGTH` | `prod/libsrc/cplat/argparser/argparser.c:47` | `(2U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `ARGPARSER_LONG_PREFIX_LENGTH` | `prod/libsrc/cplat/argparser/argparser.c:53` | `(sizeof(s_long_option_prefix) - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `ARGPARSER_LONG_NAME_MIN_LENGTH` | `prod/libsrc/cplat/argparser/argparser.c:56` | `(sizeof(s_long_option_prefix))` | ファイル内 | 許容の上限 | 含まない | - | 一致 | 下限。sizeof (接頭辞) の終端 1 byte 分を「接頭辞の後ろの 1 文字」として使う |
| `ARGPARSER_ERROR_MESSAGE_BYTES` | `prod/libsrc/cplat/argparser/argparser.c:64` | `(512U)` | ファイル内 | 配列の容量 | 含む | `char[N]` 2 | 別の語 (BYTES) | - |
| `CLOCK_TZ_MAX_FILE_SIZE` | `prod/libsrc/cplat/clock/clock_local_rules_linux.c:28` | `(16U * 1024U * 1024U)` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CLOCK_TZ_MAX_TRANSITIONS` | `prod/libsrc/cplat/clock/clock_local_rules_linux.c:29` | `(1U * 1024U * 1024U)` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CLOCK_TZ_MAX_NAME_SIZE` | `prod/libsrc/cplat/clock/clock_local_rules_linux.c:30` | `4096U` | ファイル内 | 配列の容量 | 含む | `char[N]` 3、`char[N を含む式]` 1 | 一致 | - |
| `CLOCK_WINDOWS_RULE_YEAR_COUNT` | `prod/libsrc/cplat/clock/clock_local_rules_windows.c:29` | `(3U)` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `CONSOLE_DIAG_ENV_VALUE_BYTES` | `prod/libsrc/cplat/console/console.c:39` | `(8U)` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BYTES) | - |
| `CONSOLE_DIAG_LINE_BYTES` | `prod/libsrc/cplat/console/console.c:42` | `(1024U)` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BYTES) | - |
| `CONSOLE_DIAG_MESSAGE_BYTES` | `prod/libsrc/cplat/console/console.c:45` | `(896U)` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BYTES) | - |
| `CONSOLE_DIAG_LINE_SUFFIX_BYTES` | `prod/libsrc/cplat/console/console.c:48` | `(2)` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (BYTES) | - |
| `UTIMENS_TIMES_COUNT` | `prod/libsrc/cplat/crt/file_timestamp.c:35` | `(2U)` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `NATIVE_PATH_FULL_ATTEMPT_MAX` | `prod/libsrc/cplat/crt/native_path.c:28` | `3` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `NATIVE_PATH_DRIVE_PREFIX_LEN` | `prod/libsrc/cplat/crt/native_path.c:37` | `4U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `NATIVE_PATH_UNC_PREFIX_LEN` | `prod/libsrc/cplat/crt/native_path.c:40` | `8U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `NATIVE_PATH_UNC_LEAD_LEN` | `prod/libsrc/cplat/crt/native_path.c:43` | `2U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `PATH_PARENT_SEGMENT_LEN` | `prod/libsrc/cplat/crt/path.c:35` | `(2U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `CPLAT_TEMP_PREFIX_MAX` | `prod/libsrc/cplat/crt/stdio_temp.c:43` | `3u` | ファイル内 | 許容の上限 | 含まない | `char[N + 1]` 1 | 曖昧 (終端の扱いが名前に出ない) | - |
| `DRIVE_ROOT_PREFIX_LEN` | `prod/libsrc/cplat/crt/sys_stat.c:36` | `(3U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `UNC_PREFIX_LEN` | `prod/libsrc/cplat/crt/sys_stat.c:39` | `(2U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `EXTENDED_DRIVE_ROOT_LEN` | `prod/libsrc/cplat/crt/sys_stat.c:42` | `(7U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `TEMP_DIR_OS_RESULT_MAX` | `prod/libsrc/cplat/crt/temp_dir_windows.c:34` | `((size_t)MAX_PATH + 1U)` | ファイル内 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | - |
| `TEMP_DIR_FULL_ATTEMPT_MAX` | `prod/libsrc/cplat/crt/temp_dir_windows.c:37` | `3` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `TEMP_DIR_STACK_CAPACITY` | `prod/libsrc/cplat/crt/temp_dir_windows.c:43` | `((size_t)MAX_PATH + 3U)` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 2 | 別の語 (CAPACITY) | 単位は wchar_t の要素数 |
| `TEMP_FILE_RANDOM_BYTES` | `prod/libsrc/cplat/crt/temp_file_windows.c:36` | `8U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `uint8_t[N]` 1 | - | - |
| `TEMP_FILE_RANDOM_CHARS` | `prod/libsrc/cplat/crt/temp_file_windows.c:39` | `(TEMP_FILE_RANDOM_BYTES * 2U)` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (CHARS) | 単位は wchar_t の要素数 |
| `TEMP_FILE_EXTENDED_PREFIX_MAX` | `prod/libsrc/cplat/crt/temp_file_windows.c:42` | `8U` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `UTF8_CONT_MAX` | `prod/libsrc/cplat/crt/utf8.c:28` | `(CPLAT_UTF8_CONT_VALUE \| CPLAT_UTF8_CONT_DATA_MASK)` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `UTF8_ED_SECOND_MAX` | `prod/libsrc/cplat/crt/utf8.c:38` | `(CPLAT_UTF8_CONT_VALUE \| (((CPLAT_UTF16_HIGH_SURROGATE_MIN - 1U) >>...` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `UTF8_F4_SECOND_MAX` | `prod/libsrc/cplat/crt/utf8.c:47` | `(CPLAT_UTF8_CONT_VALUE \| ((CPLAT_UNICODE_CODE_POINT_MAX >> CPLAT_UT...` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `ENVIRONMENT_NAME_COUNT` | `prod/libsrc/cplat/locale/ui_language.c:38` | `((size_t)(sizeof(s_environment_names) / sizeof(s_environment_names[...` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `LANGUAGE_LENGTH_MIN` | `prod/libsrc/cplat/locale/ui_language_tag.c:24` | `2U` | ファイル内 | 許容の上限 | 含まない | - | 一致 | - |
| `LANGUAGE_LENGTH_MAX` | `prod/libsrc/cplat/locale/ui_language_tag.c:27` | `3U` | ファイル内 | 許容の上限 | 含まない | - | 一致 | - |
| `SCRIPT_LENGTH` | `prod/libsrc/cplat/locale/ui_language_tag.c:31` | `4U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `REGION_ALPHA_LENGTH` | `prod/libsrc/cplat/locale/ui_language_tag.c:34` | `2U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `REGION_DIGIT_LENGTH` | `prod/libsrc/cplat/locale/ui_language_tag.c:37` | `3U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `PINNED_PROMPT_HISTORY_CTX_INITIAL_CAPACITY` | `prod/libsrc/cplat/prompt/pinned_prompt.c:49` | `4U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `PINNED_PROMPT_FMT_INITIAL_CAPACITY` | `prod/libsrc/cplat/prompt/pinned_prompt.c:62` | `256U` | ファイル内 | 配列の容量 | 含む | - | 別の語 (CAPACITY) | 動的に拡張する文字列領域の初期の容量 |
| `PROMPT_HISTORY_CTX_INITIAL_CAPACITY` | `prod/libsrc/cplat/prompt/prompt.c:23` | `4U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `PROMPT_FMT_INITIAL_CAPACITY` | `prod/libsrc/cplat/prompt/prompt.c:35` | `256U` | ファイル内 | 配列の容量 | 含む | - | 別の語 (CAPACITY) | 動的に拡張する文字列領域の初期の容量 |
| `PROMPT_EDIT_COMBINING_MARK_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:31` | `0x036FU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_HIRAGANA_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:35` | `0x309FU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_KATAKANA_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:39` | `0x30FFU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_CJK_EXT_A_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:43` | `0x4DBFU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_CJK_UNIFIED_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:47` | `0x9FFFU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_SIP_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:51` | `0x2FFFFU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_CSI_PREFIX_LEN` | `prod/libsrc/cplat/prompt/prompt_edit.c:54` | `2U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `PROMPT_EDIT_CSI_PARAM_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:58` | `0x3FU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_EDIT_CSI_INTER_MAX` | `prod/libsrc/cplat/prompt/prompt_edit.c:62` | `0x2FU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROMPT_LINUX_POLL_FD_COUNT` | `prod/libsrc/cplat/prompt/prompt_linux.c:31` | `2U` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `SURROGATE_HIGH_MAX` | `prod/libsrc/cplat/regex/regex_utf8.cc:36` | `0xDBFFU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `SURROGATE_LOW_MAX` | `prod/libsrc/cplat/regex/regex_utf8.cc:42` | `0xDFFFU` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `CODE_POINT_MAX` | `prod/libsrc/cplat/regex/regex_utf8.cc:48` | `0x10FFFFUL` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `CPLAT_PROCESS_EXTRA_ARGUMENT_SIZE` | `prod/libsrc/cplat/runtime/elevated_process.c:41` | `80U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `CPLAT_PROCESS_PID_DIGITS_MAX` | `prod/libsrc/cplat/runtime/elevated_process.c:44` | `10U` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_PROCESS_HANDLE_DIGITS_MAX` | `prod/libsrc/cplat/runtime/elevated_process.c:47` | `20U` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_PROCESS_ARGUMENT_SPACE_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:50` | `1U` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (BYTES) | - |
| `CPLAT_PROCESS_ARGUMENT_SEPARATOR_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:53` | `1U` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (BYTES) | - |
| `CPLAT_PROCESS_ARGUMENT_NUL_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:56` | `1U` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (BYTES) | 終端 NUL の 1 byte 自体に名前を付けた定数 |
| `CPLAT_PROCESS_HANDOVER_MARGIN_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:59` | `15U` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (BYTES) | - |
| `CPLAT_PROCESS_HANDOVER_EXTRA_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:62` | `(CPLAT_PROCESS_ARGUMENT_SPACE_BYTES + CPLAT_PROCESS_ARGUMENT_SEPARA...` | ファイル内 | 本文の長さ | 含まない | - | 別の語 (BYTES) | - |
| `CPLAT_PROCESS_OUTPUT_CHUNK_SIZE` | `prod/libsrc/cplat/runtime/elevated_process.c:106` | `4096` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:109` | `16U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N + 1]` 1、`uint8_t[N]` 1 | - | - |
| `CPLAT_ELEVATED_PIPE_PID_MAX_DIGITS` | `prod/libsrc/cplat/runtime/elevated_process.c:112` | `10U` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN` | `prod/libsrc/cplat/runtime/elevated_process.c:115` | `(CPLAT_ELEVATED_PIPE_PID_MAX_DIGITS + 1U + (CPLAT_ELEVATED_PIPE_TOK...` | ファイル内 | 許容の上限 | 含まない | `char[N + 1]` 2 | 一致 | - |
| `CPLAT_ELEVATED_PIPE_IN_BUFFER_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:119` | `65536U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CPLAT_ELEVATED_PIPE_OUT_BUFFER_BYTES` | `prod/libsrc/cplat/runtime/elevated_process.c:122` | `0U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CPLAT_ELEVATED_PIPE_MAX_INSTANCES` | `prod/libsrc/cplat/runtime/elevated_process.c:125` | `1U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CPLAT_ELEVATED_PIPE_NAME_API_MAX_CHARS` | `prod/libsrc/cplat/runtime/elevated_process.c:133` | `256U` | ファイル内 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | 単位は wchar_t の要素数 |
| `CPLAT_ELEVATED_PIPE_NAME_CAP` | `prod/libsrc/cplat/runtime/elevated_process.c:136` | `((sizeof(CPLAT_ELEVATED_PIPE_NAME_PREFIX) / sizeof(wchar_t) - 1U) +...` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 4 | 別の語 (CAP) | 単位は wchar_t の要素数 |
| `CPLAT_MEMORY_LOCK_STACK_PREFAULT_CHUNK` | `prod/libsrc/cplat/runtime/memory_lock.c:37` | `4096U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `CPLAT_MEMORY_LOCK_RANGE_INITIAL_CAPACITY` | `prod/libsrc/cplat/runtime/memory_lock.c:46` | `16U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `MODULE_WIN32_EXTENDED_PATH_CAP` | `prod/libsrc/cplat/runtime/module.c:54` | `32768U` | ファイル内 | 配列の容量 | 含む | - | 別の語 (CAP) | - |
| `MODULE_PATH_UTF8_CAP_MAX` | `prod/libsrc/cplat/runtime/module.c:67` | `PLATFORM_PATH_UTF8_MAX / (MODULE_WIN32_EXTENDED_PATH_CAP * 3U)` | ファイル内 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | - |
| `NAME_MAX` | `prod/libsrc/cplat/runtime/process.c:57` | `255` | ファイル内 | 許容の上限 | 含まない | `char[N を含む式]` 1 | 曖昧 (終端の扱いが名前に出ない) | OS のヘッダーにない場合の補完。POSIX の NAME_MAX と同じく終端を含まない |
| `PROCESS_LOGON_COMMAND_LINE_MAX` | `prod/libsrc/cplat/runtime/process.c:84` | `1024U` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `PROCESS_ACCOUNT_NAME_WCHAR_CAP` | `prod/libsrc/cplat/runtime/process.c:87` | `257U` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 2 | 別の語 (CAP) | 単位は wchar_t の要素数 |
| `PROCESS_SYSTEM_DIRECTORY_WCHAR_CAP` | `prod/libsrc/cplat/runtime/process.c:90` | `(MAX_PATH + 1U)` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 1 | 別の語 (CAP) | 単位は wchar_t の要素数 |
| `PROCESS_OUTPUT_CHUNK_SIZE` | `prod/libsrc/cplat/runtime/process.c:106` | `4096U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `PROCESS_OUTPUT_CHANNEL_COUNT` | `prod/libsrc/cplat/runtime/process.c:109` | `2U` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 6 | - | - |
| `CHILD_UINT_TEXT_SIZE` | `prod/libsrc/cplat/runtime/process.c:124` | `16U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `CHILD_EXEC_FAILURE_MESSAGE_SIZE` | `prod/libsrc/cplat/runtime/process.c:127` | `512U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `WIDE_BUFFER_INITIAL_CAPACITY` | `prod/libsrc/cplat/runtime/process.c:133` | `64U` | ファイル内 | 配列の容量 | 含む | - | 別の語 (CAPACITY) | 動的に拡張する文字列領域の初期の容量 |
| `PROCESS_STDIO_COUNT` | `prod/libsrc/cplat/runtime/process.c:139` | `3U` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 4 | - | - |
| `PROCESS_USER_ENV_COUNT` | `prod/libsrc/cplat/runtime/process.c:145` | `4U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CHILD_IDENTITY_FAILURE_MESSAGE_SIZE` | `prod/libsrc/cplat/runtime/process.c:148` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `PROCESS_PRIORITY_SCHED_ATTR_SIZE_VERSION0` | `prod/libsrc/cplat/runtime/process_priority_linux.c:63` | `48U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `PROCESS_PRIORITY_SCHED_ATTR_SIZE_VERSION1` | `prod/libsrc/cplat/runtime/process_priority_linux.c:64` | `56U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `PROCESS_PRIORITY_IOPRIO_LEVEL_MAX` | `prod/libsrc/cplat/runtime/process_priority_linux.c:77` | `7` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `PROCESS_PRIORITY_RT_PRIORITY_MAX` | `prod/libsrc/cplat/runtime/process_priority_linux.c:84` | `99` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `INTERNAL_CLEANUP_MAX` | `prod/libsrc/cplat/runtime/shutdown.c:68` | `16` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `SHUTDOWN_SIGNAL_NUMBER_LIMIT` | `prod/libsrc/cplat/runtime/shutdown.c:78` | `32` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `CONFIG_FILE_MAX` | `prod/libsrc/cplat/runtime/sym_loader_init.c:33` | `((int64_t)(1024 * 1024))` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `CONFIGURED_NAME_LIMIT` | `prod/libsrc/cplat/runtime/sym_loader_resolve.c:41` | `255u` | ファイル内 | 許容の上限 | 含まない | `char[N + 1]` 1 | 曖昧 (終端の扱いが名前に出ない) | - |
| `SYM_LOADER_MIXED_DEFAULT_MIN_COUNT` | `prod/libsrc/cplat/runtime/sym_loader_resolve.c:52` | `2U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `SYSTEMCTL_VERSION_LINE_SIZE` | `prod/libsrc/cplat/service/service_linux.c:47` | `128U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | 構造体のメンバーの大きさ (ファイル内) |
| `SD_NOTIFY_MESSAGE_SIZE` | `prod/libsrc/cplat/service/service_linux.c:50` | `512U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `SVC_NAME_BUFFER_SIZE` | `prod/libsrc/cplat/service/service_linux.c:53` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 2 | 一致 | - |
| `SYSTEMD_UNIT_PATH_SIZE` | `prod/libsrc/cplat/service/service_linux.c:56` | `512U` | ファイル内 | 配列の容量 | 含む | `char[N]` 2 | 一致 | - |
| `UNIT_CONTENT_EXTRA_BYTES` | `prod/libsrc/cplat/service/service_linux.c:59` | `2048U` | ファイル内 | 本文の長さ | 含まない | `char[N を含む式]` 1 | 別の語 (BYTES) | - |
| `SYSTEMD_TIMESPAN_TEXT_SIZE` | `prod/libsrc/cplat/service/service_linux.c:62` | `32U` | ファイル内 | 配列の容量 | 含む | `char[N]` 3 | 一致 | - |
| `ERR_MSG_BUFFER_SIZE` | `prod/libsrc/cplat/service/service_linux.c:65` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 11 | 一致 | - |
| `SVC_INHIBIT_STARTUP_CALL_COUNT` | `prod/libsrc/cplat/service/service_linux_events.c:56` | `2U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `SVC_EVENTS_JOIN_TIMEOUT_MAX_MS` | `prod/libsrc/cplat/service/service_linux_events.c:71` | `30000` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `ERR_MSG_BUFFER_SIZE` | `prod/libsrc/cplat/service/service_linux_events.c:106` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 11 | 一致 | - |
| `SESSION_USERS_INITIAL_CAPACITY` | `prod/libsrc/cplat/service/service_session_users.c:24` | `16U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `SVC_SESSION_ID_TEXT_SIZE` | `prod/libsrc/cplat/service/service_windows.c:62` | `16U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `SVC_ACCOUNT_NAME_CHARS` | `prod/libsrc/cplat/service/service_windows.c:65` | `515U` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 1 | 別の語 (CHARS) | 単位は wchar_t の要素数 |
| `SVC_BIN_PATH_EXTRA_BYTES` | `prod/libsrc/cplat/service/service_windows.c:68` | `512U` | ファイル内 | 本文の長さ | 含まない | `char[N を含む式]` 1 | 別の語 (BYTES) | - |
| `SESSION_LINUX_ENV_MAX_COUNT` | `prod/libsrc/cplat/session/session_linux.c:56` | `4U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `SESSION_LINUX_RUNTIME_DIR_SIZE` | `prod/libsrc/cplat/session/session_linux.c:59` | `32U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1、`char[N を含む式]` 1 | 一致 | - |
| `SESSION_WINDOWS_ID_MAX_DIGITS` | `prod/libsrc/cplat/session/session_windows.c:55` | `10U` | ファイル内 | 文字列以外 (終端のない文字領域) | 置かない | `char[N]` 1 | 曖昧 (文字列の容量と区別できない) | 長さを別の変数で持ち、終端 NUL を置かない |
| `SESSION_WINDOWS_ACCOUNT_NAME_CHARS` | `prod/libsrc/cplat/session/session_windows.c:58` | `515U` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 1 | 別の語 (CHARS) | 単位は wchar_t の要素数 |
| `ESCAPE_CHAR_LEN` | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:37` | `2U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `HEX_ESCAPE_PREFIX_LEN` | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:40` | `2U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `HEX_ESCAPE_LEN` | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:43` | `4U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `HEX_LITERAL_PREFIX_LEN` | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:46` | `(sizeof("0x") - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `OPERATOR_TABLE_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:32` | `((size_t)STRING_CATALOG_FILTER_OPERATOR_MATCHES_I + 1U)` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | 別の語 (個数に SIZE) | - |
| `CONSTANT_TEXT_MAX` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:41` | `(CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX * 4U + 16U)` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 曖昧 (名前は上限) | - |
| `DESCRIBE_ARGUMENT_TEXT_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:44` | `32U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `ESCAPED_BYTE_TEXT_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:37` | `8U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `ESCAPED_CHAR_LEN` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:40` | `2U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `HEX_ESCAPE_TEXT_LEN` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:49` | `4U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `CONSTANT_NUMBER_TEXT_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:52` | `64U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `DECOMPILE_ARGUMENT_TEXT_SIZE` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:58` | `32U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `FILTER_PLANE_COUNT` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:49` | `2` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `CATALOG_ID_NULL_LENGTH` | `prod/libsrc/cplat/string_catalog/filter/filter_source.c:35` | `0xFFFFFFFFU` | ファイル内 | 文字列以外 (その他) | 対象外 | - | - | - |
| `LANGUAGE_TAG_LANG_SIZE` | `prod/libsrc/cplat/string_catalog/string_catalog_language.c:44` | `4U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | 構造体のメンバーの大きさ (ファイル内) |
| `LANGUAGE_MAP_COUNT` | `prod/libsrc/cplat/string_catalog/string_catalog_language.c:70` | `((size_t)(sizeof(s_language_map) / sizeof(s_language_map[0])))` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `VALUE_TEXT_MAX` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:31` | `64` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 曖昧 (名前は上限) | - |
| `DECIMAL_DIGITS_MAX` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:36` | `20` | ファイル内 | 文字列以外 (終端のない文字領域) | 置かない | `char[N]` 1 | 曖昧 (文字列の容量と区別できない) | 長さを別の変数で持ち、終端 NUL を置かない |
| `INDEX_DIGITS_MAX` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:42` | `2` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `HEX_PREFIX_LEN` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:52` | `(sizeof(HEX_PREFIX) - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `CHAR_QUOTED_LEN` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:55` | `3U` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `CODE_PAREN_PREFIX_LEN` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:61` | `(sizeof(CODE_PAREN_PREFIX) - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `ESCAPED_BRACE_LEN` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:67` | `(sizeof("{{") - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `PLACEHOLDER_BRACES_LEN` | `prod/libsrc/cplat/string_catalog/string_catalog_render.c:70` | `(sizeof("{}") - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `SYNC_DESC_IDENTITY_LEN_SIZE` | `prod/libsrc/cplat/sync/sync_descriptor.c:40` | `((unsigned int)sizeof(uint32_t))` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `SYNC_DESC_RESERVED2_SIZE` | `prod/libsrc/cplat/sync/sync_descriptor.c:46` | `8U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `GUID_FIELD_COUNT` | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:40` | `11` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `EVENTLOG_STRING_COUNT` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:59` | `5` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `EVENTLOG_IDENTIFIER_TEXT_SIZE` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:66` | `32U` | ファイル内 | 配列の容量 | 含む | `char[N]` 2 | 一致 | - |
| `EVENTLOG_KEY_PATH_CHARS` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:71` | `512U` | ファイル内 | 配列の容量 | 含む | `wchar_t[N]` 2 | 別の語 (CHARS) | 単位は wchar_t の要素数 |
| `TRACE_FILE_LINE_BUF` | `prod/libsrc/cplat/trace/backends/file/trace_file.c:39` | `1100` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BUF) | - |
| `TRACE_FILE_TS_LEN` | `prod/libsrc/cplat/trace/backends/file/trace_file.c:45` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH` | ファイル内 | 本文の長さ | 含まない | `char[N + 1]` 1 | 一致 | - |
| `TRACE_FILE_SUFFIX_MAX` | `prod/libsrc/cplat/trace/backends/file/trace_file.c:51` | `sizeof(TRACE_FILE_LOCK_SUFFIX)` | ファイル内 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | sizeof (接尾辞) のため終端を含む。コメントは「最大長」 |
| `TRACE_FILE_OPEN_RETRY_COUNT` | `prod/libsrc/cplat/trace/backends/file/trace_file.c:54` | `3` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `SINK_REGISTRY_INITIAL_CAPACITY` | `prod/libsrc/cplat/trace/backends/file/trace_file.c:60` | `4U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `BACKOFF_MAX_SEC` | `prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c:62` | `60` | ファイル内 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `SYSLOG_BUF_SIZE` | `prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c:72` | `2048` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `SYSLOG_DEBUG_BUF_SIZE` | `prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c:78` | `(SYSLOG_BUF_SIZE + CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH + 4U)` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `SYSLOG_TEST_FD_TEXT_SIZE` | `prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c:84` | `32U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `TRACE_REGISTRY_INITIAL_CAPACITY` | `prod/libsrc/cplat/trace/tracer.c:91` | `8U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `TRACER_PROCESS_NAME_BUF_SIZE` | `prod/libsrc/cplat/trace/tracer.c:99` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `TRACER_FILE_NAME_BUF_SIZE` | `prod/libsrc/cplat/trace/tracer.c:102` | `280U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `TRACER_LOG_FILE_NAME_BUF_SIZE` | `prod/libsrc/cplat/trace/tracer.c:105` | `288U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `MAX_BODY` | `prod/libsrc/cplat/trace/tracer.c:179` | `((size_t)CPLAT_TRACER_MESSAGE_MAX_BYTES - 1U)` | ファイル内 | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `STDERR_TS_BUF_SIZE` | `prod/libsrc/cplat/trace/tracer.c:182` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_BUFFER_SIZE` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `ELLIPSIS_LEN` | `prod/libsrc/cplat/trace/tracer.c:190` | `(sizeof(HEX_DUMP_ELLIPSIS) - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `HEX_DUMP_LABEL_SEP_LEN` | `prod/libsrc/cplat/trace/tracer.c:196` | `(sizeof(HEX_DUMP_LABEL_SEP) - 1U)` | ファイル内 | 本文の長さ | 含まない | - | 一致 | - |
| `CPLAT_IPC_INTERNAL_MAX_EVENT_BATCH` | `prod/libsrc/cplat_ipc/ipc_server.c:24` | `32U` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `CPLAT_IPC_INTERNAL_DISCARD_CHUNK_SIZE` | `prod/libsrc/cplat_ipc/ipc_server.c:27` | `256U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `uint8_t[N]` 2 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE` | `prod/libsrc/cplat_ipc/ipc_transport_pipe_windows.c:32` | `65536U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `ARGPARSER_SAMPLE_INCLUDE_MAX` | `prod/src/cmd/argparser-sample/argparser-sample.c:24` | `4U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `BENCH_KEY_BYTES` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:35` | `16U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `BENCH_VALUE_BYTES` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:38` | `24U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `BENCH_TEXT_SIZE` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:44` | `32U` | コマンド | 配列の容量 | 含む | `char[N]` 5 | 一致 | - |
| `BENCH_MIN_CAPACITY` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:67` | `256U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `BENCH_DEFAULT_MAX_CAPACITY` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:81` | `16384U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `BENCH_HELP_DESC_BYTES` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:84` | `128U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BYTES) | - |
| `BENCH_RANDOM_TOUCH_MAX` | `prod/src/cmd/bench-io/bench-io.c:33` | `65536U` | コマンド | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `BENCH_PATH_SIZE` | `prod/src/cmd/bench-io/bench-io.c:39` | `512U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `BENCH_SIZE_TOKEN_SIZE` | `prod/src/cmd/bench-io/bench-io.c:48` | `32U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `BENCH_HUGE_FILE_SIZE` | `prod/src/cmd/bench-io/bench-io.c:54` | `((size_t)BENCH_HUGE_FILE_GIB * 1024U * 1024U * 1024U)` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `BENCH_RECORD_SIZE` | `prod/src/cmd/bench-io/bench_case.h:28` | `64U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `BENCH_ENV_TEXT_SIZE` | `prod/src/cmd/bench-io/bench_case.h:167` | `128U` | コマンド | 配列の容量 | 含む | `char[N]` 5 | 一致 | 構造体のメンバーの大きさ (ファイル内) |
| `BENCH_TIMER_MAX_ITERATIONS` | `prod/src/cmd/bench-io/bench_timer.h:46` | `(1024U * 1024U * 64U)` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `BENCH_TIMER_MAX_TRIALS` | `prod/src/cmd/bench-io/bench_timer.h:49` | `32U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `NUMBER_TEXT_SIZE` | `prod/src/cmd/bench-tracer/bench-tracer.c:33` | `32U` | コマンド | 配列の容量 | 含む | `char[N]` 2 | 一致 | - |
| `BENCH_TRACER_SINK_MAX_BYTES` | `prod/src/cmd/bench-tracer/bench-tracer.c:36` | `4096U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `COMPRESS_CLI_MAX_UNCOMPRESSED_SIZE` | `prod/src/cmd/compress-cli/compress-cli.c:30` | `((size_t)CPLAT_COMPRESS_MAX_UNCOMPRESSED_SIZE)` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `COMPRESS_CLI_ERROR_MESSAGE_SIZE` | `prod/src/cmd/compress-cli/compress-cli.c:35` | `256` | コマンド | 配列の容量 | 含む | `char[N]` 3 | 一致 | - |
| `COMPRESS_CLI_MIN_CAPACITY` | `prod/src/cmd/compress-cli/compress-cli.c:47` | `256U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `ETW_VIEWER_SESSION_NAME_MAX` | `prod/src/cmd/etw-viewer/etw-viewer.h:9` | `128U` | コマンド | 配列の容量 | 含む | `char[N]` 2 | 曖昧 (名前は上限) | - |
| `SAMPLE_COPY_BUFFER_SIZE` | `docs/proposals/file_copy_sample.c:55` | `((size_t)64 * 1024)` | 文書の例 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `kMaxUncompressedSize` | `test/src/cmd/compress-cliTest/compress-cliTest.cc:30` | `(int64_t)UINT32_MAX` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `k_key_size` | `test/src/integration/hashtable/hashtableIntegrationTest/hashtableIntegrationTest.cc:16` | `512` | テスト | 文字列以外 (その他) | 対象外 | `char[N + 1]` 1、`unsigned char[N]` 3 | - | - |
| `k_value_size` | `test/src/integration/hashtable/hashtableIntegrationTest/hashtableIntegrationTest.cc:17` | `512` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kServers` | `test/src/integration/ipc/ipcIntegrationTest/ipcIntegrationBackendTest.cc:632` | `4` | テスト | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 2 | - | - |
| `kThreadCount` | `test/src/libcplatTest/argparser/argparserTest/argparserTest.cc:133` | `16` | テスト | 文字列以外 (個数) | 対象外 | ほかの型の配列 5 | - | - |
| `kInitialCapacity` | `test/src/libcplatTest/crt/tempDirTest/tempDirTest.cc:26` | `MAX_PATH + 2U` | テスト | 配列の容量 | 含む | - | 別の語 (Capacity) | - |
| `kTempNameLength` | `test/src/libcplatTest/crt/tempFileTest/tempFileTest.cc:30` | `3U + 16U + 4U` | テスト | 本文の長さ | 含まない | - | 一致 | - |
| `kEnvironmentNameCount` | `test/src/libcplatTest/locale/uiLanguageTest/uiLanguageTest.cc:29` | `sizeof(kEnvironmentNames) / sizeof(kEnvironmentNames[0])` | テスト | 文字列以外 (個数) | 対象外 | 文字列の配列の個数 1、ほかの型の配列 1 | - | - |
| `kEnvironmentValueMax` | `test/src/libcplatTest/locale/uiLanguageTest/uiLanguageTest.cc:32` | `256U` | テスト | 配列の容量 | 含む | `char[N]` 1 | 曖昧 (名前は上限) | - |
| `kMapSize` | `test/src/libcplatTest/mmap/mmapTest/mmapTestCommon.h:31` | `64u` | テスト | 文字列以外 (その他) | 対象外 | - | - | - |
| `kRequestedSize` | `test/src/libcplatTest/net/socketTest/socketTest.cc:1149` | `4194304U` | テスト | 文字列以外 (その他) | 対象外 | - | - | - |
| `kSoftLimitBytes` | `test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:26` | `8U * 1024U * 1024U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kHardLimitBytes` | `test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:27` | `64U * 1024U * 1024U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kLoweredSoftLimitBytes` | `test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:31` | `2U * 1024U * 1024U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kConsumedStackBytes` | `test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:32` | `8U * 1024U * 1024U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kStackChunkBytes` | `test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:33` | `64U * 1024U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `kPageBytes` | `test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:34` | `4096U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `k_initial_capacity` | `test/src/libcplatTest/service/serviceSessionUsersTest/serviceSessionUsersTest.cc:19` | `16U` | テスト | 文字列以外 (個数) | 対象外 | - | - | - |
| `kLineWidth` | `test/src/libcplatTest/string_catalog/filterTestSupport.h:42` | `160U` | テスト | 配列の容量 | 含む | `char[N]` 17、`unsigned char[N]` 3 | 別の語 (Width) | 行幅 (終端を含む 1 行の領域) |
| `kLineCapacity` | `test/src/libcplatTest/string_catalog/filterTestSupport.h:45` | `8U` | テスト | 文字列以外 (個数) | 対象外 | `unsigned char[N]` 2 | - | - |
| `kImageSize` | `test/src/libcplatTest/string_catalog/filterTestSupport.h:48` | `CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(kLineCapacity, kLineWidth)` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 73 | - | - |
| `kMaxTestLines` | `test/src/libcplatTest/string_catalog/filterTestSupport.h:51` | `16U` | テスト | 文字列以外 (個数) | 対象外 | 文字列の配列の個数 2 | - | - |
| `FILTER_TEST_SEQUENCE_NUMBER_MAX` | `test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/filter_test_context.h:22` | `99` | テスト | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `kWideCapacity` | `test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterApplyTest.cc:504` | `130U` | テスト | 文字列以外 (個数) | 対象外 | 文字列の配列の個数 1 | - | - |
| `kWideImageSize` | `test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterApplyTest.cc:505` | `CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(kWideCapacity, kLineWidth)` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 1 | - | - |
| `kLineCapacity` | `test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterSlotTest.cc:27` | `4U` | テスト | 文字列以外 (個数) | 対象外 | `unsigned char[N]` 2 | - | - |
| `kLineWidth` | `test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterSlotTest.cc:30` | `64U` | テスト | 配列の容量 | 含む | `char[N]` 17、`unsigned char[N]` 3 | 別の語 (Width) | 行幅 (終端を含む 1 行の領域) |
| `kSourceSize` | `test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterSourceTestSupport.h:31` | `CPLAT_STRING_CATALOG_FILTER_SOURCE_SIZE(kLineCapacity, kLineWidth)` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 3 | - | - |
| `FAKE_CATALOG_ENTRY_COUNT` | `test/src/libcplatTest/string_catalog/stringCatalogFormatTest/fake_catalog.h:35` | `3` | テスト | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `kThreadCount` | `test/src/libcplatTest/sync/atomicTest/atomicConcurrencyTest.cc:12` | `4` | テスト | 文字列以外 (個数) | 対象外 | ほかの型の配列 5 | - | - |
| `kAllMemoryOrderCount` | `test/src/libcplatTest/sync/atomicTest/atomicTestHelper.h:14` | `sizeof(kAllMemoryOrders) / sizeof(kAllMemoryOrders[0])` | テスト | 文字列以外 (個数) | 対象外 | `uint8_t[N]` 8、ほかの型の配列 71 | - | - |
| `kFakeConnCount` | `test/src/libcplat_ipcTest/ipcServerTest/ipcServerEventTest.cc:39` | `4U` | テスト | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |

### app/porter

Table: app/porter の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `POTR_DEFAULT_WINDOW_SIZE` | `prod/include/porter/porter_const.h:122` | `64U` | 公開 | 文字列以外 (個数) | 対象外 | - | 別の語 (個数に SIZE) | - |
| `POTR_DEFAULT_MAX_PAYLOAD` | `prod/include/porter/porter_const.h:123` | `1400U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE` | `prod/include/porter/porter_const.h:144` | `4194304U` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `POTR_CRYPTO_KEY_SIZE` | `prod/include/porter/porter_const.h:157` | `32U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 27 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_CRYPTO_NONCE_SIZE` | `prod/include/porter/porter_const.h:159` | `12U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 3 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_CRYPTO_TAG_SIZE` | `prod/include/porter/porter_const.h:161` | `16U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 11 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_MAX_ADDR_LEN` | `prod/include/porter/porter_const.h:172` | `64U` | 公開 | 配列の容量 | 含む | `char[N]` 3 | 食い違い (名前は長さ) | 構造体のメンバーの大きさ (公開)。Doxygen は「最大長 (終端 NUL を含む)」 |
| `POTR_UDP_MAX_DATAGRAM_PAYLOAD` | `prod/include/porter/porter_const.h:173` | `65507U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PACKET_HEADER_WIRE_SIZE` | `prod/include/porter/porter_const.h:175` | `88U` | 公開 | 外部形式の長さ | 対象外 | `uint8_t[N]` 9 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_MAX_PAYLOAD` | `prod/include/porter/porter_const.h:176` | `(POTR_UDP_MAX_DATAGRAM_PAYLOAD - POTR_PACKET_HEADER_WIRE_SIZE)` | 公開 | 外部形式の長さ | 対象外 | `char[N + 1]` 1 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_MAX_WINDOW_SIZE` | `prod/include/porter/porter_const.h:179` | `256U` | 公開 | 文字列以外 (個数) | 対象外 | - | 別の語 (個数に SIZE) | - |
| `POTR_MAX_SERVICES` | `prod/include/porter/porter_const.h:181` | `64U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_MAX_MESSAGE_SIZE` | `prod/include/porter/porter_const.h:183` | `65535U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PAYLOAD_ELEM_HDR_SIZE` | `prod/include/porter/porter_const.h:187` | `6U` | 公開 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_MAX_PATH` | `prod/include/porter/porter_const.h:189` | `8U` | 公開 | 文字列以外 (個数) | 対象外 | `char[N]` 2、`char[N + 1]` 1、`unsigned char[N]` 1、`uint8_t[N]` 33、ほかの型の配列 76 | 曖昧 (パスの長さと読める) | 構造体のメンバーの大きさ (公開) |
| `POTR_MAX_PATH_GROUP` | `prod/include/porter/porter_const.h:190` | `4U` | 公開 | 文字列以外 (個数) | 対象外 | `uint8_t[N]` 1 | - | - |
| `POTR_FLOW_CONTROL_MONITORED_RECEIVER_MAX` | `prod/include/porter/porter_const.h:253` | `64U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 11 | - | - |
| `POTR_DEFAULT_FLOW_CONTROL_CAPACITY` | `prod/include/porter/porter_const.h:257` | `0U` | 公開 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `POTR_DEFAULT_FLOW_CONTROL_EXCLUDED_RECEIVER_COUNT` | `prod/include/porter/porter_const.h:262` | `1U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_DEFAULT_FLOW_CONTROL_MONITORED_RECEIVER_COUNT` | `prod/include/porter/porter_const.h:269` | `4U` | 公開 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_DEFAULT_FLOW_CONTROL_RECEIVE_BUFFER_PERCENT` | `prod/include/porter/porter_const.h:271` | `100U` | 公開 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `POTR_DEFAULT_MAX_PEERS` | `prod/include_internal/porter/potr_context.h:57` | `1024U` | 内部共有 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_NACK_DEDUP_SLOTS` | `prod/include_internal/porter/potr_context.h:192` | `(POTR_MAX_PATH * 2U)` | 内部共有 | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 2 | - | - |
| `POTR_FLOW_INITIAL_WIDTH` | `prod/include_internal/porter/potr_flow_control.h:47` | `4U` | 内部共有 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_FLOW_RECEIVE_BUFFER_WIDTH_MIN` | `prod/include_internal/porter/potr_flow_control.h:197` | `4U` | 内部共有 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_FLOW_TURN_WIDTH` | `prod/include_internal/porter/potr_flow_control.h:200` | `4U` | 内部共有 | 文字列以外 (個数) | 対象外 | - | - | - |
| `POTR_FLOW_RECEIVE_BUFFER_OVERHEAD` | `prod/include_internal/porter/potr_flow_control.h:216` | `2048U` | 内部共有 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `POTR_PERCENT_MAX` | `prod/include_internal/porter/potr_flow_control.h:249` | `100U` | 内部共有 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `POTR_FLOW_PEER_READY_CACHE_SIZE` | `prod/include_internal/porter/potr_flow_control.h:263` | `1024U` | 内部共有 | 文字列以外 (個数) | 対象外 | - | 別の語 (個数に SIZE) | - |
| `POTR_FLOW_SLOW_PEER_BATCH_MAX` | `prod/include_internal/porter/potr_flow_control.h:272` | `64U` | 内部共有 | 文字列以外 (個数) | 対象外 | ほかの型の配列 4 | - | - |
| `POTR_FLOW_SLOW_PEER_REJECT_MAX` | `prod/include_internal/porter/potr_flow_control.h:280` | `128U` | 内部共有 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `POTR_CONFIG_U32_MAX` | `prod/include_internal/porter/protocol/config_schema.h:22` | `((uint32_t)4294967294U)` | 内部共有 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `POTR_PACKET_HEADER_SIZE` | `prod/include_internal/porter/protocol/packet.h:34` | `((size_t)offsetof(potr_packet, payload))` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 42 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PACKET_VERSION_PREFIX_SIZE` | `prod/include_internal/porter/protocol/packet.h:40` | `40U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_SERVICE_ID` | `prod/include_internal/porter/protocol/packet.h:50` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_SESSION_UTC_SEC` | `prod/include_internal/porter/protocol/packet.h:52` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_SESSION_ID` | `prod/include_internal/porter/protocol/packet.h:54` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_SEQ_NUM` | `prod/include_internal/porter/protocol/packet.h:56` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_ACK_NUM` | `prod/include_internal/porter/protocol/packet.h:58` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_FLAGS` | `prod/include_internal/porter/protocol/packet.h:60` | `2U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_PAYLOAD_LEN` | `prod/include_internal/porter/protocol/packet.h:62` | `2U` | 内部共有 | 外部形式の長さ | 対象外 | - | 別の語 (LEN) | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_TIME_STATE` | `prod/include_internal/porter/protocol/packet.h:64` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_PROTOCOL_VERSION` | `prod/include_internal/porter/protocol/packet.h:66` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_SESSION_UTC_NSEC` | `prod/include_internal/porter/protocol/packet.h:68` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_TX_COUNTER` | `prod/include_internal/porter/protocol/packet.h:70` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_TX_UTC_SEC` | `prod/include_internal/porter/protocol/packet.h:72` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_TX_UTC_NSEC` | `prod/include_internal/porter/protocol/packet.h:74` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_ELAPSED_SEC` | `prod/include_internal/porter/protocol/packet.h:76` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_PKT_SIZE_ELAPSED_NSEC` | `prod/include_internal/porter/protocol/packet.h:78` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_ELEM_HDR_FLAGS_SIZE` | `prod/include_internal/porter/protocol/packet.h:84` | `2U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_ELEM_HDR_PLEN_SIZE` | `prod/include_internal/porter/protocol/packet.h:86` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_IDENTITY_UTC_SEC_SIZE` | `prod/include_internal/porter/protocol/packet.h:96` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_IDENTITY_UTC_NSEC_SIZE` | `prod/include_internal/porter/protocol/packet.h:98` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_IDENTITY_ID_SIZE` | `prod/include_internal/porter/protocol/packet.h:100` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_IDENTITY_SIZE` | `prod/include_internal/porter/protocol/packet.h:101` | `(POTR_IDENTITY_ID_OFF + POTR_IDENTITY_ID_SIZE)` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 5 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_FLOW_CONTROL_PAYLOAD_SIZE` | `prod/include_internal/porter/protocol/packet.h:110` | `5U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 24 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_FLOW_CONTROL_QUERY_PAYLOAD_SIZE` | `prod/include_internal/porter/protocol/packet.h:116` | `1U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 4 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_FLOW_CTRL_OFF_LIMIT` | `prod/include_internal/porter/protocol/packet.h:122` | `1U` | 内部共有 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `POTR_FLOW_CONTROL_MONITOR_HEADER_SIZE` | `prod/include_internal/porter/protocol/packet.h:130` | `2U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 3 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_FLOW_CONTROL_MONITOR_ENTRY_SIZE` | `prod/include_internal/porter/protocol/packet.h:136` | `20U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 3 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_FLOW_CONTROL_MONITOR_PAYLOAD_MAX` | `prod/include_internal/porter/protocol/packet.h:139` | `(POTR_FLOW_CONTROL_MONITOR_HEADER_SIZE + POTR_FLOW_CONTROL_MONITOR_...` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 3 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_REPLAY_WINDOW_WORDS` | `prod/include_internal/porter/protocol/packet_seal.h:26` | `(POTR_REPLAY_WINDOW_BITS / POTR_REPLAY_WINDOW_WORD_BITS)` | 内部共有 | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 2 | - | - |
| `POTR_SEND_BATCH_MAX_PACKETS` | `prod/include_internal/porter/thread/potr_send_thread.h:43` | `16U` | 内部共有 | 文字列以外 (個数) | 対象外 | ほかの型の配列 8 | - | - |
| `POTR_SEND_BATCH_MAX_BYTES` | `prod/include_internal/porter/thread/potr_send_thread.h:52` | `65536U` | 内部共有 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `POTR_MIN_MAX_PAYLOAD` | `prod/libsrc/porter/api/potr_service_open.c:54` | `64U` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_MIN_WINDOW_SIZE` | `prod/libsrc/porter/api/potr_service_open.c:57` | `2U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | 別の語 (個数に SIZE) | - |
| `POTR_TRACE_CONTEXT_BUF_SIZE` | `prod/libsrc/porter/infra/potr_trace.c:42` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `POTR_TRACE_MESSAGE_BUF_SIZE` | `prod/libsrc/porter/infra/potr_trace.c:45` | `256U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `FLOW_CONTROL_WIRE_SIZE` | `prod/libsrc/porter/potr_flow_control.c:29` | `(POTR_PACKET_HEADER_SIZE + POTR_FLOW_CONTROL_PAYLOAD_SIZE + POTR_CR...` | ファイル内 | 外部形式の長さ | 対象外 | `uint8_t[N]` 2 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `FLOW_CONTROL_MONITOR_WIRE_SIZE` | `prod/libsrc/porter/potr_flow_control.c:47` | `(POTR_PACKET_HEADER_SIZE + POTR_FLOW_CONTROL_MONITOR_PAYLOAD_MAX + ...` | ファイル内 | 外部形式の長さ | 対象外 | `uint8_t[N]` 1 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `HANDLE_TABLE_INIT_CAPACITY` | `prod/libsrc/porter/potr_handle.c:37` | `64U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `CONFIG_DOCUMENT_CHUNK_SIZE` | `prod/libsrc/porter/protocol/config_document.c:23` | `4096U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `CONFIG_REPORT_TRACE_TEXT_CAP` | `prod/libsrc/porter/protocol/config_report.c:19` | `512U` | ファイル内 | 配列の容量 | 含む | `char[N]` 2 | 別の語 (CAP) | - |
| `TRACE_DEFAULT_FILE_SIZE_LIMIT` | `prod/libsrc/porter/protocol/config_trace.c:25` | `((uint64_t)67108864U)` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `TRACE_DEFAULT_BUFFER_LIMIT` | `prod/libsrc/porter/protocol/config_trace.c:31` | `((uint64_t)16777216U)` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `TRACE_HEAD_BYTES_MAX` | `prod/libsrc/porter/protocol/config_trace.c:34` | `((uint32_t)65419U)` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `TRACE_SIZE_LIMIT_MIN` | `prod/libsrc/porter/protocol/config_trace.c:37` | `((uint64_t)1048576U)` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `TRACE_GENERATIONS_MAX` | `prod/libsrc/porter/protocol/config_trace.c:43` | `((uint32_t)1000U)` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `NONCE_SESSION_ID_SIZE` | `prod/libsrc/porter/protocol/packet_seal.c:28` | `POTR_PKT_SIZE_SESSION_ID` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `NONCE_TX_COUNTER_SIZE` | `prod/libsrc/porter/protocol/packet_seal.c:30` | `POTR_PKT_SIZE_TX_COUNTER` | ファイル内 | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `CERT_SESSION_BIND_CONTEXT_SIZE` | `prod/libsrc/porter/security/certificate.c:22` | `(POTR_IDENTITY_SIZE * 2U)` | ファイル内 | 外部形式の長さ | 対象外 | `uint8_t[N]` 1 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `DTLS_RECORD_HDR_LEN` | `prod/libsrc/porter/security/certificate.c:31` | `13U` | ファイル内 | 外部形式の長さ | 対象外 | - | 別の語 (LEN) | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POTR_AUTH_FAILURE_TEXT_MAX` | `prod/libsrc/porter/security/potr_auth.c:25` | `128U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 曖昧 (名前は上限) | 構造体のメンバーの大きさ (ファイル内) |
| `POTR_AUTH_FILE_CHUNK_SIZE` | `prod/libsrc/porter/security/potr_auth.c:63` | `4096U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `POTR_AUTH_PEM_LINE_CAP` | `prod/libsrc/porter/security/potr_auth.c:66` | `128U` | ファイル内 | 文字列以外 (終端のない文字領域) | 置かない | `char[N]` 1 | 曖昧 (文字列の容量と区別できない) | 長さを別の変数で持ち、終端 NUL を置かない。構造体のメンバーの大きさ (ファイル内) |
| `POTR_AUTH_PEM_LABEL_MAX` | `prod/libsrc/porter/security/potr_auth.c:69` | `64U` | ファイル内 | 文字列以外 (終端のない文字領域) | 置かない | `char[N]` 1 | 曖昧 (文字列の容量と区別できない) | 長さを別の変数で持ち、終端 NUL を置かない。構造体のメンバーの大きさ (ファイル内) |
| `FLOW_DEFERRED_SKIP_MAX` | `prod/libsrc/porter/thread/potr_send_thread.c:97` | `16U` | ファイル内 | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `kFormatValueBufBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:127` | `64U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 別の語 (Bytes) | - |
| `kParamsBufBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:129` | `256U` | コマンド | 配列の容量 | 含む | `char[N]` 5 | 別の語 (Bytes) | - |
| `kCheckpointSuffixBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:131` | `32U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 別の語 (Bytes) | - |
| `kPayloadHeaderBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:138` | `16U` | コマンド | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `kAlphabetCount` | `prod/src/cmd/porter-bench/porter-bench.cc:144` | `26U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `kBasePortMax` | `prod/src/cmd/porter-bench/porter-bench.cc:168` | `60000U` | コマンド | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `kDefaultPayloadBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:172` | `64U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kP3DefaultBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:174` | `5000U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kP2DefaultCount` | `prod/src/cmd/porter-bench/porter-bench.cc:178` | `5000U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `kP6DefaultBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:1227` | `1000U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kP6DefaultCount` | `prod/src/cmd/porter-bench/porter-bench.cc:1228` | `10000U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `kMaxClients` | `prod/src/cmd/porter-bench/porter-bench.cc:1239` | `64U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `kP7DefaultStalledCapacity` | `prod/src/cmd/porter-bench/porter-bench.cc:1246` | `1048576U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kP7DefaultBytes` | `prod/src/cmd/porter-bench/porter-bench.cc:1248` | `1000U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | - |
| `kP7DefaultCount` | `prod/src/cmd/porter-bench/porter-bench.cc:1250` | `10000U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `SERVICE_LIST_INIT_CAP` | `prod/src/cmd/porter-config-check/porter-config-check.c:74` | `16U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `INPUT_MAX_BYTES` | `prod/src/cmd/porter-test/porter-test.c:92` | `(POTR_MAX_MESSAGE_SIZE + 1024U)` | コマンド | 許容の上限 | 含まない | - | 曖昧 (終端の扱いが名前に出ない) | - |
| `PROMPT_STATE_SIZE` | `prod/src/cmd/porter-test/porter-test.c:94` | `32U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `RECV_DELAY_MAX_MS` | `prod/src/cmd/porter-test/porter-test.c:97` | `600000` | コマンド | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `BURST_MAGIC_SIZE` | `prod/src/cmd/porter-test/porter-test.c:101` | `(sizeof(BURST_MAGIC) - 1U)` | コマンド | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `BURST_SEQ_SIZE` | `prod/src/cmd/porter-test/porter-test.c:103` | `sizeof(uint32_t)` | コマンド | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `BURST_HEADER_SIZE` | `prod/src/cmd/porter-test/porter-test.c:105` | `(BURST_MAGIC_SIZE + BURST_SEQ_SIZE + sizeof(uint32_t))` | コマンド | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `BURST_MIN_COUNT` | `prod/src/cmd/porter-test/porter-test.c:107` | `1U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `BURST_MAX_COUNT` | `prod/src/cmd/porter-test/porter-test.c:109` | `1000000U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `BURST_PATTERN_ALPHABET_COUNT` | `prod/src/cmd/porter-test/porter-test.c:117` | `26U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `PATH_STATE_ENTRY_MAX_BYTES` | `prod/src/cmd/porter-test/porter-test.c:131` | `12U` | コマンド | 許容の上限 | 含まない | `char[N + 1]` 1 | 曖昧 (終端の扱いが名前に出ない) | - |
| `TRACE_LEVEL_BUF_SIZE` | `prod/src/cmd/porter-test/porter-test.c:133` | `16U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `QUOTE_PAIR_LEN` | `prod/src/cmd/porter-test/porter-test.c:135` | `2U` | コマンド | 本文の長さ | 含まない | - | 一致 | - |
| `POSITIONAL_ARG_COUNT` | `prod/src/cmd/porter-test/porter-test.c:137` | `3U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `TRACE_KEY_COUNT` | `prod/src/cmd/porter-trace-config/porter-trace-config.c:93` | `9U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `JSONC_DEPTH_MAX` | `prod/src/cmd/porter-trace-config/porter-trace-config.c:96` | `64U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `RENAME_RETRY_COUNT` | `prod/src/cmd/porter-trace-config/porter-trace-config.c:105` | `2U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `PORT_MAX` | `prod/src/cmd/tech-sample/tcpServer/tcpServer.h:83` | `UINT16_MAX` | コマンド | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `BUFFER_SIZE` | `prod/src/cmd/tech-sample/tcpServer/tcpServer.h:93` | `1024U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N]` 3 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `MAX_EPOLL_EVENTS` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_linux.c:44` | `64U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `TCPSERVER_PIPE_NAME_SIZE` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:59` | `64U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `TCPSERVER_PORT_STR_SIZE` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:62` | `8U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `TCPSERVER_EXE_PATH_UTF8_CAP` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:65` | `((size_t)32767U * 3U + 1U)` | コマンド | 配列の容量 | 含む | - | 別の語 (CAP) | - |
| `TCPSERVER_CMDLINE_WCHAR_MAX` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:68` | `32767U` | コマンド | 配列の容量 | 含む | - | 曖昧 (名前は上限) | 単位は wchar_t の要素数 |
| `TCPSERVER_WORKER_ARGS_UTF8_CAP` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:71` | `((sizeof(" --worker ") - 1U) + (TCPSERVER_PIPE_NAME_SIZE - 1U) + (s...` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 別の語 (CAP) | - |
| `TCPSERVER_CHILD_ARGS_UTF8_CAP` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:76` | `sizeof(" --child 18446744073709551615")` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 別の語 (CAP) | - |
| `TCPSERVER_PIPE_MAX_INSTANCES` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:79` | `1U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `TCPSERVER_PIPE_BUF_SIZE` | `prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:82` | `4096U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `kPacketHeaderSize` | `test/src/integration/porterSendRecvTest/porterSendRecvTest.cc:84` | `offsetof(potr_packet, payload)` | テスト | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `PREFORK_PROBE_RECORDS` | `test/src/integration/tcpServerPreforkTest/prefork_probe.h:17` | `256` | テスト | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 1 | - | - |
| `kMaxPayload` | `test/src/libporter/certificateTest/certificateTest.cc:58` | `1400U` | テスト | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `kMaxPeers` | `test/src/libporter/potrFlowControlTest/potrFlowControlN1SlowPeerTest.cc:125` | `8` | テスト | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `kMaxMessageSize` | `test/src/libporter/threadRecvSlotTest/threadRecvSlotTest.cc:47` | `256` | テスト | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |

### app/struct-meta

Table: app/struct-meta の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `STRUCT_META_DIAGNOSTIC_MESSAGE_SIZE` | `prod/include/struct_meta/parse/parse.h:27` | `256` | 公開 | 配列の容量 | 含む | `char[N]` 1 | 一致 | 構造体のメンバーの大きさ (公開) |
| `STRUCT_META_SCALAR_TEXT_BYTES` | `prod/include_internal/struct_meta/meta/integer.h:18` | `64U` | 内部共有 | 配列の容量 | 含む | `char[N]` 3 | 別の語 (BYTES) | - |
| `ARENA_CHUNK_BYTES` | `prod/libsrc/struct_meta/catalog/arena.c:18` | `4096U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `STRUCT_META_INDEX_REGISTRY_INITIAL_CAPACITY` | `prod/libsrc/struct_meta/meta/index.c:28` | `16U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `STRUCT_META_INDEX_FIELD_NAME_BYTES` | `prod/libsrc/struct_meta/meta/index.c:41` | `64U` | ファイル内 | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BYTES) | - |
| `VALIDATE_STACK_INITIAL_CAPACITY` | `prod/libsrc/struct_meta/meta/validate.c:24` | `8U` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `STRUCT_META_GEN_EMIT_PATH_BYTES` | `prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:43` | `512U` | コマンド | 配列の容量 | 含む | `char[N]` 8 | 別の語 (BYTES) | - |
| `SAMPLE_CMD_LINE_BYTES` | `prod/src/cmd/struct-meta-sample/struct_meta_sample.c:68` | `256U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 別の語 (BYTES) | 構造体のメンバーの大きさ (ファイル内) |
| `SAMPLE_CAT_BUFFER_BYTES` | `prod/src/cmd/struct-meta-sample/struct_meta_sample.c:71` | `4096U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 2 | - | char 配列でも文字列ではなく、読み書きするバイト列 |

### app/string-catalog-sample

Table: app/string-catalog-sample の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `SAMPLECATALOG_SEQUENCE_NUMBER_MAX` | `prod/include/samplecatalog/samplecatalog_context.h:31` | `999` | 公開 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `SAMPLECATALOG_CATALOG_COUNT` | `prod/libsrc/samplecatalog/samplecatalog.c:36` | `((uint32_t)(sizeof(s_catalogs) / sizeof(s_catalogs[0])))` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `SAMPLECATALOG_ITEM_COUNT` | `prod/libsrc/samplecatalog/samplecatalog.c:42` | `((size_t)(sizeof(s_items) / sizeof(s_items[0])))` | ファイル内 | 文字列以外 (個数) | 対象外 | - | - | - |
| `DECOMPILE_BUFFER_SIZE` | `prod/src/cmd/string-catalog-filter-sample/sample_filter_file.c:24` | `((size_t)CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX * 2U)` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `SAMPLE_FILTER_FILE_LINE_MAX` | `prod/src/cmd/string-catalog-filter-sample/sample_filter_file.h:28` | `4096U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `SAMPLE_WORKER_SEQUENCE_NUMBER_MAX` | `prod/src/cmd/string-catalog-filter-sample/sample_worker_context.h:22` | `99` | コマンド | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `FILTER_SAMPLE_LINE_CAPACITY` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:51` | `32U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `FILTER_SAMPLE_LINE_WIDTH` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:54` | `256U` | コマンド | 配列の容量 | 含む | `char[N]` 2、`char[N を含む式]` 1 | 別の語 (WIDTH) | 行幅 (終端を含む 1 行の領域) |
| `FILTER_SAMPLE_IMAGE_SIZE` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:60` | `CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(FILTER_SAMPLE_LINE_CAPACITY,...` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 3 | - | - |
| `FILTER_SAMPLE_DIAGNOSTIC_CAPACITY` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:64` | `8U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `FILTER_SAMPLE_WORKER_MAX` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:67` | `8U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `FILTER_SAMPLE_WORKER_DEFAULT_COUNT` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:70` | `2U` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `FILTER_SAMPLE_PENDING_LINE_MAX` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:88` | `256U` | コマンド | 文字列以外 (個数) | 対象外 | 文字列の配列の個数 1 | - | - |
| `FILTER_SAMPLE_PENDING_LINE_WIDTH` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:91` | `(CPLAT_TRACER_MESSAGE_MAX_BYTES + 32U)` | コマンド | 配列の容量 | 含む | `char[N]` 2 | 別の語 (WIDTH) | - |
| `FILTER_SAMPLE_DESCRIPTION_SIZE` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:94` | `2048U` | コマンド | 配列の容量 | 含む | `char[N]` 2 | 一致 | - |
| `FILTER_SAMPLE_WARNING_CAPACITY` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:99` | `16U` | コマンド | 文字列以外 (個数) | 対象外 | ほかの型の配列 1 | - | - |
| `FILTER_SAMPLE_DUMMY_BUFFER_SIZE` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:108` | `64U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 1 | - | - |
| `FILTER_SAMPLE_JOB_NAME_SIZE` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:111` | `32U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `FILTER_SAMPLE_MARKER_EXTRA_BYTES` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:116` | `2U` | コマンド | 本文の長さ | 含まない | `char[N を含む式]` 1 | 別の語 (BYTES) | - |
| `FILTER_SAMPLE_DUMP_LINE_SIZE` | `prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:122` | `80U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |
| `TEXT_MAX` | `prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:30` | `256U` | コマンド | 配列の容量 | 含む | `char[N]` 2 | 曖昧 (名前は上限) | - |
| `LOOKUP_COUNT` | `prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:36` | `((int)(sizeof(s_lookup_names) / sizeof(s_lookup_names[0])))` | コマンド | 文字列以外 (個数) | 対象外 | - | - | - |
| `kTornImageBytes` | `test/src/cmd/sampleFilterTest/sampleFilterShareTest.cc:654` | `64U` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 1 | - | - |
| `kLineWidth` | `test/src/cmd/sampleFilterTest/sampleFilterTestSupport.h:46` | `160U` | テスト | 配列の容量 | 含む | `char[N]` 17、`unsigned char[N]` 3 | 別の語 (Width) | 行幅 (終端を含む 1 行の領域) |
| `kLineCapacity` | `test/src/cmd/sampleFilterTest/sampleFilterTestSupport.h:49` | `8U` | テスト | 文字列以外 (個数) | 対象外 | `unsigned char[N]` 2 | - | - |
| `kImageSize` | `test/src/cmd/sampleFilterTest/sampleFilterTestSupport.h:52` | `CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(kLineCapacity, kLineWidth)` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 73 | - | - |
| `kMaxTestLines` | `test/src/cmd/sampleFilterTest/sampleFilterTestSupport.h:55` | `16U` | テスト | 文字列以外 (個数) | 対象外 | 文字列の配列の個数 2 | - | - |
| `kLineWidth` | `test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc:59` | `160U` | テスト | 配列の容量 | 含む | `char[N]` 17、`unsigned char[N]` 3 | 別の語 (Width) | 行幅 (終端を含む 1 行の領域) |
| `kLineCapacity` | `test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc:62` | `4U` | テスト | 文字列以外 (個数) | 対象外 | `unsigned char[N]` 2 | - | - |
| `kImageSize` | `test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc:65` | `CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(kLineCapacity, kLineWidth)` | テスト | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 73 | - | - |

### app/process-orchestration-sample

Table: app/process-orchestration-sample の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `POS_ORCH_CHILD_ID_MAX` | `prod/include/process_orchestration/orchestrator.h:40` | `3U` | 公開 | 文字列以外 (値の範囲など) | 対象外 | - | - | - |
| `POS_ORCH_CHILD_COUNT` | `prod/include/process_orchestration/orchestrator.h:43` | `3U` | 公開 | 文字列以外 (個数) | 対象外 | ほかの型の配列 2 | - | - |
| `POS_ORCH_CHILD_ID_PAYLOAD_SIZE` | `prod/include_internal/process_orchestration/orchestrator_protocol.h:33` | `4U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 1 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POS_ORCH_STATUS_PAYLOAD_SIZE` | `prod/include_internal/process_orchestration/orchestrator_protocol.h:34` | `24U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 3 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POS_ORCH_IDENTITY_PAYLOAD_SIZE` | `prod/include_internal/process_orchestration/orchestrator_protocol.h:35` | `8U` | 内部共有 | 外部形式の長さ | 対象外 | `uint8_t[N]` 4 | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `POS_ORCH_STACK_ECHO_BUF_SIZE` | `prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c:21` | `4096U` | ファイル内 | 文字列以外 (バイト列の大きさ) | 対象外 | `uint8_t[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `POS_CTL_ECHO_BUF_SIZE` | `prod/src/cmd/orchestrator-ctl/main.c:27` | `65536U` | コマンド | 文字列以外 (バイト列の大きさ) | 対象外 | - | - | char 配列でも文字列ではなく、読み書きするバイト列 |

### app/service-sample

Table: app/service-sample の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `SAMPLE_STATUS_TEXT_SIZE` | `prod/src/cmd/service-sample/service-sample-impl.c:25` | `64U` | コマンド | 配列の容量 | 含む | `char[N]` 1 | 一致 | - |

### app/override-sample

Table: app/override-sample の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `SYM_LOADER_CONFIG_PATH_MAX` | `prod/libsrc/base/sym_loader_libbase.h:44` | `PLATFORM_LONG_PATH_UTF8_MAX` | モジュール内 | 配列の容量 | 含む | - | 曖昧 (名前は上限) | - |

### framework/testfw

Table: framework/testfw の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `kReadBufferSize` | `libsrc/test_com/consoleUtf8.cc:26` | `4096` | framework | 文字列以外 (バイト列の大きさ) | 対象外 | `char[N]` 1、`wchar_t[N]` 1 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
| `REGISTRY_CAPACITY` | `libsrc/test_com/testPort_impl.h:23` | `1024U` | framework | 文字列以外 (個数) | 対象外 | - | - | - |
| `REGISTRY_SIZE` | `libsrc/test_com/testPort_impl.h:27` | `sizeof(uint32_t) * 2U + sizeof(uint16_t) * REGISTRY_CAPACITY` | framework | 外部形式の長さ | 対象外 | - | - | 通信、ファイル、共有メモリ、OS の構造体の形式が定めるバイト数 |
| `TABLE_MAX_ATTEMPTS` | `libsrc/test_com/testPort_windows.cc:30` | `5` | framework | 文字列以外 (個数) | 対象外 | - | - | - |
| `PARALLEL_COUNT` | `test/src/testPortTest/testPortTest.cc:35` | `200U` | テスト | 文字列以外 (個数) | 対象外 | - | - | - |

### framework/docsfw

Table: framework/docsfw の大きさを表す定数

| 定数 | 定義箇所 | 値 | 範囲 | 用途の分類 | 終端 NUL | 配列の宣言での使われ方 | 名前と用途 | 補足 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `MAXBITS` | `bin_internal/modules/LibDeflate/tests/puff.c:91` | `15` | framework | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 5 | - | - |
| `MAXCODES` | `bin_internal/modules/LibDeflate/tests/puff.c:94` | `(MAXLCODES+MAXDCODES)` | framework | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 1 | - | - |
| `FIXLCODES` | `bin_internal/modules/LibDeflate/tests/puff.c:95` | `288` | framework | 文字列以外 (値の範囲など) | 対象外 | ほかの型の配列 1 | - | - |
| `CHUNK` | `bin_internal/modules/LibDeflate/tests/zdeflate.c:35` | `16384` | framework | 文字列以外 (バイト列の大きさ) | 対象外 | `unsigned char[N]` 4 | - | char 配列でも文字列ではなく、読み書きするバイト列 |
