<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-11-29 23:00:00 JST
最終更新エージェント: kiro (セッション ID: sess_f6684beb-1254-416c-aa91-acf5155b501e)
稼働 OS: Windows
上流文書: `261129-doxygen-marker-audit-overview.md` (全体管理文書)、`261129-doxygen-marker-audit-discussion.md` (検討用 Markdown)、`261129-doxygen-marker-audit-lightadr.md` (簡易 ADR)、対策元の `../past/261125-topdown-function-order-backlog.md` (BL-005)。いずれも削除されている場合があります。
下流文書: `261129-doxygen-marker-audit-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。全体管理文書の再開手順に従い、作業 WBS の `← **CURRENT**` の項目から再開します。
-->

# 261129 Doxygen マーカー精査 最終仕様

ファイル名: `261129-doxygen-marker-audit-design.md`

## 目的と範囲

### 目的

app 配下の C/C++ ソースにおける Doxygen コメントの置き場所を規範に沿って統一し、Doxygen の出力から説明が欠けないようにします。

### 対象

- 対象 app: 第一者管理のすべての app (`calc`、`cjson`、`cplat`、`doxygen-sample`、`override-sample`、`porter`、`process-orchestration-sample`、`service-sample`、`string-catalog-sample`、`struct-meta`、`subfolder-sample`、`tutorial`)。外部由来の `lua`、`openssl`、`sqlite`、`zlib` と、`cjson` の外部由来ファイルは対象外とします。
- 対象ファイル: 追跡対象の `.c`、`.cc`、`.cpp` と、それらが参照する宣言側のヘッダー。確定した一覧は、全体管理文書の「ファイル単位の状況確認」に置きます。
- 生成物・シンボリック リンク (makefw が `test/` 配下へ作るリンクなど) は、実体を修正するため対象外です。

### 対象外

- 関数のロジック、シグネチャ、公開 API の契約の変更。
- 関数定義の並び順の変更 (トップ ダウン配置の規範は維持します)。

## 規範

### 誘導マーカー

- 宣言側に Doxygen コメントがある関数 (公開関数、内部共有関数、前方宣言のある static 関数) の定義の直前に、次のマーカーと空行を置きます。

```c
/* Doxygen コメントは、宣言に記載 */

int sample_func(void)
```

- マーカーの文言は `/* Doxygen コメントは、宣言に記載 */` に統一します。従来の `/* Doxygen コメントは、ヘッダーに記載 */` はすべて置き換えます。
- マーカーと定義の間に空行を 1 行置きます。
- マーカーの直前に、関数の説明を通常コメントで置きません。

### 定義側の補足

- 実装固有の補足 (保守者向けの実装の方針や制約) だけを、マーカーと空行の後の Doxygen コメント (`@details`、`@note`、`@warning` など) に置きます。`@brief` と、宣言側と同じ内容は書きません。
- 利用者が守る契約や振る舞いは、宣言側に記載します。

### static 関数

- すべての static 関数は、前方宣言を持ちます。前方宣言は、`coding-guideline.md` の「関数の記載順と前方宣言」の位置 (ファイル先頭の前方宣言の群) に置きます。
- static 関数の Doxygen コメントは、前方宣言に置きます。定義側には、誘導マーカーと空行を置きます。
- 前方宣言の Doxygen コメントのない static 関数 (自明な役割で説明を省く関数) の定義には、マーカーを置きません。この場合も前方宣言は持ちます。
- マーカーの前の通常コメントは、規範の基準で振り分けます。公開関数と内部共有関数では、契約や振る舞いをヘッダーの宣言へ、実装固有の補足を定義側の `@details` へ移します。static 関数では、前方宣言の Doxygen コメントへ移します。

> [!NOTE]
> ファイル内の前方宣言を「宣言」とみなすため、マーカーの文言を「ヘッダー」から「宣言」へ改めます。公開関数と static 関数が、同じ構造と同じ文言になります。

## 検出スクリプト

`app/general/bin/check_c_doxygen_marker.py` を新設し、テストを `app/general/bin_test/test_check_c_doxygen_marker.py` に置きます。`check_c_blank_lines.py` には変更を加えません。ただし、マーカー後の空行とマーカー前のコメントの検出は、そのまま併用します。

| 検出の種別 | 内容 |
| --- | --- |
| `old-marker-text` | 従来の文言 (`ヘッダーに記載`) のマーカーが残っている |
| `marker-missing` | 宣言側に Doxygen コメントがあるのに、定義側にマーカーがない |
| `marker-unnecessary` | 宣言側に Doxygen コメントがないのに、定義側にマーカーがある |
| `doc-duplicate` | 宣言側と定義側の両方に、同じ内容の Doxygen コメントがある |
| `static-no-forward-decl` | static 関数に前方宣言がない |
| `static-doc-on-definition` | 前方宣言がある static 関数の定義側に、`@brief` を含む Doxygen コメントがある |

- 入力は、ファイルまたはディレクトリです。結果は `パス:行: 種別: 内容` の形式で標準出力へ出し、1 件以上あれば終了コード 1 を返します。
- 宣言側の探索は、同じファイル内の前方宣言と、同じ app の `prod/` 配下のヘッダー、およびソースと同じディレクトリのヘッダーです。`static-no-forward-decl` は、`app/<name>/prod/` 配下の `.c` に限って検出します。
- Python のテキスト入出力は、`python-text-encoding-guideline.md` に従い、同じディレクトリのモジュールの import は `python-import-path-guideline.md` に従います。
- 検出の精度の限界 (マクロで包んだ関数名など) は、テストと実行結果で確認し、誤検出が出る場合は残課題として記録します。

## 移行の実施

### 実行主体と手順

エージェントが、`grok` をヘッダレスで起動し、app 単位で修正を依頼します。ユーザーを介しません。

- 起動の形: `grok -m grok-4.7 --effort high -p --prompt-file <依頼書> --cwd <リポジトリのルート> --permission-mode bypassPermissions --no-memory` (grok 1.0.92 の `grok --help` と実行で、`-m`、`--effort` (`xhigh`、`high`、`medium`、`low`)、`-p` の動作を確認済みです。`--prompt-file` と `bypassPermissions` での編集は、試行の段階で確認します)。
- 依頼書は app 単位に作成し、次を含めます。
    - 対象ファイルの一覧と、適用する規範 (本書の「規範」)
    - 変更してよい範囲 (コメント、前方宣言の新設、空行、ヘッダーのコメントだけ。ロジックと並び順は変更しない)
    - Git の書き込み操作 (ステージング、コミット、アンステージ、スタッシュ) の禁止
    - 外部由来のファイルと生成物を変更しない旨
    - 完了時に報告する内容 (変更したファイル、ヘッダーへ移した説明の一覧、判断に迷った箇所)
- grok も AGENTS.md の制約を受けます。

### 受け入れ確認

app ごとに、エージェントが次を確認します。確認を終えた app から、状態の絵文字を更新します。

1. 差分の確認: 変更が、コメント、前方宣言、空行、マーカーに限られること (関数本体、シグネチャ、並び順の変更がないこと)。
2. 各リポジトリの HEAD: 作業の前後で一致すること (コミットがされていないこと)。ステージングされた変更がないこと。
3. 検出: `check_c_doxygen_marker.py`、`check_c_blank_lines.py` (2 種別)、`check_c_topdown.py` が、対象で 0 件であること。
4. ビルド: 対象 app の `make` が成功し、`.warn` に新たな警告がないこと。
5. 試行: 全 app の着手前に、少数のファイル (`porter` の `api_open_paths_tcp.c` を含む) で試行し、依頼書と結果を確認します。

### 局所検証

- 全 app の移行後に、検出の 0 件、`make` と `.warn`、Doxygen の生成 (`doxyfw`) の警告を確認します。
- Doxygen の出力で、マーカーの前にあった説明が宣言側または `@details` に載っていることを、`api_open_paths_tcp.c` の関数など代表例で確認します。

## 受入条件

1. 対象 app のすべての `.c`、`.cc`、`.cpp` で、`check_c_doxygen_marker.py` が 0 件を返す。
2. 対象 app で `check_c_blank_lines.py` の `doxygen-marker-blank` と `comment-before-marker` が 0 件である。
3. 対象 app の `make` が成功し、`.warn` に新たな警告がない。
4. Doxygen の生成で、新たな警告がない。
5. 従来の文言 (`Doxygen コメントは、ヘッダーに記載`) が、対象 app に残っていない。
6. 作業の前後で、各リポジトリの HEAD が一致する。
7. `doxygen-comment-guideline.md` に、本書の規範が反映されている。
8. ヘッダーへ移した説明の一覧が、完了報告に載っている。

## 知見の反映計画

| 反映先 | 内容 |
| --- | --- |
| `app/general/docs/doxygen-comment-guideline.md` | 「定義側の誘導マーカー」の文言を `/* Doxygen コメントは、宣言に記載 */` に改め、「静的関数とファイル内シンボル」へ、前方宣言への Doxygen コメントと定義側のマーカーの規則を追加する |
| `app/general/docs/coding-guideline.md` | 「関数の記載順と前方宣言」へ、すべての static 関数が前方宣言を持つことと、Doxygen コメントの置き場所への参照を加える (既存の記述と重複する場合は参照にとどめる) |
| `app/general/bin/check_c_doxygen_marker.py` | 検出の仕様をスクリプトの docstring に記載する |
| `app/general/docs/README.md` など | スクリプトの案内が必要な場合に追記する |

## 前提と制約

> [!NOTE]
> `--sandbox` は、この Windows 環境では実行時に「sandbox could not be applied」と表示され、適用されません。ファイル システムの隔離は期待せず、プロンプトの指示と作業後の確認で担保します。

> [!WARNING]
> `bypassPermissions` で grok を起動するため、Git の書き込み操作の禁止は、依頼書の指示と、作業後の HEAD とステージング状態の確認で担保します。

- `app/cjson`、`app/cplat`、`app/porter` はサブモジュールです。変更は、各サブモジュールの作業ツリーに生じます。コミットは、ユーザーの個別の指示があるまで行いません。
- 暫定の対象ファイルは 301 ファイル (`cplat` 164、`porter` 67、`struct-meta` 23、`process-orchestration-sample` 15、`string-catalog-sample` 10、ほか) です。検出スクリプトの結果で確定します。
