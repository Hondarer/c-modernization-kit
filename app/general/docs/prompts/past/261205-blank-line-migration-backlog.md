<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-05 22:16:12 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-blank-line-migration-overview.md` (全体管理文書)、`261205-blank-line-migration-discussion.md` (検討用 Markdown)、`261205-blank-line-migration-lightadr.md` (簡易 ADR)、`261205-blank-line-migration-design.md` (最終仕様)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。
-->

# 261205 空行の規則の一括の移行 残課題一覧

ファイル名: `261205-blank-line-migration-backlog.md`

## 案件の識別

案件名: `261205-blank-line-migration`  
作成日: `2026-12-05`  
整理状態: 第 3 ゲートの前に整理済み

この文書は、作業中に気付いた範囲外の事項を随時記録しています。第 3 ゲートの前に再構築して整理します。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | 閉じ波括弧と else の間のコメントの前に空行があると、comment-before-else を検出しない | 作業中摘出 | 低 | 移管済 (案件 261205-c-checker-followup。同案件のコミット 2 で対策済み) |

## BL-001 閉じ波括弧と else の間のコメントの前に空行があると、comment-before-else を検出しない

### 概要と問題点

- **現状の事象**: `app/general/bin/check_c_blank_lines.py` は、閉じ波括弧の直後の行にコメントがあり、続いて `else` がある場合に `comment-before-else` を報告します。閉じ波括弧とコメントの間に空行を入れると、規範 (`app/general/docs/coding-guideline.md` の「閉じ波括弧と `else` の間にはコメントを置きません」) に反したままでも、指摘が 0 件になります (2026-12-05、`app/porter/prod/libsrc/porter/security/potr_auth.c` の移行時に確認)。
- **本来あるべき姿**: 閉じ波括弧と `else` の間にコメントがあれば、空行の有無によらず検出する状態です。

### 経緯と見送り理由

- **摘出契機**: この案件の移行で、担当が空行の挿入で指摘を解消した箇所を、統括のレビューで規範違反と判断しました。該当箇所は、コメントを `else if` のブロックの中へ移して直しました。
- **今回の見送り理由**: チェッカーの変更は、この案件の対象外です (最終仕様の「対象外: 規範とチェッカーの変更」)。

### 影響範囲とリスク

- **影響対象**: `check_c_blank_lines.py` を使う全 app の `prod`。
- **放置した場合のリスク**: 空行の挿入で指摘を回避した規範違反が、検出されずに残ります。

### 推奨される対応策

- **恒久対応案**: `comment-before-else` の判定で、閉じ波括弧と `else` の間の空行を読み飛ばしてコメントの有無を調べるよう直し、`app/general/bin_test/test_check_c_blank_lines.py` に空行を挟む例を加えます。
