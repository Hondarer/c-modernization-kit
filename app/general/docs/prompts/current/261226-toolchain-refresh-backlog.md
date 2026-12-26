<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-26 16:51:28 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53UCcynRuFpvpHwADCx
稼働 OS: Linux (WSL)
上流文書: `261226-toolchain-refresh-overview.md`、`261226-toolchain-refresh-design.md`、`261226-toolchain-refresh-discussion.md`、`261226-toolchain-refresh-lightadr.md` (削除あり)
下流文書: (この残課題一覧を対策する継続作業の生成物パスを追記。未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。「整理状態」が「随時追記中」なら第 3 ゲート前に整理します。残課題を対策する場合は新規案件として開始し、このファイルは削除せず継続作業の進行に合わせて随時更新します。
-->

# 261226 開発環境の部品の最新化 残課題一覧

## 案件の識別

案件名: 開発環境の部品の最新化  
作成日: 2026-12-26  
整理状態: 随時追記中

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | PlantUML の 1.2026.11 への更新 | 作業中摘出 | 中 | 未着手 |

## BL-001 PlantUML の 1.2026.11 への更新

### 概要と問題点

- **現状の事象**: PlantUML と `@plantuml/core` の 1.2026.10 以前には、公表済みの脆弱性が 2 件あります ([GHSA-gj5j-796f-m2qr](https://github.com/plantuml/plantuml/security/advisories/GHSA-gj5j-796f-m2qr)、[GHSA-qvxr-98g9-329w](https://github.com/plantuml/plantuml/security/advisories/GHSA-qvxr-98g9-329w)。どちらも深刻度は中)。
- **本来あるべき姿**: 修正を含む 1.2026.11 以降を使います。

### 経緯と見送り理由

- **摘出契機**: `oracle-linux-container` の段階 1 の作業中に見つかりました。
- **今回の見送り理由**: 2026-12-26 の時点で、1.2026.11 が公開されていません。ユーザーの判断 (Q-026) により、1.2026.10 とし、docsfw に対策は加えません。
- **継続作業での経緯と対処**: なし

### 影響範囲とリスク

- **影響対象**: `oracle-linux-container`、`devbin-win`、`framework/docsfw`
- **放置した場合のリスク**: 細工した図を表示すると、docsfw の図の枠の中で外部のスクリプトが動きます。枠は `sandbox` でページ本体から切り離されているため、閲覧中のページの内容には触れられません。もう 1 件は、読み取り先を制限する設定を使っていないため、当たりません。

### 推奨される対応策

- **恒久対応案**: 1.2026.11 の正式版の公開後に、3 つのリポジトリの版を同時に上げます。
- **参考情報**: `framework/docsfw/bin_internal/build-browser-assets.js`
