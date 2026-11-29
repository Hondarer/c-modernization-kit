<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-11-30 08:36:00 JST
最終更新エージェント: kiro / セッション ID: sess_99d7c6d5-982e-4a6a-8329-a2bba4f14201
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-backlog.md` (対策元の残課題一覧)、`../past/261128-process-orchestration-sample-review-fix-backlog.md` (対策元の残課題一覧)、`../past/261127-process-orchestration-sample-backlog.md` (対策元の残課題一覧)。削除されている場合があります。
下流文書: `261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)、`261130-process-orchestration-sample-remaining-backlog-design.md` (最終仕様)、`261130-process-orchestration-sample-remaining-backlog-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261130 プロセス サンプル残課題対策 全体管理

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261130-process-orchestration-sample-remaining-backlog-discussion.md`) に、決定事項は簡易 ADR (`261130-process-orchestration-sample-remaining-backlog-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261130-process-orchestration-sample-remaining-backlog

検討用 Markdown の版: 1

状態: 検討中

## 作業 WBS と進捗管理

この案件の作業 WBS です。フェーズ 4 の作業項目は、[Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) で今回の範囲が決まった後に具体化します。

凡例: ⏸ 未着手、🔄 実施中、🚫 ブロック中、⚠ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- 🚫 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対象の残課題の現状をコードと文書で確認し、対策元の 3 つの `backlog.md` に継続案件の開始を記録)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 (Q-001 〜 Q-010) の作成、初期の簡易 ADR と当該作業の残課題一覧の作成
    - 🚫 1.3. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名または発言者)。停止理由: ユーザーの回答待ち ([Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) 〜 [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い)) ← **CURRENT**
    - ⏸ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、WBS の見直し (対策元の `backlog.md` へ合意方針と見送りの決定を随時反映)
- ⏸ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ⏸ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ⏸ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答またはユーザーの明示的な指示との一致を確認)
- ⏸ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ⏸ 3.1. `261130-process-orchestration-sample-remaining-backlog-design.md` の作成 (対策元の `backlog.md` へ確定方針と状態を反映)
    - ⏸ 3.2. 最終仕様における受入条件と整合性の確認
    - ⏸ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート)
- ⏸ 4. 承認された最終仕様に従った作業の実施 (Q-001 の回答後に具体化)
    - ⏸ 4.1. 今回の範囲の残課題ごとの対象ファイルの作成・更新 (対策元の `backlog.md` の該当課題を完了時に随時更新)
    - ⏸ 4.2. Windows の実機での確認 (指揮役の Claude Code が担当)
    - ⏸ 4.3. 正本ドキュメントおよびコード コメントへの永続的知見の反映
    - ⏸ 4.4. 局所テストおよび機械的検証 (`make`、`make test`、`clang-format`、`check_c_topdown.py`、`text_style_jp.py` など)
    - ⏸ 4.5. 受入条件への適合確認
    - ⏸ 4.6. 簡易 ADR の最終確認
    - ⏸ 4.7. 残課題一覧の再構築と整理 (今回の範囲外にした残課題の転記と、対策元の `backlog.md` の最終状態の確定)
- ⏸ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸ 5.1. 成果物・検証結果・残課題の提示
    - ⏸ 5.2. 対話セッションにおける成果物の承認の受付

## 対象と参照資料

対象成果物: 未確定 (Q-001 の回答で決まります)

今回の対象範囲: 未確定。検討の対象とする残課題は次のとおりです (ユーザーの指示、2026-11-30)。

Table: 検討の対象とする残課題

| 対策元 | 課題 ID | 題名 |
| --- | --- | --- |
| `261130-process-orchestration-sample-backlog.md` | BL-001 | IPC 層のメモリ確保の失敗を注入する単体テストの要否の評価 |
| `../past/261128-process-orchestration-sample-review-fix-backlog.md` | BL-001 | Linux の SYSTEM スコープのアドレス方式の決定 |
| 同上 | BL-002 | SYSTEM スコープでの受信バッファーの合計上限 |
| 同上 | BL-003 | Windows の AF_UNIX で接続相手を確かめる手段の調査 |
| 同上 | BL-007 | サーバー停止時に名前付きパイプの取り消し待ちの接続が解放されない |
| 同上 | BL-008 | 共通サービス空間の異ユーザー権限と実機検証 |
| 同上 | BL-009 | Windows の性能比較と cplat への IPC 統合 |
| 同上 | BL-010 | 名前付きパイプの保護を直接確かめるテストの要否の評価 |
| `../past/261127-process-orchestration-sample-backlog.md` | BL-001 | 共通サービス空間の異ユーザー権限適用と実機検証 (review-fix の BL-008 へ転記済み) |
| 同上 | BL-002 | Windows 実機でのトランスポート性能比較と cplat への汎用 IPC 統合 (review-fix の BL-009 へ転記済み) |

書き込み可能な検討文書: この文書、検討用 Markdown (`261130-process-orchestration-sample-remaining-backlog-discussion.md`)、簡易 ADR (`261130-process-orchestration-sample-remaining-backlog-lightadr.md`)、当該作業の残課題一覧 (`261130-process-orchestration-sample-remaining-backlog-backlog.md`)。対策元の 3 つの `backlog.md` には、継続作業の開始の記録と下流文書のパスだけを追記します。

参照資料と版: 2026-11-30 時点のワーク ツリー。各課題の現状の確認に、次の資料を使いました。

- `prod/libsrc/process_orchestration/ipc/` の `ipc_endpoint.c`、`ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc_win_security.c`、`ipc_client.c`、および `orchestrator/orchestrator_client.c`
- `prod/include/process_orchestration/ipc.h`
- `test/src/libprocess_orchestrationTest/` と `test/src/integration/` のテストのソース
- `docs/verification-guide.md`
- `app/cplat/prod/include/cplat/` (IPC の機能の有無の確認だけ。変更なし)
- `app/general/docs/coding-guideline.md` の「確保失敗の検査」、`framework/testfw/include/mock_stdlib.h`
- Microsoft Learn の [CancelIoEx](https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func) と Winsock の IOCTL の一覧 (2026-11-30 に参照)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | ユーザーの指示 (2026-11-30)。PoC の残課題を、正しい最終形に向けて対策する ([LADR-001](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-001-案件の名前と置き場所と検討の対象)、[LADR-002](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-002-推奨は互換性より正しい最終形を優先する)) |
| 範囲・境界 | 未解決 | 今回の範囲と別案件への分割は [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲)、別案件の順序は [Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) |
| 入力・根拠 | 確認済み | 対策元の 3 つの残課題一覧と、2026-11-30 のワーク ツリーで各課題の現状を確認 (「対象と参照資料」) |
| 整合性・依存関係 | 未解決 | 正本が過去の課題 ID に依存している ([Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い))。既定のトランスポートは接続相手の確認の調査に依存する ([Q-008](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-008-windows-の-af_unix-の接続相手の確認の扱い)、[Q-009](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-009-windows-の既定のトランスポートを決める基準)) |
| 実現性・例外 | 未解決 | リアクターの破棄の解放の順序と期限 ([Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方)、[Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限))。Windows の実機での確認が必要な項目がある |
| 受入条件・検証 | 未解決 | テストの要否と範囲 ([Q-005](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-005-名前付きパイプの保護を直接確かめるテストの要否)、[Q-006](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-006-メモリ確保の失敗のテストの要否と時期)、[Q-007](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-007-メモリ確保の失敗のテストの範囲)) |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) | 今回の案件で扱う残課題の範囲 | 未回答 | Q-002 〜 Q-010 | 未反映 |
| [Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) | 別案件にする共通サービス空間と cplat 統合の順序 | 未回答 | Q-001 | 未反映 |
| [Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方) | 名前付きパイプのリアクターの破棄の直し方 | 未回答 | Q-001、Q-004 | 未反映 |
| [Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限) | 取り消した入出力の完了を待つ期限 | 未回答 | Q-003 | 未反映 |
| [Q-005](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-005-名前付きパイプの保護を直接確かめるテストの要否) | 名前付きパイプの保護を直接確かめるテストの要否 | 未回答 | Q-001 | 未反映 |
| [Q-006](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-006-メモリ確保の失敗のテストの要否と時期) | メモリ確保の失敗のテストの要否と時期 | 未回答 | Q-001、Q-007 | 未反映 |
| [Q-007](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-007-メモリ確保の失敗のテストの範囲) | メモリ確保の失敗のテストの範囲 | 未回答 | Q-006 | 未反映 |
| [Q-008](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-008-windows-の-af_unix-の接続相手の確認の扱い) | Windows の AF_UNIX の接続相手の確認の扱い | 未回答 | Q-001、Q-009 | 未反映 |
| [Q-009](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-009-windows-の既定のトランスポートを決める基準) | Windows の既定のトランスポートを決める基準 | 未回答 | Q-001、Q-008 | 未反映 |
| [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) | 過去の課題 ID を参照するコメントと文書の扱い | 未回答 | Q-001 | 未反映 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261130-process-orchestration-sample-remaining-backlog-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 未確定

最終仕様 (design.md) の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-30 07:58 | 案件の開始 | ユーザー (Tetsuo Honda) の指示 (2026-11-30、Claude Code の対話)「process-orchestration-sample の残課題の案件を開始して検討しましょう」により、全体管理文書を作成。簡易 ADR に LADR-001 〜 LADR-003 を記録 |
| 2026-11-30 08:05 | 対策元の残課題一覧の更新 | `261130-process-orchestration-sample-backlog.md` の BL-001 と、review-fix の残課題一覧の BL-001、BL-002、BL-003、BL-007、BL-008、BL-009、BL-010 を「検討中」にし、継続案件の開始と下流文書を記録。`261127-process-orchestration-sample-backlog.md` は、BL-001 と BL-002 に継続案件の開始を追記し、状態は「次フェーズへ転記」のまま |
| 2026-11-30 08:35 | 検討用 Markdown の版 1 の作成 | Q-001 〜 Q-010 を作成。調査で見つけた 2 件を、当該作業の残課題一覧の BL-001 と BL-002 に記録。ユーザーの回答待ちで停止 |

## 反映と検証の記録

未着手。
