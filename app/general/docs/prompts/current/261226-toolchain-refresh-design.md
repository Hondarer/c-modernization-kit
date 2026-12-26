<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-26 17:50:56 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53UCcynRuFpvpHwADCx
稼働 OS: Linux (WSL)
上流文書: `261226-toolchain-refresh-overview.md`、`261226-toolchain-refresh-discussion.md`、`261226-toolchain-refresh-lightadr.md`、`261226-toolchain-refresh-survey.md` (削除あり)
下流文書: `261226-toolchain-refresh-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` から進行位置を確認してください。
-->

# 261226 開発環境の部品の最新化 最終仕様

## 目的と範囲

開発用コンテナー (`oracle-linux-container`) と Windows のパッケージ インストーラー (`devbin-win`) の部品を最新にし、その環境で `c-modernization-kit` が正しくビルドでき、機能することを確かめます。

Table: 対象と対象外

| 区分 | 内容 |
| --- | --- |
| 対象 | 3 つの OS (OL8、OL9、OL10) の開発用コンテナー イメージ |
| 対象 | `devbin-win` の部品 (更新前は 64 件、更新後は 69 件) と配布物 |
| 対象 | `c-modernization-kit` のうち、上の 2 つと版を揃える箇所と、期限の切れた .NET 9 の指定 |
| 案内だけ | 普段お使いの PC の `devbin-win` と WSL の入れ直し。操作はユーザーが行う |
| 対象外 | 取り込んだ外部ライブラリ (OpenSSL など)、GitHub Actions の部品 (`actions/cache` など) |

## 版を選ぶ規則

- 正式版の最新を選ぶ。両方の環境にある部品は同じ版に揃え、片方に配布物がない場合は、両方で使える最新にする。
- ほかの部品の要求で使えない版と、既知の不具合がある版は避ける。
- 2026-12-26 で締め切り、公開から 7 日以上たった版を選ぶ。次の 2 つは例外とする。
    - 脆弱性の修正や安全性の改善を含む版は、7 日を待たない。Antigravity CLI 1.6.4 が当たる。
    - Pandoc 3.15 と組になる pandoc-crossref 0.3.27 は、7 日を待たない。
- OS のパッケージと言語の実行環境は、両方の環境で揃える対象から外す。
- 締め切りの後に、採用した版の不具合や脆弱性が公表された場合は、作業を止めてユーザーに確かめる。

> [!NOTE]
> Pandoc 3.14 は、Word の文書を読み込むと、1 行目のセルが少ない表で列が消えるため、避けます。3.15 で直っています。

## 採用する版

「段階」は、[作業の段階](#作業の段階) の番号です。

### 両方の環境にある部品

Table: 両方の環境にある部品の版

| 部品 | コンテナー | Windows | 段階 |
| --- | --- | --- | --- |
| Git | 2.56.0 → 2.56.1 | 2.56.0.4 → 2.56.1.2 | 1 |
| Go | 1.27.4 → 1.27.5 | 1.27.4 → 1.27.5 (変更済み) | 1 |
| LLVM (clang-format) | 23.1.1 → 23.1.7 | 23.1.1 → 23.1.7 | 1 |
| Pandoc | 3.11 → 3.15 | 3.11 → 3.15 | 1 |
| pandoc-crossref | 0.3.25a → 0.3.27 | 0.3.25a → 0.3.27 | 1 |
| PlantUML と `@plantuml/core` | 1.2026.8 → 1.2026.10 | 1.2026.8 → 1.2026.10 | 1 |
| UDEV Gothic HSRF | 2.2.0.1 → 2.2.0.2 | 2.2.0.1 → 2.2.0.2 | 1 |
| cloc | 2.10 → 2.12 | 2.10 → 2.12 | 1 |
| GitHub CLI | 2.103.2 → 2.108.0 | 2.102.1 → 2.108.0 | 1 |
| GitLab CLI | 1.118.0 → 1.140.0 | 1.118.0 → 1.140.0 | 1 |
| PowerShell | 7.6.6 → 7.6.11 | 7.6.6 → 7.6.11 | 1 |
| .NET SDK | 10.0 系の OS の最新 | 10.0.403 → 10.0.405 | 1 |
| pip | 26.2.2 → 26.3.1 | 26.2.2 → 26.3.1 | 1 |
| markitdown | 固定なし → 0.1.10 | 0.1.8 → 0.1.10 | 1 |
| Material for MkDocs | 9.7.7 → 9.8.3 | 9.7.7 → 9.8.3 | 1 |
| `@antfu/ni` | 30.5.0 → 30.6.0 | 30.5.0 → 30.6.0 | 1 |
| pnpm | 12.5.1 → 12.30.1 | 12.5.1 → 12.30.1 | 1 |
| Puppeteer | 25.11.0 → 25.19.0 | 25.11.0 → 25.19.0 | 1 |
| sharp | 0.35.4 → 0.35.6 | 0.35.4 → 0.35.6 | 1 |
| Mermaid CLI | 11.17.0 → 12.2.0 | 11.17.0 → 12.2.0 | 2 |
| textlint | 15.8.0 → 16.1.4 | 15.8.0 → 16.1.4 | 2 |
| editorconfig-checker | 3.7.0 → 4.1.0 | 3.7.0 → 4.1.0 | 2 |

変更しない部品: libclang 18.1.1、Doxygen 1.17.0、doxybook2 1.6.1、Inkscape 1.4.4、ripgrep 16.0.0、yamllint 1.38.0、MkDocs 1.6.1、markdown-callouts 0.4.0、mkdocs-awesome-nav 3.3.0、Marp CLI 4.5.1、widdershins 4.0.1、MiniSearch 7.2.0、minimist 1.2.8

> [!IMPORTANT]
> Doxygen は 1.17.0 のままとします。1.18.0 には、再帰のない C 関数が自分自身を呼び出しているように表示される不具合があり、修正を含む正式版が出ていません ([Issue #12385](https://github.com/doxygen/doxygen/issues/12385))。

### コンテナーだけの部品

Table: コンテナーだけの部品の版

| 部品 | 版 | 段階 |
| --- | --- | --- |
| Chrome for Testing | 153.0.8010.36 → 158.0.8127.107 (Puppeteer 25.19.0 が対応する 158 系) | 1 |
| `puppeteer-core` | 25.11.0 → 25.19.0 | 1 |
| 日本語 man ページ | 20260115 → 20261216 | 1 |
| gcovr、hjson、podman-compose、pytest、pytest-cov | 固定なし → 8.9、3.1.0、1.6.0、9.2.0、7.1.0 | 1 |
| Java | 21 系のまま、OS の最新 | 1 |
| Node.js | 24 系 → 26 系の OS の最新。OL10 は NodeSource から OS の `nodejs26` に変更 | 2 |
| Python (OL9) | 3.12 系 → 3.14 系の OS の最新 | 2 |
| textlint の技術文書用の規則集 | 12.0.2 → 12.1.0 | 2 |
| textlint の空白用の規則集 | 3.0.3 → 3.1.0 | 2 |

- Python は、OL8 と OL10 では 3.12 のままとする。OL9 の OS 用の Python 3.9 も変えない。
- certifi は、下限の指定のままとする。flex 2.6.3 (OL8 の Doxygen のビルド専用) は変えない。
- OS のパッケージは、イメージを作った時点の最新になる。

### Windows だけの部品

Table: Windows だけの部品の版

| 部品 | 版 | 段階 |
| --- | --- | --- |
| VS Code | 1.143.1 → 1.151.1 | 1 |
| Node.js | 26.12.1 → 26.15.1 | 1 |
| Python | 3.14.9 → 3.14.11 | 1 |
| Microsoft JDK | 25.0.4.1 → 25.0.5.1 | 1 |
| Visual C++ ランタイム | 14.44.35211 → 14.52.37029 | 1 |
| CMake | 4.3.5 → 4.5.2 | 1 |
| GNU Make | 4.4.1-5 → 4.4.1-7 | 1 |
| MinGW の gcc-libs | 16.2.0-3 → 分かれた 5 つのパッケージ (libgcc、libstdc++、libgomp、libatomic、libquadmath) の 16.2.0-7 | 1 |
| MinGW の libwinpthread | 追加 → 14.0.0.r777.g38da246f8-2 (上の 5 つの DLL が必要とする) | 1 |
| MinGW の libiconv、iconv | 1.19-1 → 1.19.1-1 | 1 |
| Strawberry Perl | 5.42.3.1 → 5.42.3.2 | 1 |
| WinFlexBison | 2.5.25 → 2.5.26 | 1 |
| ReportGenerator | 5.5.11 → 5.6.3 | 1 |
| Graphviz | 16.1.0 → 16.1.3 | 1 |
| FFmpeg | 9.0.1 → 9.1 | 1 |
| PsTools | 2.52 → 2.56 | 1 |
| GitHub Copilot CLI | 1.0.114 → 1.0.129 | 1 |
| Antigravity CLI | 1.5.12 → 1.6.4 | 1 |
| Claude Code CLI | 2.1.311 → 2.1.353 | 1 |
| Kiro CLI | 3.7.1 → 3.13.0 | 1 |
| NuGet | 7.9.0 → 8.0.1 | 2 |

変更しない部品: MSVC 14.44 と Windows SDK 26100、vswhere 3.1.7、gettext-runtime 1.0-1、NASM 3.02、innoextract 1.9、OpenCppCoverage 0.9.9.0、nkf 2.1.5

## 変更の内容

### oracle-linux-container

- `src/Dockerfile`、`src/install-git.sh`、`src/install-go.sh`、`src/verify-ca-trust.py` の版と SHA-256 を更新する。
- `.github/workflows/build-and-publish.yml` の事前ダウンロードと、テストの期待値を更新する。
- `tests/` の期待値、`README.md`、`AGENTS.md`、`THIRD_PARTY_LICENSES.md`、`src/NOTICE`、`docs/` の版の記載を更新する。
- OL10 の Node.js は、NodeSource のスクリプトの実行をやめ、OS の `nodejs26` を入れる。`node`、`npm`、`npx` が、いまと同じ名前で使えることをテストで確かめる。
- OL9 の Python は、`python`、`python3`、`pip`、`pip3` が 3.14 を指すようにする。新しい仮想環境に入る pip と、証明書の確認も 3.14 に合わせる。
- editorconfig-checker は、新しい配布名 (`editorconfig-checker-linux-amd64.tar.gz`) から、これまでと同じ `/usr/local/bin/editorconfig-checker` に入れる。

### devbin-win

- `subscripts/config/packages.psd1` の版、URL、配布物の名前の条件を更新し、`tests/`、`README.md`、`docs/` の記載を合わせる。
- editorconfig-checker は、新しい配布名 (`editorconfig-checker-windows-amd64.zip`) に合わせる。中の実行ファイルの名前が `editorconfig-checker.exe` に変わったため、改名の指定をやめる。
- パッケージは担当がダウンロードする。`AGENTS.md` の、取得をユーザーに依頼する規則は変えない。
- 取得した配布物は、配布元が SHA-256 を公開しているものについて照合する。
- 導入の処理 (`subscripts/Devbin`) は変えない。いまの版からの更新は、完全アンインストールしてから入れ直す手順とし、`README.md` に理由とともに書く。上書きの更新では、置き換えた gcc-libs と、libiconv などの依存部品が古い版のまま残るため。

### c-modernization-kit

- `.github/workflows/ci.yml` の ReportGenerator、WinFlexBison、Pandoc、pandoc-crossref、Strawberry Perl の版と SHA-256 を、`devbin-win` に合わせる。
- 同じファイルの `DOXYGEN_VERSION` を、1.18.0 から 1.17.0 に直す。`devbin-win` と揃える規則に反して、不具合のある版が指定されていた。
- `app/c-modernization-kit/docs/github-actions.md` の版の一覧と、`.github/actions/setup-windows-tools/action.yml` のコメントの URL を更新する。
- `framework/docsfw` の `package.json`、`package-lock.json`、`livedocs/requirements.txt`、`livedocs/requirements-compatible.txt` を更新する。
- `framework/docsfw/livedocs/theme/partials` の 3 つの部品 (`header.html`、`nav.html`、`nav-item.html`) は、Material for MkDocs 9.8.3 の元の部品と比べ、docsfw の変更を保って作り直す。関連するテストの期待値も更新する。
- `CalcApp` の対象を `net9.0` から `net10.0` に変え、`app/calc.net` と `app/general/docs/dotnet-relwithdebinfo.md` の記載を直す。

### 図の新しい見た目

Mermaid の図は、Mermaid 12 の新しい既定の見た目にします。docsfw は配色を明示しているため、指定を変えます。

Table: Mermaid の設定

| 項目 | いま | 変更後 |
| --- | --- | --- |
| 明るい画面と Word の配色 | `default` | `redux-color` |
| 暗い画面の配色 | `dark` | `redux-dark-color` |
| 線と箱の見た目 | 指定なし (11 系の既定の `classic`) | 指定なし (12 系の既定。`flowchart`、`sequenceDiagram` など 10 種は `neo`、ほかは `classic`) |
| 配置の方式 | 指定なし (11 系の既定の `dagre`) | 指定なし (12 系の既定。`flowchart`、`classDiagram`、`stateDiagram` など 7 種は ELK、ほかは種類ごとの方式) |

- 画面で描く図 (`bin_internal/build-browser-assets.js`) と、Word 用の図 (`bin_internal/mmdc-reuse.js` と Mermaid CLI) を同じ設定にする。静的発行と動的発行の両方に効く。
- 図のキャッシュは、図のソースだけで見分けるため、版や設定を変えても作り直されない。仕組みは変えず、定められた手順 (`make cleandocs`) でキャッシュを消してから発行する。CI が古いキャッシュを引き継がないことを確かめ、PC の入れ直しの案内にもこの手順を含める。

## 作業の段階

```mermaid
flowchart TD
    A["段階 1 の変更<br/>(系列の中の更新)"] --> B["評価用イメージ 1 の作成"]
    B --> C["CI の全体と文書の比較"]
    C --> D["段階 2 の変更<br/>(系列を変える更新)"]
    D --> E["評価用イメージ 2 の作成"]
    E --> F["CI の全体と文書の比較"]
    E --> G["検証機での導入の評価"]
    F --> H["公開と main への取り込み"]
    G --> H
    H --> I["main の CI の確認"]
    I --> J["タグの消し方と PC の入れ直しの案内"]
```

Figure: 作業の段階

作業は、3 つのリポジトリと関係するサブモジュールの、作業用のブランチ `feature/toolchain-refresh` で行います。

### 評価用イメージの作成

- `oracle-linux-container` のワークフローを、作業用のブランチを指定して起動する。3 つの OS を合わせて 50 分から 60 分かかる。
- 評価の間だけ、作業用のブランチのワークフローを変え、Docker Hub への公開と説明文の更新を行わないようにする。GHCR だけに、ブランチ名とコミットの番号のタグで公開する。`:latest` は変わらない。
- `main` に取り込む前に、この変更を元に戻す。ワークフローの公開の動作は、最終的にいまと同じになる。

### CI での評価

- `c-modernization-kit` の作業用のブランチで、CI のイメージの指定を一時的に評価用のタグに変え、`main` へのプル リクエストで CI の全体を実行する。
- 取り込む前に、イメージの指定を `:latest` に戻す。
- CI の全体は、1 回に約 5 時間から 7 時間かかる。段階 1、段階 2、公開後の `main` の、少なくとも 3 回を実行する。

### 公開

検証に合格した後、次の順に、担当が承認を待たずに進めます。

1. `oracle-linux-container` を `main` に取り込み、日付のタグを付ける。`:latest` が更新される。
2. `devbin-win` を `main` に取り込み、日付のタグを付けて GitHub のリリースを作る。
3. サブモジュールと `c-modernization-kit` を `main` に取り込み、`:latest` のイメージで CI の全体が成功することを確かめる。

`main` の CI が失敗した場合は、原因を調べ、修正して再び確かめます。環境の側に原因があり、すぐに直せない場合は、CI のイメージの指定を前の日付のタグに固定し、ユーザーに報告します。

## 検証の方法

### 発行した文書の比較

- 更新前の `main` の CI と、評価の CI が作った文書を比べる。対象は、HTML、Word、図、Doxygen の出力。
- 生成日時のように毎回変わる値を除き、違いを自動で検出する。違いのあったページは、種類ごとに代表を選び、画面で確かめる。
- Mermaid の図は見た目が変わるため、図の種類ごとに、文字の欠け、重なり、はみ出しがないことを、明るい画面、暗い画面、Word で確かめる。

### 検証機での導入の評価

Hyper-V の操作には `hyperv-tweezers-mcp` を使い、Windows 側のセッションに依頼します。始める前に 4 台の新しいチェックポイントを作り、終わったらそこへ戻します。

Table: 検証機での確認

| 検証機 | 確認の内容 |
| --- | --- |
| cmk-lab4 (Windows 11) | OS を入れた直後のチェックポイントから、`devbin-win` の配布物を新規に導入する。全部品の版の表示、既定の部品だけでの代表的なビルドとテスト、アンインストールを確かめる |
| cmk-lab3 (Windows 11) | いまの `devbin-win` をアンインストールし、新しい配布物を入れ直す。アンインストールの後の残り、版の表示、代表的なビルドとテストを確かめる |
| cmk-lab1 (Oracle Linux 9) | OL8 と OL10 のイメージを取得し、起動、SSH での接続、代表的なビルドとテストを確かめる |
| cmk-lab2 (Oracle Linux 9) | OL9 のイメージについて、同じ内容を確かめる |

- 代表的なビルドとテストは、`app/calc`、`app/calc.net`、`app/cplat` の一部のテスト、小さな文書の発行とする。
- 検証機はメモリが約 4 GB のため、並列数を抑える。全 app のテストは CI で行う。
- 検証機は外部のネットワークにつながる。コンテナー イメージは、GHCR の評価用のタグから直接取得する。`devbin-win` の配布物は、作成したファイルを送る。

## 受入条件

1. 2 つのリポジトリの版の指定が、この仕様の表と一致する。
2. 3 つの OS のイメージの作成とテストが成功する。
3. `devbin-win` のテストがすべて合格し、配布物を作成できる。
4. 新規導入と、アンインストールしてからの入れ直しで、すべての部品が仕様の版で動く。
5. 検証機で取得した 3 つのイメージが起動し、代表的なビルドとテストが成功する。
6. `c-modernization-kit` の CI の全体が、公開後の `:latest` と `main` で成功する。テストの件数が更新前より減っておらず、新しい警告がない。
7. 発行した文書の違いをすべて分類し、意図しない崩れがない。
8. Mermaid の図が新しい見た目になり、明るい画面、暗い画面、Word で正しく表示される。ただし、暗い画面の `kanban`、`packet`、`treemap`、`wardley` は除く (Mermaid の側の対処に任せる)。
9. `c-modernization-kit` の CI の Doxygen が 1.17.0 で、`devbin-win` と共通の道具の版が一致する。
10. `CalcApp` が `net10.0` で動き、`app/calc.net` のテストが成功する。
11. ワークフローの公開の動作が、更新前と同じである。
12. 評価用のタグの一覧と消し方、PC の `devbin-win` と WSL の入れ直しの手順を、ユーザーに案内している。
13. 検証機が、評価の前の状態に戻っている。

## 知見の反映先

Table: 永続的な知見の反映先

| 知見 | 反映先 |
| --- | --- |
| 部品の版、OL9 だけ Python が 3.14 であること、OL10 の Node.js の取得元 | `oracle-linux-container` の `README.md` と `AGENTS.md` |
| Python のパッケージを固定する方針と、certifi だけを下限の指定とする理由 | `oracle-linux-container` の `AGENTS.md` と `src/Dockerfile` のコメント |
| Pandoc と pandoc-crossref、Puppeteer と Chrome と Mermaid CLI を組で更新すること | `oracle-linux-container` の `AGENTS.md`、`devbin-win` の `docs/packages-psd1-specification.md` |
| MSVC 14.44 を使い続ける理由 (サポート期限) | `devbin-win` の `README.md` |
| Mermaid の配色の指定と、静的発行と動的発行で揃えること | `framework/docsfw/docs` の図に関する文書 |

次の事項は、この案件では扱わず、残課題に記録します。

- `devbin-win` の、置き換えた部品と依存部品を更新する処理。
- Material for MkDocs は 2027-05-05 に提供が終わるため、後継の検討が必要。
- Doxygen の修正を含む正式版が出た時の更新。
- Git 2.98 系への更新 (Windows の正式版の公開後)。
- PlantUML と `@plantuml/core` の 1.2026.11 への更新 (正式版の公開後)。1.2026.10 以前には、公表済みの脆弱性が 2 件ある。
