# AGENTS.md

## 最優先の制約

- ユーザーから個別に指示されるまで、ステージング、コミット、アンステージ、スタッシュを行わないでください。
- Git の書き込み操作に対する許可は、その指示に限る単発の許可として扱ってください。
- ユーザーへの確認、気付き、作業結果は日本語で報告してください。
- 対話では、意味が曖昧な作業用語を避け、対象と操作を具体的に記載してください。

## AGENTS.md の適用範囲

`AGENTS.md` は、それが置かれたディレクトリと、その配下すべてに適用します。

作業対象のパスを、リポジトリ ルートから対象ディレクトリまで順にたどってください。  
途中のディレクトリに `AGENTS.md` があれば、上位からの差分として、ルート側から順に重ねて適用します。

- 適用の条件は、階層上に `AGENTS.md` が存在することだけです。そのディレクトリがサブモジュールの Git ルートかどうかは条件に含めません。
- 階層の深さに上限はありません。`app/<name>/` や `framework/<name>/` に限らず、より深い階層の `AGENTS.md` も同じ規則で適用します。
- 複数の対象を変更する場合は、対象ごとに同じ走査を行ってください。

### 探索の方法

対象パス上の `AGENTS.md` を列挙し、存在しない階層をエラーとして扱わないでください。  
確認済みの指示は再利用し、対象パスや指示が変わった場合に追加確認してください。

### 差分の解釈

- 下位の `AGENTS.md` は、上位に存在しない規則を追加し、上位の規則を対象固有に具体化します。
- 既定では、下位は上位の規則を解除しません。
- 上位の規則を解除または上書きする場合は、下位の `AGENTS.md` に解除する規則と理由を明示してください。明示がある項目に限り、下位の記載を優先します。
- 明示のない相違は、上位の規則が有効なままです。

## 作業時の参照順

適用される `AGENTS.md` をルート側から確認し、作業に該当するスキルを使用してください。  
README は対象の目的や入口が必要な場合に、正本文書は変更や判断に必要な節だけ参照してください。  
誤字修正などの局所変更で、文書一覧や設計全体を一律に読み込む必要はありません。

## 文書とスキルの役割

- AGENTS.md は、作業開始時の入口、必須参照先、対象固有の変更トリガーを示します。
- README.md は、人間向けにディレクトリの目的、主要入口、利用方法を示します。
- ユーザーが単一の文書として読む詳細な規範、設計、手順は、通常のドキュメントを唯一の正本とします。
- SKILL.md は発火条件と作業手順を持ちます。スキルの動作に必要なファイル片で、ユーザーが単一の文書として読む必然性のないものはスキルに含め、それ以外の詳細は正本ドキュメントを参照します。
- `docs/prompts/` は作業の記録であり、正本ではありません。`current/` は進行中の作業、`past/` は完了した作業の記録で、現在のコードや文書と異なる場合があります。仕様や規範を調べるときは正本のドキュメントを優先し、`docs/prompts/` の内容は経緯として扱ってください。
- framework や `app/general` などの汎用層から、実在する個別 app の実装を規範として参照しないでください。

指示やスキルを変更する場合は [AGENTS とスキルの設計指針](app/general/docs/agents-and-skills-guideline.md) を参照してください。  
スキルの配置と同期手順は [スキル同期](app/general/docs/skill-sync.md) を参照してください。

## リポジトリ概要

このリポジトリは、レガシ C コードのモダナイゼーションを題材に、ビルド、テスト、Doxygen、Markdown 発行、.NET 呼び出し例をまとめた統合ワークスペースです。

- `framework/makefw` - C/C++ と .NET 向けの Make テンプレート
- `framework/testfw` - Google Test ベースのテスト フレームワーク
- `framework/doxyfw` - Doxygen と Doxybook2 による生成フレームワーク
- `framework/docsfw` - Markdown 発行フレームワーク (Pandoc による静的発行と MkDocs による動的発行)
- `app/<name>` - ライブラリ、コマンド、サンプル、ワークスペース共通文書

ビルド、構成、CI の運用手順が必要な場合は [ワークスペース作業ガイド](app/general/docs/workspace-agent-workflow.md) の該当節を参照してください。

## 主要な正本

- C/C++ の規範: [コーディング規範](app/general/docs/coding-guideline.md)
- Python のテキスト入出力を作成・変更・レビューする場合: [Python の文字コード指定規範](app/general/docs/python-text-encoding-guideline.md)
- Python で同じディレクトリのモジュールを import する場合: [Python の import 経路の規範](app/general/docs/python-import-path-guideline.md)
- 機能仕様の規範: [機能仕様の記載規範](app/general/docs/functional-spec-guideline.md)
- テスト構成: [テスト方法](framework/testfw/docs/how-to-test.md)
- テスト フェーズとエビデンス: [テスト フェーズ](framework/testfw/docs/about-test-phase.md)
- 共通処理の参照と確認件数: [サブ手順](framework/testfw/docs/test-subprocedures.md)
- make ファイル断片: [makeparts](framework/makefw/docs/makeparts.md)
- VS Code と app 環境変数: [VS Code 環境変数](app/general/docs/vscode-variables.md)
- Markdown の機械整形: [text_style_jp](framework/docsfw/docs/text_style_jp.md)
- 日本語本文の規範: [日本語技術文書の文章規範](framework/docsfw/docs/japanese-technical-writing-guideline.md)

## 変更後の確認

- 振る舞い、ABI、ビルド構成を変更した場合は、影響範囲の局所テストを実行してください。コメントや文書だけの変更は、記法や生成結果への影響に応じて確認方法を選んでください。
- 局所のコンパイルで足りることが自明な変更は、変更を含む最も狭いディレクトリで `make` と `make test` を実行してください。詳細は [ワークスペース作業ガイド](app/general/docs/workspace-agent-workflow.md#ビルドとテスト) を参照してください。
- framework または複数 app にまたがる全体テストは、コストを説明してからユーザーに確認してください。
- ビルド後は、対象範囲の内容がある `.warn` ファイルを確認してください。
- Markdown の変更は、対象ファイルごとに `text_style_jp.py --dry-run` を先に実行し、問題がなければ `--in-place` を実行してください。
- `text_style_jp.py` が付与する行末の半角空白 2 個は Markdown の強制改行であり、`git diff --check` の指摘だけを理由に削除しないでください。

依頼に含まれる変更と局所検証は、実装だけで止めず、変更起因の失敗修正と影響範囲の再検証まで進めてください。  
同じ変更に対する検証結果は再利用し、新しい変更や未解決の懸念がない限り繰り返さないでください。  
レビューや調査だけの依頼では変更を行わず、判断に必要な検証を選んでください。  
既存の無関係な問題、環境不足、追加の権限が必要な操作は、確認済みの結果と分けて報告してください。  
この継続条件は、Git 操作や全体テストの許可条件を変更しません。

## 共通の実装条件

- 管理対象の末端 make ファイルは小文字の `makefile` とします。
- スクリプト (`bin/`、`bin_internal/` など) を検証する Python、JavaScript、PowerShell のテストは、検証対象と同じ階層の `bin_test/` に配置します。C/C++ と .NET の単体テストは、従来どおり `test/` 配下に配置します。
- `app/<name>` の C ライブラリは、公開ヘッダーを `prod/include/`、内部共有ヘッダーを `prod/include_internal/`、ソースを `prod/libsrc/` に配置します。
- ライブラリのソースを責務別サブディレクトリへ分ける場合は、各サブディレクトリに makefw のテンプレート `makefile` を置くサブディレクトリ走査方式を使います。`prod/libsrc/` 配下の `makepart.mk` で `ADD_SRCS` へ相対パスを列挙しないでください。`ADD_SRCS` はディレクトリ外のソースを引き込む機能であり、ライブラリ ルート直下へシンボリック リンクを作ります。詳細は [サブフォルダー コンパイル](framework/makefw/docs/subfolder-compilation.md) を参照してください。
- Linux/GCC と Windows/MSVC の双方で動作する構成を維持してください。
- 非自明な OS 仕様や回避策をコードへ反映する場合は、根拠 URL を `see: <URL>` 形式でソース内に残してください。
- 外部由来の配布物 (外部 OSS や第三者ライブラリなど) およびビルド・ツールにより自動生成された成果物は、手動変更の対象外とします。自動生成された成果物に問題がある場合は、生成物を直接編集せず、その生成元 (生成スクリプト、テンプレート、元データなど) を修正してください。  
  `app/<name>/test/` 配下のテスト ディレクトリへ `TEST_SRCS` / `ADD_SRCS` で引き込んだソース (リンクと複製) も、ビルドが生成する成果物です。  
  詳細は [テスト方法](framework/testfw/docs/how-to-test.md#単体テストのソース-ファイルを指定する方法) を参照してください。
