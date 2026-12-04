<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-05 08:40:00 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QawnvdanraeLsNLWw
稼働 OS: Linux (WSL)
上流文書: `261205-blank-line-migration-overview.md` (全体管理文書)、`261205-blank-line-migration-discussion.md` (検討用 Markdown、合意版 2)、`261205-blank-line-migration-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: `261205-blank-line-migration-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その作業 WBS の `← **CURRENT**` の項目から再開します。この文書は確定した最終仕様です。変更が必要な場合は、検討用 Markdown を改版してから更新してください。
-->

# 261205 空行の規則の一括の移行 最終仕様

ファイル名: `261205-blank-line-migration-design.md`

## 目的

規範 (`app/general/docs/coding-guideline.md` の「処理を区切る空行」節) の「対象 app の `prod` で指摘 0 件」を、全 app で満たします。

## 対象と範囲

- 対象: Git 管理下の `app/*/prod` の `.c` と `.h`。2026-12-05 の時点で指摘があるのは、porter、cplat、cjson、struct-meta、calc、service-sample、string-catalog-sample、override-sample、zlib、tutorial、subfolder-sample の 11 の app (2,378 件) です。
- 対象外: `test` の配下、Git の管理外の展開ソースと生成物、規範とチェッカーの変更。
- 再発の防止の仕組み (CI の検査、make のターゲット) は設けません。規範の「検証」の節に従う手作業の運用とします。

## 仕様

### 移行の方法

1. 各 app で `python3 app/general/bin/check_c_blank_lines.py --fix <Git 管理下の対象ファイル>` を実行し、空行を挿入します。
2. `--fix` が直さない指摘 (porter の `comment-before-else` など) は、手作業で空行を挿入するか、コメントの位置を規範に合わせて直します。空白以外の変更が必要になる指摘が見つかった場合は、その app の作業を止めて報告します。
3. 指摘が 0 件になるまで繰り返します。

### 機械的な確認 (app ごと)

- `check_c_blank_lines.py` の指摘が 0 件であること。
- `git diff -w --ignore-blank-lines` が空であること (空白と空行以外の変更がないこと)。手作業でコメントの位置を直した箇所は、個別に差分を確認します。
- `clang-format --dry-run --Werror` の結果が、変更の前と比べて悪化しないこと (挿入した空行が `MaxEmptyLinesToKeep` の範囲で保持されること)。
- `check_c_topdown.py` と `check_c_doxygen_marker.py` の結果が、変更の前と比べて悪化しないこと。

### 局所ビルドと局所テスト

- Linux で、app ごとに `make` と `make test` を実行し、`.warn` を確認します。同じ app と依存先の make は直列にします。Windows は CI に任せます。

### コミットと順序

- app ごとに 1 コミットとします。サブモジュール (porter、cplat、cjson、zlib) は各リポジトリへ先にコミットし、ルートの app は app ごとにコミットしたうえで、最後にサブモジュールの参照を更新します。
- cplat は、managed-system の案件が cplat の実装に入る前に push します。push の後、Windows 側のセッションへ cplat の取り込み (`git pull`) を依頼します。
- CI は、案件 `261205-makefw-windows-long-path` の変更とまとめて 1 回で確かめます。

## 知見の反映計画

正本への反映はありません。規範とチェッカーは変更しません。

## 受入条件

1. 対象の 11 の app で、Git 管理下の `prod` の `.c` と `.h` の指摘が 0 件です。
2. 各 app のコミットで、`git diff -w --ignore-blank-lines` が空です (手作業でコメントの位置を直した箇所を除く)。
3. Linux の局所ビルドと局所テストが成功し、`.warn` に新しい警告がありません。
4. CI (案件 `261205-makefw-windows-long-path` と共有の 1 回) の全ジョブが成功します。
5. Windows 側のセッションへの cplat の取り込みの依頼が済んでいます。
