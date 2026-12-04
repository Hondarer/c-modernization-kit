<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-02 04:51:54 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TZjC4n3HNnmdD9bpw
稼働 OS: Linux (WSL)
上流文書: `261201-prompt-audit-remediation-overview.md` (全体管理文書)、`261201-prompt-audit-remediation-discussion.md` (検討用 Markdown)、`261201-prompt-audit-remediation-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261201 プロンプト監査の是正 最終仕様

## 目的と範囲

エージェントが読む指示ファイル (`AGENTS.md`、`SKILL.md`) と、同じ記載を持つ文書から、事実と異なる記載とファイル間の食い違いを取り除きます。  
あわせて、委譲先のエージェントを選定するスキルを新設し、委譲先に関するローカル メモリを削除します。

作業は、次の 9 つの作業単位で行います。

| 作業単位 | 内容 | 変更する Git ルート |
| --- | --- | --- |
| U1 | `app/string-catalog-sample` の console の破棄 API の記載 | ワークスペース |
| U2 | `review-japanese-doc/SKILL.md` の agy の条件、モデルの選定基準、呼び出し例、観点一覧 | `framework/docsfw` |
| U3 | `japanese-tech-writing/SKILL.md` の観点一覧と agy の記載 | `framework/docsfw` |
| U4 | 文章規範の推敲の原則の文言 | `framework/docsfw` |
| U5 | スキルに含める詳細の規則 (設計指針と `AGENTS.md` など 4 ファイル) | ワークスペース |
| U6 | `ci-warning-remediation.md` の `fix-ci-warnings/SKILL.md` への統合 | ワークスペース |
| U7 | `select-delegation-agent` スキルの新設と `make skills` | ワークスペース |
| U8 | 委譲先に関するメモリ 8 件の削除 | Git の管理対象外 |
| U9 | 全体の検証 | なし |

## 共通の条件

- 行番号は、ワークスペース 35de82aa、`framework/docsfw` 88013fe の時点のものです。変更の対象は、行番号ではなく「変更前」の文面の一致で特定してください。一致しない場合は、変更せずに作業を止めて報告します。
- 行末の半角空白 2 個は Markdown の強制改行です。「変更後」の文面では、行末に `␣␣` と書いた位置へ半角空白 2 個を入れてください。`␣␣` の文字そのものは書きません。
- Git の書き込み操作 (`git add`、`git commit`、`git stash`、`git rm`、`git mv`、`git add -N`) は行いません。ファイルの削除は `rm` で行います。
- `framework/docsfw` はサブモジュールです。U2 から U4 の変更は `framework/docsfw` の差分になります。
- Markdown を変更または作成するたびに、対象ファイルごとにワークスペース ルートで次を実行します。`--dry-run` の出力に不自然な変換がなければ `--in-place` を実行します。

```bash
python3 framework/docsfw/bin/text_style_jp.py --dry-run <変更したファイル>
python3 framework/docsfw/bin/text_style_jp.py --in-place <変更したファイル>
```

- 同時に実行する `make` は 1 本だけです。この仕様で実行する `make` は U7 の `make skills` だけです。
- 作業単位の依存は、U8 が U7 の後、U9 がすべての後です。U2 と U3 は同じ節名 (「実行環境とモデルの選定」) に依存するため、U2 を先に行います。ほかの作業単位は独立しています。

## U1 console の破棄 API の記載

サンプルのコマンドが呼ぶのは `cplat_console_init` だけです。`cplat_console_dispose` を利用するという記載を直します。

### 対象 1: app/string-catalog-sample/AGENTS.md の 13 行目

```text
変更前
`app/cplat` の `cplat_string_catalog_*`、`cplat_trace_level`、`cplat_console_init/dispose` を利用します。␣␣

変更後
`app/cplat` の `cplat_string_catalog_*`、`cplat_trace_level`、`cplat_console_init` を利用します。␣␣
```

### 対象 2: app/string-catalog-sample/docs/architecture.md の 384 行目

```text
変更前
文字列カタログの API に加えて、コンソールの UTF-8 初期化 (`cplat_console_init` / `cplat_console_dispose`) と、分類値の意味付けに使うトレース レベルの列挙 (`cplat_trace_level`) を利用します。

変更後 (2 行)
文字列カタログの API に加えて、コンソールの UTF-8 初期化 (`cplat_console_init`) と、分類値の意味付けに使うトレース レベルの列挙 (`cplat_trace_level`) を利用します。␣␣
破棄の API (`cplat_console_dispose`) もありますが、一般的な利用ではプロセスの終了に合わせた自動の破棄に任せるため、この app では呼び出しません。
```

### 手順

1. 対象 1 と対象 2 を変更します。
2. 2 つのファイルへ `text_style_jp.py` を実行します。

### 受入条件

次のコマンドの出力が、`architecture.md` の「破棄の API」の 1 行だけであること。

```bash
grep -rn 'console_dispose\|console_init/dispose' app/string-catalog-sample/AGENTS.md app/string-catalog-sample/docs app/string-catalog-sample/prod || true
```

## U2 review-japanese-doc の記載

対象は `framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md` です。ファイルの下から順に変更すると、行番号がずれません。

### 対象 1: 76 行目から 85 行目 (推敲の観点一覧)

76 行目「推敲時は次の 8 つの観点で文章を点検してください。」から、85 行目「8. **無菌室病の防止**: …」までの 10 行 (空行 1 行と番号付きの 8 項目を含む) を、次の 1 行に置き換えます。86 行目の空行と 87 行目「詳細な規範と言い換え例は、…」は変更しません。

```text
変更後
推敲時は、`framework/docsfw/docs/japanese-technical-writing-guideline.md` の「自己点検の観点」にある 8 つの観点で文章を点検してください。
```

### 対象 2: 70 行目 (情報の非付加の列挙)

```text
変更前 (行の後半)
および原文にない主体、数値、原因、効果を勝手に補わないこと (情報の非付加) を徹底してください。␣␣

変更後 (行の後半と、追加する 1 行)
および原文にない情報を勝手に補わないこと (情報の非付加) を徹底してください。␣␣
補ってはならない情報の範囲は、`framework/docsfw/docs/japanese-technical-writing-guideline.md` の「意味の保持と情報の非付加 (過剰な創造性の排除)」に従ってください。␣␣
```

行の前半 (「意味を無から作り出したり、…変えないこと (意味保持の 4 要件)、」) は変更しません。74 行目の「検出は機械、判断は文脈」の文も変更しません。

### 対象 3: 59 行目 (呼び出し例の後の注意書き)

```text
変更前
> **注意**: モデル名の `3.8` の部分は `agy models` の出力に応じて最新バージョンに置き換えてください。

変更後
難易度に応じて medium 以外の推論量のモデルを選んだ場合は、`--effort` の値も ID の末尾と同じ段階にしてください。
```

### 対象 4: 45 行目と 50 行目 (呼び出し例)

2 か所とも同じ変更です。

```text
変更前
agy --model gemini-3.8-flash-medium --effort medium \

変更後
agy --model <agy models で選んだ ID> --effort medium \
```

### 対象 5: 17 行目から 25 行目 (モデルの選定基準)

17 行目「`agy models` の出力から **Gemini Flash 系の最新バージョン・Medium** を選択します。」から、25 行目「Pro 系や Low Effort は、…選択しないでください。」までの 9 行を、次の 4 行に置き換えます。15 行目の見出し「### モデルの選定基準」と 16 行目の空行は変更しません。

```text
変更後
作業の着手時に、`agy models` の出力にある Gemini のモデルの一般的な評価を web fetch (Web ページの取得) で確認し、最新の世代のうち中程度の能力を持つモデルを選択します。␣␣
作業が真に難しい場合は上位のモデルを、真に易しい場合は下位のモデルを選択して構いません。␣␣
評価を確認できない場合は、`agy models` の出力と自身の知識から選択し、評価を確認できなかったことを作業の報告に含めます。␣␣
`--model` には、`agy models` の出力の 1 列目の ID を指定してください。2 列目の表示名は `--model` に渡せません。
```

### 対象 6: 13 行目 (agy を使う条件)

```text
変更前
自身が Antigravity CLI ではなく、かつ `agy` (Antigravity CLI) が利用可能な環境である場合は、以下の手順で Antigravity CLI を利用してこの推敲作業を行ってください。

変更後 (2 行)
自身が Antigravity CLI ではなく、かつ `agy` (Antigravity CLI) が導入済みで利用枠が残っている場合は、以下の手順で Antigravity CLI を利用してこの推敲作業を行ってください。␣␣
`agy` を利用できない場合は、自身でこの推敲作業を行ってください。
```

### 手順

1. 対象 1 から対象 6 を、この順 (ファイルの下から上) で変更します。
2. ファイルへ `text_style_jp.py` を実行します。

### 受入条件

- 次のコマンドの出力がないこと。

```bash
grep -n -i 'flash\|3\.8\|X\.Y\|Pro 系\|Low Effort\|利用可能な環境\|主体、数値' framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md || true
```

- 次のコマンドの出力が 2 であること。

```bash
grep -c -- '--model <agy models で選んだ ID> --effort medium' framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md
```

- 見出し「## 実行環境とモデルの選定」「### モデルの選定基準」「## 推敲の原則」が残っていること。

## U3 japanese-tech-writing の記載

対象は `framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md` です。

### 対象 1: 42 行目 (agy の記載)

```text
変更前
自身が Antigravity CLI ではなく、かつ `agy` (Antigravity CLI) が利用可能な環境である場合は、Antigravity CLI を利用して Gemini 系の最新モデルでこの作業を行ってください。

変更後 (2 行)
自身が Antigravity CLI ではなく、かつ `agy` (Antigravity CLI) が導入済みで利用枠が残っている場合は、`review-japanese-doc` スキルの「実行環境とモデルの選定」に従って、Antigravity CLI でこの作業を行ってください。␣␣
`agy` を利用できない場合は、自身でこの作業を行ってください。
```

### 対象 2: 28 行目から 32 行目 (推敲の観点一覧)

28 行目「- **脱 AI 臭と文体の自然さ**: …」から 32 行目「- **文体と整形**: …」までの箇条書き 5 行を、次の 1 行に置き換えます。27 行目と 33 行目の空行は変更しません。

```text
変更後
推敲時は、`framework/docsfw/docs/japanese-technical-writing-guideline.md` の「自己点検の観点」にある 8 つの観点と、「文体と整形」の規則で文章を見直します。
```

### 対象 3: 24 行目 (情報の非付加の列挙)

```text
変更前 (行の後半)
および原文にない主体、数値、設定値、原因、効果を勝手に補わないこと (情報の非付加) を徹底します。␣␣

変更後 (行の後半と、追加する 1 行)
および原文にない情報を勝手に補わないこと (情報の非付加) を徹底します。␣␣
補ってはならない情報の範囲は、`framework/docsfw/docs/japanese-technical-writing-guideline.md` の「意味の保持と情報の非付加 (過剰な創造性の排除)」に従います。␣␣
```

23 行目の「検出は機械、判断は文脈」の文は変更しません。

### 手順

1. 対象 1 から対象 3 を、この順で変更します。
2. ファイルへ `text_style_jp.py` を実行します。

### 受入条件

次のコマンドの出力がないこと。

```bash
grep -n 'Gemini\|利用可能な環境\|主体、数値\|脱 AI 臭' framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md || true
```

## U4 推敲の原則の文言

対象は `framework/docsfw/docs/japanese-technical-writing-guideline.md` の 304 行目です。判断の主体 (人間、エージェント) は、正本にもスキルにも書きません。

```text
変更前
推敲時は、「検出は機械、判断は人間またはエージェント」の原則を徹底します。

変更後
推敲時は、「検出は機械、判断は文脈」の原則を徹底します。
```

### 手順

1. 304 行目を変更します。
2. ファイルへ `text_style_jp.py` を実行します。

### 受入条件

次のコマンドの出力がないこと。

```bash
grep -rn '人間またはエージェント' framework/docsfw/docs framework/docsfw/.agents || true
```

## U5 スキルに含める詳細の規則

次の規則を、設計指針と、同じ事柄を定める 3 つのファイルへ反映します。

> スキルの動作に必要なファイル片で、ユーザーが単一の文書として読む必然性のないものは、スキルに含めます。

> [!IMPORTANT]
> 対象 2、対象 4、対象 6 は、規則と向きが異なる記載として、この仕様の作成時に見つけた箇所です。規則と食い違う記載を残さないために対象へ含めています。対象に含めない場合は、承認の際に指示してください。

`agree-before-implement` のスキル (`SKILL.md`、`assets/`、`references/`) は、この規則でスキルに含める側に当たるため、変更しません。

### 対象 1: app/general/docs/agents-and-skills-guideline.md の 15 行目

```text
変更前
判定表、長い例、規範本文は通常のドキュメントへ置き、SKILL.md には再掲しません。

変更後 (2 行)
スキルの動作に必要なファイル片のうち、ユーザーが単一の文書として読む必然性のないものは、スキル (SKILL.md と、スキルのディレクトリ内の付属ファイル) に含めます。␣␣
ユーザーが単一の文書として読む規範、設計、手順は通常のドキュメントへ置き、SKILL.md には再掲しません。
```

### 対象 2: app/general/docs/agents-and-skills-guideline.md の 11 行目

```text
変更前
通常のドキュメントは、規範、設計、手順の唯一の詳細記載箇所です。␣␣

変更後
通常のドキュメントは、ユーザーが単一の文書として読む規範、設計、手順の唯一の詳細記載箇所です。␣␣
```

79 行目 (同じ詳細を SKILL.md と通常文書の双方へ記載しない) と 86 行目 (短いスキルは自己完結のままでよい) は変更しません。

### 対象 3: ルートの AGENTS.md の 44 行目

```text
変更前
- SKILL.md は発火条件と作業手順の要点だけを持ち、詳細は正本ドキュメントを参照します。

変更後
- SKILL.md は発火条件と作業手順を持ちます。スキルの動作に必要なファイル片で、ユーザーが単一の文書として読む必然性のないものはスキルに含め、それ以外の詳細は正本ドキュメントを参照します。
```

### 対象 4: ルートの AGENTS.md の 43 行目

```text
変更前
- 詳細な規範、設計、手順は通常のドキュメントを唯一の正本とします。

変更後
- ユーザーが単一の文書として読む詳細な規範、設計、手順は、通常のドキュメントを唯一の正本とします。
```

### 対象 5: app/general/AGENTS.md の 21 行目

```text
変更前
- 全 app 向けのスキルは `.agents/skills/` に配置し、詳細を通常文書へ集約してください。

変更後
- 全 app 向けのスキルは `.agents/skills/` に配置してください。詳細の置き場所は、設計指針の「文書の役割」に従ってください。
```

### 対象 6: ルートの .agents/skills/README.md の 13 行目

このファイルは `make skills` の射影先にある追跡対象のファイルで、生成物ではありません。

```text
変更前
適用条件は `description` に含め、詳細な規範や手順は正本ドキュメントへ集約します。

変更後
適用条件は `description` に含めます。詳細の置き場所は、[AGENTS とスキルの設計指針](../../app/general/docs/agents-and-skills-guideline.md) の「文書の役割」に従います。
```

### 手順

1. 対象 1 から対象 6 を変更します。
2. 変更した 4 つのファイル (`app/general/docs/agents-and-skills-guideline.md`、`AGENTS.md`、`app/general/AGENTS.md`、`.agents/skills/README.md`) へ、ファイルごとに `text_style_jp.py` を実行します。

### 受入条件

- 次のコマンドの出力がないこと。

```bash
grep -n '要点だけを持ち\|通常文書へ集約\|正本ドキュメントへ集約\|規範本文は通常のドキュメントへ置き' AGENTS.md app/general/AGENTS.md app/general/docs/agents-and-skills-guideline.md .agents/skills/README.md || true
```

- 次のコマンドの出力が 4 ファイルとも 1 以上であること。

```bash
grep -c '単一の文書として読む\|「文書の役割」' AGENTS.md app/general/AGENTS.md app/general/docs/agents-and-skills-guideline.md .agents/skills/README.md
```

- `git diff --stat -- app/general/.agents/skills/agree-before-implement` の出力がないこと。

## U6 fix-ci-warnings への統合

`app/c-modernization-kit/docs/ci-warning-remediation.md` を、重なる記載を除いて `fix-ci-warnings/SKILL.md` の本文へ統合し、元の文書を削除します。  
`release-workflow.md`、`mock-cplat-guideline.md`、`japanese-translation-style.md`、`markdown-style-bulk-check.md` は、通常文書のまま変更しません。

### 対象 1: app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md (全文を置き換え)

frontmatter (1 行目から 4 行目) は変更しません。5 行目以降を含む全文を、次の内容にします。

`````markdown
---
name: fix-ci-warnings
description: CI の失敗ログと警告アーティファクトから原因を特定し、修正と局所検証を行う場合に使います。
---

# CI エラーと警告の修正

CI の失敗と警告アーティファクトを、同じ CI 実行の単位で確認して修正します。␣␣
ビルドまたはテストが失敗している場合は、失敗ログを先に調査し、修正後に警告の確認へ進んでください。

## マトリクス ジョブの確認

同じ CI 実行に含まれる Linux、Windows、文書生成などの全ジョブを一覧化し、各ジョブの終了状態と警告アーティファクトの有無を確認してください。␣␣
手元で実行できない OS の失敗も対象から除外せず、ログに含まれるコンパイル、リンク、実行コマンドと、プラットフォーム固有の仕組みを確認してください。␣␣
一つの OS での成功だけを、別の OS におけるコンパイル、リンク、実行結果の代用として扱わないでください。

## 確認対象

- `docs-warns.zip`
- `linux-ol8-warns.zip`
- `linux-ol9-warns.zip`
- `linux-ol10-warns.zip`
- `windows-warns.zip`

対象の CI 実行からアーティファクトを取得し、警告を発生元のファイルとオプションごとに分類してください。

## 修正手順

1. 警告の発生箇所とビルド条件を確認します。
2. 同種の既存実装と正本規範を確認します。
3. 原因と最小の修正範囲、必要な局所ビルドまたはテストをユーザーへ報告します。
4. 警告の原因を修正します。
5. 許可された最小範囲のビルドまたはテストを再実行します。
6. 内容がある `.warn` ファイルが残っていないことを確認します。
7. 対象とした全ジョブの失敗原因と全警告アーティファクトについて、修正内容または未確認の理由を対応付けます。

手順 3 は進捗報告であり、確認待ちで停止する必要はありません。␣␣
変更起因の失敗は修正し、対象の警告が解消するまで影響範囲を再検証してください。␣␣
既存の無関係な警告や環境要因が残る場合は、原因と未確認事項を、対象の修正結果と分けて報告してください。␣␣
全体テストなどの追加確認が必要な操作は、ワークスペースの指示に従ってください。␣␣
`.warn` ファイルや取得したログは直接編集しないでください。

## -Wpadded

構造体のパディング警告は、メンバー順、ABI、公開構造体かどうかを確認して判断します。␣␣
公開 ABI を変更する可能性があるため、警告抑制のみを目的にメンバーを並べ替えません。␣␣
判断基準は `app/general/docs/coding-guideline.md` の構造体パディングに関する節を参照してください。

## Doxygen 警告 (docs-warns.zip)

Doxygen の警告ログを確認し、次の典型的な原因に応じて対処します。

- **引数の未記載 (`warning: The following parameters of ... are not documented:`):**␣␣
  Doxygen コメントを付与した関数で、一部の仮引数に `@param` が抜けています。␣␣
  すべての仮引数について `@param[in]`、`@param[out]`、`@param[in,out]` の該当するタグを補完します。
- **未解決シンボル参照 (`warning: unable to resolve reference to '...' for \ref command` など):**␣␣
  別 app など別の生成単位のシンボルや、ファイル内スコープの `static` 変数・関数を `@ref` や `@see` で参照しています。␣␣
  同一生成単位外のシンボルや `static` 変数・関数は `@ref` ではなくバッククォート (例: `` `CPLAT_OK` `` や `` `s_items` ``) で表記します。

詳細な規則は `app/general/docs/doxygen-comment-guideline.md` を参照してください。
`````

### 対象 2: app/c-modernization-kit/docs/ci-warning-remediation.md

`rm app/c-modernization-kit/docs/ci-warning-remediation.md` で削除します。

### 対象 3: app/c-modernization-kit/AGENTS.md の 11 行目

```text
変更前
- CI の失敗または警告を修正する場合は `fix-ci-warnings` スキルと [CI エラーと警告の確認と修正](docs/ci-warning-remediation.md)

変更後
- CI の失敗または警告を修正する場合は `fix-ci-warnings` スキル
```

### 対象 4: app/c-modernization-kit/docs/README.md の 14 行目

次の 1 行を削除します。13 行目 (GitHub Actions の項目) と 15 行目の空行は変更しません。

```text
- [CI エラーと警告の確認と修正](ci-warning-remediation.md) - CI 失敗時のログ確認、警告対処、および局所検証手順
```

### 手順

1. 対象 1 を置き換え、`text_style_jp.py` を実行します。Doxygen 警告の箇条書きは、継続行の字下げ (半角空白 2 個) と行末の強制改行を保ちます。
2. 対象 2 を `rm` で削除します。
3. 対象 3 と対象 4 を変更し、ファイルごとに `text_style_jp.py` を実行します。

### 受入条件

- 次のコマンドの出力がないこと (検討文書の置き場所 `prompts/` は除外します)。

```bash
git grep -n --untracked 'ci-warning-remediation' -- ':!app/general/docs/prompts' || true
```

- `find app/c-modernization-kit/docs -name 'ci-warning-remediation.md'` の出力がないこと。
- `head -4 app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md` が変更前と同じであること。
- `git diff --stat -- app/c-modernization-kit/docs/release-workflow.md app/general/docs/markdown-style-bulk-check.md` と、`git -C app/cplat status --short`、`git -C framework/docsfw status --short -- docs/japanese-translation-style.md` の出力がないこと。

## U7 select-delegation-agent スキルの新設

### 対象: app/c-modernization-kit/.agents/skills/select-delegation-agent/SKILL.md (新規)

ディレクトリを作成し、次の内容で `SKILL.md` を作成します。付属ファイルは作りません。

`````markdown
---
name: select-delegation-agent
description: サブエージェントや外部 CLI (claude、codex、agy、grok、kiro-cli) へ作業を委譲する前に、各 CLI の残量を確かめ、委譲先の割り当てをユーザーと合意する場合に使います。
---

# 委譲先エージェントの選定

サブエージェントまたは外部 CLI へ作業を委譲する前に、委譲先の割り当てをユーザーと合意します。␣␣
対象の CLI は claude、codex、agy、grok、kiro-cli です。␣␣
委譲先の順位は固定しません。残量、自身のモデル、作業の難易度は依頼のたびに変わるため、合意した割り当てをメモリへ記録して次の依頼で再利用しないでください。

## 対象外の作業

作業別のスキルが委譲先を指定している場合 (日本語の推敲を agy で行う指定など) は、その指定に従います。␣␣
このスキルは、指定のない作業の委譲先を決めます。

## 認識合わせの時点

1 つの依頼で、最初に委譲を計画した時点で 1 回だけ認識合わせを行います。␣␣
同じ依頼の中の 2 回目以降の委譲では、合意した割り当てに従い、確認を繰り返しません。␣␣
1 つの依頼が複数の案件 (複数の agree-before-implement 案件など) にまたがる場合も、認識合わせは依頼の全体で 1 回とし、案件ごと、ゲートごと、委譲ごとに繰り返さないでください。

## 残量の確認

残量を表示する非対話のコマンドがある CLI は、そのコマンドを実行して残量を確かめます。␣␣
コマンドの有無は、各 CLI のヘルプで確かめてください。␣␣
コマンドがない CLI の残量は推測せず、認識合わせの表でユーザーに尋ねます。

## 委譲案の作成

各 CLI で使えるモデルの一般的な評価を web fetch (Web ページの取得) で確認し、残量、自身のモデル、作業の難易度と合わせて委譲案を作ります。␣␣
評価を確認できない場合は、自身の知識から案を作り、評価を確認できなかったことを認識合わせの表に添えます。

## 認識合わせの形式

対話で次の形式の表を示し、ユーザーの返答を待ってから着手します。

```text
| CLI | 残量 | 委譲案 | 使えなくなった場合の代替 |
| --- | --- | --- | --- |
| claude (自身: <モデル>) | ユーザーに確認 | 主担当 (設計と統合) | なし |
| grok | <コマンドの結果> | 低難易度の修正 | claude (自身) が引き取る |
| codex | ユーザーに確認 | 候補外 (残量不明) | なし |
```

残量をコマンドで確かめられなかった CLI は、残量の列に「ユーザーに確認」と書き、同じ問い合わせで尋ねます。␣␣
表の後に、この割り当てで着手してよいか、変更があれば指示してほしい旨を添えます。

## 委譲先が使えなくなった場合

合意した委譲先が作業の途中で使えなくなった場合 (利用枠が尽きた、起動に失敗したなど) は、作業を止めずに、合意した代替へ切り替えます。␣␣
切り替えたことは、完了時に報告します。
`````

> [!NOTE]
> 「評価を確認できない場合は、自身の知識から案を作り、…表に添えます。」の 1 文は、`review-japanese-doc` の同じ場合の扱い (U2 の対象 5) に合わせた文です。割り当てはユーザーが表で確かめるため、エージェントだけで決まる事項は生じません。

> [!NOTE]
> CLI ごとの残量のコマンド名は、CLI の更新で変わるため、スキルには書きません。2026-12-01 の時点で該当するのは、grok の `grok usage` だけです。

### 手順

1. `mkdir -p app/c-modernization-kit/.agents/skills/select-delegation-agent` を実行し、`SKILL.md` を作成します。
2. `SKILL.md` へ `text_style_jp.py` を実行します。
3. frontmatter を確認します。1 行目と 4 行目が `---`、`name` がディレクトリ名と同じ `select-delegation-agent`、キーが `name` と `description` の 2 つだけであること。
4. ワークスペース ルートで `make skills` を実行します。
5. 射影を確認します (受入条件のコマンド)。

### 受入条件

- `make skills` がエラーなく終了し、`INFO: skills sync completed.` を出力すること。
- 次のコマンドが、`app/c-modernization-kit/.agents/skills/select-delegation-agent` へのシンボリック リンクと、`name: select-delegation-agent` の行を出力すること。

```bash
ls -l .agents/skills/select-delegation-agent
grep -n '^name:' .claude/skills/select-delegation-agent/SKILL.md
```

- `git status --short` に、`make skills` による追跡対象の変更が現れないこと (`.agents/skills/` の射影と `.sync-state` は管理対象外です)。

> [!IMPORTANT]
> `make skills` は、環境ごとにその環境の作業ツリーで実行します。WSL では WSL の作業ツリーで実行します。Windows では `make skills` がスキルのディレクトリをコピーするため、Windows 側のセッションが自身の作業ツリーで `git pull` (サブモジュールの更新を含む) を行ってから `make skills` を実行し、射影の差分がないことを返信します。返信を受けるまでは、Windows 側を未確認の事項として成果物の提示に含めます。

## U8 委譲先に関するメモリの削除

U7 の完了後に行います。対象は Git の管理対象外です。メモリの本文は、検討文書や報告へ転記しません。

### 対象

ディレクトリ `~/.claude/projects/-home-user-c-modernization-kit/memory/` の次の 8 ファイルを削除します。

- `feedback_agent_delegation.md`
- `feedback_codex_effort_low.md`
- `feedback_agy_launch_confirmation.md`
- `feedback_agy_priority_rules.md`
- `feedback_delegation_tiers_20261129.md`
- `feedback_delegation_claude_first_20261130.md`
- `feedback_parallel_agents_limit.md`
- `feedback_design_by_fable.md`

同じディレクトリの索引 `MEMORY.md` から、リンク先が上の 8 ファイルである行 (8 行) を削除します。ほかの行は変更しません。8 件の内容を、スキルやほかのメモリへ書き写す作業は行いません。

### 手順

1. 8 ファイルを `rm` で削除します。
2. `MEMORY.md` から、対応する 8 行を削除します。

### 受入条件

次のコマンドの 1 つ目の出力がなく、2 つ目の出力が 0、3 つ目の出力が 32 であること (索引は変更前 40 行です)。

```bash
M=~/.claude/projects/-home-user-c-modernization-kit/memory
N='feedback_agent_delegation|feedback_codex_effort_low|feedback_agy_launch_confirmation|feedback_agy_priority_rules|feedback_delegation_tiers_20261129|feedback_delegation_claude_first_20261130|feedback_parallel_agents_limit|feedback_design_by_fable'
find "$M" -maxdepth 1 -type f | grep -E "$N" || true
grep -c -E "$N" "$M/MEMORY.md" || true
grep -c '' "$M/MEMORY.md"
```

## U9 全体の検証

### 手順

1. 変更または作成した Markdown のすべてについて、`--dry-run` の出力に指摘がないことを確認します。

```bash
for f in \
  app/string-catalog-sample/AGENTS.md \
  app/string-catalog-sample/docs/architecture.md \
  framework/docsfw/.agents/skills/review-japanese-doc/SKILL.md \
  framework/docsfw/.agents/skills/japanese-tech-writing/SKILL.md \
  framework/docsfw/docs/japanese-technical-writing-guideline.md \
  app/general/docs/agents-and-skills-guideline.md \
  AGENTS.md \
  app/general/AGENTS.md \
  .agents/skills/README.md \
  app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md \
  app/c-modernization-kit/AGENTS.md \
  app/c-modernization-kit/docs/README.md \
  app/c-modernization-kit/.agents/skills/select-delegation-agent/SKILL.md; do
  python3 framework/docsfw/bin/text_style_jp.py --dry-run "$f"
done
```

2. U1 から U8 の受入条件のコマンドを、もう一度すべて実行します。
3. 変更したファイルの一覧が、この仕様の対象と一致することを確認します。

```bash
git status --short
git -C framework/docsfw status --short
git -C app/cplat status --short
```

期待する結果は次のとおりです。案件の検討文書 (`app/general/docs/prompts/current/261201-prompt-audit-remediation-*.md`) の変更は、これとは別に現れます。

| Git ルート | 状態 | ファイル |
| --- | --- | --- |
| ワークスペース | 変更 | `.agents/skills/README.md`、`AGENTS.md`、`app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md`、`app/c-modernization-kit/AGENTS.md`、`app/c-modernization-kit/docs/README.md`、`app/general/AGENTS.md`、`app/general/docs/agents-and-skills-guideline.md`、`app/string-catalog-sample/AGENTS.md`、`app/string-catalog-sample/docs/architecture.md`、`framework/docsfw` (サブモジュールの内容の変更) |
| ワークスペース | 削除 | `app/c-modernization-kit/docs/ci-warning-remediation.md` |
| ワークスペース | 未追跡 | `app/c-modernization-kit/.agents/skills/select-delegation-agent/` |
| `framework/docsfw` | 変更 | `.agents/skills/japanese-tech-writing/SKILL.md`、`.agents/skills/review-japanese-doc/SKILL.md`、`docs/japanese-technical-writing-guideline.md` |
| `app/cplat` | 変更なし | なし |

4. ビルドとテストは実行しません。変更は Markdown だけで、ソースとビルド構成を変更しないためです。

### 全体の受入条件

- U1 から U8 の受入条件を、すべて満たすこと。
- 変更したファイルが、手順 3 の表と一致すること。
- Windows 側のセッションが、自身の作業ツリーで `git pull` (サブモジュールの更新を含む) と `make skills` を実行し、射影の差分がないことを返信していること。返信がない場合は、未確認の事項として成果物の提示に含めること。

## 知見の反映計画

この案件の変更は、それ自体が正本 (設計指針、`AGENTS.md`、文章規範、スキル) の改訂です。U1 から U7 のほかに、正本やコード コメントへ反映する知見はありません。

> [!NOTE]
> `agy` のモデルの ID の末尾と `--effort` の値が異なる場合の優先関係は、確かめていません。U2 の対象 3 の文は、2 つの値をそろえることで、優先関係に依存しない書き方にしています。
