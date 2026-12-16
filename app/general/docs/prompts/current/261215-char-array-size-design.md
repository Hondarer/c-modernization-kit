<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-16 10:48:05 JST
最終更新エージェント: claude code (Fable 委譲) / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261215-char-array-size-overview.md`、`261215-char-array-size-discussion.md`、`261215-char-array-size-lightadr.md`
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` がある場合はそこから進行位置を確認し、なければ単体の最終仕様として扱います。
-->

# 261215 char 配列の容量と終端 NUL 最終仕様

## 目的と範囲

### 目的

文字列を入れる領域の大きさを表す名前から、終端 NUL を含むかどうかと単位を読み取れるようにします。  
対象は、定数、配列の宣言、引数、構造体のメンバーです。名前の末尾の語を定め、配列の宣言と長さの検査の書き方をそろえます。

この仕様は、次の 4 つを定めます。

- 規則: 名前の末尾の語、配列の宣言、`+ 1U` の置き場所、長さの検査、コメントの定型、容量の渡し方
- 規範の改定: コーディング規範へ追加する R7 と、関連する節の変更
- 道具: 配列の要素数を求めるマクロ `CPLAT_COUNTOF` と、規則を保つ機械検査
- 移行: 既存の定数、引数、構造体のメンバー、宣言、呼び出しの改名と書き換え

### 適用範囲

規則は、次の第一者の C/C++ のコードに適用します。

Table: 規則の適用範囲

| 範囲 | 対象 |
| --- | --- |
| 製品コード | 各 app の `prod` 配下の `.c`、`.h`、`.cc` |
| テスト コード | 各 app の `test` 配下の、名前付き定数と、その定数を要素数に使う配列の宣言。配列の要素数を求める式 (`CPLAT_COUNTOF`) |
| framework | `framework/testfw` と `framework/docsfw` の第一者のコード |
| 生成器 | 生成器が出力するコードのひな形と、その出力 |

第三者のソース (`app/cjson`、`app/lua`、`app/openssl`、`app/sqlite`、`app/zlib` など) は対象外です。  
テスト コードの入力と期待値の直値は、この仕様の対象外です。

### 用語

Table: この仕様で使う用語

| 用語 | 意味 |
| --- | --- |
| 容量 | 文字列を入れる領域の大きさ。終端 NUL の分を含む |
| 長さ | 文字列の本文の大きさ。終端 NUL を含まない。`strlen` の戻り値と同じ |
| 長さの上限 | 受け付ける文字列の長さの最大値。終端 NUL を含まない |
| 要素数 | 配列が持つ要素の個数。`wchar_t` の配列では `wchar_t` の個数 |
| 文字数 | 利用者が数える文字の個数。UTF-8 の複数バイトの文字と、UTF-16 のサロゲート ペアを 1 文字と数える |

## 規則

### 定数の名前の末尾の語

文字列の大きさを表す定数は、名前の末尾の語で、単位と終端 NUL の扱いを表します。

Table: 定数の名前の末尾の語

| 末尾の語 | 意味 | 単位 | 終端 NUL | 例 |
| --- | --- | --- | --- | --- |
| `_SIZE` | `char` の配列の容量 | [byte] | 含む | `SAMPLE_NAME_SIZE` |
| `_LEN` | 文字列の長さ | [byte] | 含まない | `SAMPLE_PREFIX_LEN` |
| `_MAX_LEN` | 文字列の長さの上限 | [byte] | 含まない | `SAMPLE_NAME_MAX_LEN` |
| `_WCHAR_COUNT` | `wchar_t` の配列の容量 | [`wchar_t` の要素数] | 含む | `SAMPLE_NAME_WCHAR_COUNT` |
| `_WCHAR_LEN` | `wchar_t` の文字列の長さ | [`wchar_t` の要素数] | 含まない | `SAMPLE_SUFFIX_WCHAR_LEN` |
| `_MAX_WCHAR_LEN` | `wchar_t` の文字列の長さの上限 | [`wchar_t` の要素数] | 含まない | `SAMPLE_NAME_MAX_WCHAR_LEN` |
| `_CHAR_COUNT` | 文字数 | [文字] | 含まない | `SAMPLE_PREFIX_CHAR_COUNT` |
| `_MAX_CHAR_COUNT` | 文字数の上限 | [文字] | 含まない | `SAMPLE_PREFIX_MAX_CHAR_COUNT` |

次の点を守ります。

- 容量の名前は「入れるものを表す名詞 + `_SIZE`」とします。`_BUFFER_SIZE` と `_BUF_SIZE` は使いません。入れるものが日時の文字列のように種類だけで決まる場合は、`_TEXT_SIZE` のように内容を表す語を置きます。
- `_SIZE` は [byte] だけを表します。`wchar_t` の配列の容量には使いません。
- `_LEN` と `_MAX_LEN` の単位は [byte] に固定します。`wchar_t` の要素数は `_WCHAR_LEN`、文字数は `_CHAR_COUNT` で表します。
- 長さの綴りは `_LEN` とし、`_LENGTH` と `_STRLEN` は使いません。`_LEN` は、識別子の略語を避ける方針の例外です。
- 容量を `_MAX`、`_BYTES`、`_CHARS`、`_CAP`、`_CAPACITY`、`_WIDTH`、`_BUF` で表しません。
- 長さと長さの上限を `_DIGITS`、`_CHARS`、`_BYTES`、`_LIMIT` で表しません。10 進表記の桁数のように ASCII の文字だけで決まる長さも、`_LEN` と `_MAX_LEN` で表します。
- 上限と下限を表す語は、単位を表す語の直前に置きます。長さの下限は `_MIN_LEN`、容量の上限は `_MAX_SIZE`、容量の下限は `_MIN_SIZE`、要素数の上限は `_MAX_WCHAR_COUNT` とします。既定値は `_DEFAULT_MAX_SIZE` のように、上限の語の前に `DEFAULT` を置きます。
- テスト コードの `k` で始まる定数は、同じ語を語頭大文字でつなぎます (`kLineSize`、`kTempNameWcharLen`、`kInitialWcharCount`)。

> [!NOTE]
> OS の定数の名前は、終端 NUL の扱いがそろっていません。`PATH_MAX` は終端を含み、`NAME_MAX` と `HOST_NAME_MAX` は含みません。  
> 第一者の定数は、OS の定数に似せた名前 (`_MAX`、`STRLEN`) を付けず、この表の語で表します。

### 文字列以外への適用と例外

`_SIZE` と `_LEN` は、文字列以外の定数でも同じ意味で使います。

- `_SIZE` は、[byte] で表す大きさ (バイト列、構造体、通信データの欄) に使います。個数には使わず、`_COUNT` で表します。
- `_LEN` は、文字列の長さだけに使います。バイト列や通信データの欄の大きさは `_SIZE` で表します。通信データの欄の名前も同じです (`payload_size`、`POTR_PKT_SIZE_PAYLOAD_SIZE`、`DTLS_RECORD_HDR_SIZE`)。
- [byte] の大きさを表す定数の末尾に `_BYTES` を使いません。`_SIZE` で表します。名前の途中の `BYTES` (`SAMPLE_HEXDUMP_BYTES_PER_LINE` のような割合) は、この規則の対象外です。
- バイト列の領域でも、`_BUFFER_SIZE` と `_BUF_SIZE` を使いません。入れるものを表す名詞に `_SIZE` を付けます。
- `_WIDTH` と `_width` は、表示の桁数だけに使います。容量と長さには使いません。表示の桁数は、ASCII 以外の文字では [byte] の長さと一致しないため、`_LEN` で表しません。

次の名前は、規則の例外として認めます。

Table: 末尾の語の例外

| 例外 | 理由 | 例 |
| --- | --- | --- |
| 分野の用語としての「ウィンドウ サイズ」 | 通信の分野で、パケットの個数を表す語として定着している | `POTR_DEFAULT_WINDOW_SIZE`、`POTR_MAX_WINDOW_SIZE`、`POTR_MIN_WINDOW_SIZE` |
| OS が定めるバッファーの大きさ | ソケットやパイプのバッファーの大きさは、OS の用語が「バッファー サイズ」である | `POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE`、`POTR_CONFIG_GFIELD_UDP_RECEIVE_BUFFER_SIZE`、`POTR_CONFIG_SFIELD_UDP_RECEIVE_BUFFER_SIZE`、`CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE`、`TCPSERVER_PIPE_BUF_SIZE`、`CPLAT_ELEVATED_PIPE_IN_BUFFER_SIZE`、`CPLAT_ELEVATED_PIPE_OUT_BUFFER_SIZE` |
| OS のヘッダーにない定数を `#ifndef` で補う定義 | OS の定数の名前そのものである | `NAME_MAX` |
| OS、標準ライブラリ、第三者のライブラリが定める名前 | 第一者が名前を決められない | `PATH_MAX`、`MAX_PATH`、`INET_ADDRSTRLEN` |
| OS、標準ライブラリの宣言の写し | `framework/testfw` の mock は、OS や標準ライブラリの関数と同じシグネチャを持つ。引数の名前を OS の文書と同じにすると、期待値を書くときに引数を取り違えない | `mock_mmap` の `length`、`mock_send` の `len` |

例外を追加する場合は、コーディング規範の R7 の例外の表に、名前と理由を追記します。

### 配列の宣言

- 文字列を入れる `char` の配列の要素数は、`_SIZE` の定数 1 個で書きます。
- 文字列を入れる `wchar_t` (`WCHAR`) の配列の要素数は、`_WCHAR_COUNT` の定数 1 個で書きます。
- 要素数に式 (`X + 1U`、`X * 2U`、`X + Y`) を書きません。式が要る場合は、その式を値とする `_SIZE` または `_WCHAR_COUNT` の定数を定義します。
- 文字列を入れる `char` の配列は、例外なく終端 NUL の分を含めて宣言します。長さを別の変数で持ち、終端を置かずに使う領域を作りません。
- 文字列リテラルで初期化する配列 (`char text[] = "abc";`) と、`sizeof` で別の配列や型の大きさに合わせる宣言は、そのまま書けます。
- 直値の要素数は、R5 (意味を持つ直値を書かない) に従います。この規則は R5 の適用範囲を変えません。

```c
/* 望ましい */
#define SAMPLE_NAME_SIZE 64U /* 名前の容量 [byte] (終端 NUL を含む) */

char name[SAMPLE_NAME_SIZE];

/* 望ましくない: 宣言に + 1U がある。末尾の語から終端の扱いが分からない */
char name[SAMPLE_NAME_MAX + 1U];
```

### 終端の 1 を足す式と引く式の置き場所

終端 NUL の 1 [byte] を足す、または引く式は、容量と長さの上限を結ぶ定数の定義の中だけに書きます。  
配列の宣言、長さの検査、引数には書きません。

```c
/* 容量を基準にする場合 */
#define SAMPLE_NAME_SIZE    64U                       /* 名前の容量 [byte] (終端 NUL を含む) */
#define SAMPLE_NAME_MAX_LEN (SAMPLE_NAME_SIZE - 1U)   /* 名前の長さの上限 [byte] (終端 NUL を含まない) */

/* 長さの上限を基準にする場合 (外部の仕様が長さを定めるとき) */
#define SAMPLE_LABEL_MAX_LEN 63U                         /* ラベルの長さの上限 [byte] (終端 NUL を含まない) */
#define SAMPLE_LABEL_SIZE    (SAMPLE_LABEL_MAX_LEN + 1U) /* ラベルの容量 [byte] (終端 NUL を含む) */
```

`wchar_t` の定数も同じ形で結びます (`X_WCHAR_COUNT` と `X_MAX_WCHAR_LEN`)。  
複数の部分の長さを足して容量を求める定義では、最後に終端の `+ 1U` を 1 回だけ足します。終端 NUL の 1 [byte] を表すだけの名前付き定数は作りません。

### 長さの検査

長さが領域に収まるかの検査は、次の 2 通りのどちらかで書きます。

```c
/* 容量と比べる: 長さが容量以上なら収まらない */
if (len >= SAMPLE_NAME_SIZE)
{
    return CPLAT_ERR_BUFFER_TOO_SMALL;
}

/* 長さの上限と比べる: 長さが上限を超えたら収まらない */
if (len > SAMPLE_NAME_MAX_LEN)
{
    return CPLAT_ERR_INVALID_ARGUMENT;
}
```

- `len > X_SIZE - 1U` や `len + 1U > X_SIZE` のように、使用箇所で終端の分を調整しません。
- 配列を直接参照できる場所では、定数の代わりに `sizeof(配列)` と比べられます (`len >= sizeof(name)`)。
- `wchar_t` の文字列は、`wcslen` の戻り値を `_WCHAR_COUNT` (`>=`) または `_MAX_WCHAR_LEN` (`>`) と比べます。

### コメントの定型

定数の定義のコメント (公開ヘッダーでは Doxygen) には、役割に続けて、次の定型で単位と終端 NUL の扱いを書きます。

Table: 定数のコメントの定型

| 末尾の語 | 定型 |
| --- | --- |
| `_SIZE` | `容量 [byte] (終端 NUL を含む)` |
| `_LEN` | `長さ [byte] (終端 NUL を含まない)` |
| `_MAX_LEN` | `長さの上限 [byte] (終端 NUL を含まない)` |
| `_WCHAR_COUNT` | `要素数 [wchar_t] (終端 NUL を含む)` |
| `_WCHAR_LEN` | `長さ [wchar_t] (終端 NUL を含まない)` |
| `_MAX_WCHAR_LEN` | `長さの上限 [wchar_t] (終端 NUL を含まない)` |
| `_CHAR_COUNT` | `文字数 [文字] (終端 NUL を含まない)` |
| `_MAX_CHAR_COUNT` | `文字数の上限 [文字] (終端 NUL を含まない)` |

文字列以外の `_SIZE` (バイト列の大きさ) のコメントは、`大きさ [byte]` と書きます。

```c
/** @brief ホスト名の容量 [byte] (終端 NUL を含む) です。 */
#define CPLAT_HOST_NAME_SIZE 256U
```

### OS の定数に 1 を足す宣言

OS の定数に終端の分を足して領域を宣言する場合も、宣言に `+ 1U` を書きません。  
名前付きの容量の定数を定義し、定義の中で OS の定数に 1 を足します。OS の仕様が「定数 + 1 の領域を渡す」と定める場合は、`see:` で根拠を示します。

```c
/** コンピューター名の要素数 [wchar_t] (終端 NUL を含む)。 */
#define ACCOUNT_LSA_COMPUTER_NAME_WCHAR_COUNT (MAX_COMPUTERNAME_LENGTH + 1U)

WCHAR computer[ACCOUNT_LSA_COMPUTER_NAME_WCHAR_COUNT] = {0};
```

### 容量を引数に渡す書き方

書き込み先の容量を引数に渡す場合は、次のとおりに書きます。

- 配列を直接参照できる場所 (同じ関数の中の配列、構造体のメンバーの配列) では、`sizeof(配列)` を渡します。定数の名前を重ねて書きません。
- ポインターしかない場所 (引数で受け取った領域、動的に確保した領域) では、容量の引数、容量を持つ変数、または `_SIZE` の定数を渡します。
- 要素が 1 [byte] でない配列 (`wchar_t` の配列、構造体の配列、ポインターの配列) の要素数は、`CPLAT_COUNTOF(配列)` で求めます。`sizeof(a) / sizeof(a[0])` を直接書きません。
- 2 次元の配列の行 (`char rows[N][M]` の `rows[i]`) は配列のため、`sizeof(rows[i])` を渡せます。

```c
char name[SAMPLE_NAME_SIZE];
wchar_t wide_name[SAMPLE_NAME_WCHAR_COUNT];

/* 望ましい */
(void)cplat_strcpy(name, sizeof(name), source);
(void)cplat_strcpy(service.dst_addr[0], sizeof(service.dst_addr[0]), "127.0.0.1");
count = GetUserDefaultLocaleName(wide_name, (int)CPLAT_COUNTOF(wide_name));

/* 望ましくない: 配列が見えているのに、定数の名前を重ねて書く */
(void)cplat_strcpy(name, SAMPLE_NAME_SIZE, source);
```

### 引数と構造体のメンバーの名前

大きさを表す引数と構造体のメンバーは、次の末尾の語で表します。

Table: 引数と構造体のメンバーの名前の末尾の語

| 名前 | 意味 | 単位 |
| --- | --- | --- |
| `{name}_size` | 書き込み先の容量、またはバイト列の大きさ。文字列の容量では終端 NUL を含む | [byte] |
| `{name}_len` | 文字列の長さ。終端 NUL を含まない | [byte] |
| `{name}_max_len` (または `max_{name}_len`) | 文字列の長さの上限。終端 NUL を含まない | [byte] |
| `{name}_capacity` | 要素が 1 [byte] でない配列が持てる要素の個数 | [要素数] |
| `{name}_count` | 有効な要素の個数 | [要素数] |

- `_length` と `_bytes` は使いません。バイト列の大きさは `_size` で表します。
- `_capacity` は [byte] の大きさに使いません。[byte] の容量は `_size` で表します。
- `_width` は、表示の桁数だけに使います。容量には使いません。
- 名前を 1 語で書く場合 (`size`、`len`、`capacity`、`count`) も、同じ意味で使います。
- 出力引数の末尾の `_out` は、これらの語の後ろに付けます (`{name}_size_out`、`{name}_len_out`、`{name}_count_out`)。
- `wchar_t` の領域の要素数は `{name}_capacity`、`wchar_t` の文字列の長さは `{name}_wchar_len` で表します。

> [!NOTE]
> `{name}_wchar_len` は、定数の `_WCHAR_LEN` と、「`_len` の単位は [byte] に固定する」ことから導いた名前です。

### 配列の要素数を求めるマクロ

配列の要素数は、cplat の `CPLAT_COUNTOF(array)` で求めます。仕様は「[CPLAT_COUNTOF の仕様](#cplat_countof-の仕様)」に示します。  
cplat に依存しない framework のコード (`framework/testfw`、`framework/docsfw`) は、この規則の対象外です。

## 規範の改定

### コーディング規範 (app/general/docs/coding-guideline.md)

#### R7 の追加

「名前付きの整数定数」の節の R6 の後ろ、「適用範囲」の前に、次の R7 を追加します。本文は、この仕様の「[規則](#規則)」の内容を規範の文体で書きます。

````markdown
##### R7 文字列の大きさを名前で表す

文字列を入れる領域の大きさを表す定数、引数、構造体のメンバーは、名前の末尾の語で、単位と終端 NUL の扱いを表します。

Table: 定数の名前の末尾の語

| 末尾の語 | 意味 | 単位 | 終端 NUL |
| --- | --- | --- | --- |
| `_SIZE` | `char` の配列の容量 | [byte] | 含む |
| `_LEN` | 文字列の長さ | [byte] | 含まない |
| `_MAX_LEN` | 文字列の長さの上限 | [byte] | 含まない |
| `_WCHAR_COUNT` | `wchar_t` の配列の容量 | [`wchar_t` の要素数] | 含む |
| `_WCHAR_LEN` | `wchar_t` の文字列の長さ | [`wchar_t` の要素数] | 含まない |
| `_MAX_WCHAR_LEN` | `wchar_t` の文字列の長さの上限 | [`wchar_t` の要素数] | 含まない |
| `_CHAR_COUNT` | 文字数 | [文字] | 含まない |
| `_MAX_CHAR_COUNT` | 文字数の上限 | [文字] | 含まない |

- 容量の名前は「入れるものを表す名詞 + `_SIZE`」とします。`_BUFFER_SIZE` と `_BUF_SIZE` は使いません。
- 長さの綴りは `_LEN` とします。`_LEN` は、識別子の略語を避ける方針の例外です。`_LENGTH` と `_STRLEN` は使いません。
- 上限と下限を表す語は、単位を表す語の直前に置きます (`_MAX_LEN`、`_MIN_LEN`、`_MAX_SIZE`、`_MIN_SIZE`)。
- `_SIZE` は、文字列以外でも [byte] の大きさだけに使います。個数は `_COUNT` で表します。`_LEN` は、文字列の長さだけに使います。
- [byte] の大きさを表す定数の末尾に `_BYTES` を使いません。バイト列の領域でも `_BUFFER_SIZE` と `_BUF_SIZE` を使いません。
- `_WIDTH` と `_width` は、表示の桁数だけに使います。
- 文字列を入れる `char` の配列の要素数は `_SIZE` の定数 1 個、`wchar_t` の配列の要素数は `_WCHAR_COUNT` の定数 1 個で書きます。要素数に式を書きません。
- 文字列を入れる `char` の配列は、例外なく終端 NUL の分を含めて宣言します。
- 終端 NUL の 1 [byte] を足す、または引く式は、容量と長さの上限を結ぶ定数の定義の中だけに書きます。OS の定数に 1 を足す場合も、名前付きの容量の定数を定義します。
- 長さの検査は、`len >= X_SIZE` または `len > X_MAX_LEN` で書きます。使用箇所で終端の分を調整しません。
- 定義のコメントには、`容量 [byte] (終端 NUL を含む)`、`長さ [byte] (終端 NUL を含まない)` などの定型で、単位と終端 NUL の扱いを書きます。
- 配列を直接参照できる場所では、容量を `sizeof(配列)` で渡します。要素が 1 [byte] でない配列の要素数は、`CPLAT_COUNTOF(配列)` で求めます。
- 引数と構造体のメンバーの名前は、「出力引数」の節の末尾の語の表に従います。

(コード例、コメントの定型の表、例外の表を続ける)

###### 適用範囲

R7 は、各 app の製品コードに加えて、テスト コードの名前付き定数とその定数を要素数に使う配列の宣言、テスト コードの配列の要素数を求める式、`framework/testfw` と `framework/docsfw` の第一者のコード、生成器が出力するコードのひな形とその出力に適用します。

###### 検証

`app/general/bin/check_c_string_size.py` で、違反を検出します。

```bash
python3 app/general/bin/check_c_string_size.py
```
````

R7 に載せるコード例、コメントの定型の表、例外の表は、この仕様の「[規則](#規則)」の内容をそのまま使います。例外の表には、分野の用語 (ウィンドウ サイズ)、OS が定めるバッファーの大きさ、`#ifndef` で補う OS の定数、OS や第三者が定める名前、OS と標準ライブラリの宣言の写しの 5 つを載せます。検証の節には、「[機械検査の仕様](#機械検査の仕様)」の検出種別の表と、例外の注記の書き方を載せます。

#### 既存の節の変更

Table: コーディング規範の既存の節の変更

| 節 | 変更 |
| --- | --- |
| R3 同じ値を 2 か所に書かない | 「`sizeof(リテラル) - 1`」の定数の名前は R7 の `_LEN` に従う、と 1 文を加える |
| R4 役割と単位を書く | 単位を示す名前の接尾辞の例から `_BYTES` を外し、`_MS` だけにする。[byte] の大きさは R7 の `_SIZE` で表す、と 1 文を加える |
| R5 意味を持つ直値を書かない | 例外 1 の「終端の 1 [byte]」を、「R7 が定める、容量と長さの上限を結ぶ定数の定義の中の、終端の 1 [byte]」に改める |
| R6 出力領域の大きさを公開する | 「定数の単位は [byte] とし、終端 NUL を含めます」の後ろに、「定数の名前は R7 の `_SIZE` に従います」を加える。「通信形式の長さ」は「通信形式の欄の大きさ」に改める |
| 「名前付きの整数定数」の「適用範囲」 | 「R1 から R6 の対象は」で始まる文に改め、R7 の適用範囲は R7 の中に書くことを示す |
| 「マクロ」の「命名」 | 例の `#define SAMPLE_PATH_MAX 260` を、`#define SAMPLE_PATH_SIZE 260U /* パスの容量 [byte] (終端 NUL を含む) */` に改める |
| 「マクロ」の「命名」 | 「文字列の長さを表す `_LEN` と `len` は、識別子の略語を避ける方針の例外とする (R7)」の 1 文を加える |
| 「命名規則」の「出力引数」 | 「容量を表す [in] 引数は `{name}_size`」の記載を、この仕様の「[引数と構造体のメンバーの名前](#引数と構造体のメンバーの名前)」の表に置き換える。`_length` と `_bytes` を使わないこと、[byte] の容量に `_capacity` を使わないことを加える |
| 「出力引数」の「検証」 | 機械検査の `param-suffix` の種別で検出できることを加える |

### cplat の規範と文書

Table: cplat の文書の変更

| 文書 | 変更 |
| --- | --- |
| `app/cplat/docs/coding-guideline.md` の「パスを受け取る領域の規則」 | `PLATFORM_PATH_MAX` 系の 4 個の名前を新しい名前に改める。`PLATFORM_PATH_SIZE` は [byte] の容量、`PLATFORM_PATH_WCHAR_COUNT` と `PLATFORM_LONG_PATH_WCHAR_COUNT` は `wchar_t` の要素数であることを書く |
| `app/cplat/docs/coding-guideline.md` のコード例 | 例の定数と配列の宣言を R7 に合わせる。別案件 (空白区切り行解析) が加えた例の `SAMPLE_DEFINE_MAX` は個数のため、`SAMPLE_DEFINE_MAX_COUNT` に改め、`char defines[...][32]` の 32 に `SAMPLE_DEFINE_SIZE` の名前を付ける |
| `app/cplat/docs/coding-guideline.md` | 配列の要素数は `CPLAT_COUNTOF` で求めることと、置き場所 (`cplat/base/compiler.h`) を加える |
| `app/cplat/docs/api-cheatsheet.md` | 改名する公開定数 (13 行) と、改名する引数を持つ関数のシグネチャを新しい名前に改める。「配列の要素数を求める」の行を加え、`CPLAT_COUNTOF` を載せる |
| `app/cplat/docs/service-systemd-manual-verification.md` | 改名する定数の名前 (3 行) を新しい名前に改める |
| `app/cplat/prod/include/cplat/base/compiler.md` | 「代表マクロ」に `CPLAT_COUNTOF` の節を加える |
| 各 app の機能仕様と README | 改名する公開定数、引数、関数の名前が出てくる箇所を新しい名前に改める。対象は `grep` で旧名を探して決める |

`docs/doxybook2/` 配下の生成物は、`make doxy` が更新するため、手では直しません。

## CPLAT_COUNTOF の仕様

### 置き場所

`app/cplat/prod/include/cplat/base/compiler.h` に定義します。  
このヘッダーは、コンパイラごとの差異を吸収するマクロ (`FORCE_INLINE`、`THREAD_LOCAL` など) を集めています。`CPLAT_COUNTOF` は、ポインターを渡した場合の検出にコンパイラごとの機能を使うため、同じヘッダーに置きます。

### 仕様

```c
#define CPLAT_COUNTOF(array) /* 処理系ごとの実装 */
```

- 引数は配列です。結果は配列の要素数で、型は `size_t` です。
- 結果は整数定数式です。配列の要素数、`static_assert`、ほかの定数の定義に使えます。
- 引数は評価しません (`sizeof` の被演算子になるだけです)。
- 2 次元の配列を渡した場合は、最も外側の要素数 (行の数) を返します。
- 可変長配列は対象外です。
- ポインターを渡した場合の動作は、次の表のとおりです。

Table: CPLAT_COUNTOF の実装とポインターを渡した場合の動作

| 処理系 | 実装 | ポインターを渡した場合 |
| --- | --- | --- |
| C2y の `_Countof` が使える C (`__STDC_VERSION__` が 202311L より大きい) | `_Countof(array)` | コンパイル エラー |
| GCC と Clang の C | `sizeof(array) / sizeof((array)[0])` に、配列でない場合に幅が負のビット フィールドになる構造体の `sizeof` の 0 倍を足す | コンパイル エラー |
| C++ (GCC、Clang、MSVC) | 配列の参照を受け取る関数テンプレートの戻り値の型の `sizeof` | コンパイル エラー |
| MSVC の C | `sizeof(array) / sizeof((array)[0])` | 検出しない |
| その他 | `sizeof(array) / sizeof((array)[0])` | 検出しない |

実装の形は、次のとおりです。

```c
#if defined(__cplusplus)
    template <typename T, size_t N> char (&cplat_countof_helper(T (&array)[N]))[N];
    #define CPLAT_COUNTOF(array) (sizeof(cplat_countof_helper(array)))
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ > 202311L)
    #define CPLAT_COUNTOF(array) (_Countof(array))
#elif defined(COMPILER_GCC) || defined(__clang__)
    /* 配列でない場合は、幅が負のビット フィールドになり、コンパイル エラーになる。 */
    #define CPLAT_COUNTOF_REQUIRE_ARRAY(array)                                                           \
        (sizeof(struct {                                                                                 \
             int cplat_countof_requires_array                                                            \
                 : (__builtin_types_compatible_p(__typeof__(array), __typeof__(&(array)[0])) ? -1 : 1);  \
         }) * (size_t)0)
    #define CPLAT_COUNTOF(array) ((sizeof(array) / sizeof((array)[0])) + CPLAT_COUNTOF_REQUIRE_ARRAY(array))
#else
    #define CPLAT_COUNTOF(array) (sizeof(array) / sizeof((array)[0]))
#endif
```

- C++ の関数テンプレートは宣言だけで、定義を持ちません。`extern "C"` のブロックの外に置きます。
- `COMPILER_GCC` は、`compiler.h` が GCC で定義する識別マクロです。Clang では定義されないため、条件に `defined(__clang__)` を加えています。
- `CPLAT_COUNTOF_REQUIRE_ARRAY` と `cplat_countof_helper` は実装の補助で、利用側は使いません。
- 非自明なコンパイラの機能を使うため、`see:` で次の根拠を示します。
    - `__builtin_types_compatible_p`: <https://gcc.gnu.org/onlinedocs/gcc/Other-Builtins.html>
    - `_Countof`: <https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3550.pdf> (C2y の作業文書の該当する版を、実装時に確かめて記載する)
    - MSVC の `_countof`: <https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/countof-macro>

> [!NOTE]
> MSVC の C では、ポインターを渡してもコンパイル エラーになりません。MSVC の `_countof` も、C では同じ割り算です。  
> Linux と Windows の両方でビルドするコードは、GCC のビルドで誤りを検出できます。Windows だけでビルドする C のコードは検出できないため、レビューで確かめます。  
> GCC は、`-Wall` に含まれる `-Wsizeof-pointer-div` で、ポインターを `sizeof(p) / sizeof(p[0])` に渡した場合に警告します。`CPLAT_COUNTOF` は、これをエラーにして見落としを防ぎます。

### Doxygen

`compiler.h` のほかのマクロと同じく、`#ifdef DOXYGEN` の側に説明用の定義を置き、次の内容を書きます。

- 配列の要素数を返すこと。型は `size_t` で、整数定数式であること
- 引数は配列であること。ポインターを渡した場合の処理系ごとの動作 (上の表)
- 要素が 1 [byte] の `char` の配列の容量には `sizeof(配列)` を使うこと
- 使用例 (`wchar_t` の配列を OS の API に渡す例と、表の要素数を `for` の上限に使う例)

ファイル先頭の Doxygen の説明にも、節 (`@section`) を 1 つ加えます。

### テスト

`app/cplat/test/src/libcplatTest/base/` に `compilerTest` を追加し、次を確かめます。

- `int`、`wchar_t`、構造体、ポインターの配列で、要素数が宣言と一致すること
- 2 次元の配列で、行の数を返すこと。行を渡した場合は、列の数を返すこと
- 結果を `static_assert` と配列の要素数に使えること
- 結果の型が `size_t` であること

テストは C++ のため、C++ の経路を確かめます。C の経路は、製品コードの `.c` で `CPLAT_COUNTOF` を `static_assert` と定数の定義に使う箇所 (移行する `ENVIRONMENT_NAME_COUNT` など) がコンパイルできることで確かめます。  
ポインターを渡した場合にコンパイル エラーになることは、使い捨ての確認用のソースで、GCC の C、GCC の C++、MSVC の C++ について 1 回確かめます。確認用のソースはリポジトリに残さず、結果を全体管理文書の「反映と検証の記録」に書きます。

### mock の要否

`mock_cplat` への追加は不要です。  
`mock_cplat` は、libcplat がエクスポートする関数を、リンク時に差し替えて実体へ委譲する仕組みです。`CPLAT_COUNTOF` はコンパイル時に展開されるマクロで、エクスポートするシンボルを持たないため、差し替える対象がありません。エクスポート テストの対象にもなりません。

### 移行の対象

`sizeof(a) / sizeof(a[0])` と、文字列リテラルの `wchar_t` の要素数を求める `sizeof(リテラル) / sizeof(wchar_t)` を、すべて `CPLAT_COUNTOF` に置き換えます。  
対象は、製品コードとテスト コードを合わせて 70 ファイル、263 行です (製品 31 ファイル 75 行、テスト 39 ファイル 188 行)。一覧は「[付録 D: 要素数を割り算で求める箇所](#付録-d-要素数を割り算で求める箇所)」に示します。

- 要素が 1 [byte] の配列 (`char`、`unsigned char`、`uint8_t`) に対する割り算は、`sizeof(配列)` に置き換えます。
- `(sizeof(リテラル) / sizeof(wchar_t)) - 1U` は、`_WCHAR_LEN` の定数の定義の中に置き、定義を `(CPLAT_COUNTOF(リテラル) - 1U)` とします。
- 切り上げの割り算 (`(size + sizeof(uint64_t) - 1U) / sizeof(uint64_t)`) と、上限の検査 (`SIZE_MAX / sizeof(型)`) は、要素数を求める式ではないため、対象外です (7 行)。

## 機械検査の仕様

### 置き場所と名前

Table: 機械検査のファイル

| ファイル | 内容 |
| --- | --- |
| `app/general/bin/check_c_string_size.py` | 検査のスクリプト |
| `app/general/bin_test/test_check_c_string_size.py` | スクリプトのテスト |

名前は、既存の `check_c_blank_lines.py`、`check_c_topdown.py`、`check_c_doxygen_marker.py` にそろえます。

### 使い方

```bash
# ワークスペース ルートで実行する。引数を省略すると、適用範囲の全体を検査する
python3 app/general/bin/check_c_string_size.py

# ファイルまたはディレクトリを指定する
python3 app/general/bin/check_c_string_size.py app/cplat/prod/libsrc/cplat/crt
```

- 引数を省略した場合の対象は、`app/*/prod`、`app/*/test`、`framework/testfw`、`framework/docsfw` の `.c`、`.h`、`.cc` です。
- Git が追跡していないファイルのうち ignore の対象、シンボリック リンク、第三者の app (`app/cjson`、`app/lua`、`app/openssl`、`app/sqlite`、`app/zlib`) は対象外です。`TEST_SRCS` と `ADD_SRCS` でテスト ディレクトリへ引き込んだソースは、シンボリック リンクまたは ignore の対象のため、検査しません。
- 検出した箇所を `パス:行: 種別: 説明` の形で 1 行ずつ出力します。
- 終了コードは、検出が 0 件なら 0、1 件以上なら 1、引数の誤りは 2 です。
- 自動修正 (`--fix`) は設けません。名前の変更は、意味を確かめて人が行うためです。
- ソースの読み込みは UTF-8 を明示します ([Python の文字コード指定規範](../../python-text-encoding-guideline.md) に従います)。
- CI では実行しません。手元で実行する手順として、コーディング規範の R7 の「検証」に書きます。

### 検出種別

検査は、コメントと文字列リテラルを取り除いたソースに、正規表現を適用します。

Table: check_c_string_size.py の検出種別

| 種別 | 検出内容 | 例 |
| --- | --- | --- |
| `array-size-name` | `char` の配列の要素数が、末尾が `_SIZE` (`k` で始まる定数は `Size`) でない識別子 1 個である | `char path[SAMPLE_PATH_MAX];` |
| `wchar-count-name` | `wchar_t` または `WCHAR` の配列の要素数が、末尾が `_WCHAR_COUNT` (`k` で始まる定数は `WcharCount`) でない識別子 1 個である | `wchar_t name[SAMPLE_NAME_SIZE];` |
| `array-size-expression` | `char`、`wchar_t`、`WCHAR` の配列の要素数が、識別子 1 個、整数の直値、`sizeof` の式のいずれでもない | `char name[SAMPLE_NAME_MAX_LEN + 1U];` |
| `size-minus-one` | 定数の定義の外で、末尾が `_SIZE` または `_WCHAR_COUNT` の識別子から 1 を引いている。または、末尾が `_LEN` の識別子に 1 を足している | `if (len > SAMPLE_NAME_SIZE - 1U)` |
| `constant-suffix` | 定数の定義 (`#define`、`constexpr`、`const`、`enum` の列挙子) の名前の末尾が、`_BUFFER_SIZE`、`_BUF_SIZE`、`_BYTES`、`_LENGTH`、`_STRLEN`、`_BUF_LEN`、`_WCHAR_CAP`、`_UTF8_CAP` のいずれかである (`k` で始まる定数は `BufferSize`、`BufSize`、`Bytes`、`Length`) | `#define SAMPLE_BUF_SIZE 64U` |
| `param-suffix` | 関数の引数または構造体のメンバーの名前が `length`、または末尾が `_length`、`_bytes` (それぞれ `_out` 付きを含む) である | `size_t key_length` |
| `countof-idiom` | `sizeof(X) / sizeof(X[0])`、`sizeof(X) / sizeof(*X)`、`sizeof(X) / sizeof(wchar_t)` の形の式がある | `sizeof(names) / sizeof(names[0])` |
| `capacity-constant` | `cplat_strcpy`、`cplat_strcat`、`cplat_snprintf`、`cplat_vsnprintf` の第 2 引数が、大文字で始まる定数 1 個 (キャスト付きを含む) である | `cplat_strcpy(name, SAMPLE_NAME_SIZE, source)` |

- `array-size-name` と `wchar-count-name` は、要素数が 2 次元以上の配列では、最後の次元だけを検査します (`char rows[kLineCapacity][kLineSize]` の `kLineSize`)。
- `unsigned char`、`signed char`、`uint8_t` の配列は、バイト列として扱い、検査しません。
- 関数の引数の `char *argv[]` のように、要素数のない宣言は検査しません。
- `param-suffix` は、`framework/testfw` の mock のディレクトリ (`framework/testfw/libsrc/mock_*` と、`framework/testfw/include` の `mock_*.h`) では検出しません。OS や標準ライブラリの宣言を写した引数の名前を、例外として残すためです。
- `countof-idiom` は、製品コードに加えて、テスト コードも検査します。そのほかの種別も、引数を省略した場合の対象の全体を検査します。
- 「[末尾の語の例外](#文字列以外への適用と例外)」の表にある名前は、スクリプトの中の許可の一覧に持ち、検出しません。一覧に名前を加える場合は、規範の例外の表にも加えます。
- 定数が文字列の大きさかどうかは、名前だけでは判定できません。そのため、`_MAX`、`_CAP`、`_CHARS` などの末尾は、文字配列の宣言に使われた場合だけ (`array-size-name`) 検出します。
- 長さの検査の比較演算子の誤り (`>=` と `>` の取り違え) は、この検査では検出できません。レビューで確かめます。

### 例外の書き方

規則に合わない書き方を、理由があって残す場合は、該当する行、またはその直前の行に、次の形のコメントを書きます。

```c
/* 文字列の大きさの例外: array-size-name - 経路の数であり、文字列の容量ではない。 */
char state_flags[POTR_MAX_PATH];
```

- 接頭辞は `文字列の大きさの例外:` とし、続けて検出種別と、`-` の後ろに理由を書きます。
- 注記は、その行と次の行の、指定した種別の検出だけを抑止します。
- 理由のない注記 (`-` の後ろが空) は、`exception-without-reason` として検出します。
- ポインターしかない場所で `_SIZE` の定数を容量として渡す呼び出しは、`capacity-constant` の例外として、理由に「ポインターのため」などと書きます。

### テスト

`app/general/bin_test/test_check_c_string_size.py` に、次のテストを置きます。書き方は、同じディレクトリの `test_check_c_blank_lines.py` にそろえます。

- 検出種別ごとに、検出する例と検出しない例 (上の表の例と、規則どおりの書き方)
- コメントと文字列リテラルの中の同じ文字列を検出しないこと
- 2 次元の配列、`k` で始まる定数、`unsigned char` の配列、要素数のない宣言の扱い
- 例外の注記で抑止できること。種別が違う注記では抑止しないこと。理由のない注記を検出すること
- 許可の一覧にある名前を検出しないこと
- testfw の mock のディレクトリで `param-suffix` を検出せず、ほかの種別は検出すること
- テスト コードの `countof-idiom` を検出すること
- 名前の途中に `BYTES` がある定数 (`_BYTES_PER_LINE`) を `constant-suffix` で検出しないこと
- 終了コード (0、1、2) と、出力の形
- 引数を省略した場合に、第三者の app とシンボリック リンクを対象にしないこと

## 移行

### 方針

- 名前だけを改めます。定数の値、配列の大きさ、構造体の配置は変えません。例外は、終端を置かない 4 件の領域だけです。
- 旧名は残しません。別名のマクロも作りません。
- 規範の改定と、すべての使用箇所 (各 app の製品コード、テスト、mock、生成器のひな形、文書の例) の改名を、同じ案件で行います。
- 値の見直しは、この案件では行いません。

### 件数の要約

Table: 移行の件数

| 項目 | 件数 | 一覧 |
| --- | --- | --- |
| 改名する定数 | 171 件 (公開 29、非公開 128、テスト 14)。cplat 125、porter 28、string-catalog-sample 9、struct-meta 6、process-orchestration-sample 2、override-sample 1 | [付録 A](#付録-a-改名する定数) |
| 新設する定数 (式の宣言の置き換え、終端を置かない領域、`wchar_t` の使い分け) | 35 件 | [付録 B](#付録-b-新設する定数と書き換える宣言) |
| 終端を置かない領域 | 4 件 | [終端を置かない領域](#終端を置かない領域) |
| 要素数が式の文字配列の宣言 (製品と framework) | 26 件 (うち OS の定数に 1 を足す宣言は 5 件) | [付録 B](#付録-b-新設する定数と書き換える宣言) |
| 改名する公開の引数と構造体のメンバー | 27 種類、64 か所。関数名の変更は 11 個 | [付録 C](#付録-c-改名する引数と構造体のメンバー) |
| 改名する非公開の引数と構造体のメンバー | 分類の対象は約 1,120 か所。うち `length`、`_length`、`_bytes` の 399 か所はすべて改名 | [付録 C](#付録-c-改名する引数と構造体のメンバー) |
| 要素数を割り算で求める箇所 | 70 ファイル、263 行 (製品 31 ファイル 75 行、テスト 39 ファイル 188 行) | [付録 D](#付録-d-要素数を割り算で求める箇所) |
| 容量の引数に定数を渡す呼び出し | 14 件 (うち配列を直接参照できるのは 9 件) | [容量の引数に定数を渡す呼び出し](#容量の引数に定数を渡す呼び出し) |
| 規則どおりで改名しない文字列の定数 | 60 件。ほかに例外が 1 件 (`NAME_MAX`) | (機械検査で確かめる) |

文字列に関わる定数 (容量、長さ、長さの上限、終端を置かない領域) は、この文書の作成時点で 195 件です。改名するのは 134 件、規則どおりで改名しないのは 60 件、例外は 1 件です。  
改名する 171 件の残りの 37 件は、文字列以外の定数です (末尾が `_BYTES` の 26 件、`_BUF_SIZE` と `_BUFFER_SIZE` の 4 件、通信データの 4 件、個数を `_SIZE` で表していた 2 件、`_LENGTH` の 1 件)。

### 終端を置かない領域

次の 4 件は、長さを別に持ち、終端 NUL を置かずに使っている `char` の配列です。終端 NUL の分を含む `_SIZE` の配列に改めます。配列は、それぞれ 1 [byte] 大きくなります。

Table: 終端を置かない領域の変更

| 旧名 (値) | 定義場所 | 新しい長さの上限 (値) | 新しい容量 (値) |
| --- | --- | --- | --- |
| `DECIMAL_DIGITS_MAX` (20) | `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_render.c:36` | `DECIMAL_MAX_LEN` (20) | `DECIMAL_TEXT_SIZE` (21) |
| `SESSION_WINDOWS_ID_MAX_DIGITS` (10) | `app/cplat/prod/libsrc/cplat/session/session_windows.c:55` | `SESSION_WINDOWS_ID_MAX_LEN` (10) | `SESSION_WINDOWS_ID_TEXT_SIZE` (11) |
| `POTR_AUTH_PEM_LABEL_MAX` (64) | `app/porter/prod/libsrc/porter/security/potr_auth.c:69` | `POTR_AUTH_PEM_LABEL_MAX_LEN` (64) | `POTR_AUTH_PEM_LABEL_SIZE` (65) |
| `POTR_AUTH_PEM_LINE_CAP` (128) | `app/porter/prod/libsrc/porter/security/potr_auth.c:66` | `POTR_AUTH_PEM_LINE_HEAD_MAX_LEN` (128) | `POTR_AUTH_PEM_LINE_HEAD_SIZE` (129) |

- 容量の定義は `(X_MAX_LEN + 1U)` とします。配列の宣言は `char x[X_SIZE];` に改めます。
- 配列に書き込む処理は、書き込んだ後ろに終端 NUL を置くように改めます。長さの検査は `len > X_MAX_LEN` に改めます。
- 受け付ける長さの上限と、出力の内容は変えません。
- 4 件とも関数の中の配列で、構造体のメンバーではありません。構造体の配置には影響しません。

### OS の定数に 1 を足す宣言

次の 5 件は、名前付きの容量の定数を定義し、宣言から `+ 1` をなくします。値は変えません。

Table: OS の定数に 1 を足す宣言の置き換え

| 宣言 | 場所 | 新設する定数 |
| --- | --- | --- |
| `WCHAR computer[MAX_COMPUTERNAME_LENGTH + 1U]` | `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c:262` | `ACCOUNT_LSA_COMPUTER_NAME_WCHAR_COUNT (MAX_COMPUTERNAME_LENGTH + 1U)` |
| `wchar_t wvolume[MAX_PATH + 1]` | `app/cplat/prod/libsrc/cplat/win32/file_api.c:271` | `FILE_API_VOLUME_NAME_WCHAR_COUNT (MAX_PATH + 1U)` |
| `wchar_t wfs[MAX_PATH + 1]` | `app/cplat/prod/libsrc/cplat/win32/file_api.c:272` | `FILE_API_FILE_SYSTEM_NAME_WCHAR_COUNT (MAX_PATH + 1U)` |
| `char fs_name[MAX_PATH + 1]` | `app/cplat/prod/src/cmd/bench-io/bench_report.c:358` | `BENCH_REPORT_FILE_SYSTEM_NAME_SIZE (MAX_PATH + 1U)` |
| `wchar_t dir[MAX_PATH + 1]` | `framework/testfw/libsrc/test_com/testPort_windows.cc:211` | `kTempDirWcharCount = MAX_PATH + 1U` |

### 容量の引数に定数を渡す呼び出し

`cplat_strcpy`、`cplat_strcat`、`cplat_snprintf`、`cplat_vsnprintf` の容量の引数に、大文字の定数を渡している呼び出しは 14 件です。

Table: 容量の引数に定数を渡す呼び出し

| 場所 | 現状 | 変更後 |
| --- | --- | --- |
| `app/porter/prod/include/porter/porter_spec.h:134`、`135`、`183`、`184` (Doxygen の使用例) | `cplat_strcpy(service.src_addr[0], POTR_MAX_ADDR_LEN, "127.0.0.1")` など 4 件 | `cplat_strcpy(service.src_addr[0], sizeof(service.src_addr[0]), "127.0.0.1")` |
| `app/porter/test/src/integration/porterSendRecvTest/porterSendRecvHandleConcurrencyTest.cc:169`、`170`、`182`、`193`、`194` | 同じ形の 5 件 | 同じ |
| `app/cplat/test/src/libcplatTest/prompt/promptTest/promptCoverageTest.cc:232` | `cplat_strcpy(context->saved_line, CPLAT_PROMPT_INPUT_BYTES_DEFAULT, "saved")` | `saved_line` はポインターのため、定数を渡す形を残す。名前を `CPLAT_PROMPT_INPUT_DEFAULT_MAX_SIZE` に改め、例外の注記を書く |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c:952`、`969`、`978`、`986` | `cplat_snprintf(new_path, (size_t)PLATFORM_LONG_PATH_UTF8_MAX, ...)` など 4 件 | `new_path` と `old_path` は動的に確保した領域のため、定数を渡す形を残す。名前を `PLATFORM_LONG_PATH_UTF8_SIZE` に改め、例外の注記を書く |

### 動作の変化

- 定数の値、配列の大きさ、構造体の配置、関数の動作は変えません。変わるのは名前だけです。
- 終端を置かない 4 件の領域は、関数の中の配列がそれぞれ 1 [byte] 大きくなります。受け付ける入力と出力は変わりません。
- `CPLAT_COUNTOF` への置き換えは、同じ値に展開されます。GCC と C++ では、配列でない引数がコンパイル エラーになります。
- `sizeof(配列)` への置き換えは、配列の宣言に使った定数と同じ値です。

### ABI と互換性への影響

- 公開ヘッダーの定数、引数、構造体のメンバー、関数の名前が変わります。利用側のソースは、新しい名前に書き換えるまでコンパイルできません。旧名は残しません。
- 構造体の配置 (大きさ、メンバーのオフセット) は変わりません。メンバーの名前が変わるだけです。
- 引数の名前の変更は、バイナリの互換性に影響しません。
- 関数の名前の変更 (`cplat_hashtable_*_with_key_length` の 11 個) は、エクスポートするシンボルの名前が変わります。古い libcplat とリンクした利用側は、再ビルドが必要です。mock_cplat、エクスポート テスト、エクスポートの定義も同じ変更で改めます。
- 共有メモリやファイルに置くデータの形式 (ハッシュ テーブルの管理領域、条件式フィルターのフィルター オブジェクト) は、欄の名前だけが変わり、バイト列は変わりません。形式の版は上げません。
- 通信データの形式 (porter のパケット) は、変わりません。
- 生成器 (`app/cplat/bin_internal/string_catalog_gen.py`) のひな形を改めるため、生成されるヘッダーの定数の名前が変わります。生成物を取り込んでいる app は、再生成が必要です。

## 受入条件と検証方法

Table: 受入条件

| 番号 | 受入条件 | 検証方法 |
| --- | --- | --- |
| A-1 | 文字列に関わる定数の全件で、名前の末尾の語と用途の分類が一致する。例外は、規範の R7 の例外の表に理由とともに載っている | 定数の定義を集め直し、付録 A の新名と、改名しない定数の末尾を照合する。機械検査の `array-size-name`、`wchar-count-name`、`constant-suffix` が 0 件である |
| A-2 | 機械検査の検出が 0 件である | ワークスペース ルートで `python3 app/general/bin/check_c_string_size.py` を実行し、終了コードが 0 である。例外の注記には、すべて理由がある |
| A-3 | 旧名が残っていない | 付録 A の旧名と、付録 C の公開の旧名を `grep` で探し、第一者のコード、生成器、正本の文書に残っていない (`docs/prompts/` と生成物の `docs/doxybook2/` は対象外) |
| A-4 | 公開の構造体と、改名する定数を要素数に使う配列の、`sizeof` と `offsetof` が変更の前後で同じである。Linux と Windows の両方で確かめる | 使い捨ての確認用プログラムを、変更前と変更後のツリーでビルドして実行し、出力を比べる。確認用プログラムはリポジトリに残さない |
| A-5 | 終端を置かない 4 件の配列が、それぞれ 1 [byte] だけ大きくなり、受け付ける長さの上限が変わらない | 4 件の定数の値を `static_assert` で確かめる。既存の単体テストが成功する。上限の長さの入力を受け付け、1 [byte] 長い入力を拒否するテストがない場合は追加する |
| A-6 | 変更した app のビルドと既存のテストが成功し、警告が増えない | WSL のセッションと Windows のセッションの両方で、変更した app の全体テスト (`make test`) を実行する。内容のある `.warn` ファイルを、変更前と比べる |
| A-7 | `CPLAT_COUNTOF` が仕様どおりに動く | `compilerTest` が成功する。ポインターを渡した場合のコンパイル エラーを、GCC の C、GCC の C++、MSVC の C++ で確かめる |
| A-8 | 機械検査のテストが成功する | `app/general/bin_test/test_check_c_string_size.py` を実行する |
| A-9 | 規範と文書が新しい名前と規則を示す | コーディング規範の R7 と関連する節、cplat の規範、`api-cheatsheet.md` を確かめる。変更した Markdown は `text_style_jp.py --dry-run` が問題を報告しない |

### 構造体の配置の比較の方法

A-4 の確認用プログラムは、次のとおりに作ります。

- 変更の前後で名前が変わるため、確認用プログラムは、変更前の名前の版と変更後の名前の版を用意します。出力の見出しには、名前ではなく通し番号を使い、前後の出力を `diff` で比べられるようにします。
- 出力する値は、公開の構造体ごとの `sizeof`、文字配列のメンバーごとの `offsetof` と `sizeof`、付録 A の公開の定数の値です。
- 対象の構造体は、公開ヘッダーで、改名する定数を要素数に使う配列をメンバーに持つ構造体と、メンバーの名前を改める構造体です。対象は、実装時に `grep` で数え、件数を「反映と検証の記録」に書きます。
- Linux (GCC) と Windows (MSVC) のそれぞれで、変更前と変更後の出力が一致することを確かめます。
- 確認用プログラムと出力はリポジトリに置きません。結果 (一致したこと、対象の件数) だけを、全体管理文書の「反映と検証の記録」に書きます。

## 作業 WBS の案

この案件の実装は、cplat の別案件 (空白区切り行解析。`app/cplat/docs/prompts/current/261215-cplat-scan-fields-design.md`) の作業 WBS の 4.4 と 4.5 (各 app の移行) が完了してから始めます。同じファイル (cplat、porter、string-catalog-sample、struct-meta、process-orchestration-sample の製品コード) を変更するためです。  
開始の時点で、付録の一覧を最新のツリーで集め直し、別案件が加えた定数と宣言を一覧に加えます。

cplat と porter はサブモジュールです。string-catalog-sample、struct-meta、process-orchestration-sample、override-sample、`app/general`、framework はルートのリポジトリです。公開名の変更は、提供元と利用側を同じ段階で改め、段階ごとにビルドが通る状態を保ちます。

Table: 作業 WBS の案

| 番号 | 作業 | 対象 | 完了の条件 |
| --- | --- | --- | --- |
| 4.1 | 規範の改定 | `app/general/docs/coding-guideline.md` (R7 の追加と関連する節) | A-9 のうち、コーディング規範の分 |
| 4.2 | 機械検査の追加 | `app/general/bin/check_c_string_size.py`、`app/general/bin_test/test_check_c_string_size.py` | A-8。移行前のツリーで、付録の件数と検出の件数が対応することを確かめる |
| 4.3 | `CPLAT_COUNTOF` の追加 | `cplat/base/compiler.h`、`compiler.md`、`compilerTest` | A-7 |
| 4.4 | 変更前の配置の記録 | 使い捨ての確認用プログラム (WSL と Windows) | 変更前の出力を、両方の OS で得る |
| 4.5 | cplat の非公開の定数と宣言の移行 | cplat の `prod/libsrc`、`prod/include_internal`、`prod/src`、テストの定数。終端を置かない 2 件と、式の宣言を含む | cplat の `make` と `make test` が成功する。cplat の非公開の分の検出が 0 件 |
| 4.6 | cplat の公開の定数の移行 | cplat の公開ヘッダーの定数 (付録 A の「公開」)、生成器のひな形、cplat の中の使用箇所、利用側の app (porter、ルートの各 app) の使用箇所 | 提供元と利用側のビルドとテストが成功する |
| 4.7 | cplat の公開の引数と構造体のメンバーの移行 | 付録 C の公開の分、関数名の変更 11 個、mock_cplat、testfw の mock、エクスポートの定義、利用側の app | 同上 |
| 4.8 | cplat の非公開の引数と構造体のメンバーの移行 | 付録 C の非公開の分 (cplat) | cplat の `param-suffix` の検出が 0 件 |
| 4.9 | porter の移行 | porter の定数 (終端を置かない 2 件を含む)、引数、構造体のメンバー、宣言、テスト | porter の `make` と `make test` が成功する。porter の検出が 0 件 |
| 4.10 | ルートの app と framework の移行 | string-catalog-sample、struct-meta、process-orchestration-sample、override-sample、`framework/testfw`、`framework/docsfw` | 各 app の `make` と `make test` が成功する。検出が 0 件 |
| 4.11 | `sizeof(a) / sizeof(a[0])` と容量の引数の移行 | 付録 D の 70 ファイルと、容量の引数に定数を渡す 14 件 | `countof-idiom` と `capacity-constant` の検出が 0 件 |
| 4.12 | 文書の更新 | cplat の規範、`api-cheatsheet.md`、`compiler.md`、各 app の機能仕様と README、`make doxy` による生成物の更新 | A-3 と A-9 |
| 4.13 | 全体の検証 (WSL) | 変更した app の全体テスト、機械検査、変更後の配置の比較 | A-1 から A-6 (Linux の分) |
| 4.14 | 全体の検証 (Windows) | Windows のセッションで、変更した app の全体テストと、変更後の配置の比較 | A-4 と A-6 (Windows の分)、A-7 の MSVC の分 |
| 4.15 | 永続的な知見の反映 | 「[永続的な知見の反映計画](#永続的な知見の反映計画)」の項目 | 反映先を確かめる |

- 4.5 から 4.11 は、サブモジュールとルートの変更が対になります。サブモジュールの変更を先に確定し、ルートはサブモジュールの参照の更新と利用側の変更を同じ段階で行います。
- 4.6 と 4.7 は、利用側のビルドを壊す変更です。1 つの段階の中で、提供元と利用側のすべての使用箇所を改めます。
- mock のヘッダーを変えた場合は、提供元の app で `make` を実行してから、利用側の app をテストします。
- 同じ対象と、依存先の `make` は直列に実行します。
- cplat の全体テストは時間がかかるため (Windows では約 3 時間)、4.13 と 4.14 の前に、費用を示して確認を取ります。

## 永続的な知見の反映計画

Table: 永続的な知見の反映先

| 知見 | 反映先 |
| --- | --- |
| 文字列の大きさの名前、配列の宣言、長さの検査、コメントの定型、適用範囲、例外 | `app/general/docs/coding-guideline.md` の R7 |
| 引数と構造体のメンバーの名前の末尾の語 | `app/general/docs/coding-guideline.md` の「出力引数」 |
| `_LEN` が略語の方針の例外であること | `app/general/docs/coding-guideline.md` の R7 と、「マクロ」の「命名」 |
| 機械検査の使い方、検出種別、例外の注記 | `app/general/docs/coding-guideline.md` の R7 の「検証」と、スクリプトの先頭の説明 |
| `CPLAT_COUNTOF` の仕様と、処理系ごとの動作 | `cplat/base/compiler.h` の Doxygen、`compiler.md`、`app/cplat/docs/api-cheatsheet.md`、`app/cplat/docs/coding-guideline.md` |
| パスを受け取る領域の定数の新しい名前と使い分け | `app/cplat/docs/coding-guideline.md` の「パスを受け取る領域の規則」 |
| 規範の確認の手順に機械検査を加えること | `check-coding-guideline` スキル (規範の検証の一覧に `check_c_string_size.py` を加える) |
| 構造体の配置の比較の結果、全体テストの結果 | 全体管理文書の「反映と検証の記録」 (正本の文書には書かない) |

正本の文書には、最終の規則だけを書きます。旧名と新名の対応や、検討の経緯は書きません。

## 付録 A: 改名する定数

定数の値は変えません。「値」の列は、条件付きで複数の定義がある場合に、それぞれの値を空白で区切って示します。  
「分類」の列の [wchar_t] は、単位が `wchar_t` の要素数であることを示します。「(例外)」は、新しい名前が「[末尾の語の例外](#文字列以外への適用と例外)」に当たることを示します。

### cplat の定数

Table: 改名する定数 (cplat)

| 旧名 | 新名 | 値 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- | --- |
| `SAMPLE_COPY_BUFFER_SIZE` | `SAMPLE_COPY_CHUNK_SIZE` | `((size_t)64 * 1024)` | `app/cplat/docs/proposals/file_copy_sample.c:55` | 非公開 | バイト列 |
| `CPLAT_UTF8_MAX_BYTES` | `CPLAT_UTF8_MAX_SIZE` | `4U` | `app/cplat/prod/include/cplat/base/char_code.h:82` | 公開 | バイト列の大きさの上限 |
| `CPLAT_UTF8_MAX_CONT_BYTES` | `CPLAT_UTF8_MAX_CONT_SIZE` | `3U` | `app/cplat/prod/include/cplat/base/char_code.h:85` | 公開 | バイト列の大きさの上限 |
| `CPLAT_DLLMAIN_SYSLOG_BUF_SIZE` | `CPLAT_DLLMAIN_SYSLOG_MESSAGE_SIZE` | `512U` | `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h:88` | 公開 | 容量 |
| `CPLAT_DLLMAIN_DEBUG_BUF_LEN` | `CPLAT_DLLMAIN_DEBUG_MESSAGE_WCHAR_COUNT` | `1024U` | `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h:158` | 公開 | 容量 [wchar_t] |
| `CPLAT_DLLMAIN_TRUNCATE_SUFFIX_LEN` | `CPLAT_DLLMAIN_TRUNCATE_SUFFIX_WCHAR_LEN` | `((sizeof(CPLAT_DLLMAIN_TRUNCATE_SUFFIX) / siz...` | `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h:164` | 公開 | 長さ [wchar_t] |
| `CPLAT_DLLMAIN_DEBUG_TRUNCATE_MAX` | `CPLAT_DLLMAIN_DEBUG_TRUNCATE_MAX_WCHAR_LEN` | `(CPLAT_DLLMAIN_DEBUG_BUF_LEN - CPLAT_DLLMAIN_...` | `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h:167` | 公開 | 長さの上限 [wchar_t] |
| `CPLAT_LOCAL_TIME_RFC3339_BUFFER_SIZE` | `CPLAT_LOCAL_TIME_RFC3339_TEXT_SIZE` | `40U` | `app/cplat/prod/include/cplat/clock/local_time.h:43` | 公開 | 容量 |
| `CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` | `CPLAT_UTC_TIME_RFC3339_TEXT_SIZE` | `32U` | `app/cplat/prod/include/cplat/clock/utc_time.h:41` | 公開 | 容量 |
| `PLATFORM_PATH_MAX` | `PLATFORM_PATH_SIZE` | `4096 PATH_MAX MAX_PATH` | `app/cplat/prod/include/cplat/crt/path.h:71` | 公開 | 容量 |
| `PLATFORM_PATH_UTF8_MAX` | `PLATFORM_PATH_UTF8_SIZE` | `4096U (PATH_MAX * 1U) (MAX_PATH * 3U)` | `app/cplat/prod/include/cplat/crt/path.h:80` | 公開 | 容量 |
| `PLATFORM_LONG_PATH_MAX` | `PLATFORM_LONG_PATH_WCHAR_COUNT` | `32768 PATH_MAX 32768` | `app/cplat/prod/include/cplat/crt/path.h:91` | 公開 | 容量 [wchar_t] |
| `PLATFORM_LONG_PATH_UTF8_MAX` | `PLATFORM_LONG_PATH_UTF8_SIZE` | `4096U (PATH_MAX * 1U) (PLATFORM_LONG_PATH_MAX...` | `app/cplat/prod/include/cplat/crt/path.h:102` | 公開 | 容量 |
| `CPLAT_LINE_BUFFER_MAX_BYTES_DEFAULT` | `CPLAT_LINE_BUFFER_DEFAULT_MAX_SIZE` | `4096U` | `app/cplat/prod/include/cplat/crt/stdio.h:94` | 公開 | 容量の上限の既定値 |
| `CPLAT_CTIME_BUFFER_SIZE` | `CPLAT_CTIME_TEXT_SIZE` | `32U` | `app/cplat/prod/include/cplat/crt/time.h:39` | 公開 | 容量 |
| `CPLAT_CRYPTO_RANDOM_MAX_BYTES` | `CPLAT_CRYPTO_RANDOM_MAX_SIZE` | `((size_t)INT_MAX)` | `app/cplat/prod/include/cplat/crypto/random.h:41` | 公開 | バイト列の大きさの上限 |
| `CPLAT_UI_LANGUAGE_TAG_MAX` | `CPLAT_UI_LANGUAGE_TAG_SIZE` | `85U` | `app/cplat/prod/include/cplat/locale/ui_language.h:42` | 公開 | 容量 |
| `CPLAT_IPV4_ADDR_STRLEN` | `CPLAT_IPV4_ADDR_TEXT_SIZE` | `16U` | `app/cplat/prod/include/cplat/net/endpoint.h:44` | 公開 | 容量 |
| `CPLAT_PROMPT_INPUT_BYTES_DEFAULT` | `CPLAT_PROMPT_INPUT_DEFAULT_MAX_SIZE` | `4096U` | `app/cplat/prod/include/cplat/prompt/prompt.h:94` | 公開 | 容量の上限の既定値 |
| `CPLAT_REGEX_MAX_LENGTH` | `CPLAT_REGEX_MAX_LEN` | `(1024U * 1024U)` | `app/cplat/prod/include/cplat/regex/regex.h:57` | 公開 | 長さの上限 |
| `CPLAT_HOST_NAME_MAX` | `CPLAT_HOST_NAME_SIZE` | `256U` | `app/cplat/prod/include/cplat/runtime/host.h:39` | 公開 | 容量 |
| `CPLAT_SYM_LOADER_NAME_MAX` | `CPLAT_SYM_LOADER_NAME_SIZE` | `256U` | `app/cplat/prod/include/cplat/runtime/sym_loader.h:81` | 公開 | 容量 |
| `CPLAT_STRING_CATALOG_TEXT_MAX` | `CPLAT_STRING_CATALOG_TEXT_SIZE` | `512U` | `app/cplat/prod/include/cplat/string_catalog/catalog.h:146` | 公開 | 容量 |
| `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MIN` | `CPLAT_STRING_CATALOG_FILTER_LINE_MIN_SIZE` | `8U` | `app/cplat/prod/include/cplat/string_catalog/filter.h:68` | 公開 | 容量の下限 |
| `CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX` | `CPLAT_STRING_CATALOG_FILTER_LINE_MAX_SIZE` | `1024U` | `app/cplat/prod/include/cplat/string_catalog/filter.h:71` | 公開 | 容量の上限 |
| `CPLAT_STRING_CATALOG_FILTER_PATTERN_SUBJECT_MAX` | `CPLAT_STRING_CATALOG_FILTER_PATTERN_SUBJECT_MAX_LEN` | `512U` | `app/cplat/prod/include/cplat/string_catalog/filter.h:99` | 公開 | 長さの上限 |
| `CPLAT_TRACE_FILE_SINK_DEFAULT_MAX_BYTES` | `CPLAT_TRACE_FILE_SINK_DEFAULT_MAX_SIZE` | `((size_t)(1 * 1024 * 1024))` | `app/cplat/prod/include/cplat/trace/trace_file.h:48` | 公開 | ファイルの大きさの上限の既定値 |
| `CPLAT_TRACER_MESSAGE_MAX_BYTES` | `CPLAT_TRACER_MESSAGE_SIZE` | `1024U` | `app/cplat/prod/include/cplat/trace/tracer.h:135` | 公開 | 容量 |
| `CPLAT_TRACER_HEX_MAX_DATA_BYTES` | `CPLAT_TRACER_HEX_MAX_DATA_SIZE` | `(CPLAT_TRACER_MESSAGE_MAX_BYTES / 3U)` | `app/cplat/prod/include/cplat/trace/tracer.h:146` | 公開 | バイト列の大きさの上限 |
| `CPLAT_INTERNAL_TEMP_FILE_PREFIX_MAX` | `CPLAT_INTERNAL_TEMP_FILE_PREFIX_MAX_CHAR_COUNT` | `3U` | `app/cplat/prod/include_internal/cplat/crt/temp_file_internal.h:35` | 非公開 | 文字数の上限 |
| `CPLAT_PROMPT_EDIT_CAPACITY_MIN_BYTES` | `CPLAT_PROMPT_EDIT_MIN_SIZE` | `2U` | `app/cplat/prod/include_internal/cplat/prompt/prompt_edit.h:25` | 非公開 | 容量の下限 |
| `CPLAT_SERVICE_EXEC_PATH_MAX` | `CPLAT_SERVICE_EXEC_PATH_SIZE` | `4096U` | `app/cplat/prod/include_internal/cplat/service/service_internal.h:28` | 非公開 | 容量 |
| `CPLAT_INTERNAL_TRACE_TIMESTAMP_FRACTIONAL_DIGITS` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_FRACTIONAL_LEN` | `((int)(sizeof(CPLAT_INTERNAL_TRACE_TIMESTAMP_...` | `app/cplat/prod/include_internal/cplat/trace/trace_common.h:21` | 非公開 | 長さ |
| `CPLAT_INTERNAL_TRACE_TIMESTAMP_LENGTH` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_LEN` | `(sizeof(CPLAT_INTERNAL_TRACE_TIMESTAMP_FORMAT...` | `app/cplat/prod/include_internal/cplat/trace/trace_common.h:23` | 非公開 | 長さ |
| `CPLAT_INTERNAL_TRACE_TIMESTAMP_BUFFER_SIZE` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_SIZE` | `sizeof(CPLAT_INTERNAL_TRACE_TIMESTAMP_FORMAT)` | `app/cplat/prod/include_internal/cplat/trace/trace_common.h:24` | 非公開 | 容量 |
| `CPLAT_IPC_INTERNAL_UNIX_PATH_MAX` | `CPLAT_IPC_INTERNAL_UNIX_PATH_SIZE` | `108U` | `app/cplat/prod/include_internal/cplat_ipc/ipc_transport.h:26` | 非公開 | 容量 |
| `CPLAT_IPC_INTERNAL_ABSTRACT_NAME_MAX` | `CPLAT_IPC_INTERNAL_ABSTRACT_NAME_MAX_LEN` | `(CPLAT_IPC_INTERNAL_UNIX_PATH_MAX - 1U)` | `app/cplat/prod/include_internal/cplat_ipc/ipc_transport.h:29` | 非公開 | 長さの上限 |
| `CPLAT_IPC_INTERNAL_RESOLVED_ADDR_MAX` | `CPLAT_IPC_INTERNAL_RESOLVED_ADDR_SIZE` | `512U` | `app/cplat/prod/include_internal/cplat_ipc/ipc_transport.h:32` | 非公開 | 容量 |
| `ACCOUNT_SID_AUTHORITY_HEX_DIGITS` | `ACCOUNT_SID_AUTHORITY_HEX_LEN` | `12U` | `app/cplat/prod/libsrc/cplat/account/account_id.c:47` | 非公開 | 長さ |
| `ACCOUNT_LSA_NAME_CHARS` | `ACCOUNT_LSA_NAME_WCHAR_COUNT` | `257U` | `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c:50` | 非公開 | 容量 [wchar_t] |
| `ACCOUNT_LSA_MAX_STRING_CHARS` | `ACCOUNT_LSA_STRING_MAX_WCHAR_LEN` | `32767U` | `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c:53` | 非公開 | 長さの上限 [wchar_t] |
| `ACCOUNT_WINDOWS_NAME_CHARS` | `ACCOUNT_WINDOWS_NAME_WCHAR_COUNT` | `257U` | `app/cplat/prod/libsrc/cplat/account/account_windows.c:33` | 非公開 | 容量 [wchar_t] |
| `ARGPARSER_SHORT_NAME_LENGTH` | `ARGPARSER_SHORT_NAME_LEN` | `(2U)` | `app/cplat/prod/libsrc/cplat/argparser/argparser.c:50` | 非公開 | 長さ |
| `ARGPARSER_LONG_PREFIX_LENGTH` | `ARGPARSER_LONG_PREFIX_LEN` | `(sizeof(s_long_option_prefix) - 1U)` | `app/cplat/prod/libsrc/cplat/argparser/argparser.c:56` | 非公開 | 長さ |
| `ARGPARSER_LONG_NAME_MIN_LENGTH` | `ARGPARSER_LONG_NAME_MIN_LEN` | `(sizeof(s_long_option_prefix))` | `app/cplat/prod/libsrc/cplat/argparser/argparser.c:59` | 非公開 | 長さの下限 |
| `ARGPARSER_ERROR_MESSAGE_BYTES` | `ARGPARSER_ERROR_MESSAGE_SIZE` | `(512U)` | `app/cplat/prod/libsrc/cplat/argparser/argparser.c:67` | 非公開 | 容量 |
| `ARGPARSER_INTEGER_TEXT_BYTES` | `ARGPARSER_INTEGER_TEXT_SIZE` | `(24U)` | `app/cplat/prod/libsrc/cplat/argparser/argparser.c:116` | 非公開 | 容量 |
| `CONSOLE_DIAG_ENV_VALUE_BYTES` | `CONSOLE_DIAG_ENV_VALUE_SIZE` | `(8U)` | `app/cplat/prod/libsrc/cplat/console/console.c:39` | 非公開 | 容量 |
| `CONSOLE_DIAG_LINE_BYTES` | `CONSOLE_DIAG_LINE_SIZE` | `(1024U)` | `app/cplat/prod/libsrc/cplat/console/console.c:42` | 非公開 | 容量 |
| `CONSOLE_DIAG_MESSAGE_BYTES` | `CONSOLE_DIAG_MESSAGE_SIZE` | `(896U)` | `app/cplat/prod/libsrc/cplat/console/console.c:45` | 非公開 | 容量 |
| `CONSOLE_DIAG_LINE_SUFFIX_BYTES` | `CONSOLE_DIAG_LINE_SUFFIX_SIZE` | `(2)` | `app/cplat/prod/libsrc/cplat/console/console.c:48` | 非公開 | 大きさ (終端 NUL を含む) |
| `CRT_WMODES_CAPACITY` | `CRT_WMODES_WCHAR_COUNT` | `(64U)` | `app/cplat/prod/libsrc/cplat/crt/crt.h:33` | 非公開 | 容量 [wchar_t] |
| `CPLAT_TEMP_PREFIX_MAX` | `CPLAT_TEMP_PREFIX_MAX_CHAR_COUNT` | `3u` | `app/cplat/prod/libsrc/cplat/crt/stdio_temp.c:43` | 非公開 | 文字数の上限 |
| `TEMP_DIR_OS_RESULT_MAX` | `TEMP_DIR_OS_RESULT_MAX_WCHAR_LEN` | `((size_t)MAX_PATH + 1U)` | `app/cplat/prod/libsrc/cplat/crt/temp_dir_windows.c:34` | 非公開 | 容量 [wchar_t] |
| `TEMP_DIR_STACK_CAPACITY` | `TEMP_DIR_STACK_WCHAR_COUNT` | `((size_t)MAX_PATH + 3U)` | `app/cplat/prod/libsrc/cplat/crt/temp_dir_windows.c:43` | 非公開 | 容量 [wchar_t] |
| `TEMP_FILE_RANDOM_BYTES` | `TEMP_FILE_RANDOM_SIZE` | `8U` | `app/cplat/prod/libsrc/cplat/crt/temp_file_windows.c:36` | 非公開 | バイト列 |
| `TEMP_FILE_RANDOM_CHARS` | `TEMP_FILE_RANDOM_WCHAR_LEN` | `(TEMP_FILE_RANDOM_BYTES * 2U)` | `app/cplat/prod/libsrc/cplat/crt/temp_file_windows.c:39` | 非公開 | 長さ [wchar_t] |
| `TEMP_FILE_EXTENDED_PREFIX_MAX` | `TEMP_FILE_EXTENDED_PREFIX_MAX_WCHAR_LEN` | `8U` | `app/cplat/prod/libsrc/cplat/crt/temp_file_windows.c:42` | 非公開 | 長さの上限 [wchar_t] |
| `LANGUAGE_LENGTH_MIN` | `LANGUAGE_MIN_LEN` | `2U` | `app/cplat/prod/libsrc/cplat/locale/ui_language_tag.c:24` | 非公開 | 長さの下限 |
| `LANGUAGE_LENGTH_MAX` | `LANGUAGE_MAX_LEN` | `3U` | `app/cplat/prod/libsrc/cplat/locale/ui_language_tag.c:27` | 非公開 | 長さの上限 |
| `SCRIPT_LENGTH` | `SCRIPT_LEN` | `4U` | `app/cplat/prod/libsrc/cplat/locale/ui_language_tag.c:31` | 非公開 | 長さ |
| `REGION_ALPHA_LENGTH` | `REGION_ALPHA_LEN` | `2U` | `app/cplat/prod/libsrc/cplat/locale/ui_language_tag.c:34` | 非公開 | 長さ |
| `REGION_DIGIT_LENGTH` | `REGION_DIGIT_LEN` | `3U` | `app/cplat/prod/libsrc/cplat/locale/ui_language_tag.c:37` | 非公開 | 長さ |
| `PINNED_PROMPT_FMT_INITIAL_CAPACITY` | `PINNED_PROMPT_FMT_INITIAL_SIZE` | `256U` | `app/cplat/prod/libsrc/cplat/prompt/pinned_prompt.c:62` | 非公開 | 容量 |
| `PROMPT_FMT_INITIAL_CAPACITY` | `PROMPT_FMT_INITIAL_SIZE` | `256U` | `app/cplat/prod/libsrc/cplat/prompt/prompt.c:35` | 非公開 | 容量 |
| `CPLAT_PROCESS_PID_DIGITS_MAX` | `CPLAT_PROCESS_PID_MAX_LEN` | `10U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:44` | 非公開 | 長さの上限 |
| `CPLAT_PROCESS_HANDLE_DIGITS_MAX` | `CPLAT_PROCESS_HANDLE_MAX_LEN` | `20U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:47` | 非公開 | 長さの上限 |
| `CPLAT_PROCESS_ARGUMENT_SPACE_BYTES` | `CPLAT_PROCESS_ARGUMENT_SPACE_LEN` | `1U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:50` | 非公開 | 長さ |
| `CPLAT_PROCESS_ARGUMENT_SEPARATOR_BYTES` | `CPLAT_PROCESS_ARGUMENT_SEPARATOR_LEN` | `1U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:53` | 非公開 | 長さ |
| `CPLAT_PROCESS_ARGUMENT_NUL_BYTES` | (廃止。定義の中の `+ 1U` に置き換える) | `1U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:56` | 非公開 | 長さ |
| `CPLAT_PROCESS_HANDOVER_MARGIN_BYTES` | `CPLAT_PROCESS_HANDOVER_MARGIN_SIZE` | `15U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:59` | 非公開 | 大きさ |
| `CPLAT_PROCESS_HANDOVER_EXTRA_BYTES` | `CPLAT_PROCESS_HANDOVER_EXTRA_SIZE` | `(CPLAT_PROCESS_ARGUMENT_SPACE_BYTES + CPLAT_P...` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:62` | 非公開 | 大きさ (終端 NUL を含む) |
| `CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES` | `CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_SIZE` | `16U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:109` | 非公開 | バイト列 |
| `CPLAT_ELEVATED_PIPE_PID_MAX_DIGITS` | `CPLAT_ELEVATED_PIPE_PID_MAX_LEN` | `10U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:112` | 非公開 | 長さの上限 |
| `CPLAT_ELEVATED_PIPE_IN_BUFFER_BYTES` | `CPLAT_ELEVATED_PIPE_IN_BUFFER_SIZE` | `65536U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:119` | 非公開 | OS のパイプのバッファーの大きさ (例外) |
| `CPLAT_ELEVATED_PIPE_OUT_BUFFER_BYTES` | `CPLAT_ELEVATED_PIPE_OUT_BUFFER_SIZE` | `0U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:122` | 非公開 | OS のパイプのバッファーの大きさ (例外) |
| `CPLAT_ELEVATED_PIPE_NAME_API_MAX_CHARS` | `CPLAT_ELEVATED_PIPE_NAME_API_MAX_WCHAR_COUNT` | `256U` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:133` | 非公開 | 容量の上限 [wchar_t] |
| `CPLAT_ELEVATED_PIPE_NAME_CAP` | `CPLAT_ELEVATED_PIPE_NAME_WCHAR_COUNT` | `((sizeof(CPLAT_ELEVATED_PIPE_NAME_PREFIX) / s...` | `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:136` | 非公開 | 容量 [wchar_t] |
| `MODULE_WIN32_EXTENDED_PATH_CAP` | `MODULE_WIN32_EXTENDED_PATH_WCHAR_COUNT` | `32768U` | `app/cplat/prod/libsrc/cplat/runtime/module.c:54` | 非公開 | 容量 [wchar_t] |
| `MODULE_PATH_UTF8_CAP_MAX` | `MODULE_PATH_UTF8_MAX_SIZE` | `PLATFORM_PATH_UTF8_MAX (MODULE_WIN32_EXTENDED...` | `app/cplat/prod/libsrc/cplat/runtime/module.c:67` | 非公開 | 容量の上限 |
| `PROCESS_LOGON_COMMAND_LINE_MAX` | `PROCESS_LOGON_COMMAND_LINE_MAX_WCHAR_LEN` | `1024U` | `app/cplat/prod/libsrc/cplat/runtime/process.c:84` | 非公開 | 長さの上限 [wchar_t] |
| `PROCESS_ACCOUNT_NAME_WCHAR_CAP` | `PROCESS_ACCOUNT_NAME_WCHAR_COUNT` | `257U` | `app/cplat/prod/libsrc/cplat/runtime/process.c:87` | 非公開 | 容量 [wchar_t] |
| `PROCESS_SYSTEM_DIRECTORY_WCHAR_CAP` | `PROCESS_SYSTEM_DIRECTORY_WCHAR_COUNT` | `(MAX_PATH + 1U)` | `app/cplat/prod/libsrc/cplat/runtime/process.c:90` | 非公開 | 容量 [wchar_t] |
| `WIDE_BUFFER_INITIAL_CAPACITY` | `WIDE_BUFFER_INITIAL_WCHAR_COUNT` | `64U` | `app/cplat/prod/libsrc/cplat/runtime/process.c:133` | 非公開 | 容量 [wchar_t] |
| `CONFIGURED_NAME_LIMIT` | `CONFIGURED_NAME_MAX_LEN` | `255u` | `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c:41` | 非公開 | 長さの上限 |
| `SVC_NAME_BUFFER_SIZE` | `SVC_NAME_SIZE` | `256U` | `app/cplat/prod/libsrc/cplat/service/service_linux.c:53` | 非公開 | 容量 |
| `UNIT_CONTENT_EXTRA_BYTES` | `UNIT_CONTENT_EXTRA_SIZE` | `2048U` | `app/cplat/prod/libsrc/cplat/service/service_linux.c:59` | 非公開 | 大きさ |
| `ERR_MSG_BUFFER_SIZE` | `ERR_MSG_SIZE` | `256U` | `app/cplat/prod/libsrc/cplat/service/service_linux.c:65` | 非公開 | 容量 |
| `ERR_MSG_BUFFER_SIZE` | `ERR_MSG_SIZE` | `256U` | `app/cplat/prod/libsrc/cplat/service/service_linux_events.c:106` | 非公開 | 容量 |
| `SVC_ACCOUNT_NAME_CHARS` | `SVC_ACCOUNT_NAME_WCHAR_COUNT` | `515U` | `app/cplat/prod/libsrc/cplat/service/service_windows.c:65` | 非公開 | 容量 [wchar_t] |
| `SVC_BIN_PATH_EXTRA_BYTES` | `SVC_BIN_PATH_EXTRA_SIZE` | `512U` | `app/cplat/prod/libsrc/cplat/service/service_windows.c:68` | 非公開 | 大きさ |
| `SESSION_WINDOWS_ID_MAX_DIGITS` | `SESSION_WINDOWS_ID_MAX_LEN` | `10U` | `app/cplat/prod/libsrc/cplat/session/session_windows.c:55` | 非公開 | 終端を置かない領域 |
| `SESSION_WINDOWS_ACCOUNT_NAME_CHARS` | `SESSION_WINDOWS_ACCOUNT_NAME_WCHAR_COUNT` | `515U` | `app/cplat/prod/libsrc/cplat/session/session_windows.c:58` | 非公開 | 容量 [wchar_t] |
| `OPERATOR_TABLE_SIZE` | `OPERATOR_TABLE_COUNT` | `((size_t)STRING_CATALOG_FILTER_OPERATOR_MATCH...` | `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c:32` | 非公開 | 個数 |
| `CONSTANT_TEXT_MAX` | `CONSTANT_TEXT_SIZE` | `(CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX *...` | `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c:41` | 非公開 | 容量 |
| `CATALOG_ID_NULL_LENGTH` | `CATALOG_ID_NULL_LEN` | `0xFFFFFFFFU` | `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_source.c:35` | 非公開 | その他 |
| `VALUE_TEXT_MAX` | `VALUE_TEXT_SIZE` | `64` | `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_render.c:31` | 非公開 | 容量 |
| `DECIMAL_DIGITS_MAX` | `DECIMAL_MAX_LEN` | `20` | `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_render.c:36` | 非公開 | 終端を置かない領域 |
| `INDEX_DIGITS_MAX` | `INDEX_MAX_LEN` | `2` | `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_render.c:42` | 非公開 | 長さの上限 |
| `EVENTLOG_KEY_PATH_CHARS` | `EVENTLOG_KEY_PATH_WCHAR_COUNT` | `512U` | `app/cplat/prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:71` | 非公開 | 容量 [wchar_t] |
| `TRACE_FILE_LINE_BUF` | `TRACE_FILE_LINE_SIZE` | `1100` | `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c:39` | 非公開 | 容量 |
| `TRACE_FILE_SUFFIX_MAX` | `TRACE_FILE_SUFFIX_SIZE` | `sizeof(TRACE_FILE_LOCK_SUFFIX)` | `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c:51` | 非公開 | 容量 |
| `SYSLOG_BUF_SIZE` | `SYSLOG_MESSAGE_SIZE` | `2048` | `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c:72` | 非公開 | 容量 |
| `SYSLOG_DEBUG_BUF_SIZE` | `SYSLOG_DEBUG_MESSAGE_SIZE` | `(SYSLOG_BUF_SIZE + CPLAT_INTERNAL_TRACE_TIMES...` | `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c:78` | 非公開 | 容量 |
| `TRACER_PROCESS_NAME_BUF_SIZE` | `TRACER_PROCESS_NAME_SIZE` | `256U` | `app/cplat/prod/libsrc/cplat/trace/tracer.c:99` | 非公開 | 容量 |
| `TRACER_FILE_NAME_BUF_SIZE` | `TRACER_FILE_NAME_SIZE` | `280U` | `app/cplat/prod/libsrc/cplat/trace/tracer.c:102` | 非公開 | 容量 |
| `TRACER_LOG_FILE_NAME_BUF_SIZE` | `TRACER_LOG_FILE_NAME_SIZE` | `288U` | `app/cplat/prod/libsrc/cplat/trace/tracer.c:105` | 非公開 | 容量 |
| `MAX_BODY` | `MESSAGE_BODY_MAX_LEN` | `((size_t)CPLAT_TRACER_MESSAGE_MAX_BYTES - 1U)` | `app/cplat/prod/libsrc/cplat/trace/tracer.c:179` | 非公開 | 長さの上限 |
| `STDERR_TS_BUF_SIZE` | `STDERR_TIMESTAMP_SIZE` | `CPLAT_INTERNAL_TRACE_TIMESTAMP_BUFFER_SIZE` | `app/cplat/prod/libsrc/cplat/trace/tracer.c:182` | 非公開 | 容量 |
| `BENCH_KEY_BYTES` | `BENCH_KEY_SIZE` | `16U` | `app/cplat/prod/src/cmd/bench-hashtable/bench-hashtable.c:35` | 非公開 | バイト列 |
| `BENCH_VALUE_BYTES` | `BENCH_VALUE_SIZE` | `24U` | `app/cplat/prod/src/cmd/bench-hashtable/bench-hashtable.c:38` | 非公開 | バイト列 |
| `BENCH_HELP_DESC_BYTES` | `BENCH_HELP_DESC_SIZE` | `128U` | `app/cplat/prod/src/cmd/bench-hashtable/bench-hashtable.c:84` | 非公開 | 容量 |
| `BENCH_TRACER_SINK_MAX_BYTES` | `BENCH_TRACER_SINK_MAX_SIZE` | `4096U` | `app/cplat/prod/src/cmd/bench-tracer/bench-tracer.c:36` | 非公開 | ファイルの大きさの上限 |
| `ETW_VIEWER_SESSION_NAME_MAX` | `ETW_VIEWER_SESSION_NAME_SIZE` | `128U` | `app/cplat/prod/src/cmd/etw-viewer/etw-viewer.h:9` | 非公開 | 容量 |
| `kInitialCapacity` | `kInitialWcharCount` | `MAX_PATH + 2U` | `app/cplat/test/src/libcplatTest/crt/tempDirTest/tempDirTest.cc:26` | テスト | 容量 [wchar_t] |
| `kTempNameLength` | `kTempNameWcharLen` | `3U + 16U + 4U` | `app/cplat/test/src/libcplatTest/crt/tempFileTest/tempFileTest.cc:30` | テスト | 長さ [wchar_t] |
| `kEnvironmentValueMax` | `kEnvironmentValueSize` | `256U` | `app/cplat/test/src/libcplatTest/locale/uiLanguageTest/uiLanguageTest.cc:32` | テスト | 容量 |
| `kSoftLimitBytes` | `kSoftLimitSize` | `8U * 1024U * 1024U` | `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:26` | テスト | バイト列 |
| `kHardLimitBytes` | `kHardLimitSize` | `64U * 1024U * 1024U` | `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:27` | テスト | バイト列 |
| `kLoweredSoftLimitBytes` | `kLoweredSoftLimitSize` | `2U * 1024U * 1024U` | `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:31` | テスト | バイト列 |
| `kConsumedStackBytes` | `kConsumedStackSize` | `8U * 1024U * 1024U` | `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:32` | テスト | バイト列 |
| `kStackChunkBytes` | `kStackChunkSize` | `64U * 1024U` | `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:33` | テスト | バイト列 |
| `kPageBytes` | `kPageSize` | `4096U` | `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:34` | テスト | バイト列 |
| `kLineWidth` | `kLineSize` | `160U` | `app/cplat/test/src/libcplatTest/string_catalog/filterTestSupport.h:42` | テスト | 容量 |
| `kLineWidth` | `kLineSize` | `64U` | `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterSlotTest.cc:30` | テスト | 容量 |

### porter の定数

Table: 改名する定数 (porter)

| 旧名 | 新名 | 値 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- | --- |
| `POTR_MAX_ADDR_LEN` | `POTR_ADDR_SIZE` | `64U` | `app/porter/prod/include/porter/porter_const.h:172` | 公開 | 容量 |
| `POTR_FLOW_PEER_READY_CACHE_SIZE` | `POTR_FLOW_PEER_READY_CACHE_COUNT` | `1024U` | `app/porter/prod/include_internal/porter/potr_flow_control.h:263` | 非公開 | 個数 |
| `POTR_PKT_SIZE_PAYLOAD_LEN` | `POTR_PKT_SIZE_PAYLOAD_SIZE` | `2U` | `app/porter/prod/include_internal/porter/protocol/packet.h:62` | 非公開 | 外部形式 |
| `POTR_SEND_BATCH_MAX_BYTES` | `POTR_SEND_BATCH_MAX_SIZE` | `65536U` | `app/porter/prod/include_internal/porter/thread/potr_send_thread.h:52` | 非公開 | バイト列の大きさの上限 |
| `POTR_TRACE_CONTEXT_BUF_SIZE` | `POTR_TRACE_CONTEXT_SIZE` | `256U` | `app/porter/prod/libsrc/porter/infra/potr_trace.c:42` | 非公開 | 容量 |
| `POTR_TRACE_MESSAGE_BUF_SIZE` | `POTR_TRACE_MESSAGE_SIZE` | `256U` | `app/porter/prod/libsrc/porter/infra/potr_trace.c:45` | 非公開 | 容量 |
| `CONFIG_REPORT_TRACE_TEXT_CAP` | `CONFIG_REPORT_TRACE_TEXT_SIZE` | `512U` | `app/porter/prod/libsrc/porter/protocol/config_report.c:19` | 非公開 | 容量 |
| `DTLS_RECORD_HDR_LEN` | `DTLS_RECORD_HDR_SIZE` | `13U` | `app/porter/prod/libsrc/porter/security/certificate.c:31` | 非公開 | 外部形式 |
| `POTR_AUTH_FAILURE_TEXT_MAX` | `POTR_AUTH_FAILURE_TEXT_SIZE` | `128U` | `app/porter/prod/libsrc/porter/security/potr_auth.c:25` | 非公開 | 容量 |
| `POTR_AUTH_PEM_LINE_CAP` | `POTR_AUTH_PEM_LINE_HEAD_MAX_LEN` | `128U` | `app/porter/prod/libsrc/porter/security/potr_auth.c:66` | 非公開 | 終端を置かない領域 |
| `POTR_AUTH_PEM_LABEL_MAX` | `POTR_AUTH_PEM_LABEL_MAX_LEN` | `64U` | `app/porter/prod/libsrc/porter/security/potr_auth.c:69` | 非公開 | 終端を置かない領域 |
| `kFormatValueBufBytes` | `kFormatValueSize` | `64U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:127` | 非公開 | 容量 |
| `kParamsBufBytes` | `kParamsSize` | `256U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:129` | 非公開 | 容量 |
| `kCheckpointSuffixBytes` | `kCheckpointSuffixSize` | `32U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:131` | 非公開 | 容量 |
| `kPayloadHeaderBytes` | `kPayloadHeaderSize` | `16U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:138` | 非公開 | 外部形式 |
| `kDefaultPayloadBytes` | `kDefaultPayloadSize` | `64U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:172` | 非公開 | バイト列 |
| `kP3DefaultBytes` | `kP3DefaultSize` | `5000U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:174` | 非公開 | バイト列 |
| `kP6DefaultBytes` | `kP6DefaultSize` | `1000U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:1227` | 非公開 | バイト列 |
| `kP7DefaultBytes` | `kP7DefaultSize` | `1000U` | `app/porter/prod/src/cmd/porter-bench/porter-bench.cc:1248` | 非公開 | バイト列 |
| `INPUT_MAX_BYTES` | `INPUT_MAX_SIZE` | `(POTR_MAX_MESSAGE_SIZE + 1024U)` | `app/porter/prod/src/cmd/porter-test/porter-test.c:92` | 非公開 | 容量の上限 |
| `PATH_STATE_ENTRY_MAX_BYTES` | `PATH_STATE_ENTRY_MAX_LEN` | `12U` | `app/porter/prod/src/cmd/porter-test/porter-test.c:131` | 非公開 | 長さの上限 |
| `TRACE_LEVEL_BUF_SIZE` | `TRACE_LEVEL_NAME_SIZE` | `16U` | `app/porter/prod/src/cmd/porter-test/porter-test.c:133` | 非公開 | 容量 |
| `TCPSERVER_EXE_PATH_UTF8_CAP` | `TCPSERVER_EXE_PATH_UTF8_SIZE` | `((size_t)32767U * 3U + 1U)` | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:65` | 非公開 | 容量 |
| `TCPSERVER_CMDLINE_WCHAR_MAX` | `TCPSERVER_CMDLINE_WCHAR_COUNT` | `32767U` | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:68` | 非公開 | 容量 [wchar_t] |
| `TCPSERVER_WORKER_ARGS_UTF8_CAP` | `TCPSERVER_WORKER_ARGS_UTF8_SIZE` | `((sizeof(" --worker ") - 1U) + (TCPSERVER_PIP...` | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:71` | 非公開 | 容量 |
| `TCPSERVER_CHILD_ARGS_UTF8_CAP` | `TCPSERVER_CHILD_ARGS_UTF8_SIZE` | `sizeof(" --child 18446744073709551615")` | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:76` | 非公開 | 容量 |
| `POTR_PACKET_PAYLOAD_LEN_OFFSET` | `POTR_PACKET_PAYLOAD_SIZE_OFFSET` | `30U` | `app/porter/prod/include_internal/porter/protocol/packet.h:37` | 非公開 | 外部形式 (欄のオフセット) |
| `POTR_PKT_OFF_PAYLOAD_LEN` | `POTR_PKT_OFF_PAYLOAD_SIZE` | `POTR_PACKET_PAYLOAD_LEN_OFFSET` | `app/porter/prod/include_internal/porter/protocol/packet.h:61` | 非公開 | 外部形式 (欄のオフセット) |

### struct-meta の定数

Table: 改名する定数 (struct-meta)

| 旧名 | 新名 | 値 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- | --- |
| `STRUCT_META_SCALAR_TEXT_BYTES` | `STRUCT_META_SCALAR_TEXT_SIZE` | `64U` | `app/struct-meta/prod/include_internal/struct_meta/meta/integer.h:18` | 非公開 | 容量 |
| `ARENA_CHUNK_BYTES` | `ARENA_CHUNK_SIZE` | `4096U` | `app/struct-meta/prod/libsrc/struct_meta/catalog/arena.c:18` | 非公開 | バイト列 |
| `STRUCT_META_INDEX_FIELD_NAME_BYTES` | `STRUCT_META_INDEX_FIELD_NAME_SIZE` | `64U` | `app/struct-meta/prod/libsrc/struct_meta/meta/index.c:41` | 非公開 | 容量 |
| `STRUCT_META_GEN_EMIT_PATH_BYTES` | `STRUCT_META_GEN_EMIT_PATH_SIZE` | `512U` | `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:43` | 非公開 | 容量 |
| `SAMPLE_CMD_LINE_BYTES` | `SAMPLE_CMD_LINE_SIZE` | `256U` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:68` | 非公開 | 容量 |
| `SAMPLE_CAT_BUFFER_BYTES` | `SAMPLE_CAT_CHUNK_SIZE` | `4096U` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:71` | 非公開 | バイト列 |

### string-catalog-sample の定数

Table: 改名する定数 (string-catalog-sample)

| 旧名 | 新名 | 値 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- | --- |
| `DECOMPILE_BUFFER_SIZE` | `DECOMPILE_LINE_SIZE` | `((size_t)CPLAT_STRING_CATALOG_FILTER_LINE_WID...` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_filter_file.c:24` | 非公開 | 容量 |
| `FILTER_SAMPLE_LINE_WIDTH` | `FILTER_SAMPLE_LINE_SIZE` | `256U` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:54` | 非公開 | 容量 |
| `FILTER_SAMPLE_PENDING_LINE_WIDTH` | `FILTER_SAMPLE_PENDING_LINE_SIZE` | `(CPLAT_TRACER_MESSAGE_MAX_BYTES + 32U)` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:91` | 非公開 | 容量 |
| `FILTER_SAMPLE_DUMMY_BUFFER_SIZE` | `FILTER_SAMPLE_DUMMY_IMAGE_SIZE` | `64U` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:108` | 非公開 | バイト列 |
| `FILTER_SAMPLE_MARKER_EXTRA_BYTES` | `FILTER_SAMPLE_MARKER_EXTRA_SIZE` | `2U` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:116` | 非公開 | 大きさ (終端 NUL を含む) |
| `TEXT_MAX` | `TEXT_SIZE` | `256U` | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:30` | 非公開 | 容量 |
| `kTornImageBytes` | `kTornImageSize` | `64U` | `app/string-catalog-sample/test/src/cmd/sampleFilterTest/sampleFilterShareTest.cc:654` | テスト | バイト列 |
| `kLineWidth` | `kLineSize` | `160U` | `app/string-catalog-sample/test/src/cmd/sampleFilterTest/sampleFilterTestSupport.h:46` | テスト | 容量 |
| `kLineWidth` | `kLineSize` | `160U` | `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc:59` | テスト | 容量 |

### process-orchestration-sample の定数

Table: 改名する定数 (process-orchestration-sample)

| 旧名 | 新名 | 値 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- | --- |
| `POS_ORCH_STACK_ECHO_BUF_SIZE` | `POS_ORCH_STACK_ECHO_SIZE` | `4096U` | `app/process-orchestration-sample/prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c:21` | 非公開 | バイト列 |
| `POS_CTL_ECHO_BUF_SIZE` | `POS_CTL_ECHO_SIZE` | `65536U` | `app/process-orchestration-sample/prod/src/cmd/orchestrator-ctl/main.c:27` | 非公開 | バイト列 |

### override-sample の定数

Table: 改名する定数 (override-sample)

| 旧名 | 新名 | 値 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- | --- |
| `SYM_LOADER_CONFIG_PATH_MAX` | `SYM_LOADER_CONFIG_PATH_SIZE` | `PLATFORM_LONG_PATH_UTF8_MAX` | `app/override-sample/prod/libsrc/base/sym_loader_libbase.h:44` | 非公開 | 容量 |

### 2 つの単位で使われている公開の定数

次の公開の定数は、`char` の配列と `wchar_t` の配列の両方の要素数に使われています。`_SIZE` は [byte] だけを表すため、`wchar_t` の側には、同じ値の `_WCHAR_COUNT` の定数を新設して使い分けます。値は変えません。

Table: 2 つの単位で使われている定数の使い分け

| 旧名 | `char` の配列に使う名前 | `wchar_t` の配列に使う名前 | `wchar_t` の使用箇所 |
| --- | --- | --- | --- |
| `PLATFORM_PATH_MAX` | `PLATFORM_PATH_SIZE` | `PLATFORM_PATH_WCHAR_COUNT` (公開、同じ値) | `app/override-sample/test/src/integration/overrideSampleIntegrationTest/overrideSampleIntegrationTest.cc:46`、`PLATFORM_LONG_PATH_WCHAR_COUNT` と大小を比べる `static_assert` 2 件 |
| `CPLAT_HOST_NAME_MAX` | `CPLAT_HOST_NAME_SIZE` | `HOST_NAME_WCHAR_COUNT` (`host.c` の中、同じ値) | `app/cplat/prod/libsrc/cplat/runtime/host.c:63` |
| `CPLAT_IPC_INTERNAL_RESOLVED_ADDR_MAX` | `CPLAT_IPC_INTERNAL_RESOLVED_ADDR_SIZE` | `kResolvedAddrWcharCount` (テストの中、同じ値) | `app/cplat/test/src/libcplat_ipcTest/ipcTransportPipeTest/ipcTransportPipeProtectionTest.cc:114` |

`PLATFORM_LONG_PATH_MAX` は、Windows で `wchar_t` の要素数としてだけ使われているため、`PLATFORM_LONG_PATH_WCHAR_COUNT` に改めます。

### 例外として改名しない定数

Table: 例外として改名しない定数

| 定数 | 値 | 定義場所 | 例外の理由 |
| --- | --- | --- | --- |
| `NAME_MAX` | `255` | `app/cplat/prod/libsrc/cplat/runtime/process.c:57` | OS の定数を `#ifndef` で補う定義 |
| `CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE` | `65536U` | `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_pipe_windows.c:32` | OS のパイプのバッファーの大きさ |
| `POTR_DEFAULT_WINDOW_SIZE` | `64U` | `app/porter/prod/include/porter/porter_const.h:122` | ウィンドウ サイズ |
| `POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE` | `4194304U` | `app/porter/prod/include/porter/porter_const.h:144` | OS のソケットの受信バッファーの大きさ |
| `POTR_CONFIG_GFIELD_UDP_RECEIVE_BUFFER_SIZE` | (列挙子) | `app/porter/prod/include_internal/porter/protocol/config_schema.h:84` | OS のソケットの受信バッファーの大きさを指す設定項目の番号 |
| `POTR_CONFIG_SFIELD_UDP_RECEIVE_BUFFER_SIZE` | (列挙子) | `app/porter/prod/include_internal/porter/protocol/config_schema.h:123` | OS のソケットの受信バッファーの大きさを指す設定項目の番号 |
| `POTR_MAX_WINDOW_SIZE` | `256U` | `app/porter/prod/include/porter/porter_const.h:179` | ウィンドウ サイズ |
| `POTR_MIN_WINDOW_SIZE` | `2U` | `app/porter/prod/libsrc/porter/api/potr_service_open.c:57` | ウィンドウ サイズ |
| `TCPSERVER_PIPE_BUF_SIZE` | `4096U` | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:82` | OS のパイプのバッファーの大きさ |

`ARGPARSER_USAGE_SHORT_NAME_WIDTH` (`app/cplat/prod/libsrc/cplat/argparser/argparser.c:47`) は、表示の桁数を表す定数です。`_WIDTH` のまま改名しません。コメントの単位は [桁] と書きます。

### 付録の作成の後に見つかった定数

機械検査で見つかった、上の表にない定数です。

Table: 付録の作成の後に見つかった定数の改名

| 旧名 | 新名 | 定義場所 | 範囲 | 分類 |
| --- | --- | --- | --- | --- |
| `GUID_TEXT_LENGTH` | `GUID_TEXT_LEN` | `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:42` | 非公開 | 長さ |
| `kPacketEstimateBytes` | `kPacketEstimateSize` | `app/porter/test/src/libporter/potrFlowControlTest/potrFlowControlN1WidthTest.cc:65` | テスト | バイト列の大きさ |
| `kBytes` | `kBytesField` | `app/struct-meta/test/src/bytesTest/bytesTest.cc:15` | テスト | 書式の記述子 (大きさではない) |
| `kHexBytes` | `kHexBytesField` | `app/struct-meta/test/src/bytesTest/bytesTest.cc:17` | テスト | 書式の記述子 (大きさではない) |
| `kScalarBytes` | `kScalarBytesField` | `app/struct-meta/test/src/bytesTest/bytesTest.cc:21` | テスト | 書式の記述子 (大きさではない) |
| `kReadBufferSize` | `kReadChunkSize` | `framework/testfw/libsrc/test_com/consoleUtf8.cc:26` | テスト | バイト列 |

## 付録 B: 新設する定数と書き換える宣言

要素数が式の文字配列の宣言 (製品コードと framework の 26 件) は、式を値とする定数を新設し、宣言を定数 1 個に書き換えます。値は変えません。  
テスト コードの同じ形の宣言 (15 件) は、名前付き定数を要素数に使う宣言だけを、同じ方法で書き換えます。対象は、機械検査の `array-size-expression` で確かめます。

Table: 要素数が式の宣言と新設する定数

| 場所 | 現状の宣言 | 新設する定数と定義 |
| --- | --- | --- |
| `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:34` | `char leafname[CPLAT_SYM_LOADER_NAME_MAX + sizeof("_extdef.jsonc")]` | `LIBBASE_LEAFNAME_SIZE (CPLAT_SYM_LOADER_NAME_SIZE + sizeof("_extdef.jsonc"))` |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:1320` | `char marker[FILTER_SAMPLE_LINE_WIDTH + FILTER_SAMPLE_MARKER_EXTRA_BYTES]` | `FILTER_SAMPLE_MARKER_SIZE (FILTER_SAMPLE_LINE_SIZE + FILTER_SAMPLE_MARKER_EXTRA_SIZE)` |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c:311` | `char suffix[(sizeof(size_t) * 3U) + 3U]` | `PATCH_INDEX_SUFFIX_SIZE ((sizeof(size_t) * 3U) + 3U)` |
| `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c:262` | `WCHAR computer[MAX_COMPUTERNAME_LENGTH + 1U]` | `ACCOUNT_LSA_COMPUTER_NAME_WCHAR_COUNT (MAX_COMPUTERNAME_LENGTH + 1U)` |
| `app/cplat/prod/libsrc/cplat/account/account_windows.c:175` | `WCHAR full_name[(ACCOUNT_WINDOWS_NAME_CHARS * 2U) + 1U]` | `ACCOUNT_WINDOWS_FULL_NAME_WCHAR_COUNT ((ACCOUNT_WINDOWS_NAME_WCHAR_COUNT * 2U) + 1U)` |
| `app/cplat/prod/libsrc/cplat/clock/clock_local_rules_linux.c:1044` | `char path[CLOCK_TZ_MAX_NAME_SIZE * 2U]` | `CLOCK_TZ_PATH_SIZE (CLOCK_TZ_MAX_NAME_SIZE * 2U)` |
| `app/cplat/prod/libsrc/cplat/crt/stdio_temp.c:83` | `char pfx_buf[(CPLAT_TEMP_PREFIX_MAX * CPLAT_UTF8_MAX_BYTES) + 1u]` | `CPLAT_TEMP_PREFIX_SIZE ((CPLAT_TEMP_PREFIX_MAX_CHAR_COUNT * CPLAT_UTF8_MAX_SIZE) + 1U)` |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:1128`、`1379` | `char token[CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U]` | `CPLAT_ELEVATED_PIPE_TOKEN_SIZE (CPLAT_ELEVATED_PIPE_TOKEN_MAX_LEN + 1U)` |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c:1650` | `char random_hex[(CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_BYTES * 2U) + 1U]` | `CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_HEX_SIZE ((CPLAT_ELEVATED_PIPE_TOKEN_RANDOM_SIZE * 2U) + 1U)` |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c:479` | `char lib_with_ext[CONFIGURED_NAME_LIMIT + (sizeof(k_module_ext) - 1u) + 1u]` | `LIB_WITH_EXT_SIZE (CONFIGURED_NAME_MAX_LEN + (sizeof(k_module_ext) - 1U) + 1U)` |
| `app/cplat/prod/libsrc/cplat/service/service_linux.c:378` | `char unit_content[CPLAT_SERVICE_EXEC_PATH_MAX + UNIT_CONTENT_EXTRA_BYTES]` | `UNIT_CONTENT_SIZE (CPLAT_SERVICE_EXEC_PATH_SIZE + UNIT_CONTENT_EXTRA_SIZE)` |
| `app/cplat/prod/libsrc/cplat/service/service_linux.c:384` | `char exec_start_line[CPLAT_SERVICE_EXEC_PATH_MAX + 512U]` | `EXEC_START_EXTRA_SIZE 512U` と `EXEC_START_LINE_SIZE (CPLAT_SERVICE_EXEC_PATH_SIZE + EXEC_START_EXTRA_SIZE)` |
| `app/cplat/prod/libsrc/cplat/service/service_windows.c:269` | `char bin_path[CPLAT_SERVICE_EXEC_PATH_MAX + SVC_BIN_PATH_EXTRA_BYTES]` | `SVC_BIN_PATH_SIZE (CPLAT_SERVICE_EXEC_PATH_SIZE + SVC_BIN_PATH_EXTRA_SIZE)` |
| `app/cplat/prod/libsrc/cplat/session/session_linux.c:493` | `char bus_path[SESSION_LINUX_RUNTIME_DIR_SIZE + 16U]` | `SESSION_LINUX_BUS_SUFFIX_SIZE 16U` と `SESSION_LINUX_BUS_PATH_SIZE (SESSION_LINUX_RUNTIME_DIR_SIZE + SESSION_LINUX_BUS_SUFFIX_SIZE)` |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c:119` | `char string_buffer[CPLAT_STRING_CATALOG_FILTER_LINE_WIDTH_MAX + STRING_CATALOG_FILTER_CONSTANT_ALIGNMENT]` | `FILTER_COMPILE_STRING_SIZE (CPLAT_STRING_CATALOG_FILTER_LINE_MAX_SIZE + STRING_CATALOG_FILTER_CONSTANT_ALIGNMENT)` |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c:524` | `char timestamp_text[TRACE_FILE_TS_LEN + 1]` | `TRACE_FILE_TS_SIZE (TRACE_FILE_TS_LEN + 1U)` |
| `app/cplat/prod/libsrc/cplat/win32/file_api.c:271` | `wchar_t wvolume[MAX_PATH + 1]` | `FILE_API_VOLUME_NAME_WCHAR_COUNT (MAX_PATH + 1U)` |
| `app/cplat/prod/libsrc/cplat/win32/file_api.c:272` | `wchar_t wfs[MAX_PATH + 1]` | `FILE_API_FILE_SYSTEM_NAME_WCHAR_COUNT (MAX_PATH + 1U)` |
| `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c:65` | `char sddl_text[CPLAT_ACCOUNT_ID_TEXT_SIZE + 64U]` | `IPC_SDDL_EXTRA_SIZE 64U` と `IPC_SDDL_TEXT_SIZE (CPLAT_ACCOUNT_ID_TEXT_SIZE + IPC_SDDL_EXTRA_SIZE)` |
| `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c:66` | `wchar_t sddl[CPLAT_ACCOUNT_ID_TEXT_SIZE + 64U]` | `IPC_SDDL_WCHAR_COUNT IPC_SDDL_TEXT_SIZE` (同じ値を `wchar_t` の要素数として使う) |
| `app/cplat/prod/src/cmd/bench-io/bench_report.c:358` | `char fs_name[MAX_PATH + 1]` | `BENCH_REPORT_FILE_SYSTEM_NAME_SIZE (MAX_PATH + 1U)` |
| `app/porter/prod/src/cmd/porter-test/porter-test.c:980` | `char buf[POTR_MAX_PAYLOAD + 1]` | `PAYLOAD_TEXT_SIZE (POTR_MAX_PAYLOAD + 1U)` |
| `app/porter/prod/src/cmd/porter-test/porter-test.c:1022` | `char states[POTR_MAX_PATH * PATH_STATE_ENTRY_MAX_BYTES + 1U]` | `PATH_STATES_SIZE ((POTR_MAX_PATH * PATH_STATE_ENTRY_MAX_LEN) + 1U)` |
| `framework/testfw/libsrc/test_com/processController_windows.cc:774` | `char msg[4096 - sizeof(DWORD)]` | `kPipeMessageTextSize = 4096U - sizeof(DWORD)` |
| `framework/testfw/libsrc/test_com/testPort_windows.cc:211` | `wchar_t dir[MAX_PATH + 1]` | `kTempDirWcharCount = MAX_PATH + 1U` |

26 件の宣言に対して、新設する定数は 28 個です (`elevated_process.c` の 2 件は 1 個を共用し、式の中の直値に名前を付ける定数を 3 個加えます)。  
このほかに、終端を置かない領域の容量の定数 4 個と、`wchar_t` の使い分けの定数 3 個を新設します。新設する定数は、合わせて 35 個です。

新設する定数の名前は、定義するファイルの中のほかの定数の接頭辞にそろえます。上の表の名前と違う接頭辞がファイルの中で使われている場合は、ファイルの側にそろえます。

## 付録 C: 改名する引数と構造体のメンバー

### 公開ヘッダー

公開ヘッダーの、大きさを表す引数と構造体のメンバーのうち、規則に合わない名前は次のとおりです。行は、この文書の作成時点の行番号です。

Table: 改名する公開の引数と構造体のメンバー

| ヘッダー | 旧名 | 新名 | 行 | 分類 |
| --- | --- | --- | --- | --- |
| `cplat/compress/compress.h` | `dst_len` | `dst_size` | 78、101 | 入力は書き込み先の容量、出力はバイト列の大きさ |
| `cplat/compress/compress.h` | `src_len` | `src_size` | 78、101 | バイト列の大きさ |
| `cplat/crt/file.h` | `len` | `size` | 175、198 | バイト列の大きさ (`cplat_file_write`、`cplat_file_read`) |
| `cplat/crt/stdio.h` (`cplat_line_buffer`) | `length` | `len` | 100 | 文字列の長さ |
| `cplat/crt/stdio.h` (`cplat_line_buffer`) | `capacity` | `size` | 101 | 容量 [byte] |
| `cplat/crt/stdio.h` (`cplat_line_buffer_read`) | `max_bytes` | `max_size` | 136 | 容量の上限 (終端 NUL を含む) |
| `cplat/crypto/crypto.h` | `dst_len` | `dst_size` | 90、119 | 入力は書き込み先の容量、出力はバイト列の大きさ |
| `cplat/crypto/crypto.h` | `src_len` | `src_size` | 90、119 | バイト列の大きさ |
| `cplat/crypto/crypto.h` | `aad_len` | `aad_size` | 92、121 | バイト列の大きさ |
| `cplat/crypto/crypto.h` | `passphrase_len` | `passphrase_size` | 145 | バイト列の大きさ (`const uint8_t *`) |
| `cplat/hashtable/hashtable.h` | `key_length` | `key_size` | 530、585、662、711、774、824、864、908、949、994、1342 | バイト列の大きさ (キーの有効な大きさ) |
| `cplat/hashtable/hashtable.h` | `key_length_out` | `key_size_out` | 1017 | バイト列の大きさ |
| `cplat/ipc/ipc.h` | `response_capacity` | `response_size` | 162、224、289 | 書き込み先の容量 [byte] |
| `cplat/mmap/mmap.h` | `length` | `size` | 134 | 領域の大きさ [byte] (`cplat_mmap_flush`) |
| `cplat/net/socket.h` | `len` | `size` | 96、452、474、494、515、540、561、805、823、892、918 | バイト列の大きさ (`cplat_socket_datagram` のメンバーと、送受信の関数) |
| `cplat/prompt/prompt.h` (`cplat_prompt_options`) | `input_initial_capacity` | `input_initial_size` | 176 | 容量 [byte] (終端 NUL を含む) |
| `cplat/prompt/prompt.h` (`cplat_prompt_options`) | `input_max_bytes` | `input_max_size` | 182 | 容量の上限 (終端 NUL を含む) |
| `cplat/runtime/memory_lock.h` | `stack_prefault_bytes` | `stack_prefault_size` | 58 | 大きさ [byte] |
| `cplat/runtime/stack_limit_linux.h` | `soft_limit_bytes_out` | `soft_limit_size_out` | 68、136 | 大きさ [byte] |
| `cplat/runtime/stack_limit_linux.h` | `hard_limit_bytes_out` | `hard_limit_size_out` | 69 | 大きさ [byte] |
| `cplat/runtime/sym_loader.h` | `fobj_length` | `fobj_count` | 157、175、224 | 配列の有効な要素の個数 |
| `cplat/string_catalog/filter.h` | `line_width` | `line_size` | 249、263、387、668 | 容量 [byte] (終端 NUL を含む)。フィルター オブジェクトのヘッダーの欄を含む |
| `cplat/trace/trace_file.h` | `max_bytes` | `max_size` | 134 | ファイルの大きさの上限 [byte] |
| `cplat/trace/tracer.h` | `max_bytes` | `max_size` | 978 | ファイルの大きさの上限 [byte] |
| `porter/porter_type.h` (`potr_recv_fn`)、`porter/porter_spec.h` | `len` | `size` | `porter_type.h` 465、`porter_spec.h` 88、244、368 | バイト列の大きさ |
| `porter/porter_type.h` (パケットのヘッダー) | `payload_len` | `payload_size` | 349 | 通信データの欄 (バイト列の大きさ)。欄の大きさとオフセットの定数も、付録 A のとおりに改める |
| `struct_meta/catalog/catalog.h` | `length` | `text_len` | 93 | 文字列の長さ |

27 種類、64 か所です (`porter` の `len` は 1 種類と数えています)。

関数の名前に旧名を含む公開関数は、引数に合わせて改名します。

Table: 改名する公開関数

| 旧名 | 新名 |
| --- | --- |
| `cplat_hashtable_add_with_key_length` | `cplat_hashtable_add_with_key_size` |
| `cplat_hashtable_upsert_with_key_length` | `cplat_hashtable_upsert_with_key_size` |
| `cplat_hashtable_insert_direct_with_key_length` | `cplat_hashtable_insert_direct_with_key_size` |
| `cplat_hashtable_update_with_key_length` | `cplat_hashtable_update_with_key_size` |
| `cplat_hashtable_find_value_ref_with_key_length` | `cplat_hashtable_find_value_ref_with_key_size` |
| `cplat_hashtable_find_value_copy_with_key_length` | `cplat_hashtable_find_value_copy_with_key_size` |
| `cplat_hashtable_find_recno_with_key_length` | `cplat_hashtable_find_recno_with_key_size` |
| `cplat_hashtable_find_timestamp_ref_with_key_length` | `cplat_hashtable_find_timestamp_ref_with_key_size` |
| `cplat_hashtable_find_timestamp_val_with_key_length` | `cplat_hashtable_find_timestamp_val_with_key_size` |
| `cplat_hashtable_find_generation_with_key_length` | `cplat_hashtable_find_generation_with_key_size` |
| `cplat_hashtable_delete_with_key_length` | `cplat_hashtable_delete_with_key_size` |

次の公開の名前は、規則に合うため改めません。

- `text_len` (`cplat/regex/regex.h`)、`message_len` (`process_orchestration/orchestrator.h`): 文字列の長さ
- `fields_capacity`、`matches_capacity`、`parts_capacity`、`diagnostic_capacity`、`warning_capacity`、`line_capacity`、`capacity` (`argparser.h`、`session.h`、`hashtable.h`)、`max_capacity`: 要素の個数
- `len` (`cplat/base/shared_lib_lifecycle.h` の関数の中の変数): 引数でも構造体のメンバーでもない

公開ヘッダーの宣言を改める場合は、定義、Doxygen の `@param`、mock (`mock_cplat`、testfw の mock)、機能仕様のシグネチャも同じ名前に改めます。

### 非公開の関数と構造体

非公開の関数 (static 関数、ライブラリ内共有関数、コマンド、テスト、mock) の引数と構造体のメンバーは、件数が多いため、件数、代表例、抽出の方法を示します。個々の新名は、公開ヘッダーと同じ分類の規則で決めます。

Table: 規則に合わない可能性のある非公開の名前の件数 (公開ヘッダーを除く)

| 範囲 | `len` または `_len` | `length` または `_length` | `_bytes` | `_width` |
| --- | --- | --- | --- | --- |
| cplat (製品) | 226 | 154 | 50 | 28 |
| cplat (テスト) | 147 | 87 | 36 | 12 |
| porter (製品) | 145 | 27 | 4 | 1 |
| porter (テスト) | 107 | 6 | 2 | 0 |
| struct-meta | 6 | 8 | 0 | 0 |
| string-catalog-sample | 0 | 0 | 0 | 9 |
| process-orchestration-sample | 8 | 0 | 0 | 0 |
| testfw | 27 | 25 | 0 | 0 |
| docsfw | 7 | 0 | 0 | 0 |
| 合計 | 673 | 307 | 92 | 50 |

- `length`、`_length`、`_bytes` の 399 か所は、すべて改名します。文字列の長さは `_len`、バイト列の大きさと [byte] の容量は `_size`、要素の個数は `_count` または `_capacity` に改めます。
- `len` と `_len` の 673 か所は、1 か所ずつ分類します。文字列の長さ (終端 NUL を含まない) はそのまま残し、バイト列の大きさ (`const void *` や `uint8_t *` と組になる引数、通信データの欄) は `_size` に改めます。
- `_width` の 50 か所のうち、条件式フィルターの `line_width` (42 か所) は `line_size` に改めます。表示の桁数を表す名前 (`time_width`、`separator_width` など) は残します。
- 多い名前は、`len` (359)、`key_length` (92)、`length` (99)、`max_bytes` (47)、`line_width` (42)、`text_len` (29)、`src_len` (29)、`dst_len` (28)、`fobj_length` (29)、`aad_len` (19)、`payload_len` (23)、`buffer_length` (16)、`recv_len` (15) です。
- 関数の中のローカル変数は、この仕様の改名の対象ではありません。引数や構造体のメンバーと同じ値を持つ変数は、同じ変更で名前をそろえることを勧めます。
- `framework/testfw` の 52 か所のうち、mock が OS や標準ライブラリの関数の宣言から写した引数の名前 (`mock_sys_mman.cc` の `length`、`mock_sys_socket.cc` と `mock_winsock.cc` の `len`、`mock_GetTempPathW.cc` の `buffer_length` など) は、「OS、標準ライブラリの宣言の写し」の例外として残します。mock 以外の testfw のコード (`test_com` など) は、規則どおりに改めます。

件数は、次の方法で数えています。第一者の C/C++ のファイルから、コメントの行を除き、型に続く引数またはメンバーの宣言を正規表現で拾います。ローカル変数の宣言の一部を含むため、件数は上限の目安です。

```bash
# ワークスペース ルートで実行する。公開ヘッダー (prod/include) と第三者の app を除く
{ git ls-files; git submodule foreach --quiet 'git ls-files | sed "s|^|$sm_path/|"'; } \
  | grep -E '\.(c|h|cc)$' \
  | grep -vE '^app/(cjson|lua|openssl|sqlite|zlib)/|/prod/include/' \
  | xargs grep -nE '(size_t|int|uint[0-9]+_t|unsigned|DWORD|ULONG|USHORT|long)[[:space:]]+\**([a-z0-9_]*_(length|bytes|width|len)(_out)?|length|len)[[:space:]]*[,);]' \
  | grep -vE ':[[:space:]]*(\*|//|/\*)'
```

移行の後は、機械検査の `param-suffix` で、`length`、`_length`、`_bytes` が残っていないことを確かめます (testfw の mock のディレクトリを除きます)。`_len` の分類の正しさは、機械では確かめられないため、レビューで確かめます。

## 付録 D: 要素数を割り算で求める箇所

`sizeof(a) / sizeof(a[0])` と `sizeof(リテラル) / sizeof(wchar_t)` の形の式がある行です。製品コードとテスト コードを合わせて、70 ファイル、263 行です。

Table: 要素数を割り算で求める箇所の件数

| 範囲 | ファイル | 行 |
| --- | --- | --- |
| cplat (製品) | 19 | 38 |
| cplat (テスト) | 33 | 174 |
| porter (製品) | 5 | 17 |
| porter (テスト) | 5 | 12 |
| string-catalog-sample (製品) | 4 | 16 |
| struct-meta (製品) | 2 | 3 |
| override-sample (製品) | 1 | 1 |
| override-sample (テスト) | 1 | 2 |
| 合計 | 70 | 263 |

`framework/testfw` と `framework/docsfw` に、この形の式はありません。

Table: 要素数を割り算で求める箇所の一覧

| ファイル | 行数 | 行 |
| --- | --- | --- |
| `app/override-sample/prod/libsrc/base/sym_loader_libbase.c` | 1 | 52 |
| `app/override-sample/test/src/integration/overrideSampleIntegrationTest/overrideSampleIntegrationTest.cc` | 2 | 48, 49 |
| `app/string-catalog-sample/prod/libsrc/samplecatalog/samplecatalog.c` | 2 | 36, 42 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_filter_warning.c` | 1 | 90 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | 12 | 232, 878, 888, 1474, 1536, 1668, 1674, 1966, 1985, 2116, 2152, 2204 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c` | 1 | 36 |
| `app/struct-meta/prod/libsrc/struct_meta/layout/layout.c` | 1 | 69 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | 2 | 515, 1220 |
| `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h` | 1 | 164 |
| `app/cplat/prod/libsrc/cplat/clock/clock_local_rules_linux.c` | 1 | 1484 |
| `app/cplat/prod/libsrc/cplat/crt/stdio.c` | 2 | 115, 191 |
| `app/cplat/prod/libsrc/cplat/crt/stdio_temp.c` | 1 | 227 |
| `app/cplat/prod/libsrc/cplat/crt/temp_file_windows.c` | 1 | 88 |
| `app/cplat/prod/libsrc/cplat/locale/ui_language.c` | 2 | 38, 209 |
| `app/cplat/prod/libsrc/cplat/prompt/prompt_edit.c` | 1 | 393 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | 11 | 137, 138, 1176, 1178, 1179, 1181, 1395, 1397, 1398, 1400, 1680 |
| `app/cplat/prod/libsrc/cplat/runtime/host.c` | 1 | 66 |
| `app/cplat/prod/libsrc/cplat/runtime/process.c` | 2 | 2620, 2680 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | 2 | 1328, 1337 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_image.c` | 1 | 1257 |
| `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_language.c` | 1 | 70 |
| `app/cplat/prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c` | 2 | 357, 442 |
| `app/cplat/prod/libsrc/cplat/win32/file_api.c` | 2 | 288, 289 |
| `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` | 1 | 1392 |
| `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` | 1 | 103 |
| `app/cplat/prod/src/cmd/pinned-prompt/pinned-prompt.c` | 1 | 171 |
| `app/cplat/prod/src/cmd/trace-cli/trace-cli.c` | 4 | 253, 492, 513, 1162 |
| `app/cplat/test/src/cmd/argparser-sampleTest/argparser-sampleTest.cc` | 9 | 31, 75, 91, 109, 125, 149, 173, 198, 223 |
| `app/cplat/test/src/cmd/bench-hashtableTest/bench-hashtableTest.cc` | 10 | 57, 81, 105, 129, 153, 179, 211, 236, 263, 283 |
| `app/cplat/test/src/cmd/bench-ioTest/bench-ioTest.cc` | 8 | 57, 81, 105, 131, 157, 185, 217, 246 |
| `app/cplat/test/src/cmd/bench-tracerTest/bench-tracerTest.cc` | 2 | 114, 154 |
| `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc` | 3 | 912, 936, 960 |
| `app/cplat/test/src/cmd/etw-viewerTest/etw-viewerTest.cc` | 5 | 373, 398, 423, 479, 536 |
| `app/cplat/test/src/cmd/eventlog-registerTest/eventlog-registerTest.cc` | 7 | 27, 51, 75, 109, 140, 164, 191 |
| `app/cplat/test/src/cmd/hashtable-required-sizeTest/hashtable-required-sizeTest.cc` | 6 | 26, 44, 61, 78, 102, 126 |
| `app/cplat/test/src/cmd/pinned-promptTest/pinned-promptTest.cc` | 3 | 47, 71, 95 |
| `app/cplat/test/src/cmd/show-ui-languageTest/show-ui-languageTest.cc` | 9 | 62, 84, 106, 127, 146, 165, 189, 213, 237 |
| `app/cplat/test/src/cmd/string-catalog-filter-required-sizeTest/string-catalog-filter-required-sizeTest.cc` | 3 | 25, 49, 73 |
| `app/cplat/test/src/cmd/trace-cliTest/trace-cliTest.cc` | 5 | 493, 522, 551, 591, 631 |
| `app/cplat/test/src/libcplatTest/argparser/argparserTest/argparserTest.cc` | 54 | 56, 912, 925, 1022, 1035, 1048, 1061, 1075, 1089, 1123, 1138, 1151, 1165, 1181, 1214, 1227, 1241, 1274, 1289, 1302, 1315, 1328, 1367, 1381, 1395, 1409, 1423, 1457, 1472, 1509, 1523, 1539, 1557, 1604, 1621, 1639, 1673, 1688, 1704, 1718, 1765, 1781, 1795, 1891, 1906, 1922, 1956, 1971, 2037, 2051, 3341, 3427, 4389, 4470 |
| `app/cplat/test/src/libcplatTest/console/consoleTest/consoleFailureTest.cc` | 7 | 26, 27, 610, 621, 646, 669, 671 |
| `app/cplat/test/src/libcplatTest/console/consoleTest/consoleWriteDiagTest.cc` | 4 | 26, 27, 64, 65 |
| `app/cplat/test/src/libcplatTest/crt/pathTest/pathConcatTest.cc` | 4 | 247, 258, 278, 281 |
| `app/cplat/test/src/libcplatTest/crt/stdioTempTest/stdioTempTestSupport.h` | 1 | 44 |
| `app/cplat/test/src/libcplatTest/crt/stringTest/stringTest.cc` | 1 | 779 |
| `app/cplat/test/src/libcplatTest/crt/tempDirTest/tempDirTest.cc` | 3 | 32, 45, 140 |
| `app/cplat/test/src/libcplatTest/crt/utf8Test/utf8Test.cc` | 3 | 45, 97, 158 |
| `app/cplat/test/src/libcplatTest/crt/wcharConvTest/wcharConvTest.cc` | 1 | 89 |
| `app/cplat/test/src/libcplatTest/locale/uiLanguageTest/uiLanguageTest.cc` | 3 | 29, 373, 425 |
| `app/cplat/test/src/libcplatTest/prompt/pinnedPromptTest/pinnedPromptTest.cc` | 3 | 2206, 2215, 2242 |
| `app/cplat/test/src/libcplatTest/prompt/promptTest/promptFailureTest.cc` | 1 | 24 |
| `app/cplat/test/src/libcplatTest/runtime/elevatedProcessTest/elevatedProcessTest.cc` | 3 | 411, 1593, 1686 |
| `app/cplat/test/src/libcplatTest/runtime/hostTest/hostTest.cc` | 1 | 193 |
| `app/cplat/test/src/libcplatTest/runtime/processTest/processTest.cc` | 2 | 3415, 6051 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogCatalogTest/stringCatalogCatalogTest.cc` | 2 | 38, 44 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterCategoryTest.cc` | 1 | 20 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterDescribeTest.cc` | 1 | 250 |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogRenderTest/stringCatalogRenderTest.cc` | 6 | 651, 663, 681, 694, 700, 708 |
| `app/cplat/test/src/libcplatTest/sync/atomicTest/atomicTestHelper.h` | 1 | 14 |
| `app/cplat/test/src/libcplatTest/trace/traceCommonTest/traceCommonTest.cc` | 2 | 331, 336 |
| `app/porter/prod/libsrc/porter/protocol/config_schema.c` | 6 | 254, 295, 302, 428, 444, 489 |
| `app/porter/prod/libsrc/porter/security/potr_auth.c` | 5 | 1031, 1112, 1180, 1224, 1275 |
| `app/porter/prod/src/cmd/porter-test/porter-test.c` | 1 | 1195 |
| `app/porter/prod/src/cmd/porter-trace-config/porter-trace-config.c` | 3 | 830, 839, 848 |
| `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c` | 2 | 523, 1316 |
| `app/porter/test/src/integration/tcpServerPreforkTest/tcpServerPreforkTest.cc` | 1 | 128 |
| `app/porter/test/src/libporter/configDecodeTest/configDecodeTest.cc` | 1 | 295 |
| `app/porter/test/src/libporter/potrFlowControlTest/potrFlowControlResolveTest.cc` | 3 | 757, 758, 759 |
| `app/porter/test/src/libporter/potrServiceSendTest/potrServiceSendTest.cc` | 1 | 46 |
| `app/porter/test/src/libporter/receiverReportTest/receiverReportTest.cc` | 6 | 1314, 1315, 2186, 2187, 3228, 3229 |

一覧は、次の方法で集めています。移行の後は、機械検査の `countof-idiom` で 0 件であることを確かめます。

```bash
# ワークスペース ルートで実行する
{ git ls-files; git submodule foreach --quiet 'git ls-files | sed "s|^|$sm_path/|"'; } \
  | grep -E '\.(c|h|cc)$' \
  | grep -vE '^app/(cjson|lua|openssl|sqlite|zlib)/' \
  | xargs grep -nE 'sizeof[^;]*/[[:space:]]*sizeof' \
  | grep -vE ':[[:space:]]*(\*|//|/\*)'
```

このコマンドは、対象外の 7 行 (切り上げの割り算と上限の検査) も出力します。
