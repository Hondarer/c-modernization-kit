<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-18 12:43:49 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261217-ci-windows-job-limit-overview.md`、`261217-ci-windows-job-limit-discussion.md`、`261217-ci-windows-job-limit-lightadr.md` (削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` がある場合はそこから進行位置を確認し、なければ単体の最終仕様として扱います。
-->

# 261217 CI の Windows のジョブの上限 最終仕様

## 目的と受入条件

GitHub Actions の CI のビルドとテストのジョブを分割し、各ジョブを 1 ジョブの上限 (360 分) に余裕をもって収めます。

- 対象は、Windows のジョブと Linux のジョブ (ol8、ol9、ol10) です。docs のジョブは変えません。
- 受入条件: 分割の後の Windows と Linux の各ジョブが 240 分以下であることを、変更の後の 3 回の実行のすべてで満たすこと。
- ビルドの時間そのものを減らす調査は、この仕様の範囲外とし、残課題一覧に記録します。

> [!NOTE]
> 分割の前の直近の実行 (50029481440) の所要時間は、Windows 342 分、ol8 311 分、ol10 254 分、ol9 222 分です。

## ジョブの構成

### 5 つのジョブ

各 OS のビルドとテストを、次の 5 ジョブに分けます。

| ジョブ | 担当 | 待つジョブ | make の呼び方 |
| --- | --- | --- | --- |
| base | framework/testfw と、cplat に依存しない app | なし | `make -C framework/testfw quicktest`、各 app の `make -C app/<name> quicktest` |
| cplat-lib | cplat の prod と mock のライブラリ | base | `make -C app/cplat/prod`、`make -C app/cplat/test/libsrc` |
| cplat-test | cplat のテストの実行ファイルのビルドと実行 | cplat-lib | `make -C app/cplat/test/src quicktest` |
| porter-others | porter と、cplat に依存するほかの app | cplat-lib | 各 app の `make -C app/<name> quicktest` |
| script | スクリプトのテスト (`make bin-test`) | Linux は base、Windows はなし | `make bin-test` |

- cplat-test と porter-others は、base と cplat-lib の両方の受け渡しを受け取ります。
- 後段のジョブは、受け取った app を make しません。受け取った app を make すると、テストのソースの複製の記録がチェックアウトし直したソースと一致せず、テスト全体を作り直すためです。
- `make -C app/cplat/test` (1 段上) は `test/libsrc` も巡回するため、cplat-test では使いません。

### app の割り当て

app の割り当ては、各 app の `appdeps.mk` の `APP_DEPS` から、ワークフローの中で決めます。固定の一覧は持ちません。

- cplat を直接にも間接にも依存先に持たない app は base に、持つ app は porter-others に割り当てます。cplat 自身は cplat-lib と cplat-test に割り当てます。
- base の中と porter-others の中の make の順序は、`resolve_app_deps.sh --app-order` の順に従います。
- 2026-12-18 時点の割り当ては次のとおりです。
    - base: c-modernization-kit、cjson、doxygen-sample、general、lua、openssl、sqlite、zlib
    - porter-others: calc、calc.net、empty-lib、override-sample、porter、process-orchestration-sample、service-sample、string-catalog-sample、struct-meta、subfolder-sample、tutorial

### Linux の 3 つの OS の定義

- Linux の 1 つの OS の 5 ジョブは、再利用可能なワークフロー (`.github/workflows/linux-build-and-test.yml`、`on: workflow_call`) に定義します。
- `ci.yml` は、ol8、ol9、ol10 ごとにこのワークフローを呼び出します。入力は OS の名前、コンテナーのイメージ、生成ソースの一覧を作るかどうか (ol8 だけ `true`) です。
- `needs` は同じ OS の中だけで効き、1 つの OS が失敗してもほかの OS のジョブは最後まで動きます (今の `fail-fast: false` と同じ扱い)。
- Windows の 5 ジョブは、`ci.yml` に直接書きます。

### ジョブの名前

| 種別 | 名前 |
| --- | --- |
| Linux の呼び出し (ci.yml) | `linux-ol8`、`linux-ol9`、`linux-ol10` |
| Linux のジョブ (再利用可能なワークフローの中) | `base`、`cplat-lib`、`cplat-test`、`porter-others`、`script` (画面では `linux-ol8 / base` のように表示) |
| Windows のジョブ | `windows-base`、`windows-cplat-lib`、`windows-cplat-test`、`windows-porter-others`、`windows-script` |
| 後段のジョブ | `docs`、`verify-gen`、`coverage-merge` (新設)、`warnings-summary`、`deploy-pages` |

main にはブランチ保護がなく、ジョブの名前の変更が必須のチェックに影響しないことを確認済みです。

### 後段のジョブの待ち合わせ

| ジョブ | 待つジョブ | 実行の条件 |
| --- | --- | --- |
| `verify-gen` | `linux-ol8`、`docs` | 今と同じ |
| `coverage-merge` | `linux-ol8`、`linux-ol9`、`linux-ol10`、Windows の 5 ジョブ | `always()` (失敗があっても動く) |
| `warnings-summary` | Linux の 3 つの呼び出し、Windows の 5 ジョブ、`docs` | 今と同じ (`always()`) |
| `deploy-pages` | Linux の 3 つの呼び出し、Windows の 5 ジョブ、`docs`、`verify-gen` | 今と同じ (main への push のとき) |

## ジョブの間の受け渡し

### 受け渡す内容

| 受け渡し | 作るジョブ | 内容 |
| --- | --- | --- |
| `handoff-<os>-base` | base | `framework/testfw/lib`、base の各 app の `prod/include`、`prod/lib`、`prod/cbin`、`test/lib`、`test/include`、`test/include_override` |
| `handoff-<os>-cplat-lib` | cplat-lib | cplat の `prod/include`、`prod/lib`、`prod/cbin`、`test/lib`、`test/include`、`test/include_override` |

- `<os>` は `linux-ol8`、`linux-ol9`、`linux-ol10`、`windows` です。
- テストの実行ファイル、`test/src`、`test/libsrc`、`obj/` は受け渡しません。
- 存在しないディレクトリは飛ばします。
- Linux の script のジョブは `handoff-<os>-base` を受け取ります。`make bin-test` が読む 4 つのライブラリ (`app/{cjson,zlib,lua,sqlite}/prod/lib/lib<name>_app.so`) を含みます。

### 受け渡しの方式

- 受け渡す内容は、tar と zstd (`-T0 -3`) で 1 ファイルにまとめ、`actions/upload-artifact` の `archive: false` で保存します。受け取る側は、`actions/download-artifact` で取得し、ワークスペースの同じ相対パスへ展開します。
- tar はファイルの時刻を保ちます。
- 受け渡し用の成果物は、警告のまとめと GitHub Pages の一覧の対象にしません。

> [!NOTE]
> 測定では、圧縮後 2 GiB の受け渡しは Windows で約 130 秒、Linux で約 89 秒でした。Windows の受け渡しの量は約 3.5 GiB の見込みで、この範囲に収まります。

## 各ジョブの共通の手順

### 準備

- すべてのジョブは、今と同じく全ツリーをチェックアウトし (`submodules: recursive`)、`Load app environment` で環境変数を読み込みます。
- Linux のジョブは、今と同じコンテナーのイメージと `MAKEFW_GCC_DEBUG_COMPRESSION` を使います。
- make の並列度の予算 (`MAKEFW_CPU_BUDGET`) は、ステップごとに今と同じ値にします (Linux のビルドとテストは 8、Windows のビルドは 12、Windows のテストは 8)。
- Windows の各ジョブは、MSVC の環境の設定 (`Setup MSVC environment`) と `TESTFW_WINDOWS_VARIANTS=md` を今と同じく指定します。

### Windows のツールの導入

- Windows のツールの導入 (WinFlexBison、NASM、Strawberry Perl、OpenCppCoverage、ReportGenerator、Pandoc、pandoc-crossref、Doxygen、doxybook2、Puppeteer のブラウザーの設定、docsfw の npm、livedocs の Python のキャッシュ) は、共通の手順 1 か所 (リポジトリの中の composite action) にまとめます。
- 5 つの Windows のジョブのすべてで、同じツールを導入します。
- バージョンと SHA-256 は、今と同じく `ci.yml` のワークフローの `env` を源泉とします。

### ツリー全体で 1 回だけ行う確認

ルートの `make` が行う次の 3 つの確認は、各 OS の base のジョブで 1 回ずつ実行します。

- スキルの同期 (`make skills`)
- `c_cpp_properties.json` の同期の確認 (`app/makefile` の確認と同じスクリプト)
- app の環境変数の同期の確認 (`sync-app-env.sh --check`。終了コード 3 は警告として扱う)

結果の `app/c_cpp_properties.warn` と `app/app_env.warn` は、base のジョブの警告として保存します。ほかのジョブでは実行しないため、同じ警告は重複しません。

### ジョブごとに行う処理

- 警告 (`*.warn`)、ログ、テストの結果 (`app/**/results/`)、リソースの採取の結果は、各ジョブで保存します。
- Linux の Windows のパスの長さの確認 (`Check Windows path budget`) は、ビルドを行う各 Linux のジョブで、ビルドの後に実行します。判定はファイルの単位のため、各ジョブが通れば全体も通ります。
- ビルドのディスクの使用量の記録と、Windows の C1060 の件数の集計は、各ジョブで行います。

## 成果物の名前

1 つの実行の中で同じ名前の成果物は保存できないため、ジョブごとの成果物は、今の名前の後ろにジョブの名前を付けます。

| 種別 | 今の名前 | 分割の後の名前 |
| --- | --- | --- |
| テストの結果 | `linux-<os>-test-results`、`windows-test-results` | `linux-<os>-test-results-<job>`、`windows-test-results-<job>` |
| 警告 | `linux-<os>-warns`、`windows-warns` | `linux-<os>-warns-<job>`、`windows-warns-<job>` |
| ログ | `linux-<os>-logs`、`windows-logs` | `linux-<os>-logs-<job>`、`windows-logs-<job>` |
| スクリプトのテストのログ | `linux-<os>-bin-test-logs`、`windows-bin-test-logs` | 今と同じ (script のジョブだけが作る) |
| リソースの採取 | `linux-<os>-resource-samples`、`windows-resource-samples` | `linux-<os>-resource-samples-<job>`、`windows-resource-samples-<job>` |
| 生成ソースの一覧 | `gen-manifest-build` | `gen-manifest-build-<job>` (ol8 の各ジョブ) |
| カバレッジの合成の結果 | なし | `coverage-merged` (新設) |

ログのファイルの名前にも、ジョブの名前を付けます (例: `logs/linux-ol8-build-base.log`)。

### 受け取る側の変更

- `deploy-pages` は、`pattern` (`linux-<os>-test-results-*` など) と `merge-multiple: true` で OS ごとに 1 つのディレクトリへ集めます。
- 各テストの `results/` は `app/<name>/` の下の別々のパスにあり、衝突しません。
- GitHub Pages に置く zip の名前 (`<os>-test-results.zip`、`<os>-logs.zip`、`<os>-warns.zip`) は変えません。
- `warnings-summary` の追跡の対象と、`deploy-pages` の警告の成果物の検出は、完全一致から前方一致 (`linux-<os>-warns-`、`windows-warns-`) に改めます。

## 生成ソースの一覧の照合

- ol8 の各ジョブは、ビルドの後に `list-generated-sources.sh` で、自分のツリーの生成ソースの一覧を作り、`gen-manifest-build-<job>` として保存します。
- `verify-gen` は、`gen-manifest-build-*` をすべて取得して合わせ、重複を除いて並べ替えてから、`docs` のジョブの `make gen` の一覧 (`gen-manifest-gen`) と照合します。

> [!NOTE]
> 2026-12-18 時点で生成ソースを持つ app は struct-meta と string-catalog-sample だけで、どちらも porter-others が作ります。ほかのジョブの一覧は空になります。

## カバレッジの合成

新設する `coverage-merge` のジョブ (`ubuntu-latest`) が、OS ごとにカバレッジを合成します。

1. OS ごとに、`linux-<os>-test-results-*` と `windows-test-results-*` を `pattern` と `merge-multiple: true` で別々のディレクトリへ取得します。
2. 各ディレクトリで `python3 framework/testfw/bin_internal/cobertura_merge.py <ディレクトリ>` を実行し、`linux-ol8-coverage.xml`、`linux-ol9-coverage.xml`、`linux-ol10-coverage.xml`、`windows-coverage.xml` を作ります。
3. 4 つのファイルを `coverage-merged` として保存します。

- テストの結果のないジョブ (cplat-lib、script) は対象になりません。
- 一部のジョブが失敗しても、得られた結果で合成します。結果が 1 つもない OS は飛ばします。

> [!NOTE]
> Windows の `coverage.xml` の `<source>` はドライブ名 (`D:`) だけです。Linux の上で合成しても、Windows の上で合成した場合と同じ相対のファイル名になります。実行 50029481440 の Windows の結果 (`coverage.xml` 218 個) で確認済みです。

## 同時に走るジョブの数

- 分割の後の 1 回の実行は 25 ジョブです (Windows 5、Linux 3 × 5、docs、verify-gen、coverage-merge、warnings-summary、deploy-pages)。
- 同時に走るジョブの数は、GitHub の標準のランナーの上限 (Free のプランで 20) を、CI 2 本の並列の最悪の場合に超えることがあります。超えたジョブは待ち行列に入るだけのため、受け入れます。構成は変えません。

## 所要時間の見積もり

分割の前の実行のログの単位の時間から見積もった値です。受け渡しとジョブの準備で、各ジョブに数分が加わります。

| ジョブ | Windows | ol8 | ol9 | ol10 |
| --- | ---: | ---: | ---: | ---: |
| base | 約 52 分 | 約 28 分 | 約 23 分 | 約 28 分 |
| cplat-lib | 約 42 分 | 約 128 分 | 約 95 分 | 約 115 分 |
| cplat-test | 約 92 分 | 約 82 分 | 約 60 分 | 約 64 分 |
| porter-others | 約 97 分 | 約 82 分 | 約 57 分 | 約 58 分 |
| script | 約 25 分 | 約 15 分 | 約 13 分 | 約 15 分 |

各ジョブは目標の 240 分を大きく下回る見込みです。実行全体の最長の鎖は、ol8 の base → cplat-lib → cplat-test で約 240 分です。

## 検証

1. 変更を main へ push して CI を実行し、すべてのジョブの成功、注釈、警告の成果物 (`*-warns-*`) を確かめます。
2. 受け渡しの成果物の量と時間、`coverage-merged` の 4 つのファイル、`verify-gen` の照合、`deploy-pages` の zip の一覧を確かめます。
3. 変更の後の 3 回の実行のすべてで、Windows と Linux の各ジョブが 240 分以下であることを確かめます。

## 反映計画

| 反映先 | 内容 |
| --- | --- |
| `.github/workflows/ci.yml` | Windows の 5 ジョブ、Linux の 3 つの呼び出し、`coverage-merge` の新設、後段のジョブの待ち合わせと成果物の取得の変更 |
| `.github/workflows/linux-build-and-test.yml` (新設) | Linux の 1 つの OS の 5 ジョブ |
| `.github/actions/` の composite action (新設) | Windows のツールの導入、受け渡しのまとめと展開 |
| `app/c-modernization-kit/docs/github-actions.md` | ジョブの構成、待ち合わせ、成果物の名前、カバレッジの合成の説明 |
| `app/c-modernization-kit/.agents/skills/fix-ci-warnings/SKILL.md` | 警告の成果物の名前 (`linux-ol8-warns-<job>` など) |
| `app/general/docs/workspace-agent-workflow.md` | CI の節のジョブの構成の記述 (該当がある場合) |

Jenkins (`.jenkins/`) は変えません。GitHub Pages に置く zip の名前は変えないため、`app/general/docs/skill-guide/07-ci-cd/jenkins.md` の記述も変えません。
