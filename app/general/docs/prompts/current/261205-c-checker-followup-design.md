<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-05 12:41:27 JST
最終更新エージェント: claude code (Fable 5.2) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-c-checker-followup-overview.md` (全体管理文書)、`261205-c-checker-followup-discussion.md` (検討用 Markdown)、`261205-c-checker-followup-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 C チェッカーの残課題対策 最終仕様

ファイル名: `261205-c-checker-followup-design.md`

## 目的

C ソースの検査と並べ替えに使う 3 つのスクリプトについて、検出の漏れと誤った移動を直します。

- `reorder_c_topdown.py` が、関数定義を生成するマクロ呼び出しを、関数定義より前へ移さないようにします。
- 関数定義と関数定義以外の要素が混在する部分的な条件付きコンパイルの分岐を、規範で避けると定め、編集時の検査で検出します。
- 並べ替えツールの停止のメッセージを、日本語技術文書の文章規範に合う表記にします。
- `check_c_blank_lines.py` が、閉じ波括弧と `else` の間のコメントを、間に空行がある場合も検出するようにします。

利用者は、`app/*/prod/` の C ソースを作成・編集する担当者とエージェントです。

## 対象と範囲

### 対象

| 項目 | 対象のスクリプト | 内容 |
| --- | --- | --- |
| 項目 1 | `reorder_c_topdown.py` | 関数定義の間のマクロ呼び出しでの停止 |
| 項目 2 | `reorder_c_topdown.py` | 等価性の検証 (`--verify`) での、マクロ呼び出しと関数定義の前後関係の検査 |
| 項目 3 | `check_c_topdown.py`、`reorder_c_topdown.py`、規範 | 混在する部分的な分岐の規範化と、警告での検出 |
| 項目 4 | `check_c_topdown.py` (移動後の判定) | 混在のメッセージの表示名の前の空白 |
| 項目 5 | `check_c_blank_lines.py` | 空行を挟む `comment-before-else` の検出 |

### 対象外

- チェッカーを実行する運用 (編集時の実行の発火、`make` や CI への組み込み、移行前のファイルの扱い) は対象外です。規範の「実施の規則」は変更しません。
- マクロを展開して、マクロが生成する要素の種類を判定する処理は実装しません。
- 既存の C ソースの変更は含みません。現時点で、この仕様による新しい指摘は、規範の対象のソースには生じません (「仕様」の各項目の「既存のソースへの影響」を参照)。
- 外部 OSS とビルド生成物のソースは、規範の対象外のため変更しません。

### 現状 (2026-12-05、ルート 5b6312c5 の作業ツリーで確認)

- `check_c_topdown.py` の全対象は 278 ファイルで、エラー 0 件、警告 0 件です (引数なしの実行で確認)。
- scanner (`check_c_topdown.scan`) が、最初の関数定義より後ろでマクロ呼び出しの要素として区切る行を持つファイルは、次の 2 つです (`scan` の結果を読み取って確認)。
    - `app/cplat/prod/libsrc/cplat/clock/local_time.c`: 186〜191 行目の `CLOCK_LOCAL_CIVIL_GETTER` と、219〜221 行目の `CLOCK_LOCAL_RESOLVED_GETTER` です。関数定義を生成するマクロです。直後に `#undef` (193 行目、223 行目) があります。
    - `app/cjson/prod/libsrc/cjson/jsonc/cJSON_JSONC.c`: 92 行目の `CJSON_PUBLIC(cJSON *)` です。次の行の関数名と合わせて関数の宣言部を構成する行で、関数定義を生成するマクロではありません。scanner は、この行を 93 行目の関数定義とは別の要素として区切ります。
- どちらの要素も、`reorder_c_topdown.py` の `classify` が `variable` の区分にします (`is_variable` が真を返すため)。
- 混在の判定 (`mixed_partial_groups`、`mixed_group_message`、`other_elements`、`element_label`) と、変数の判定 (`is_variable`) は、`reorder_c_topdown.py` にあります。`reorder_c_topdown.py` は `check_c_topdown` を `topdown` の名前で import しています。
- `check_c_topdown.py` の指摘の書式は `{パス}:{行}: {レベル}: [{種別}] {メッセージ}` です (`Finding.format`)。

## 仕様

### 項目 1: 関数定義の間のマクロ呼び出しでの停止

対象は `reorder_c_topdown.py` の並べ替えです。

- 「マクロ呼び出しの要素」は、scanner が名前のない宣言として区切った要素のうち、コメントを除いた文字列の全体が `check_c_topdown.MACRO_INVOCATION_RE` に一致するものです。混在のメッセージの表示名「マクロ呼び出し」と同じ判定を使います。
- 並べ替える範囲 (ファイル全体、またはファイル全体を囲む条件の各区間) の中で、最初の関数定義より後ろにマクロ呼び出しの要素がある場合は、`Unsupported` を送出して停止します。ファイルは変更しません。
- 停止の理由は、次の書式にします。既存の `#pragma` や `#undef` の停止と同じく、`<パス>: 自動で並べ替えられません: <理由>` の形で表示し、終了コード 1 を返します。

  ```text
  local_time.c: 自動で並べ替えられません: 186 行目のマクロ呼び出しが関数定義の間にあります
  ```

- 判定は、既存の「関数定義の間の前処理指令」の判定と同じ走査 (`Reorderer.reorder_region` の、最初の関数定義より後ろの単位の走査) で行います。同じ範囲に複数の停止の理由がある場合は、ファイルの中で先に現れた要素の理由を表示します。
- 最初の関数定義より前にあるマクロ呼び出しの要素は、これまでどおり関数定義以外の要素として扱い、位置を変えません。
- トップ ダウンの順に適合しているファイルは、これまでどおり並べ替えの対象にならず、マクロ呼び出しがあっても停止しません。

> [!NOTE]
> マクロを展開しない解析では、マクロが関数定義を生成するかどうかを確定できません。このため、関数を生成しないマクロ呼び出しでも停止します。`cJSON_JSONC.c` の `CJSON_PUBLIC(cJSON *)` のように、関数の宣言部の 1 行目だけをマクロで書く形も、停止の対象です。その場合は、手作業で並べ替え、`--verify` で等価性を検証します。

既存のソースへの影響: 全対象 278 ファイルは `check_c_topdown.py` の指摘が 0 件で、並べ替えの対象になりません。動作が変わるのは、関数定義の間にマクロ呼び出しがあるファイルに、今後トップ ダウンの順の違反が入った場合です。

### 項目 2: 等価性の検証でのマクロ呼び出しの前後関係

対象は `reorder_c_topdown.py` の `verify_texts` (`--verify`、および `--in-place` の書き込み前の検証) です。

- 既存の検査に、次の検査を加えます。検査の単位は、既存の順序の検査と同じです (ファイル全体と、ファイル全体を囲む条件の各区間)。
- 改修前に、検査の単位の最初の関数定義より後ろにあったマクロ呼び出しの要素について、同じ単位の各関数定義との前後関係を、改修前後で比べます。前後関係が 1 つでも変わっている場合は、不合格にします。
- 改修前後の要素の対応付けは、既存の検査と同じです (前処理の条件とトークン列が同じ要素同士を、出現順に 1 対 1 で対応付けます)。
- 問題の説明は、次の書式にします。

  ```text
  改修前の 186 行目のマクロ呼び出しが、改修後に関数定義との前後関係を変えています: CLOCK_LOCAL_CIVIL_GETTER ( cplat_local_time_get_year , year , int )
  ```

- 最初の関数定義より前にあったマクロ呼び出しの要素は、既存の検査 (関数定義より後ろへ移っていないこと) の対象のままです。

> [!NOTE]
> 手作業でマクロ呼び出しの位置を意図して変える場合に、この検査だけを外す手段は設けません。その場合は、差分の目視で確かめます。

### 項目 3: 混在する部分的な分岐の規範化と検出

#### 規範

`app/general/docs/coding-guideline.md` の「関数の記載順と前方宣言」の「条件付きコンパイル」に、次の趣旨の項目を加えます。

- 関数定義を含む部分的な分岐 (ファイルの一部だけを囲む `#if` から `#endif` まで) には、関数定義以外の要素 (`#include`、`#define`、`#undef`、`#pragma`、型の定義、静的表明、変数、プロトタイプ宣言、マクロ呼び出しなど) を、入れ子の分岐の中を含めて置きません。関数定義以外の要素は、同じ条件の別の分岐に分けて、関数定義より前に置きます。
- ファイル全体を 1 つの条件で囲む分岐は、この項目の対象にしません。

#### 検出

`check_c_topdown.py` の `check_text` に、次の検出種別を加えます。

| 種別 | 判定基準 | レベル |
| --- | --- | --- |
| `mixed-partial-group` | 関数定義を含む部分的な分岐に、関数定義以外の要素が、入れ子の分岐の中を含めて 1 つもない | `warning` |

- 判定の範囲は、`reorder_c_topdown.py` の現在の `mixed_partial_groups` と同じです。関数定義を含む要素が 1 つの分岐だけである並びでは、その分岐を「ファイル全体を囲む条件」とみなして各区間の内側を調べ、それ以外の並びでは、関数定義を含む分岐を 1 つずつ判定します。
- 指摘は、混在する分岐 1 つにつき 1 件です。行番号は、分岐の先頭の指令 (`#if`、`#ifdef`、`#ifndef`) の行です。
- メッセージは、`reorder_c_topdown.py` の混在の停止のメッセージと同じ文字列です (表示名の表記は項目 4)。

  ```text
  sample.c:4: warning: [mixed-partial-group] 4 行目の条件付きコンパイルの分岐に、関数定義と関数定義以外の要素が混在しています (5 行目の #include)
  ```

- 終了コードは変えません (エラーが 1 件以上あれば 1、警告だけなら 0)。規範の「実施の規則」がエラーと警告を 0 件にすると定めているため、編集したファイルでは解消の対象になります。
- 解析できないファイルは、これまでどおり `parse-error` だけを報告します。

#### 判定の共有

- 混在の判定と、その判定が使う関数 (`other_elements`、`element_label`、`mixed_group_message`、`is_variable`、および分岐の木をたどって混在する分岐を列挙する処理) を、`reorder_c_topdown.py` から `check_c_topdown.py` へ移します。`check_c_topdown.py` は `reorder_c_topdown.py` を import しません。
- `check_c_topdown.py` には、分岐の木と `Source` から、混在する分岐の行番号とメッセージの組を出現順に返す関数を置きます。`check_text` と `reorder_c_topdown.py` の両方が、この関数を使います。
- `reorder_c_topdown.py` は、移した関数を `topdown` 経由で使います。`reorder_c_topdown.mixed_partial_groups(text)` は、メッセージの一覧を返す現在のインターフェイスのまま残します (解析できない場合に `Unsupported` を送出する動作を含みます)。
- `reorder_c_topdown.py` の並べ替えの時点の停止 (`make_units` の中での `mixed_group_message` による停止) は変えません。

#### 並べ替えの要否の判定

`Reorderer.run` は、`check_text` の指摘が 1 件もないファイルを並べ替えずに返します。`mixed-partial-group` の追加で、この動作を変えません。

- 並べ替えの要否は、`mixed-partial-group` を除いた指摘の有無で判定します。
- トップ ダウンの順に適合していて混在だけがあるファイルは、これまでどおり変更なし (終了コード 0) として扱います。混在は、`check_c_topdown.py` の警告で知らせます。

既存のソースへの影響: 全対象 278 ファイルの混在は 0 件です (検討の時点で `mixed_partial_groups` を全ファイルへ実行して確認)。新しい警告は生じません。

### 項目 4: 混在のメッセージの表示名の前の空白

- 混在のメッセージで要素を列挙する部分は、表示名が `#` で始まる場合だけ、「行目の」と表示名の間に半角空白を入れます。それ以外の表示名 (`プロトタイプ宣言`、`マクロ呼び出し`、`変数`、`型の定義または静的表明`) の前には、空白を入れません。

  ```text
  5 行目の #include、290 行目の変数、300 行目のプロトタイプ宣言
  ```

- 列挙の件数の上限 (5 件) と「ほか N 件」の表記、メッセージのほかの部分は変えません。
- この表記は、並べ替えツールの停止のメッセージと、項目 3 の `mixed-partial-group` のメッセージの両方に適用されます。

### 項目 5: 空行を挟む comment-before-else の検出

対象は `check_c_blank_lines.py` の `find_gaps` です。

- 閉じ波括弧だけの行と `else` で始まる行の間に、空行とコメントの行だけがあり、コメントが 1 つ以上ある場合は、`comment-before-else` を報告します。閉じ波括弧とコメントの間、コメント同士の間、コメントと `else` の間の空行の有無は問いません。
- 報告は、`else` 1 つにつき 1 件です。報告する行は、閉じ波括弧と `else` の間の最初のコメントの開始行です。
- 閉じ波括弧の直後にコメントが続く場合 (空行を挟まない場合) の報告は、これまでと同じです。
- `comment-before-else` は、これまでどおり `--fix` で直さない種別です (`NO_FIX_KINDS`)。
- 規範の記載 (閉じ波括弧と `else` の間にはコメントを置かない) は変えません。

  ```c
      if (a)
      {
          g();
      }

      /* else 側の説明 */    /* この行を comment-before-else として報告する */
      else
      {
          g();
      }
  ```

既存のソースへの影響: 検出の条件を一時的なスクリプトで再現し、`app/*/prod` の `.c`、`.h`、`.cc` の 794 ファイルを走査しました。新しく該当する箇所は 25 件で、すべて外部 OSS のソースです (`app/sqlite/prod/libsrc/sqlite3/sqlite3.c` に 21 件、`app/zlib/prod/libsrc/zlib/gzread.c` に 4 件)。外部 OSS は「処理を区切る空行」の規範の対象外のため、対応は不要です。規範の対象のソースに、新しい指摘は生じません。

## 書き込み先のファイル

すべてルートのリポジトリのファイルです。サブモジュールへの書き込みはありません。

| ファイル | 変更の内容 | 項目 |
| --- | --- | --- |
| `app/general/bin/check_c_topdown.py` | 混在の判定と `is_variable` の受け入れ、`mixed-partial-group` の検出、冒頭の説明の「検出する種別」の更新 | 3、4 |
| `app/general/bin/reorder_c_topdown.py` | マクロ呼び出しでの停止、等価性の検証の検査の追加、混在の判定の移動に伴う参照の変更、並べ替えの要否の判定、冒頭の説明の更新 | 1、2、3 |
| `app/general/bin/check_c_blank_lines.py` | 空行を挟む `comment-before-else` の検出、冒頭の説明の種別の説明の更新 | 5 |
| `app/general/bin_test/test_check_c_topdown.py` | `mixed-partial-group` のテストの追加 | 3、4 |
| `app/general/bin_test/test_reorder_c_topdown.py` | マクロ呼び出しでの停止と等価性の検証のテストの追加、表示名の期待値の更新 (645 行目の `6 行目の プロトタイプ宣言`) | 1、2、4 |
| `app/general/bin_test/test_check_c_blank_lines.py` | 空行を挟む例のテストの追加 | 5 |
| `app/general/docs/coding-guideline.md` | 「関数の記載順と前方宣言」の「条件付きコンパイル」と「検証」、「処理を区切る空行」の「検証」の表 (「知見の反映計画」を参照) | 1、2、3、5 |

検討文書の更新先は、次のとおりです。

- `app/general/docs/prompts/current/261205-c-checker-followup-overview.md` (作業 WBS、反映と検証の記録)
- `app/general/docs/prompts/current/261128-reorder-topdown-conditional-blocks-backlog.md` (BL-003、BL-004、BL-008 の状態と経緯)
- `app/general/docs/prompts/current/261205-blank-line-migration-backlog.md` (BL-001 の状態と経緯。案件 261205-blank-line-migration の第 3 ゲートの後に更新します。この案件の整理で課題 ID が変わった場合は、変更後の ID に合わせます)

### 追加する単体テスト

| テストのファイル | 確かめる内容 |
| --- | --- |
| `test_reorder_c_topdown.py` | 最初の関数定義より後ろにマクロ呼び出しがあり、並べ替えが必要なファイルで、`Unsupported` を送出し、理由に行番号と「マクロ呼び出しが関数定義の間にあります」を含む |
| `test_reorder_c_topdown.py` | 最初の関数定義より前にだけマクロ呼び出しがあるファイルは、これまでどおり並べ替える |
| `test_reorder_c_topdown.py` | マクロ呼び出しがあり、トップ ダウンの順に適合しているファイルは、変更なしで返す |
| `test_reorder_c_topdown.py` | `main` 経由で、マクロ呼び出しでの停止の際にファイルが変わらず、終了コードが 1 である |
| `test_reorder_c_topdown.py` | 等価性の検証で、関数定義の間にあったマクロ呼び出しを関数定義より前へ移した場合と、別の関数定義の後ろへ移した場合を不合格にする |
| `test_reorder_c_topdown.py` | 等価性の検証で、マクロ呼び出しと関数定義の前後関係を変えない変更 (前方プロトタイプ宣言の追加など) を合格にする |
| `test_reorder_c_topdown.py` | 混在のメッセージが、指令の表示名の前に空白を入れ、日本語の表示名の前に空白を入れない |
| `test_reorder_c_topdown.py` | トップ ダウンの順に適合していて混在だけがあるファイルを、変更なしで返す |
| `test_check_c_topdown.py` | 混在する部分的な分岐を、分岐の先頭の行の `warning` の `mixed-partial-group` として報告する |
| `test_check_c_topdown.py` | 関数定義だけを含む部分的な分岐と、ファイル全体を囲む分岐を報告しない |
| `test_check_c_topdown.py` | 入れ子の分岐の中の関数定義以外の要素を、外側の分岐の混在として報告する |
| `test_check_c_topdown.py` | `main` 経由で、警告だけの場合の終了コードが 0 で、出力が `[mixed-partial-group]` を含む |
| `test_check_c_blank_lines.py` | 閉じ波括弧、空行、コメント、`else` の並びを、コメントの行の `comment-before-else` として報告し、`--fix` で変更しない |
| `test_check_c_blank_lines.py` | 閉じ波括弧と `else` の間にコメントが複数あり、空行を挟む場合に、最初のコメントの行だけを 1 件報告する |
| `test_check_c_blank_lines.py` | 閉じ波括弧の後に空行とコメントがあり、次の行が `else` でない場合は、`comment-before-else` を報告しない |

既存のテストは、表示名の期待値 (1 か所) を除いて、変更せずに合格する状態を保ちます。

## 並行する案件との関係とコミットの順序

### 着手の前提

- 進行中の案件 261205-makefw-windows-long-path と 261205-blank-line-migration の完了とコミットの後に着手します。
- 項目 5 は、案件 261205-blank-line-migration の第 3 ゲートの後に着手します。項目 1 から 4 と項目 5 は、書き込むファイルが重ならないため、項目 5 だけを後のコミットに分けられます。

### ファイルの重なり

| ファイル | 重なる案件 | 扱い |
| --- | --- | --- |
| `app/general/docs/coding-guideline.md` | 261205-checker-run-workflow (「実施の規則」と Doxygen の句読点の節) | 節は別です。同じファイルのため、書き込みを直列にします。この案件を先に、261205-checker-run-workflow を後にコミットします |
| `app/general/bin/check_c_topdown.py`、`reorder_c_topdown.py`、`check_c_blank_lines.py`、`app/general/bin_test/test_reorder_c_topdown.py`、`test_check_c_blank_lines.py` | なし | この案件だけが変更します。261205-makefw-windows-long-path が追加する `app/general/bin/check-utf8-bom.py` とは別のファイルです |
| `app/general/bin_test/test_check_c_topdown.py` | 261205-test-hang-and-bin-test-skip (シンボリック リンクを作れない場合のスキップの理由の 1 行) | この案件はテストの追加で、相手は既存のスキップの 1 行の変更です。同じファイルのため、書き込みを直列にします。順序は問いません |

- サブモジュール (`app/cplat`、`framework/testfw` など) への書き込みはないため、cplat と testfw に書き込む案件との間に、コミットの順序の制約はありません。
- 現状の行番号 (`local_time.c` の 186 行目など) は、cplat に書き込む案件のコミットで変わる場合があります。この案件の単体テストは、テストの中に書いた入力だけを使い、実在のソースの行番号に依存させません。
- 項目 3 の検出の追加の後に、ほかの案件が `app/*/prod/` の `.c` へ混在する部分的な分岐を加えた場合は、その案件の編集時の検査で `mixed-partial-group` の警告が出ます。解消は、その `.c` を編集する案件が行います。

### コミットの単位

1. 項目 1 から 4 (スクリプト、単体テスト、規範の「関数の記載順と前方宣言」) を 1 つのコミットにします。
2. 項目 5 (スクリプト、単体テスト、規範の「処理を区切る空行」の表) を別のコミットにします。

## 知見の反映計画

| 反映先 | 反映する内容 |
| --- | --- |
| `coding-guideline.md` の「関数の記載順と前方宣言」の「条件付きコンパイル」 | 関数定義を含む部分的な分岐に関数定義以外の要素を置かないこと、ファイル全体を囲む分岐は対象にしないこと |
| 同「検証」の表「check_c_topdown.py の検査項目」 | `mixed-partial-group` の行 (判定基準、レベル `warning`) |
| 同「検証」の並べ替えツールの説明 | 自動で並べ替えられない構造の例に「関数定義の間のマクロ呼び出し」を加える |
| 同「検証」の等価性の検証の条件 | 「改修前に関数定義の間にあったマクロ呼び出しが、改修後も関数定義との前後関係を変えていない」を加える |
| `coding-guideline.md` の「処理を区切る空行」の「検証」の表 | `comment-before-else` の検出内容に、間に空行がある場合を含むことを加える |
| `check_c_topdown.py` の冒頭の説明 | 「検出する種別」に `mixed-partial-group (warning)` を加え、混在の判定を `reorder_c_topdown.py` と共有することを記載する |
| `reorder_c_topdown.py` の冒頭の説明 | 並べ替えの説明に、関数定義の間のマクロ呼び出しで停止することを加える。等価性の検証の一覧に、マクロ呼び出しの前後関係の条件を加える |
| `check_c_blank_lines.py` の冒頭の説明 | `comment-before-else` の説明に、間に空行がある場合を含むことを加える |
| マクロ呼び出しでの停止の判定の箇所のコメント | マクロを展開せずには生成物を確定できないため、停止すること |

停止のメッセージの表記の変更は、正本文書に書式の記載がないため、反映先はスクリプトと単体テストだけです。

## 受入条件

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | 最初の関数定義より後ろにマクロ呼び出しがあり、並べ替えが必要なファイルで、`reorder_c_topdown.py` がファイルを変更せずに停止し、終了コード 1 と、行番号を含む理由を表示する | Linux の局所テスト (`test_reorder_c_topdown.py` の追加分) |
| AC-02 | 関数定義より前にだけマクロ呼び出しがあるファイルと、トップ ダウンの順に適合しているファイルで、`reorder_c_topdown.py` の動作が変わらない | Linux の局所テスト (同上、および既存のテストが変更なしで合格) |
| AC-03 | `--verify` が、関数定義の間にあったマクロ呼び出しと関数定義の前後関係が変わった場合を不合格にし、変わらない場合を合格にする | Linux の局所テスト (`test_reorder_c_topdown.py` の追加分) |
| AC-04 | `check_c_topdown.py` が、混在する部分的な分岐を `warning` の `mixed-partial-group` として報告し、警告だけの場合の終了コードが 0 である | Linux の局所テスト (`test_check_c_topdown.py` の追加分) |
| AC-05 | `check_c_topdown.py` が `reorder_c_topdown.py` を import せず、`reorder_c_topdown.mixed_partial_groups` が同じ判定の結果を返す | Linux の局所テスト (既存の `MixedPartialGroupsTest` が合格)、および差分の確認 |
| AC-06 | 混在のメッセージが、`#` で始まる表示名の前にだけ空白を入れる | Linux の局所テスト (`test_reorder_c_topdown.py` の期待値) |
| AC-07 | `check_c_blank_lines.py` が、閉じ波括弧、空行、コメント、`else` の並びを `comment-before-else` として 1 件報告し、`--fix` で変更しない | Linux の局所テスト (`test_check_c_blank_lines.py` の追加分) |
| AC-08 | `check_c_topdown.py` の全対象への実行 (引数なし) で、エラー 0 件、警告 0 件である。変更の前後で対象のファイル数が変わらない | Linux の局所確認 (変更の前後に実行して比べる) |
| AC-09 | `check_c_blank_lines.py` を `app/*/prod` の各ディレクトリへ実行した結果を変更の前後で比べ、増えた指摘が `comment-before-else` だけで、規範の対象のソース (外部 OSS とビルド生成物を除く) に増えた指摘がない | Linux の局所確認 (変更の前後の出力の差分) |
| AC-10 | `coding-guideline.md` が、「知見の反映計画」の内容を含み、`text_style_jp.py --dry-run` の指摘が 0 件である | Linux の局所確認 |
| AC-11 | `app/general/bin_test/` の全テストが、Linux と Windows で合格する | Linux の局所テスト (`make bin-test`)、CI (Linux の各ジョブと Windows のジョブの `make bin-test`) |

- Windows 側のセッションへの依頼は不要です。対象は Python のスクリプトと文書だけで、OS に依存する処理を加えないためです。Windows での確認は、AC-11 の CI で行います。
- コンパイルの対象のソースを変更しないため、app のビルドと C/C++ の単体テストは実施しません。

## 未確認の事項

- 項目 5 の既存のソースへの影響 (25 件、すべて外部 OSS) は、検出の条件を再現した一時的なスクリプトによる走査の結果です。実装したチェッカーでの件数は、AC-09 で確かめます。
- AC-09 の変更前の指摘の件数は、案件 261205-blank-line-migration の完了で変わるため、着手の時点で取り直します。
- 案件 261205-blank-line-migration の残課題一覧の整理で、対策元の課題 ID (現在は BL-001) や内容が変わるかどうかは、同案件の第 3 ゲートの後に確かめます。
