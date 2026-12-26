<!--
生成元: agree-before-implement スキル
文書種別: 調査結果 (survey。スキルの 5 種類の文書を補う資料)
最終更新日時: 2026-12-26 11:44:19 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TUGH5Ji1XgS4Kgsn6
稼働 OS: Linux (WSL)
上流文書: `261226-toolchain-refresh-overview.md` (削除あり)
下流文書: `261226-toolchain-refresh-discussion.md`、`261226-toolchain-refresh-design.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` から進行位置を確認してください。
-->

# 261226 開発環境の部品の最新化 調査結果

2026-12-26 11:38 から 11:43 (JST) に、各配布元の公開情報を機械的に取得し、現在の指定と比べた結果です。  
「候補」は調査に基づく案で、採用する版は検討用 Markdown の回答で決まります。

## 調査の対象と方法

- コンテナー: `oracle-linux-container` の `src/Dockerfile`、`src/install-git.sh`、`src/install-go.sh` で直接指定している部品 (コミット `0edfe89`)。
- Windows: `devbin-win` の `subscripts/config/packages.psd1` の 64 定義 (コミット `fc258f6` に、未コミットの Go 1.27.5 への変更が加わった状態)。
- 利用側: `c-modernization-kit` の `.github/workflows/ci.yml` と `framework/docsfw` など、版を書いている箇所。
- 公開版の取得元: GitHub のリリース、npm、PyPI、Oracle Linux の公開リポジトリ、各製品の配布元。
- 期限の取得元: Red Hat、Oracle、Microsoft の公式ページと endoflife.date。

2026-12-05 (Windows) と 2026-12-06 (コンテナー) の既存の調査から 3 週間で、多くの部品に新しい版が出ていました。

## 重要な発見

1. **Doxygen の不具合は、正式版ではまだ解消されていません。** 最新の正式版は 1.18.0 (2026-08-13) のままです。修正は開発版に入っていますが、[Issue #12385](https://github.com/doxygen/doxygen/issues/12385) は「fixed but not released」の状態で開いています。固定の 1.17.0 を維持します。
2. **Windows の CI だけが、不具合のある Doxygen 1.18.0 を使っています。** `.github/workflows/ci.yml` の `DOXYGEN_VERSION` が `1.18.0` です。同じファイルのコメントと `app/c-modernization-kit/docs/github-actions.md` は `devbin-win` と同じ版に揃えると定めており、`devbin-win` は 1.17.0 です。Windows の CI は文書を発行しないため、発行済みの文書には影響していません。
3. **OL9 の Python 3.12 は、2027 年 4 月に OS 側の提供が終わります。** OL8 と OL10 の Python 3.12 は、OS と同じ期間提供されます。
4. **.NET 11 に移行しても、期限は延びません。** 10 (LTS) と 11 (STS) は、どちらも 2028-11-14 までです。PowerShell 7.6 (LTS) の期限も同じ日です。
5. **MSVC は、いまの 14.44 のほうが長く使えます。** 14.44 は Visual Studio 2022 の期限 (2032-01) に従います。14.52 について公表されているのは、少なくとも 2028-11-14 までという期限です。
6. **LLVM 23.1.8 には、Windows x64 の配布物がありません。** 両 OS で揃えられる最新は 23.1.7 です。
7. **Git 2.98.0 は、Windows の正式版がまだありません。** Git for Windows は 2.98.0 の候補版 (rc1) までです。
8. **Windows の Python は 3.15 にできません。** `markitdown` 0.1.10 が Python 3.15 未満を要求し、依存先の `onnxruntime` にも 3.15 用の配布物がありません。
9. **CalcApp の対象の .NET 9 は、2026-11-10 に期限が切れています。** `app/calc.net/prod/src/cmd/CalcApp/CalcApp.csproj` の `TargetFramework` が `net9.0` です。
10. **Material for MkDocs は、2027-05-05 に提供が終わります。** 9.8.0 の公開時に予告されました。それまで修正は提供されますが、後継の検討が別に必要です。

## サポート期限の比較

Table: 複数の系列がある部品の期限

| 部品 | いまの指定 | 期限 | ほかの選択肢 | 期限 | 出典 |
| --- | --- | --- | --- | --- | --- |
| Node.js (コンテナー) | 24 (LTS) | 2028-04 | 26 (LTS) | 2029-04 | [Red Hat](https://access.redhat.com/support/policy/updates/rhel-app-streams-life-cycle) |
| Node.js (Windows) | 26 (LTS) | 2029-04-30 | なし (27 はアルファ版) | - | [endoflife.date](https://endoflife.date/nodejs) |
| .NET SDK | 10 (LTS) | 2028-11-14 | 11 (STS) | 2028-11-14 | [Microsoft](https://builds.dotnet.microsoft.com/dotnet/release-metadata/releases-index.json) |
| PowerShell | 7.6 (LTS) | 2028-11-14 | 7.7 (STS) | 公式ページに未記載。土台の .NET 11 は 2028-11-14 | [Microsoft](https://learn.microsoft.com/en-us/powershell/scripting/install/powershell-support-lifecycle) |
| Java (コンテナー) | 21 (LTS) | 2029-12-31 | 25 (LTS)。OL8 は RPM なし | 2030-12-31 | [Red Hat](https://access.redhat.com/node/69154) |
| Java (Windows) | 25 (LTS) | 2030-09-30 | なし (26 と 27 は LTS ではない) | - | [endoflife.date](https://endoflife.date/microsoft-build-of-openjdk) |
| Python (OL8) | 3.12 | OS と同じ | 3.14 は RPM なし | - | [Oracle](https://docs.oracle.com/en/operating-systems/oracle-linux/product-lifecycle/ol8_application_streams.html) |
| Python (OL9) | 3.12 | 2027-04 | 3.14 | 2029-05 | [Oracle](https://docs.oracle.com/en/operating-systems/oracle-linux/product-lifecycle/ol9_application_streams.html) |
| Python (OL10) | 3.12 | OS と同じ | 3.14 | 2029-05 | [Red Hat](https://access.redhat.com/support/policy/updates/rhel-app-streams-life-cycle) |
| Python (Windows) | 3.14 | 2030-10-31 | 3.15 (導入できない) | 2031-10-31 | [endoflife.date](https://endoflife.date/python) |
| MSVC | 14.44 (v143) | 2032-01 | 14.52 (v145) | 少なくとも 2028-11-14 | [Visual Studio 2022](https://learn.microsoft.com/en-us/lifecycle/products/visual-studio-2022)、[LTSC 18.11](https://devblogs.microsoft.com/visualstudio/announcing-visual-studio-2026-ltsc-1811) |

- Visual Studio 2022 のメインストリーム サポートは 2027-01 に終わり、その後は延長サポートになります。
- Oracle のページには Node.js 26 の行がまだありませんが、3 つの OS のリポジトリでは 26.15.1 が提供されています。
- Red Hat のページにある OL8 相当の .NET 11 の公開日など、一部に誤記と見られる値がありました。上の表では使っていません。

## 両方の環境にある部品

Table: コンテナーと Windows の両方にある部品

| 部品 | コンテナー | Windows | 公開版 | 候補 | 備考 |
| --- | --- | --- | --- | --- | --- |
| Git | 2.56.0 | 2.56.0.4 | 2.98.0 / Windows は 2.56.1.2 | 2.56.1 / 2.56.1.2 | 2.98.0 の Windows の正式版は未公開 |
| Go | 1.27.4 | 1.27.5 (未コミット) | 1.27.5 | 1.27.5 | Windows は変更済み |
| Node.js | 24 系 | 26.12.1 | 24.24.0、26.15.1 | 質問で決める | OL10 の AppStream に `nodejs26` あり |
| Python | 3.12 系 | 3.14.9 | 3.12.16、3.14.11、3.15.3 | 質問で決める / 3.14.11 | OL9 と OL10 の RPM は 3.14.10 |
| Java | 21 系 | 25.0.4.1 | 21.0.13.1、25.0.5.1 | 質問で決める / 25.0.5.1 | |
| .NET SDK | 10.0 系 | 10.0.403 | 10.0.405、11.0.101 | 質問で決める | OL の RPM は 10.0.116 |
| PowerShell | 7.6.6 | 7.6.6 | 7.6.11、7.7.1 | 質問で決める | |
| LLVM (clang-format) | 23.1.1 | 23.1.1 | 23.1.8 | 23.1.7 | 23.1.8 に Windows x64 の配布物なし |
| libclang | 18.1.1 | 18.1.1 | 18.1.1 | 変更なし | |
| Doxygen | 1.17.0 | 1.17.0 | 1.18.0 | 変更なし | 1.18.0 の不具合が正式版で未解消 |
| doxybook2 | 1.6.1 | 1.6.1 | 1.6.1 | 変更なし | |
| Pandoc | 3.11 | 3.11 | 3.15 | 3.15 | crossref と組で更新 |
| pandoc-crossref | 0.3.25a | 0.3.25a | 0.3.27 | 0.3.27 | Pandoc 3.15 でビルドされた版 |
| PlantUML | 1.2026.8 | 1.2026.8 | 1.2026.10 | 1.2026.10 | |
| Inkscape | 1.4.4 | 1.4.4 | 1.4.4 | 変更なし | |
| UDEV Gothic HSRF | 2.2.0.1 | 2.2.0.1 | 2.2.0.2 | 2.2.0.2 | |
| cloc | 2.10 | 2.10 | 2.12 | 2.12 | |
| editorconfig-checker | 3.7.0 | 3.7.0 | 3.11.3、4.1.0 | 質問で決める | 4 系で配布名が変更 |
| ripgrep | 16.0.0 | 16.0.0 | 16.0.0 | 変更なし | |
| GitHub CLI | 2.103.2 | 2.102.1 | 2.108.0 | 2.108.0 | |
| GitLab CLI | 1.118.0 | 1.118.0 | 1.141.0 | 1.141.0 | |
| pip | 26.2.2 | 26.2.2 | 26.3.1 | 26.3.1 | |
| yamllint | 1.38.0 | 1.38.0 | 1.38.0 | 変更なし | |
| markitdown | 固定なし | 0.1.8 | 0.1.10 | 0.1.10 | |
| MkDocs | 1.6.1 | 1.6.1 | 1.6.1 | 変更なし | |
| Material for MkDocs | 9.7.7 | 9.7.7 | 9.8.3 | 9.8.3 | docsfw が画面の部品を上書きしているため、追随の修正が必要 |
| markdown-callouts | 0.4.0 | 0.4.0 | 0.4.0 | 変更なし | |
| mkdocs-awesome-nav | 3.3.0 | 3.3.0 | 3.3.0 | 変更なし | |
| `@antfu/ni` | 30.5.0 | 30.5.0 | 30.7.0 | 30.7.0 | |
| pnpm | 12.5.1 | 12.5.1 | 12.30.1 | 12.30.1 | 12.31.0 も公開済みだが、npm の `latest` は 12.30.1 |
| Marp CLI | 4.5.1 | 4.5.1 | 4.5.1 | 変更なし | |
| Mermaid CLI | 11.17.0 | 11.17.0 | 11.17.1、12.2.0 | 質問で決める | 12 系は図の見た目が変わる |
| Puppeteer | 25.11.0 | 25.11.0 | 25.19.0、26.3.0 | 25.19.0 | Mermaid CLI が 25 系までを要求 |
| widdershins | 4.0.1 | 4.0.1 | 4.0.1 | 変更なし | |
| MiniSearch | 7.2.0 | 7.2.0 | 7.3.0 | 7.3.0 | docsfw も 7.2.0 に固定 |
| `@plantuml/core` | 1.2026.8 | 1.2026.8 | 1.2026.10 | 1.2026.10 | |
| sharp | 0.35.4 | 0.35.4 | 0.35.6 | 0.35.6 | |
| minimist | 1.2.8 | 1.2.8 | 1.2.8 | 変更なし | |
| textlint | 15.8.0 | 15.8.0 | 15.8.0、16.2.1 | 質問で決める | |

## コンテナーだけにある部品

Table: コンテナーだけで指定している部品

| 部品 | いまの指定 | 公開版 | 候補 | 備考 |
| --- | --- | --- | --- | --- |
| Chrome for Testing | 153.0.8010.36 | 159.0.8154.112 | 158.0.8127.107 | Puppeteer 25.19.0 が対応する 158 系の最新 |
| `puppeteer-core` | 25.11.0 | 25.19.0、26.3.0 | 25.19.0 | Puppeteer と同じ版 |
| textlint の技術文書用の規則集 | 12.0.2 | 12.1.0 | 12.1.0 | textlint の系列と合わせて確認 |
| textlint の空白用の規則集 | 3.0.3 | 3.1.0 | 3.1.0 | 同上 |
| 日本語 man ページ | 20260115 | 20261216 | 20261216 | |
| flex (OL8 の Doxygen のビルド専用) | 2.6.3 | 2.7.26 | 質問で決める | イメージには残らない |
| certifi、gcovr、hjson、podman-compose、pytest、pytest-cov | 固定なし | 2026.11.20、8.9、3.1.0、1.6.0、9.2.0、7.1.0 | 質問で決める | certifi は下限だけ指定 |
| OS のパッケージ (約 120 件) | 固定なし | - | ビルドした時点の最新 | イメージを作り直すと更新される |

## Windows だけにある部品

Table: Windows だけで指定している部品

| 部品 | いまの指定 | 公開版 | 候補 | 備考 |
| --- | --- | --- | --- | --- |
| VS Code | 1.143.1 | 1.151.1 | 1.151.1 | |
| Visual C++ ランタイム | 14.44.35211 | 14.52.37029 | 14.52.37029 | 新しい版で古い MSVC のプログラムも動く |
| MSVC (Build Tools) | 14.44 | 14.44、14.52 | 質問で決める | |
| NuGet | 7.9.0 | 7.9.1、8.0.1 | 質問で決める | |
| vswhere | 3.1.7 | 3.1.7 | 変更なし | |
| CMake | 4.3.5 | 4.5.2 | 4.5.2 | コンテナーは OS のパッケージ |
| GNU Make | 4.4.1-5 | 4.4.1-7 | 4.4.1-7 | |
| MinGW の gcc-libs | 16.2.0-3 | 16.2.0-8 | 16.2.0-8 | |
| MinGW の libiconv、iconv | 1.19-1 | 1.19.1-1 | 1.19.1-1 | |
| MinGW の gettext-runtime | 1.0-1 | 1.0-1 | 変更なし | |
| NASM | 3.02 | 3.02 | 変更なし | |
| Strawberry Perl | 5.42.3.1 | 5.42.3.2 | 5.42.3.2 | CI にも同じ版の指定あり |
| WinFlexBison | 2.5.25 | 2.5.26 | 2.5.26 | CI にも同じ版の指定あり |
| innoextract | 1.9 | 1.9 | 変更なし | |
| OpenCppCoverage | 0.9.9.0 | 0.9.9.0 | 変更なし | |
| ReportGenerator | 5.5.11 | 5.6.4 | 5.6.4 | CI にも同じ版の指定あり |
| Graphviz | 16.1.0 | 16.1.3 | 16.1.3 | |
| FFmpeg | 9.0.1 | 9.1 | 9.1 | |
| GitHub Copilot CLI | 1.0.114 | 1.0.129 | 1.0.129 | |
| Antigravity CLI | 1.5.12 | 1.6.4 | 1.6.4 | |
| Claude Code CLI | 2.1.311 | 2.1.358 | 2.1.358 | |
| Kiro CLI | 3.7.1 | 3.14.0 | 3.14.0 | |
| PsTools | 2.52 | 2.56 | 2.56 | 配布物の `psversion.txt` で確認 |
| nkf | 2.1.5 | 2.1.5 | 変更なし | |

## c-modernization-kit で追随が必要な箇所

Table: 版を書いている箇所

| 箇所 | 内容 |
| --- | --- |
| `.github/workflows/ci.yml` | ReportGenerator、WinFlexBison、Pandoc、pandoc-crossref、Doxygen、Strawberry Perl の版と SHA-256 |
| `.github/actions/setup-windows-tools/action.yml` | 配布元の URL のコメントの版 |
| `.github/scripts/Add-VSBT-Env-x64.ps1` | MSVC 14.44.35207 のパス (MSVC を変える場合だけ) |
| `app/c-modernization-kit/docs/github-actions.md` | 版の一覧 |
| `framework/docsfw/bin_internal/package.json` と `package-lock.json` | Mermaid CLI、PlantUML、MiniSearch、Puppeteer、sharp の範囲 |
| `framework/docsfw/livedocs` | Material for MkDocs の固定、上書きした画面の部品 (`header.html`、`nav.html`、`nav-item.html`)、テストの期待値 |
| `app/calc.net/prod/src/cmd/CalcApp/CalcApp.csproj` | 期限が切れた `net9.0` (質問で決める) |

## イメージの公開と CI の関係

- `c-modernization-kit` の CI は、3 つの OS とも `:latest` のイメージを使います。`:latest` は、`oracle-linux-container` で `v` から始まるタグを付けた時に更新されます。
- `oracle-linux-container` のワークフローは、ブランチを指定して手動で起動でき、そのブランチ名のタグでイメージを公開します。この方法なら `:latest` は変わらず、CI とほかの利用者に影響しません。プル リクエストではビルドとテストだけを行い、公開しません。
- イメージの作成とテストは、3 つの OS を合わせて 50 分から 60 分です (直近 2 回)。
- `c-modernization-kit` の CI は、1 回につき開始から終了まで約 5 時間から 7 時間、ランナーの使用時間の合計は約 25 時間です (直近の成功 2 回)。
- 検証機 4 台は接続でき、それぞれ 8 コア、メモリ約 4 GB です。LLVM のビルドを含むイメージの作成には、メモリが足りない見込みです。イメージの読み込みと動作の確認には使えます。
