<!--
生成元: agree-before-implement スキルを参考に作成
文書種別: アドバイザリ (advisory)
最終更新日時: 2026-12-14 18:36:09 JST
最終更新エージェント: codex
稼働 OS: Linux (WSL)
上流文書: 対話での調査依頼
下流文書: 261214-char-array-size-backlog.md (未作成・削除の場合あり)
再開手順: agree-before-implement の SKILL.md を環境内で探索して読み込み、BL-001 を起点に新規案件として検討してください。対策元の残課題一覧は保持し、継続作業の進捗を記録してください。
-->

# 261214 char 配列の容量と終端 NUL アドバイザリ

## ユーザーから提示された課題

ユーザーは、文字列用の `char` 配列の容量を表す定数名と終端 NUL の扱いを統一したいと述べました。対象として指定したのは、第三者ソースを除くリポジトリ全体の第一者管理のコードです。ユーザーは終端込みの容量が管理しやすいと考え、両方式の公平な比較を求めました。

## 本文書の位置付けと合意状態

**最終仕様はユーザーと未合意です**。

本文書には、ユーザーの問題提起に対する AI の調査結果、技術的見解、比較評価、推奨案を記録しています。終端 NUL の扱いを統一する方法、`_SIZE`、`_LEN`、`_MAX_LEN` の使い分け、例外、公開名の移行方法は、今後ユーザーと検討する事項です。実装に先立ち、対応範囲、仕様、受け入れ条件についてユーザーと合意してください。

## 配列容量には終端 NUL を含める案を推奨

文字列用の `char` 配列は、終端 NUL を含むバイト数を定数にすると、宣言と容量引数に同じ値を使えます。一方、外部仕様で本文の上限が決まっている場合は、終端を除く上限をそのまま定数にすると、仕様と入力検査を照合しやすくなります。両方が必要な場合は、一方から他方を導出する方法を推奨します。

## 同じ 64 バイトの配列を 2 通りで表す

終端文字は NUL (`'\0'`) です。`NULL` はヌル ポインター定数を表すマクロです。ここでいう本文長は `strlen` が返す終端までのバイト数です。UTF-8 では 1 文字が複数バイトになる場合があります。

Table: 本文を最大 63 バイト格納する場合の比較

| 観点 | 終端込みの容量を定義 | 終端を除く本文上限を定義 |
| --- | --- | --- |
| 定数 | `NAME_SIZE = 64` | `NAME_MAX_LEN = 63` |
| 配列宣言 | `char name[NAME_SIZE];` | `char name[NAME_MAX_LEN + 1U];` |
| 配列全体のバイト数 | `NAME_SIZE` | `NAME_MAX_LEN + 1U` |
| 本文が収まる条件 | `len < NAME_SIZE` | `len <= NAME_MAX_LEN` |
| 利点 | 終端分の加算を各宣言で繰り返さずに済む | 本文上限を仕様と同じ数値で記述できる |
| 注意点 | 上限検査を `<=` にすると終端領域が不足する | 配列宣言や容量引数で加算を忘れるおそれがある |

どちらの宣言でも、配列そのものを参照できる場所では `sizeof name` は 64 です。関数の仮引数で `char name[]` と書いた場合、`sizeof name` はポインターのサイズです。呼び出し側から容量を渡す必要がある API ではこの違いに注意します。

### 規格で決まる長さとプロジェクトで決める名前

[WG14 の C11 公開草案 N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf) の 6.5.3.4、6.7.6.3、7.24.6.3 は、それぞれ `sizeof`、配列仮引数のポインターへの調整、`strlen` の根拠です。ここでは C17 の作業環境で確認した挙動の説明に、公開されている C11 の該当箇所を使っています。これらの規定から定数の接尾辞までは決まりません。

[POSIX の limits.h](https://man7.org/linux/man-pages/man0/limits.h.0p.html) では、`PATH_MAX` は終端込み、`NAME_MAX` は終端を除く値です。[POSIX の netinet/in.h](https://man7.org/linux/man-pages/man0/netinet_in.h.0p.html) にある `INET_ADDRSTRLEN` は 16 で、最長 15 バイトの IPv4 ドット区切り表記と終端が収まります。外部定数を接尾辞だけで分類すると、実際の意味と食い違う場合があります。これらの例から OSS 全体でどちらが多いかは判断できません。

## 現行規範の対象は固定書式の公開 API

[コーディング規範](../../coding-guideline.md) の「R6 出力領域の大きさを公開する」では、呼び出し側が固定書式の出力領域を用意する公開 API について、終端込みの容量をバイト単位で公開するよう定めています。既存の定数や型を再利用し、Doxygen に推奨容量と必要最小容量を記載します。構造体のメンバーになり得る配列では 8 バイト単位への切り上げを優先し、用途に応じて 4 または 2 バイト単位も選べます。

この節の対象は各 app の製品コードです。テスト、framework、外部由来のコード、生成コード、生成器が出力するコードのひな形は対象外です。共通の命名規則を追加する際は、R6 の公開義務と、新しい命名規則を適用する範囲を個別に定める必要があります。

同じ規範の R5 は終端の 1 バイトを表す直値を許容しています。`MAX_LEN + 1U` を使う既存の宣言を、それだけで規範違反とは扱えません。また、公開マクロの命名例 `SAMPLE_PATH_MAX` はライブラリ接頭辞の説明です。新しい規則を採用する場合は、容量と上限を読み分けられる例に更新するかを確認します。

## 第一者管理のコードで確認した定義と使い方

2026-12-14 の作業ツリーで代表例を確認しました。リポジトリ全体の件数や接尾辞の使用頻度は集計していません。以下は調査記録です。個別 app の実装を共通規範の根拠には使いません。

Table: 文字列の容量と長さを表す既存定数の例

| 調査箇所 (リポジトリ ルートからのパス) | 定数と使用方法 |
| --- | --- |
| `app/porter/prod/include/porter/porter_const.h` | `POTR_MAX_ADDR_LEN` は 64 バイトで終端込み。末尾は `_LEN` |
| `app/cplat/prod/include/cplat/crt/time.h` | `CPLAT_CTIME_BUFFER_SIZE` は 32。改行と終端を含む必要量は 26 バイト |
| `app/cplat/prod/include/cplat/clock/utc_time.h` | `CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` は 32。小数秒 9 桁の場合、終端込みで最大 31 バイトが必要 |
| `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h` | `CPLAT_DLLMAIN_DEBUG_BUF_LEN` は容量。切り詰め位置の計算で接尾文字列の長さと終端分を引く |
| `app/cplat/prod/include_internal/cplat/trace/trace_common.h` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH` は書式例の `sizeof` から 1 を引いた値。`CPLAT_INTERNAL_TRACE_TIMESTAMP_BUFFER_SIZE` は同じ書式例の `sizeof` |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `TRACE_FILE_TS_LEN` は上記の本文長。配列宣言は `timestamp_text[TRACE_FILE_TS_LEN + 1]` |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN` は本文上限。配列宣言では 1 を足し、入力検査では上限を直接使う |
| `app/struct-meta/prod/include/struct_meta/parse/parse.h` | `STRUCT_META_DIAGNOSTIC_MESSAGE_SIZE` は診断メッセージ配列の容量 256 バイト |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `STRUCT_META_GEN_EMIT_PATH_BYTES` はパスなどの配列容量 512 バイト |
| `app/service-sample/prod/src/cmd/service-sample/service-sample-impl.c` | `SAMPLE_STATUS_TEXT_SIZE` は 64。終端まで収まることを `static_assert` で確認 |
| `framework/testfw/libsrc/test_com/workspaceutil.cc` | `PATH_MAX` と `MAX_PATH` を配列宣言に使用。外部定数の名前と意味は提供元に従う |

推奨容量には余裕が含まれるため、常に `_SIZE - 1` が仕様上の本文上限になるとは限りません。例えば必要量が終端込みで 26 バイト、推奨容量が 32 バイトの書式では、本文の長さを 31 バイトと推定できません。

### 宣言の形だけでは用途を決められない例

- `app/cplat/prod/include/cplat/string_catalog/catalog.h` の `CPLAT_STRING_CATALOG_TEXT_MAX` は終端込み 512 バイトの推奨容量です。ライブラリが受け付ける本文の上限はこの値では決まりません。同じ定数が公開構造体の `string_catalog.h` と `app/cplat/bin_internal/string_catalog_gen.py` の出力ひな形に現れます。定義名の変更は両方に影響します。
- `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_render.c` の `char digits[DECIMAL_DIGITS_MAX]` は整数の桁を逆順に保持し、桁数を使って転記します。20 桁を格納できるこの作業領域には文字列終端を追加する必要がありません。
- `app/porter/prod/include/porter/porter_type.h` の `src_addr` は経路ごとに配列を持ちます。`app/porter/prod/src/cmd/porter-bench/porter-bench.cc` の `set_addr` は配列形式の仮引数を受け、明示した容量を `snprintf` に渡します。仮引数に対して機械的に `sizeof` を適用すると格納容量を取得できません。

### Linux で C と C++ の境界を確認した結果

2026-12-14 に GCC と G++ 8.5.0 で、同じ公開ヘッダーを C17 と C++17 から読み込みました。`potr_service_def s` に対し、両言語で `sizeof s.src_addr` は 512、`sizeof s.src_addr[0]` と `sizeof s.multicast_group` は 64 でした。経路 1 件へ書き込むときの容量は 64 バイトです。

4 バイトの実配列 `buf` に対して `snprintf(buf, sizeof buf, "%s", text)` を実行し、両言語で同じ結果を得ました。[N1570 の 7.21.6.5](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf) に従い、戻り値 `n` が `n >= 0 && (size_t)n < sizeof buf` を満たす場合だけ全文が収まります。

Table: 4 バイトの格納先に対する書式変換の実測値

| 入力 | 戻り値 | 格納結果 | 全文が収まったか |
| --- | --- | --- | --- |
| `""` | 0 | `""` | はい |
| `"ab"` | 2 | `"ab"` | はい |
| `"abc"` | 3 | `"abc"` | はい |
| `"abcd"` | 4 | `"abc"` | いいえ |

最後の 2 行は格納結果が同じです。出力後の `strlen(buf)` だけでは切り詰めを判定できません。入力の終端が保証されない場合は、入力に `strlen` を使う前に、読み取れる範囲内に NUL があるかを確認します。

また、`char s[3] = "abc";` は `-pedantic-errors` 付きの C17 では受理され、C++17 ではコンパイル エラーになりました。C ではこの配列に終端が入りません。根拠は N1570 の 6.7.9 第 14 段落と [C++ 公開草案の文字列による初期化](https://eel.is/c++draft/dcl.init.string) です。宣言がコンパイルできることだけでは文字列としての利用可否を判定できません。Windows/MSVC は未検証です。

## 命名案と使い分け

Table: NUL 終端文字列用の定数に提案する接尾辞

| 接尾辞 | 表す値 | 終端 NUL |
| --- | --- | --- |
| `_SIZE` | char 配列の格納容量 [byte] | 含む |
| `_LEN` | 固定の本文長 [byte] | 含まない |
| `_MAX_LEN` | 仕様上の本文の最大許容長 [byte] | 含まない |

`_SIZE` は配列や構造体メンバーに短い名前を付けられます。`_BUFFER_SIZE` は格納領域であることが明確で、既存の公開名にも使われています。`_BUF_SIZE` を許すと略記の選択が増えます。`_CAPACITY` は要素数にも使われ、`_BYTES` は単位だけを示します。`_MAX` だけでは上限の対象が分かりません。接尾辞を `_SIZE` に統一する場合に、既存の `_BUFFER_SIZE` を許容するかは未決定です。

容量だけで足りる場合は定数を 1 個にします。

```c
/** 名前の格納容量 [byte] (終端 NUL を含む)。 */
#define SAMPLE_NAME_SIZE 64U

char name[SAMPLE_NAME_SIZE];
```

外部仕様が本文を最大 255 バイトと定め、余裕を設けずに配列を確保する場合は、容量を本文上限から導出します。

```c
/** 名前の最大許容長 [byte] (終端 NUL を含まない)。 */
#define SAMPLE_NAME_MAX_LEN 255U
/** 名前の格納容量 [byte] (終端 NUL を含む)。 */
#define SAMPLE_NAME_SIZE (SAMPLE_NAME_MAX_LEN + 1U)

char name[SAMPLE_NAME_SIZE];
```

## 移行案の選択と互換性の確認

新設する文字列容量には `_SIZE` を第一候補とし、既存の `_BUFFER_SIZE` は同じ意味なら当面維持する案を推奨します。両者とも末尾は `_SIZE` で、明確な公開名を短くするだけの変更には互換性の負担があります。先に対応するのは、容量に `_LEN` を使う定数や、同じ定数を異なる意味で使う箇所です。

Table: 定数を分類するための判断例

| 定義と使用箇所から分かる意味 | 対応案 |
| --- | --- |
| 終端込みの容量 64 を `_LEN` で公開 | 値と型を維持して新名を追加し、旧名を互換用の別名にする |
| 本文上限 63 を検査し、宣言で 1 を足す | 本文上限は保持し、宣言が繰り返される場合は容量を導出して共有する |
| 推奨容量が必要最小値より大きい | Doxygen に推奨値と必要量を併記し、入力上限には流用しない |
| 外部形式の長さと文字列の容量を兼用 | 外部形式が終端を数えるか確認し、転送長と格納容量を個別に定義する |
| バイナリや終端のない作業領域 | 文字列容量の統一対象から除外し、理由を記録する |

公開名を移行する例です。旧名の値を本文長の 63 に変更すると、旧名で配列を宣言する利用側の領域が 1 バイト縮みます。

```c
/** 名前の格納容量 [byte] (終端 NUL を含む)。 */
#define SAMPLE_NAME_SIZE 64U
/** 旧名。終端 NUL を含む容量を表す。 */
#define SAMPLE_NAME_LEN SAMPLE_NAME_SIZE
```

旧名がプリプロセッサの条件式に使われる場合、整数リテラルを `sizeof` に変えると同じ値でも `#if` で使えなくなります。文字列化やトークン連結を行う利用箇所も個別に確認します。公開構造体では全体の `sizeof` に加え、対象メンバーの大きさと後続メンバーの `offsetof` を同じ環境で変更前後に比較します。

## 移行前に確認すること

1. 公開・内部ヘッダー、構造体、ローカル変数、静的変数、テスト、モック、サンプル、framework、生成器のひな形を調べます。第三者ソースとビルドが取り込んだ複製やリンクを除外し、第一者管理のラッパーは対象に残します。
2. 定数の定義だけでなく、宣言、長さ検査、コピー、書式変換、送受信での使い方を照合します。バイナリ、終端のない固定長フィールド、通信上の長さには一律に 1 を足しません。`wchar_t` 配列は要素数とバイト数を区別し、別途扱いを決めます。
3. 旧名を互換用の別名として残す案と、互換性を変更できる版まで改名を延期する案を比較します。名前の移行に伴って既存の定数値、構造体の配置、入力制限、通信形式が変わらないようにします。
4. 容量 64 バイトで本文上限が 63 バイトなら、本文 0、62、63、64 バイトを試します。63 バイトのときは末尾の NUL を確認し、64 バイトのときは拒否や切り詰めなど既存の契約に従うことを確認します。UTF-8 の複数バイト文字も含めて Linux と Windows で検証します。
