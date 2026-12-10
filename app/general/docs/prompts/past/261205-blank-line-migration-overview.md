<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-05 22:54:30 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QawnvdanraeLsNLWw
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧 `261203-past-backlog-inventory-backlog.md` (BL-027)。削除されている場合があります。
下流文書: `261205-blank-line-migration-discussion.md` (検討用 Markdown)、`261205-blank-line-migration-lightadr.md` (簡易 ADR)、`261205-blank-line-migration-design.md` (最終仕様)、`261205-blank-line-migration-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261205 空行の規則の一括の移行 全体管理

ファイル名: `261205-blank-line-migration-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261205-blank-line-migration-discussion.md`) に、決定事項は簡易 ADR (`261205-blank-line-migration-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261205-blank-line-migration

検討用 Markdown の版: 2

状態: 作業中

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前と完了直後にこの文書を更新します。決定事項は簡易 ADR に、見送り事項や範囲外の気付きは残課題一覧 (`261205-blank-line-migration-backlog.md`) に記録します。対策元の残課題一覧 (general 棚卸しの BL-027) の状態と経緯も、進行に応じて随時更新します。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (指摘の再検査、CI と make の呼び出しの有無の確認。対策元の BL-027 を「検討中」へ更新し、継続案件の開始を記録)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261205-blank-line-migration-discussion.md#q-001-移行の単位) から [Q-005](261205-blank-line-migration-discussion.md#q-005-検証の範囲)) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (2026-12-05 02:13 から 02:14 に保存された回答を記録。全 Q が解決済み)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、WBS の見直し、対策元 backlog への反映
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定
- ✅ 3. 最終仕様の作成と承認の受付
    - ✅ 3.1. `261205-blank-line-migration-design.md` の作成 (対策元 BL-027 の状態を「対応中」へ更新)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート。2026-12-05 02:27 に承認)
- ✅ 4. 承認された最終仕様に従った作業の実施 (サブエージェント B が実施し、統括がレビューする)
    - ✅ 4.1. app ごとの `--fix` の適用と手作業の修正 (porter、cplat、cjson、zlib、struct-meta、calc、service-sample、string-catalog-sample、override-sample、tutorial、subfolder-sample)
    - ✅ 4.2. app ごとの機械的な確認 (指摘 0 件、`git diff -w` が空、clang-format・topdown・doxygen-marker の悪化なし)
    - ✅ 4.3. app ごとの Linux の局所ビルドと局所テスト、`.warn` の確認
    - ✅ 4.4. 統括のレビュー
    - ✅ 4.5. コミットと push (cplat を先に)、Windows 側のセッションへの cplat の取り込みの依頼 (Windows 側は 2026-12-05 にルート 6284ce14、cplat 797d22a3 へ取り込み済み)
    - ✅ 4.6. CI の確認 (案件 261205-makefw-windows-long-path と共有の 1 回) (CI 47496021686 が全ジョブ成功。警告なし)
    - ✅ 4.7. 受入条件への適合確認 (5 項目すべて適合。11 の app の指摘 0 件を再確認)
    - ✅ 4.8. 簡易 ADR の最終確認 (LADR-001 から LADR-005 が実装と一致)
    - ✅ 4.9. 残課題一覧の再構築と整理、対策元 BL-027 の最終状態の確定 (BL-001 は案件 261205-c-checker-followup へ移管。BL-027 は対策済み)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 成果物の承認の受付 (2026-12-05 22:54 にユーザーが対話で承認)

## 対象と参照資料

対象成果物: Git 管理下の `app/*/prod` の `.c` と `.h` (指摘のある 11 の app)。再発の防止の回答しだいで、`.github/workflows/ci.yml` または make の設定も対象になります。

今回の対象範囲: general 棚卸しの BL-027。Git の管理外の展開ソース (cJSON 本体、lua、sqlite、zlib 本体、openssl など) と生成物は対象外です。

書き込み可能な検討文書: この文書、検討用 Markdown (`261205-blank-line-migration-discussion.md`)、簡易 ADR (`261205-blank-line-migration-lightadr.md`)

参照資料と版: ルート 57dc5f94 と各サブモジュールの main (2026-12-05)。規範は `app/general/docs/coding-guideline.md` の「処理を区切る空行」節。チェッカーは `app/general/bin/check_c_blank_lines.py`。

2026-12-05 の再検査 (Linux、Git 管理下のファイルだけ) の件数:

| app | 件数 | ファイル数 |
| --- | --- | --- |
| porter | 1,279 | 58 |
| cplat | 975 | 66 |
| cjson | 79 | 2 |
| struct-meta | 18 | 6 |
| calc | 8 | 4 |
| service-sample | 6 | 2 |
| string-catalog-sample | 4 | 2 |
| override-sample | 3 | 2 |
| zlib | 3 | 1 |
| tutorial | 2 | 2 |
| subfolder-sample | 1 | 1 |
| 合計 | 2,378 | 146 |

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 規範の「対象 app の `prod` で指摘 0 件」を全 app で満たし、変更したファイルの検証で既存の指摘が混ざらない状態にする。ユーザーの指示 (2026-12-05) と、規範の新設時に既存も移す方針 |
| 範囲・境界 | 確認済み | [Q-003](261205-blank-line-migration-discussion.md#q-003-対象の範囲)、[Q-004](261205-blank-line-migration-discussion.md#q-004-cplat-への適用の時期) |
| 入力・根拠 | 確認済み | 2026-12-05 の再検査、BL-027 の `--fix` の試行 (2026-12-03) |
| 整合性・依存関係 | 確認済み | [Q-001](261205-blank-line-migration-discussion.md#q-001-移行の単位)、[Q-004](261205-blank-line-migration-discussion.md#q-004-cplat-への適用の時期) (managed-system の案件との競合) |
| 実現性・例外 | 確認済み | `--fix` で直らない指摘は porter の 1 件 (BL-027 の試行) |
| 受入条件・検証 | 確認済み | [Q-002](261205-blank-line-migration-discussion.md#q-002-再発の防止の手段)、[Q-005](261205-blank-line-migration-discussion.md#q-005-検証の範囲) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261205-blank-line-migration-discussion.md#q-001-移行の単位) | 移行の単位 | 解決済み | なし | LADR-002 |
| [Q-002](261205-blank-line-migration-discussion.md#q-002-再発の防止の手段) | 再発の防止の手段 | 解決済み | Q-003 | LADR-003 |
| [Q-003](261205-blank-line-migration-discussion.md#q-003-対象の範囲) | 対象の範囲 | 解決済み | なし | LADR-002 |
| [Q-004](261205-blank-line-migration-discussion.md#q-004-cplat-への適用の時期) | cplat への適用の時期 | 解決済み | managed-system の案件 | LADR-004 |
| [Q-005](261205-blank-line-migration-discussion.md#q-005-検証の範囲) | 検証の範囲 | 解決済み | 案件 A の Q-009 | LADR-005 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261205-blank-line-migration-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (2026-12-05 02:18)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-05 02:24 版 (2026-12-05 02:27 に承認)

更新予定の成果物: 最終仕様の「対象と範囲」のとおり

受入条件: 最終仕様の「受入条件」のとおり

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-05 01:35 | 案件の開始 | ユーザーの指示「案件 A と B で進める」(2026-12-05、対話)。案件 B は、Fable による次のイテレーションの案件の選定 (2026-12-04) の推奨案。全体管理文書、検討用 Markdown、簡易 ADR を作成し、対策元の BL-027 の状態を「検討中」へ更新 |
| 2026-12-05 02:18 | 回答の記録と第 1 ゲートの通過 | Q-001 から Q-005 の回答を記録し、全 Q を解決済みにした (Q-002 は推奨と異なる C: 手作業の運用のまま)。簡易 ADR に LADR-002 から LADR-005 を追加。検討用 Markdown の版を 2 とした |
| 2026-12-05 02:25 | 最終仕様の作成 | `261205-blank-line-migration-design.md` を作成。第 2 ゲートの承認待ち |
| 2026-12-05 02:27 | 第 2 ゲートの通過 | ユーザーが対話で「承認します。claude シリーズのサブエージェントで作業を進めてあなたは管理とレビュー。別 OS で待機している claude も用意してあります」と指示。作業 WBS の 4 を担当付きで詳細化 |
| 2026-12-05 08:00 | 実装の完了と統括のレビュー | 担当 B が 11 app の移行と Linux の局所ビルドとテストを完了。統括のレビューで、porter の `potr_auth.c` の `comment-before-else` を空行の挿入で回避していたため、規範 (閉じ波括弧と `else` の間にコメントを置かない) に従ってコメントを `else if` のブロックの中へ移し、porter の prod を再ビルドした。最終仕様の確認の記述「`git diff -w` が空」は空行の挿入で満たせないため、「`git diff -w --ignore-blank-lines` が空」に訂正した (確認の意図は同じ)。チェッカーの検出漏れを残課題 BL-001 に記録 |
| 2026-12-05 08:05 | コミットと push、Windows への取り込み | ユーザーがこのセッションのすべての git 操作を許可。cplat (先行)、porter 93bb7ca、cjson 9a2d518、zlib 582690d、ルートの 7 app のコミットとサブモジュールの参照の更新を push ([skip ci])。Windows 側のセッションが、ルート 6284ce14、cplat 797d22a3 へ取り込んだ |
| 2026-12-05 22:16 | CI の確認と受入条件の照合 | 共有の CI 47496021686 が全ジョブ成功し、警告はない。11 の app の Git 管理下の `prod` で `check_c_blank_lines.py` の指摘 0 件を再確認。受入条件の 5 項目に適合 (Windows 側のセッションは cplat 55a19892 を取り込み済み)。残課題 BL-001 を案件 261205-c-checker-followup へ移管し、対策元の BL-027 を対策済みにした |
| 2026-12-05 22:54 | 第 3 ゲートの承認 | ユーザーが対話で「A と B の完了を承認します」と承認。案件を完了とし、文書を past へ移す |

## 反映と検証の記録

未着手。
