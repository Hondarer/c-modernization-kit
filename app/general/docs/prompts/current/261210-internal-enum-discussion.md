<!--
生成元: agree-before-implement スキル
文書種別: 検討用 Markdown (discussion)
最終更新日時: 2026-12-10 17:51:49 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53S9PCyM4B1NyxiMone
稼働 OS: Linux (WSL)
上流文書: `261210-internal-enum-overview.md` (全体管理文書)。削除されている場合があります。
下流文書: `261210-internal-enum-lightadr.md` (簡易 ADR)、`261210-internal-enum-design.md` (最終仕様)、`261210-internal-enum-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。ユーザーが編集した最新版を読み直し、上流文書の全体管理文書が存在する場合は、その再開手順に従って作業 WBS の `← **CURRENT**` の項目から再開します。存在しない場合は、各 Q の **Status** から未回答と未解決の Q を特定し、扱いをユーザーに確認してください。この文書には Q&A の本文だけを置き、新しい Q は末尾へ追記します。作業 WBS、質問一覧、観点別の確認などの管理情報をこの文書へ追加しないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261210 内部状態の列挙型 検討

## 明確化のための確認項目

### Q-001 追従対象の洗い出し

**Status**

解決済み

**Question**

既存の列挙型がない状態変数も、追従候補として洗い出しますか。

**Context**

struct-meta の build_entry.state にはすでに build_state があります。一方、整数リテラルやマクロで状態を表す箇所を含めると、値の意味と遷移を調べて新しい型を定義する作業が加わります。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 第一者管理の app の C 製品コード全体で、既存の列挙型の有無を問わず調べます。
- [ ] B: 最初の追従では、対応する列挙型がすでにある箇所に絞ります。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 07:42:11 JST

**Recommendation**

A を推奨します。規範の適用漏れを把握できます。真偽値、結果コード、組み合わせ可能なフラグは用途を読んで区別します。

**Assessment**

A の単一選択を確認しました。既存の列挙型の有無を問わず、第一者管理の app の C 製品コード全体を調べます。

### Q-002 内部関数の型

**Status**

解決済み

**Question**

対象の状態を受け渡す内部関数の引数や戻り値も、今回の追従対象に含めますか。

**Context**

cplat のサービス実装では、init_state メンバーとローカル変数に加え、ファイル内関数 notify_init_state の引数も int です。メンバーと変数だけを変更する場合、関数呼び出しの途中で型の情報が途切れます。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 状態を直接受け渡す内部関数まで含め、呼び出し元と共有範囲を確認します。
- [ ] B: 今回の規範と追従を内部メンバーとローカル変数に限定します。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 07:42:11 JST

**Recommendation**

A を推奨します。同じ状態が代入元から格納先まで追いやすくなります。成功・失敗の結果コードには既存規約を適用します。

**Assessment**

A の単一選択を確認しました。排他的な状態を直接受け渡す内部関数の引数・戻り値を含めます。成功・失敗の結果コードには既存規約を適用します。

### Q-003 公開の型の規則と実態の食い違い

**Status**

解決済み

**Question**

共通規範の「公開の関数の引数と構造体のメンバーの型は int のままとする」と、公開ヘッダーの実態が食い違っている点を、この案件で扱いますか。

**Context**

- **経緯と背景**: 引き取り後の候補一覧の調査 (全体管理文書の「候補一覧の調査結果」) で、公開ヘッダーがすでに enum の型を多く使っていると分かりました。
- **事実**: cplat の公開ヘッダーには、enum の型のメンバーが約 41 件、enum の型の引数を含む行が約 77 件あります (例: `cplat_process_options.termination_scope`、`cplat_hashtable_config.key_type`)。一方で `cplat_account_id.kind` と `cplat_session_info.state` は `uint32_t` で、表記が混在しています。porter (`potr_service_def.type` など)、struct-meta (`struct_meta_field.kind`)、process-orchestration-sample (`pos_child_status.state`) の公開ヘッダーも enum の型を使っています。
- **判断の影響**: 規範の理由 (enum の大きさがコンパイラに依存する) を保つなら公開ヘッダーの多数を直すことになり、ABI が変わります。規範を実態に合わせるなら、公開の enum の大きさを保証する方法 (`static_assert` など) を決める必要があります。どちらも、内部の型をそろえる今回の案件より大きな変更です。

**Answer**

選択方式: 単一選択

- [ ] A: (推奨) この案件では扱わない。食い違いをこの案件の残課題一覧に、別の案件で精査する項目として記録する。この案件の規範の文は、公開の型の文を変えずに残す。
- [x] B: この案件で扱い、公開の型の規則の見直しと公開ヘッダーの統一まで含める。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 案件の範囲を内部の型に保ち、ABI に関わる判断を別に精査することを優先します。  
理由: 公開の型は ABI と全 app の利用側に及び、規則のどちらに寄せるかを決めるにも追加の調査が要ります。内部の型の統一とは独立に進められます。

**Assessment**

B の選択を確認しました。補足はありません。この案件で、公開の型の規則の見直しと公開ヘッダーの統一まで扱います。ただし、規則をどちらに寄せるか (公開でも enum の型を使い大きさを保証するか、公開は int に統一するか) は B の文面から一意に決まらないため、[Q-010](#q-010-公開の型の規則を寄せる方向) で確認します。Q-010 の回答を受けて解決済みにします。

追記 (2026-12-10 08:11): [Q-010](#q-010-公開の型の規則を寄せる方向) の A により方向が決まったため、解決済みにしました。LADR-004 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、未解決として記録。
- 2026-12-10 08:11:11 JST: Q-010 の回答により解決済みに変更。

**Related**

- [Q-001](#q-001-追従対象の洗い出し)、[Q-004](#q-004-porter-の-uint8_t-を指定するコメント)

### Q-004 porter の uint8_t を指定するコメント

**Status**

解決済み

**Question**

porter の公開ヘッダーで「引数と構造体のメンバーの型は uint8_t のままとします」と書いた 2 つの enum について、内部関数の引数とローカル変数を enum の型にしますか。

**Context**

- **事実**: `porter/prod/include/porter/porter_const.h` の `potr_ping_state` (206 行) と `potr_flow_control_state` (235 行) のコメントが、引数とメンバーを `uint8_t` のままとすると定めています。このため両 enum は型として一度も使われていません。候補一覧の porter の内部関数とローカル変数 (約 11 か所) は、このコメントとぶつかります。
- **背景**: 値はペイロードの 1 バイトと、`cplat_atomic_u8` の配列に格納されます。格納先の型は、どちらの案でも `uint8_t` のまま残します。

```c
/* 案 A: 内部関数の引数は enum にし、ペイロードと atomic へ書く箇所だけ uint8_t にする */
static void notify_state(flow_account *account, potr_flow_control_state state);

/* 案 B: 現状どおり (コメントに従う) */
static void notify_state(flow_account *account, uint8_t state);
```

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 内部関数の引数、戻り値、ローカル変数を enum の型にし、コメントを「ペイロードと atomic の格納先は uint8_t とします」に改める。
- [ ] B: コメントに従って `uint8_t` のまま残し、境界のため維持する箇所に入れる。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 規範の新しい箇条と、型による状態の識別を優先します。  
理由: コメントの目的は 1 バイトの格納形式を守ることで、内部の受け渡しまで `uint8_t` にする必要はありません。格納の箇所で変換すれば、ワイヤーの形式は変わりません。

**Assessment**

A の選択を確認しました。補足はありません。porter の内部関数の引数、戻り値、ローカル変数を enum の型にし、porter_const.h の 2 つの enum のコメントを、ペイロードと atomic の格納先を uint8_t とする文に改めます。LADR-005 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-003](#q-003-公開の型の規則と実態の食い違い)

### Q-005 shutdown relay の enum の名前

**Status**

解決済み

**Question**

cplat の `CPLAT_INTERNAL_SHUTDOWN_RELAY_NONE` / `REQUEST` / `FORCED` (`include_internal/cplat/runtime/shutdown_relay.h` の `#define` の 0、1、2) を enum にするとき、型の名前を何にしますか。

**Context**

- **事実**: 3 つの値は `cplat_internal_shutdown_relay_check()` の戻り値で、中継の通知を受けていない、終了要求を受けて猶予の後に強制終了する、ハンドラーがすでに強制終了した (Windows)、を表します。成否の結果コードではありません。列挙子の名前は、既存の 3 つの名前をそのまま使います。

```c
typedef enum cplat_internal_shutdown_relay_notice
{
    CPLAT_INTERNAL_SHUTDOWN_RELAY_NONE = 0,
    CPLAT_INTERNAL_SHUTDOWN_RELAY_REQUEST = 1,
    CPLAT_INTERNAL_SHUTDOWN_RELAY_FORCED = 2
} cplat_internal_shutdown_relay_notice;
```

**Answer**

選択方式: 単一選択

- [x] A: (推奨) `cplat_internal_shutdown_relay_notice` (受けた通知の種類)
- [ ] B: `cplat_internal_shutdown_relay_result` (確認の結果)
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 値の実態 (受けた通知の種類) を名前に表すことを優先します。  
理由: `result` は成否の結果コードと読まれやすく、規範の結果コードの規約と紛れます。

**Assessment**

A の選択を確認しました。補足はありません。型名は `cplat_internal_shutdown_relay_notice` とし、列挙子は既存の 3 つの名前を使います。LADR-006 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、解決済みとして記録。

### Q-006 TZ 規則の種別の enum の名前

**Status**

解決済み

**Question**

cplat の `clock_local_rules_linux.c` の `clock_tz_posix_rule.kind` (直値の 0、1、2) に新設する enum の名前を、次の案にしますか。

**Context**

- **事実**: POSIX の TZ 文字列の切り替え日の 3 つの書式を表します。0 は `n` (0 始まりの通日、閏日を数える)、1 は `Jn` (1 始まりの通日、閏日を数えない)、2 は `Mm.w.d` (月、週、曜日) です。代入は 815、851、877 行、判定は 1174〜1187 行で、現在は直値です。同じファイルの中だけで使います。

```c
typedef enum clock_tz_posix_rule_kind
{
    CLOCK_TZ_POSIX_RULE_ZERO_BASED_DAY = 0, /* n */
    CLOCK_TZ_POSIX_RULE_JULIAN_DAY = 1,     /* Jn */
    CLOCK_TZ_POSIX_RULE_MONTH_WEEK_DAY = 2  /* Mm.w.d */
} clock_tz_posix_rule_kind;
```

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 上記の型名と列挙子名にする。
- [ ] B: 列挙子名を書式の字面に寄せ、`CLOCK_TZ_POSIX_RULE_N`、`CLOCK_TZ_POSIX_RULE_JN`、`CLOCK_TZ_POSIX_RULE_MWD` にする。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 略語を避け、値の意味を名前から読めることを優先します。  
理由: `N` や `MWD` は POSIX の書式を知らないと意味が分かりません。

**Assessment**

A の選択を確認しました。補足はありません。型名 `clock_tz_posix_rule_kind`、列挙子 `CLOCK_TZ_POSIX_RULE_ZERO_BASED_DAY`、`CLOCK_TZ_POSIX_RULE_JULIAN_DAY`、`CLOCK_TZ_POSIX_RULE_MONTH_WEEK_DAY` とします。LADR-007 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、解決済みとして記録。

### Q-007 拒否なしを表す 0 の扱い

**Status**

解決済み

**Question**

cplat の sym_loader の内部で「拒否なし」を 0 で表している出力引数とローカル変数を、どう enum の型にしますか。

**Context**

- **事実**: 公開の enum `cplat_sym_loader_reject_reason` (`include/cplat/runtime/sym_loader.h`) の列挙子は -1〜-7 で、0 に当たる列挙子がありません。内部の `open_configured_symbol(..., int *reason)`、`classify_one(..., int *reason)`、ローカル `int reason = 0` (`sym_loader_resolve.c`) は、0 を「拒否なし」に使っています。

```c
/* 案 A: 公開の enum に 0 の列挙子を足す */
CPLAT_SYM_LOADER_REJECT_NONE = 0, /**< 拒否していないことを表します。 */

/* 案 B: 公開の enum は変えず、拒否の有無を別の真偽値で返す */
static int classify_one(..., int *rejected_out, cplat_sym_loader_reject_reason *reason_out);
```

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 公開の enum に `CPLAT_SYM_LOADER_REJECT_NONE = 0` を足し、内部を enum の型にする。
- [ ] B: 公開の enum は変えず、拒否の有無を別の真偽値で返す形に内部関数を改める。
- [ ] C: 0 を使う箇所は `int` のまま残し、境界のため維持する箇所に入れる。
- [ ] D: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 内部の型の統一と、変更量の少なさを優先します。  
理由: 列挙子の追加は既存の値を変えず、公開 API の `int *reason` の値の範囲も変わりません。B は内部関数の形を変える量が大きくなります。filter の優先度の「根」(0) も同じ形で、内部の enum (`libsrc` の filter.h) に `STRING_CATALOG_FILTER_PRECEDENCE_ROOT = 0` を足します ([Q-008](#q-008-filter-の-uint8_t-の関数群) で変更する場合)。

**Assessment**

A の選択を確認しました。補足はありません。公開の enum に `CPLAT_SYM_LOADER_REJECT_NONE = 0` を足し、内部を enum の型にします。filter の優先度の根 (0) も、Q-008 の A により内部の enum に列挙子を足します。LADR-008 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、解決済みとして記録。

### Q-008 filter の uint8_t の関数群

**Status**

解決済み

**Question**

cplat の string_catalog の filter で、イメージのバイナリ形式から読んだ値を受け渡す内部関数の `uint8_t` の引数、戻り値、ローカル変数 (約 20 か所) を enum の型にしますか。

**Context**

- **事実**: 命令と定数の見出し (`libsrc` の filter.h:207-220 の `uint8_t opcode`、`operator_kind`、`kind`、`field`) はイメージのバイナリ形式の欄で、どの案でも維持します。それを受け渡す内部関数 (filter_image.c、filter_describe.c、filter_slot.c、filter_compile.c) の引数は、検証前の生の値を受けることがあります。enum の型にすると、イメージから読む箇所で値を検査してから変換する順序にする必要があります。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 検証を終えた値を受け渡す関数は enum の型にし、生の値を検証する関数だけ `uint8_t` のまま残す。
- [ ] B: すべて `uint8_t` のまま残し、境界のため維持する箇所に入れる。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 型による状態の識別を、変更量の少なさより優先します。  
理由: 生の値の検証と、検証済みの値の処理を型で区別できます。ワイヤーと同じく、変換の箇所が検証の箇所と一致します。

**Assessment**

A の選択を確認しました。補足はありません。検証を終えた値を受け渡す関数は enum の型にし、生の値を検証する関数とバイナリ形式の欄は uint8_t のまま残します。LADR-009 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、解決済みとして記録。

### Q-009 判断が分かれる箇所の扱い

**Status**

解決済み

**Question**

全体管理文書の「候補一覧の調査結果」の「判断が分かれる箇所」の表 (10 件) の処置案を採用しますか。

**Context**

- 調査で、状態の集合とも添字や真偽値とも読める箇所が 10 件見つかりました。処置案は、8 件を維持 (添字、真偽値、比較結果、検証のための写し、格納形式) とし、cjson の字句の状態の 3 つの真偽値を enum 1 つに置き換え、porter の `s_trace_state` は型を維持して値に名前を付ける、です。
- 表の番号を指定して、個別に処置を変えることもできます。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 表の処置案のとおりにする。
- [ ] B: 表の処置案を採用し、補足に書いた番号だけ処置を変える。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:01:43 JST

**Recommendation**

推奨: A  
優先した基準: 規範の箇条の対象 (互いに排他的な状態や種別) に当てはまるかを、コードの使い方から判断しました。  
理由: 維持する 8 件は、値を添字や比較結果として使うか、境界の検査のための写しです。cjson の 3 つの真偽値は同時に真にならない状態の組で、箇条の対象に当たります。

**Assessment**

A の選択を確認しました。補足はありません。全体管理文書の「判断が分かれる箇所」の表の処置案のとおりにします。LADR-010 に記録します。

**History**

- 2026-12-10 07:57:09 JST: 引き取り後の候補一覧の調査から質問を作成・提示。
- 2026-12-10 08:01:43 JST: Tetsuo Honda が回答して保存。
- 2026-12-10 08:01:50 JST: 回答を検証し、解決済みとして記録。

### Q-010 公開の型の規則を寄せる方向

**Status**

解決済み

**Question**

[Q-003](#q-003-公開の型の規則と実態の食い違い) で公開の型の規則も見直すことになりました。公開の関数の引数と構造体のメンバーの型を、どちらへそろえますか。

**Context**

- **現行の規範**: 「公開の関数の引数と構造体のメンバーの型は、int のままとします (enum の型の大きさがコンパイラに依存するため)」。
- **実態**: cplat の公開ヘッダーには enum の型のメンバーが約 41 件、enum の型の引数を含む行が約 77 件あります。porter、struct-meta、process-orchestration-sample の公開ヘッダーも enum の型を使っています。一方で int や uint32_t のままの公開箇所もあります (calc の `calc_handler(int kind)`、cplat の trace の `int level`、sym_loader の `int *reason`、`cplat_account_id.kind` と `cplat_session_info.state` の uint32_t)。
- **enum の大きさ**: C の規格では enum の型の大きさは処理系が決めます。対象の Linux/GCC と Windows/MSVC の x86_64 では、値が int に収まる enum は int と同じ 4 バイトです (GCC の `-fshort-enums` を使わない限り)。公開ヘッダーで `static_assert(sizeof(型) == sizeof(int), ...)` を書けば、前提が崩れたときにビルドで検出できます。
- **C++ の利用側**: C++ では int のポインターを enum のポインターへ暗黙に変換できません。`int *reason` を enum のポインターに変えると、C++ の呼び出し元は宣言を直す必要があります。

```c
/* 案 A: 公開でも enum の型を使い、大きさを公開ヘッダーで保証する */
typedef enum cplat_trace_level { /* ... */ } cplat_trace_level;
static_assert(sizeof(cplat_trace_level) == sizeof(int), "cplat_trace_level must be int-sized");
int cplat_eventlog_sink_write(cplat_trace_level level, const char *text);

/* 案 B: 公開は int に統一し、enum の型は値の定義だけに使う */
int cplat_eventlog_sink_write(int level, const char *text);
struct cplat_process_options { int termination_scope; /* ... */ };
```

- **変更の量**: A は int のままの公開箇所 (上記の数か所と、その呼び出し元) を enum の型に変えます。B は enum の型の公開箇所 (cplat だけで 100 か所を超える) を int に変えます。どちらも公開の型の宣言が変わりますが、x86_64 の 2 環境では大きさと配置は変わりません。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) 公開でも enum の型を使う。公開ヘッダーで enum の大きさが int と同じことを `static_assert` で保証し、規範の文もそう改める。int のままの公開箇所を enum の型へ移す。
- [ ] B: 公開は int に統一する。enum の型の公開箇所を int へ移し、規範の文は現行のまま保つ。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:11:05 JST

**Recommendation**

推奨: A  
優先した基準: 正しい最終形と、型による状態の識別を、変更量の少なさより優先します。  
理由: 公開の宣言から値の集合が読み取れ、規範の懸念 (大きさの依存) は `static_assert` でビルド時に検出できます。実態の多数派も enum の型なので、変更箇所も A のほうが少なくなります。

**Assessment**

A の選択を確認しました。補足はありません。公開でも enum の型を使い、公開ヘッダーで enum の大きさが int と同じことを `static_assert` で保証します。規範の文もそう改め、int のままの公開箇所を enum の型へ移します。LADR-004 に記録します。

**History**

- 2026-12-10 08:01:50 JST: Q-003 の回答から質問を作成・提示。
- 2026-12-10 08:11:05 JST: Tetsuo Honda が A を選択して保存。
- 2026-12-10 08:11:11 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-003](#q-003-公開の型の規則と実態の食い違い)、[Q-011](#q-011-固定幅の公開メンバーの扱い)

### Q-011 固定幅の公開メンバーの扱い

**Status**

解決済み

**Question**

[Q-010](#q-010-公開の型の規則を寄せる方向) で A (公開でも enum の型) を選ぶ場合、固定幅の整数型で宣言している公開メンバー (`cplat_account_id.kind` と `cplat_session_info.state` の uint32_t) も enum の型にしますか。

**Context**

- **事実**: 2 つのメンバーは uint32_t で、値の集合は `cplat_account_kind` と `cplat_session_state` です。enum の型にすると大きさは同じ 4 バイトですが、符号が付きます (値はどれも正)。構造体の配置は変わりません。
- **固定幅の理由**: 宣言のコメントや設計の記録に固定幅を選んだ理由が書かれていれば、それに従う必要があります。これは回答を受けてから実装の前に確認し、理由が見つかった場合は報告します。
- Q-010 で B を選ぶ場合、この質問は不要です (どちらも int へ寄せる対象になります)。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) enum の型にする。
- [ ] B: 固定幅の uint32_t のまま残し、境界のため維持する箇所に入れる。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:11:05 JST

**Recommendation**

推奨: A  
優先した基準: 公開ヘッダーの表記の統一を優先します。  
理由: 固定幅が必要なのは、ワイヤーや永続化の形式に直接書き出す場合です。2 つのメンバーは API の結果を返す構造体で、その用途は確認できていません。

**Assessment**

A の選択を確認しました。補足はありません。`cplat_account_id.kind` と `cplat_session_info.state` も enum の型にします。固定幅を選んだ理由が記録にないかは、最終仕様の作成時に確認します。LADR-011 に記録します。

**History**

- 2026-12-10 08:01:50 JST: Q-003 の回答から質問を作成・提示。
- 2026-12-10 08:11:05 JST: Tetsuo Honda が A を選択して保存。
- 2026-12-10 08:11:11 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-010](#q-010-公開の型の規則を寄せる方向)

### Q-012 イベント ログの書き込みの level の型

**Status**

解決済み

**Question**

cplat の公開 API `cplat_eventlog_sink_write(cplat_eventlog_sink *handle, int level, ...)` の `level` を、`cplat_trace_level` の型にしますか。

**Context**

- **事実**: 文書は「トレース レベル (0=CRITICAL / 1=ERROR / 2=WARNING ...)」と書いています。呼び出し元の `tracer.c` の `to_eventlog_level` は `CPLAT_TRACE_LEVEL_*` の 0〜5 を int で渡し、`FORCE_*` は通常のレベルに寄せます。受け側の `trace_eventlog.c` は範囲外の値を Information として扱います。つまり `cplat_trace_level` の一部を受ける引数です。
- **影響**: enum の型にすると、`NONE` や `FORCE_*` を渡した場合の扱い (現在どおり Information) を Doxygen に明記します。C++ のテスト (tracerTest.cc と tracerCoverageTest.cc の約 17 行) の gmock の matcher が `(int)` のキャストと整数リテラルを使っているため、列挙子へ直します。mock_cplat の宣言とシグネチャ表も直します。
- 同じ形の `cplat_trace_file_sink_write(..., int level, ...)` は値が `cplat_trace_level` そのもので、Q-010 の決定どおり enum の型にします。syslog と ETW の `int level` は OS の値なので int のまま残します。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) `cplat_trace_level` の型にし、範囲外の列挙子を渡した場合は Information として扱うことを Doxygen に明記する。
- [ ] B: int のまま残し、境界のため維持する箇所に入れる (イベント ログ固有の値の範囲として扱う)。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:37:30 JST

**Recommendation**

推奨: A  
優先した基準: 値の集合が既存の enum の部分集合である引数は、その enum の型で表すことを優先します。  
理由: 渡す値は `cplat_trace_level` の列挙子で、別の値の空間 (OS の値) ではありません。範囲外の扱いは現在の実装のまま文書化できます。

**Assessment**

A の選択を確認しました。補足はありません。`cplat_eventlog_sink_write` の `level` を `cplat_trace_level` の型にし、範囲外の列挙子 (`NONE`、`FORCE_*`) は現在どおり Information として扱うことを Doxygen に明記します。 LADR-012 に記録します。

**History**

- 2026-12-10 08:27 JST: 公開箇所の調査から質問を作成・提示。
- 2026-12-10 08:37:30 JST: Tetsuo Honda が A を選択して保存。
- 2026-12-10 08:37:36 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-010](#q-010-公開の型の規則を寄せる方向)

### Q-013 ローカル日時の先後の指定の型

**Status**

解決済み

**Question**

cplat の `cplat_local_time` の先後の指定 (`ambiguous`) を、enum の型で表しますか。

**Context**

- **事実**: 夏時間の切り替えで同じ時刻が 2 回現れるとき、先 (0) と後 (1) のどちらかを指定します。公開の構造体メンバー `uint8_t ambiguous` (local_time.h:72) と、関数の引数 `cplat_local_time_from_civil_with_ambiguous(..., int ambiguous)`、`cplat_local_time_set_ambiguous(..., int)`、`cplat_local_time_get_ambiguous(..., int *)` があります。
- **規範**: 規範 R5 は「状態や種別を表す値は 0 と 1 でも例外にせず enum にする」としています。先と後は真偽ではなく 2 つの選択肢です。
- **配置**: 構造体のメンバーを enum の型にすると 1 バイトから 4 バイトになり、`cplat_local_time` の配置と大きさが変わります。メンバーだけ `uint8_t` のまま残せば、配置は変わりません。

```c
/* 案 A: 関数の引数と戻り値は enum、メンバーは 1 バイトの格納のまま */
typedef enum cplat_local_time_ambiguous { CPLAT_LOCAL_TIME_AMBIGUOUS_EARLIER = 0, CPLAT_LOCAL_TIME_AMBIGUOUS_LATER = 1 } cplat_local_time_ambiguous;
int cplat_local_time_set_ambiguous(cplat_local_time *value, cplat_local_time_ambiguous ambiguous);
uint8_t ambiguous; /* cplat_local_time_ambiguous の値 (配置を保つため 1 バイト) */
```

**Answer**

選択方式: 単一選択

- [ ] A: (推奨) enum を新設し、関数の引数と出力は enum の型にする。構造体のメンバーは配置を保つため `uint8_t` のまま残し、境界のため維持する箇所に入れる。
- [x] B: 構造体のメンバーも enum の型にする (配置と大きさが変わる)。
- [ ] C: 真偽の扱いとして int と `uint8_t` のまま残す。
- [ ] D: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:37:30 JST

**Recommendation**

推奨: A  
優先した基準: 規範 R5 への適合と、値型の構造体の配置の維持を優先します。  
理由: 呼び出し側が触れる引数で選択肢を型として示せます。メンバーは値型の構造体の 1 バイトの格納で、porter のペイロードと同じく格納形式として扱えます。enum の名前と列挙子名は、A を選んだ場合に案のとおりでよいか、補足で変更を書けます。

**Assessment**

B の選択を確認しました。補足はありません。enum を新設し (名前と列挙子は Context の案 `cplat_local_time_ambiguous`、`CPLAT_LOCAL_TIME_AMBIGUOUS_EARLIER`、`CPLAT_LOCAL_TIME_AMBIGUOUS_LATER`。他の案は示していません)、関数の引数と出力に加えて構造体のメンバーも enum の型にします。メンバーが 4 バイトになるため、`cplat_local_time` の大きさは 32 から 40 バイトに変わります。メンバーの並びと詰め物の扱いは一意に決まらないため、[Q-015](#q-015-ローカル日時の構造体の並び) で確認します。 LADR-013 に記録します。

**History**

- 2026-12-10 08:27 JST: 公開箇所の調査から質問を作成・提示。
- 2026-12-10 08:37:30 JST: Tetsuo Honda が B を選択して保存。
- 2026-12-10 08:37:36 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-014](#q-014-ローカル日時の夏時間の状態の型)

### Q-014 ローカル日時の夏時間の状態の型

**Status**

解決済み

**Question**

cplat の `cplat_local_time` の `int8_t is_dst` (未計算 -1、標準時 0、夏時間 1) を、enum の型で表しますか。

**Context**

- **事実**: 3 つの値を取る状態で、C の `struct tm` の `tm_isdst` と同じ取り決めです。公開の構造体メンバー (local_time.h:71) で、1 バイトです。
- **配置**: enum の型にすると 4 バイトになり、構造体の配置と大きさが変わります。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) `int8_t` のまま残し、`tm_isdst` と同じ取り決めの格納として境界のため維持する箇所に入れる。
- [ ] B: enum を新設し、取得する関数がある場合はその引数と戻り値を enum の型にする。メンバーは `int8_t` のまま残す。
- [ ] C: メンバーも enum の型にする (配置と大きさが変わる)。
- [ ] D: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:37:30 JST

**Recommendation**

推奨: A  
優先した基準: 標準 C の取り決めとの対応と、値型の構造体の配置の維持を優先します。  
理由: `tm_isdst` の値をそのまま写す格納で、標準の取り決めを知る読み手にはそのほうが分かりやすく、配置も変わりません。

**Assessment**

A の選択を確認しました。補足はありません。`is_dst` は `int8_t` のまま残し、`tm_isdst` と同じ取り決めの格納として境界のため維持する箇所に入れます。 LADR-014 に記録します。

**History**

- 2026-12-10 08:27 JST: 公開箇所の調査から質問を作成・提示。
- 2026-12-10 08:37:30 JST: Tetsuo Honda が A を選択して保存。
- 2026-12-10 08:37:36 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-013](#q-013-ローカル日時の先後の指定の型)

### Q-015 ローカル日時の構造体の並び

**Status**

解決済み

**Question**

[Q-013](#q-013-ローカル日時の先後の指定の型) の B により `cplat_local_time.ambiguous` が 4 バイトの enum になります。構造体のメンバーの並びと詰め物を、どちらにしますか。

**Context**

- **事実**: 現在の `cplat_local_time` は 32 バイトです (`local_time.c:21` の `static_assert` と localTimeTest で固定)。並びは `utc` (16)、`utc_offset_seconds` (4)、`year` (2)、`month`〜`weekday` (各 1、計 6)、`is_dst` (1)、`ambiguous` (1)、`state` (1)、`reserved` (1) です。
- **影響**: `ambiguous` が 4 バイトで 4 バイト境界に置かれるため、どの並びでも大きさは 40 バイトになります (構造体全体は `utc` の 8 バイト境界にそろう)。違いは、詰め物を暗黙にするか、明示の予約領域にするかです。

```c
/* 案 A: ambiguous を 4 バイトのメンバーの並びへ移し、末尾の詰め物を明示する (40 バイト) */
cplat_utc_time utc;                    /* 0  */
int32_t utc_offset_seconds;            /* 16 */
cplat_local_time_ambiguous ambiguous;  /* 20 */
uint16_t year;                         /* 24 */
uint8_t month, day, hour, minute, second, weekday; /* 26〜31 */
int8_t is_dst;                         /* 32 */
uint8_t state;                         /* 33 */
uint8_t reserved[6];                   /* 34〜39 (0 固定) */

/* 案 B: 並びを変えず、ambiguous の前後に暗黙の詰め物が入る (40 バイト) */
/* ... int8_t is_dst; (28) [詰め物 3] ambiguous (32) state (36) reserved (37) [詰め物 2] */
```

**Answer**

選択方式: 単一選択

- [x] A: (推奨) `ambiguous` を `utc_offset_seconds` の後へ移し、末尾の `reserved` を 6 バイトの配列にして詰め物を明示する。大きさの `static_assert` とテストを 40 に改める。
- [ ] B: 並びを変えず、暗黙の詰め物を許す。大きさの `static_assert` とテストを 40 に改める。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足: 暗黙の padding は規範で禁止されている。

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 08:42:09 JST

**Recommendation**

推奨: A  
優先した基準: 構造体の配置を読みやすく保ち、暗黙の詰め物を作らないことを優先します (規範 R6 の丸めの理由と同じ考え方)。  
理由: 暗黙の詰め物は値の比較や複写で未初期化の領域になり得ます。明示の予約領域は既存の `reserved` (0 固定) と同じ扱いにできます。

**Assessment**

A の選択を確認しました。補足 (暗黙の詰め物は規範で禁止されている) は A の趣旨と一致します。`ambiguous` を `utc_offset_seconds` の後へ移し、末尾の `reserved` を 6 バイトの配列にして詰め物を明示し、大きさの `static_assert` とテストを 40 に改めます。LADR-015 に記録します。

**History**

- 2026-12-10 08:37:36 JST: Q-013 の回答から質問を作成・提示。
- 2026-12-10 08:42:09 JST: Tetsuo Honda が A を選択して保存。
- 2026-12-10 08:42:14 JST: 回答を検証し、解決済みとして記録。

**Related**

- [Q-013](#q-013-ローカル日時の先後の指定の型)

### Q-016 struct-meta の生成器が出力する enum の大きさの保証

**Status**

解決済み

**Question**

struct-meta の生成器 (`struct_meta_gen_emit.c`) が生成ヘッダーへ出力する `typedef enum <stem>_meta_id` にも、大きさの `static_assert` を出力させますか。

**Context**

- **事実**: 最終仕様は string catalog の生成器 (`string_catalog_gen.py`) だけを直す対象にしており、struct-meta の生成器は変更と維持のどちらの一覧にもありません。実装中に見つかりました。
- **事実**: `<stem>_meta_id` は生成ヘッダーの公開関数 `<stem>_meta_get(<stem>_meta_id id)` の引数の型です。生成ヘッダーは利用側が自分の公開ヘッダーとして配置できます。
- string catalog の生成器は、公開とコマンド用のどちらの生成ヘッダーにも `static_assert` を出力するように直しました。

**Answer**

選択方式: 単一選択

- [x] A: (推奨) struct-meta の生成器も `<assert.h>` と `static_assert(sizeof(<stem>_meta_id) == sizeof(int), ...)` を出力するように直し、生成器のテストと生成物を更新する。
- [ ] B: 変更しない (生成物の enum は対象外として、維持の一覧に入れる)。
- [ ] C: その他
- [ ] X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時 (ファイル保存時刻): 2026-12-10 17:45:50 JST

**Recommendation**

推奨: A  
優先した基準: 2 つの生成器を同じ規則で扱い、公開の関数の引数になる enum の大きさを保証することを優先します。  
理由: string catalog の生成器と扱いが分かれる理由がなく、変更は生成器の出力 1 か所とそのテストに限られます。

**Assessment**

A の選択を確認しました。補足はありません。LADR-016 に記録します。

**History**

- 2026-12-10 13:33:50 JST: cplat 以外の app の実装の照合で見つかり、質問を作成・提示。
- 2026-12-10 17:45:50 JST: Tetsuo Honda が A を選択して保存。
- 2026-12-10 17:51:49 JST: 回答を検証し、解決済みとして記録。
