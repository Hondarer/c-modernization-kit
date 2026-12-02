<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-02 11:30:00 JST
最終更新エージェント: claude code (統括 c-modernization-kit-c6 から起動した担当サブエージェント)
稼働 OS: Linux (WSL)
上流文書: `../past/261127-process-orchestration-sample-backlog.md` (残課題一覧)、`../past/261128-process-orchestration-sample-review-fix-backlog.md` (残課題一覧)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。継続案件 `261130-process-orchestration-sample-remaining-backlog`: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)、`261130-process-orchestration-sample-remaining-backlog-backlog.md` (残課題一覧)。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 プロセスとりまとめサンプル 残課題一覧

ファイル名: `261130-process-orchestration-sample-backlog.md`

## 案件の識別

案件名: `261130-process-orchestration-sample`  
作成日: `2026-11-30`  
整理状態: 整理済み

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録したものです。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理しています。当該作業中に解消した問題や、仕様・制約として容認した問題点は整理時に除外しています。後続の継続作業でこの文書の残課題を対策する場合は、このファイルや記載を削除せず、継続作業の開始時から進行に応じて各項目の状態および経緯と対処を随時更新します。また、フェーズ分けした対策で未対処の項目がある場合は、最新作業の backlog にも転記します。各項目はチケット管理システム (GitHub Issues、Jira など) への起票にそのまま利用できる詳細度・具体性で記載されています。

この文書は、単体の残課題一覧です。対策元 `../past/261127-process-orchestration-sample-backlog.md` の BL-014 のうち、メモリ確保の失敗を注入する単体テストの要否を、この文書の BL-001 へ移管しました。対策元の状態は「移管済」です。BL-014 の他の経路は、継続案件 `261128-process-orchestration-sample-review-fix` で対処済みです。

## 残課題一覧

Table: プロセスとりまとめサンプルの残課題

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| [BL-001](#bl-001-ipc-層のメモリ確保の失敗を注入する単体テストの要否の評価) | IPC 層のメモリ確保の失敗を注入する単体テストの要否の評価 | 過去 backlog からの転記 | 中 | 対策済み |

## BL-001 IPC 層のメモリ確保の失敗を注入する単体テストの要否の評価

### 概要と問題点

- **現状の事象**: IPC 層 (`prod/libsrc/process_orchestration/ipc/` と `prod/libsrc/process_orchestration/orchestrator/`) では、`malloc` と `calloc` の失敗経路を単体テストで確認していません。呼び出し数は、`ipc_server.c` が 7、`ipc_transport_unix_linux.c` が 7、`ipc_transport_unix_windows.c` が 7、`ipc_transport_pipe_windows.c` が 4、`ipc_client.c` と `ipc_win_security.c` と `orchestrator_client.c` が各 1 です。testfw には `mock_malloc` と `mock_calloc` があります。対策元 BL-014 の他の経路 (部分送信、`EINTR` と部分読み込み、`accept4` の失敗、`SO_PEERCRED` の不一致、Windows の取り消した入出力の完了待ち) は、継続案件 `261128-process-orchestration-sample-review-fix` で対処済みです。未確認の経路は、メモリ確保の失敗を注入する単体テストです。
- **本来あるべき姿**: メモリ確保の失敗を注入する単体テストの要否を評価し、不要と判断すればこの残課題を削除し、必要と判断すれば `cplat` への統合で確保の方法を見直す際に失敗経路を確認できること。

### 経緯と見送り理由

- **摘出契機**: 過去 backlog からの引き継ぎ。対策元 [BL-014](../past/261127-process-orchestration-sample-backlog.md#bl-014-os-api-の直接利用による異常系の単体テスト不足) です。2026-11-29 の継続案件の検証で、最終仕様と LADR-014 が挙げる「メモリ確保の失敗」の単体テストが `test/` にないことが記録され、状態が「要確認」のまま past へ移りました。
- **今回の見送り理由**: 2026-11-30 の対話で、ユーザー (Tetsuo Honda) が、残課題として `current/` に書き出し、まず要否を評価すると決めたためです (選択肢 B)。テストの作成は、この評価より前には行いません。
- **継続作業での経緯と対処**: 対策元の状態は「移管済」で、移管先はこの文書の BL-001 です。2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-12-02 に最終仕様 (`261130-process-orchestration-sample-remaining-backlog-design.md`) がユーザーに承認され、28 か所の確保を 1 か所ずつ失敗させる単体テスト (作業の単位 U5、U6) で対策します (状態: 対応中)。2026-12-02 に、28 か所の確保のそれぞれを失敗させるテストを、`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest` に加えました。あわせて、`pos_ipc_win_verify_process_user` が確保の失敗を `CPLAT_ERR_OUT_OF_MEMORY` で返すよう変更しました (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: `prod/libsrc/process_orchestration/ipc/` の `ipc_server.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc_transport_pipe_windows.c`、`ipc_client.c`、`ipc_win_security.c`、および `prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c`。
- **放置した場合のリスク**: メモリ確保の失敗時の戻り値と後始末に不具合があっても、単体テストでは検出されません。

### 推奨される対応策

- **恒久対応案**: まず要否を評価します。必要と判断した場合も、テストはすぐには作らず、`cplat` への統合で確保の方法を見直す際に合わせて扱います。その統合は、対策元 BL-002 を転記した [BL-009](../past/261128-process-orchestration-sample-review-fix-backlog.md#bl-009-windows-の性能比較と-cplat-への-ipc-統合) です。関連する [BL-008](../past/261128-process-orchestration-sample-review-fix-backlog.md#bl-008-共通サービス空間の異ユーザー権限と実機検証) は、対策元 BL-001 の転記です。不要と判断すれば、この残課題を削除します。
- **参考情報**: 対策元 [BL-014](../past/261127-process-orchestration-sample-backlog.md#bl-014-os-api-の直接利用による異常系の単体テスト不足)、review-fix の LADR-014、`framework/testfw/include/mock_stdlib.h` の `mock_malloc` と `mock_calloc`。
