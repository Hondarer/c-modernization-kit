<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-10 17:51:49 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53S9PCyM4B1NyxiMone
稼働 OS: Linux (WSL)
上流文書: `261210-internal-enum-overview.md` (全体管理文書)、`261210-internal-enum-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261210 内部状態の列挙型 簡易 ADR

## 決定事項一覧

- [LADR-001 内部状態の宣言型](#ladr-001-内部状態の宣言型)

- [LADR-002 追従対象の洗い出し](#ladr-002-追従対象の洗い出し)

- [LADR-003 内部関数の型](#ladr-003-内部関数の型)

- [LADR-004 公開の型の規則と公開ヘッダーの統一](#ladr-004-公開の型の規則と公開ヘッダーの統一)

- [LADR-005 porter の uint8_t を指定するコメント](#ladr-005-porter-の-uint8_t-を指定するコメント)

- [LADR-006 shutdown relay の enum の名前](#ladr-006-shutdown-relay-の-enum-の名前)

- [LADR-007 TZ 規則の種別の enum の名前](#ladr-007-tz-規則の種別の-enum-の名前)

- [LADR-008 拒否なしを表す 0 の扱い](#ladr-008-拒否なしを表す-0-の扱い)

- [LADR-009 filter の uint8_t の関数群](#ladr-009-filter-の-uint8_t-の関数群)

- [LADR-010 判断が分かれる箇所の扱い](#ladr-010-判断が分かれる箇所の扱い)

- [LADR-011 固定幅の公開メンバー](#ladr-011-固定幅の公開メンバー)

- [LADR-012 イベント ログの書き込みの level](#ladr-012-イベント-ログの書き込みの-level)

- [LADR-013 ローカル日時の先後の指定](#ladr-013-ローカル日時の先後の指定)

- [LADR-014 ローカル日時の夏時間の状態](#ladr-014-ローカル日時の夏時間の状態)

- [LADR-015 ローカル日時の構造体の並び](#ladr-015-ローカル日時の構造体の並び)

- [LADR-016 struct-meta の生成器の enum](#ladr-016-struct-meta-の生成器の-enum)

## LADR-001 内部状態の宣言型

### 背景と課題

内部状態を int で宣言すると、どの列挙値を保持するかを代入箇所やコメントから読み取る必要があります。

### 得られた事実

[共通規範](../../coding-guideline.md#名前付きの整数定数) は排他的な値の集合と公開側の格納型を定めています。[struct-meta の実装](../../../../struct-meta/prod/libsrc/struct_meta/catalog/build.c) は内部メンバーのコメントで列挙型との対応を示しています。

### 決定

排他的な状態・種別を保持する内部メンバーとローカル変数には、対応する enum 型を原則として使う方針で規範追記と app の追従を計画します。

### 経緯

ユーザーは本対話でこの原則を明示し、単一の .c 内に定義を置く場合の可読性に言及したうえで、規範追記と追従計画の立案を依頼しました。

## LADR-002 追従対象の洗い出し

### 背景と課題

列挙型がある箇所だけを検索すると、整数リテラルで表した状態を見落とします。

### 得られた事実

[struct-meta の構築処理](../../../../struct-meta/prod/libsrc/struct_meta/catalog/build.c) では、列挙値を int 型のメンバーに格納します。

### 決定

既存の列挙型の有無を問わず、第一者管理の app の C 製品コード全体を調べます。

### 経緯

[Q-001](261210-internal-enum-discussion.md#q-001-追従対象の洗い出し) でユーザーが A を選択しました。

## LADR-003 内部関数の型

### 背景と課題

メンバーとローカル変数に加え、同じ状態を渡す関数の型も判断する必要があります。

### 得られた事実

[cplat のサービス初期化](../../../../cplat/prod/libsrc/cplat/service/service_linux_events.c) では、状態を内部関数に int 型で渡します。

### 決定

排他的な状態を直接受け渡す内部関数の引数・戻り値を含めます。成功・失敗の結果コードには既存規約を適用します。

### 経緯

[Q-002](261210-internal-enum-discussion.md#q-002-内部関数の型) でユーザーが A を選択しました。

## LADR-004 公開の型の規則と公開ヘッダーの統一

### 背景と課題

共通規範は公開の関数の引数と構造体のメンバーを int のままとしていますが、公開ヘッダーの多くはすでに enum の型を使っています。

### 得られた事実

cplat の公開ヘッダーには enum の型のメンバーが約 41 件、引数を含む行が約 77 件あります。porter、struct-meta、process-orchestration-sample も同様です。x86_64 の Linux/GCC と Windows/MSVC では、値が int に収まる enum は int と同じ 4 バイトです ([Q-003](261210-internal-enum-discussion.md#q-003-公開の型の規則と実態の食い違い)、[Q-010](261210-internal-enum-discussion.md#q-010-公開の型の規則を寄せる方向))。

### 決定

この案件で公開の型も扱います。公開でも enum の型を使い、公開ヘッダーで enum の大きさが int と同じことを `static_assert` で保証します。規範の文もそう改め、int のままの公開箇所を enum の型へ移します。

### 経緯

- 2026-12-10 08:11:05 JST [Q-003](261210-internal-enum-discussion.md#q-003-公開の型の規則と実態の食い違い) で B (この案件で扱う) を選択しました。方向は未定でした。
- 2026-12-10 08:11:05 JST [Q-010](261210-internal-enum-discussion.md#q-010-公開の型の規則を寄せる方向) で A を選択しました。補足なし。

## LADR-005 porter の uint8_t を指定するコメント

### 背景と課題

porter_const.h の `potr_ping_state` と `potr_flow_control_state` のコメントが、引数とメンバーを uint8_t のままとしています。

### 得られた事実

値はペイロードの 1 バイトと `cplat_atomic_u8` の配列に格納されます。両 enum は型として使われていません。 ([Q-004](261210-internal-enum-discussion.md#q-004-porter-の-uint8_t-を指定するコメント))

### 決定

porter の内部関数の引数、戻り値、ローカル変数を enum の型にします。2 つのコメントは「ペイロードと atomic の格納先は uint8_t とします」に改めます。格納先の型は変えません。

### 経緯

- 2026-12-10 08:01:43 JST [Q-004](261210-internal-enum-discussion.md#q-004-porter-の-uint8_t-を指定するコメント) でユーザーが A を選択しました。補足なし。

## LADR-006 shutdown relay の enum の名前

### 背景と課題

cplat の shutdown relay の 0、1、2 は `#define` で、enum がありません。

### 得られた事実

値は受けた通知の種類で、成否の結果コードではありません。 ([Q-005](261210-internal-enum-discussion.md#q-005-shutdown-relay-の-enum-の名前))

### 決定

型名を `cplat_internal_shutdown_relay_notice` とし、列挙子は `CPLAT_INTERNAL_SHUTDOWN_RELAY_NONE`、`REQUEST`、`FORCED` の既存の名前を使います。

### 経緯

- 2026-12-10 08:01:43 JST [Q-005](261210-internal-enum-discussion.md#q-005-shutdown-relay-の-enum-の名前) でユーザーが A を選択しました。補足なし。

## LADR-007 TZ 規則の種別の enum の名前

### 背景と課題

`clock_tz_posix_rule.kind` は直値の 0、1、2 です。

### 得られた事実

POSIX の TZ 文字列の n、Jn、Mm.w.d の書式を表します。 ([Q-006](261210-internal-enum-discussion.md#q-006-tz-規則の種別の-enum-の名前))

### 決定

型名を `clock_tz_posix_rule_kind`、列挙子を `CLOCK_TZ_POSIX_RULE_ZERO_BASED_DAY`、`CLOCK_TZ_POSIX_RULE_JULIAN_DAY`、`CLOCK_TZ_POSIX_RULE_MONTH_WEEK_DAY` とします。

### 経緯

- 2026-12-10 08:01:43 JST [Q-006](261210-internal-enum-discussion.md#q-006-tz-規則の種別の-enum-の名前) でユーザーが A を選択しました。補足なし。

## LADR-008 拒否なしを表す 0 の扱い

### 背景と課題

sym_loader の内部は「拒否なし」を 0 で表しますが、公開の `cplat_sym_loader_reject_reason` には 0 の列挙子がありません。

### 得られた事実

列挙子の追加は既存の値を変えません。 ([Q-007](261210-internal-enum-discussion.md#q-007-拒否なしを表す-0-の扱い))

### 決定

公開の enum に `CPLAT_SYM_LOADER_REJECT_NONE = 0` を足し、内部を enum の型にします。filter の優先度の根 (0) にも、内部の enum に列挙子を足します。

### 経緯

- 2026-12-10 08:01:43 JST [Q-007](261210-internal-enum-discussion.md#q-007-拒否なしを表す-0-の扱い) でユーザーが A を選択しました。補足なし。

## LADR-009 filter の uint8_t の関数群

### 背景と課題

filter の内部関数は、イメージのバイナリ形式から読んだ uint8_t の値を受け渡します。

### 得られた事実

見出しの欄はバイナリ形式で、生の値の検証も同じ関数群が行います。 ([Q-008](261210-internal-enum-discussion.md#q-008-filter-の-uint8_t-の関数群))

### 決定

検証を終えた値を受け渡す関数は enum の型にし、生の値を検証する関数とバイナリ形式の欄は uint8_t のまま残します。

### 経緯

- 2026-12-10 08:01:43 JST [Q-008](261210-internal-enum-discussion.md#q-008-filter-の-uint8_t-の関数群) でユーザーが A を選択しました。補足なし。

## LADR-010 判断が分かれる箇所の扱い

### 背景と課題

状態の集合とも、添字や真偽値とも読める箇所が 10 件ありました。

### 得られた事実

処置案は全体管理文書の「判断が分かれる箇所」の表にあります。 ([Q-009](261210-internal-enum-discussion.md#q-009-判断が分かれる箇所の扱い))

### 決定

表の処置案のとおりにします。8 件は維持し、cjson の字句の状態の 3 つの真偽値を enum 1 つに置き換え、porter の `s_trace_state` は型を維持して値に名前を付けます。

### 経緯

- 2026-12-10 08:01:43 JST [Q-009](261210-internal-enum-discussion.md#q-009-判断が分かれる箇所の扱い) でユーザーが A を選択しました。補足なし。

## LADR-011 固定幅の公開メンバー

### 背景と課題

cplat の `cplat_account_id.kind` と `cplat_session_info.state` は uint32_t で宣言されています。

### 得られた事実

値の集合は `cplat_account_kind` と `cplat_session_state` で、enum の型にしても大きさは 4 バイトのままです ([Q-011](261210-internal-enum-discussion.md#q-011-固定幅の公開メンバーの扱い))。

### 決定

2 つのメンバーも enum の型にします。

### 経緯

- 2026-12-10 08:11:05 JST [Q-011](261210-internal-enum-discussion.md#q-011-固定幅の公開メンバーの扱い) で A を選択しました。補足なし。

## LADR-012 イベント ログの書き込みの level

### 背景と課題

`cplat_eventlog_sink_write` の `int level` は、`cplat_trace_level` の一部 (0〜5) を受けます。

### 得られた事実

呼び出し元は `FORCE_*` を通常のレベルに寄せ、受け側は範囲外を Information として扱います。 ([Q-012](261210-internal-enum-discussion.md#q-012-イベント-ログの書き込みの-level-の型))

### 決定

`level` を `cplat_trace_level` の型にし、範囲外の列挙子は Information として扱うことを Doxygen に明記します。

### 経緯

- 2026-12-10 08:37:30 JST [Q-012](261210-internal-enum-discussion.md#q-012-イベント-ログの書き込みの-level-の型) でユーザーが A を選択しました。補足なし。

## LADR-013 ローカル日時の先後の指定

### 背景と課題

`cplat_local_time` の `ambiguous` (先 0、後 1) は、メンバーが `uint8_t`、関数の引数が int です。

### 得られた事実

規範 R5 は、0 と 1 でも状態や種別なら enum にするとしています。 ([Q-013](261210-internal-enum-discussion.md#q-013-ローカル日時の先後の指定の型))

### 決定

enum `cplat_local_time_ambiguous` (`CPLAT_LOCAL_TIME_AMBIGUOUS_EARLIER = 0`、`CPLAT_LOCAL_TIME_AMBIGUOUS_LATER = 1`) を新設し、関数の引数と出力、構造体のメンバーを enum の型にします。構造体の大きさは 32 から 40 バイトに変わります。並びは Q-015 で決めます。

### 経緯

- 2026-12-10 08:37:30 JST [Q-013](261210-internal-enum-discussion.md#q-013-ローカル日時の先後の指定の型) でユーザーが B を選択しました。補足なし。

## LADR-014 ローカル日時の夏時間の状態

### 背景と課題

`cplat_local_time.is_dst` は `int8_t` の -1、0、1 です。

### 得られた事実

標準 C の `tm_isdst` と同じ取り決めです。 ([Q-014](261210-internal-enum-discussion.md#q-014-ローカル日時の夏時間の状態の型))

### 決定

`int8_t` のまま残し、境界のため維持する箇所に入れます。

### 経緯

- 2026-12-10 08:37:30 JST [Q-014](261210-internal-enum-discussion.md#q-014-ローカル日時の夏時間の状態の型) でユーザーが A を選択しました。補足なし。

## LADR-015 ローカル日時の構造体の並び

### 背景と課題

`ambiguous` が 4 バイトの enum になり、`cplat_local_time` は 32 から 40 バイトになります。

### 得られた事実

どの並びでも 40 バイトで、違いは詰め物を暗黙にするか明示するかです。ユーザーの補足のとおり、暗黙の詰め物は規範で禁止されています ([Q-015](261210-internal-enum-discussion.md#q-015-ローカル日時の構造体の並び))。

### 決定

`ambiguous` を `utc_offset_seconds` の後へ移し、末尾の `reserved` を 6 バイトの配列にして詰め物を明示します。大きさの `static_assert` とテストを 40 に改めます。

### 経緯

- 2026-12-10 08:42:09 JST [Q-015](261210-internal-enum-discussion.md#q-015-ローカル日時の構造体の並び) でユーザーが A を選択しました。補足: 暗黙の padding は規範で禁止されている。

## LADR-016 struct-meta の生成器の enum

### 背景と課題

struct-meta の生成器が出力する `<stem>_meta_id` は、生成ヘッダーの公開関数の引数の型ですが、最終仕様の一覧にありませんでした。

### 得られた事実

string catalog の生成器は、すべての生成ヘッダーに `static_assert` を出力するように直しています ([Q-016](261210-internal-enum-discussion.md#q-016-struct-meta-の生成器が出力する-enum-の大きさの保証))。

### 決定

struct-meta の生成器も `<assert.h>` と `static_assert(sizeof(<stem>_meta_id) == sizeof(int), ...)` を出力し、生成器のテストで確かめます。

### 経緯

- 2026-12-10 17:45:50 JST [Q-016](261210-internal-enum-discussion.md#q-016-struct-meta-の生成器が出力する-enum-の大きさの保証) でユーザーが A を選択しました。補足なし。
