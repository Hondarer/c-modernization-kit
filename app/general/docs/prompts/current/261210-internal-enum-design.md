<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-10 08:44:23 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53S9PCyM4B1NyxiMone
稼働 OS: Linux (WSL)
上流文書: 261210-internal-enum-overview.md、261210-internal-enum-discussion.md、261210-internal-enum-lightadr.md (削除される場合があります)。
再開手順: agree-before-implement を読み、全体管理の CURRENT と対象の差分を照合します。
-->

# 261210 内部状態の列挙型 最終仕様

## 目的

互いに排他的な状態や種別を保持する値を、内部でも公開でも enum の型で宣言し、宣言から値の集合を読み取れるようにします。公開の enum の大きさは、公開ヘッダーの `static_assert` で int と同じであることを保証します。

## 共通規範の変更

[名前付きの整数定数](../../coding-guideline.md#名前付きの整数定数) の「表現」にある既存の箇条を、次のように書き換えます。新しい段落は設けません。

現行:

> 状態や種別のように、互いに排他的な値の集合は、内部でも公開ヘッダーでも `enum` で表します。公開の関数の引数と構造体のメンバーの型は、`int` のままとします (`enum` の型の大きさがコンパイラに依存するため)。

変更後:

> 状態や種別のように、互いに排他的な値の集合は、内部でも公開ヘッダーでも `enum` で表します。その値を保持する構造体のメンバーとローカル変数、およびその値を直接受け渡す関数の引数と戻り値は、`int` や固定幅の整数型ではなく、その `enum` の型で宣言します。単一の `.c` で使う型はその `.c` に、複数の実装ファイルで共有する型は利用範囲に合う内部ヘッダーに定義します。公開ヘッダーの `enum` の型には、大きさが `int` と同じことを `static_assert` で書きます (`enum` の型の大きさは処理系が決めるため)。ワイヤーや永続化の形式の欄、atomic の操作の格納先、OS や外部の API が型を定める値は、その形式の整数型で格納し、格納と読み出しの箇所で `enum` の型と変換します。

> [!NOTE]
> 公開の型を int に統一する案もありましたが、公開ヘッダーの多くがすでに enum の型を使っており、大きさの依存は `static_assert` でビルド時に検出できるため、enum の型にそろえます。

## 公開の型の変更

### int または固定幅から enum の型へ移す宣言

| app | 宣言 | 現在の型 | 変更後の型 |
| --- | --- | --- | --- |
| calc | `calc_handler(int kind, ...)` (calc_spec.h) | `int` | `calc_kind` |
| cplat | `cplat_account_id.kind` (account.h) | `uint32_t` | `cplat_account_kind` |
| cplat | `cplat_session_info.state` (session.h) | `uint32_t` | `cplat_session_state` |
| cplat | `cplat_sym_loader_reject_get(..., int *reason)` (sym_loader.h) | `int *` | `cplat_sym_loader_reject_reason *` |
| cplat | `cplat_trace_file_sink_write(..., int level, ...)` (trace_file.h) | `int` | `cplat_trace_level` |
| cplat | `cplat_eventlog_sink_write(..., int level, ...)` (eventlog.h) | `int` | `cplat_trace_level` |
| cplat | `cplat_local_time.ambiguous` と、`cplat_local_time_from_civil_with_ambiguous`、`cplat_local_time_set_ambiguous` の引数、`cplat_local_time_get_ambiguous` の出力 (local_time.h) | `uint8_t`、`int`、`int *` | `cplat_local_time_ambiguous` (新設) |

- `cplat_eventlog_sink_write` は、`CPLAT_TRACE_LEVEL_NONE` と `FORCE_*` を渡した場合に Information として扱うこと (現在の動作) を Doxygen に書きます。
- `cplat_account_id` と `cplat_session_info` (と、それを含む `cplat_service_event_info`) の大きさ (76、148、148 バイト) は変わりません。既存の大きさの `static_assert` はそのまま成立します。enum のメンバーにも範囲外の値が入り得るため、境界で値を検証する関数 (`account_id_is_kind_valid` など) は残し、その旨を Doxygen に書きます。
- calc の `calc_const.h` にある「ABI を維持するため int 型のまま」のコメントを、変更後の規範に合わせて改めます。calc.net の `CalcHandler(int kind, ...)` は、C# の enum の基底型が int で ABI が変わらないため変更しません。

### ローカル日時の構造体

`cplat_local_time_ambiguous` を新設し、`cplat_local_time` の並びを次のように改めます。大きさは 32 から 40 バイトになり、詰め物はすべて明示します。`local_time.c` と localTimeTest の大きさの確認を 40 に改めます。

```c
typedef enum cplat_local_time_ambiguous
{
    CPLAT_LOCAL_TIME_AMBIGUOUS_EARLIER = 0, /* 重複する時刻の先 */
    CPLAT_LOCAL_TIME_AMBIGUOUS_LATER = 1    /* 重複する時刻の後 */
} cplat_local_time_ambiguous;

typedef struct cplat_local_time
{
    cplat_utc_time utc;                   /* 0  */
    int32_t utc_offset_seconds;           /* 16 */
    cplat_local_time_ambiguous ambiguous; /* 20 */
    uint16_t year;                        /* 24 */
    uint8_t month;                        /* 26 */
    uint8_t day;                          /* 27 */
    uint8_t hour;                         /* 28 */
    uint8_t minute;                       /* 29 */
    uint8_t second;                       /* 30 */
    uint8_t weekday;                      /* 31 */
    int8_t is_dst;                        /* 32 */
    uint8_t state;                        /* 33 */
    uint8_t reserved[6];                  /* 34〜39、0 固定 */
} cplat_local_time;
```

`is_dst` (-1、0、1) は、標準 C の `tm_isdst` と同じ取り決めの格納として `int8_t` のまま残します。

### 公開の enum の大きさの保証

公開ヘッダーの enum の型 62 個 (cplat 46、porter 8、calc 1、cjson の自作ラッパー 1、struct-meta 1、process-orchestration-sample 1、string-catalog-sample 2、doxygen-sample 2) と、新設する `cplat_local_time_ambiguous` に、型の定義の直後で次の形の `static_assert` を置きます。`<assert.h>` を include していないヘッダーには追加します。

```c
static_assert(sizeof(cplat_trace_level) == sizeof(int), "cplat_trace_level must be int-sized");
```

string-catalog-sample の 2 つは生成物のため、生成元の `app/cplat/bin_internal/string_catalog_gen.py` が `typedef enum` の直後に同じ形を出力するように改めます。

### porter のワイヤー形式の注記

`porter_const.h` の `potr_ping_state` と `potr_flow_control_state` の注記「(配列、) 引数と構造体のメンバーの型は、uint8_t のままとします」を、「ペイロードと atomic の格納先は uint8_t とします」に改めます。公開の構造体のメンバーと配列 (`path_states` など) はペイロードの写しのため uint8_t のまま残します。

## 内部の型の変更

| app | 箇所 | 変更 |
| --- | --- | --- |
| calc | calc.c のローカル `kind` | `calc_kind` |
| struct-meta | build.c の `build_entry.state` | `build_state` |
| cplat | service_linux_events.c の `init_state` (メンバー、ローカル)、`notify_init_state` の引数 | `svc_linux_events_init_state` |
| cplat | tracer.c の `cplat_tracer.lifecycle_state` | `trace_handle_state` (既存の enum。`typedef enum trace_handle_state { ... } trace_handle_state;` の形に改める) |
| cplat | shutdown_relay.h の `CPLAT_INTERNAL_SHUTDOWN_RELAY_*` と、`cplat_internal_shutdown_relay_check` の戻り値、shutdown.c のローカル、process.c の `relay_result` | `#define` を enum `cplat_internal_shutdown_relay_notice` (新設。列挙子は既存の 3 つの名前) に置き換える |
| cplat | process.c の `managed_wait_child` の戻り値とローカル `event` | `process_managed_event` |
| cplat | clock_local_rules_linux.c の `clock_tz_posix_rule.kind` | enum `clock_tz_posix_rule_kind` (新設。`CLOCK_TZ_POSIX_RULE_ZERO_BASED_DAY` = 0、`CLOCK_TZ_POSIX_RULE_JULIAN_DAY` = 1、`CLOCK_TZ_POSIX_RULE_MONTH_WEEK_DAY` = 2) |
| cplat | sym_loader_internal.h の `reason`、sym_loader_resolve.c の内部関数の引数とローカル | `cplat_sym_loader_reject_reason`。公開の enum に `CPLAT_SYM_LOADER_REJECT_NONE = 0` (拒否していない) を足す |
| cplat | trace_file の内部関数の `level`、trace_eventlog.c の `map_level`、tracer.c の `to_eventlog_level` の戻り値 | `cplat_trace_level` |
| cplat | session_linux.c と session_windows.c の `convert_state` の戻り値 | `cplat_session_state` |
| cplat | trace-cli.h の `trace_cli_session.prompt_state` | `trace_cli_prompt_state` (定義を trace-cli.c から trace-cli.h へ移す) |
| cplat | string_catalog の filter の、検証を終えた値を受け渡す内部関数の引数、戻り値、ローカル (filter_image.c、filter_describe.c、filter_slot.c、filter_compile.c、libsrc の filter.h) | 各 enum (FIELD、OPERATOR、CONSTANT_KIND、PRECEDENCE、TRUTH_VALUE、constant_class)。優先度の根に `STRING_CATALOG_FILTER_PRECEDENCE_ROOT = 0` を足す。イメージから読んだ生の値を検証する関数と、イメージの見出しの欄は uint8_t のまま残す |
| cplat | sync_descriptor.h の `export/import` の `kind` と `backend` | 各 enum (呼び出し元のキャストをなくす。欄へ詰める処理は関数の中で uint8_t へ変換) |
| porter | potr_flow_control.c、receiver_report.c、packet.h と packet.c の内部関数の引数、戻り値、ローカル | `potr_flow_control_state` (ペイロードへ書く箇所と、ペイロードから読んで検証した後に変換) |
| porter | potr_path_event.c、potr_connect_thread.c、potr_connected_threads.h の関数ポインター、thread_recv_session の内部関数の引数 | `potr_ping_state` (格納先の `cplat_atomic_u8` は維持) |
| porter | potr_recv_thread.c と thread_recv_dispatch.c のローカル `fin_action` | `thread_recv_fin_result` |
| porter | potr_connect_thread.c のローカル `session_result` | `tcp_session_cmp` |
| porter | tcpServer_windows.c の `worker_reply` の `type` | `enum WorkerReplyType` を `typedef enum worker_reply_type { ... } worker_reply_type;` に改め (列挙子 `WORKER_ACK`、`WORKER_DONE` は維持)、引数をその型にする。パイプのメッセージの `WorkerReply.type` (DWORD) は固定長の形式のため維持 |
| porter | potr_trace.c の `s_trace_state` の値 | 型 (`cplat_atomic_i32`) は維持し、0〜3 の直値に名前を付ける (enum `trace_provider_state`: `TRACE_PROVIDER_STATE_UNCREATED` = 0、`CREATING` = 1、`CREATED` = 2、`FINALIZED` = 3) |
| cjson (自作部分) | cJSON_JSONC.c の `config_strip_comments` の `in_string`、`in_line_comment`、`in_block_comment` | 1 つの enum `config_strip_state` (`CONFIG_STRIP_STATE_CODE`、`STRING`、`LINE_COMMENT`、`BLOCK_COMMENT`) に置き換える。`escaped` は独立した真偽値のため維持 |

## 維持する箇所

次の箇所は、整数型のまま残します。

- 公開: OS の値 (syslog の level と facility、ETW の level、seek の whence、open の flags と mode、I/O 優先度)、利用側が定義する ID の空間 (string catalog の `key` と `category`)、porter の `POTR_EVENT_ERROR` の原因コード、ワイヤー形式の写しの uint8_t、`cplat_local_time.is_dst`。
- atomic の格納先: cplat の once と sym_loader の lock の状態、言語の選択、porter の `path_ping_state[]` と `s_trace_state`。
- バイナリ形式とワイヤーの値: filter のイメージの見出し、hashtable の永続化イメージの 1 バイト欄、porter のペイロードの写しと `flow_send_limit`、process-orchestration-sample の IPC のメソッド ID と `raw_state`、tcpServer の固定長メッセージ。
- 判断が分かれた箇所のうち維持とした 8 件: porter の設定項目の `id` と `field_id` (添字)、`elapsed_status` (結果コードと真偽の混合)、`start_session(int client)` (真偽値)、cplat の process.c の範囲の検査のための写し、`account_id_is_kind_valid` (境界の検証)、filter_slot.c の 1 バイトの状態配列 (格納形式) と `int order` (比較結果)、bench-hashtable.c の `scenario` (添字)。

## 作業の順序

1. 共通規範の箇条を書き換える。
2. cplat: 公開ヘッダー (型の変更、`static_assert`、`cplat_local_time` の並び、新設の enum)、内部、mock_cplat (宣言とシグネチャ表)、テスト (C++ の `static_cast<uint32_t>` と `int reason`、gmock の matcher、大きさの期待値)、string_catalog_gen.py、api-cheatsheet の該当の節を変更する。mock のヘッダーを変えるため、cplat で make してから利用側の app をテストする。
3. calc、porter、struct-meta、cjson、process-orchestration-sample、string-catalog-sample、doxygen-sample を変更する。
4. 各 app で、変更を含む最も狭いディレクトリの make と make test、内容のある .warn、変更した C ファイルの clang-format と規範検査、変更した Markdown の text_style_jp を確認する。cplat は make doxy も確認する。
5. Windows/MSVC での局所ビルドとテストを c-mod-sub-win に依頼する。

## 受入条件

- 変更の一覧のすべての箇所が enum の型になり、維持の一覧の箇所が整数型のまま残っている。
- 公開の enum のすべてに大きさの `static_assert` があり、Linux/GCC と Windows/MSVC でビルドが通る。
- `cplat_local_time` が 40 バイトで、暗黙の詰め物がない。`cplat_account_id` と `cplat_session_info` の大きさは変わらない。
- 既存の数値、状態遷移、ワイヤーと永続化の形式が変わらないことを、対象の局所テストで確かめる。
- 変更した app の局所テストが Linux と Windows で成功し、内容のある .warn がない。
