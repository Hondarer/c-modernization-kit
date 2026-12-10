<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-10 07:43:41 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53S9PCyM4B1NyxiMone
稼働 OS: Linux (WSL)
関連する上流文書 / 下流文書: 261210-output-buffer-size-overview.md、261210-output-buffer-size-discussion.md、261210-output-buffer-size-design.md、261210-output-buffer-size-backlog.md。未作成または削除されている場合があります。
再開手順: スキル、全体管理、最新の検討の順に読み、現在の WBS と差分を照合してください。
-->

# 261210 出力バッファーの公開サイズ 簡易 ADR

## 決定事項一覧

- LADR-001 共通コーディング規範への再発防止の反映

- LADR-002 公開定数の単位

- LADR-003 規範で定数を求める条件

- LADR-004 丸めの適用範囲

- LADR-005 既存配列の移行範囲

- LADR-006 公開定数の名前の表記

- LADR-007 丸めの理由の書き方

## LADR-001 共通コーディング規範への再発防止の反映

### 背景と課題

時刻の書式化に必要な配列長を利用者が個別に指定しています。

### 得られた事実

[porter-test](../../../../porter/prod/src/cmd/porter-test/porter-test.c) と [フィルター サンプル](../../../../string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c) は、同じ UTC 時刻の書式化に 48 バイトと 64 バイトの配列を使用しています。

### 決定

関連ソースと文書の修正計画に、共通コーディング規範への再発防止策を含めます。

### 経緯

- 出典は案件開始時のユーザー依頼です。規範へ反映する具体的な条件と公開定数の値は検討中です。

## LADR-002 公開定数の単位

### 背景と課題

書式ごとに必要な容量が異なります。

### 得られた事実

[Q-001](261210-output-buffer-size-discussion.md#q-001-公開定数の単位) の背景と回答で、ctime、UTC、ローカル時刻の必要容量はそれぞれ 26、最大 31、最大 36 バイトと確認しました。

### 決定

CPLAT_CTIME_BUFFER_SIZE は 32U、CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE は 32U、CPLAT_LOCAL_TIME_RFC3339_BUFFER_SIZE は 40U とします。3 関数それぞれに推奨容量を定義し、各関数の Doxygen で案内します。既存の最小容量と両立します。

### 経緯

- 2026-12-10 07:33:09 JST [Q-001](261210-output-buffer-size-discussion.md#q-001-公開定数の単位) で A を選択。補足: 扱う API の Doxygen で利用を案内すること
- 2026-12-10 07:43:36 JST [Q-005](261210-output-buffer-size-discussion.md#q-005-公開定数の名前の-buf-と-buffer) で A を選択。名前を BUF から BUFFER へ変更 (値と構成は維持)。

## LADR-003 規範で定数を求める条件

### 背景と課題

ラッパーの利用者にも確保に使う定数名を伝える必要があります。

### 得られた事実

[Q-002](261210-output-buffer-size-discussion.md#q-002-規範で定数を求める条件) の背景と回答で、既存定数を再利用する場合にも案内が必要と確認しました。

### 決定

固定形式で容量が決まる公開 API が対象です。既存の定数を使うラッパーでも、その関数の Doxygen で利用者に定数名を示します。

### 経緯

- 2026-12-10 07:33:09 JST [Q-002](261210-output-buffer-size-discussion.md#q-002-規範で定数を求める条件) で A を選択。補足: ラッパー関数で、既存の定数や公開型の #define 値を利用するケースでは、Doxygen でその define を案内すること。

## LADR-004 丸めの適用範囲

### 背景と課題

構造体のフィールド配置と容量の関係を規範で説明します。

### 得られた事実

[Q-003](261210-output-buffer-size-discussion.md#q-003-丸めの適用範囲) の背景と回答で、ユーザーが用途に応じて 4、2 バイトの丸めも許容することを確認しました。

### 決定

構造体に組み込む char 配列では 8 バイト単位を優先し、用途によって 4 または 2 バイトも選べます。これは配列長の選択であり、配置アドレスの保証は伴いません。

### 経緯

- 2026-12-10 07:33:09 JST [Q-003](261210-output-buffer-size-discussion.md#q-003-丸めの適用範囲) で A を選択。補足: 内容によっては、4 バイト、2 バイトの丸めでもよいが、char[] の場合は、アラインメントを考慮すると 8 バイトが望ましいと考えている。
- 2026-12-10 07:43:36 JST [Q-006](261210-output-buffer-size-discussion.md#q-006-8-バイト単位に切り上げる理由の書き方) で A を選択。理由の書き方を LADR-007 で決定。

## LADR-005 既存配列の移行範囲

### 背景と課題

利用者が各アプリで同じ出力用の容量を独自に指定しています。

### 得られた事実

[Q-004](261210-output-buffer-size-discussion.md#q-004-既存配列の移行範囲) の背景と回答で、通常の配列と境界を試す配列で用途が異なることを確認しました。

### 決定

通常の用途で重複する容量指定は本案件で移行します。専用書式と境界試験の容量には独立した根拠があります。

### 経緯

- 2026-12-10 07:33:09 JST [Q-004](261210-output-buffer-size-discussion.md#q-004-既存配列の移行範囲) で A を選択。補足: 原則本案件で直しきる。

## LADR-006 公開定数の名前の表記

### 背景と課題

Q-001 の案に含まれていた名前は `BUF` と略していましたが、cplat の既存の公開名は `BUFFER` と略さずに書いています。

### 得られた事実

[Q-005](261210-output-buffer-size-discussion.md#q-005-公開定数の名前の-buf-と-buffer) の背景のとおり、公開名 `CPLAT_ERR_BUFFER_TOO_SMALL` と内部定数 `CPLAT_INTERNAL_TRACE_TIMESTAMP_BUFFER_SIZE` は略さず、`BUF` は Windows の DllMain の内部定数 2 つだけです。

### 決定

公開定数は `CPLAT_CTIME_BUFFER_SIZE`、`CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE`、`CPLAT_LOCAL_TIME_RFC3339_BUFFER_SIZE` とします。

### 経緯

- 2026-12-10 07:43:36 JST [Q-005](261210-output-buffer-size-discussion.md#q-005-公開定数の名前の-buf-と-buffer) で A を選択。補足なし。

## LADR-007 丸めの理由の書き方

### 背景と課題

Q-003 の補足 (アラインメントを考慮すると 8 バイトが望ましい) と、最終仕様の文 (先頭アドレスのアラインメントは変わらない) の、どちらを理由として規範に書くかを確認しました。

### 得られた事実

char 配列のアラインメントは 1 で、長さの切り上げが効くのは後ろに続くメンバーの前の詰め物です ([Q-006](261210-output-buffer-size-discussion.md#q-006-8-バイト単位に切り上げる理由の書き方))。

### 決定

共通コーディング規範には、丸めの理由を「後ろに続くメンバーの前に詰め物を作らず、構造体の配置を読みやすく保つため」と書き、配列自体の先頭アドレスの境界は変わらないことを併記します。

### 経緯

- 2026-12-10 07:43:36 JST [Q-006](261210-output-buffer-size-discussion.md#q-006-8-バイト単位に切り上げる理由の書き方) で A を選択。補足なし。
