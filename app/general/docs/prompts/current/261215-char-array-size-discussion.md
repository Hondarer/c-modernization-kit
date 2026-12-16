<!--
生成元: agree-before-implement スキル
文書種別: 検討用 Markdown (discussion)
最終更新日時: 2026-12-16 10:46:28 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261215-char-array-size-overview.md` (削除あり)
下流文書: `261215-char-array-size-lightadr.md`、`261215-char-array-size-design.md`、`261215-char-array-size-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。最新版を読み直し、上流の `overview.md` がある場合はその `← **CURRENT**` から、なければ未回答・未解決の Q から再開します。
-->

# 261215 char 配列の容量と終端 NUL 検討

## 明確化のための確認項目

### Q-001 理想の規則の全体案

**Status**

解決済み

**Question**

文字列の大きさを表す定数の規則を、次の全体案 (「大きさ」は `sizeof` と同じく終端 NUL を含み、「長さ」は `strlen` と同じく終端 NUL を含まない。名前の末尾の語でどちらかを示す) の方向で定めてよいですか。

**Context**

- **用語**: この検討では、次の 3 語を使い分けます。

    Table: 文字列の大きさに関する用語

    | 用語 | 意味 | 終端 NUL | C 標準の対応 | 例 (`"abc"` を入れる 8 要素の配列) |
    | --- | --- | --- | --- | --- |
    | 容量 | 文字列を入れる配列の要素数 | 含む | `sizeof` の結果、`snprintf` の第 2 引数 | 8 |
    | 長さ | 文字列の先頭から終端の手前までのバイト数 | 含まない | `strlen` の結果 | 3 |
    | 長さの上限 | 受け付ける長さの最大値 | 含まない | `strlen` の結果と比べる値 | 7 |

- **調査で分かった現状**: 第一者の C/C++ のファイル 2,260 個から、大きさを表す定数の定義を 507 件集めました。全件は [調査記録](261215-char-array-size-inventory.md) にあります。

    Table: 用途ごとの件数 (定義の数)

    | 用途 | 終端 NUL | 件数 | 例 |
    | --- | --- | --- | --- |
    | 配列の容量 | 含む | 122 | `CPLAT_ACCOUNT_ID_TEXT_SIZE`、`PLATFORM_PATH_MAX`、`POTR_MAX_ADDR_LEN` |
    | 本文の長さ | 含まない | 44 | `HEX_PREFIX_LEN`、`CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH` |
    | 長さの上限 | 含まない | 23 | `CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN`、`CONFIGURED_NAME_LIMIT` |
    | 終端を置かない文字領域 | 置かない | 4 | `DECIMAL_DIGITS_MAX`、`POTR_AUTH_PEM_LABEL_MAX` |
    | 外部形式の長さ (通信、ファイル、共有メモリ、OS の構造体) | 対象外 | 77 | `POTR_PACKET_HEADER_WIRE_SIZE` |
    | 文字列以外 (バイト列の大きさ、個数、値の範囲) | 対象外 | 237 | `PROCESS_OUTPUT_CHUNK_SIZE`、`POTR_MAX_PATH` |

    文字列に関わる定数は 193 件で、問題は「配列の容量」に集中しています。終端を含む容量を表す名前の末尾が 12 通りあります。

    Table: 終端を含む容量を表す定数 122 件の、名前の末尾

    | 名前の末尾 | 件数 | 名前から受ける意味 | 例 |
    | --- | --- | --- | --- |
    | `_SIZE` (`_BUFFER_SIZE` 8 件と `_BUF_SIZE` 10 件を含む) | 54 | 大きさ | `CPLAT_ACCOUNT_ID_TEXT_SIZE`、`CPLAT_CTIME_BUFFER_SIZE` |
    | `_MAX`、`_MAX_BYTES` | 25 | 上限。長さの上限と読める | `PLATFORM_PATH_MAX`、`CPLAT_HOST_NAME_MAX`、`CPLAT_TRACER_MESSAGE_MAX_BYTES` |
    | `_BYTES` | 13 | バイト数。終端の扱いが出ない | `STRUCT_META_GEN_EMIT_PATH_BYTES` |
    | `_CAP`、`_CAPACITY` | 14 | 容量。個数の上限にも使う語 | `CPLAT_ELEVATED_PIPE_NAME_CAP`、`CRT_WMODES_CAPACITY` |
    | `_CHARS` | 6 | 文字数 | `ACCOUNT_WINDOWS_NAME_CHARS` |
    | `_WIDTH`、`_BUF` | 7 | 幅、バッファー | `FILTER_SAMPLE_LINE_WIDTH`、`TRACE_FILE_LINE_BUF` |
    | `_LEN`、`STRLEN` | 3 | 長さ。終端を含まないと読める | `POTR_MAX_ADDR_LEN`、`CPLAT_DLLMAIN_DEBUG_BUF_LEN`、`CPLAT_IPV4_ADDR_STRLEN` |

    同じ `_MAX` が、終端を含む容量 (`CPLAT_STRING_CATALOG_TEXT_MAX` は 512 で終端込み) と、終端を含まない長さの上限 (`CPLAT_STRING_CATALOG_FILTER_PATTERN_SUBJECT_MAX` は 512 で終端なし) の両方に使われています。  
    `CPLAT_HOST_NAME_MAX` (256) は終端を含みますが、名前の元になった POSIX の `HOST_NAME_MAX` は終端を含みません。

    終端の分を式で足している文字配列の宣言は、製品コードと framework に 19 件あります (`char token[CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U]` など)。容量から 1 を引いて長さの上限を求める式は 5 件あります (`MAX_BODY` は `CPLAT_TRACER_MESSAGE_MAX_BYTES - 1U`)。  
    書式の幅 (`%63s` など) と配列の容量を 2 か所で管理している箇所は、製品コードにはありません。

- **現行の規範**: [コーディング規範](../../coding-guideline.md) の R6 は、固定の書式の結果を収める公開 API の定数を「[byte]、終端 NUL を含む」と定めます。名前の付け方と、それ以外の文字配列の規則はありません。R5 は「終端の 1 [byte]」を直値で書くことを認めます。出力引数の節は、容量を表す引数を `{name}_size` と定めます。

- **世間の事例**: 手元の `/usr/include` で確かめた値と、Windows の公開文書によります。詳細は調査記録の「世間の事例」の節にあります。

    Table: 終端の扱いの事例

    | 事例 | 終端 NUL | 一貫しているか |
    | --- | --- | --- |
    | `sizeof`、`snprintf` の `size`、`strcpy_s` の `destsz`、`L_tmpnam`、`IFNAMSIZ` | 含む | `size` は一貫して終端を含む |
    | `strlen`、`MB_LEN_MAX` | 含まない | `strlen` は終端を含まない |
    | `PATH_MAX` (4096)、`LOGIN_NAME_MAX`、`MAX_PATH` (260) | 含む | `_MAX` は混在 |
    | `NAME_MAX` (255)、`HOST_NAME_MAX` (64)、`MAX_COMPUTERNAME_LENGTH` (15) | 含まない | `_MAX` と `LENGTH` は混在 |
    | `INET_ADDRSTRLEN` (16)、`_UTSNAME_LENGTH` (65)、`LOCALE_NAME_MAX_LENGTH` (85) | 含む | `STRLEN` と `LENGTH` は混在 |

    世間で一貫しているのは、C 標準の `sizeof` (終端を含む) と `strlen` (終端を含まない) の 2 つだけです。OS の定数の `_MAX`、`_LEN`、`LENGTH` は、名前から終端の扱いを判断できません。

- **全体案**: 名前の末尾の語を数え方に対応させ、配列の宣言を容量の定数 1 個で書きます。

    Table: 全体案の規則

    | 番号 | 規則 | 例 |
    | --- | --- | --- |
    | 1 | 末尾が `_SIZE` の定数は、終端 NUL を含む容量 [byte] を表す。`sizeof` と同じ数え方 | `#define SAMPLE_NAME_SIZE 64U` |
    | 2 | 末尾が `_LEN` の定数は、終端 NUL を含まない長さ [byte] を表す。`strlen` と同じ数え方 | `#define SAMPLE_PREFIX_LEN (sizeof(SAMPLE_PREFIX) - 1U)` |
    | 3 | 長さの上限は、末尾を `_MAX_LEN` とする。`strlen` の結果と比べる値 | `#define SAMPLE_NAME_MAX_LEN 63U` |
    | 4 | 文字列を入れる配列の宣言は、要素数を `_SIZE` の定数 1 個で書く。宣言に `+ 1U` を書かない | `char name[SAMPLE_NAME_SIZE];` |
    | 5 | 容量と長さの上限の両方が要る場合は、仕様で決まる側を値で定義し、もう一方を定義の中で導出する。`+ 1U` と `- 1U` は、この定義の中だけに書く | `#define SAMPLE_NAME_SIZE (SAMPLE_NAME_MAX_LEN + 1U)` |
    | 6 | 長さの検査は、容量とは `len >= X_SIZE` (収まらない)、上限とは `len > X_MAX_LEN` (超過) の 2 通りだけで書く。使用箇所で `X_SIZE - 1U` を書かない | `if (len > SAMPLE_NAME_MAX_LEN)` |
    | 7 | 文字列の大きさに、`_MAX` だけの末尾、`_LEN` (容量の意味)、`STRLEN`、`_BYTES`、`_CHARS`、`_CAP`、`_BUF` を使わない | - |
    | 8 | 定義の Doxygen とコメントには、単位と終端の扱いを決まった形で書く | `容量 [byte] (終端 NUL を含む)`、`長さ [byte] (終端 NUL を含まない)` |

    Table: 現行の規範から維持するもの、改めるもの、加えるもの

    | 区分 | 内容 |
    | --- | --- |
    | 維持 | R6 の「公開する出力領域の定数は [byte] で終端 NUL を含む」。推奨の容量と必要な最小の容量を Doxygen に書くこと。構造体のメンバーの大きさを 8 バイト単位へ切り上げること |
    | 維持 | 容量を表す引数の名前 `{name}_size`、`dest_size`。定数の `_SIZE` と同じ語になる |
    | 維持 | R3 の `sizeof(リテラル) - 1` で長さを求める書き方。R2 の `static_assert` による制約の検査 |
    | 維持 | 通信、ファイル、共有メモリ、OS の構造体の形式が定める長さは、この規則の対象外とし、形式の仕様の用語に従う |
    | 改める | 終端を含む容量を表す名前の末尾 12 通りを、`_SIZE` にそろえる (規則 1、7) |
    | 改める | 長さの上限を表す `_MAX`、`_LIMIT`、`_MAX_BYTES` を、`_MAX_LEN` にそろえる (規則 3) |
    | 改める | R5 の例外「終端の 1 [byte]」を、容量と長さの上限を結ぶ定義の中に限る (規則 4、5、6) |
    | 改める | マクロの命名の節の例 `SAMPLE_PATH_MAX 260` を、規則に合う例にする |
    | 加える | 文字列の大きさを表す定数の名前の規則 (規則 1 から 3、7)。R6 が扱わない内部の配列にも適用する |
    | 加える | 配列の宣言と長さの検査の書き方 (規則 4 から 6)、コメントの決まった形 (規則 8) |

- **適用前後のコード例**: 新しい名前は例です。個々の名前は最終仕様で確定します。

    ```c
    /* 適用前: 名前は長さ、中身は終端を含む容量 (app/porter/prod/include/porter/porter_const.h) */
    #define POTR_MAX_ADDR_LEN 64U /**< アドレス文字列の最大長 (バイト、終端 NUL を含む)。 */
    char multicast_group[POTR_MAX_ADDR_LEN];
    cplat_strcpy(service.src_addr[0], POTR_MAX_ADDR_LEN, "127.0.0.1");

    /* 適用後: 値と構造体の大きさは同じ */
    #define POTR_ADDR_SIZE 64U /**< アドレス文字列の容量 [byte] (終端 NUL を含む)。 */
    char multicast_group[POTR_ADDR_SIZE];
    cplat_strcpy(service.src_addr[0], POTR_ADDR_SIZE, "127.0.0.1");
    ```

    ```c
    /* 適用前: 長さの上限を定義し、宣言のたびに終端の分を足す (app/cplat/prod/libsrc/cplat/runtime/elevated_process.c) */
    #define CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN (CPLAT_ELEVATED_PIPE_PID_MAX_DIGITS + 1U + (CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES * 2U))
    char token[CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U]; /* 2 か所 */
    if (len > CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN)

    /* 適用後: 終端の分は容量の定義の 1 か所だけに書く */
    #define CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN (CPLAT_ELEVATED_PIPE_PID_MAX_DIGITS + 1U + (CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES * 2U))
    #define CPLAT_ELEVATED_PIPE_TOKEN_SIZE (CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U)
    char token[CPLAT_ELEVATED_PIPE_TOKEN_SIZE];
    if (len > CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN)
    ```

    ```c
    /* 適用前: 名前は上限、中身は終端を含む容量。長さの上限は別の名前で 1 を引く (app/cplat の tracer) */
    #define CPLAT_TRACER_MESSAGE_MAX_BYTES 1024U
    #define MAX_BODY ((size_t)CPLAT_TRACER_MESSAGE_MAX_BYTES - 1U)
    char buf[CPLAT_TRACER_MESSAGE_MAX_BYTES];

    /* 適用後 */
    #define CPLAT_TRACER_MESSAGE_SIZE 1024U
    #define CPLAT_TRACER_MESSAGE_MAX_LEN (CPLAT_TRACER_MESSAGE_SIZE - 1U)
    char buf[CPLAT_TRACER_MESSAGE_SIZE];
    ```

    ```c
    /* 適用前: 同じ機能の中で _MAX の意味が 2 通り (app/cplat の sym_loader) */
    #define CPLAT_SYM_LOADER_NAME_MAX 256U /* 終端を含む容量 */
    #define CONFIGURED_NAME_LIMIT 255u     /* 終端を含まない長さの上限 */

    /* 適用後 */
    #define CPLAT_SYM_LOADER_NAME_SIZE 256U
    #define CONFIGURED_NAME_MAX_LEN 255U
    ```

- **全体案と逆の案 (案 B)**: 定数は終端を含まない長さの上限 (`_MAX_LEN`) を基本とし、配列の宣言で `+ 1U` を書きます。

    ```c
    /* 案 B: 仕様の数値をそのまま定数にできる。宣言と容量の引数のたびに + 1U が要る */
    #define SAMPLE_NAME_MAX_LEN 63U
    char name[SAMPLE_NAME_MAX_LEN + 1U];
    cplat_strcpy(name, SAMPLE_NAME_MAX_LEN + 1U, source);
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 全体案の方向で進める。`_SIZE` は終端を含む容量、`_LEN` は終端を含まない長さを表し、配列の宣言は `_SIZE` の定数 1 個で書く。個別の点は Q-002 以降で決める。
- ➖ B: 終端を含まない長さの上限 (`_MAX_LEN`) を基本とし、配列の宣言と容量の引数で `+ 1U` を書く。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

全体案 A を採用します。補足はありません。`_SIZE` は終端込みの容量、`_LEN` は終端なしの長さ、配列の宣言は `_SIZE` の定数 1 個とします。個別の点は Q-002 以降の回答と整合しています。決定は LADR-001 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさ、C 標準と同じ数え方、覚える規則の少なさの順に重視しました。  
理由: 案 A は、終端の分の加算が容量の定義の 1 か所に集まり、配列の宣言、`cplat_strcpy` や `cplat_snprintf` の容量の引数、`sizeof` の結果がすべて同じ値になります。案 B は、宣言と容量の引数のたびに `+ 1U` が要り、1 か所の書き忘れが領域の不足になります。  
`size` が終端を含み `len` が終端を含まないという対応は、C 標準の `sizeof` と `strlen` の対応そのもので、Linux と Windows に共通です。OS の定数の `_MAX` や `LENGTH` は終端の扱いが混在するため、よりどころにできません。  
案 B の利点は、外部の仕様が「最大 63 バイト」と定める場合に、仕様の数値をそのまま定数にできることです。案 A でも規則 5 により `_MAX_LEN` を値で定義して `_SIZE` を導出できるため、この利点は失われません。

**Related**

[Q-002](#q-002-容量を表す定数の末尾の語)、[Q-003](#q-003-長さを表す語の綴り)、[Q-004](#q-004-長さの上限を表す定数の語順) は、全体案の語を確定します。[Q-014](#q-014-規範への記載場所) は、規範への書き方を決めます。

### Q-002 容量を表す定数の末尾の語

**Status**

解決済み

**Question**

終端を含む容量を表す定数の末尾を、対象を表す名詞と `_SIZE` の組 (`_TEXT_SIZE`、`_NAME_SIZE`、`_PATH_SIZE` など) にそろえ、`_BUFFER_SIZE` と `_BUF_SIZE` も使わないことにしてよいですか。

**Context**

- **経緯と背景**: 末尾が `_SIZE` の容量の定数 54 件のうち、`_BUFFER_SIZE` が 8 件 (`CPLAT_CTIME_BUFFER_SIZE`、`CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` など)、`_BUF_SIZE` が 10 件 (`SYSLOG_BUF_SIZE`、`POTR_TRACE_MESSAGE_BUF_SIZE` など) あります。残りの 36 件は、`_TEXT_SIZE`、`_NAME_SIZE`、`_MESSAGE_SIZE`、`_PATH_SIZE` のように、入れるものを表す名詞に `_SIZE` を付けています。  
  `_BUFFER_SIZE` と `_SIZE` は同じ意味です。両方を認めると、定数を作るたびにどちらにするかの選択が生じます。`BUF` は略語です。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 入れるものを表す名詞 + _SIZE */
    #define CPLAT_CTIME_TEXT_SIZE 32U
    #define SYSLOG_MESSAGE_SIZE 2048U
    #define POTR_TRACE_MESSAGE_SIZE 256U
    ```

    ```c
    /* 案 B: _BUFFER_SIZE も認める (略語の _BUF_SIZE だけ改める) */
    #define CPLAT_CTIME_BUFFER_SIZE 32U
    #define SYSLOG_BUFFER_SIZE 2048U
    #define POTR_TRACE_MESSAGE_BUFFER_SIZE 256U
    ```

    ```c
    /* 案 C: _CAPACITY にそろえる */
    #define CPLAT_CTIME_TEXT_CAPACITY 32U
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 入れるものを表す名詞と `_SIZE` の組にそろえる。`_BUFFER_SIZE` と `_BUF_SIZE` は使わない。
- ➖ B: 末尾が `_SIZE` であればよい。`_BUFFER_SIZE` は認め、略語の `_BUF_SIZE` だけ改める。
- ➖ C: 末尾を `_CAPACITY` にそろえる。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。容量の末尾は「名詞 + `_SIZE`」にそろえ、`_BUFFER_SIZE` と `_BUF_SIZE` は使いません。Q-001 と整合しています。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 覚える規則の少なさと、C 標準と同じ語であることを重視しました。  
理由: 同じ意味の末尾が 1 通りになり、定数を作るときの選択がなくなります。`_SIZE` は `sizeof` と容量の引数 `{name}_size` と同じ語のため、終端を含むことを連想しやすくなります。  
案 C の `_CAPACITY` は意味が明確ですが、第一者のコードでは個数の上限 (`ARGPARSER_INITIAL_CAPACITY`、`FILTER_SAMPLE_LINE_CAPACITY` など) に広く使われており、[byte] と個数の区別が名前から消えます。C 標準と容量の引数の語とも離れます。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-006](#q-006-ワイド文字の配列の容量の表し方)

### Q-003 長さを表す語の綴り

**Status**

解決済み

**Question**

終端を含まない長さを表す末尾の語を、`_LENGTH` ではなく `_LEN` にしてよいですか。

**Context**

- **経緯と背景**: 本文の長さを表す定数 44 件のうち、末尾が `_LEN` のものが 24 件 (`HEX_PREFIX_LEN`、`TRACE_FILE_TS_LEN` など)、`_LENGTH` のものが 6 件 (`CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH`、`ARGPARSER_LONG_PREFIX_LENGTH` など) あります。残りは `_BYTES`、`_CHARS`、`_DIGITS` です。  
  このリポジトリには、識別子で略語を避ける方針があります。`LEN` は `LENGTH` の略語です。一方で、`len` は C 標準の `strlen`、`strnlen`、`socklen_t` が使う綴りです。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A */
    #define HEX_PREFIX_LEN (sizeof(HEX_PREFIX) - 1U)
    #define SAMPLE_NAME_MAX_LEN 63U
    ```

    ```c
    /* 案 B */
    #define HEX_PREFIX_LENGTH (sizeof(HEX_PREFIX) - 1U)
    #define SAMPLE_NAME_MAX_LENGTH 63U
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `_LEN` にそろえる。略語を避ける方針の例外として規範に明記する。
- ➖ B: `_LENGTH` にそろえる。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。長さの綴りは `_LEN` とし、識別子の略語を避ける方針の例外として規範に明記します。Q-019 の引数名 (`_len`) とも整合しています。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: C 標準と同じ語であることを重視しました。  
理由: 全体案は「`_LEN` は `strlen` と同じ数え方」という対応で終端の扱いを覚えます。綴りを `strlen` と同じにすると、この対応が名前から直接読み取れます。Windows の定数は `MAX_COMPUTERNAME_LENGTH` (終端なし) と `LOCALE_NAME_MAX_LENGTH` (終端込み) のように `LENGTH` の扱いが混在しており、`_LENGTH` は終端なしの連想を持ちません。  
略語を避ける方針とは衝突します。案 A を選ぶ場合は、`LEN` を例外として規範に書く必要があります。方針の一貫性を優先する場合は案 B です。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-004](#q-004-長さの上限を表す定数の語順)

### Q-004 長さの上限を表す定数の語順

**Status**

解決済み

**Question**

長さの上限を表す定数の末尾を、`_LEN_MAX` ではなく `_MAX_LEN` (長さを表す語を最後に置く) にしてよいですか。

**Context**

- **経緯と背景**: 長さの上限を表す定数 23 件の末尾は、`_MAX` が 12 件、`_MAX_LEN` と `_MAX_LENGTH` が 2 件 (`CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN`、`CPLAT_REGEX_MAX_LENGTH`)、`LENGTH_MAX` が 1 件 (`LANGUAGE_LENGTH_MAX`) で、残りは `_LIMIT`、`_MAX_BYTES`、`_DIGITS_MAX` などです。  
  個数や値の上限は、第一者のコードでは末尾の `_MAX` が多数です (`CPLAT_SOCKET_WAIT_MAX`、`FILTER_SAMPLE_WORKER_MAX` など)。C 標準にも `MB_LEN_MAX`、`INT_MAX` のように `_MAX` を最後に置く例があります。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 最後の語が数え方を表す (_SIZE は sizeof、_LEN は strlen) */
    #define SAMPLE_NAME_MAX_LEN 63U
    #define SAMPLE_NAME_SIZE (SAMPLE_NAME_MAX_LEN + 1U)
    ```

    ```c
    /* 案 B: 上限を表す _MAX を最後に置く (個数の上限と同じ語順) */
    #define SAMPLE_NAME_LEN_MAX 63U
    #define SAMPLE_NAME_SIZE (SAMPLE_NAME_LEN_MAX + 1U)
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `_MAX_LEN` にする。
- ➖ B: `_LEN_MAX` にする。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。長さの上限は `_MAX_LEN` とします。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさを重視しました。  
理由: 案 A では、文字列の大きさを表す定数の最後の語が必ず `_SIZE` か `_LEN` になり、最後の語だけで終端の扱いが決まります。案 B の `SAMPLE_NAME_LEN_MAX` は末尾が `_MAX` で、現状で終端の扱いが混在している `_MAX` の定数 (`CPLAT_HOST_NAME_MAX` など) と見分けにくくなります。  
案 B の利点は、個数の上限 (`_MAX`) や C 標準の `MB_LEN_MAX` と語順がそろうことです。

**Related**

[Q-003](#q-003-長さを表す語の綴り) の回答が `_LENGTH` の場合は、`_MAX_LENGTH` と `_LENGTH_MAX` の選択として読み替えます。

### Q-005 OS の定数をまねた公開名の扱い

**Status**

解決済み

**Question**

OS の定数の名前をまねた cplat の公開定数 (`PLATFORM_PATH_MAX` など 7 個) も、例外にせず新しい規則の名前に改めてよいですか。

**Context**

- **経緯と背景**: 次の公開定数は、OS の定数に似せた名前を持ち、すべて終端を含む容量です。

    Table: OS の定数をまねた cplat の公開定数

    | 定数 | 値 | まねた OS の定数 | OS の定数の終端の扱い | 使用箇所 |
    | --- | --- | --- | --- | --- |
    | `PLATFORM_PATH_MAX` | `PATH_MAX` または `MAX_PATH` | `PATH_MAX`、`MAX_PATH` | 含む (同じ) | 配列の宣言 152 件 |
    | `PLATFORM_PATH_UTF8_MAX`、`PLATFORM_LONG_PATH_MAX`、`PLATFORM_LONG_PATH_UTF8_MAX` | Linux は `PATH_MAX`、Windows は `MAX_PATH * 3U`、32768 など | 同上 | 含む (同じ) | 配列の宣言 18 件と動的確保 |
    | `CPLAT_HOST_NAME_MAX` | 256 | POSIX の `HOST_NAME_MAX` | 含まない (逆) | 配列の宣言 11 件 |
    | `CPLAT_UI_LANGUAGE_TAG_MAX` | 85 | Windows の `LOCALE_NAME_MAX_LENGTH` | 含む (同じ) | 配列の宣言 33 件 |
    | `CPLAT_IPV4_ADDR_STRLEN` | 16 | POSIX の `INET_ADDRSTRLEN` | 含む (同じ) | 配列の宣言 7 件 |

    cplat の規範の「パスを受け取る領域の規則」は、`PLATFORM_PATH_MAX` 系の 4 個を使い分けると定めています。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: すべて改める (新しい名前は例) */
    char path[PLATFORM_PATH_SIZE];
    char name[CPLAT_HOST_NAME_SIZE];
    char text[CPLAT_IPV4_ADDR_TEXT_SIZE];
    ```

    ```c
    /* 案 B: OS に同じ意味の定数がある名前は残し、OS と終端の扱いが逆の名前だけ改める */
    char path[PLATFORM_PATH_MAX];      /* PATH_MAX と同じく終端を含む */
    char text[CPLAT_IPV4_ADDR_STRLEN]; /* INET_ADDRSTRLEN と同じく終端を含む */
    char name[CPLAT_HOST_NAME_SIZE];   /* HOST_NAME_MAX は終端を含まないため改める */
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 7 個すべてを新しい規則の名前に改める。
- ➖ B: OS に同じ意味の定数がある 6 個は例外として残し、OS と終端の扱いが逆の `CPLAT_HOST_NAME_MAX` だけ改める。
- ➖ C: 7 個すべてを例外として残す。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。OS の定数をまねた公開名 7 個を、すべて新しい規則の名前に改めます。値は Q-011 のとおり変えません。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさを、OS の定数と似た名前であることより重視しました。  
理由: OS の `_MAX` は終端の扱いが混在しています (`PATH_MAX` は含み、`NAME_MAX` と `HOST_NAME_MAX` は含まない)。OS の名前に似せても、読む人に終端の扱いは伝わりません。`CPLAT_HOST_NAME_MAX` は、似せた結果として POSIX と逆の意味になった実例です。  
案 B は、例外かどうかを判断するために、OS の定数ごとの終端の扱いを覚える必要があります。案 A は、第一者の定数なら末尾の語だけで判断できます。  
案 B の利点は、`PATH_MAX` に慣れた人が `PLATFORM_PATH_MAX` の意味を推測できることです。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-006](#q-006-ワイド文字の配列の容量の表し方) (`PLATFORM_PATH_MAX` と `PLATFORM_LONG_PATH_MAX` は Windows で `wchar_t` の要素数としても使われます)

### Q-006 ワイド文字の配列の容量の表し方

**Status**

解決済み

**Question**

`wchar_t` の配列の容量 (終端を含む要素数) は、`_SIZE` と区別して別の末尾 `_WCHAR_COUNT` で表すことにしてよいですか。

**Context**

- **経緯と背景**: `wchar_t` の配列では、要素数とバイト数が異なります (Windows では 1 要素が 2 バイト)。配列の宣言と Windows の API (`MultiByteToWideChar` の `cchWideChar` など) は要素数を使い、`sizeof` と `memcpy` はバイト数を使います。  
  第一者のコードで `wchar_t` の配列の容量を表す定数は、`PLATFORM_PATH_MAX` と `PLATFORM_LONG_PATH_MAX` を除いて 16 件あり、すべて Windows 用のコードです。末尾は `_CHARS` (6 件、`ACCOUNT_WINDOWS_NAME_CHARS` など)、`_WCHAR_CAP` (2 件)、`_CAP`、`_CAPACITY`、`_BUF_LEN`、`_MAX` に分かれます。`CPLAT_DLLMAIN_SURROGATE_WCHAR_COUNT` のように、`wchar_t` の個数を `_WCHAR_COUNT` で表す定数がすでにあります。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: _SIZE は [byte] だけを表す。wchar_t の要素数は別の末尾にする */
    #define ACCOUNT_WINDOWS_NAME_WCHAR_COUNT 257U /* 要素数 [wchar_t] (終端 NUL を含む) */
    WCHAR name[ACCOUNT_WINDOWS_NAME_WCHAR_COUNT];
    ```

    ```c
    /* 案 B: _SIZE は「配列の要素数」を表す。char では [byte]、wchar_t では要素数になる */
    #define ACCOUNT_WINDOWS_NAME_SIZE 257U /* 要素数 [wchar_t] (終端 NUL を含む) */
    WCHAR name[ACCOUNT_WINDOWS_NAME_SIZE];
    memcpy(dest, name, ACCOUNT_WINDOWS_NAME_SIZE); /* 誤り: バイト数は 514 */
    ```

    ```c
    /* 案 C: 既存の _CHARS にそろえる */
    #define ACCOUNT_WINDOWS_NAME_CHARS 257U
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `_SIZE` は [byte] だけを表す。`wchar_t` の配列の容量は `_WCHAR_COUNT` (要素数、終端 NUL を含む) で表す。
- ➖ B: `_SIZE` を「配列の要素数」と定め、`wchar_t` の配列にも `_SIZE` を使う。
- ➖ C: `wchar_t` の配列の容量は `_CHARS` で表す。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。`_SIZE` は [byte] だけを表し、`wchar_t` の配列の容量は `_WCHAR_COUNT` (要素数、終端込み) で表します。終端を含まない `wchar_t` の長さの末尾は、この Q では決まっていないため、[Q-020](#q-020-ワイド文字の長さの末尾) で確認します。決定は LADR-003 に記録します。

**Recommendation**

推奨: A  
優先した基準: 単位の取り違えの起きにくさを重視しました。  
理由: 案 B では、`_SIZE` が `sizeof` の結果と一致しない定数が生じ、「`_SIZE` は `sizeof` と同じ数え方」という全体案の対応が `wchar_t` で崩れます。バイト数を取る関数へ渡すと、領域の半分しか扱わない誤りになります。  
案 A は、名前に `WCHAR` が入るため、単位が要素数であることが使用箇所で分かります。Linux 用と共通のコードには `wchar_t` の文字列がないため、この末尾を使うのは Windows 用のコードだけです。  
案 C の `_CHARS` は、UTF-8 の文字数や、終端を含まない文字数とも読めます。  
`_WCHAR_COUNT` は、名前だけでは終端を含むことが伝わりません。終端を含まない `wchar_t` の長さには、`_WCHAR_LEN` のような別の末尾が要るかを、最終仕様で確かめる必要があります (現状の該当は `CPLAT_DLLMAIN_TRUNCATE_SUFFIX_LEN` と `ACCOUNT_LSA_MAX_STRING_CHARS` の 2 件です)。

**Related**

[Q-002](#q-002-容量を表す定数の末尾の語)、[Q-005](#q-005-os-の定数をまねた公開名の扱い)、[Q-007](#q-007-長さの単位とコード-ポイントの数)

### Q-007 長さの単位とコード ポイントの数

**Status**

解決済み

**Question**

`_LEN` と `_MAX_LEN` の単位を [byte] に固定し、文字 (コード ポイント) の数を表す定数は別の末尾 `_CHAR_COUNT` で表すことにしてよいですか。

**Context**

- **経緯と背景**: UTF-8 では 1 文字が 1 から 4 バイトになります。`strlen` はバイト数を返します。  
  第一者のコードには、文字の数を単位とする上限があります。`CPLAT_TEMP_PREFIX_MAX` (3) は一時ファイルの接頭辞に採用する文字数の上限で、配列は `char pfx_buf[(CPLAT_TEMP_PREFIX_MAX * CPLAT_UTF8_MAX_BYTES) + 1u]` と宣言されています。同じ値を持つ内部共有の `CPLAT_INTERNAL_TEMP_FILE_PREFIX_MAX` もあります。  
  該当する定数は少数です。規則がないと、`_MAX_LEN` にバイト数と文字数の両方が現れます。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 文字の数は _CHAR_COUNT、バイト数は _LEN と _SIZE */
    #define CPLAT_TEMP_PREFIX_MAX_CHAR_COUNT 3U
    #define CPLAT_TEMP_PREFIX_SIZE ((CPLAT_TEMP_PREFIX_MAX_CHAR_COUNT * CPLAT_UTF8_MAX_BYTES) + 1U)
    char pfx_buf[CPLAT_TEMP_PREFIX_SIZE];
    ```

    ```c
    /* 案 B: _MAX_LEN を使い、単位はコメントで示す */
    #define CPLAT_TEMP_PREFIX_MAX_LEN 3U /* [文字] */
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `_LEN` と `_MAX_LEN` は [byte] に固定する。文字の数は `_CHAR_COUNT` (上限は `_MAX_CHAR_COUNT`) で表す。
- ➖ B: `_LEN` と `_MAX_LEN` に文字の数も含め、単位はコメントで示す。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。`_LEN` と `_MAX_LEN` は [byte] に固定し、文字の数は `_CHAR_COUNT` と `_MAX_CHAR_COUNT` で表します。決定は LADR-003 に記録します。

**Recommendation**

推奨: A  
優先した基準: 単位の取り違えの起きにくさと、C 標準と同じ数え方を重視しました。  
理由: `_LEN` を `strlen` と同じ [byte] に固定すると、`_SIZE` との関係が常に「`_MAX_LEN + 1U`」になります。案 B では、文字数の `_MAX_LEN` に 1 を足して配列を宣言する誤りを、名前から見つけられません。

**Related**

[Q-006](#q-006-ワイド文字の配列の容量の表し方)

### Q-008 終端を置かない文字領域の扱い

**Status**

解決済み

**Question**

長さを別の変数で持ち、終端 NUL を置かない `char` の配列 (4 件) を、終端の分を含む `_SIZE` の配列に改め、「`char` の配列の要素数は必ず終端を含む」を例外なしの規則にしてよいですか。

**Context**

- **経緯と背景**: 次の 4 件は、`char` の配列ですが文字列として終端しません。宣言の形は文字列の配列と同じで、定数の名前は長さや桁数の上限です。

    Table: 終端を置かない文字領域

    | 定数 | 宣言 | 使われ方 |
    | --- | --- | --- |
    | `DECIMAL_DIGITS_MAX` (20) | `char digits[DECIMAL_DIGITS_MAX]` | 整数の桁を逆順に置き、桁数を使って転記する |
    | `SESSION_WINDOWS_ID_MAX_DIGITS` (10) | `char digits[SESSION_WINDOWS_ID_MAX_DIGITS]` | 同上 |
    | `POTR_AUTH_PEM_LABEL_MAX` (64) | `char current_label[POTR_AUTH_PEM_LABEL_MAX]` | `current_label_len` で長さを持ち、`label_len > POTR_AUTH_PEM_LABEL_MAX` で拒否する |
    | `POTR_AUTH_PEM_LINE_CAP` (128) | `char line_buf[POTR_AUTH_PEM_LINE_CAP]` | 行頭の一部を保持し、長さは別の変数で持つ |

- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 終端の分を含む容量にする。規則 4 (宣言は _SIZE の定数 1 個) に例外がなくなる */
    #define POTR_AUTH_PEM_LABEL_MAX_LEN 64U
    #define POTR_AUTH_PEM_LABEL_SIZE (POTR_AUTH_PEM_LABEL_MAX_LEN + 1U)
    char current_label[POTR_AUTH_PEM_LABEL_SIZE];
    ```

    ```c
    /* 案 B: 例外として認める。末尾は _MAX_LEN とし、宣言の行に終端を置かないことを書く */
    #define POTR_AUTH_PEM_LABEL_MAX_LEN 64U
    char current_label[POTR_AUTH_PEM_LABEL_MAX_LEN]; /* 終端 NUL を置かない。長さは current_label_len */
    ```

    ```c
    /* 案 C: 文字列でない領域は要素の型を uint8_t にし、char の配列と区別する */
    uint8_t current_label[POTR_AUTH_PEM_LABEL_MAX_LEN];
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 終端の分を含む `_SIZE` の配列に改める。`char` の配列の要素数は例外なく終端を含む。
- ➖ B: 終端を置かない `char` の配列を例外として認め、宣言の行に理由を書く。
- ➖ C: 終端を置かない領域は要素の型を `uint8_t` にする。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。終端を置かない文字領域 4 件を、終端の分を含む `_SIZE` の配列に改めます。`char` の配列の要素数は例外なく終端を含みます。この 4 件は配列が各 1 バイト増えます。Q-011 の Context が値の変わる例外としてこの 4 件を挙げており、矛盾しません。4 件はいずれもソース ファイル内の定義で、公開ヘッダーと公開の構造体には現れません (2026-12-15 に grep で確認)。決定は LADR-004 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさを重視しました。  
理由: 案 A では、`char x[N]` の `N` が必ず `_SIZE` になり、宣言を見て終端の有無を調べる必要がなくなります。機械検査 ([Q-016](#q-016-機械検査の追加)) も例外の一覧なしで書けます。  
案 B の `char current_label[..._MAX_LEN]` は、終端の分を忘れた宣言と同じ形です。レビューと機械検査のたびに、例外かどうかを確かめることになります。  
案 C は文字列の配列と型で区別できますが、文字を入れる領域を `uint8_t` にすると、文字リテラルとの比較や `memcpy` の相手の型でキャストが増えます。  
案 A では 1 件につき 1 バイト増えます。`POTR_AUTH_PEM_LABEL_MAX` と `POTR_AUTH_PEM_LINE_CAP` はファイルの中の構造体のメンバーで、公開の構造体と通信データの形式には影響しません。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-016](#q-016-機械検査の追加)

### Q-009 文字列以外の定数への語の適用

**Status**

解決済み

**Question**

`_SIZE` と `_LEN` の意味を文字列以外の定数でも固定し (`_SIZE` は [byte] の大きさ、`_LEN` は文字列の長さだけ)、個数を `_SIZE` で表す定数なども改めてよいですか。

**Context**

- **経緯と背景**: 文字列以外の定数は 314 件あります。大半は、バイト列の大きさを `_SIZE` や `_BYTES` で、個数を `_COUNT`、`_MAX`、`_CAPACITY` で表しており、全体案の語と衝突しません。  
  衝突するのは次の定数です。
    - 個数を `_SIZE` で表す定数: `OPERATOR_TABLE_SIZE` (表の要素数)、`POTR_FLOW_PEER_READY_CACHE_SIZE` (記録の件数)、`POTR_DEFAULT_WINDOW_SIZE`、`POTR_MAX_WINDOW_SIZE`、`POTR_MIN_WINDOW_SIZE` (パケットの数)
    - バイト列の長さを `_LEN` で表す定数: `DTLS_RECORD_HDR_LEN` (13)
    - 長さを `_SIZE` で表す定数: `BURST_MAGIC_SIZE` (`sizeof(BURST_MAGIC) - 1U`。終端を除く識別子の長さ)
    - パスの長さと読める個数の定数: `POTR_MAX_PATH` (経路の数の上限 8。Windows の `MAX_PATH` はパスの容量)

  ウィンドウ サイズは通信の分野の用語で、設定ファイルの項目名 `window_size` にも対応します。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 文字列以外でも語の意味を固定する (新しい名前は例) */
    #define OPERATOR_TABLE_COUNT ((size_t)STRING_CATALOG_FILTER_OPERATOR_MATCHES_I + 1U)
    #define DTLS_RECORD_HEADER_SIZE 13U
    #define POTR_PATH_MAX_COUNT 8U
    ```

    ```c
    /* 案 B: 規則の対象は文字列の大きさだけ。文字列以外の名前は変えない */
    #define OPERATOR_TABLE_SIZE ((size_t)STRING_CATALOG_FILTER_OPERATOR_MATCHES_I + 1U)
    #define DTLS_RECORD_HDR_LEN 13U
    #define POTR_MAX_PATH 8U
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 文字列以外でも `_SIZE` は [byte] の大きさ、`_LEN` は文字列の長さだけに使う。分野の用語 (ウィンドウ サイズなど) は例外として規範に挙げる。
- ➖ B: 規則の対象は文字列の大きさを表す定数だけにし、文字列以外の定数の名前は変えない。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。文字列以外でも `_SIZE` は [byte] の大きさ、`_LEN` は文字列の長さだけに使い、分野の用語は例外として規範に挙げます。Q-019 の案 A (バイト列の大きさは `_size`) と整合しています。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 覚える規則の少なさと、取り違えの起きにくさを重視しました。  
理由: 案 B では、`_SIZE` を見たときに、まず文字列の定数かどうかを判断する必要があります。案 A では、`_SIZE` は常に `sizeof` と同じ [byte]、`_LEN` は常に `strlen` と同じ数え方になり、定数の種類を問わず同じ読み方ができます。  
`POTR_MAX_PATH` は、Windows の `MAX_PATH` と同じ語の並びで意味が異なり、Linux と Windows に共通の読み方を妨げます。  
ウィンドウ サイズのような分野の用語まで改めると、設定ファイルの項目名や通信の文献の語と離れます。例外として規範に挙げる案を推奨に含めました。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-010](#q-010-条件式フィルターの行幅の扱い)

### Q-010 条件式フィルターの行幅の扱い

**Status**

解決済み

**Question**

cplat の条件式フィルターの「行幅」(終端 NUL を含む 1 行の領域のバイト数) を表す定数と引数を、`WIDTH` から `SIZE` に改めてよいですか。

**Context**

- **経緯と背景**: 条件式フィルターは、条件式の 1 行を固定の大きさの領域に入れます。この大きさを「行幅」と呼び、公開定数 `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MIN` (8、終端 NUL を含む) と `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX` (1024)、引数 `line_width`、プロセス間で共有するフィルター オブジェクトのヘッダーの欄 `line_width` で表します。  
  利用側は `char rows[kLineCapacity][kLineWidth]` や `char line[FILTER_SAMPLE_LINE_WIDTH]` のように、行幅をそのまま `char` の配列の要素数に使います。意味は全体案の `_SIZE` (終端を含む容量) と同じです。  
  `WIDTH` は、第一者のコードで表示の桁数 (`ARGPARSER_USAGE_SHORT_NAME_WIDTH` は [文字]) や、パケットの数 (`POTR_FLOW_TURN_WIDTH`) にも使われています。
- **根拠資料**: [filter.h](../../../../cplat/prod/include/cplat/string_catalog/filter.h)
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 終端を含む容量として _SIZE で表す (新しい名前は例) */
    #define CPLAT_STRING_CATALOG_FILTER_LINE_SIZE_MAX 1024U
    char line[FILTER_SAMPLE_LINE_SIZE];
    int cplat_string_catalog_filter_compile(..., size_t line_size, size_t line_capacity, ...);
    ```

    ```c
    /* 案 B: 「行幅」を条件式フィルターの用語として残し、Doxygen に終端を含むことを書く */
    #define CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX 1024U
    char line[FILTER_SAMPLE_LINE_WIDTH];
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 定数、引数、ヘッダーの欄の名前を `SIZE` に改める。
- ➖ B: 「行幅」を条件式フィルターの用語として残し、規範に例外として挙げる。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。条件式フィルターの行幅の定数、引数、ヘッダーの欄の名前を `SIZE` に改めます。値と形式は Q-011 のとおり変えません。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 同じ数え方に同じ語を使うことを重視しました。  
理由: 行幅は `char` の配列の要素数にそのまま使われ、終端を含みます。全体案の規則 4 (宣言は `_SIZE` の定数 1 個) を例外なしで適用するには、行幅も `_SIZE` である必要があります。`WIDTH` は表示の桁数とも読め、終端を含むことを連想しません。  
案 A は名前だけを変え、値、領域の大きさ、共有するフィルター オブジェクトのバイトの並びは変えません。  
この Q は、条件式フィルターの設計文書を読まずに、公開ヘッダーと利用側のコードだけから判断しています。「行幅」に設計上の別の意味がある場合は、補足で指摘してください。

**Related**

[Q-009](#q-009-文字列以外の定数への語の適用)

### Q-011 移行での定数の値の扱い

**Status**

解決済み

**Question**

既存の定数の移行では、名前だけを用途に合わせて改め、定数の値、配列の大きさ、構造体の配置は変えないことを原則にしてよいですか。

**Context**

- **経緯と背景**: 名前と用途が食い違う定数は、「名前を用途に合わせる」か「値を名前に合わせる」かで直せます。  
  `POTR_MAX_ADDR_LEN` (64) は、公開構造体 `potr_service_def` のメンバー 4 個 (`multicast_group`、`broadcast_addr`、`src_addr[8]`、`dst_addr[8]`) の大きさです。名前を `POTR_ADDR_SIZE` に改めれば値は 64 のままです。値を名前に合わせて「長さの上限 64、容量 65」にすると、構造体の大きさとメンバーの位置が変わります。  
  公開の構造体のメンバーの大きさに使われる文字列の定数は、ほかに `CPLAT_SESSION_ID_TEXT_SIZE`、`CPLAT_STRING_CATALOG_TEXT_MAX`、`STRUCT_META_DIAGNOSTIC_MESSAGE_SIZE` があります。通信データの形式に入る文字列の定数は、[Q-010](#q-010-条件式フィルターの行幅の扱い) の行幅だけです。  
  値が変わるのは、[Q-008](#q-008-終端を置かない文字領域の扱い) で案 A を選んだ場合の 4 件 (各 1 バイト増) だけです。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 名前を用途に合わせる。sizeof(potr_service_def) は変わらない */
    #define POTR_ADDR_SIZE 64U
    char multicast_group[POTR_ADDR_SIZE];
    ```

    ```c
    /* 案 B: 値を見直す。例は長さの上限を 64 にした場合で、構造体の大きさが変わる */
    #define POTR_ADDR_MAX_LEN 64U
    #define POTR_ADDR_SIZE (POTR_ADDR_MAX_LEN + 1U)
    char multicast_group[POTR_ADDR_SIZE];
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 名前だけを改め、値、配列の大きさ、構造体の配置は変えない。値の見直しが要る定数は、この案件と分けて扱う。
- ➖ B: 名前の移行と同時に、値も定数ごとに見直す。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。名前だけを改め、値、配列の大きさ、構造体の配置は変えません。値の見直しが要る定数は別の案件とし、見つかった時点で残課題一覧に記録します。決定は LADR-005 に記録します。

**Recommendation**

推奨: A  
優先した基準: 移行の正しさを確かめやすいことを重視しました。  
理由: 値は用途と仕様から決まり、名前の規則からは決まりません。名前だけを変える移行は、「変更の前後で、対象の配列の `sizeof` と構造体のメンバーの `offsetof` が同じ」という 1 つの条件で正しさを確かめられます。値の変更を混ぜると、長さの検査の境界、切り詰めの位置、構造体の配置の確認が定数ごとに必要になり、名前の移行の誤りと区別しにくくなります。  
調査では、値が用途に対して誤っている定数は見つかっていません。

**Related**

[Q-008](#q-008-終端を置かない文字領域の扱い)、[Q-017](#q-017-移行の受入条件)

### Q-012 旧名の扱いと移行の進め方

**Status**

解決済み

**Question**

改名する定数の旧名は、互換用のマクロとして残さず、第一者のすべての使用箇所を同じ案件で新しい名前へ改めることにしてよいですか。

**Context**

- **経緯と背景**: 起点の残課題一覧は、旧名を互換用の別名として残す案を挙げていました。第一者のコードは製造中で、公開名の変更は許容されています。  
  公開ヘッダーの定数を改名すると、使用箇所はほかの app にも及びます。例えば `PLATFORM_PATH_MAX` は `app/cplat`、`app/porter`、`app/override-sample`、`app/string-catalog-sample`、`app/struct-meta` の配列の宣言 152 件で使われ、`CPLAT_STRING_CATALOG_TEXT_MAX` は生成器のひな形 (`app/cplat/bin_internal/string_catalog_gen.py`) にも現れます。`app/cplat` と `app/porter` はサブモジュールです。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 旧名を残さない */
    #define POTR_ADDR_SIZE 64U
    ```

    ```c
    /* 案 B: 旧名を別名として残す */
    #define POTR_ADDR_SIZE 64U
    #define POTR_MAX_ADDR_LEN POTR_ADDR_SIZE /* 旧名。終端 NUL を含む */
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 旧名を残さない。規範の改定と、第一者のすべての使用箇所 (各 app、テスト、生成器のひな形、文書の例) の改名を同じ案件で行う。
- ➖ B: 旧名を互換用の別名として残し、使用箇所は段階的に改める。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。旧名を残さず、規範の改定と第一者のすべての使用箇所の改名を同じ案件で行います。決定は LADR-005 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさを重視しました。  
理由: 旧名が残ると、終端の扱いが名前から分からない定数 (`POTR_MAX_ADDR_LEN` など) を新しいコードが使い続けられます。規則の目的は「末尾の語だけで終端の扱いが決まる」ことで、旧名が 1 個でも残る間は成り立ちません。機械検査も、旧名を許す一覧が要ります。  
案 B が意味を持つのは、第一者の外に利用者がいて、同時に改められない場合です。現状は、使用箇所がすべてこのリポジトリとサブモジュールの中にあります。

**Related**

[Q-013](#q-013-規則を適用する範囲)、[Q-017](#q-017-移行の受入条件)

### Q-013 規則を適用する範囲

**Status**

解決済み

**Question**

新しい規則 (名前の末尾、配列の宣言、長さの検査) を、各 app の製品コードに加えて、どの範囲へ適用しますか。

**Context**

- **経緯と背景**: 現行の R1 から R6 の適用範囲は、各 app の製品コード (`prod` 配下) だけです。テスト、framework、生成されたコード、生成器のひな形は対象外です。命名規則の章は、`app/` 配下の C/C++ のすべての識別子を対象にしています。  
  調査で見つかった、製品コード以外の文字列の定数と宣言は次のとおりです。
    - テスト: 容量の定数が 6 件 (`kLineWidth` が 4 件、`kEnvironmentValueMax`、`kInitialCapacity`)。公開定数を使う配列の宣言が多数 (`char dest[CPLAT_STRING_CATALOG_TEXT_MAX]` など)
    - framework: 名前付きの文字列の定数はなし。要素数が直値の文字配列が `framework/testfw` に 6 件 (`char buf[4096]` など)、`wchar_t dir[MAX_PATH + 1]` が 1 件
    - 生成器のひな形: `app/cplat/bin_internal/string_catalog_gen.py` が出力する `char text[CPLAT_STRING_CATALOG_TEXT_MAX];` の 1 件

  公開定数を改名すると、テストと生成器のひな形の使用箇所は、適用範囲に関わらず改める必要があります。この Q が決めるのは、テストや framework が自分で定義する定数と宣言にも規則を適用するかどうかです。  
  R5 (直値を書かない) の適用範囲は、この Q では変えません。テストの入力と期待値の直値は、現行どおり認めます。

**Answer**

選択方式: 複数選択

- ✅ A: (推奨) テスト コード (`app/*/test`) が定義する名前付きの定数と、その定数を使う宣言
- ✅ B: (推奨) framework の第一者のコード (`framework/testfw`、`framework/docsfw`)
- ✅ C: (推奨) 生成器のひな形と、生成器が出力するコード
- ➖ D: 製品コードだけに適用する (A から C を選ばない)
- ➖ E: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

複数選択の A、B、C を採用します。補足はありません。テスト コード、framework の第一者のコード、生成器のひな形と生成器が出力するコードにも規則を適用します。決定は LADR-006 に記録します。

**Recommendation**

推奨: A、B、C  
優先した基準: 覚える規則の少なさと、取り違えの起きにくさを重視しました。  
理由: `_SIZE` と `_LEN` の意味が場所によって変わると、テストや framework のコードを読むたびに、規則の対象かどうかを判断することになります。テストは製品コードの公開定数と自分の定数を同じ式の中で使うため (`char rows[kWideCapacity][kLineWidth]` など)、同じ読み方ができる必要があります。  
生成器が出力するコードは製品コードとしてコンパイルされ、利用者が読みます。ひな形を対象外にすると、出力されたコードだけが規則から外れます。

**Related**

[Q-012](#q-012-旧名の扱いと移行の進め方)、[Q-014](#q-014-規範への記載場所)、[Q-016](#q-016-機械検査の追加)

### Q-014 規範への記載場所

**Status**

解決済み

**Question**

新しい規則は、コーディング規範の「名前付きの整数定数」の節に R7 として追加し、R5 と R6 からは参照する形にしてよいですか。

**Context**

- **経緯と背景**: 関係する現行の記載は、[コーディング規範](../../coding-guideline.md) の 3 か所にあります。
    - 「名前付きの整数定数」の R5 (直値の例外に「終端の 1 [byte]」がある) と R6 (公開する出力領域の定数)。適用範囲は製品コードだけ
    - 「命名規則」の章の「出力引数」の節 (容量の引数は `{name}_size`)
    - 「マクロ」の「命名」の節の例 (`SAMPLE_PATH_MAX 260`)

  新しい規則は、名前の規則 (末尾の語) と書き方の規則 (配列の宣言、長さの検査、コメント) の両方を含みます。[Q-013](#q-013-規則を適用する範囲) の回答によっては、R1 から R6 と適用範囲が異なります。
- **各案の具体例・コード比較**:

    ```text
    案 A: 「名前付きの整数定数」に R7 を追加する
      R5  例外 1 の「終端の 1 [byte]」を、「R7 が定める定義の中」に限る
      R6  定数の名前は R7 に従う、と 1 文を加える
      R7  文字列の大きさを表す定数 (用語、末尾の語、配列の宣言、長さの検査、コメントの形、適用範囲、検証)
    ```

    ```text
    案 B: R6 を書き直して吸収する
      R6  「出力領域の大きさを公開する」を「文字列の大きさを表す」に広げ、公開 API の規則をその一部にする
    ```

    ```text
    案 C: 名前の規則は「命名規則」の章、書き方の規則は R5 と R6 に分けて書く
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) R7 として追加し、R5 と R6 から参照する。
- ➖ B: R6 を書き直して吸収する。
- ➖ C: 名前の規則を「命名規則」の章に、書き方の規則を R5 と R6 に分けて書く。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。規則は R7 として追加し、R5 と R6 から参照します。決定は LADR-007 に記録します。

**Recommendation**

推奨: A  
優先した基準: 規則を 1 か所で読めることを重視しました。  
理由: 名前と書き方は、同じ対応 (`_SIZE` は `sizeof`、`_LEN` は `strlen`) から導かれます。1 つの節にまとめると、用語の定義、規則、例、検証を続けて読めます。  
案 B は、R6 の本来の主題 (公開 API が出力領域の大きさを公開する義務) と、すべての文字配列に及ぶ命名の規則が 1 つの節に混ざります。案 C は、同じ対応の説明が 2 か所に分かれます。  
R7 は R1 から R6 と適用範囲が異なる場合があるため、節の中に R7 の適用範囲を書く必要があります。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-013](#q-013-規則を適用する範囲)

### Q-015 OS の定数に 1 を足す宣言

**Status**

解決済み

**Question**

OS の定数に 1 を足す文字配列の宣言 (`MAX_COMPUTERNAME_LENGTH + 1U`、`MAX_PATH + 1`) も、名前付きの容量の定数を定義して、宣言から `+ 1` をなくすことにしてよいですか。

**Context**

- **経緯と背景**: OS の定数には、終端を含まないもの (`MAX_COMPUTERNAME_LENGTH`、`NAME_MAX`、`HOST_NAME_MAX`) があります。終端を含む定数でも、OS の API の仕様が「定数 + 1 の領域を渡す」と定める場合があります (`MAX_PATH + 1`)。製品コードと framework の該当は 5 件です。

    ```c
    /* 現状 */
    WCHAR computer[MAX_COMPUTERNAME_LENGTH + 1U]; /* app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c:262 */
    wchar_t wvolume[MAX_PATH + 1];                /* app/cplat/prod/libsrc/cplat/win32/file_api.c:271。272 行も同じ */
    char fs_name[MAX_PATH + 1];                   /* app/cplat/prod/src/cmd/bench-io/bench_report.c:358 */
    wchar_t dir[MAX_PATH + 1];                    /* framework/testfw/libsrc/test_com/testPort_windows.cc:211 */
    ```

    同じ用途で、名前付きの定数を定義している箇所もあります (`#define PROCESS_SYSTEM_DIRECTORY_WCHAR_CAP (MAX_PATH + 1U)`)。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 容量の定数を定義し、+ 1U は定義の 1 か所に書く (末尾の語は Q-006 の回答に従う) */
    #define ACCOUNT_COMPUTER_NAME_WCHAR_COUNT (MAX_COMPUTERNAME_LENGTH + 1U)
    WCHAR computer[ACCOUNT_COMPUTER_NAME_WCHAR_COUNT];
    ```

    ```c
    /* 案 B: OS の定数に 1 を足す宣言は、例外として認める */
    WCHAR computer[MAX_COMPUTERNAME_LENGTH + 1U];
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 名前付きの容量の定数を定義し、宣言から `+ 1` をなくす。
- ➖ B: OS の定数に 1 を足す宣言は、例外として認める。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。OS の定数に 1 を足す宣言は、名前付きの容量の定数の定義に置き換えます。決定は LADR-007 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさを重視しました。  
理由: 案 A では、文字配列の宣言に `+ 1` が現れたら誤りの候補、という 1 つの見方で読めます。案 B では、足している相手が終端を含まない OS の定数かどうかを、宣言ごとに調べる必要があります。OS の `_MAX` は終端の扱いが混在するため、この判断は名前からできません。  
定義にすると、終端を含まない OS の定数であることと、OS の API の仕様への参照 (`see:`) を、定義のコメントの 1 か所に書けます。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-006](#q-006-ワイド文字の配列の容量の表し方)、[Q-016](#q-016-機械検査の追加)

### Q-016 機械検査の追加

**Status**

解決済み

**Question**

新しい規則を保つための機械検査 (スクリプト) を追加し、規範の「検証」に手順を書くことにしてよいですか。

**Context**

- **経緯と背景**: コーディング規範のほかの節 (実装コメント、処理を区切る空行、関数の記載順、出力引数) には「検証」の項があり、違反を検出するコマンドやスクリプトを示しています。  
  今回の調査は、定数の定義と配列の宣言を正規表現で集めるスクリプトで行いました。同じ方法で、次の違反を機械的に検出できます。
    - `char` の配列の宣言で、要素数が `_SIZE` の定数、`sizeof` の式、直値のいずれでもないもの (`char x[FOO_MAX_LEN]`、`char x[FOO_MAX]` など)
    - 文字配列の宣言の要素数に `+ 1` があるもの
    - 文字配列の要素数に使われている定数で、末尾が `_SIZE` でないもの
    - 使用箇所の `X_SIZE - 1U`

  定数が文字列の大きさかどうかは、名前だけでは判定できません。検査は「文字配列の宣言に使われる定数」を起点にします。長さの検査の比較演算子 (`>=` と `>`) の誤りは、この方法では検出できません。
- **各案の具体例・コード比較**:

    ```text
    案 A の検査の出力の例
    app/sample/prod/libsrc/sample/name.c:42: char name[SAMPLE_NAME_MAX_LEN + 1U]; 文字配列の宣言に + 1 があります
    app/sample/prod/libsrc/sample/name.c:57: char path[SAMPLE_PATH_MAX]; 要素数の定数の末尾が _SIZE ではありません
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 機械検査を追加し、規範の「検証」に手順を書く。検査の対象は [Q-013](#q-013-規則を適用する範囲) の適用範囲に合わせる。
- ➖ B: 機械検査は追加せず、レビューで確かめる。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。機械検査を追加し、規範の「検証」に手順を書きます。補足に CI での実行の希望の記載がないため、Q の記載のとおり [Q-021](#q-021-機械検査の実行場所) で確認します。決定は LADR-007 に記録します。

**Recommendation**

推奨: A  
優先した基準: 規則が保たれ続けることを重視しました。  
理由: 今回の現状 (終端を含む容量の末尾が 12 通り) は、規則と検査がない状態で定数が増えた結果です。移行の後も、検査がなければ同じ経過をたどります。移行そのものの完了の確認にも、同じ検査を使えます。  
検査を CI で実行するか、手元で実行する手順にとどめるかは、この Q では決めていません。案 A を選ぶ場合は、補足に希望を書いてください。記載がなければ、追加の Q で確認します。

**Related**

[Q-008](#q-008-終端を置かない文字領域の扱い)、[Q-013](#q-013-規則を適用する範囲)、[Q-015](#q-015-os-の定数に-1-を足す宣言)、[Q-017](#q-017-移行の受入条件)

### Q-017 移行の受入条件

**Status**

解決済み

**Question**

移行の完了を、次のどの条件で確かめますか。

**Context**

- **経緯と背景**: 起点の残課題一覧は、受入条件の案として、名前と用途の一致、境界値の試験、公開ヘッダーを使うコードのコンパイル、構造体の配置、通信データの長さの確認を挙げていました。この案は未合意です。  
  [Q-011](#q-011-移行での定数の値の扱い) で「名前だけを改め、値は変えない」を選んだ場合、移行による動作の変化はない想定です。確認は、値と配置が変わっていないことと、改名の漏れがないことが中心になります。  
  cplat の全体テストは Windows で約 3 時間かかります。Linux と Windows の両方で動く構成を保つことは、リポジトリの共通の条件です。

**Answer**

選択方式: 複数選択

- ✅ A: (推奨) 調査記録の文字列に関わる定数 (193 件) のすべてについて、移行後の名前と用途の分類が一致し、例外には規範に理由がある。
- ✅ B: (推奨) [Q-016](#q-016-機械検査の追加) の機械検査の検出が 0 件である (機械検査を追加する場合)。
- ✅ C: (推奨) 公開の構造体と、改名した定数を要素数に使う配列について、変更の前後で `sizeof` と `offsetof` が同じことを、Linux と Windows で確かめる。
- ✅ D: (推奨) 変更した app のビルドと既存のテストが、Linux と Windows で成功する。警告が増えていない。
- ➖ E: 改名した定数ごとに、長さが 0、上限ちょうど、上限超過の境界値の試験を新しく追加する。
- ➖ F: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

複数選択の A、B、C、D を採用します。補足はありません。D の Windows での確認の範囲は、この Q では決まっていないため、[Q-022](#q-022-windows-での確認の範囲) で確認します。決定は LADR-008 に記録します。

**Recommendation**

推奨: A、B、C、D  
優先した基準: 移行で起こり得る誤りを、漏れなく検出できることを重視しました。  
理由: 名前だけを変える移行で起こり得る誤りは、改名の漏れ、容量と長さの上限の定数の取り違え、定義の `+ 1U` の誤りです。改名の漏れはコンパイルと機械検査 (B、D) で、値の誤りは `sizeof` と `offsetof` の比較 (C) で検出できます。A は、分類の結果が規範と合うことの最終の確認です。  
E の境界値の試験は、値と検査の式が変わらない定数では、既存のテストと同じ結果を確かめるだけになります。[Q-008](#q-008-終端を置かない文字領域の扱い) や [Q-015](#q-015-os-の定数に-1-を足す宣言) で宣言や検査の式を書き換える箇所に、既存のテストが境界を確かめていない場合は、その箇所に限って追加する案を推奨します。  
Windows での全体テストの実行の範囲は、D を選ぶ場合に最終仕様で具体化します。

**Related**

[Q-011](#q-011-移行での定数の値の扱い)、[Q-012](#q-012-旧名の扱いと移行の進め方)、[Q-016](#q-016-機械検査の追加)

### Q-018 容量を引数に渡すときの書き方

**Status**

解決済み

**Question**

文字列を書き込む関数 (`cplat_strcpy`、`cplat_snprintf` など) に配列の容量を渡すとき、配列を直接参照できる場所では `sizeof(配列)` で渡すことを規則にしますか。

**Context**

[Q-001](#q-001-理想の規則の全体案) の全体案は、定数の名前と配列の宣言の書き方を定めますが、関数に容量を渡すときの書き方を定めていません。容量の引数に定数を書くと、配列の宣言と呼び出しの 2 か所に同じ定数が現れます。配列の大きさを変えたときに呼び出しの側を直し忘れると、境界外への書き込みになります。

Table: 第一者のコードで容量の引数に渡している値 (2026-12-15 調査。`cplat_strcpy`、`cplat_strcat`、`cplat_snprintf`、`cplat_vsnprintf` の呼び出し)

| 範囲 | `sizeof(配列)` | 大文字の定数 |
| --- | --- | --- |
| cplat | 68 | 1 |
| porter | 28 | 9 |
| ルートの app | 4 | 0 |

定数を渡している例です (porter の公開ヘッダーの使用例)。

```c
/* 現状: 宣言 (char src_addr[..][POTR_MAX_ADDR_LEN]) と呼び出しの 2 か所で同じ定数を使う */
cplat_strcpy(service.src_addr[0], POTR_MAX_ADDR_LEN, "127.0.0.1");

/* 案 A: 配列そのものから容量を求める */
cplat_strcpy(service.src_addr[0], sizeof(service.src_addr[0]), "127.0.0.1");
```

CERT C のコーディング標準 (STR31-C など) も、容量の引数を配列の宣言と同じものから求めることを勧めています。

配列の先頭を指すポインターしか持たない場所 (引数で受け取った書き込み先など) では、`sizeof` は使えません。その場合は、受け取った容量の引数 ([Q-019](#q-019-大きさを表す引数の名前)) か、名前付きの `_SIZE` の定数を渡します。

`sizeof` をポインターに適用する誤り (ポインターの大きさの 8 が返る) は、GCC の `-Wsizeof-pointer-memaccess` などで一部を検出できますが、すべては検出できません。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 配列を直接参照できる場所では `sizeof(配列)` で渡す。ポインターしか持たない場所では、容量の引数か `_SIZE` の定数を渡す。
- ➖ B: 容量の引数には、常に `_SIZE` の定数を渡す。
- ➖ C: 書き方は定めない。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。配列を直接参照できる場所では `sizeof(配列)` で渡し、ポインターしか持たない場所では容量の引数か `_SIZE` の定数を渡します。配列の要素数を求めるマクロを cplat に設けるかは、この Q では決まっていないため、[Q-023](#q-023-配列の要素数を求めるマクロ) で確認します。決定は LADR-009 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量の取り違えの起きにくさ、C 標準と同じ書き方、覚える規則の少なさの順に重視しました。  
理由: 案 A では、容量の値が配列の宣言から自動的に決まり、二重管理がなくなります。第一者のコードの大半 (100 件中 90 件) はすでにこの書き方です。案 B では、宣言と呼び出しの定数が一致していることを、人が確かめ続ける必要があります。  
重要な制約: `sizeof` をポインターに使う誤りを防ぐため、配列の要素数を求めるマクロ (MSVC の `_countof` に相当) を cplat に設けるかは、案 A を選んだ場合に最終仕様で具体化します。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-016](#q-016-機械検査の追加)、[Q-019](#q-019-大きさを表す引数の名前)

### Q-019 大きさを表す引数の名前

**Status**

解決済み

**Question**

関数の引数と構造体のメンバーのうち大きさを表すものの名前を、次の案 A の規則で規範化しますか。

**Context**

[Q-001](#q-001-理想の規則の全体案) は定数の名前を扱います。同じ取り違えは、関数の引数と構造体のメンバーでも起こります。現行の規範 ([コーディング規範](../../coding-guideline.md)) が定めているのは、「容量を表す [in] 引数は `{name}_size`」と、変換・整形 API の `dest` と `dest_size` だけです。

Table: cplat の公開ヘッダーで大きさを表す引数の名前 (2026-12-15 調査。件数は宣言の数)

| 名前の末尾 | 件数 | 例 | 意味 |
| --- | --- | --- | --- |
| `_size`、`size` | 108 | `dest_size`、`image_size`、`request_size` | 書き込み先の容量 [byte]、またはデータの大きさ [byte] |
| `_capacity`、`capacity` | 29 | `fields_capacity`、`matches_capacity`、`response_capacity`、`line_capacity` | 要素の個数の容量。ただし `response_capacity` は [byte] |
| `_count`、`count` | 31 | `line_count`、`field_count_out` | 有効な要素の個数 |
| `_len`、`len` | 26 | `text_len`、`src_len`、`aad_len` | 文字列の長さ、またはバイト列の大きさ |
| `_length`、`length` | 16 | `key_length`、`fobj_length` | 同上 (綴りだけが違う) |
| `_bytes` | 5 | `max_bytes`、`input_max_bytes` | 上限 [byte] (終端 NUL を含む) |

食い違いは次のとおりです。

- 長さの綴りが `_len` と `_length` の 2 通りあります。
- バイト列の大きさに `_len` (`src_len`、`aad_len`) と `_size` (`request_size`、`image_size`) の両方を使っています。
- 書き込み先の容量 [byte] に `_size` (`dest_size`) と `_capacity` (`response_capacity`) の両方を使っています。
- 終端込みの上限に `_bytes` (`max_bytes`) を使っています。

案 A の規則です。定数の規則 ([Q-001](#q-001-理想の規則の全体案)) と同じ語を、同じ意味で使います。

Table: 案 A の引数の名前の規則

| 名前 | 意味 | 単位 | 終端 NUL | 例 |
| --- | --- | --- | --- | --- |
| `{name}_size` | 書き込み先の容量、またはバイト列の大きさ | byte | 文字列の容量なら含む | `dest_size`、`image_size`、`request_size` |
| `{name}_len` | 文字列の長さ | byte | 含まない | `text_len`、`key_len` (キーが文字列の場合) |
| `{name}_max_len`、`max_{name}_len` | 文字列の長さの上限 | byte | 含まない | `input_max_len` |
| `{name}_capacity` | byte 以外の要素の配列が持てる要素の個数 | 個 | - | `fields_capacity`、`matches_capacity` |
| `{name}_count` | 有効な要素の個数 | 個 | - | `line_count`、`field_count_out` |

```c
/* 現状 */
int cplat_compress(uint8_t *dst, size_t *dst_len, const uint8_t *src, size_t src_len);
typedef int (*cplat_ipc_handler_fn)(..., void *response_buffer, size_t response_capacity,
                                    size_t *response_size_out, ...);
int cplat_line_buffer_read(cplat_line_buffer *buffer, FILE *stream, size_t max_bytes, ...);

/* 案 A */
int cplat_compress(uint8_t *dst, size_t *dst_size, const uint8_t *src, size_t src_size);
typedef int (*cplat_ipc_handler_fn)(..., void *response_buffer, size_t response_size,
                                    size_t *response_size_out, ...);
int cplat_line_buffer_read(cplat_line_buffer *buffer, FILE *stream, size_t max_size, ...);
```

案 A でバイト列に `_len` を使わないのは、[Q-009](#q-009-文字列以外の定数への語の適用) の推奨 (`_LEN` は文字列専用) と合わせるためです。一方、POSIX の `recv(fd, buf, len, flags)` や `memcpy(dest, src, n)` のように、バイト列の大きさを `len` と呼ぶ例も世間には多くあります。案 B はこの慣習を残す案です。

cplat の空白区切り行解析の案件で追加した `cplat_line_split_fields` の `fields_capacity` は、案 A に合っています。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 上の表の規則で規範化する。`_length` と `_bytes` は使わず、バイト列の大きさは `_size` にそろえる。
- ➖ B: 上の表の規則で規範化するが、バイト列の大きさには `_len` も認める (`_len` は文字列の長さとバイト列の大きさの両方を表す)。
- ➖ C: 引数の名前は規範化しない (現行の `{name}_size` の規則だけを残す)。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:37:25 JST

**Assessment**

案 A を採用します。補足はありません。引数と構造体のメンバーの名前を、`_size`、`_len`、`_max_len`、`_capacity`、`_count` の規則で規範化し、`_length` と `_bytes` は使いません。バイト列の大きさは `_size` にそろえます。個々の引数の分類は最終仕様に一覧で載せます。決定は LADR-010 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさ、覚える規則の少なさ、C 標準と同じ数え方の順に重視しました。  
理由: 案 A では、`_size` は `sizeof` と同じく byte 数 (文字列なら終端込み)、`_len` は `strlen` と同じく文字列の長さ、という 1 組の対応だけを覚えれば、定数、引数、メンバーのどれも読めます。案 B では、`_len` を見たときに、終端を含まない文字列の長さか、終端の概念がないバイト列の大きさかを、型や説明から判断する必要があります。  
重要な制約: 公開関数の引数の名前を変えても ABI は変わりませんが、Doxygen の `@param` と利用側の説明はあわせて直す必要があります。どの引数がどの区分に当たるか (例: `key_length` のキーが文字列かバイト列か) は、案 A または B を選んだ場合に全件を分類し、最終仕様に一覧で載せます。

**Related**

[Q-001](#q-001-理想の規則の全体案)、[Q-003](#q-003-長さを表す語の綴り)、[Q-009](#q-009-文字列以外の定数への語の適用)、[Q-013](#q-013-規則を適用する範囲)、[Q-018](#q-018-容量を引数に渡すときの書き方)

### Q-020 ワイド文字の長さの末尾

**Status**

解決済み

**Question**

終端 NUL を含まない `wchar_t` の長さ (要素数) と、その上限を表す定数の末尾を、`_WCHAR_LEN` と `_MAX_WCHAR_LEN` にしますか。

**Context**

[Q-006](#q-006-ワイド文字の配列の容量の表し方) の回答で、`wchar_t` の配列の容量 (要素数、終端込み) は `_WCHAR_COUNT` に決まりました。終端を含まない `wchar_t` の長さの末尾は決まっていません。該当は次の 2 件です。

Table: 終端を含まない wchar_t の長さの定数

| 定数 | 定義 | 意味 |
| --- | --- | --- |
| `CPLAT_DLLMAIN_TRUNCATE_SUFFIX_LEN` | `(sizeof(CPLAT_DLLMAIN_TRUNCATE_SUFFIX) / sizeof(wchar_t)) - 1U` | ワイド文字列のリテラルの長さ [wchar_t] |
| `ACCOUNT_LSA_MAX_STRING_CHARS` | `32767U` | LSA の文字列の長さの上限 [wchar_t] (終端なし) |

```c
/* 案 A: char の _LEN と _MAX_LEN に、要素の型を表す語を加える */
#define CPLAT_DLLMAIN_TRUNCATE_SUFFIX_WCHAR_LEN ((sizeof(CPLAT_DLLMAIN_TRUNCATE_SUFFIX) / sizeof(wchar_t)) - 1U)
#define ACCOUNT_LSA_STRING_MAX_WCHAR_LEN 32767U

/* 案 B: 長さも要素数として _WCHAR_COUNT で表し、終端の扱いはコメントで示す */
#define CPLAT_DLLMAIN_TRUNCATE_SUFFIX_WCHAR_COUNT ((sizeof(CPLAT_DLLMAIN_TRUNCATE_SUFFIX) / sizeof(wchar_t)) - 1U) /* 終端を含まない */
```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 長さは `_WCHAR_LEN`、長さの上限は `_MAX_WCHAR_LEN` とする。`_WCHAR_COUNT` は終端込みの容量だけに使う。
- ➖ B: 長さも `_WCHAR_COUNT` で表し、終端の扱いはコメントで示す。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:53:26 JST

**Assessment**

案 A を採用します。補足はありません。終端を含まない `wchar_t` の長さは `_WCHAR_LEN`、その上限は `_MAX_WCHAR_LEN` とし、`_WCHAR_COUNT` は終端込みの容量だけに使います。Q-006 と整合しています。決定は LADR-003 に記録します。

**Recommendation**

推奨: A  
優先した基準: 容量と長さの取り違えの起きにくさ、覚える規則の少なさの順に重視しました。  
理由: 案 A では、`char` と同じく「`_LEN` が付けば終端を含まない」という見方が `wchar_t` にもそのまま通じます。案 B では、同じ `_WCHAR_COUNT` が終端込みと終端なしの両方を表し、名前から区別できません。

**Related**

[Q-003](#q-003-長さを表す語の綴り)、[Q-004](#q-004-長さの上限を表す定数の語順)、[Q-006](#q-006-ワイド文字の配列の容量の表し方)

### Q-021 機械検査の実行場所

**Status**

解決済み

**Question**

[Q-016](#q-016-機械検査の追加) で追加する名前の規則の機械検査を、CI でも実行しますか。

**Context**

Q-016 の回答で、機械検査を追加し規範の「検証」に手順を書くことが決まりました。実行する場所は決まっていません。

現状では、CI の Linux のジョブは、ビルドの前に NBSP、UTF-8 の BOM、app の `.gitignore`、Python の import 経路を検査し、違反があればジョブを失敗させます。一方、C の書き方の検査 (`check_c_topdown.py`、`check_c_doxygen_marker.py`、`check_c_blank_lines.py`) は手元でだけ実行し、CI では実行していません。

名前の規則の検査は、ソースの文字列を調べるだけで、ビルドを必要とせず数秒で終わる見込みです。

**Answer**

選択方式: 単一選択

- ➖ A: (推奨) CI の Linux のジョブで、ビルドの前に実行する。違反があればジョブを失敗させる。手元でも同じ手順で実行できるようにする。
- ➖ B: CI で実行するが、違反は注釈 (警告) にとどめ、ジョブは失敗させない。
- ✅ C: CI では実行せず、手元の手順にとどめる (C の書き方の検査と同じ扱い)。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:53:26 JST

**Assessment**

案 C を採用します (推奨は A)。補足はありません。名前の規則の機械検査は CI では実行せず、C の書き方の検査と同じく手元の手順にとどめます。規範の「検証」に手順を書くという Q-016 の決定と整合しています。決定は LADR-007 に記録します。

**Recommendation**

推奨: A  
優先した基準: 規則の破れの起きにくさを最も重視しました。  
理由: 案 A では、規則に反する名前が main に入ることを CI が止めます。手元の手順だけ (案 C) では、実行を忘れると規則が少しずつ崩れます。注釈だけ (案 B) では、警告のまとめを見落とすと同じことになります。検査はビルドを必要とせず短時間で終わるため、CI の時間はほとんど増えません。

**Related**

[Q-013](#q-013-規則を適用する範囲)、[Q-016](#q-016-機械検査の追加)、[Q-017](#q-017-移行の受入条件)

### Q-022 Windows での確認の範囲

**Status**

解決済み

**Question**

[Q-017](#q-017-移行の受入条件) の受入条件 C と D の Windows での確認を、次の案 A の範囲で行いますか。

**Context**

Q-017 の回答で、Linux と Windows の両方で、`sizeof` と `offsetof` が変更の前後で同じこと (C) と、変更した app のビルドと既存のテストが成功し警告が増えないこと (D) を確かめることが決まりました。Windows での確かめ方は決まっていません。

- CI の Windows のジョブは、ワークスペース全体のビルドとテスト (`make quicktest`) を実行します。
- Windows 側のセッション (c-mod-sub-win) では、cplat の全体テストに約 3 時間かかります。
- C の `sizeof` と `offsetof` の比較には、変更の前と後の両方で、対象の構造体と配列の大きさを出力する確認用のプログラムを動かす必要があります。CI はこの比較を行いません。

**Answer**

選択方式: 単一選択

- ➖ A: (推奨) D は CI の Windows のジョブで確かめる。C は、Windows 側のセッションで確認用のプログラムを変更の前と後に動かして比べる。
- ➖ B: A に加えて、Windows 側のセッションで、変更した app の全体テストも実行する。
- ✅ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足: WSL と Windows の 2 つのセッションで、変更した app の全体テストを実行する。(CI では動作しないため)

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:53:26 JST

**Assessment**

「その他」を選び、補足に「WSL と Windows の 2 つのセッションで、変更した app の全体テストを実行する。(CI では動作しないため)」と書かれています。受入条件 D (ビルドと既存のテスト) は、WSL と Windows の両セッションで、変更した app の全体テスト (`make test`) を実行して確かめる、と一意に読めます。CI は root で動き、一部のテストを省略する (`GTEST_SKIP`) ことと符合します。一方、受入条件 C (`sizeof` と `offsetof` の前後比較) の確かめ方は補足にないため、[Q-024](#q-024-構造体の配置の比較の方法) で確認します。Q-024 の回答後に解決済みにします。

**Recommendation**

推奨: A  
優先した基準: 確認の確かさを重視し、そのうえで重複した実行を避けました。  
理由: CI の Windows のジョブは、Windows 側のセッションの全体テストと同じ `make quicktest` を、すべての app について実行します。案 B の全体テストは、CI と同じ確認を約 3 時間かけて繰り返すことになります。C の比較は CI では行えないため、Windows 側のセッションに依頼します。  
重要な制約: 確認用のプログラムは案件の作業用とし、製品とテストのコードには加えません。

**History**

- 2026-12-15 21:57:31 JST: [Q-024](#q-024-構造体の配置の比較の方法) の回答 (A) で受入条件 C の確かめ方が決まったため、解決済みにしました。

**Related**

[Q-011](#q-011-移行での定数の値の扱い)、[Q-017](#q-017-移行の受入条件)

### Q-023 配列の要素数を求めるマクロ

**Status**

解決済み

**Question**

`wchar_t` の配列など、要素が 1 バイトでない配列の要素数を関数に渡すとき、cplat に専用のマクロを設けますか。

**Context**

[Q-018](#q-018-容量を引数に渡すときの書き方) の回答で、配列を直接参照できる場所では `sizeof(配列)` で容量を渡すことが決まりました。`char` の配列では `sizeof` の結果がそのまま要素数です。`wchar_t` の配列の要素数 ([Q-006](#q-006-ワイド文字の配列の容量の表し方) の `_WCHAR_COUNT` に当たる値) を求めるには、`sizeof(a) / sizeof(a[0])` と書く必要があります。

この式をポインターに使うと、配列の要素数ではなく誤った値になります。

- GCC は、`sizeof(p) / sizeof(p[0])` の形でポインターに使った場合を `-Wsizeof-pointer-div` で警告します。この警告は、リポジトリの既定の警告オプション `-Wall` に含まれます。
- MSVC の C コンパイラには、同じ警告はありません。MSVC の `_countof` は、C++ ではポインターをコンパイル エラーにしますが、C では `sizeof(a) / sizeof(a[0])` と同じです。
- 第一者のコードでは、cplat の 19 ファイル、porter の 4 ファイルが `sizeof(a) / sizeof(a[0])` の形を使っています。

```c
/* 案 A: cplat に専用のマクロを設ける (GCC では、ポインターを渡すとコンパイル エラーにする) */
wchar_t name[ACCOUNT_WINDOWS_NAME_WCHAR_COUNT];
MultiByteToWideChar(CP_UTF8, 0, src, -1, name, (int)CPLAT_ARRAY_COUNT(name));

/* 案 B: C 標準の書き方のまま。誤用は GCC の -Wsizeof-pointer-div で検出する */
MultiByteToWideChar(CP_UTF8, 0, src, -1, name, (int)(sizeof(name) / sizeof(name[0])));
```

**Answer**

選択方式: 単一選択

- ✅ A: cplat にマクロ (例: `CPLAT_ARRAY_COUNT`) を設け、要素が 1 バイトでない配列の要素数はこのマクロで求める。
- ➖ B: (推奨) マクロは設けず、`sizeof(a) / sizeof(a[0])` と書く。ポインターへの誤用は GCC の `-Wsizeof-pointer-div` で検出する。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:53:26 JST

**Assessment**

案 A を採用します (推奨は B)。補足はありません。cplat に配列の要素数を求めるマクロを設け、要素が 1 バイトでない配列の要素数はこのマクロで求めます。既存の `sizeof(a) / sizeof(a[0])` の形 (cplat 19 ファイル、porter 4 ファイル) も移行の対象になります。マクロの名前は選択肢では例として示しただけで、Q-019 の決定 (`_count` は有効な要素の個数、`_capacity` は持てる要素の個数) との関係もあるため、[Q-025](#q-025-配列の要素数を求めるマクロの名前) で確認します。決定は LADR-009 に記録します。

**Recommendation**

推奨: B  
優先した基準: 安全性、C 標準と同じ使い勝手、学習コストの少なさの順に重視しました。  
理由: 安全性は両案で同じです。GCC では、案 A はマクロのコンパイル エラーで、案 B は `-Wsizeof-pointer-div` の警告で、ポインターへの誤用を検出します。MSVC の C では、どちらの案でも検出できません。同じ安全性なら、案 B は C 標準の書き方のままで、新しいマクロを覚える必要がありません。

**Related**

[Q-006](#q-006-ワイド文字の配列の容量の表し方)、[Q-018](#q-018-容量を引数に渡すときの書き方)

### Q-024 構造体の配置の比較の方法

**Status**

解決済み

**Question**

受入条件 C (公開の構造体と、改名した定数を要素数に使う配列について、変更の前後で `sizeof` と `offsetof` が同じこと) を、WSL と Windows の両セッションで、確認用のプログラムを変更の前と後に動かして比べることで確かめますか。

**Context**

[Q-022](#q-022-windows-での確認の範囲) の補足で、受入条件 D は「WSL と Windows の 2 つのセッションで、変更した app の全体テストを実行する」に決まりました。受入条件 C の確かめ方は、補足に書かれていません。

`sizeof` と `offsetof` は、既存のテストでは確かめていません。全体テストが成功しても、構造体の配置が変わったことは検出できません。確かめ方には次の 2 つがあります。

```c
/* 案 A: 案件の作業用のプログラム (製品とテストのコードには加えない) が、変更の前と後に値を出力し、差分を比べる */
printf("potr_service_def %zu\n", sizeof(potr_service_def));
printf("potr_service_def.src_addr %zu\n", offsetof(potr_service_def, src_addr));

/* 案 B: 変更前の値を static_assert としてテストのコードに加え、以後も恒久的に検査する */
static_assert(sizeof(potr_service_def) == 1234U, "layout changed");
```

案 B は、以後の意図した配置の変更のたびに、期待値の書き換えが必要になります。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) WSL と Windows の両セッションで、案件の作業用のプログラムを変更の前と後に動かし、出力の差分がないことを確かめる。
- ➖ B: 変更前の値を `static_assert` としてテストのコードに加え、両セッションのビルドで確かめる。以後も残す。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足: この確認は使い捨てと理解。(不要な資産は Repo に残さないこと)

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:56:59 JST

**Assessment**

案 A を採用します。補足は「この確認は使い捨てと理解。(不要な資産は Repo に残さないこと)」です。確認用のプログラムは scratchpad などリポジトリの外に置き、コミットしません。結果だけを全体管理文書の「反映と検証の記録」に残します。推奨案の「製品とテストのコードには加えない」と整合しています。決定は LADR-008 に記録します。

**Recommendation**

推奨: A  
優先した基準: 確認の確かさを重視し、そのうえでこの案件の範囲を超える恒久的な制約を加えないことを重視しました。  
理由: 案 A と案 B は、この案件の変更の前後比較としては同じ確かさです。案 B は、配置を固定する制約を以後のすべての変更に課します。配置を固定すべきかは、[Q-011](#q-011-移行での定数の値の扱い) で別の案件とした値の見直しと同じく、この案件の範囲の外です。

**Related**

[Q-011](#q-011-移行での定数の値の扱い)、[Q-017](#q-017-移行の受入条件)、[Q-022](#q-022-windows-での確認の範囲)

### Q-025 配列の要素数を求めるマクロの名前

**Status**

解決済み

**Question**

[Q-023](#q-023-配列の要素数を求めるマクロ) で設けることにしたマクロの名前を、`CPLAT_COUNTOF` にしますか。

**Context**

Q-023 の選択肢では、名前を `CPLAT_ARRAY_COUNT` と例示しました。一方、[Q-019](#q-019-大きさを表す引数の名前) の決定では、`_count` は「有効な要素の個数」、`_capacity` は「配列が持てる要素の個数」を表します。このマクロが返すのは配列が持てる要素の個数なので、`CPLAT_ARRAY_COUNT` は Q-019 の語の使い方と合いません。

C の次の規格の作業草案 (通称 C2y) には、配列の要素数を返す `_Countof` 演算子と、`<stdcountof.h>` の `countof` マクロが採り入れられています。`_Countof` はポインターを渡すとコンパイル エラーになります。MSVC には同じ意味の `_countof` があります。

```c
/* 案 A: C2y の countof と MSVC の _countof に合わせる */
MultiByteToWideChar(CP_UTF8, 0, src, -1, name, (int)CPLAT_COUNTOF(name));

/* 案 B: Q-019 の語に合わせる */
MultiByteToWideChar(CP_UTF8, 0, src, -1, name, (int)CPLAT_ARRAY_CAPACITY(name));

/* 案 C: Q-023 の例示のまま */
MultiByteToWideChar(CP_UTF8, 0, src, -1, name, (int)CPLAT_ARRAY_COUNT(name));
```

案 A を選ぶ場合、`_Countof` を使えるコンパイラでは、マクロの中で `_Countof` を使う実装にできます。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `CPLAT_COUNTOF(array)` とする。
- ➖ B: `CPLAT_ARRAY_CAPACITY(array)` とする。
- ➖ C: `CPLAT_ARRAY_COUNT(array)` とする。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-15 21:56:59 JST

**Assessment**

案 A を採用します。補足はありません。マクロの名前は `CPLAT_COUNTOF(array)` とします。決定は LADR-009 に記録します。

**Recommendation**

推奨: A  
優先した基準: C 標準と同じ使い勝手、学習コストの少なさの順に重視しました。  
理由: 案 A は、C の次の規格の `countof` と MSVC の `_countof` と同じ名前で、C の利用者がすでに知っている語です。`countof` は演算子やマクロの名前として定着しており、引数や定数の末尾の `_count` (Q-019) とは別の語として読めます。案 B は Q-019 の語と一致しますが、世間に例のない名前です。案 C は Q-019 の `_count` (有効な要素の個数) と意味がずれます。

**Related**

[Q-019](#q-019-大きさを表す引数の名前)、[Q-023](#q-023-配列の要素数を求めるマクロ)

### Q-026 付録 A の新しい名前の一覧

**Status**

解決済み

**Question**

最終仕様の付録 A と付録 B に示した、定数の新しい名前 (改名 144 件、新設 35 件) を、この一覧のとおりに採用してよいですか。

**Context**

- **経緯と背景**: これまでの決定は、名前の末尾の語 (`_SIZE`、`_LEN`、`_MAX_LEN`、`_WCHAR_COUNT` など) と、「容量は入れるものを表す名詞 + `_SIZE`」という形を定めています ([Q-002](#q-002-容量を表す定数の末尾の語)、[Q-006](#q-006-ワイド文字の配列の容量の表し方)、[Q-020](#q-020-ワイド文字の長さの末尾))。個々の定数で、どの名詞を選ぶかは決まっていません。これまでの Q に出てきた新しい名前は、すべて例です。  
  最終仕様の一覧は、次の方針で名前を選んでいます。
    - 末尾の語だけが規則に合わない名前は、末尾だけを替える (`CPLAT_HOST_NAME_MAX` を `CPLAT_HOST_NAME_SIZE`、`STRUCT_META_SCALAR_TEXT_BYTES` を `STRUCT_META_SCALAR_TEXT_SIZE`)
    - `_BUFFER_SIZE` と `_BUF_SIZE` は、入れるものを表す名詞に替える。日時のように種類だけで決まる文字列は `_TEXT_SIZE` とする
    - 桁数 (`_DIGITS`)、`_CHARS`、`_LENGTH` で表した長さは、`_LEN` と `_MAX_LEN` に替える
    - `wchar_t` の要素数は `_WCHAR_COUNT`、`_WCHAR_LEN`、`_MAX_WCHAR_LEN` に替える
- **根拠資料**: [最終仕様](261215-char-array-size-design.md) の付録 A と付録 B
- **各案の具体例・コード比較**: 名詞を選んだ主な例です。

    Table: 名詞を選んだ主な例

    | 旧名 | 新名 | 範囲 |
    | --- | --- | --- |
    | `CPLAT_CTIME_BUFFER_SIZE` | `CPLAT_CTIME_TEXT_SIZE` | 公開 |
    | `CPLAT_LOCAL_TIME_RFC3339_BUFFER_SIZE` | `CPLAT_LOCAL_TIME_RFC3339_TEXT_SIZE` | 公開 |
    | `CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` | `CPLAT_UTC_TIME_RFC3339_TEXT_SIZE` | 公開 |
    | `CPLAT_IPV4_ADDR_STRLEN` | `CPLAT_IPV4_ADDR_TEXT_SIZE` | 公開 |
    | `CPLAT_TRACER_MESSAGE_MAX_BYTES` | `CPLAT_TRACER_MESSAGE_SIZE` | 公開 |
    | `CPLAT_DLLMAIN_SYSLOG_BUF_SIZE` | `CPLAT_DLLMAIN_SYSLOG_MESSAGE_SIZE` | 公開 |
    | `CPLAT_DLLMAIN_DEBUG_BUF_LEN` | `CPLAT_DLLMAIN_DEBUG_MESSAGE_WCHAR_COUNT` | 公開 |
    | `POTR_MAX_ADDR_LEN` | `POTR_ADDR_SIZE` | 公開 |
    | `SYSLOG_BUF_SIZE` | `SYSLOG_MESSAGE_SIZE` | 非公開 |
    | `ERR_MSG_BUFFER_SIZE` | `ERR_MSG_SIZE` | 非公開 |
    | `MAX_BODY` | `MESSAGE_BODY_MAX_LEN` | 非公開 |
    | `CONFIGURED_NAME_LIMIT` | `CONFIGURED_NAME_MAX_LEN` | 非公開 |
    | `TRACE_LEVEL_BUF_SIZE` | `TRACE_LEVEL_NAME_SIZE` | 非公開 |
    | `POTR_AUTH_PEM_LINE_CAP` | `POTR_AUTH_PEM_LINE_HEAD_MAX_LEN` と `POTR_AUTH_PEM_LINE_HEAD_SIZE` | 非公開 |

  語順 ([Q-027](#q-027-上限下限既定を表す語の語順))、通信データ ([Q-029](#q-029-通信データの欄の名前))、文字列以外の定数 ([Q-030](#q-030-文字列以外の定数の-_buf_size-と-_buffer_size)、[Q-031](#q-031-文字列以外の定数の-_bytes))、表示幅 ([Q-032](#q-032-表示幅を表す-_width)) に関わる名前は、それぞれの Q の回答に合わせて一覧を直します。この Q は、それ以外の名詞の選び方を確かめます。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 一覧のとおりに採用する。直したい名前がある場合は、補足に旧名と新名を書く。
- ➖ B: 公開の定数 (25 件) だけ、1 件ずつ Q で確かめる。非公開とテストの定数は一覧のとおりに採用する。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。付録 A の一覧のとおりに改名します。Q-032 の A により、`ARGPARSER_USAGE_SHORT_NAME_WIDTH` は付録 A から外します。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、学習コストの少なさの順に重視しました。  
理由: 終端 NUL の扱いと単位は、末尾の語で決まります。名詞の選び方は、取り違えの起きにくさに影響しません。一覧は、旧名の名詞をできるだけ残しているため、旧名を知る人が新名を推測できます。  
名詞を新しく選んだのは、`_BUFFER_SIZE` と `_BUF_SIZE` を替えた名前と、OS の定数をまねた名前です。上の表で確かめ、違和感のある名前だけを補足で直す形が、確認の手間と結果の質のつり合いがよいと考えます。

**Related**

[Q-002](#q-002-容量を表す定数の末尾の語)、[Q-005](#q-005-os-の定数をまねた公開名の扱い)、[Q-027](#q-027-上限下限既定を表す語の語順)

### Q-027 上限、下限、既定を表す語の語順

**Status**

解決済み

**Question**

容量の上限、容量の下限、長さの下限、既定値を表す定数は、`_MAX_SIZE`、`_MIN_SIZE`、`_MIN_LEN`、`_DEFAULT_MAX_SIZE` のように、上限や下限を表す語を、単位を表す語の直前に置くことにしてよいですか。

**Context**

- **経緯と背景**: [Q-004](#q-004-長さの上限を表す定数の語順) で、長さの上限は `_MAX_LEN` (上限の語が先) と決まっています。容量の上限と下限、長さの下限、既定値の語順は決まっていません。[Q-010](#q-010-条件式フィルターの行幅の扱い) の例は `CPLAT_STRING_CATALOG_FILTER_LINE_SIZE_MAX` と書いていましたが、名前は例でした。  
  該当する定数は 11 件です。

    Table: 上限、下限、既定を表す定数

    | 旧名 | 案 A の新名 | 案 B の新名 |
    | --- | --- | --- |
    | `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MIN` | `CPLAT_STRING_CATALOG_FILTER_LINE_MIN_SIZE` | `CPLAT_STRING_CATALOG_FILTER_LINE_SIZE_MIN` |
    | `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX` | `CPLAT_STRING_CATALOG_FILTER_LINE_MAX_SIZE` | `CPLAT_STRING_CATALOG_FILTER_LINE_SIZE_MAX` |
    | `CPLAT_LINE_BUFFER_MAX_BYTES_DEFAULT` | `CPLAT_LINE_BUFFER_DEFAULT_MAX_SIZE` | `CPLAT_LINE_BUFFER_SIZE_MAX_DEFAULT` |
    | `CPLAT_PROMPT_INPUT_BYTES_DEFAULT` | `CPLAT_PROMPT_INPUT_DEFAULT_MAX_SIZE` | `CPLAT_PROMPT_INPUT_SIZE_MAX_DEFAULT` |
    | `CPLAT_PROMPT_EDIT_CAPACITY_MIN_BYTES` | `CPLAT_PROMPT_EDIT_MIN_SIZE` | `CPLAT_PROMPT_EDIT_SIZE_MIN` |
    | `CPLAT_TRACER_HEX_MAX_DATA_BYTES` | `CPLAT_TRACER_HEX_MAX_DATA_SIZE` | `CPLAT_TRACER_HEX_DATA_SIZE_MAX` |
    | `MODULE_PATH_UTF8_CAP_MAX` | `MODULE_PATH_UTF8_MAX_SIZE` | `MODULE_PATH_UTF8_SIZE_MAX` |
    | `INPUT_MAX_BYTES` (porter-test.c) | `INPUT_MAX_SIZE` | `INPUT_SIZE_MAX` |
    | `LANGUAGE_LENGTH_MIN` | `LANGUAGE_MIN_LEN` | `LANGUAGE_LEN_MIN` |
    | `ARGPARSER_LONG_NAME_MIN_LENGTH` | `ARGPARSER_LONG_NAME_MIN_LEN` | `ARGPARSER_LONG_NAME_LEN_MIN` |
    | `CPLAT_ELEVATED_PIPE_NAME_API_MAX_CHARS` | `CPLAT_ELEVATED_PIPE_NAME_API_MAX_WCHAR_COUNT` | `CPLAT_ELEVATED_PIPE_NAME_API_WCHAR_COUNT_MAX` |

  `LANGUAGE_LENGTH_MAX` は、Q-004 の決定で `LANGUAGE_MAX_LEN` になります。案 B では、対になる下限が `LANGUAGE_LEN_MIN` になり、語順がそろいません。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 上限と下限の語を、単位の語の直前に置く */
    #define LANGUAGE_MIN_LEN 2U
    #define LANGUAGE_MAX_LEN 3U
    if (line_size > CPLAT_STRING_CATALOG_FILTER_LINE_MAX_SIZE)

    /* 案 B: 上限と下限の語を末尾に置く (長さの上限だけ Q-004 の _MAX_LEN) */
    #define LANGUAGE_LEN_MIN 2U
    #define LANGUAGE_MAX_LEN 3U
    if (line_size > CPLAT_STRING_CATALOG_FILTER_LINE_SIZE_MAX)
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 上限と下限の語を、単位の語の直前に置く (`_MAX_SIZE`、`_MIN_SIZE`、`_MIN_LEN`、`_MAX_WCHAR_COUNT`)。既定値は `_DEFAULT_MAX_SIZE` とする。
- ➖ B: 上限と下限の語を末尾に置く (`_SIZE_MAX`、`_SIZE_MIN`、`_LEN_MIN`)。既定値は末尾に `_DEFAULT` を置く。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。上限と下限の語は単位の語の直前に置き (`_MAX_SIZE`、`_MIN_LEN`、`_MAX_WCHAR_COUNT`)、既定値は `_DEFAULT_MAX_SIZE` とします。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、学習コストの少なさの順に重視しました。  
理由: 案 A は、名前の最後の語が常に単位と終端 NUL の扱い (`_SIZE`、`_LEN`、`_WCHAR_COUNT`) を表します。末尾の 1 語を見れば意味が分かる、という規則が、上限と下限の定数でも保たれます。Q-004 の `_MAX_LEN` と同じ語順のため、覚える規則は 1 つです。  
案 B は、C 標準の `SIZE_MAX` や `INT_MAX` と同じ語順です。ただし、`_SIZE_MAX` は標準の `SIZE_MAX` (`size_t` の最大値) と紛らわしく、Q-004 の `_MAX_LEN` と語順が逆になります。

**Related**

[Q-004](#q-004-長さの上限を表す定数の語順)、[Q-010](#q-010-条件式フィルターの行幅の扱い)、[Q-026](#q-026-付録-a-の新しい名前の一覧)

### Q-028 ハッシュ テーブルの key_length の名前

**Status**

解決済み

**Question**

cplat のハッシュ テーブルの引数 `key_length` を `key_size` に改め、公開関数 `cplat_hashtable_*_with_key_length` の 11 個を `*_with_key_size` に改名してよいですか。

**Context**

- **経緯と背景**: [Q-019](#q-019-大きさを表す引数の名前) で、`_length` は使わず、バイト列の大きさは `_size` で表すと決まっています。ハッシュ テーブルのキーはバイト列 (`const void *`) のため、規則どおりなら `key_length` は `key_size` になります。  
  一方、ハッシュ テーブルの構成 (`cplat_hashtable_config`) には、すでにメンバー `key_size` があります。意味は「固定長キーのバイト数。バイナリでは既定かつ最大の有効長」です。引数の `key_length` は「この呼び出しで使うキーの有効長」です。有効長を受け取らない関数は、構成の `key_size` を有効長として扱います。  
  該当は、公開ヘッダーの引数 `key_length` が 11 か所、`key_length_out` が 1 か所、名前に `_with_key_length` を含む公開関数が 11 個 (`cplat_hashtable_add_with_key_length`、`cplat_hashtable_find_value_ref_with_key_length` など) です。非公開のコードとテストを含めると、`key_length` は約 90 か所にあります。関数の名前を変えると、エクスポートするシンボルの名前、mock_cplat、エクスポート テストも変わります。
- **根拠資料**: [hashtable.h](../../../../cplat/prod/include/cplat/hashtable/hashtable.h)
- **各案の具体例・コード比較**:

    ```c
    /* 現状 */
    config.key_size = 32U; /* 既定かつ最大の有効長 */
    ret = cplat_hashtable_add_with_key_length(table, key, key_length, value, value_size, NULL);

    /* 案 A: 引数も関数名も _size にそろえる */
    ret = cplat_hashtable_add_with_key_size(table, key, key_size, value, value_size, NULL);

    /* 案 B: 「有効長」をハッシュ テーブルの用語として残し、規範の例外に挙げる */
    ret = cplat_hashtable_add_with_key_length(table, key, key_length, value, value_size, NULL);

    /* 案 C: 引数は key_size、構成のメンバーを上限と分かる名前に改める */
    config.key_max_size = 32U;
    ret = cplat_hashtable_add_with_key_size(table, key, key_size, value, value_size, NULL);
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 引数を `key_size` と `key_size_out` に、公開関数 11 個を `*_with_key_size` に改める。構成のメンバー `key_size` は変えない。
- ➖ B: `key_length` と `*_with_key_length` を、ハッシュ テーブルの用語として残し、規範の例外に挙げる。
- ➖ C: 引数と関数名は案 A のとおりに改め、構成のメンバー `key_size` も `key_max_size` に改める。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。引数を `key_size` と `key_size_out` に、公開関数 11 個を `*_with_key_size` に改めます。構成のメンバー `key_size` は変えません。決定は LADR-010 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、学習コストの少なさの順に重視しました。  
理由: 構成の `key_size` は、有効長を受け取らない関数では、そのまま有効長として使われます。引数の有効長は、構成の値を呼び出しごとに置き換えるものです。同じ種類の量 (キーのバイト数) を同じ語で表す案 A は、`value_size` とも対になり、「バイト列の大きさは `_size`」という 1 つの規則で読めます。  
案 B は、`_length` を使う例外を公開 API に残します。文字列でないキーに「長さ」の語が残るため、文字列の長さ (終端 NUL を含まない) との区別を、例外として覚える必要があります。  
案 C は、構成の値が上限であることを名前で示せます。ただし、文字列のキーと固定長のキーでは、構成の値は上限ではなくキーの大きさそのものであり、`key_max_size` は正確ではありません。

**Related**

[Q-019](#q-019-大きさを表す引数の名前)

### Q-029 通信データの欄の名前

**Status**

解決済み

**Question**

porter のパケットのヘッダーの欄 `payload_len` と、通信データの大きさを表す定数 (`POTR_PKT_SIZE_PAYLOAD_LEN`、`DTLS_RECORD_HDR_LEN`) を、`_size` と `_SIZE` に改めてよいですか。

**Context**

- **経緯と背景**: [Q-009](#q-009-文字列以外の定数への語の適用) で、`_LEN` は文字列の長さだけに使い、文字列以外の [byte] の大きさは `_SIZE` で表すと決まっています。[Q-019](#q-019-大きさを表す引数の名前) で、引数と構造体のメンバーも、バイト列の大きさは `_size` と決まっています。  
  通信の分野では、仕様書がヘッダーの欄を「length」と呼ぶ例が多くあります (UDP の Length、TLS と DTLS のレコードの length)。Q-009 では、分野の用語 (ウィンドウ サイズなど) を例外として規範に挙げることも決まっています。  
  該当は次のとおりです。
    - `payload_len`: 公開の構造体 (パケットのヘッダー、`porter_type.h:349`) のメンバー。ペイロードのバイト数。porter の製品コードとテストで、`payload_len` は約 20 か所の引数とメンバーに使われています
    - `POTR_PKT_SIZE_PAYLOAD_LEN` (2): `payload_len` の欄の大きさ。対になるオフセットの定数 `POTR_PKT_OFF_PAYLOAD_LEN` もあります
    - `DTLS_RECORD_HDR_LEN` (13): DTLS のレコードのヘッダーの大きさ
- **根拠資料**: [porter_type.h](../../../../porter/prod/include/porter/porter_type.h)
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: バイト列の大きさとして _size にそろえる */
    uint16_t payload_size; /**< ペイロードの大きさ [byte] (NBO)。 */
    #define POTR_PKT_SIZE_PAYLOAD_SIZE 2U
    #define DTLS_RECORD_HDR_SIZE       13U

    /* 案 B: 通信の分野の用語として length を残し、規範の例外に挙げる */
    uint16_t payload_len; /**< ペイロード長 [byte] (NBO)。 */
    #define POTR_PKT_SIZE_PAYLOAD_LEN 2U
    #define DTLS_RECORD_HDR_LEN       13U
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `payload_size`、`POTR_PKT_SIZE_PAYLOAD_SIZE`、`POTR_PKT_OFF_PAYLOAD_SIZE`、`DTLS_RECORD_HDR_SIZE` に改める。
- ➖ B: 通信データの欄と、その大きさを表す定数は、分野の用語の例外として `len` と `_LEN` を残す。
- ➖ C: 外部の規格が定める名前 (`DTLS_RECORD_HDR_LEN`) だけ例外として残し、porter が自分で定めた欄 (`payload_len`) は改める。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。`payload_size`、`POTR_PKT_SIZE_PAYLOAD_SIZE`、`POTR_PKT_OFF_PAYLOAD_SIZE`、`DTLS_RECORD_HDR_SIZE` に改めます。最終仕様の付録に `POTR_PKT_OFF_PAYLOAD_LEN` の行を加えます。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、世間の慣習と同じ使い勝手の順に重視しました。  
理由: ペイロードは文字列ではなく、終端 NUL を持ちません。`_len` を残すと、「`_len` は終端 NUL を含まない文字列の長さ」という規則に、文字列でない使い方が混ざります。porter には、文字列の長さとペイロードの大きさの両方を扱う関数があるため、語を分けたほうが取り違えが起きにくくなります。  
案 B は、通信の仕様書の語と一致し、仕様書と見比べやすい利点があります。porter のパケットの形式は porter が自分で定めたもので、外部の規格の欄の名前ではないため、例外にする必要は小さいと考えます。  
案 C は、外部の規格の語を尊重しますが、DTLS の規格が定めるのは欄の名前 (length) であり、ヘッダー全体の大きさの名前ではありません。

**Related**

[Q-009](#q-009-文字列以外の定数への語の適用)、[Q-019](#q-019-大きさを表す引数の名前)

### Q-030 文字列以外の定数の _BUF_SIZE と _BUFFER_SIZE

**Status**

解決済み

**Question**

バイト列の領域の大きさを表す定数でも、`_BUF_SIZE` と `_BUFFER_SIZE` を使わず、OS のバッファーを指す 3 件だけを例外にしてよいですか。

**Context**

- **経緯と背景**: [Q-002](#q-002-容量を表す定数の末尾の語) で、文字列の容量は「入れるものを表す名詞 + `_SIZE`」とし、`_BUFFER_SIZE` と `_BUF_SIZE` は使わないと決まっています。この決定が、文字列以外 (バイト列) の領域にも及ぶかは決まっていません。  
  バイト列の領域で、末尾が `_BUF_SIZE` または `_BUFFER_SIZE` の定数は 7 件です。

    Table: バイト列の領域の _BUF_SIZE と _BUFFER_SIZE

    | 定数 | 値 | 内容 | 案 A の扱い |
    | --- | --- | --- | --- |
    | `POS_ORCH_STACK_ECHO_BUF_SIZE` | 4096 | 第一者が用意する作業領域 | `POS_ORCH_STACK_ECHO_SIZE` |
    | `POS_CTL_ECHO_BUF_SIZE` | 65536 | 第一者が用意する作業領域 | `POS_CTL_ECHO_SIZE` |
    | `FILTER_SAMPLE_DUMMY_BUFFER_SIZE` | 64 | 第一者が用意する作業領域 | `FILTER_SAMPLE_DUMMY_IMAGE_SIZE` |
    | `SAMPLE_COPY_BUFFER_SIZE` | 64 * 1024 | ファイルの複写の 1 回分の領域 | `SAMPLE_COPY_CHUNK_SIZE` |
    | `POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE` | 4194304 | OS のソケットの受信バッファーの大きさ (`SO_RCVBUF`) | 例外として残す |
    | `CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE` | 65536 | OS のパイプのバッファーの大きさ | 例外として残す |
    | `TCPSERVER_PIPE_BUF_SIZE` | 4096 | OS のパイプのバッファーの大きさ | 例外として残す |

  OS のソケットとパイプのバッファーは、OS の文書が「buffer size」と呼ぶ設定値です。第一者の配列の大きさではありません。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 第一者の領域は入れるものの名詞で表し、OS のバッファーだけ例外 */
    #define SAMPLE_COPY_CHUNK_SIZE               ((size_t)64 * 1024)
    #define POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE 4194304U /* OS のソケットの受信バッファーの大きさ [byte] */

    /* 案 C: 文字列以外には Q-002 の禁止を及ぼさない */
    #define SAMPLE_COPY_BUFFER_SIZE              ((size_t)64 * 1024)
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) バイト列の領域でも `_BUF_SIZE` と `_BUFFER_SIZE` を使わない。OS のバッファーを指す 3 件は、例外として規範に挙げる。
- ➖ B: 例外を設けず、7 件すべてを改める。
- ➖ C: 文字列以外には禁止を及ぼさず、7 件すべてを残す。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。バイト列の領域でも `_BUF_SIZE` と `_BUFFER_SIZE` を使いません。OS のバッファーを指す 3 件は、例外として規範に挙げます。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、世間の慣習と同じ使い勝手、学習コストの少なさの順に重視しました。  
理由: 案 A は、第一者の領域の名前から `BUF` と `BUFFER` がなくなります。`_BUFFER_SIZE` の名前を見たときに、文字列の容量かバイト列の大きさかを考える必要がなくなり、覚える規則は「第一者の領域は、入れるものの名詞 + `_SIZE`」の 1 つです。  
OS のバッファーの 3 件は、OS の用語 (`SO_RCVBUF`、パイプのバッファー サイズ) と同じ語のほうが、OS の文書と対応させやすくなります。  
案 C は、同じ `_BUFFER_SIZE` が、文字列では禁止、バイト列では可となり、定数ごとに中身の型を確かめる必要が残ります。

**Related**

[Q-002](#q-002-容量を表す定数の末尾の語)、[Q-009](#q-009-文字列以外の定数への語の適用)、[Q-031](#q-031-文字列以外の定数の-_bytes)

### Q-031 文字列以外の定数の _BYTES

**Status**

解決済み

**Question**

バイト列の大きさを表す定数の末尾の `_BYTES` も、`_SIZE` に改めますか。

**Context**

- **経緯と背景**: [Q-019](#q-019-大きさを表す引数の名前) で、引数と構造体のメンバーには `_bytes` を使わず、バイト列の大きさは `_size` で表すと決まっています。[Q-009](#q-009-文字列以外の定数への語の適用) で、`_SIZE` は文字列以外でも [byte] の大きさを表すと決まっています。定数の末尾の `_BYTES` を禁止するかは決まっていません。  
  文字列の容量を `_BYTES` で表していた定数 (`STRUCT_META_SCALAR_TEXT_BYTES` など 13 件) は、すでに `_SIZE` へ改める対象です。この Q は、文字列以外の定数を扱います。  
  バイト列の大きさ、またはその上限を表し、末尾が `_BYTES` (`k` で始まる定数は `Bytes`) の定数は 26 件です。
    - cplat の公開: `CPLAT_UTF8_MAX_BYTES` (4)、`CPLAT_UTF8_MAX_CONT_BYTES` (3)、`CPLAT_CRYPTO_RANDOM_MAX_BYTES`、`CPLAT_TRACE_FILE_SINK_DEFAULT_MAX_BYTES`
    - cplat の非公開: `TEMP_FILE_RANDOM_BYTES`、`CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES`、`CPLAT_ELEVATED_PIPE_IN_BUFFER_BYTES`、`CPLAT_ELEVATED_PIPE_OUT_BUFFER_BYTES`、`BENCH_KEY_BYTES`、`BENCH_VALUE_BYTES`、`BENCH_TRACER_SINK_MAX_BYTES`
    - porter: `POTR_SEND_BATCH_MAX_BYTES`、`kPayloadHeaderBytes`、`kDefaultPayloadBytes`、`kP3DefaultBytes`、`kP6DefaultBytes`、`kP7DefaultBytes`
    - struct-meta: `ARENA_CHUNK_BYTES`、`SAMPLE_CAT_BUFFER_BYTES`
    - テスト: `kTornImageBytes`、`kSoftLimitBytes`、`kHardLimitBytes`、`kLoweredSoftLimitBytes`、`kConsumedStackBytes`、`kStackChunkBytes`、`kPageBytes`

  名前の途中に `BYTES` がある定数 (`CPLAT_UTF8_BYTES_1`、`SAMPLE_HEXDUMP_BYTES_PER_LINE`、`TRACE_HEAD_BYTES_MAX` など) は、大きさではなく値や割合を表すため、この Q の対象外です。  
  現行の規範の R4 は、単位を示す名前の接尾辞の例として `_MS` と `_BYTES` を挙げています。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: [byte] の大きさは _SIZE にそろえる */
    #define CPLAT_UTF8_MAX_SIZE                  4U /* UTF-8 の 1 文字の大きさの上限 [byte] */
    #define CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_SIZE 16U

    /* 案 B: 文字列以外の定数は _BYTES も使える */
    #define CPLAT_UTF8_MAX_BYTES                  4U
    #define CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES 16U
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 文字列以外の定数でも `_BYTES` を使わず、`_SIZE` に改める (26 件)。R4 の接尾辞の例から `_BYTES` を外す。
- ➖ B: 文字列以外の定数には `_BYTES` を使える。文字配列の要素数に使われた場合だけ、機械検査で検出する。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。文字列以外の定数でも `_BYTES` を使わず、26 件を `_SIZE` に改めます。R4 の接尾辞の例から `_BYTES` を外します。最終仕様の付録 A に 26 件を加えます。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、学習コストの少なさの順に重視しました。  
理由: 調査では、文字列の容量を `_BYTES` で表した定数が 13 件あり、終端 NUL を含むかどうかが名前から分かりませんでした。`_BYTES` を文字列以外に残すと、同じ末尾の定数が文字列の領域に使われる余地が残ります。案 A は、[byte] の大きさを表す語が、定数でも引数でも `size` の 1 つになります。  
案 B は、名前から単位 ([byte]) が直接読める利点があります。文字列以外では終端 NUL の問題がないため、取り違えの害は案 A より小さく、機械検査でも文字配列への使用は検出できます。ただし、引数は `_size`、定数は `_BYTES` と、語の使い分けを覚える必要があります。

**Related**

[Q-009](#q-009-文字列以外の定数への語の適用)、[Q-019](#q-019-大きさを表す引数の名前)、[Q-030](#q-030-文字列以外の定数の-_buf_size-と-_buffer_size)

### Q-032 表示幅を表す _WIDTH

**Status**

解決済み

**Question**

表示の桁数を表す定数と引数には、`_WIDTH` と `_width` を使えることにしてよいですか。

**Context**

- **経緯と背景**: [Q-010](#q-010-条件式フィルターの行幅の扱い) で、条件式フィルターの行幅 (終端 NUL を含む領域のバイト数) は、`WIDTH` から `SIZE` に改めると決まっています。容量に `_WIDTH` を使わないことは決まっていますが、表示の桁数に `_WIDTH` を使えるかは決まっていません。  
  該当する定数は `ARGPARSER_USAGE_SHORT_NAME_WIDTH` (4) の 1 件です。使い方の表示で、短いオプション名 (`-x, `) が占める表示幅 [文字] を表し、同じ数の空白を書く処理に使われています。調査では、この定数を「長さ」に分類しました。  
  引数と構造体のメンバーには、表示の桁数を表す名前が 8 件あります (`time_width`、`separator_width`、`left_width`、`right_width`、`char_width`、`effective_width` など)。  
  C 標準は、`printf` の書式の桁数を「フィールド幅 (field width)」と呼びます。POSIX の `wcwidth` も、表示の桁数を width と呼びます。表示の桁数は、ASCII 以外の文字では [byte] の長さと一致しません。
- **各案の具体例・コード比較**:

    ```c
    /* 案 A: 表示の桁数は _WIDTH。容量と長さには使わない */
    #define ARGPARSER_USAGE_SHORT_NAME_WIDTH (4U) /* 表示幅 [桁] */
    argparser_usage_write_spaces(writer, ARGPARSER_USAGE_SHORT_NAME_WIDTH);

    /* 案 B: 文字列の長さとして _LEN に改める */
    #define ARGPARSER_USAGE_SHORT_NAME_LEN (4U) /* 長さ [byte] (終端 NUL を含まない) */
    argparser_usage_write_spaces(writer, ARGPARSER_USAGE_SHORT_NAME_LEN);
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 表示の桁数は `_WIDTH` と `_width` で表せる。`ARGPARSER_USAGE_SHORT_NAME_WIDTH` は改名せず、分類を「表示の桁数」に改める。規範に、`_WIDTH` は表示の桁数だけに使うと書く。
- ➖ B: `ARGPARSER_USAGE_SHORT_NAME_WIDTH` を `ARGPARSER_USAGE_SHORT_NAME_LEN` に改める。引数の `_width` は表示の桁数に限り残す。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。`_WIDTH` と `_width` は表示の桁数だけに使います。`ARGPARSER_USAGE_SHORT_NAME_WIDTH` は改名しません。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、C 標準と同じ使い勝手の順に重視しました。  
理由: `_LEN` の単位は [byte] に固定しています ([Q-007](#q-007-長さの単位とコード-ポイントの数))。表示の桁数は [byte] と別の量で、ASCII 以外の文字が入ると値が食い違います。表示の桁数に `_LEN` を使うと、[byte] の長さと取り違える余地ができます。  
`width` は、C 標準の `printf` のフィールド幅と同じ語で、C の利用者にそのまま通じます。  
最終仕様の案は案 B (改名) で書いています。案 A を選ぶ場合は、付録 A からこの 1 件を外します。

**Related**

[Q-007](#q-007-長さの単位とコード-ポイントの数)、[Q-010](#q-010-条件式フィルターの行幅の扱い)

### Q-033 テスト コードの sizeof(a) / sizeof(a[0]) の移行

**Status**

解決済み

**Question**

テスト コードの `sizeof(a) / sizeof(a[0])` も、`CPLAT_COUNTOF` への移行の対象にしますか。

**Context**

- **経緯と背景**: [Q-023](#q-023-配列の要素数を求めるマクロ) で、要素が 1 [byte] でない配列の要素数は `CPLAT_COUNTOF` で求め、既存の `sizeof(a) / sizeof(a[0])` も移行すると決まっています。そのときに示した件数 (cplat 19 ファイル、porter 4 ファイル) は、製品コードだけの数でした。  
  [Q-013](#q-013-規則を適用する範囲) では、テスト コードへの規則の適用を「名前付き定数と、その宣言」としています。要素数を求める式が、この範囲に入るかは決まっていません。  
  集め直した件数は次のとおりです。`sizeof(リテラル) / sizeof(wchar_t)` の形を含みます。

    Table: 要素数を割り算で求める箇所

    | 範囲 | ファイル | 行 |
    | --- | --- | --- |
    | cplat (製品) | 19 | 38 |
    | porter (製品) | 5 | 17 |
    | string-catalog-sample、struct-meta、override-sample (製品) | 7 | 20 |
    | cplat (テスト) | 33 | 174 |
    | porter (テスト) | 5 | 12 |
    | override-sample (テスト) | 1 | 2 |

  テストは 39 ファイル、188 行で、製品 (31 ファイル、75 行) より多くあります。テストは C++ のため、`CPLAT_COUNTOF` にポインターを渡すと、GCC でも MSVC でもコンパイル エラーになります。`framework/testfw` には、この形の式はありません。
- **各案の具体例・コード比較**:

    ```cpp
    /* 案 A: テストも CPLAT_COUNTOF にそろえる */
    for (size_t i = 0; i < CPLAT_COUNTOF(kCases); i++)

    /* 案 B: テストは現状のまま */
    for (size_t i = 0; i < sizeof(kCases) / sizeof(kCases[0]); i++)
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) テスト コードも移行の対象にする。機械検査の `countof-idiom` は、テスト コードも検査する。
- ➖ B: 製品コードだけを移行する。テスト コードは対象外とし、機械検査もテストでは検出しない。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。テスト コードも移行の対象とし、機械検査の `countof-idiom` はテスト コードも検査します。決定は LADR-006 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、学習コストの少なさの順に重視しました。  
理由: 割り算の式は、配列の代わりにポインターを渡しても、コンパイルできてしまいます。テストでこの誤りが起きると、確かめる件数が意図より少なくなり、テストが成功したまま検証が抜けます。`CPLAT_COUNTOF` は、テスト (C++) ではすべての処理系でこの誤りをコンパイル エラーにします。  
製品とテストで書き方が 1 つになるため、どちらで書くかを場所ごとに考える必要がなくなります。  
案 B は、テストの対象を「名前付き定数とその宣言」とした Q-013 の範囲を広げない利点があります。

**Related**

[Q-013](#q-013-規則を適用する範囲)、[Q-023](#q-023-配列の要素数を求めるマクロ)、[Q-025](#q-025-配列の要素数を求めるマクロの名前)

### Q-034 testfw の mock が写す OS の引数の名前

**Status**

解決済み

**Question**

`framework/testfw` の mock が、OS や標準ライブラリの関数の宣言から写した引数の名前 (`len`、`length`) は、例外として残してよいですか。

**Context**

- **経緯と背景**: [Q-019](#q-019-大きさを表す引数の名前) で、引数の `_length` は使わず、バイト列の大きさは `_size`、文字列の長さは `_len` と決まっています。[Q-013](#q-013-規則を適用する範囲) で、`framework/testfw` の第一者のコードも規則の適用範囲に入りました。  
  testfw の mock は、OS や標準ライブラリの関数と同じシグネチャを持ち、引数の名前も OS の文書に合わせています。`framework/testfw` で、規則に合わない可能性のある引数は約 50 か所あり、大半がこの写しです。
    - `mock_sys_mman.cc` (10 か所): `mmap`、`munmap`、`msync` などの `length`
    - `mock_sys_socket.cc`、`mock_winsock.cc` (各 8 か所): `send`、`recv`、`sendto` などの `len`
    - `mock_gethostname.cc`、`mock_GetTempPathW.cc`、`mock_GetFullPathNameW.cc`、`mock_GetTokenInformation.cc` など: `len`、`buffer_length`、`token_information_length`

  Linux の man ページは、`mmap(void *addr, size_t length, ...)`、`send(int sockfd, const void *buf, size_t len, int flags)` と書いています。Windows の API の文書は `nBufferLength`、`TokenInformationLength` と書いています。
- **各案の具体例・コード比較**:

    ```cpp
    /* 案 A: OS の文書と同じ名前を残す */
    void *mock_mmap(const char *file, int line, const char *func, void *addr, size_t length, int prot, int flags, int fd, off_t offset);

    /* 案 B: 規則に合わせて改める */
    void *mock_mmap(const char *file, int line, const char *func, void *addr, size_t size, int prot, int flags, int fd, off_t offset);
    ```

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) OS や標準ライブラリの関数の宣言を写した引数の名前は、例外として残す。規範の例外の表に「OS、標準ライブラリの宣言の写し」を挙げ、機械検査は testfw の mock のディレクトリで `param-suffix` を検出しない。
- ➖ B: testfw の mock の引数も、規則に合わせて改める。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:18:35 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。OS や標準ライブラリの宣言を写した引数の名前は例外として残し、規範の例外の表に挙げます。機械検査は testfw の mock のディレクトリで `param-suffix` を検出しません。決定は LADR-006、LADR-007 に記録します。

**Recommendation**

推奨: A  
優先した基準: 取り違えの起きにくさ、C 標準や世間の慣習と同じ使い勝手の順に重視しました。  
理由: mock を使う人は、OS の関数の文書を見ながら、引数ごとに期待値を書きます。引数の名前が OS の文書と同じであれば、どの引数かを取り違えません。名前を改めると、OS の文書の `length` と mock の `size` を対応させる手間が生じ、引数の取り違えの余地ができます。  
規則が防ぎたいのは、第一者が決める名前で終端 NUL の扱いが分からなくなることです。OS が決めた引数の意味は、OS の文書が定めています。  
案 B は、例外をなくし、機械検査を単純にできます。

**Related**

[Q-013](#q-013-規則を適用する範囲)、[Q-019](#q-019-大きさを表す引数の名前)

### Q-035 elevated_process.c のパイプのバッファーの定数

**Status**

解決済み

**Question**

`CPLAT_ELEVATED_PIPE_IN_BUFFER_BYTES` と `CPLAT_ELEVATED_PIPE_OUT_BUFFER_BYTES` を、どの名前にしますか。

**Context**

- **経緯と背景**: [Q-031](#q-031-文字列以外の定数の-_bytes) で、文字列以外の定数でも `_BYTES` を `_SIZE` に改めると決まりました。この 2 件は、末尾を替えると `_BUFFER_SIZE` になります。[Q-030](#q-030-文字列以外の定数の-_buf_size-と-_buffer_size) で `_BUFFER_SIZE` を許す例外は、OS のバッファーを指す 3 件だけと決まっています。この 2 件は Q-030 の調査の時点では末尾が `_BYTES` だったため、3 件に入っていません。
- **事実**: どちらも `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` (119 行と 122 行) の非公開の定数で、`CreateNamedPipeW()` の `nOutBufferSize` と `nInBufferSize` に渡します。OS のパイプのバッファーの大きさで、第一者の配列の大きさではありません。Q-030 の例外の `CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE` と同じ種類です。
- **A の例**: `CPLAT_ELEVATED_PIPE_IN_BUFFER_SIZE`、`CPLAT_ELEVATED_PIPE_OUT_BUFFER_SIZE` とし、規範の例外を 5 件にします。
- **B の例**: OS の文書の語を避けて `CPLAT_ELEVATED_PIPE_IN_QUEUE_SIZE`、`CPLAT_ELEVATED_PIPE_OUT_QUEUE_SIZE` とし、例外は 3 件のままにします。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `_BUFFER_SIZE` に改め、OS のバッファーの例外に加える (例外は 5 件)。
- ➖ B: 別の名詞 (`_QUEUE_SIZE`) に改め、例外は 3 件のままにする。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:31:58 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。`CPLAT_ELEVATED_PIPE_IN_BUFFER_SIZE` と `CPLAT_ELEVATED_PIPE_OUT_BUFFER_SIZE` に改め、OS のバッファーの例外に加えます (例外は 5 件)。最終仕様の記載と一致します。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: Q-030 の例外の理由との一貫性  
理由: Q-030 で例外にした理由 (OS の文書が「buffer size」と呼ぶ設定値) が、この 2 件にもそのまま当てはまります。同じ種類の `CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE` と呼び方がそろい、`CreateNamedPipeW()` の引数名との対応も読み取れます。B は例外の件数を保てますが、同じ種類の値に別の名詞を使うことになります。

**Related**

[Q-030](#q-030-文字列以外の定数の-_buf_size-と-_buffer_size)、[Q-031](#q-031-文字列以外の定数の-_bytes)

### Q-036 struct-meta-sample の読み取りの領域の定数

**Status**

解決済み

**Question**

struct-meta-sample の `SAMPLE_CAT_BUFFER_BYTES` を、どの名前にしますか。

**Context**

- **経緯と背景**: [Q-031](#q-031-文字列以外の定数の-_bytes) で `_BYTES` を `_SIZE` に改めると決まりました。この定数は、末尾を替えるだけでは `_BUFFER_SIZE` になり、[Q-030](#q-030-文字列以外の定数の-_buf_size-と-_buffer_size) の決定 (第一者の領域では使わない) に反します。
- **事実**: `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` の 73 行の定数 (4096) です。ファイルを 1 回に読む領域 `unsigned char buffer[SAMPLE_CAT_BUFFER_BYTES]` (877 行と 1041 行) の大きさで、16 進数の表示の 1 行のバイト数の倍数であることを `static_assert` で確かめています。同じ app の `SAMPLE_COPY_BUFFER_SIZE` (ファイルの複写の 1 回分) は、Q-030 で `SAMPLE_COPY_CHUNK_SIZE` に決まっています。
- **A の例**: `SAMPLE_CAT_CHUNK_SIZE` (1 回に読む量を表す。複写の定数と同じ名詞)。
- **B の例**: `SAMPLE_CAT_READ_SIZE` (読み取りの大きさを表す)。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `SAMPLE_CAT_CHUNK_SIZE` に改める。
- ➖ B: `SAMPLE_CAT_READ_SIZE` に改める。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 08:31:58 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。`SAMPLE_CAT_CHUNK_SIZE` に改めます。最終仕様の記載と一致します。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 同じ app の中の名前の一貫性  
理由: 同じ app で、ファイルを区切って扱う 1 回分の領域に `_CHUNK_SIZE` を使うと決まっています (`SAMPLE_COPY_CHUNK_SIZE`)。読み取りと複写で同じ名詞にそろいます。

**Related**

[Q-030](#q-030-文字列以外の定数の-_buf_size-と-_buffer_size)、[Q-031](#q-031-文字列以外の定数の-_bytes)

### Q-037 porter の設定項目の番号の UDP 受信バッファーの名前

**Status**

解決済み

**Question**

porter の設定項目の番号 `POTR_CONFIG_GFIELD_UDP_RECEIVE_BUFFER_SIZE` と `POTR_CONFIG_SFIELD_UDP_RECEIVE_BUFFER_SIZE` を、どう扱いますか。

**Context**

- **経緯と背景**: 作業 WBS の 4.2 で作った機械検査 (`check_c_string_size.py`) を変更前のツリーで実行したところ、最終仕様の付録 A にない 2 個が `constant-suffix` (`_BUFFER_SIZE` の末尾) で検出されました。どちらも `app/porter/prod/include_internal/porter/protocol/config_schema.h` の `enum` の列挙子で、設定ファイルの項目 `udp_receive_buffer_size` (グローバル設定とサービス設定) を指す番号です。
- 項目の値は、OS のソケットの受信バッファーの大きさ (`SO_RCVBUF`) です。既定値の定数 `POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE` は、規範の例外の表の「OS が定めるバッファーの大きさ」にすでに載っています。
- 同じ `enum` のほかの列挙子は、設定ファイルの項目名をそのまま大文字にしています (`POTR_CONFIG_GFIELD_WINDOW_SIZE`、`POTR_CONFIG_GFIELD_MAX_MESSAGE_SIZE` など)。
- **A**: 規範の例外の表の「OS が定めるバッファーの大きさ」の行に 2 個を加え、スクリプトの許可の一覧にも加えます。名前は変えません。
- **B**: 2 個を `POTR_CONFIG_GFIELD_UDP_RECEIVE_SIZE` と `POTR_CONFIG_SFIELD_UDP_RECEIVE_SIZE` に改めます。設定ファイルの項目名 `udp_receive_buffer_size` とは一致しなくなります。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) 例外の表と許可の一覧に加え、名前を変えない。
- ➖ B: `_UDP_RECEIVE_SIZE` に改める。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 10:46:08 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。2 個の名前は変えず、規範の例外の表の「OS が定めるバッファーの大きさ」の行と、スクリプトの許可の一覧に加えます。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 既存の例外との一貫性、設定ファイルの項目名との対応  
理由: 指している値は、例外にした `POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE` と同じ OS のバッファーの大きさです。B は、設定ファイルの項目名と列挙子の名前の対応を崩し、既定値の定数とも名前がそろわなくなります。

**Related**

[Q-035](#q-035-elevated_processc-のパイプのバッファーの定数)

### Q-038 struct-meta のテストの書式の名前の定数

**Status**

解決済み

**Question**

struct-meta のテストで、末尾が `Bytes` の定数 `kBytes`、`kHexBytes`、`kScalarBytes` を、どう扱いますか。

**Context**

- **経緯と背景**: 4.2 の機械検査で、付録 A にない 3 個が `constant-suffix` (`k` で始まる定数の末尾 `Bytes`) で検出されました。場所は `app/struct-meta/test/src/bytesTest/bytesTest.cc` の 15、17、21 行です。
- 3 個は大きさの定数ではありません。表示の書式「bytes」(バイト列として表示する) を指定した、フィールドの記述子 (`struct_meta_field` の値) です。

  ```cpp
  const struct_meta_field kBytes = {"bytes", STRUCT_META_FIELD_UNSIGNED_INTEGER, 0, 0, 1, 3, ...};
  const struct_meta_field kHexBytes = {"hex", ...};
  const struct_meta_field kScalarBytes = {"bad", ..., kBytesAttributes, 1};
  ```

- **A**: 名前を `kBytesField`、`kHexBytesField`、`kScalarBytesField` に改めます。記述子であることが名前で分かり、検査も通ります。スクリプトは変えません。
- **B**: スクリプトの `constant-suffix` を、`const` と `constexpr` では整数型の定数だけに限ります。名前は変えません。構造体の値は検査しなくなります。
- **C**: 名前を変えず、3 個に例外の注記 (`文字列の大きさの例外: constant-suffix - ...`) を書きます。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `kBytesField` などに改める。
- ➖ B: スクリプトの検出を整数型の定数に限る。
- ➖ C: 例外の注記を書く。
- ➖ D: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 10:46:08 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。`kBytesField`、`kHexBytesField`、`kScalarBytesField` に改めます。スクリプトは変えません。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: 名前の明確さ、検査の単純さ  
理由: `kBytes` は大きさの定数と読み間違えやすく、記述子であることを名前で示すほうが読み手に親切です。B は型の判定をスクリプトに加えるため複雑になり、`using` や `typedef` の型を見落とすおそれがあります。C は、名前の紛らわしさが残ります。

**Related**

[Q-031](#q-031-文字列以外の定数の-_bytes)

### Q-039 testfw の端末の読み取りの領域の定数

**Status**

解決済み

**Question**

`framework/testfw/libsrc/test_com/consoleUtf8.cc` の `kReadBufferSize` (4096) を、どの名前に改めますか。

**Context**

- **経緯と背景**: 4.2 の機械検査で、付録 A にない定数として `constant-suffix` (`k` で始まる定数の末尾 `BufferSize`) で検出されました。1 回の読み取りで端末から受け取る領域の大きさ [byte] です。
- 規範の R7 は「入れるものを表す名詞 + `_SIZE`」とし、`_BUFFER_SIZE` を使いません。Q-036 では、1 回に読む量に `_CHUNK_SIZE` を使うと決まっています (`SAMPLE_CAT_CHUNK_SIZE`)。
- **A**: `kReadChunkSize` に改めます (Q-036 と同じ名詞)。
- **B**: `kReadSize` に改めます。

**Answer**

選択方式: 単一選択

- ✅ A: (推奨) `kReadChunkSize` に改める。
- ➖ B: `kReadSize` に改める。
- ➖ C: その他
- ➖ X: 意図不明 (詳細な質問内容に再生成すること)

その他の回答 / 補足:

回答者: Tetsuo Honda  
回答日時: 2026-12-16 10:46:08 JST (ファイルの最終保存日時)

**Assessment**

A (推奨) を選択されました。補足はありません。`kReadChunkSize` に改めます。決定は LADR-002 に記録します。

**Recommendation**

推奨: A  
優先した基準: リポジトリの中の名前の一貫性  
理由: 1 回に読む量を表す領域に `_CHUNK_SIZE` を使うと Q-036 で決まっており、testfw でも同じ名詞にそろいます。

**Related**

[Q-036](#q-036-struct-meta-sample-の読み取りの領域の定数)
