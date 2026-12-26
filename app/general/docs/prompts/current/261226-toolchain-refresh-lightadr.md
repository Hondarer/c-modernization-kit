<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-26 17:50:56 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53UCcynRuFpvpHwADCx
稼働 OS: Linux (WSL)
上流文書: `261226-toolchain-refresh-overview.md`、`261226-toolchain-refresh-discussion.md` (削除あり)
下流文書: `261226-toolchain-refresh-design.md`、`261226-toolchain-refresh-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` がある場合はそこから進行位置を確認し、なければ単体の決定事項の記録として扱います。
-->

# 261226 開発環境の部品の最新化 簡易 ADR

この文書は、検討で得られた事実、ユーザーの選択とコメント、および現時点で有効な決定事項をまとめた簡易 ADR (Architectural Decision Record) です。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-目的と進め方) | 目的と進め方 | 2026-12-26 | 対話での依頼 |
| [LADR-002](#ladr-002-版を選ぶ時の優先事項) | 版を選ぶ時の優先事項 | 2026-12-26 | 対話での依頼 |
| [LADR-003](#ladr-003-パッケージのダウンロード) | パッケージのダウンロード | 2026-12-26 | 対話での依頼 |
| [LADR-004](#ladr-004-git-の操作と自律的な進行) | Git の操作と自律的な進行 | 2026-12-26 | [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い)、[Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作) |
| [LADR-005](#ladr-005-対象の範囲) | 対象の範囲 | 2026-12-26 | [Q-002](261226-toolchain-refresh-discussion.md#q-002-対象に含める範囲) |
| [LADR-006](#ladr-006-版を選ぶ規則と締め切り) | 版を選ぶ規則と締め切り | 2026-12-26 | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則)、[Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日)、[Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版)、[Q-026](261226-toolchain-refresh-discussion.md#q-026-plantuml-の脆弱性への対応)、[Q-027](261226-toolchain-refresh-discussion.md#q-027-mingw-の-gcc-libs-の版)、[Q-028](261226-toolchain-refresh-discussion.md#q-028-mingw-の-dll-が必要とする-libwinpthread-の追加) |
| [LADR-007](#ladr-007-コンテナーの-python-パッケージの固定) | コンテナーの Python パッケージの固定 | 2026-12-26 | [Q-005](261226-toolchain-refresh-discussion.md#q-005-コンテナーの固定していない-python-パッケージ) |
| [LADR-008](#ladr-008-言語の実行環境と開発ツールの系列) | 言語の実行環境と開発ツールの系列 | 2026-12-26 | [Q-006](261226-toolchain-refresh-discussion.md#q-006-コンテナーの-nodejs-の系列)、[Q-007](261226-toolchain-refresh-discussion.md#q-007-ol10-の-nodejs-の取得元)、[Q-008](261226-toolchain-refresh-discussion.md#q-008-コンテナーの-java-の系列)、[Q-009](261226-toolchain-refresh-discussion.md#q-009-コンテナーの-python-の系列)、[Q-010](261226-toolchain-refresh-discussion.md#q-010-net-sdk-の系列)、[Q-011](261226-toolchain-refresh-discussion.md#q-011-powershell-の系列)、[Q-012](261226-toolchain-refresh-discussion.md#q-012-windows-の-msvc-の系列) |
| [LADR-009](#ladr-009-文書と検査のツールの系列) | 文書と検査のツールの系列 | 2026-12-26 | [Q-013](261226-toolchain-refresh-discussion.md#q-013-mermaid-cli-の系列)、[Q-014](261226-toolchain-refresh-discussion.md#q-014-textlint-の系列)、[Q-015](261226-toolchain-refresh-discussion.md#q-015-editorconfig-checker-の系列)、[Q-016](261226-toolchain-refresh-discussion.md#q-016-nuget-の系列)、[Q-017](261226-toolchain-refresh-discussion.md#q-017-ol8-の-doxygen-のビルドに使う-flex) |
| [LADR-010](#ladr-010-calcapp-の対象の-net) | CalcApp の対象の .NET | 2026-12-26 | [Q-018](261226-toolchain-refresh-discussion.md#q-018-calcapp-の対象の-net) |
| [LADR-011](#ladr-011-評価用イメージと更新の段階) | 評価用イメージと更新の段階 | 2026-12-26 | [Q-019](261226-toolchain-refresh-discussion.md#q-019-評価用のコンテナー-イメージの作り方)、[Q-022](261226-toolchain-refresh-discussion.md#q-022-更新を進める段階)、[Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) |
| [LADR-012](#ladr-012-確認の範囲と検証機の使い方) | 確認の範囲と検証機の使い方 | 2026-12-26 | [Q-020](261226-toolchain-refresh-discussion.md#q-020-c-modernization-kit-の確認の範囲)、[Q-021](261226-toolchain-refresh-discussion.md#q-021-検証機での導入の評価の方法)、[Q-029](261226-toolchain-refresh-discussion.md#q-029-devbin-win-の更新の処理の修正) |

## LADR-001 目的と進め方

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

コンテナーと Windows のパッケージ インストーラーの部品を最新にし、`c-modernization-kit` がその上で動くことを確かめる必要があります。

### 得られた事実

コンテナーの生成元は `oracle-linux-container`、Windows のパッケージ インストーラーは `devbin-win` です。どちらにも、12 月上旬の調査の文書があります。

### 決定

最新版の調査、2 つのリポジトリの更新、作成した配布物の導入の評価、`c-modernization-kit` のビルドと機能の確認の順に進めます。導入の評価には、検証機 cmk-lab1〜4 を使います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 11:46 | 対話での依頼 | - | 調査を最初に行い、2 つのリポジトリを最新化し、導入の評価と `c-modernization-kit` の確認を行う総合プロジェクトとする | 新規に決定 |

## LADR-002 版を選ぶ時の優先事項

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

LTS の系列とそうでない系列がある部品や、不具合のために版を固定している部品があり、最新の版が常に適切とは限りません。

### 得られた事実

Doxygen は、1.18.0 の不具合のため 1.17.0 に固定されています。修正を含む正式版は、2026-12-26 の時点で公開されていません ([Issue #12385](https://github.com/doxygen/doxygen/issues/12385))。

### 決定

サポート期限を優先し、LTS のままとする案も評価します。既知の不具合で版を固定している部品は、解消を確かめてから更新します。Doxygen は 1.17.0 のままとします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 11:46 | 対話での依頼 | - | サポート期限を優先し、LTS のままとする案も評価する。既知の不具合による固定は、解消を確認してから更新する | 新規に決定 |

## LADR-003 パッケージのダウンロード

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

`devbin-win` の `AGENTS.md` は、パッケージの取得をユーザーに依頼するよう定めています。

### 得られた事実

ユーザーが、この案件でのダウンロードを事前に承認しました。

### 決定

この案件では、パッケージのダウンロードを担当が行います。`devbin-win` の規則そのものは変えません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 11:46 | 対話での依頼 | - | 作業内におけるパッケージのダウンロードは、事前に承認する | 新規に決定 |

## LADR-004 Git の操作と自律的な進行

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

2 つのリポジトリに未コミットの変更が残っており、公開までの操作を誰が行うかも決める必要がありました。

### 得られた事実

`devbin-win` の Go の配布物は公式の SHA-256 と一致し、テストは 465 件すべて合格しました。前回の調査の文書は、両方とも承認済みで完了しています。

### 決定

既存の変更は、内容を変えずに作業用のブランチ `feature/toolchain-refresh` へコミットしてから始めます。承認された案件の範囲内では、コミット、プッシュ、`main` への取り込み、タグ付けまでを、担当がそのつどの承認なしに行います。`main` への取り込みとタグ付けは、評価に合格してから行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-001](261226-toolchain-refresh-discussion.md#q-001-2-つのリポジトリの未コミットの変更の扱い) | B: 担当が内容を確かめてコミットしてから始める | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-023](261226-toolchain-refresh-discussion.md#q-023-2-つのリポジトリでの-git-の操作) | B: 評価に合格した時点で、取り込みとタグ付けまで行う | 承認された案件の範囲内では、すべて自律的に行ってよい | 新規に決定 |

## LADR-005 対象の範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

2 つのリポジトリのほかに、どこまでを扱うかを決める必要がありました。

### 得られた事実

`c-modernization-kit` の CI と docsfw には、2 つのリポジトリと揃える版の指定があります。

### 決定

`oracle-linux-container`、`devbin-win`、`c-modernization-kit` の追随が必要な箇所を対象とします。普段お使いの PC の `devbin-win` と WSL の入れ直しはユーザーが行い、担当は、実施できる時点で手順を案内します。GitHub Actions の部品と、取り込んだ外部ライブラリは対象外とします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-002](261226-toolchain-refresh-discussion.md#q-002-対象に含める範囲) | C: PC の入れ直しも対象にする | PC の入れ直しはユーザーが行うので、可能なタイミングで案内を行う | 新規に決定 |

## LADR-006 版を選ぶ規則と締め切り

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

部品が 100 件を超えるため、版を選ぶ共通の規則が必要でした。

### 得られた事実

公開から日が浅い版や、片方の環境にしか配布物がない版があります。Pandoc 3.14 は、Word の文書を読み込むと表の列が消えることがあり、3.15 で直っています ([Issue #12166](https://github.com/jgm/pandoc/issues/12166))。

### 決定

正式版の最新を選び、両方の環境にある部品は同じ版に揃えます。片方に配布物がない場合は、両方で使える最新にします。ほかの部品の要求で使えない版と、既知の不具合がある版は避けます。OS のパッケージと言語の実行環境は、揃える対象から外します。最終仕様を作る日に締め切り、公開から 7 日以上たった版を選びます。脆弱性の修正は 7 日を待ちません。Pandoc は 3.15、pandoc-crossref は 0.3.27 とし、この組に限り 7 日を待ちません。PlantUML は、公表済みの脆弱性の修正版 (1.2026.11) が未公開のため、1.2026.10 とし、docsfw に対策は加えません。`devbin-win` の gcc-libs は、分かれた 5 つのパッケージの 16.2.0-7 とし、それらが必要とする `libwinpthread` を加えます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-003](261226-toolchain-refresh-discussion.md#q-003-採用する版を選ぶ共通の規則) | A: 正式版の最新、両方の環境で同じ版 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-004](261226-toolchain-refresh-discussion.md#q-004-採用する版を締め切る日) | A: 最終仕様を作る日に締め切り、公開から 7 日以上 | なし | 新規に決定 |
| 2026-12-26 12:12 | [Q-024](261226-toolchain-refresh-discussion.md#q-024-pandoc-の版) | A: 3.15 と 0.3.27 | 待機時間を持たず、今回は即時取り込みを計画してよい | 決定を補足 |
| 2026-12-26 16:51 | [Q-026](261226-toolchain-refresh-discussion.md#q-026-plantuml-の脆弱性への対応) | B: 1.2026.10 に上げるだけ | なし | 決定を補足 |
| 2026-12-26 16:51 | [Q-027](261226-toolchain-refresh-discussion.md#q-027-mingw-の-gcc-libs-の版) | B: 分かれた 5 つのパッケージの 16.2.0-7 | なし | 決定を補足 |
| 2026-12-26 17:00 | [Q-028](261226-toolchain-refresh-discussion.md#q-028-mingw-の-dll-が必要とする-libwinpthread-の追加) | A: `libwinpthread` を加える | なし | 決定を補足 |

## LADR-007 コンテナーの Python パッケージの固定

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

版を固定していないパッケージは、イメージを作るたびに変わります。

### 得られた事実

`gcovr`、`hjson`、`markitdown[all]`、`podman-compose`、`pytest`、`pytest-cov` に版の指定がありません。

### 決定

この 6 つの版を固定します。`certifi` は、下限の指定のままとします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-005](261226-toolchain-refresh-discussion.md#q-005-コンテナーの固定していない-python-パッケージ) | A: `certifi` を除く 6 つを固定 | なし | 新規に決定 |

## LADR-008 言語の実行環境と開発ツールの系列

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

複数の系列がある部品について、サポート期限と LTS を踏まえて系列を決める必要がありました。

### 得られた事実

コンテナーの Node.js は、24 の期限が 2028 年 4 月、26 が 2029 年 4 月です。OL9 の Python 3.12 は 2027 年 4 月に提供が終わります。.NET 10 と 11 の期限は同じです。MSVC 14.44 の期限は 2032 年 1 月です。

### 決定

コンテナーの Node.js は 26 とし、OL10 は OS のリポジトリの `nodejs26` を使います。Java は 3 つの OS とも 21 のままとします。Python は OL9 だけを 3.14 に上げ、OL8 と OL10 は 3.12 のままとします。.NET SDK は 10、PowerShell は 7.6、MSVC は 14.44 のままとし、系列の中の最新に更新します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-006](261226-toolchain-refresh-discussion.md#q-006-コンテナーの-nodejs-の系列) | A: 26 (LTS) | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-007](261226-toolchain-refresh-discussion.md#q-007-ol10-の-nodejs-の取得元) | A: OS のリポジトリ | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-008](261226-toolchain-refresh-discussion.md#q-008-コンテナーの-java-の系列) | A: 21 (LTS) のまま | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-009](261226-toolchain-refresh-discussion.md#q-009-コンテナーの-python-の系列) | A: OL9 だけ 3.14 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-010](261226-toolchain-refresh-discussion.md#q-010-net-sdk-の系列) | A: 10 (LTS) のまま | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-011](261226-toolchain-refresh-discussion.md#q-011-powershell-の系列) | A: 7.6 (LTS) のまま | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-012](261226-toolchain-refresh-discussion.md#q-012-windows-の-msvc-の系列) | A: 14.44 のまま | なし | 新規に決定 |

## LADR-009 文書と検査のツールの系列

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

上位の系列が出ているツールについて、上げるかどうかを決める必要がありました。

### 得られた事実

Mermaid 12 では既定の見た目が変わります。docsfw は配色を明示しているため、版を上げるだけでは新しい見た目になりません。

### 決定

Mermaid CLI は 12.2.0 に上げ、図を新しい見た目にします。textlint は 16 系、editorconfig-checker は 4 系、NuGet は 8.0.1 に上げます。OL8 で Doxygen のビルドに使う flex は、2.6.3 のままとします。

暗い画面の新しい配色では、`kanban`、`packet`、`treemap`、`wardley` の 4 種類の図が読めません。個別の設定は加えず、Mermaid の側の対処に任せます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-013](261226-toolchain-refresh-discussion.md#q-013-mermaid-cli-の系列) | B: 12.2.0、新しい見た目 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-014](261226-toolchain-refresh-discussion.md#q-014-textlint-の系列) | A: 16 系 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-015](261226-toolchain-refresh-discussion.md#q-015-editorconfig-checker-の系列) | A: 4 系 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-016](261226-toolchain-refresh-discussion.md#q-016-nuget-の系列) | A: 8.0.1 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-017](261226-toolchain-refresh-discussion.md#q-017-ol8-の-doxygen-のビルドに使う-flex) | A: 2.6.3 のまま | なし | 新規に決定 |
| 2026-12-26 17:50 | [Q-030](261226-toolchain-refresh-discussion.md#q-030-暗い画面で読めなくなる-4-種類の図の配色) | B: 変えない | Mermaid の側の対処に任せる | 決定を補足 |

## LADR-010 CalcApp の対象の .NET

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

`CalcApp` が、期限の切れた .NET 9 を対象にしていました。

### 得られた事実

.NET 9 の期限は 2026-11-10 でした。同じ app のテストは `net10.0` を対象にしています。

### 決定

`CalcApp` の対象を `net10.0` に変更し、関連する文書も直します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-018](261226-toolchain-refresh-discussion.md#q-018-calcapp-の対象の-net) | A: `net10.0` | なし | 新規に決定 |

## LADR-011 評価用イメージと更新の段階

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

CI は常に `:latest` のイメージを使うため、評価の前に更新すると全体に影響します。

### 得られた事実

`oracle-linux-container` のワークフローは、ブランチを指定して起動すると、`:latest` を変えずにイメージを公開できます。

### 決定

作業用のブランチを GitHub Actions でビルドし、ブランチ名のタグで公開して評価します。1 段階目で系列の中の更新、2 段階目で系列を変える更新を行い、それぞれ評価用のイメージと CI で確かめます。`:latest` の更新と `devbin-win` のリリースは、2 段階目の後に 1 回だけ行います。評価の間だけ、Docker Hub に公開しないようワークフローを一時的に変え、最終的にはいまと同じに戻します。評価用のタグは、担当が消し方を案内し、ユーザーが消します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-019](261226-toolchain-refresh-discussion.md#q-019-評価用のコンテナー-イメージの作り方) | A: GitHub Actions で作り、ブランチ名のタグで公開 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-022](261226-toolchain-refresh-discussion.md#q-022-更新を進める段階) | A: 2 段階、公開は最後に 1 回 | なし | 新規に決定 |
| 2026-12-26 12:12 | [Q-025](261226-toolchain-refresh-discussion.md#q-025-評価用のタグの後片付け) | C: ワークフローを変えず、タグを残す | 消し方の案内があればユーザーが削除する。テストの段階では、ワークフローを一時的に変えてもよい。最終的には今と同じにする | 決定を補足 (補足を優先) |

## LADR-012 確認の範囲と検証機の使い方

決定者: Tetsuo Honda  
最終更新日: 2026-12-26

### 背景と課題

更新した環境が正しく動くことを、どこまで確かめるかを決める必要がありました。

### 得られた事実

CI の全体は、1 回に約 5 時間から 7 時間かかります。検証機 4 台の Hyper-V の操作は、Windows 側のセッションの `hyperv-tweezers-mcp` で行えます。

### 決定

CI の全体、発行した文書の更新前後の比較、検証機での確認をすべて行います。Windows は cmk-lab4 で新規導入、cmk-lab3 でアンインストールしてからの入れ直しを確かめます。コンテナーは cmk-lab1 と cmk-lab2 で、3 つの OS のイメージを確かめます。始める前にチェックポイントを作り、終わったら戻します。Hyper-V の操作には `hyperv-tweezers-mcp` を使い、担当が自律的に進めます。`devbin-win` の導入の処理は変えません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-26 12:01 | [Q-020](261226-toolchain-refresh-discussion.md#q-020-c-modernization-kit-の確認の範囲) | A: CI の全体、文書の比較、検証機での確認 | なし | 新規に決定 |
| 2026-12-26 12:01 | [Q-021](261226-toolchain-refresh-discussion.md#q-021-検証機での導入の評価の方法) | A: 新規導入と更新導入 | `hyperv-tweezers-mcp` を活用し、エージェントで自律的に作業を推進すること | 新規に決定 |
| 2026-12-26 17:00 | [Q-029](261226-toolchain-refresh-discussion.md#q-029-devbin-win-の更新の処理の修正) | B: 直さず、入れ直しを案内 | なし | 決定を補足 |
