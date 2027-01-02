# GitHub Actions CI/CD 仕様

本プロジェクトでは GitHub Actions を使用した継続的インテグレーション (CI) とドキュメント生成を実装しています。

## 概要

main ブランチへの変更時に、Linux/Windows 両環境での自動ビルド・テスト、およびドキュメント生成を実行し、コード品質を維持します。

## ワークフロー構成

### ワークフロー ファイル

本プロジェクトでは統合ワークフローと、Linux 用の再利用可能なワークフローを使用しています。

- `.github/workflows/ci.yml` - ビルド、テスト、ドキュメント生成、Pages デプロイの統合ワークフロー
- `.github/workflows/linux-build-and-test.yml` - Linux の 1 つの OS (OL8/OL9/OL10) のビルドとテストを定義する再利用可能なワークフロー (`on: workflow_call`)
- `.github/actions/` - 複数のジョブで共通に使う composite action (Windows のツールの導入、ジョブ間の受け渡しのまとめと展開など)

`ci.yml` には、次のジョブが含まれています。

1. `linux-ol8` / `linux-ol9` / `linux-ol10` - `linux-build-and-test.yml` の呼び出し。OS ごとに 5 つのジョブ (`base`、`cplat-lib`、`cplat-test`、`porter-others`、`script`) へ展開される。GitHub 上の表示は `linux-ol8 / base` の形式
2. `windows-base` / `windows-cplat-lib` / `windows-cplat-test` / `windows-porter-others` / `windows-script` - Windows 環境でのビルドとテスト (Linux と同じ 5 分割)
3. `docs` - `make gen` で生成ソースをそろえてからのドキュメント生成
4. `verify-gen` - フル ビルド後の生成ソースの一覧と `make gen` 後の一覧の照合
5. `coverage-merge` - OS ごとのカバレッジの合成
6. `warnings-summary` - warning artifact の有無を集約し、annotation と Step Summary で通知
7. `deploy-pages` - テスト結果とドキュメントの統合と GitHub Pages へのデプロイ

ビルドとテストを 1 ジョブの上限 (360 分) に収めるため、OS ごとにビルドとテストを 5 つのジョブに分けています。

Table: OS ごとのビルドとテストのジョブ

| ジョブ | 担当 | 待つジョブ |
|--------|------|-----------|
| `base` | framework/testfw と、cplat に依存しない app。ツリー全体で 1 回だけ行う確認 (スキルの同期、`c_cpp_properties.json` と app の環境変数の同期の確認) も担当 | なし |
| `cplat-lib` | cplat の prod と mock のライブラリのビルド | `base` |
| `cplat-test` | cplat のテストの実行ファイルのビルドと実行 | `cplat-lib` |
| `porter-others` | porter と、cplat に依存するほかの app | `cplat-lib` |
| `script` | スクリプトのテスト (`make bin-test`) | Linux は `base`、Windows はなし |

app の割り当ては、各 app の `appdeps.mk` の `APP_DEPS` からワークフローの中で決めます。cplat を直接にも間接にも依存先に持たない app は `base` に、持つ app は `porter-others` に割り当てます。固定の一覧は持ちません。  
`needs` は同じ OS の中だけで効きます。1 つの OS が失敗しても、ほかの OS のジョブは最後まで実行されます。  
ドキュメント生成はビルドとテストのジョブと並行して `docs` ジョブが実行します。後段の `verify-gen`、`coverage-merge`、`warnings-summary`、`deploy-pages` は、ビルドとテストのジョブの完了後に実行します。`deploy-pages` は main ブランチへの push のときだけ実行します。

Doxygen の入力には `gen/` 配下の自動生成ソースが含まれます。詳細は [docs ジョブ](#docs-ジョブ) を参照してください。  
`.jenkins/inner-build.sh` はジョブを直列に実行し、ビルドとテストの後に `BUILD_DOCS` で指定した 1 つの OS だけがドキュメント生成を担当します。

### トリガー条件

すべてのワークフローは、次のイベントで実行されます。

Table: GitHub Actions ワークフローのトリガー条件と対象ブランチ

| イベント | 対象ブランチ |
|---------|-------------|
| push | main |
| pull_request | main |

### 共通環境変数

`.github/workflows/ci.yml` では、全ジョブ共通の `env` として、次の環境変数を定義します。

Table: ci.yml で定義されている共通環境変数一覧

| 変数名 | 値 | 説明 |
|--------|-----|------|
| `PYTHONSAFEPATH` | `1` | スクリプトのディレクトリを `sys.path` に入れずに Python を実行し、import 漏れを検出する。[Python の import 経路の規範](../../general/docs/python-import-path-guideline.md) を参照 |

framework home 系 (`MAKEFW_HOME` / `DOCSFW_HOME` / `DOXYFW_HOME` / `TESTFW_HOME`) と実行時パスは、各ジョブの `Load app environment` ステップが `.vscode/.env.*` から読み込みます。  
`MAKEFW_HOME` は `make` / `make test` / `make doxy` などで必須です。未設定の場合は `MAKEFW_HOME is required. Export MAKEFW_HOME before running make` を出力して停止します。  
`DOCSFW_HOME` は `make docs` と VS Code の Markdown 発行タスクで使用します。  
`DOXYFW_HOME` は `make doxy` が doxyfw を呼び出すときに使用します。  
`TESTFW_HOME` は `make` / `make test` が testfw をビルドし、テスト実行スクリプトやライブラリを参照するときに使用します。  
これらのパスを変更する場合は、VS Code の `.env.*` / `settings.json` と Jenkins の `.jenkins/inner-build.sh` も同時に確認します。

## 実行環境

### Linux 環境

Linux 環境では Oracle Linux 開発コンテナーを使用し、複数バージョンでのビルドとテストを実行しています。  
`ci.yml` は、OS ごとに再利用可能なワークフロー `linux-build-and-test.yml` を呼び出します。呼び出しの入力は次のとおりです。

Table: linux-build-and-test.yml の入力

| 入力 | 説明 |
|------|------|
| `os-name` | OS の名前 (`ol8` / `ol9` / `ol10`)。成果物の名前とキャッシュのキーに使用 |
| `image` | ジョブを動かすコンテナー イメージ |
| `gen-manifest` | フル ビルド後の生成ソースの一覧を保存するか。OL8 だけ `true` |

```yaml
linux-ol8:
  uses: ./.github/workflows/linux-build-and-test.yml
  with:
    os-name: ol8
    image: ghcr.io/hondarer/oracle-linux-container/oracle-linux-8-dev:latest
    gen-manifest: true
  secrets:
    ghcr_token: ${{ secrets.GITHUB_TOKEN }}
```

呼び出しの中の 5 つのジョブは、すべて `runs-on: ubuntu-latest` のコンテナー上で実行します。

Table: Linux CI 実行環境で使用するコンテナー イメージ

| OS 名 | コンテナー イメージ | 説明 |
|--------|-----------------|------|
| ol8 | `ghcr.io/hondarer/oracle-linux-container/oracle-linux-8-dev:latest` | Oracle Linux 8 開発コンテナー |
| ol9 | `ghcr.io/hondarer/oracle-linux-container/oracle-linux-9-dev:latest` | Oracle Linux 9 開発コンテナー |
| ol10 | `ghcr.io/hondarer/oracle-linux-container/oracle-linux-10-dev:latest` | Oracle Linux 10 開発コンテナー |

CI の表示名とビルド成果物の内部識別子は目的が異なるため、命名を分けています。

Table: Linux 環境における用途別の OS 識別子命名規則

| 用途 | 命名 |
|------|------|
| コンテナー、呼び出しの入力、成果物 | `ol8` / `ol9` / `ol10` |
| `TARGET_ARCH` の OS 部分 | `el8` / `el9` / `el10` |
| Linux ライブラリ配置 | `linux_el8_x64` / `linux_el9_x64` / `linux_el10_x64` |

`el` 系の内部識別子は、makefw が RHEL 系 OS から生成する値であり、CI の表示名である `ol` 系の識別子とは置き換えません。

これらのコンテナーには、次の開発ツールが含まれています。

- C/C++ コンパイラ (GCC)
- GNU Make
- Google Test
- Doxygen, PlantUML, Pandoc

#### Linux 環境変数

Table: Linux ビルド ジョブで設定される環境変数一覧

| 変数名 | 値 | 説明 |
|--------|-----|------|
| HOST_USER | user | コンテナー内ユーザー名 |
| HOST_UID | 1001 | ユーザー ID |
| HOST_GID | 127 | グループ ID |

### Windows 環境

Windows 環境では Windows Server 2025 (VS 2026 イメージ) ランナーを使用しています。

```yaml
runs-on: windows-2025-vs2026
```

MSVC、Windows SDK、Git、PowerShell、GNU Make は、ランナーに入っているものを使います。MSVC の環境変数は、カスタム スクリプト (`Add-VSBT-Env-x64.ps1`) で設定します。  
そのほかのツールは、開発者の PC と同じ [devbin-win](https://github.com/Hondarer/devbin-win) の定義と処理で導入します。

#### Windows のツールの導入

各ジョブは、composite action `.github/actions/setup-windows-tools` に用途を渡します。

```yaml
- name: Setup Windows tools
  uses: ./.github/actions/setup-windows-tools
  with:
    purposes: openssl test python
```

用途とツールの対応は、`.github/windows-tools.toml` に書きます。ツールは、devbin-win の短い名前 (`packages.psd1` の `ShortName`) で指定します。

Table: 用途と導入するツール

| 用途 | ツール | 使う処理 |
|------|--------|----------|
| `openssl` | NASM、Strawberry Perl | `app/openssl` のビルド |
| `parser` | WinFlexBison | flex/bison のソースの生成と、そのテスト |
| `test` | OpenCppCoverage、ReportGenerator | テストのカバレッジの計測とレポート |
| `docs` | pandoc-crossref、Doxygen、doxybook2、Node.js、MkDocs、MkDocs Material、markdown-callouts、mkdocs-awesome-nav | 文書の生成と発行のスクリプトのテスト |
| `dotnet` | .NET SDK | .NET のビルドとテスト |
| `python` | Python (埋め込み版) | 検査、ビルド、テスト用のスクリプトの実行 |

Table: ジョブが指定する用途

| ジョブ | 用途 |
|--------|------|
| `windows-base` | `openssl test python` |
| `windows-cplat-lib` | `python` |
| `windows-cplat-test` | `test python` |
| `windows-porter-others` | `parser test dotnet python` |
| `windows-script` | `docs parser test dotnet python` |

`setup-windows-tools` は、次の順に処理します。

1. ツールの導入前に、ランナーの Python で `.github/scripts/select_windows_tools.py` を実行し、用途をツールの名前に変えます。用途の指定がない場合や、一覧にない用途を指定した場合は、導入を始める前に失敗します。
2. devbin-win の部品 (`Hondarer/devbin-win`) が、ツールを取得し、SHA-256 を照合して展開し、`GITHUB_PATH` へ追加します。OpenCppCoverage に必要な innoextract や、pandoc-crossref に必要な Pandoc のように、ほかのツールが必要とするものは、一覧に書かなくても導入します。導入したツールと版は、ジョブのログに表示します。
3. `docs` の用途では、Puppeteer が使うブラウザーを設定し、docsfw の npm の部品を導入します。npm のキャッシュのキーには Node.js の版を含めます。

ツールを増やす場合は、`.github/windows-tools.toml` の用途にツールの名前を加えます。用途を増やした場合は、使うジョブの `purposes` にも加えます。

#### Windows のツールの版の更新

ツールの版、取得元、SHA-256 は、devbin-win の `subscripts/config/packages.psd1` だけに書きます。このリポジトリには書きません。  
CI が使う devbin-win の版は、`.github/actions/setup-windows-tools/action.yml` の `uses: Hondarer/devbin-win@<版>` の 1 行だけに書きます。

ツールの版は、次の順に更新します。

1. devbin-win の `packages.psd1` を直し、リリースします。
2. `setup-windows-tools/action.yml` の版を、新しいリリースに変えます。Dependabot が週に 1 回調べ、公開から 7 日を過ぎた版への更新の PR を作ります。急ぐ場合は、この 1 行を手で直します。
3. CI の成功を確かめてから、`main` へ取り込みます。Dependabot の PR も、自動では取り込みません。

開発者の PC のツールは、この手順では更新されません。devbin-win の新しいリリースへの更新は、開発者がそれぞれの PC で行います。PC の devbin-win が古い場合は、CI とツールの版が異なります。

#### Windows の flex と bison

WinFlexBison の実行ファイル名は `win_bison` / `win_flex` です。  
各 Windows ジョブの `BISON` / `FLEX` 環境変数を通じて、makefw のコマンド上書き機構へ渡します。

## ジョブ実行フロー

```mermaid
flowchart TD
    subgraph linux ["Linux (OL8/OL9/OL10 ごとに同じ構成)"]
        l_base["base"]
        l_lib["cplat-lib"]
        l_test["cplat-test"]
        l_porter["porter-others"]
        l_script["script"]
        l_base --> l_lib
        l_base --> l_script
        l_lib --> l_test
        l_lib --> l_porter
    end

    subgraph windows ["Windows"]
        w_base["windows-base"]
        w_lib["windows-cplat-lib"]
        w_test["windows-cplat-test"]
        w_porter["windows-porter-others"]
        w_script["windows-script"]
        w_base --> w_lib
        w_lib --> w_test
        w_lib --> w_porter
    end

    docs["docs<br>(make gen + make doxy + make docs)"]
    verify["verify-gen"]
    coverage["coverage-merge<br>(always)"]
    warns["warnings-summary<br>(always: annotation + summary)"]
    deploy["deploy-pages<br>(main への push のみ)"]
    pages(["GitHub Pages"])

    linux_ol8["linux-ol8 の完了"]
    l_test --> linux_ol8
    l_porter --> linux_ol8
    l_script --> linux_ol8

    linux_ol8 --> verify
    docs --> verify

    linux --> coverage
    windows --> coverage

    linux --> warns
    windows --> warns
    docs --> warns

    linux --> deploy
    windows --> deploy
    docs --> deploy
    verify --> deploy

    deploy -->|アーティファクト統合| pages

    note_deploy["注: アーティファクト ストレージ経由で異なる OS 環境のファイルを統合<br>すべてのジョブ成功時のみ実行"]
    deploy --- note_deploy

    note_warns["注: warning artifact の有無を検知し、ジョブは成功のまま<br>annotation と Step Summary で通知"]
    warns --- note_warns
```

Figure: ジョブ実行フロー

ジョブの待ち合わせ (`needs`) は次のとおりです。

Table: 後段のジョブの待ち合わせと実行条件

| ジョブ | 待つジョブ | 実行の条件 |
|--------|-----------|-----------|
| `verify-gen` | `linux-ol8`、`docs` | 待つジョブが成功したとき |
| `coverage-merge` | `linux-ol8`、`linux-ol9`、`linux-ol10`、Windows の 5 ジョブ | `always()` (失敗があっても実行) |
| `warnings-summary` | Linux の 3 つの呼び出し、Windows の 5 ジョブ、`docs` | `always()` (失敗があっても実行) |
| `deploy-pages` | Linux の 3 つの呼び出し、Windows の 5 ジョブ、`docs`、`verify-gen` | main ブランチへの push のとき。待つジョブがすべて成功した場合だけ実行 |

`docs` は、ビルドとテストのジョブを待たずに並行して実行します。

## ジョブ間の受け渡し

OS ごとのジョブは、前段のジョブが作ったビルド成果物を受け渡しの成果物として受け取ります。

Table: ジョブ間の受け渡しの成果物

| 成果物 | 作るジョブ | 内容 |
|--------|-----------|------|
| `handoff-<os>-base` | `base` | `framework/testfw/lib` と、`base` の各 app の `prod/include`、`prod/lib`、`prod/cbin`、`test/lib`、`test/include`、`test/include_override` |
| `handoff-<os>-cplat-lib` | `cplat-lib` | cplat の `prod/include`、`prod/lib`、`prod/cbin`、`test/lib`、`test/include`、`test/include_override` |

- `<os>` は `linux-ol8`、`linux-ol9`、`linux-ol10`、`windows` です。
- `cplat-test` と `porter-others` は、`handoff-<os>-base` と `handoff-<os>-cplat-lib` の両方を受け取ります。Linux の `script` は `handoff-<os>-base` を受け取ります。
- テストの実行ファイル、`test/src`、`test/libsrc`、`obj/` は受け渡しません。
- 受け取ったジョブは、受け取った app を `make` しません。受け取った app を `make` すると、テストのソースの複製の記録がチェックアウトし直したソースと一致せず、テスト全体を作り直すためです。
- 受け渡しの成果物は、tar と zstd で 1 ファイルにまとめ、`actions/upload-artifact` の `archive: false` で保存します。まとめと展開は composite action `pack-handoff` と `unpack-handoff` が行います。
- 受け渡しの成果物は、警告のまとめと GitHub Pages の一覧の対象ではありません。

## 実行ステップ

### Linux のジョブ

`linux-build-and-test.yml` の 5 つのジョブは、共通して次の順に処理します。後段のジョブは、チェックアウトの後に前段の受け渡しの成果物を展開します。

1. **リポジトリのチェックアウト**
    - サブモジュールを含めて再帰的にチェックアウト

2. **Git safe directory 設定と環境変数の読み込み**
    - コンテナー内での Git 操作を許可
    - `.vscode/.env.linux` から app 環境変数を読み込み

3. **ビルド**
    - 担当する app だけを `make` でビルド
    - ビルド ログを `logs/linux-<os>-build-<job>.log` に保存
    - ビルド後に Windows のパスの長さを確認 (`Check Windows path budget`)

4. **テストの実行** (`script` 以外)
    - 担当する app の `make quicktest` を実行
    - テスト ログを `logs/linux-<os>-test-<job>.log` に保存

5. **アーティファクトのアップロード**
    - 受け渡しの成果物 (`handoff-*`)、テスト結果、警告、ビルド ログ、リソースの採取の結果をジョブごとに保存
    - 名前は [成果物の名前](#成果物の名前) を参照

`script` ジョブは `make bin-test` を実行し、ログを `logs/linux-<os>-bin-test.log` として `linux-<os>-bin-test-logs` に保存します。

`base` ジョブは、さらにツリー全体で 1 回だけ行う確認を実行します。

- スキルの同期 (`make skills`)
- `c_cpp_properties.json` の同期の確認
- app の環境変数の同期の確認 (`sync-app-env.sh --check`)

結果の `app/c_cpp_properties.warn` と `app/app_env.warn` は、`base` ジョブの警告として保存します。

OL8 の各ジョブ (`gen-manifest: true`) は、ビルドの後に生成ソースの一覧を `gen-manifest-build-<job>` として保存します。`verify-gen` ジョブが照合に使用します。

### docs ジョブ

ドキュメント生成は、ビルドとテストのジョブに並行して `docs` ジョブが担当します。OL8 のコンテナーで実行します。

1. **リポジトリのチェックアウト**
    - サブモジュールを含めて再帰的にチェックアウト
    - `make docs` が Markdown の author と date を `git log` から取得するため、全履歴 (`fetch-depth: 0`) を取得

2. **生成ソースの作成**
    - `make gen` を実行し、ログを `logs/linux-docs-gen.log` として `linux-docs-gen-logs` に保存
    - 生成ソースの一覧を `gen-manifest-gen` として保存

3. **ドキュメント生成と発行**
    - docsfw の npm モジュールと puppeteer のキャッシュを復元
    - `make doxy && make docs` を実行
    - `make` 系ターゲットは `MAKEFW_HOME` を必須で参照し、`make doxy` は `DOXYFW_HOME`、`make docs` は `DOCSFW_HOME` を参照

4. **ドキュメント アーティファクトのアップロード**
    - 中継用に `documentation-ja`、`documentation-en`、`documentation-doxygen` を分割して保存
    - ドキュメント警告を `docs-warns` として保存
    - HTML と docx を言語・種別ごとの SHA 付き artifact としても保存

#### 生成ソースの扱い

`gen/` 配下の自動生成ソースは Git の管理対象外であり、チェックアウト直後のワークスペースには存在しません。生成のタイミングは対象により異なります。

Table: 各 app の自動生成ソースと生成タイミング

| app | 生成物 | 生成のタイミング |
|-----|--------|----------------|
| `string-catalog-sample` | `prod/src/cmd/string-catalog-command-sample/gen/` | `app/string-catalog-sample/makepart.mk` のパース時 |
| `struct-meta` | `prod/libsrc/struct_meta/parse/gen/` | flex/bison のビルド規則 |
| `struct-meta` | `prod/src/cmd/struct-meta-sample/gen/` | ビルド済みの `prod/cbin/struct-meta-gen` を実行するビルド規則 |

`make doxy` の経路ではリーフ makefile をパースしないため、これらは生成されません。`docs` ジョブは `make gen` で、`prod/` 配下の生成ソースだけを先に作ります。生成にビルドが必要な app は、`appdeps.mk` の `APP_GEN_REQUIRES_BUILD` で宣言します。詳細は [生成ソースだけを作る (make gen)](../../../framework/makefw/docs/build-configurations.md#生成ソースだけを作る-make-gen) を参照してください。

`verify-gen` ジョブは、宣言の漏れを検出します。OL8 の各ジョブが作るフル ビルド後の生成ソースの一覧 (`gen-manifest-build-*`) をすべて取得して合わせ、重複を除いて並べ替えたうえで、`docs` ジョブの `make gen` 後の一覧 (`gen-manifest-gen`) と照合します。差分があれば失敗し、`deploy-pages` を止めます。

Doxygen 側に追加の設定は不要です。`framework/doxyfw/Doxyfile` の `EXCLUDE_PATTERNS` は `*/obj/*` のみであり、`gen/` を除外していません。特定の app で自動生成ソースを除外する場合は、その app の `Doxyfile.part` へ `EXCLUDE_PATTERNS` を全量で指定します。`Doxyfile.part` は共通 `Doxyfile` への単純連結であり、Doxygen は後から指定された設定を優先して解釈するため、`+=` による追記は使えません。

Windows 専用の生成物は対象外です。`app/cplat/prod/src/cmd/eventlog-register/` の `.mc` から `mc.exe` が生成する `gen/` は、Linux 環境でドキュメントを生成する構成上、成果物に含まれません。

### Windows のジョブ

Windows の 5 つのジョブ (`windows-base`、`windows-cplat-lib`、`windows-cplat-test`、`windows-porter-others`、`windows-script`) は、Linux と同じ役割分担です。待ち合わせと受け渡しも Linux と同じで、`windows-script` だけは前段を待ちません。基本的な処理の順序は次のとおりです。

1. **リポジトリのチェックアウトと環境変数の読み込み**
    - サブモジュールを含めて再帰的にチェックアウト
    - `.vscode/.env.windows` から app 環境変数を読み込み

2. **ツールのセットアップ**
    - composite action `setup-windows-tools` で、ジョブの用途に必要なツールを導入。詳細は [Windows のツールの導入](#windows-のツールの導入) を参照
    - `windows-base` だけは、チェックアウトの直後にツールを導入し、導入した Python で NBSP、app の `.gitignore`、Python の import 経路を検査してから app 環境変数を読み込み

3. **MSVC 環境のセットアップ**
    - カスタム スクリプト (`Add-VSBT-Env-x64.ps1`) で環境変数を設定

4. **ビルド**
    - 担当する app だけを `make` でビルド
    - ビルド ログを `logs/windows-build-<job>.log` に保存
    - C1060 (コンパイラのヒープ不足) の件数を集計

5. **テストの実行** (`windows-script` 以外)
    - 担当する app の `make quicktest` を実行
    - テスト ログを `logs/windows-test-<job>.log` に保存

6. **アーティファクトのアップロード**
    - 受け渡しの成果物 (`handoff-windows-*`)、テスト結果、警告、ビルド ログ、リソースの採取の結果をジョブごとに保存

`windows-script` ジョブは `make bin-test` を実行し、ログを `windows-bin-test-logs` に保存します。  
ツリー全体で 1 回だけ行う確認 (スキルの同期、`c_cpp_properties.json` と app の環境変数の同期の確認) は、`windows-base` ジョブが行います。

### coverage-merge ジョブ

このジョブは、Linux の 3 つの呼び出しと Windows の 5 ジョブの完了後に `if: always()` で実行され、OS ごとにカバレッジを合成します。`ubuntu-latest` で実行します。

**処理フロー**:

1. OS ごとに、`linux-<os>-test-results-*` と `windows-test-results-*` を `pattern` と `merge-multiple: true` で別々のディレクトリへ取得します。
2. 各ディレクトリで `framework/testfw/bin_internal/cobertura_merge.py` を実行し、`linux-ol8-coverage.xml`、`linux-ol9-coverage.xml`、`linux-ol10-coverage.xml`、`windows-coverage.xml` を作ります。
3. 作成したファイルを `coverage-merged` として保存します。

- テスト結果を作らないジョブ (`cplat-lib`、`script`) は対象になりません。
- 一部のジョブが失敗しても、得られた結果で合成します。`coverage.xml` が 1 つもない OS は飛ばします。
- Windows の `coverage.xml` の `<source>` はドライブ名だけのため、Linux 上で合成しても Windows 上で合成した場合と同じ相対のファイル名になります。

### warnings-summary ジョブ

このジョブは、Linux の 3 つの呼び出し (`linux-ol8` / `linux-ol9` / `linux-ol10`)、Windows の 5 ジョブ、`docs` の完了後に `if: always()` で実行されます。

**目的**:

- ビルドやドキュメント生成を最後まで実行します。
- warning artifact が存在する場合でも、ワークフロー自体の成功状態を維持して通知します。
- Pull Request でも `deploy-pages` に依存せず警告を確認できるようにします。

**処理フロー**:

1. workflow run にアップロードされた artifact 一覧を取得します。
2. 名前が `linux-ol8-warns-` / `linux-ol9-warns-` / `linux-ol10-warns-` / `windows-warns-` で始まる artifact と、`docs-warns` の有無を確認します。受け渡しの成果物 (`handoff-*`) は対象にしません。
3. warning artifact が存在する場合は warning annotation を出力し、Step Summary に対象 artifact 名を列挙します。
4. warning artifact が存在しない場合は Step Summary に「warning なし」を出力します。

### deploy-pages ジョブ

このジョブは、先行のジョブ (Linux の 3 つの呼び出し、Windows の 5 ジョブ、`docs`、`verify-gen`) がすべて完了した後に実行されます。

**実行条件**:

- `needs` に Linux の 3 つの呼び出し (`linux-ol8`、`linux-ol9`、`linux-ol10`)、Windows の 5 ジョブ、`docs`、`verify-gen` を指定し、すべてが成功するまで待機
- `if: github.ref == 'refs/heads/main' && github.event_name == 'push'` により、main ブランチへの push 時のみ実行

**処理フロー**:

1. **リポジトリの sparse checkout**
    - `index.html` のタイトル解決に必要な `bin` と `.vscode` だけを取得 (サブモジュールは取得しない)

2. **アーティファクトのダウンロード**
    - OS ごとのテスト結果 (`linux-ol8-test-results-*`、`linux-ol9-test-results-*`、`linux-ol10-test-results-*`、`windows-test-results-*`) を、`pattern` と `merge-multiple: true` で OS ごとに 1 つのディレクトリへ集約
    - OS ごとのビルド ログ (`linux-ol8-logs-*` など) も同じ方法で集約
    - ドキュメント アーティファクト (`documentation-ja` / `documentation-en` / `documentation-doxygen`) をダウンロードして `pages/` へ結合
    - ビルド警告アーティファクト (`linux-ol8-warns-*` / `linux-ol9-warns-*` / `linux-ol10-warns-*` / `windows-warns-*`) は、OS ごとに前方一致する artifact が存在する場合のみ集約
    - 各テストの `results/` は `app/<name>/` の下の別々のパスにあり、集約しても衝突しません。

3. **アーティファクトの整理と統合**
    - OS ごとにテスト結果とテスト ログを `linux-ol8-test-results.zip` / `linux-ol9-test-results.zip` / `linux-ol10-test-results.zip` / `windows-test-results.zip` にアーカイブ
    - OS ごとにビルド ログを `linux-ol8-logs.zip` / `linux-ol9-logs.zip` / `linux-ol10-logs.zip` / `windows-logs.zip` にアーカイブ
    - ビルド警告は、存在する OS のみ `linux-ol8-warns.zip` / `linux-ol9-warns.zip` / `linux-ol10-warns.zip` / `windows-warns.zip` にアーカイブ
    - アーカイブを `pages/artifacts/` に配置
    - `pages/` 配下のドキュメントと統合

    ジョブごとの成果物を OS ごとに集約するため、Pages に配置する zip の名前はジョブの分割に影響されません。スクリプトのテストのログ (`*-bin-test-logs`) と受け渡しの成果物は、zip の対象にしません。

4. **GitHub Pages へのデプロイ**
    - 閲覧用の HTML を `pages/` に保持
    - 英語版の文書、日本語の詳細版の DOCX、Doxygen の中間ファイルを除外
    - `pages/` の総量と内訳を実行ログに記録
    - 統合した `pages/` を GitHub Pages artifact として保存し、大きさをジョブの概要に記録して公開

Pages に配置する対象と容量の考え方は、[Pages の配置対象](#pages-の配置対象) と [Pages の容量](#pages-の容量) を参照してください。

**アーティファクト ストレージの役割**:

GitHub Actions のアーティファクト ストレージを中継ストレージとして使用することで、異なる OS 環境 (Linux、Windows) で生成されたファイルを 1 つのジョブに集約します。

```mermaid
flowchart LR
    jobs["各ジョブ<br>(Linux OL8/OL9/OL10/Windows/docs)"]
    storage[("アーティファクトストレージ<br>(中継)")]
    deploy["deploy-pages"]
    pages(["GitHub Pages"])

    jobs -->|upload| storage
    storage -->|download| deploy
    deploy -->|publish| pages
```

Figure: アーティファクト ストレージの役割

## ビルドの並列度

Linux と Windows の Build とテストのステップは、次の 2 つを除いて、`MAKEFW_CPU_BUDGET` に 8 を指定します。論理 CPU が 4 個のランナーでは、`make -j4` になり、論理 CPU を使い切る値です。

Linux の `cplat-test` と `porter-others` の Build だけは、6 (`make -j3`) を指定します。`mock_cplat.h` を読み込むテストは、1 つのコンパイルで 4.2〜4.8 GB のメモリを使います。4 つ重なると、ランナーのメモリ (16 GB) を超えるためです。

Windows では、値を大きくすると、CPU を取り合うだけでなく空きメモリが減ります。12 (`make -j5`) のとき、9 回の実行での空きメモリの最小値は 687 MB でした。  
予算と並列度の関係は [並列ビルド](../../../framework/makefw/docs/build-configurations.md#並列ビルド) を参照してください。

## 失敗したジョブの再実行

ランナーとの通信が切れてジョブが失敗した場合は、失敗したジョブだけをやり直します。

- **見分け方**: 失敗したジョブの注釈に、`The hosted runner lost communication with the server.` があります。`gh run view <実行の番号>` でも表示されます。
- **再実行**: 次のコマンドで、失敗したジョブと、それを待つ後段のジョブだけをやり直します。

    ```bash
    gh run rerun <実行の番号> --failed
    ```

- **期限**: 実行から 1 日以内です。ジョブの間で受け渡すビルドの成果物が 1 日で消えるためです。過ぎた場合は、`--failed` を付けずに全体をやり直します。
- **再実行しない場合**: 注釈がない失敗は、テストやビルドの失敗として原因を調べます。
- **`deploy-pages` のジョブの失敗**: Pages の成果物が重複して失敗することがあるため、全体をやり直します。

サブモジュールの取得の警告 (`Connection timed out after 300xxx milliseconds`) は、`actions/checkout` が自動で再試行します。ジョブが成功していれば、対処は不要です。  
この問題でジョブが失敗した場合か、3 回続けて CI に警告が出た場合に、残課題として起票します。

## GitHub Pages デプロイ

main ブランチへの push 時に、`deploy-pages` ジョブがドキュメントとテスト結果を統合して GitHub Pages に自動公開します。

### 使用アクション

```yaml
- name: Upload Pages artifact
  uses: actions/upload-pages-artifact@v5
  with:
    path: ./pages

- name: Deploy to GitHub Pages
  id: deployment
  uses: actions/deploy-pages@v5
```

### 設定詳細

Table: deploy-pages アクションの設定パラメーター

| パラメーター | 値 | 説明 |
|-----------|-----|------|
| path | `./pages` | Pages artifact に格納するディレクトリ |
| environment | `github-pages` | デプロイ先の environment |

`actions/deploy-pages` は `github-pages` という名前の artifact を 1 つだけデプロイします。  
artifact を分割して 1 つのサイトへ配置する手段はないため、1 GB 上限への対処はペイロードの削減に限られます。

### デプロイ条件

- **実行される場合**: main ブランチへの push
- **実行されない場合**: Pull Request (PR のレビュー時はアーティファクトで確認)

### Pages に配置される内容

`deploy-pages` ジョブにより、以下の内容が Pages に統合配置されます:

```
https://<username>.github.io/<repository>/
+-- index.html                        # エントリ ページ
+-- doxygen/                          # Doxygen 生成 HTML
|   +-- index.html
+-- ja/html/                          # Markdown ドキュメント ja (閲覧用)
+-- ja/docx/                          # Markdown ドキュメント ja の DOCX
+-- ja-details/html/                  # Markdown ドキュメント ja-details (閲覧用)
+-- artifacts/
|   +-- linux-ol8-test-results.zip    # Linux OL8 テスト結果 + make test ログ (固定 URL)
|   +-- linux-ol9-test-results.zip    # Linux OL9 テスト結果 + make test ログ (固定 URL)
|   +-- linux-ol10-test-results.zip   # Linux OL10 テスト結果 + make test ログ (固定 URL)
|   +-- windows-test-results.zip      # Windows テスト結果 + make test ログ (固定 URL)
|   +-- linux-ol8-logs.zip            # Linux OL8 ビルドログ (固定 URL)
|   +-- linux-ol9-logs.zip            # Linux OL9 ビルドログ (固定 URL)
|   +-- linux-ol10-logs.zip           # Linux OL10 ビルドログ (固定 URL)
|   +-- windows-logs.zip              # Windows ビルドログ (固定 URL)
|   +-- linux-ol8-warns.zip           # Linux OL8 ビルド警告詳細 (警告がある場合のみ)
|   +-- linux-ol9-warns.zip           # Linux OL9 ビルド警告詳細 (警告がある場合のみ)
|   +-- linux-ol10-warns.zip          # Linux OL10 ビルド警告詳細 (警告がある場合のみ)
|   +-- windows-warns.zip             # Windows ビルド警告詳細 (警告がある場合のみ)
|   +-- docs-warns.zip                # ドキュメント警告詳細 (警告がある場合のみ)
```

**固定 URL の利点**:

- テスト結果アーカイブとビルド ログは常に同じファイル名で配置されるため、固定 URL でアクセス可能です。
- ドキュメントへのリンクをハード コードしても、更新後も同じ URL でアクセスできます。

#### Pages の配置対象

Pages には、閲覧の対象と、閲覧中に個別に取得する成果物を配置します。一式をまとめたアーカイブは配置しません。

Table: 成果物の区分と GitHub Pages への配置有無および取得先

| 区分 | Pages | 取得先 |
|------|-------|--------|
| 日本語の閲覧用 HTML (`ja/html`、`ja-details/html`) | 配置する | Pages 上で閲覧 |
| 日本語の通常版の個別の DOCX (`ja/docx`) | 配置する | 各 HTML ページの Word アイコン |
| 日本語の詳細版の個別の DOCX (`ja-details/docx`) | 配置しない | コミット固有の run artifact |
| 英語版の HTML と DOCX (`en`、`en-details`) | 配置しない | コミット固有の run artifact |
| Doxygen の HTML (`doxygen`) | 配置する | Pages 上で閲覧 |
| Doxygen の `.map` と `.md5` (HTML から使われない中間ファイル) | 配置しない | `documentation-doxygen` artifact |
| HTML と DOCX の一式をまとめた zip | 配置しない | コミット固有の run artifact |
| テスト結果とビルド ログの zip | 配置する | Pages から固定 URL で取得 |
| `.warn` アーカイブ | 配置する (内容がある場合) | Pages から固定 URL で取得 |

通常版の HTML ページのヘッダーには Word アイコンを表示し、同名の DOCX へ `../docx/<名前>.docx` でリンクします。  
アイコンは、リンク先のファイルがあることを確かめてから表示するため、DOCX を配置しない詳細版のページには出ません。  
一式をまとめた zip は閲覧に使用せず、run artifact に同じ内容が存在します。エントリ ページには「ドキュメントのダウンロード」として、生成元 workflow run へのリンクを掲載します。

`Stage language-split documentation` ステップは、各言語の `html` と `docx` を同じ階層で中継します。

#### Pages の容量

GitHub Pages の artifact 上限は 1 GB です。`deploy-pages` は `github-pages` という名前の artifact を 1 つだけ公開するため、分割はできません。上限内に収めるのは構成の要件です。

容量を抑えるため、次の 3 つを守ります。

**閲覧に使用しないアーカイブを配置しない**

zip はすでに圧縮済みであり、Pages artifact の tar.gz ではこれ以上圧縮されません。閲覧用ディレクトリと同じ内容の zip を併置すると、そのまま二重の容量になります。個別の DOCX は各ページから参照するため配置しますが、一式をまとめた zip は配置しません。

**すべての版の文書を配置しない**

配置する文書は、日本語の HTML、日本語の通常版の DOCX、Doxygen の HTML に限ります。英語版の文書と、日本語の詳細版の DOCX は CI で作りますが、run artifact だけに保存します (保存期間は 90 日)。

**生成の中間ファイルを配置しない**

Doxygen が図ごとに作る `.map` と `.md5` は、HTML から使われないため、配置の前に削除します。  
docsfw は DOCX 用の画像を発行先の外へ集約します。詳細は [図キャッシュ](../../../framework/docsfw/docs/diagram-cache.md) を参照してください。HTML では図をインライン SVG として埋め込むため、画像ファイルは閲覧に不要です。

`Check Pages artifact size` ステップが、保存された artifact の圧縮後の大きさを、ジョブの概要 (Step Summary) に記録します。`deploy-pages` が上限と比べる値と同じものです。  
上限の 80% を超えると警告の注釈を出し、配置は続けます。大きさを取得できない場合も、警告を出して配置を続けます。

`Report Pages payload size` ステップは、展開した後の `pages/` の総量と内訳をログに記録します。上限に近づいた場合は、このログで内訳を確認します。

Pages の `index.html` は、配置したドキュメントへのリンク、生成元 workflow run へのリンク、「テスト結果とビルド ログ」の一覧を掲載します。  
これらとは別に、存在する場合のみ「ビルド・ドキュメント警告詳細」として `.warn` アーカイブを表示します。  
`docs-warns.zip` には `docs.warn` と `app/**/doxy*.warn` がまとめて格納されます。

`index.html` のタイトルは `app/general/bin_internal/resolve-site-name.sh` が `.vscode/pub_markdown.config.yaml` の `siteName` から解決した名前を利用します。MkDocs による動的発行のサイト名と定義元が同一であり、`deploy-pages` ジョブはこの解決のために `app/general/bin_internal` と `.vscode` だけを sparse checkout します。  
同じ解決を `.jenkins/inner-build.sh` も利用するため、GitHub Actions と Jenkins のエントリ ページは同じ名前になります。

### GitHub リポジトリ設定

GitHub Pages を有効にするには、リポジトリ設定で次の操作を行います。

1. Settings → Pages を開く
2. Source で「GitHub Actions」を選択

`deploy-pages` ジョブは `environment: github-pages` と `pages: write`、`id-token: write` の権限で発行します。gh-pages ブランチは使いません。

公開後、`https://<username>.github.io/<repository>/` でアクセス可能になります。

## アーティファクト

CI 実行時に生成されるファイルをアーティファクトとして保存し、後から確認できます。

### 成果物の名前

1 つの実行の中で同じ名前の成果物は保存できないため、ビルドとテストのジョブごとの成果物は、名前の末尾にジョブの名前 (`<job>`: `base`、`cplat-lib`、`cplat-test`、`porter-others`) を付けます。

Table: ビルドとテストのジョブが作る成果物の名前

| 種別 | 名前 |
|------|------|
| テスト結果 | `linux-<os>-test-results-<job>`、`windows-test-results-<job>` |
| 警告 | `linux-<os>-warns-<job>`、`windows-warns-<job>` |
| ビルド ログ | `linux-<os>-logs-<job>`、`windows-logs-<job>` |
| スクリプトのテストのログ | `linux-<os>-bin-test-logs`、`windows-bin-test-logs` (`script` ジョブだけが作る) |
| リソースの採取 | `linux-<os>-resource-samples-<job>`、`windows-resource-samples-<job>` |
| 生成ソースの一覧 | `gen-manifest-build-<job>` (OL8 の各ジョブ)、`gen-manifest-gen` (`docs`) |
| ジョブ間の受け渡し | `handoff-<os>-base`、`handoff-<os>-cplat-lib` |
| カバレッジの合成の結果 | `coverage-merged` |

`linux-<os>` の `<os>` は `ol8` / `ol9` / `ol10` です。  
ログのファイルの名前にもジョブの名前を付けます (例: `logs/linux-ol8-build-base.log`)。  
Pages に配置する zip の名前 (`<os>-test-results.zip`、`<os>-logs.zip`、`<os>-warns.zip`) には、ジョブの名前を付けません。

### ジョブ間アーティファクト (中継用)

ジョブ間でファイルを受け渡すためのアーティファクトです。テスト結果、ビルド ログ、ビルド警告は `deploy-pages` ジョブで OS ごとに統合されます。

#### テスト結果

Linux のジョブの例です。Windows も同じ構成で、名前は `windows-test-results-<job>`、ログは `logs/windows-test-<job>.log` です。

```yaml
- name: Upload test results artifacts
  uses: actions/upload-artifact@v7
  with:
    name: linux-${{ inputs.os-name }}-test-results-base
    path: |
      app/**/results/
      logs/linux-${{ inputs.os-name }}-test-base.log
    if-no-files-found: warn
```

`cplat-lib` と `script` はテストの結果を作らないため、テスト結果の成果物を作りません。  
`deploy-pages` と `coverage-merge` は、`linux-<os>-test-results-*` のように前方一致する成果物を `merge-multiple: true` で 1 つのディレクトリへ集めます。

#### ドキュメント

```yaml
- name: Upload Japanese documentation
  uses: actions/upload-artifact@v7
  with:
    name: documentation-ja
    path: staging/documentation-ja/
    if-no-files-found: warn
```

`documentation-en` と `documentation-doxygen` も同じ手順でアップロードします。  
言語と doxygen で分けているのは、HTML、DOCX、それらの zip を 1 つの `documentation` artifact にまとめると GitHub Pages の 1 GB 上限を超えたためです。  
`deploy-pages` は `documentation-ja` と `documentation-doxygen` だけを取得します。`documentation-en` は Pages に配置しません。

含まれるファイル:

- `documentation-ja` - `pages/ja` と `pages/ja-details` の `html` と `docx`
- `documentation-en` - `pages/en` と `pages/en-details` の `html` と `docx`
- `documentation-doxygen` - `pages/doxygen`、存在する場合は `pages/artifacts/docs-warns.zip`

日本語の詳細版の DOCX も `documentation-ja` に含まれます。Pages には配置しないため、`deploy-pages` が取得した後に削除します。

#### ビルド警告

```yaml
- name: Upload build warnings
  uses: actions/upload-artifact@v7
  with:
    name: linux-${{ inputs.os-name }}-warns-base
    path: |
      app/app_env.warn
      app/c_cpp_properties.warn
      app/**/prod/**/*.warn
      app/**/test/**/*.warn
      framework/**/*.warn
    if-no-files-found: ignore
```

`.warn` は警告が出力された場合のみ生成され、警告が存在しないジョブではアーティファクト自体が作成されません。  
`app/c_cpp_properties.warn` は、`INCDIR` と `SYSTEM_INCDIR` では `makepart.mk`、`app/makepart.mk`、`app/*/**/makepart.mk`、`DEFINES` では `makepart.mk`、`app/makepart.mk`、`app/*/makepart.mk` の同期結果と `.vscode/c_cpp_properties.json` の不一致を知らせる dry-run 警告です。`app/app_env.warn` は、app の環境変数の同期の確認の警告です。この 2 つは、ツリー全体で 1 回だけ行う確認を担当する `base` ジョブ (Windows は `windows-base`) の警告として保存します。

警告の成果物は、ジョブごとに名前の末尾にジョブの名前が付きます (例: `linux-ol8-warns-base`、`windows-warns-porter-others`)。警告の取得は、OS ごとに `linux-<os>-warns-*` / `windows-warns-*` の前方一致で行います。

- `warnings-summary` ジョブは、前方一致する成果物と `docs-warns` を検知し、warning annotation と Step Summary で通知します。警告があっても workflow 自体は成功のままです。
- `deploy-pages` は、実行中の workflow run に前方一致する成果物が存在するか OS ごとに確認し、存在するものだけをダウンロードして `<os>-warns.zip` にまとめます。

#### ドキュメント警告

```yaml
- name: Upload documentation warnings
  uses: actions/upload-artifact@v7
  with:
    name: docs-warns
    path: |
      docs.warn
      app/**/doxy*.warn
    if-no-files-found: ignore
```

`docs.warn` は `make docs` 実行時の警告ファイルで、リポジトリ ルートに生成されます。`doxy*.warn` は各 app 配下に生成される Doxygen 警告ファイルです。`Create artifact archives` ステップではこれらをまとめて `pages/artifacts/docs-warns.zip` にアーカイブします。`warnings-summary` ジョブでは `docs-warns` artifact の有無も集約対象に含めます。

### 履歴管理用アーティファクト (コミット固有)

過去のビルドを参照するためのアーティファクトです。

#### HTML ドキュメント

言語ディレクトリごとに個別の artifact として保存されます (100MB 制限対策)。

```yaml
- name: Upload html artifacts (doxygen)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-html-doxygen-${{ github.sha }}
    path: docs/doxygen/
    if-no-files-found: warn

- name: Upload html artifacts (ja)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-html-ja-${{ github.sha }}
    path: docs/ja/html/
    if-no-files-found: warn

- name: Upload html artifacts (en)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-html-en-${{ github.sha }}
    path: docs/en/html/
    if-no-files-found: warn

- name: Upload html artifacts (ja-details)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-html-ja-details-${{ github.sha }}
    path: docs/ja-details/html/
    if-no-files-found: warn

- name: Upload html artifacts (en-details)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-html-en-details-${{ github.sha }}
    path: docs/en-details/html/
    if-no-files-found: warn
```

#### docx ドキュメント

言語ディレクトリごとに個別の artifact として保存されます (100MB 制限対策)。

```yaml
- name: Upload docx artifacts (ja)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-docx-ja-${{ github.sha }}
    path: docs/ja/docx/
    if-no-files-found: warn

- name: Upload docx artifacts (en)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-docx-en-${{ github.sha }}
    path: docs/en/docx/
    if-no-files-found: warn

- name: Upload docx artifacts (ja-details)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-docx-ja-details-${{ github.sha }}
    path: docs/ja-details/docx/
    if-no-files-found: warn

- name: Upload docx artifacts (en-details)
  uses: actions/upload-artifact@v4
  with:
    name: ${{ github.event.repository.name }}-docs-docx-en-details-${{ github.sha }}
    path: docs/en-details/docx/
    if-no-files-found: warn
```

### アーティファクトの確認方法

1. GitHub リポジトリの Actions タブを開く
2. 対象のワークフロー実行を選択
3. 「Artifacts」セクションからダウンロード

Pull Request 時はアーティファクトをダウンロードしてローカルでドキュメントやテスト結果を確認できます。

## 認証

GitHub Container Registry (ghcr.io) からのイメージ取得には `GITHUB_TOKEN` を使用します。

```yaml
credentials:
  username: ${{ github.actor }}
  password: ${{ secrets.GITHUB_TOKEN }}
```

## ローカルでの動作確認

CI と同等のビルドとテストをローカルで実行できます。

### Linux 環境

```bash
# ビルド
make

# テスト実行
make test

# ドキュメント生成
make doxy
make docs
```

### Windows 環境

```powershell
# ビルド
make

# テスト実行
make test
```

**注意**: Windows 環境では、事前に必要な環境設定を行う必要があります。詳細はルート [README](../../../README.md) の「Windows 環境における注意事項」を参照してください。

## 関連ドキュメント

- [デモ用 app の構成](demo-app-composition.md) - このリポジトリで組み合わせる app と依存関係
- [VS Code と CI の環境変数メンテナンス手順](../../general/docs/vscode-variables.md) - `app` 配下の構成から更新対象を判断する手引き
- [テスト チュートリアル](../../general/docs/testing-tutorial.md) - テストの書き方
- [ビルド設計](../../general/docs/build-design.md) - makefile の一般的な構成
- [Oracle Linux コンテナー](https://github.com/Hondarer/oracle-linux-container) - 開発コンテナーの詳細
