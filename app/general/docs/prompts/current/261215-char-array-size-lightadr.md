<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-16 10:48:05 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261215-char-array-size-overview.md`、`261215-char-array-size-discussion.md` (削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` がある場合はそこから進行位置を確認し、なければ単体の決定事項の記録として扱います。
-->

# 261215 char 配列の容量と終端 NUL 簡易 ADR

この文書は、検討で得られた事実、ユーザーの選択とコメント、および現時点で有効な決定事項をまとめた簡易 ADR (Architectural Decision Record) です。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-文字列の大きさを表す語の全体方針) | 文字列の大きさを表す語の全体方針 | 2026-12-15 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) |
| [LADR-002](#ladr-002-名前の末尾の語) | 名前の末尾の語 | 2026-12-15 | [Q-002](261215-char-array-size-discussion.md#q-002-容量を表す定数の末尾の語)、[Q-003](261215-char-array-size-discussion.md#q-003-長さを表す語の綴り)、[Q-004](261215-char-array-size-discussion.md#q-004-長さの上限を表す定数の語順)、[Q-005](261215-char-array-size-discussion.md#q-005-os-の定数をまねた公開名の扱い)、[Q-009](261215-char-array-size-discussion.md#q-009-文字列以外の定数への語の適用)、[Q-010](261215-char-array-size-discussion.md#q-010-条件式フィルターの行幅の扱い) |
| [LADR-003](#ladr-003-ワイド文字と文字数) | ワイド文字と文字数 | 2026-12-15 | [Q-006](261215-char-array-size-discussion.md#q-006-ワイド文字の配列の容量の表し方)、[Q-007](261215-char-array-size-discussion.md#q-007-長さの単位とコード-ポイントの数)、[Q-020](261215-char-array-size-discussion.md#q-020-ワイド文字の長さの末尾) |
| [LADR-004](#ladr-004-終端を置かない文字領域) | 終端を置かない文字領域 | 2026-12-15 | [Q-008](261215-char-array-size-discussion.md#q-008-終端を置かない文字領域の扱い) |
| [LADR-005](#ladr-005-移行の進め方) | 移行の進め方 | 2026-12-15 | [Q-011](261215-char-array-size-discussion.md#q-011-移行での定数の値の扱い)、[Q-012](261215-char-array-size-discussion.md#q-012-旧名の扱いと移行の進め方) |
| [LADR-006](#ladr-006-規則の適用範囲) | 規則の適用範囲 | 2026-12-15 | [Q-013](261215-char-array-size-discussion.md#q-013-規則を適用する範囲) |
| [LADR-007](#ladr-007-規範への記載と機械検査) | 規範への記載と機械検査 | 2026-12-15 | [Q-014](261215-char-array-size-discussion.md#q-014-規範への記載場所)、[Q-015](261215-char-array-size-discussion.md#q-015-os-の定数に-1-を足す宣言)、[Q-016](261215-char-array-size-discussion.md#q-016-機械検査の追加)、[Q-021](261215-char-array-size-discussion.md#q-021-機械検査の実行場所) |
| [LADR-008](#ladr-008-移行の受入条件) | 移行の受入条件 | 2026-12-15 | [Q-017](261215-char-array-size-discussion.md#q-017-移行の受入条件)、[Q-022](261215-char-array-size-discussion.md#q-022-windows-での確認の範囲)、[Q-024](261215-char-array-size-discussion.md#q-024-構造体の配置の比較の方法) |
| [LADR-009](#ladr-009-容量を引数に渡すときの書き方) | 容量を引数に渡すときの書き方 | 2026-12-15 | [Q-018](261215-char-array-size-discussion.md#q-018-容量を引数に渡すときの書き方)、[Q-023](261215-char-array-size-discussion.md#q-023-配列の要素数を求めるマクロ)、[Q-025](261215-char-array-size-discussion.md#q-025-配列の要素数を求めるマクロの名前) |
| [LADR-010](#ladr-010-大きさを表す引数の名前) | 大きさを表す引数の名前 | 2026-12-15 | [Q-019](261215-char-array-size-discussion.md#q-019-大きさを表す引数の名前) |

## LADR-001 文字列の大きさを表す語の全体方針

決定者: Tetsuo Honda  
最終更新日: 2026-12-15

### 背景と課題

定数の名前から、終端 NUL を含む容量か、含まない長さかを判断できず、配列の宣言や長さの検査で取り違えが起こり得ます。

### 得られた事実

第一者の C/C++ 2,260 ファイルに大きさを表す定数の定義が 507 件あり、終端込みの容量を表す名前の末尾は 12 通りありました。`POTR_MAX_ADDR_LEN` など名前と用途が食い違う例があります (調査記録 `261215-char-array-size-inventory.md`)。C 標準では `sizeof` は終端込み、`strlen` は終端なしで、OS の定数の `_MAX` や `_LEN` は終端の扱いが混在します。

### 決定

末尾が `_SIZE` の定数は終端 NUL を含む容量 [byte]、`_LEN` は終端を含まない長さ [byte] を表します。文字列を入れる配列の宣言は、要素数を `_SIZE` の定数 1 個で書きます。`+ 1U` と `- 1U` は、容量と長さの上限を結ぶ定義の中だけに書きます。長さの検査は `len >= X_SIZE` と `len > X_MAX_LEN` の 2 通りで書きます。定義のコメントには単位と終端の扱いを決まった形で書きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-001](261215-char-array-size-discussion.md#q-001-理想の規則の全体案) | A (推奨) | なし | 決定に反映 |

## LADR-002 名前の末尾の語

決定者: Tetsuo Honda  
最終更新日: 2026-12-16

### 背景と課題

容量、長さ、長さの上限を表す末尾の語と、既存の不一致な名前の扱いを決める必要がありました。

### 得られた事実

容量の末尾は `_SIZE` 系、`_MAX` 系、`_BYTES`、`_CAP`、`_CHARS` などに分かれています。OS の定数をまねた公開名が 7 個あり、`CPLAT_HOST_NAME_MAX` は POSIX の `HOST_NAME_MAX` と終端の扱いが逆です。条件式フィルターの行幅は `WIDTH` と呼ばれています。

### 決定

容量は「入れるものを表す名詞 + `_SIZE`」とし、`_BUFFER_SIZE` と `_BUF_SIZE` は使いません。長さは `_LEN` とし、識別子の略語を避ける方針の例外として規範に明記します。長さの上限は `_MAX_LEN` とします。OS の定数をまねた公開名 7 個は、すべて新しい規則の名前に改めます。文字列以外でも `_SIZE` は [byte] の大きさを表し、`_LEN` は文字列の長さだけに使います。分野の用語 (ウィンドウ サイズなど) は例外として規範に挙げます。条件式フィルターの行幅の定数、引数、ヘッダーの欄の名前は `SIZE` に改めます。

上限と下限の語は単位の語の直前に置き (`_MAX_SIZE`、`_MIN_LEN`、`_MAX_WCHAR_COUNT`)、既定値は `_DEFAULT_MAX_SIZE` とします。バイト列の領域でも `_BUF_SIZE` と `_BUFFER_SIZE` を使わず、OS のバッファーを指す 3 件だけを例外として規範に挙げます。文字列以外の定数でも `_BYTES` を使わず、`_SIZE` に改めます。`_WIDTH` と `_width` は表示の桁数だけに使います。通信データの欄は `payload_size`、`POTR_PKT_SIZE_PAYLOAD_SIZE`、`POTR_PKT_OFF_PAYLOAD_SIZE`、`DTLS_RECORD_HDR_SIZE` とします。改名の一覧は最終仕様の付録 A のとおりとします。

OS のバッファーの例外には、`elevated_process.c` のパイプのバッファーの 2 件 (`CPLAT_ELEVATED_PIPE_IN_BUFFER_SIZE`、`CPLAT_ELEVATED_PIPE_OUT_BUFFER_SIZE`) と、porter の設定項目の番号の 2 件 (`POTR_CONFIG_GFIELD_UDP_RECEIVE_BUFFER_SIZE`、`POTR_CONFIG_SFIELD_UDP_RECEIVE_BUFFER_SIZE`) も含め、7 件とします。struct-meta-sample の読み取りの領域は `SAMPLE_CAT_CHUNK_SIZE`、testfw の端末の読み取りの領域は `kReadChunkSize` とします。struct-meta のテストの書式の記述子 `kBytes`、`kHexBytes`、`kScalarBytes` は、`kBytesField`、`kHexBytesField`、`kScalarBytesField` に改めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-002](261215-char-array-size-discussion.md#q-002-容量を表す定数の末尾の語) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-003](261215-char-array-size-discussion.md#q-003-長さを表す語の綴り) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-004](261215-char-array-size-discussion.md#q-004-長さの上限を表す定数の語順) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-005](261215-char-array-size-discussion.md#q-005-os-の定数をまねた公開名の扱い) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-009](261215-char-array-size-discussion.md#q-009-文字列以外の定数への語の適用) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-010](261215-char-array-size-discussion.md#q-010-条件式フィルターの行幅の扱い) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-026](261215-char-array-size-discussion.md#q-026-付録-a-の新しい名前の一覧) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-027](261215-char-array-size-discussion.md#q-027-上限下限既定を表す語の語順) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-029](261215-char-array-size-discussion.md#q-029-通信データの欄の名前) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-030](261215-char-array-size-discussion.md#q-030-文字列以外の定数の-_buf_size-と-_buffer_size) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-031](261215-char-array-size-discussion.md#q-031-文字列以外の定数の-_bytes) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-032](261215-char-array-size-discussion.md#q-032-表示幅を表す-_width) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:32 | [Q-035](261215-char-array-size-discussion.md#q-035-elevated_processc-のパイプのバッファーの定数) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:32 | [Q-036](261215-char-array-size-discussion.md#q-036-struct-meta-sample-の読み取りの領域の定数) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 10:46 | [Q-037](261215-char-array-size-discussion.md#q-037-porter-の設定項目の番号の-udp-受信バッファーの名前) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 10:46 | [Q-038](261215-char-array-size-discussion.md#q-038-struct-meta-のテストの書式の名前の定数) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 10:46 | [Q-039](261215-char-array-size-discussion.md#q-039-testfw-の端末の読み取りの領域の定数) | A (推奨) | なし | 決定に反映 |

## LADR-003 ワイド文字と文字数

決定者: Tetsuo Honda  
最終更新日: 2026-12-15

### 背景と課題

`wchar_t` の配列では要素数とバイト数が異なり、UTF-8 では byte 数と文字数が異なります。

### 得られた事実

`wchar_t` の配列の容量の定数は 16 件あり、すべて Windows 用のコードです。末尾は `_CHARS`、`_WCHAR_CAP`、`_CAP`、`_CAPACITY`、`_BUF_LEN`、`_MAX` に分かれています。

### 決定

`_SIZE` は [byte] だけを表します。`wchar_t` の配列の容量 (要素数、終端込み) は `_WCHAR_COUNT` で表します。`_LEN` と `_MAX_LEN` は [byte] に固定し、文字の数は `_CHAR_COUNT`、その上限は `_MAX_CHAR_COUNT` で表します。終端を含まない `wchar_t` の長さは `_WCHAR_LEN`、その上限は `_MAX_WCHAR_LEN` で表し、`_WCHAR_COUNT` は終端込みの容量だけに使います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-006](261215-char-array-size-discussion.md#q-006-ワイド文字の配列の容量の表し方) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-007](261215-char-array-size-discussion.md#q-007-長さの単位とコード-ポイントの数) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:53 | [Q-020](261215-char-array-size-discussion.md#q-020-ワイド文字の長さの末尾) | A (推奨) | なし | 決定に反映 |

## LADR-004 終端を置かない文字領域

決定者: Tetsuo Honda  
最終更新日: 2026-12-15

### 背景と課題

`char` の配列でありながら文字列として終端しない領域が 4 件あり、配列の宣言の規則の例外になっていました。

### 得られた事実

`DECIMAL_DIGITS_MAX`、`SESSION_WINDOWS_ID_MAX_DIGITS`、`POTR_AUTH_PEM_LABEL_MAX`、`POTR_AUTH_PEM_LINE_CAP` の 4 件です。いずれもソース ファイル内の定義で、公開ヘッダーと公開の構造体には現れません。

### 決定

4 件を、終端の分を含む `_SIZE` の配列に改めます (配列は各 1 バイト増えます)。`char` の配列の要素数は例外なく終端を含みます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-008](261215-char-array-size-discussion.md#q-008-終端を置かない文字領域の扱い) | A (推奨) | なし | 決定に反映 |

## LADR-005 移行の進め方

決定者: Tetsuo Honda  
最終更新日: 2026-12-15

### 背景と課題

名前と用途が食い違う定数を、名前と値のどちらに合わせて直すか、旧名を残すかを決める必要がありました。

### 得られた事実

`POTR_MAX_ADDR_LEN` は公開構造体 `potr_service_def` のメンバー 4 個の大きさです。公開の構造体に使われる文字列の定数は、ほかに `CPLAT_SESSION_ID_TEXT_SIZE`、`CPLAT_STRING_CATALOG_TEXT_MAX`、`STRUCT_META_DIAGNOSTIC_MESSAGE_SIZE` があります。

### 決定

名前だけを改め、値、配列の大きさ、構造体の配置は変えません (例外は LADR-004 の 4 件)。値の見直しが要る定数は別の案件とします。旧名は残さず、規範の改定と第一者のすべての使用箇所 (各 app、テスト、生成器のひな形、文書の例) の改名を同じ案件で行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-011](261215-char-array-size-discussion.md#q-011-移行での定数の値の扱い) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-012](261215-char-array-size-discussion.md#q-012-旧名の扱いと移行の進め方) | A (推奨) | なし | 決定に反映 |

## LADR-006 規則の適用範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-16

### 背景と課題

製品コード以外 (テスト、framework、生成器) に規則を適用するかを決める必要がありました。

### 得られた事実

大きさを表す定数は testfw に 5 件、docsfw に 4 件あります。生成器のひな形に現れる定数は `CPLAT_STRING_CATALOG_TEXT_MAX` の 1 件です。

### 決定

テスト コード (`app/*/test`) が定義する名前付きの定数とその定数を使う宣言、framework の第一者のコード (`framework/testfw`、`framework/docsfw`)、生成器のひな形と生成器が出力するコードにも規則を適用します。

テスト コードの `sizeof(a) / sizeof(a[0])` も移行の対象とします。testfw の mock が OS や標準ライブラリの関数の宣言を写した引数の名前は、例外として残します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-013](261215-char-array-size-discussion.md#q-013-規則を適用する範囲) | 複数選択の A、B、C | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-033](261215-char-array-size-discussion.md#q-033-テスト-コードの-sizeofa--sizeofa0-の移行) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-034](261215-char-array-size-discussion.md#q-034-testfw-の-mock-が写す-os-の引数の名前) | A (推奨) | なし | 決定に反映 |

## LADR-007 規範への記載と機械検査

決定者: Tetsuo Honda  
最終更新日: 2026-12-16

### 背景と課題

規則を規範のどこに書くか、OS の定数に 1 を足す宣言をどう扱うか、規則をどう守らせるかを決める必要がありました。

### 得られた事実

現行の規範の R5 は終端の 1 [byte] を直値で書くことを認め、R6 は公開する出力領域の定数を [byte]、終端込みと定めています。C の書き方の検査は手元でだけ実行し、CI では実行していません。

### 決定

規則は R7 として追加し、R5 と R6 から参照します。OS の定数に 1 を足す宣言は、名前付きの容量の定数の定義に置き換え、宣言から `+ 1` をなくします。名前の規則の機械検査を追加し、規範の「検証」に手順を書きます。検査の対象は LADR-006 の適用範囲に合わせます。機械検査は CI では実行せず、C の書き方の検査と同じく手元の手順にとどめます。

規範の例外の表に「OS、標準ライブラリの宣言の写し」を挙げ、機械検査は testfw の mock のディレクトリで `param-suffix` を検出しません。`countof-idiom` はテスト コードも検査します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-014](261215-char-array-size-discussion.md#q-014-規範への記載場所) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-015](261215-char-array-size-discussion.md#q-015-os-の定数に-1-を足す宣言) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:37 | [Q-016](261215-char-array-size-discussion.md#q-016-機械検査の追加) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:53 | [Q-021](261215-char-array-size-discussion.md#q-021-機械検査の実行場所) | C (推奨は A) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-033](261215-char-array-size-discussion.md#q-033-テスト-コードの-sizeofa--sizeofa0-の移行) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-034](261215-char-array-size-discussion.md#q-034-testfw-の-mock-が写す-os-の引数の名前) | A (推奨) | なし | 決定に反映 |

## LADR-008 移行の受入条件

決定者: Tetsuo Honda  
最終更新日: 2026-12-15

### 背景と課題

移行が完了したと判断する条件を決める必要がありました。

### 得られた事実

調査記録で文字列に関わる定数は 193 件です。

### 決定

調査記録の文字列に関わる定数のすべてについて、移行後の名前と用途の分類が一致し、例外には規範に理由があることを確かめます。機械検査の検出が 0 件であることを確かめます。公開の構造体と、改名した定数を要素数に使う配列について、変更の前後で `sizeof` と `offsetof` が同じことを Linux と Windows で確かめます。変更した app のビルドと既存のテストが Linux と Windows で成功し、警告が増えていないことを確かめます。ビルドと既存のテストは、WSL と Windows の両セッションで、変更した app の全体テスト (`make test`) を実行して確かめます。`sizeof` と `offsetof` は、WSL と Windows の両セッションで、案件の作業用のプログラムを変更の前と後に動かし、出力の差分がないことで確かめます。このプログラムは使い捨てとし、リポジトリに残しません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-017](261215-char-array-size-discussion.md#q-017-移行の受入条件) | 複数選択の A、B、C、D | なし | 決定に反映 |
| 2026-12-15 21:53 | [Q-022](261215-char-array-size-discussion.md#q-022-windows-での確認の範囲) | その他 | WSL と Windows の 2 つのセッションで、変更した app の全体テストを実行する (CI では動作しないため) | 全体テストの実行を決定に反映。比較の方法は Q-024 で確認 |
| 2026-12-15 21:56 | [Q-024](261215-char-array-size-discussion.md#q-024-構造体の配置の比較の方法) | A (推奨) | この確認は使い捨てと理解。不要な資産はリポジトリに残さないこと | 決定に反映 |

## LADR-009 容量を引数に渡すときの書き方

決定者: Tetsuo Honda  
最終更新日: 2026-12-15

### 背景と課題

配列の宣言と、関数に渡す容量の引数の 2 か所に同じ定数が現れると、二重管理になります。

### 得られた事実

`cplat_strcpy` などの容量の引数に、cplat は 68 件、porter は 28 件、ルートの app は 4 件で `sizeof(配列)` を渡し、大文字の定数を渡すのは cplat 1 件、porter 9 件です。

### 決定

配列を直接参照できる場所では `sizeof(配列)` で容量を渡します。ポインターしか持たない場所では、容量の引数か `_SIZE` の定数を渡します。cplat に配列の要素数を求めるマクロを設け、要素が 1 バイトでない配列の要素数はこのマクロで求めます。既存の `sizeof(a) / sizeof(a[0])` の形も移行します。マクロの名前は `CPLAT_COUNTOF(array)` とします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-018](261215-char-array-size-discussion.md#q-018-容量を引数に渡すときの書き方) | A (推奨) | なし | 決定に反映 |
| 2026-12-15 21:53 | [Q-023](261215-char-array-size-discussion.md#q-023-配列の要素数を求めるマクロ) | A (推奨は B) | なし | 決定に反映 |
| 2026-12-15 21:56 | [Q-025](261215-char-array-size-discussion.md#q-025-配列の要素数を求めるマクロの名前) | A (推奨) | なし | 決定に反映 |

## LADR-010 大きさを表す引数の名前

決定者: Tetsuo Honda  
最終更新日: 2026-12-16

### 背景と課題

関数の引数と構造体のメンバーにも、定数と同じ取り違えが起こり得ます。

### 得られた事実

cplat の公開ヘッダーでは、長さの綴りが `_len` (26 件) と `_length` (16 件) に分かれ、バイト列の大きさに `_len` と `_size`、書き込み先の容量に `_size` と `_capacity` の両方を使っています。終端込みの上限に `_bytes` を使っています。現行の規範は、容量を表す [in] 引数を `{name}_size` と定めています。

### 決定

`{name}_size` は書き込み先の容量またはバイト列の大きさ [byte] (文字列の容量なら終端込み)、`{name}_len` は文字列の長さ [byte] (終端なし)、`{name}_max_len` は文字列の長さの上限、`{name}_capacity` は byte 以外の要素の配列が持てる要素の個数、`{name}_count` は有効な要素の個数を表します。`_length` と `_bytes` は使わず、バイト列の大きさは `_size` にそろえます。個々の引数の分類は最終仕様に一覧で載せます。

ハッシュ テーブルのキーの大きさの引数は `key_size` と `key_size_out` とし、公開関数 11 個を `*_with_key_size` に改めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-15 21:37 | [Q-019](261215-char-array-size-discussion.md#q-019-大きさを表す引数の名前) | A (推奨) | なし | 決定に反映 |
| 2026-12-16 08:19 | [Q-028](261215-char-array-size-discussion.md#q-028-ハッシュ-テーブルの-key_length-の名前) | A (推奨) | なし | 決定に反映 |
