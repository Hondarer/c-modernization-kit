<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-10 23:43:52 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53S9PCyM4B1NyxiMone
稼働 OS: Linux (WSL)
下流文書: `261210-internal-enum-discussion.md` (検討用 Markdown)、`261210-internal-enum-lightadr.md` (簡易 ADR)、`261210-internal-enum-design.md` (最終仕様)、`261210-internal-enum-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。同一セッション内で会話の文脈が要約 (コンパクション) された後や、長い中断の後に作業を続ける場合も再開として扱います。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS と実態 (対象成果物の内容や差分、生成物、検証結果など) を照合したうえで、`← **CURRENT**` の項目 (並行作業中の待ち状態で `← **CURRENT**` がない場合は実施中 (🔁️) の項目) から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261210 内部状態の列挙型 全体管理

## 案件の識別

検討 ID: 261210-internal-enum  
検討用 Markdown の版: 7  
状態: 完了

## 作業 WBS と進捗管理

- ✅ 1. 先行調査から規範追記案、追従手順、質問を整理する。
- ✅ 2. [Q-001](261210-internal-enum-discussion.md#q-001-追従対象の洗い出し)、[Q-002](261210-internal-enum-discussion.md#q-002-内部関数の型) の回答を記録し、対象範囲と例外を照合する。
- ✅ 3. 引き取り後の見直し (claude code、c-mod-main-wsl)
    - ✅ 3.1. 最終仕様の規範の文を、既存の「表現」の箇条の書き換えに改める (新しい段落との重複を解消)
    - ✅ 3.2. 第一者管理の app の C 製品コードを読み、変更候補、適合済み、境界のため維持する箇所の一覧を作る (ソースは変更しない)
    - ✅ 3.3. 候補一覧から判断が要る点 (新設する enum の型名、維持の可否など) を検討用 Markdown の追加の質問にする (Q-003〜Q-009)
    - ✅ 3.4. 回答を記録し、六つの観点を確認して第 1 ゲートを通り直す (第 4 版で通過)
    - ✅ 3.5. 公開ヘッダーの int と固定幅の箇所、および static_assert を置く公開の enum を調べる (ソースは変更しない。担当: Claude のサブエージェント)
    - ✅ 3.5a. 公開箇所の調査で見つかった判断 (Q-012〜Q-015) の回答を受ける (第 6 版で第 1 ゲートを通過)
    - ✅ 3.6. 候補一覧と処置を最終仕様に載せる
- ✅ 4. 第 2 ゲートで最終仕様の承認を受ける。 (2026-12-10 09:13 に承認)
- ✅ 5. 共通規範の「名前付きの整数定数」の「表現」の箇条を書き換える (案件 261210-output-buffer-size の規範の変更は 67edf768 でコミット済み)。 (担当: Claude のサブエージェント、cplat と同時)
- ✅ 6. 最終仕様の候補一覧に従い、app ごとに型を変更し、対象ディレクトリで局所ビルドとテストを行う (app ごとの小項目は第 2 ゲートの後に展開する)。 (担当: Claude のサブエージェント。struct-meta の生成器 (Q-016) はまとめ役)
- ✅ 7. MSVC での確認を c-mod-sub-win に依頼し、結果を記録する。 (担当: c-mod-sub-win)
- ✅ 8. 受入条件、簡易 ADR、残課題を照合し、第 3 ゲートで成果物の承認を受ける。

## 対象と参照資料

参照版は 2026-12-10 の作業ツリーです。共通規範の参照時の HEAD は cb6537c8 です。第 1 ゲート前の記録先は全体管理、検討、簡易 ADR です。

[共通規範の「名前付きの整数定数」](../../coding-guideline.md#名前付きの整数定数) に、内部メンバーとローカル変数の宣言型を追記する案です。単一の実装ファイルで使う型はその .c に置き、複数ファイルで共有する場合は利用範囲に合う私有ヘッダーまたは内部共有ヘッダーに置きます。既存の公開引数・公開構造体、通信・保存形式、外部 API が要求する格納型は境界ごとに確認します。

### app の追従順序案

1. 第一者管理の C ソースとヘッダーを app ごとに調べます。列挙定数の代入・比較、状態遷移、構造体定義、アドレスの受け渡しをたどり、候補ごとにファイル、型、用途、変更可否と理由を記録します。外部配布物・自動生成物はリポジトリの編集対象外です。
2. [struct-meta の build_entry.state](../../../../struct-meta/prod/libsrc/struct_meta/catalog/build.c) と [calc のローカル変数 kind](../../../../calc/prod/src/cmd/calc/calc.c) から確認します。既存型を利用でき、単一ファイルで宣言と利用箇所を追える候補です。
3. [cplat のサービス初期化状態](../../../../cplat/prod/libsrc/cplat/service/service_linux_events.c) ではメンバー、ローカル変数、通知関数、ロック中の読み書きを一緒に確認します。[porter の JSONC 読み取り状態](../../../../porter/prod/libsrc/porter/protocol/config_document.c) はファイル内で型と状態遷移が完結している比較例です。
4. 他の app も同じ基準で確認し、すでに適合する箇所、変更候補、格納型に制約がある箇所を区別します。公開 ABI、固定幅、外部 API とのポインター互換性が関わる場合は境界の宣言と呼び出し元を確認します。
5. 各変更で列挙値、初期値、状態遷移、異常入力の扱いを照合します。対象ディレクトリの make と make test、内容のある .warn、対象 C ファイルの規範検査を確認します。GCC と MSVC の確認結果は環境別に記録します。

## 候補一覧の調査結果 (2026-12-10 07:54 完了)

第一者管理の app の `prod/` 配下で、Git が追跡する .c、.h、.cc の 533 ファイル (約 19.5 万行) を読んで調べました。test/ 配下、外部由来の本体 (lua、sqlite、openssl、cjson と zlib の展開物)、生成物 (bison と flex の出力、cjson の名前空間ヘッダー) は除外しました。行番号は各 app の `prod/` からの相対パスです。

### 変更候補

| app | 箇所 | 現在の宣言 | 値の集合と既存の enum | 備考 |
| --- | --- | --- | --- | --- |
| calc | src/cmd/calc/calc.c:96 | ローカル `int kind` | CALC_KIND_*、公開の `calc_kind` | 公開 API `calc_handler(int kind)` へは暗黙の変換で渡す |
| struct-meta | libsrc/struct_meta/catalog/build.c:38 | メンバー `int state` | `build_state` (同じファイル) | |
| cplat | libsrc/cplat/service/service_linux_events.c:145、:281、:186 | メンバー、ローカル、`notify_init_state(const int)` | `svc_linux_events_init_state` | |
| cplat | libsrc/cplat/trace/tracer.c:146 | メンバー `int lifecycle_state` | `trace_handle_state` | atomic の操作なし |
| cplat | include_internal/cplat/runtime/shutdown_relay.h:29-35、runtime/shutdown.c:475、:477、runtime/process.c:204 | `#define` の 0/1/2 と、それを返す関数、ローカル、メンバー | NONE / REQUEST / FORCED、enum なし | enum の新設が必要 ([Q-005](261210-internal-enum-discussion.md#q-005-shutdown-relay-の-enum-の名前)) |
| cplat | runtime/process.c:1000、:4428 | `static int managed_wait_child(...)`、ローカル `int event` | `process_managed_event` | |
| cplat | clock/clock_local_rules_linux.c:45 | メンバー `int kind` | 直値の 0/1/2 (POSIX の TZ 規則の n、Jn、Mm.w.d)、enum なし | enum の新設が必要 ([Q-006](261210-internal-enum-discussion.md#q-006-tz-規則の種別の-enum-の名前)) |
| cplat | runtime/sym_loader_internal.h:52、sym_loader_resolve.c:70、:73、:75、:660 | メンバー、内部関数の引数 (出力を含む)、ローカル | 公開の `cplat_sym_loader_reject_reason` と 0 (拒否なし) | 0 に当たる列挙子がない ([Q-007](261210-internal-enum-discussion.md#q-007-拒否なしを表す-0-の扱い)) |
| cplat | trace/backends/file/trace_file_internal.h:57、trace_file.c:417 | 内部関数の `int level` | `cplat_trace_level` | 呼び出し元で int にし、受け側で enum に戻している |
| cplat | trace/backends/eventlog/trace_eventlog.c:98 | `map_level(const int level, ...)` | `cplat_trace_level` | 公開 API の int から受けるため境界でキャスト |
| cplat | trace/tracer.c:264 | `static int to_eventlog_level(...)` の戻り値 | `cplat_trace_level` | 戻り値は公開 API の int 引数へ渡す |
| cplat | session/session_linux.c:88、session_windows.c:81 | `static uint32_t session_*_convert_state(...)` の戻り値 | `cplat_session_state` | 公開メンバー `uint32_t state` へ格納する時点でキャスト |
| cplat | src/cmd/trace-cli/trace-cli.h:14 | メンバー `int prompt_state` | `trace_cli_prompt_state` (trace-cli.c) | enum の定義を .h へ移す |
| cplat | string_catalog/filter の filter_image.c、filter_describe.c、filter_slot.c、filter_compile.c、libsrc の filter.h | 内部関数の `uint8_t` の引数と戻り値、ローカル (約 20 か所) | FIELD_* / OPERATOR_* / CONSTANT_KIND_* / PRECEDENCE_* / TRUTH_VALUE_* | フィルター イメージのバイナリ形式から読んだ値を扱う ([Q-008](261210-internal-enum-discussion.md#q-008-filter-の-uint8_t-の関数群)) |
| cplat | include_internal/cplat/sync/sync_descriptor.h:64、:79 | `export/import(..., uint8_t kind, uint8_t backend)` | CPLAT_INTERPROCESS_SYNC_KIND_* / BACKEND_* | 呼び出し元 8 か所が `(uint8_t)` にキャストしている |
| porter | potr_flow_control.c:131、:147、:155、:1044、protocol/receiver_report.c:179、packet.h:213、:359 | 内部関数の `uint8_t state` とローカル | `potr_flow_control_state` | 公開ヘッダーのコメントと衝突 ([Q-004](261210-internal-enum-discussion.md#q-004-porter-の-uint8_t-を指定するコメント)) |
| porter | potr_path_event.c:29、thread/potr_connect_thread.c:51、thread/potr_connected_threads.h:45、thread/thread_recv_session.h:47、:57 | 内部関数と関数ポインターの `uint8_t next_state` | `potr_ping_state` | 同上。格納先の `cplat_atomic_u8` は維持 |
| porter | thread/potr_recv_thread.c:923、thread/thread_recv_dispatch.c:246 | ローカル `int fin_action` | `thread_recv_fin_result` | 関数は enum を返す |
| porter | thread/potr_connect_thread.c:716 | ローカル `int session_result` | `tcp_session_cmp` | 関数は enum を返す |
| porter | src/cmd/tech-sample/tcpServer/tcpServer_windows.c:191 | `worker_reply(..., const DWORD type, ...)` | `enum WorkerReplyType` (typedef なし) | enum の名前が命名規範と合わない |

### 適合済み

cplat は内部の保持箇所のほとんどが enum の型です (enum の定義は約 80 件)。porter は enum の型の保持箇所が約 176 か所で、JSONC の読み取りの状態 (`jsonc_scan_state`) も適合しています。struct-meta 4 件、string-catalog-sample 2 件、process-orchestration-sample 1 件、cjson の自作部分 1 件も適合しています。doxygen-sample、override-sample、subfolder-sample、tutorial、service-sample、zlib のサンプルには該当がありません。

### 境界のため維持

公開 API の引数と公開の構造体メンバー (calc の `calc_handler(int kind)`、cplat の `cplat_account_id.kind` と `cplat_session_info.state`、trace の公開 API の `int level`、sym_loader の `int *reason`)、atomic の操作に縛られる値 (cplat の once と sym_loader の lock の状態、言語の選択、porter の `path_ping_state[]` と `s_trace_state`)、バイナリ形式やワイヤーの値 (filter のイメージの見出し、hashtable の永続化イメージの 1 バイト欄、porter のペイロードの写しと `flow_send_limit`、process-orchestration-sample の IPC のメソッド ID と `raw_state`、tcpServer の固定長メッセージ)、OS の値 (syslog と ETW の level、各 OS API の DWORD など) は維持します。

### 判断が分かれる箇所

[Q-009](261210-internal-enum-discussion.md#q-009-判断が分かれる箇所の扱い) で扱いを確認します。

| # | 箇所 | 内容 | 処置案 |
| --- | --- | --- | --- |
| 1 | porter の config_schema.h:130 ほかの `unsigned int id`、`field_id` | 2 つの enum の値を、ビット位置と配列の添字にも使う | 維持 (添字として扱う) |
| 2 | porter の thread_recv_health.c:53 の `elapsed_status` | -1 / 0 / 1 (失敗、未経過、経過) | 維持 (結果コードと真偽の混合) |
| 3 | porter の certificate.c:57 の `start_session(int client)` | 真偽から role に変換している | 維持 (真偽値) |
| 4 | cplat の process.c:1552、:4150、:4151 | 公開の enum のメンバーを、範囲の検査のため意図して int へ写している | 維持 (検査のための写し) |
| 5 | cplat の account_id.c:62 | 公開メンバー (uint32_t) の生の値を検証する関数 | 維持 (境界の検証) |
| 6 | cplat の filter_slot.c の `uint8_t` の状態配列 | 1 バイトに密に詰めた配列 | 維持 (格納形式) |
| 7 | cplat の filter_slot.c の `int order` | -1 / 0 / 1 / 2 (NaN) の比較結果 | 維持 (比較結果) |
| 8 | cplat の bench-hashtable.c:307 の `int scenario` | enum を走査するループの添字 | 維持 (添字) |
| 9 | cjson の cJSON_JSONC.c:304-307 | 3 つの真偽値で、互いに排他的な字句の状態を表している | enum 1 つに置き換える |
| 10 | porter の potr_trace.c:84 の `s_trace_state` | atomic で、直値 0〜3 に名前がない | 型は維持し、値に名前を付ける (規範 R5) |

### 公開箇所の調査結果 (2026-12-10 08:18 完了)

公開ヘッダー (`prod/include/`) を読んで調べました。サイズの `static_assert` を持つ公開の enum は、まだ 1 つもありません。

**int または固定幅のまま enum の値を持つ公開箇所** (Q-010 と Q-011 の決定により enum の型にする)

| # | app | 箇所 | 現在の型 | enum の型 | 連動して直す箇所 |
| --- | --- | --- | --- | --- | --- |
| A1 | calc | calc_spec.h:78 `calc_handler(int kind, ...)` | int | `calc_kind` | calc_const.h:36 の「ABI を維持するため int 型のまま」のコメント、calc.c:96、mock_calc とシグネチャ表 |
| A2 | cplat | account.h:82 `cplat_account_id.kind` | uint32_t | `cplat_account_kind` | 製品コードの `(uint32_t)` のキャスト約 12 か所、C++ のテストの `static_cast<uint32_t>` 約 41 か所、service-sample のテスト 1 か所 |
| A3 | cplat | session.h:74 `cplat_session_info.state` | uint32_t | `cplat_session_state` | session_linux.c と session_windows.c の変換関数、C++ のテスト約 11 か所 |
| A4 | cplat | sym_loader.h:283 `cplat_sym_loader_reject_get(..., int *reason)` | int * | `cplat_sym_loader_reject_reason *` | symLoaderResolveTest.cc の約 42 か所、mock_cplat とシグネチャ表 |
| A5 | cplat | trace_file.h:158 `cplat_trace_file_sink_write(..., int level, ...)` | int | `cplat_trace_level` | tracer.c の `(int)` のキャスト、内部関数、mock_cplat とシグネチャ表 |
| A6 | cplat | eventlog.h:102 `cplat_eventlog_sink_write(..., int level, ...)` | int | 判断待ち ([Q-012](261210-internal-enum-discussion.md#q-012-イベント-ログの書き込みの-level-の型)) | tracerTest.cc ほかの gmock の matcher 約 17 行 |

account と session で `uint32_t` を選んだ理由は、コメントにも設計の記録にも見つかりませんでした。設計の記録が固定しているのは構造体の大きさ (76、148 バイト) で、enum の型にしても変わりません。

**判断が要る箇所**: `cplat_local_time` の `ambiguous` ([Q-013](261210-internal-enum-discussion.md#q-013-ローカル日時の先後の指定の型)) と `is_dst` ([Q-014](261210-internal-enum-discussion.md#q-014-ローカル日時の夏時間の状態の型))。

**int のまま維持する公開箇所**: OS の値 (syslog の level と facility、ETW の level、seek の whence、open の flags と mode、I/O 優先度)、利用側が定義する ID の空間 (string catalog の `key` と `category`)、porter のワイヤー形式の `uint8_t` (Q-004 で注記を改める)、porter の `POTR_EVENT_ERROR` の原因コード、カウンター、真偽値、結果コード、比較結果、ビット集合。

**static_assert を置く公開の enum**: 62 個 (cplat 46、porter 8、calc 1、cjson の自作ラッパー 1、struct-meta 1、process-orchestration-sample 1、string-catalog-sample 2、doxygen-sample 2)。string-catalog-sample の 2 つは生成物なので、生成元 (`app/cplat/bin_internal/string_catalog_gen.py`) を直します。値が int に収まらない enum はありません。

**他の言語**: .NET の束縛は calc.net の `CalcHandler(int kind, ...)` だけで、C# の enum の基底型は int のため ABI は変わらず、変更は必須ではありません。C++ の呼び出し元はすべて test/ 配下です。mock のヘッダーを変えるため、提供元の app で make してから利用側の app をテストします。

## 観点別の確認

- 目的・利用者 (確認済み)。保守者が宣言から排他的な状態の集合を識別できるようにします。
- 範囲・境界 (確認済み、Q-012〜Q-014)。[Q-001](261210-internal-enum-discussion.md#q-001-追従対象の洗い出し)、[Q-002](261210-internal-enum-discussion.md#q-002-内部関数の型)。
- 入力・根拠 (確認済み)。共通規範と上記 4 app の実装を参照しました。
- 整合性・依存関係 (確認済み、規範の文を改める。Q-010)。内部関数へ及ぶ範囲は [Q-002](261210-internal-enum-discussion.md#q-002-内部関数の型) で確定しました。
- 実現性・例外 (確認済み、新設する enum の名前は Q-005、Q-006、構造体の並びは Q-015)。既存の適用例があり、格納型を指定する境界は候補ごとに確認できます。
- 受入条件・検証 (確認済み)。候補調査の完了範囲は [Q-001](261210-internal-enum-discussion.md#q-001-追従対象の洗い出し) で確定しました。

## 質問一覧

- [Q-001](261210-internal-enum-discussion.md#q-001-追従対象の洗い出し) 解決済み。LADR-002 に反映しました。
- [Q-002](261210-internal-enum-discussion.md#q-002-内部関数の型) 解決済み。LADR-003 に反映しました。
- [Q-003](261210-internal-enum-discussion.md#q-003-公開の型の規則と実態の食い違い) 公開の型の規則と実態の食い違い。解決済み。LADR-004 に反映しました。
- [Q-004](261210-internal-enum-discussion.md#q-004-porter-の-uint8_t-を指定するコメント) porter の uint8_t を指定するコメント。解決済み。LADR-005 に反映しました。
- [Q-005](261210-internal-enum-discussion.md#q-005-shutdown-relay-の-enum-の名前) shutdown relay の enum の名前。解決済み。LADR-006 に反映しました。
- [Q-006](261210-internal-enum-discussion.md#q-006-tz-規則の種別の-enum-の名前) TZ 規則の種別の enum の名前。解決済み。LADR-007 に反映しました。
- [Q-007](261210-internal-enum-discussion.md#q-007-拒否なしを表す-0-の扱い) 拒否なしを表す 0 の扱い。解決済み。LADR-008 に反映しました。
- [Q-008](261210-internal-enum-discussion.md#q-008-filter-の-uint8_t-の関数群) filter の uint8_t の関数群。解決済み。LADR-009 に反映しました。
- [Q-009](261210-internal-enum-discussion.md#q-009-判断が分かれる箇所の扱い) 判断が分かれる箇所の扱い。解決済み。LADR-010 に反映しました。
- [Q-010](261210-internal-enum-discussion.md#q-010-公開の型の規則を寄せる方向) 公開の型の規則を寄せる方向。解決済み。LADR-004 に反映しました。
- [Q-011](261210-internal-enum-discussion.md#q-011-固定幅の公開メンバーの扱い) 固定幅の公開メンバーの扱い。解決済み。LADR-011 に反映しました。
- [Q-012](261210-internal-enum-discussion.md#q-012-イベント-ログの書き込みの-level-の型) イベント ログの書き込みの level の型。解決済み。LADR-012 に反映しました。
- [Q-013](261210-internal-enum-discussion.md#q-013-ローカル日時の先後の指定の型) ローカル日時の先後の指定の型。解決済み。LADR-013 に反映しました。
- [Q-014](261210-internal-enum-discussion.md#q-014-ローカル日時の夏時間の状態の型) ローカル日時の夏時間の状態の型。解決済み。LADR-014 に反映しました。
- [Q-015](261210-internal-enum-discussion.md#q-015-ローカル日時の構造体の並び) ローカル日時の構造体の並び。解決済み。LADR-015 に反映しました。
- [Q-016](261210-internal-enum-discussion.md#q-016-struct-meta-の生成器が出力する-enum-の大きさの保証) struct-meta の生成器が出力する enum の大きさの保証。解決済み。LADR-016 に反映しました。

## 対象成果物と合意版

第 1 ゲートの合意版は検討用 Markdown 第 2 版、第 2 ゲートは未承認です。受入条件案は、規範で宣言型と定義場所を判断でき、対象 app ごとに候補の処置、維持理由、局所検証結果を説明できることです。

## 経緯

- 2026-12-10 07:39:04 JST 規範追記と app 追従の計画を開始しました。

- 2026-12-10 07:43:00 JST 保存された両回答を確認しました。

- 2026-12-10 07:43:00 JST 第 1 ゲートを通過しました。

- 2026-12-10 07:43:00 JST 最終仕様を作成し、第 2 ゲートの承認待ちに移りました。

- 2026-12-10 07:46:44 JST claude code (c-mod-main-wsl) が案件を引き取りました。規範の文を既存の箇条の書き換えに改め、変更する箇所を第 2 ゲートの後に決める構成を見直すため、候補一覧の調査に戻しました。作業 WBS を詳細化しました。07:43:00 の 3 件の経緯は、codex が同じ時刻でまとめて記録したものです。

- 2026-12-10 07:54 JST 候補一覧の調査 (Claude のサブエージェント) が終わり、結果を「候補一覧の調査結果」に記録しました。

- 2026-12-10 07:58:42 JST 判断が要る点を追加の質問 Q-003〜Q-009 として、検討用 Markdown の第 3 版に追記しました。

- 2026-12-10 08:01:43 JST Q-003〜Q-009 の回答が保存されました。

- 2026-12-10 08:01:50 JST 回答を検証し、Q-004〜Q-009 を解決済みとして LADR-005〜LADR-010 に記録しました。Q-003 (B: 公開の型も扱う) は、寄せる方向が一意に決まらないため未解決とし、Q-010 と Q-011 を第 4 版に追記しました。

- 2026-12-10 08:11:05 JST Q-010 と Q-011 の回答 (いずれも A) が保存されました。

- 2026-12-10 08:11:11 JST 回答を検証し、Q-003、Q-010、Q-011 を解決済みとして LADR-004 と LADR-011 に記録しました。第 4 版で第 1 ゲートを通過し、公開箇所の調査に着手しました。

- 2026-12-10 08:18:40 JST 公開箇所の調査 (Claude のサブエージェント) の結果を「公開箇所の調査結果」に記録し、判断が要る 3 点を Q-012〜Q-014 として第 5 版に追記しました。

- 2026-12-10 08:37:30 JST Q-012〜Q-014 の回答が保存されました。

- 2026-12-10 08:37:36 JST Q-012〜Q-014 を解決済みとして LADR-012〜LADR-014 に記録しました。Q-013 の B により構造体の並びの判断が生じたため、Q-015 を第 6 版に追記しました。

- 2026-12-10 08:42:09 JST Q-015 の回答 (A) が保存されました。

- 2026-12-10 08:42:14 JST Q-015 を解決済みとして LADR-015 に記録しました。未解決の質問がなくなり、6 観点を確認して第 6 版で第 1 ゲートを通過しました。最終仕様の作成に着手しました。

- 2026-12-10 08:44:23 JST 最終仕様を、内部と公開を合わせた変更の一覧、維持の一覧、作業の順序、受入条件で書き直し、第 2 ゲートの承認待ちにしました。

- 2026-12-10 09:13:43 JST Tetsuo Honda が最終仕様を承認しました (第 2 ゲート通過)。規範と cplat の変更を Claude のサブエージェントへ委譲しました。

- 2026-12-10 11:52:45 JST 規範と cplat の変更をサブエージェントから受け取り、最終仕様と照合しました。cplat の局所テスト 1,199 件と生成器のテスト 171 件が成功し、内容のある .warn と make doxy の警告はありません。仕様に列挙のない内部の解決結果の構造体 (clock_time_internal.h) も、規範に従い enum の型と明示の詰め物にしました。filter の生の値の検査関数と評価用の 1 バイト配列は、形式の格納として uint8_t のまま残しました (Q-008 と維持の一覧に一致)。Windows 専用のファイルは未コンパイルです。cplat 以外の app の変更を第 2 のサブエージェントへ委譲しました。

- 2026-12-10 13:33:50 JST cplat 以外の app の変更をサブエージェントから受け取り、照合しました。calc 36、porter 590、cjson 11、struct-meta 6、process-orchestration-sample 30、service-sample 2、string-catalog-sample 14 件のテストが成功し、内容のある .warn と make doxy の警告はありません。規範から一意に決まる 2 点 (porter の `fill_path_ping_state` の引数を `potr_ping_state` に、共通規範の const の例 `example_handler` の `kind` を `example_kind` に) をまとめ役が直し、porter の prod と potrConnectedThreadsTest で確認しました。一覧にない struct-meta の生成器を Q-016 として第 7 版に追記しました。

- 2026-12-10 17:45:50 JST Q-016 の回答 (A) が保存されました。

- 2026-12-10 17:51:49 JST Q-016 を LADR-016 に記録し、struct-meta の生成器に `<assert.h>` と `static_assert` の出力を加えました。structMetaGenEmitTest に確認を足し、struct-meta の prod と structMetaGenEmitTest、sampleTypesMetaTest、structMetaSampleTest が成功しました。生成物にも出力を確かめました。

- 2026-12-10 17:56:41 JST ユーザーの許可を受け、cplat 2d433e46、porter 9acac02、cjson d811f92、ルート 8bdb527b として [skip ci] 付きでコミットし、main へ push しました。c-mod-sub-win に MSVC での確認を依頼しました。

- 2026-12-10 21:28:05 JST c-mod-sub-win から Windows/MSVC での確認の合格の報告を受けました (ルート 8bdb527b)。cjson、cplat (Windows 専用のファイルを含む)、mock_cplat、porter (tcpServer_windows.c を含む)、struct-meta、process-orchestration-sample、string-catalog-sample、service-sample のビルドが rc=0 でした。cplat の account、session、service、trace、clock、sync、runtime、string_catalog、exportTest、trace-cliTest、etw-viewerTest、eventlog-registerTest、porter の 9 ディレクトリ、calc、struct-meta の 3 ディレクトリ、cjsonJsoncTest のテストがすべて成功し、内容のある .warn とログの warning、error はありません。doxygen-sample は Doxygen の文書用の app でビルド対象のソースを持たず、Linux の make doxy で確認済みです。受入条件と簡易 ADR を照合し、第 3 ゲートに移りました。

- 2026-12-10 23:43:52 JST Tetsuo Honda が成果物を承認しました (第 3 ゲート通過)。残課題がないため、案件の記録を past へ移します。

## 反映と検証の記録

実装例は候補の抽出に用いました。各 app の全件調査と局所テストは計画段階です。
