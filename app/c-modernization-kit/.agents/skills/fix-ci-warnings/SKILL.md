---
name: fix-ci-warnings
description: CI の失敗ログと警告アーティファクトから原因を特定し、修正と局所検証を行う場合に使います。
---

# CI エラーと警告の修正

CI の失敗と警告アーティファクトを、同じ CI 実行の単位で確認して修正します。  
ビルドまたはテストが失敗している場合は、失敗ログを先に調査し、修正後に警告の確認へ進んでください。

## マトリクス ジョブの確認

同じ CI 実行に含まれる Linux、Windows、文書生成などの全ジョブを一覧化し、各ジョブの終了状態と警告アーティファクトの有無を確認してください。  
Linux と Windows のビルドとテストは、OS ごとに `base`、`cplat-lib`、`cplat-test`、`porter-others`、`script` のジョブに分かれています (Linux は `linux-ol8 / base` のように表示され、Windows は `windows-base` のように表示されます)。  
同じ OS の複数のジョブが、それぞれ警告アーティファクトを作る場合があります。  
手元で実行できない OS の失敗も対象から除外せず、ログに含まれるコンパイル、リンク、実行コマンドと、プラットフォーム固有の仕組みを確認してください。  
一つの OS での成功だけを、別の OS におけるコンパイル、リンク、実行結果の代用として扱わないでください。

## 確認対象

- `docs-warns` (GitHub Pages では `docs-warns.zip`)
- `linux-ol8-warns-<job>`
- `linux-ol9-warns-<job>`
- `linux-ol10-warns-<job>`
- `windows-warns-<job>`

`<job>` は `base`、`cplat-lib`、`cplat-test`、`porter-others` のいずれかです。  
CI 実行のアーティファクトは、名前が `linux-ol8-warns-` などで始まるものをすべて取得してください。  
`app/c_cpp_properties.warn` と `app/app_env.warn` は、各 OS の `base` ジョブの警告にだけ含まれます。  
GitHub Pages の `linux-ol8-warns.zip`、`linux-ol9-warns.zip`、`linux-ol10-warns.zip`、`windows-warns.zip` は、OS ごとにジョブの警告をまとめた zip です。  
`handoff-*` は、ジョブ間の受け渡しの成果物であり、警告ではありません。

対象の CI 実行からアーティファクトを取得し、警告を発生元のファイルとオプションごとに分類してください。

## 修正手順

1. 警告の発生箇所とビルド条件を確認します。
2. 同種の既存実装と正本規範を確認します。
3. 原因と最小の修正範囲、必要な局所ビルドまたはテストをユーザーへ報告します。
4. 警告の原因を修正します。
5. 許可された最小範囲のビルドまたはテストを再実行します。
6. 内容がある `.warn` ファイルが残っていないことを確認します。
7. 対象とした全ジョブの失敗原因と全警告アーティファクトについて、修正内容または未確認の理由を対応付けます。

手順 3 は進捗報告であり、確認待ちで停止する必要はありません。  
変更起因の失敗は修正し、対象の警告が解消するまで影響範囲を再検証してください。  
既存の無関係な警告や環境要因が残る場合は、原因と未確認事項を、対象の修正結果と分けて報告してください。  
全体テストなどの追加確認が必要な操作は、ワークスペースの指示に従ってください。  
`.warn` ファイルや取得したログは直接編集しないでください。

## -Wpadded

構造体のパディング警告は、メンバー順、ABI、公開構造体かどうかを確認して判断します。  
公開 ABI を変更する可能性があるため、警告抑制のみを目的にメンバーを並べ替えません。  
判断基準は `app/general/docs/coding-guideline.md` の構造体パディングに関する節を参照してください。

## Doxygen 警告 (docs-warns.zip)

Doxygen の警告ログを確認し、次の典型的な原因に応じて対処します。

- **引数の未記載 (`warning: The following parameters of ... are not documented:`):**  
  Doxygen コメントを付与した関数で、一部の仮引数に `@param` が抜けています。  
  すべての仮引数について `@param[in]`、`@param[out]`、`@param[in,out]` の該当するタグを補完します。
- **未解決シンボル参照 (`warning: unable to resolve reference to '...' for \ref command` など):**  
  別 app など別の生成単位のシンボルや、ファイル内スコープの `static` 変数・関数を `@ref` や `@see` で参照しています。  
  同一生成単位外のシンボルや `static` 変数・関数は `@ref` ではなくバッククォート (例: `` `CPLAT_OK` `` や `` `s_items` ``) で表記します。

詳細な規則は `app/general/docs/doxygen-comment-guideline.md` を参照してください。
