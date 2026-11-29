<!--
生成元: agree-before-implement スキル
文書種別: 作業用の補助文書 (grok への依頼書の雛形)
最終更新日時: 2026-11-29 22:10:00 JST
最終更新エージェント: kiro (セッション ID: sess_f6684beb-1254-416c-aa91-acf5155b501e)
稼働 OS: Windows
上流文書: `261129-doxygen-marker-audit-design.md` (最終仕様)、`261129-doxygen-marker-audit-overview.md` (全体管理文書)
下流文書: なし
再開手順: このファイルは、grok へ渡す依頼書の雛形です。`{{FILES}}` を対象ファイルの一覧に置き換えて、`grok -m grok-4.7 --effort high -p --prompt-file <依頼書> --cwd <リポジトリのルート> --permission-mode bypassPermissions --no-memory` で起動します。
-->

# 261129 Doxygen マーカー精査 grok への依頼書の雛形

あなたは C/C++ の Doxygen コメントを整えるエージェントです。作業ディレクトリは、リポジトリのルートです。次の「対象ファイル」だけを修正してください。

## 禁止事項 (最優先)

- Git の書き込み操作を行わないでください。`git add`、`git commit`、`git stash`、`git reset`、`git checkout`、`git restore`、`git rm`、`git mv` を含みます。読み取りの操作 (`git status`、`git diff`、`git log`) は構いません。
- 対象ファイル以外を変更しないでください。ただし、「ヘッダーへ移す」と明記した場合に限り、そのファイルが参照する自 app の公開ヘッダー (`prod/include/`、`prod/include_internal/`) の該当する宣言のコメントを変更できます。
- コードを変更しないでください。変更できるのは、コメント、誘導マーカー、空行だけです。関数の本体、シグネチャ、並び順、前処理指令、`#include` を変更しません。
- 外部由来のファイルと、自動生成されたファイルを変更しないでください。
- ファイルの文字コード (UTF-8) と改行 (LF) を保ってください。

## 規範

正本は `app/general/docs/doxygen-comment-guideline.md` です。作業の前に、次の節を読んでください。

- 「定義側の誘導マーカー」
- 「静的関数とファイル内シンボル」
- 「本文の記述規範」

要点は次のとおりです。

1. **誘導マーカー**: 宣言側に Doxygen コメントがある関数の定義の直前に、次のマーカーと空行を 1 行置きます。

   ```c
   /* Doxygen コメントは、宣言に記載 */

   int sample_func(void)
   ```

    - 文言は、必ず `/* Doxygen コメントは、宣言に記載 */` にします。従来の `/* Doxygen コメントは、ヘッダーに記載 */` はすべて置き換えます。
    - マーカーの直前に、関数の説明を通常コメントで置きません。
2. **宣言側**: 公開関数と内部共有関数はヘッダーの宣言、`static` 関数はファイル先頭の前方宣言です。
3. **定義側の補足**: 実装に固有の補足だけを、マーカーと空行の後の Doxygen コメントに `@details` などで置きます。`@brief`、`@param`、`@return`、`@retval` など、宣言側と同じ内容は書きません。
4. **`static` 関数**:
    - 定義側の Doxygen コメント (`@brief` などを持つもの) は、前方宣言へ移します。コメントの内容は、前方宣言側が Doxygen コメントとして成り立つように整えます (`@brief`、`@param[in]`、`@param[out]`、`@return` または `@retval`、必要なら `@details`)。
    - 移した後、定義側には、マーカーと空行だけを置きます。
    - 前方宣言に Doxygen コメントがなく、定義側にも Doxygen コメントがない関数 (役割が自明な関数) には、マーカーを置きません。
5. **宣言側に説明がない関数にマーカーがある場合**: マーカーと、その後の空行を削除します。ただし、宣言側には、ソースと同じディレクトリのヘッダー (`prod/include/`、`prod/include_internal/` 以外を含む) も含まれます。そのヘッダーに Doxygen コメントがある関数のマーカーは、削除せず維持します。
6. **マーカーの位置**: マーカーは、対象の関数の定義の直前に置きます。`namespace` や `extern "C"` の閉じ括弧 (`}`) の直前に置いてはいけません。閉じ括弧の次の行以降に置いてください。

## 検出の種別と直し方

`python app/general/bin/check_c_doxygen_marker.py <ファイル>` が、次の種別を報告します。

| 種別 | 直し方 |
| --- | --- |
| `old-marker-text` | マーカーの文言を `/* Doxygen コメントは、宣言に記載 */` へ置き換える |
| `marker-missing` | 定義の直前にマーカーと空行を追加する |
| `marker-unnecessary` | マーカーと、その後の空行を削除する |
| `doc-duplicate` | 定義側の Doxygen コメントから、宣言側と重複する内容 (`@brief`、`@param`、`@return` など) を削除する。実装に固有の補足は、`@details` として残す |
| `static-doc-on-definition` | 定義側の Doxygen コメントを前方宣言へ移し、定義側にはマーカーと空行を置く |

`python app/general/bin/check_c_blank_lines.py <ファイル>` の次の種別も、0 件にします。他の種別 (`after-block` など) は、今回の対象外です。報告されても、変更しません。

| 種別 | 直し方 |
| --- | --- |
| `doxygen-marker-blank` | マーカーと定義の間に空行を 1 行置く |
| `comment-before-marker` | マーカーの直前の通常コメントを、次の基準で移す |

`comment-before-marker` の移し先の基準です。

- 公開関数と内部共有関数: 利用者が守る契約や振る舞いは、ヘッダーの宣言の Doxygen コメントへ移します (「ヘッダーへ移す」)。実装に固有の補足は、定義側のマーカーの後の Doxygen コメント (`@details`) に書き換えます。
- `static` 関数: 説明を、前方宣言の Doxygen コメントへ移します。
- 移したら、元の通常コメントを削除します。説明の意味を変えず、表現は元の文章を活かしてください。

## 作業の手順

1. 「対象ファイル」を読み、検出の結果を確認します。
2. 規範に従って修正します。
3. 修正後に、次の 3 つを実行し、結果を確認します。
    - `python app/general/bin/check_c_doxygen_marker.py <対象ファイル>`: 0 件
    - `python app/general/bin/check_c_blank_lines.py <対象ファイル>`: `doxygen-marker-blank` と `comment-before-marker` が 0 件 (他の種別は対象外)
    - `python app/general/bin/check_c_topdown.py <対象ファイル>`: 作業前より増えていない
4. `git diff` で、変更がコメント、マーカー、空行だけであることを確認します。コードの行が変わっていれば、元に戻してください。

ビルド (`make`) は、実行しないでください。

## 完了時の報告

日本語で、次を報告してください。

1. 変更したファイルの一覧
2. 3 つの検査の結果 (件数)
3. ヘッダーへ移した説明の一覧 (ファイル、関数名、移した内容の要旨)
4. 前方宣言へ移した説明の件数
5. 削除した、宣言側に説明のないマーカーの一覧 (関数名)。`static` でない関数は、特に明記してください。
6. 判断に迷った箇所と、その理由 (修正せずに残した箇所を含む)

## 対象ファイル

{{FILES}}
