<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-06 14:53:39 JST
最終更新エージェント: claude code (Fable 5.2) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-checker-run-workflow-overview.md` (全体管理文書)、`261205-checker-run-workflow-discussion.md` (検討用 Markdown)、`261205-checker-run-workflow-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 チェッカー実行の運用整備 最終仕様

ファイル名: `261205-checker-run-workflow-design.md`

## 目的

C ソースと Doxygen コメントを編集する担当とエージェントが、規範の検証 (チェッカーの実行) を漏らさず行えるように、手作業の運用の手順と案内を整えます。  
自動の検査 (`make` のターゲット、CI の検査) は増やしません。

対策する残課題は次の 4 件です。

Table: 対策する残課題

| 残課題 | 内容 |
| --- | --- |
| `261128-reorder-topdown-conditional-blocks-backlog.md` の BL-005 | 既存の違反を含むファイルを部分的に編集する場合の扱いが、規範にない |
| 同 BL-006 | 並行案件や長期ブランチの変更を統合する際に、チェッカーを実行する手順がない |
| 同 BL-007 | エージェントが C ソースの編集時に読むスキルが、チェッカーに触れていない |
| `app/cplat/docs/prompts/current/261130-cplat-account-session-backlog.md` の BL-003 | Doxygen のコマンド引数と句読点の規則が、Doxygen コメントを書く作業の手順から案内されていない |

## 対象と範囲

### 対象

- 規範 `app/general/docs/coding-guideline.md` の 2 か所 (「関数の記載順と前方宣言」の「実施の規則」、「Doxygen コメントの @p などコマンド引数と日本語句読点の間隔」の「基本ルール」の注記)
- 作業ガイド `app/general/docs/workspace-agent-workflow.md` の「ソースの変更」
- Doxygen の規範 `app/general/docs/doxygen-comment-guideline.md` の「整形と生成確認」
- スキルの正本 `app/general/.agents/skills/check-coding-guideline/SKILL.md` と `app/general/.agents/skills/maintain-doxygen-comment/SKILL.md`

### 対象外

- チェッカーと並べ替えツールの実装、およびその単体テスト。案件 261205-c-checker-followup が行います。
- 規範の「関数の記載順と前方宣言」の「適用範囲」「条件付きコンパイル」「検証」。案件 261205-c-checker-followup が行います。
- ルートの `AGENTS.md`。変更しません。
- `make` のターゲットと CI (`.github/workflows/ci.yml`) への検査の追加。行いません。
- `make doxy` を案件の最終確認の定型にする記載の追加、およびビルドでの `text_style_jp.py` の自動の実行。行いません。
- `app/cplat` のコード。対策元の BL-003 は `app/cplat` の残課題一覧にありますが、書き込み先は `app/general` だけです。

### 前提とする事実

行番号は、ルート 71e500cb (2026-12-05) の作業ツリーで確かめた値です。先行する案件のコミットで行番号がずれるため、着手の時点で節の見出しから位置を特定します。

- 規範の「実施の規則」は `coding-guideline.md` の 624 行目からで、3 項目です。626 行目が編集時の実行、627 行目が `make` と CI に組み込まない方針、628 行目が並べ替えのツールと等価性の検証です。
- 規範の句読点の節は 5031 行目からです。「Doxygen はこのケースで警告を出さない」の記載は、「基本ルール」の `[!WARNING]` の注記の 5048 行目です。検出の手段 (`text_style_jp.py` の `doxygen-inline-arg-punctuation-spacing` ルール) は、5058 行目からの「検証」に記載があります。
- 作業ガイドの「ソースの変更」は `workspace-agent-workflow.md` の 129 行目からで、`clang-format` の確認と規範への案内だけを記載しています。チェッカーの記載はありません。
- `doxygen-comment-guideline.md` の「整形と生成確認」は 95 行目からで、99 行目の「生成確認」が `make doxy` と警告ログの確認を求めています。句読点の規則と `text_style_jp.py` の記載はありません。
- `check-coding-guideline` スキルの正本は、規範の見出しから節を選ぶ指示、局所ビルドと `.warn` の確認、`maintain-doxygen-comment` への案内だけを記載しています。チェッカーの記載はありません。
- `maintain-doxygen-comment` スキルの正本は、`make doxy` での確認を記載しています。句読点の規則と `text_style_jp.py` の記載はありません。
- C ソースの規範を確かめるチェッカーは、`app/general/bin/` の `check_c_topdown.py`、`check_c_blank_lines.py`、`check_c_doxygen_marker.py` の 3 つです。対象の指定は次の表のとおりです。

    Table: 各ツールの対象の指定

    | ツール | ファイルの指定 | ディレクトリの指定 | 引数なしの全件 |
    | --- | --- | --- | --- |
    | `check_c_topdown.py` | できる | できる | できる (`app/*/prod/`) |
    | `check_c_blank_lines.py` | できる | できる (`.c`、`.h`、`.cc`) | できない (指定が必須) |
    | `check_c_doxygen_marker.py` | できる | できる (`.c`、`.cc`、`.cpp`) | できない (指定が必須) |
    | `text_style_jp.py` | できる (1 回に 1 ファイル) | できない | できない |

- ヘッダー (`.h`) を指定した場合、`check_c_topdown.py` は「対象外のため検査しません (.c ファイルではありません)」と表示して終了コード 0 を返します。`check_c_blank_lines.py` と `check_c_doxygen_marker.py` は、指定したファイルをそのまま検査します (現在の `account.h` では、どちらも指摘 0 件で終了コード 0)。
- 修正前の `app/cplat/prod/include/cplat/account/account.h` (cplat の 918c321f の親) の写しに `text_style_jp.py --dry-run` を実行すると、`doxygen-inline-arg-punctuation-spacing` の指摘が 5 件出ます。現在の同ファイルでは 0 件です。
- スキルの射影は `app/general/docs/skill-sync.md` のとおりです。ルートの `.agents/skills/` は `make skills` が作る射影先で、Linux では正本へのシンボリック リンク、Windows ではディレクトリのコピーです。`.claude/skills` は、Linux では `../.agents/skills` へのシンボリック リンクです。CI とドキュメントの発行は、生成の前に `make skills` を実行します。

## 仕様

文案は、記載する内容を示すものです。実装の時点で、周囲の文との接続と文章規範に合わせて表現を整えます。記載する内容 (何を定めるか) は変えません。

### 項目 1: 既存の違反を含むファイルを編集する場合の扱い

規範の「実施の規則」に、次の内容を加えます。ファイル全体を適合させる現行の規則 (エラーと警告を 0 件にする) は変えません。

- `check_c_topdown.py` の既存の違反を含むファイルを編集する場合は、並べ替えを先に行い、機能の変更と別の差分 (別のコミット) に分ける。
- 1 項目めは、「そのファイルを指定して」実行することだけを明確にします。追跡されていない新規のファイルの扱いは、規範の「適用範囲」(案件 261205-c-checker-followup が記載) の 1 か所で管理し、「実施の規則」には書きません ([Q-008](261205-checker-run-workflow-discussion.md#q-008-追跡されていないファイルの検査を実施の規則にも書くか) の回答 A)。

文案 (「実施の規則」の 1 項目めの差し替えと、項目の追加):

```markdown
- 対象の `.c` ファイルを新規作成または編集した場合は、そのファイルを指定して `check_c_topdown.py` を実行し、エラーと警告を 0 件にします。
- 既存の違反を含むファイルを編集する場合は、並べ替えを先に行い、機能の変更とは別の差分 (別のコミット) に分けます。
```

> [!NOTE]
> 並べ替えの差分は `reorder_c_topdown.py --verify` で等価性を機械的に確かめられます。機能の変更と分けると、レビューでは機能の変更だけを読めば済みます。  
> コミットの実行そのものは、従来どおりユーザーの指示に従います。この項目は、差分の分け方だけを定めます。

### 項目 2: 統合の前の全件の検査

作業ガイドの「ソースの変更」に、次の内容を加えます。

- 並行案件や長期ブランチの変更を統合する担当は、統合の前に `check_c_topdown.py` を引数なしで実行し、全件のエラーと警告が 0 件であることを確かめる。
- 検査の内容と合格の基準は、規範の「関数の記載順と前方宣言」を参照させる (作業ガイドには複製しない)。

文案:

````markdown
並行案件や長期ブランチの変更を統合する場合は、統合の前に `check_c_topdown.py` を引数なしで実行し、全件のエラーと警告が 0 件であることを確かめます。  
検査の内容は [コーディング規範](coding-guideline.md) の「関数の記載順と前方宣言」を参照してください。

```bash
python3 app/general/bin/check_c_topdown.py
```
````

規範の 627 行目の方針 (`make` と CI には組み込まない) は変えません。

> [!NOTE]
> 引数なしの全件の検査は、Git で追跡されているファイルだけを対象にします。統合の時点では、統合する変更は追跡されているため、全件の検査で足ります。

### 項目 3: check-coding-guideline スキルへの実行の契機の追加

`check-coding-guideline` スキルの正本に、実行の契機を 1 から 2 文で加えます。

- 契機は、app 配下の `.c` または `.h` の作成と変更です。
- 挙げるチェッカーは、`check_c_topdown.py`、`check_c_blank_lines.py`、`check_c_doxygen_marker.py` の 3 つです。名前だけを書きます。
- 実行は、変更したファイルを指定して行います。
- 対象の条件、検出の種別、合格の基準は、スキルに書かず、規範の各節の「検証」と「実施の規則」を参照させます。
- 調査やレビューだけの依頼では、並べ替えを実行しないことを書きます。
- frontmatter (`name`、`description`) は変えません。

文案 (既存の第 1 段落の後に加える):

```markdown
`.c` または `.h` を作成・変更した場合は、`coding-guideline.md` の「関数の記載順と前方宣言」と「処理を区切る空行」の「検証」に従い、変更したファイルを指定して `check_c_topdown.py`、`check_c_blank_lines.py`、`check_c_doxygen_marker.py` を実行してください。  
調査やレビューだけの依頼では、並べ替えを実行しないでください。
```

ルートの `AGENTS.md` には、同じ契機を書きません。

> [!NOTE]
> 3 つのチェッカーは、どれも `make` と CI に組み込まれていません。編集する担当が実行を思い出せるかどうかが、規則の実効性を決めます。1 つだけを挙げると、ほかの 2 つは実行しなくてよいと読まれるおそれがあるため、3 つを並べます。

> [!IMPORTANT]
> エージェントはステージングを行えないため、新規に作成した `.c` は、編集の時点では Git で追跡されていません。この記載が新規のファイルにも働くことは、案件 261205-c-checker-followup が行う `check_c_topdown.py` の変更を前提にします。

### 項目 4: Doxygen の句読点の規則の案内と手順

#### doxygen-comment-guideline.md

「整形と生成確認」に、次の項目を加えます。

- Doxygen コメントを作成または変更したソースとヘッダーには、ファイルごとに `text_style_jp.py --dry-run` を実行し、指摘が 0 件であることを確かめる。
- 規則の正本として、規範の節「Doxygen コメントの @p などコマンド引数と日本語句読点の間隔」へ案内する。

文案:

```markdown
- **句読点の間隔の確認**: Doxygen コメントを作成または変更したソースとヘッダーには、ファイルごとに `python3 framework/docsfw/bin/text_style_jp.py --dry-run <対象ファイル>` を実行し、指摘が 0 件であることを確かめます。`@ref` や `@p` の引数の直後に日本語の句読点を続けない規則は、[コーディング規範](coding-guideline.md) の「Doxygen コメントの @p などコマンド引数と日本語句読点の間隔」を参照してください。
```

#### maintain-doxygen-comment スキル

スキルの正本に、案内と手順を 1 から 2 文で加えます。手順の詳細は `doxygen-comment-guideline.md` に置き、スキルには契機と参照先だけを書きます。frontmatter は変えません。

文案 (`make doxy` の確認を述べる段落に加える):

```markdown
Doxygen コメントを作成・変更したソースとヘッダーには、`doxygen-comment-guideline.md` の「整形と生成確認」に従い、ファイルごとに `text_style_jp.py --dry-run` を実行してください。  
コマンド引数と日本語の句読点の間隔の規則は、`coding-guideline.md` の該当の節を参照してください。
```

#### 規範の「警告を出さない」の記述の書き分け

規範の句読点の節の `[!WARNING]` の注記の 3 文め (5048 行目) を、コマンドの種類で書き分けます。

- `@p`、`@c`、`@a`、`@b`、`@e`、`@em` などの書式のコマンドでは、Doxygen は警告を出さない。生成物を確認しない限り気付けない。
- `@ref` では、句読点まで参照先の名前として読まれ、参照を解決できない警告 (unable to resolve reference) が `doxy*.warn` に出る。

文案:

```markdown
> `@p` などの書式のコマンドでは、Doxygen はこのケースで警告を出さないため、生成物 (XML/HTML) を確認しない限り気付けません。  
> `@ref` では、句読点までが参照先の名前として読まれ、参照を解決できない警告 (unable to resolve reference) が `doxy*.warn` に出ます。
```

ルートの `AGENTS.md` の「変更後の確認」は変えません。ソースへの `text_style_jp.py` の実行は、スキルと `doxygen-comment-guideline.md` にだけ置きます。

> [!NOTE]
> この手順は `--dry-run` による検出だけを定めます。指摘があった場合は、規則に従ってコメントを直します。

合格の基準は、すべてのルールの指摘が 0 件であることです ([Q-009](261205-checker-run-workflow-discussion.md#q-009-ソースへの-text_style_jp-の合格の基準) の回答 B)。Doxygen コメントを変えたファイルでは、句読点以外のルール (括弧の内側の空白、辞書による置き換えなど) の既存の指摘も、その担当が直します。

### 項目 5: スキルの同期

2 つのスキルの正本を変更した後、`app/general/docs/skill-sync.md` の「追加と更新」の手順に従います。

1. `SKILL.md` の frontmatter (`name`、`description`) が変わっていないことを確かめます。
2. ルートで `make skills` を実行します。
3. ルートの射影先 (`.agents/skills/check-coding-guideline/SKILL.md`、`.agents/skills/maintain-doxygen-comment/SKILL.md`) と `.claude/skills` の内容が、正本と一致することを確かめます。

生成されたルート側のファイルは、直接編集しません。Windows のコピーは、Windows 側で `make skills` を実行した時点で更新されます。

### 項目 6: 句読点の規則の既存の指摘の修正

[Q-010](261205-checker-run-workflow-discussion.md#q-010-ソースに残る句読点の規則の既存の指摘の扱い) の回答 B により、統合ワークスペースとすべてのサブモジュールの、Git で追跡されているソースとヘッダーを走査し、`doxygen-inline-arg-punctuation-spacing` の指摘をすべて直します。

Table: 句読点の規則の既存の指摘 (2026-12-06 に、統合ワークスペースとサブモジュールの Git で追跡されているソースとヘッダー 2,310 ファイルへ、1 ファイルずつ `text_style_jp.py --dry-run` を実行した結果)

| ファイル | 件数 | リポジトリ |
| --- | --- | --- |
| `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c` | 2 | app/cplat |
| `app/cplat/prod/libsrc/cplat/service/service_linux.c` | 2 | app/cplat |
| `app/cplat/prod/include_internal/cplat/base/wait_deadline.h` | 1 | app/cplat |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c` | 2 | ルート |

- 修正は、`@p` などのコマンドの引数と日本語の句読点の間への半角空白の挿入だけです。`text_style_jp.py --in-place` の対象のファイルの、ほかのルールの指摘も 0 件にします (項目 4 の合格の基準と同じ。上の 4 ファイルは、ほかのルールの指摘がありません)。
- 外部由来の配布物 (外部 OSS など) とビルドが生成する成果物は、ルートの `AGENTS.md` の「共通の実装条件」により手動変更の対象外のため、直しません。上の走査では、該当するファイルに指摘はありませんでした。
- `service_linux.c` は、案件 261204-managed-system が作業 4.8 で置き換えます。この 2 件は、同案件の置き換えの後に、置き換えた後のファイルで走査し直して直します (同案件の作業中は書き込みません)。
- 修正の後に、同じ走査をやり直し、指摘が 0 件であることを確かめます。

## 書き込み先のファイル

項目 1 から 5 はルートのリポジトリのファイルです。項目 6 は、ルートの `app/string-catalog-sample` と、サブモジュール `app/cplat` のソースとヘッダーに書き込みます。

Table: 書き込み先のファイル

| ファイル | 種別 | 変更の内容 | 項目 |
| --- | --- | --- | --- |
| `app/general/docs/coding-guideline.md` | 変更 | 「関数の記載順と前方宣言」の「実施の規則」(1 項目めの「そのファイルを指定して」への変更と 1 項目の追加)、句読点の節の `[!WARNING]` の注記 | 1、4 |
| `app/general/docs/workspace-agent-workflow.md` | 変更 | 「ソースの変更」への、統合の前の全件の検査の追加 | 2 |
| `app/general/docs/doxygen-comment-guideline.md` | 変更 | 「整形と生成確認」への 1 項目の追加 | 4 |
| `app/general/.agents/skills/check-coding-guideline/SKILL.md` | 変更 | 実行の契機の追加 | 3 |
| `app/general/.agents/skills/maintain-doxygen-comment/SKILL.md` | 変更 | 案内と手順の追加 | 4 |
| `app/cplat/prod/libsrc/cplat/account/account_lsa_windows.c` | 変更 | Doxygen コメントの句読点の前の半角空白 | 6 |
| `app/cplat/prod/libsrc/cplat/service/service_linux.c` | 変更 | 同上 (案件 261204-managed-system の置き換えの後) | 6 |
| `app/cplat/prod/include_internal/cplat/base/wait_deadline.h` | 変更 | 同上 | 6 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c` | 変更 | 同上 | 6 |

検討文書と残課題一覧 (この案件の全体管理文書、簡易 ADR、対策元の 2 つの残課題一覧) は、進行に応じて更新します。対策元の `261130-cplat-account-session-backlog.md` は `app/cplat` のサブモジュールにあり、状態と経緯の更新だけを行います。

`make skills` の射影先 (`.agents/skills/`、`.claude/skills`) は生成物で、Git の管理対象外です。

## 並行する案件との関係とコミットの順序

### 前提

いまのイテレーション (案件 261205-makefw-windows-long-path と 261205-blank-line-migration) の完了とコミットの後に着手します。

### 重なるファイル

Table: 並行する案件と重なるファイル

| ファイル | 重なる案件 | 関係と順序 |
| --- | --- | --- |
| `app/general/docs/coding-guideline.md` | 261205-c-checker-followup (「関数の記載順と前方宣言」の「適用範囲」「条件付きコンパイル」「検証」、「処理を区切る空行」の「検証」の表) | 節は別です。同じファイルのため、書き込みを直列にします。261205-c-checker-followup を先に、この案件を後にコミットします |
| `app/general/docs/workspace-agent-workflow.md` | 261205-test-hang-and-bin-test-skip (「ビルドとテスト」の節) | 節は別です。同時に編集せず、直列にします。どちらが先でもかまいません |

### 仕様の依存

項目 1 の「追跡されていないファイルも、ファイルを指定すれば検査されます」と、項目 3 のスキルの記載は、案件 261205-c-checker-followup が行う次の変更を前提にします。

- `check_c_topdown.py`: 明示して指定したファイルは、Git で追跡されていなくても、ignore の対象でなくシンボリック リンクでもなければ検査する。一括の検査 (ディレクトリの指定、引数なしの全件) の対象は変えない。
- `test_check_c_topdown.py`: 上の動作の単体テスト。
- `coding-guideline.md` の「適用範囲」: 上の動作に合わせた記載。

このため、案件 261205-c-checker-followup のコミットを先にし、この案件はその後に着手します。先にこの案件を書き込むと、規範とスキルが、まだ存在しない動作を述べることになります。

### 項目 6 の書き込みの順序

`app/cplat` の 3 ファイルは、案件 261204-managed-system が並行して `app/cplat` に書き込むため、同案件の作業 4.8 (`service_linux.c` の置き換え) の後に書き込み、`app/cplat` のコミットは同案件のコミットと直列にします。`string-catalog-sample` の 1 ファイルは、ほかの案件と重ならないため、順序は問いません。

### 関係しない書き込み

この案件は、項目 6 の 4 ファイルを除き、`app/cplat`、`framework/testfw`、各 app のテストのファイル、`.github/workflows/ci.yml`、ルートの `AGENTS.md`、`app/general/bin/`、`app/general/bin_test/` に書き込みません。これらを変更するほかの案件との順序の制約はありません。

### コミットの単位

項目 1 から 5 は、ルートのコミット 1 件にまとめました (2787f2af)。項目 6 は、`app/cplat` のサブモジュールのコミット 1 件と、ルートのコミット 1 件 (`string-catalog-sample` とサブモジュールの参照) に分けます。対策元の `261130-cplat-account-session-backlog.md` の更新は `app/cplat` のサブモジュールのコミットになるため、`app/cplat` に書き込むほかの案件のコミットと同時に編集しません。変更は残課題一覧の状態と経緯だけで、`app/cplat` のコードの案件との順序は問いません。

## 知見の反映計画

この案件の成果物は、すべて正本文書とスキルです。仕様の各項目が、そのまま知見の反映先になります。

Table: 知見の反映先

| 反映先 | 反映する内容 |
| --- | --- |
| `coding-guideline.md` の「実施の規則」 | 既存の違反を含むファイルでは、並べ替えと機能の変更を別の差分に分けること。そのファイルを指定して実行すること |
| `coding-guideline.md` の句読点の節の注記 | `@ref` は参照を解決できない警告を出し、`@p` などの書式のコマンドは警告を出さないこと |
| `workspace-agent-workflow.md` の「ソースの変更」 | 統合の前に、引数なしの全件の検査を実行すること |
| `doxygen-comment-guideline.md` の「整形と生成確認」 | Doxygen コメントを変えたソースとヘッダーに、ファイルごとに `text_style_jp.py --dry-run` を実行すること |
| 2 つのスキルの正本 | 実行の契機と参照先 |

正本へ反映しない内容は次のとおりです。

- 公開ヘッダーの 5 か所で警告が出た経緯と、当時の確認の漏れ。残課題一覧に記録があり、正本には規則と手順だけを置きます。
- 各ツールの対象の指定の表。ツールの `--help` と規範の「検証」で分かるため、複製しません。

## 受入条件

Table: 受入条件と検証の手段

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | `coding-guideline.md` の「実施の規則」が、既存の違反を含むファイルでは並べ替えを先に行い、機能の変更と別の差分 (別のコミット) に分けることを定めている。ファイル全体でエラーと警告を 0 件にする規則と、`make` と CI に組み込まない方針は変わっていない | Linux の局所確認 (差分の確認) |
| AC-02 | `coding-guideline.md` の「実施の規則」の 1 項目めが、そのファイルを指定して実行することを述べ、追跡されていないファイルの扱いを述べていない (「適用範囲」の 1 か所で管理する) | Linux の局所確認 (差分の確認) |
| AC-03 | 違反を含む、Git で追跡されていない新規の `.c` を `app/<name>/prod/` 配下に置き、ファイルを指定して `check_c_topdown.py` を実行すると、エラーを報告して終了コード 1 を返す (AC-02 と AC-05 の記載が、実際の動作と一致する) | Linux の局所確認 (セッション用の一時ディレクトリに作った Git リポジトリで実行。案件 261205-c-checker-followup のコミットの後) |
| AC-04 | `workspace-agent-workflow.md` の「ソースの変更」が、統合の前に `check_c_topdown.py` を引数なしで実行し、エラーと警告が 0 件であることを確かめる手順を記載している。記載のコマンドを実行すると、エラー 0 件、警告 0 件で終了コード 0 を返す | Linux の局所確認 (差分の確認と、コマンドの実行) |
| AC-05 | `check-coding-guideline` スキルの正本が、`.c` または `.h` の作成・変更を契機に、変更したファイルを指定して 3 つのチェッカーを実行することと、調査やレビューだけの依頼では並べ替えを実行しないことを記載している。対象の条件と合格の基準を複製していない。frontmatter が変わっていない | Linux の局所確認 (差分の確認) |
| AC-06 | `doxygen-comment-guideline.md` の「整形と生成確認」と `maintain-doxygen-comment` スキルの正本が、Doxygen コメントを変えたソースとヘッダーへの `text_style_jp.py --dry-run` の実行と、規範の句読点の節への案内を記載している。スキルの frontmatter が変わっていない | Linux の局所確認 (差分の確認) |
| AC-07 | `coding-guideline.md` の句読点の節の注記が、`@ref` は参照を解決できない警告を出すことと、`@p` などの書式のコマンドは警告を出さないことを書き分けている | Linux の局所確認 (差分の確認) |
| AC-08 | AC-06 の手順のコマンドを、修正前の `account.h` (cplat の 918c321f の親) の写しに実行すると、`doxygen-inline-arg-punctuation-spacing` の指摘が 5 件出る。現在の `account.h` では 0 件である | Linux の局所確認 (セッション用の一時ディレクトリの写しに実行) |
| AC-09 | `make skills` の後、ルートの射影先 (`.agents/skills/` と `.claude/skills` の 2 つのスキル) の `SKILL.md` の内容が、正本と一致する | Linux の局所確認 (`make skills` の実行と、内容の比較) |
| AC-10 | 変更した Markdown への `text_style_jp.py --dry-run` の指摘が 0 件である | Linux の局所確認 |
| AC-11 | ルートの `AGENTS.md`、`.github/workflows/ci.yml`、`makefile`、`app/general/bin/`、`app/general/bin_test/` に、この案件による差分がない。CI が成功し、`docs-warns` などの警告のアーティファクトに、この案件の変更に起因する警告がない | Linux の局所確認 (差分の確認)、CI (Linux と Windows の各ジョブ、ドキュメントの生成) |
| AC-12 | 統合ワークスペースとサブモジュールの Git で追跡されているソースとヘッダーへの `text_style_jp.py --dry-run` で、`doxygen-inline-arg-punctuation-spacing` の指摘が 0 件である。項目 6 で変えた 4 ファイルは、ほかのルールの指摘も 0 件である | Linux の局所確認 (全件の走査) |
| AC-13 | 項目 6 で変えたファイルを含む app (`app/cplat` と `app/string-catalog-sample`) の `make` が成功し、内容のある `.warn` がない。`app/cplat` の `make doxy` の警告に、変えたコメントに起因するものがない。CI が成功する | Linux の局所確認、CI |

- Windows 側のセッションへの依頼は不要です。変更は文書とスキルだけで、OS に依存する処理を加えないためです。Windows でのスキルの射影 (コピー) とドキュメントの生成は、AC-11 の CI で確かめます。
- ビルドと単体テストの対象になるコードは変更しないため、`make` と `make test` の局所の実行は不要です。

## 未確認の事項

- 行番号は、ルート 71e500cb の作業ツリーの値です。いまのイテレーションと、案件 261205-c-checker-followup のコミットの後の行番号は確かめていません。着手の時点で、節の見出しから位置を特定します。
- 案件 261205-c-checker-followup が行う `check_c_topdown.py` の変更は、この文書の作成の時点で実装されていません。AC-03 は、その変更のコミットの後に確かめます。変更後の表示や終了コードの細部が項目 1 と項目 3 の文案と合わない場合は、文案を実際の動作に合わせる前に、扱いをユーザーに確認します。
- `check_c_topdown.py` の全対象の件数 (278 ファイル、エラー 0 件、警告 0 件) は、2026-12-05 の検討の時点の実行結果です。この文書の作成の時点では再実行していません。AC-04 で確かめます。
- Windows 側の `.agents/skills/` と `.claude/skills/` のコピーの現状は確かめていません。`skill-sync.md` の記載 (Windows ではコピー) だけを根拠にしています。
- `SKILL.md` の frontmatter を検証する専用のコマンドの有無は確かめていません。`skill-sync.md` の「追加と更新」は「frontmatter を検証します」とだけ述べているため、この案件では、差分で `name` と `description` が変わっていないことを確かめます。
