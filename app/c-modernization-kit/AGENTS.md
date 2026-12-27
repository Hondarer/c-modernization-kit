# AGENTS.md

## 対象

この app は、このリポジトリが採用する app の組み合わせと、リポジトリ固有の CI/CD を説明する文書とスキルを管理します。

## 作業別の参照先

- 対象の目的を確認する場合は [README.md](README.md)
- CI を変更する場合は [GitHub Actions](docs/github-actions.md) の該当ジョブ
- 取り込んだ外部の部品 (`packages/` の書庫、同梱したスクリプト、GoogleTest、NuGet の部品) を更新する場合は [取り込んだ外部の部品の管理](docs/external-components.md)
- CI の失敗または警告を修正する場合は `fix-ci-warnings` スキル

## 注意点

- 全 app に共通する規範やスキルは `app/general` に配置してください。
- 個別 app または framework の実装規則を、この app の文書へ複製しないでください。
- CI の変更では GitHub Actions と Jenkins の同等性を確認してください。
