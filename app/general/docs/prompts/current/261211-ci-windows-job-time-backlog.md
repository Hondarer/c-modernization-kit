<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-12 09:27:27 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261211-ci-windows-job-time-overview.md` (全体管理文書)、`261211-ci-windows-job-time-discussion.md` (検討用 Markdown)、`261211-ci-windows-job-time-lightadr.md` (簡易 ADR)、`261211-ci-windows-job-time-design.md` (最終仕様)。削除されている場合があります。
下流文書: なし
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。
-->

# 261211 CI の時間とビルドの予算 残課題一覧

## 案件の識別

検討 ID: 261211-ci-windows-job-time

整理状態: 随時追記中

## 残課題一覧

| 課題 | 題名 | 摘出の契機 | 優先度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | runner が app の起動に失敗すると待ち続ける | 作業中摘出 | 中 | 未着手 |

## BL-001 runner が app の起動に失敗すると待ち続ける

### 概要と問題点

`framework/makefw/bin_internal/run_ordered_subdir_target.sh` が app の make を起動できない場合 (例: `setsid` がスクリプトを実行できない場合)、終了コードのファイルが作られず、runner がその app の終了を待ち続けます。段階 2 の実装中に Claude Code の CLI が気付いた、変更前からの問題です。

### 経緯と見送り理由

段階 2 の範囲 (予算の割り振りと途中経過の表示) の外のため、この案件では対策していません。

### 影響範囲とリスク

(整理の段階で記載します)

### 推奨される対応策

(整理の段階で記載します)
