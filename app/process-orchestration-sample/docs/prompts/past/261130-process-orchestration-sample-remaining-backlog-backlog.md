<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-11 07:51:32 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-design.md` (最終仕様)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。 継続案件 (BL-003、BL-005、BL-007、BL-008、BL-009、BL-010、および BL-004 の転記): `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)、`261205-process-orchestration-sample-backlog-phase3-design.md` (最終仕様。修正の段階と移設の段階)、`261205-process-orchestration-sample-backlog-phase3-backlog.md` (残課題一覧)。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 プロセス サンプル残課題対策 残課題一覧

## 案件の識別

案件名: `261130-process-orchestration-sample-remaining-backlog`  
作成日: `2026-11-30`  
整理状態: 整理済み

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録するための文書です。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理します。今回の範囲外にした対策元の残課題は、整理の段階でこの文書へ転記します。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| [BL-001](#bl-001-名前付きパイプのリアクターの破棄で受け付けの-overlapped-を完了の前に解放する) | 名前付きパイプのリアクターの破棄で受け付けの OVERLAPPED を完了の前に解放する | 作業中摘出 | 高 | 対策済み |
| [BL-002](#bl-002-テストのコメントと検証手順書が過去の課題-id-を参照する) | テストのコメントと検証手順書が過去の課題 ID を参照する | 作業中摘出 | 低 | 対策済み |
| [BL-003](#bl-003-名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない) | 名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない | 作業中摘出 | 中 | 対策済み |
| [BL-004](#bl-004-共通サービス空間の実装と異ユーザーの実機検証) | 共通サービス空間の実装と異ユーザーの実機検証 | 見送り | 中 | 移管済 (261205-process-orchestration-sample-backlog-phase3-backlog.md BL-016) |
| [BL-005](#bl-005-cplat-への汎用-ipc-の統合) | cplat への汎用 IPC の統合 | 見送り | 中 | 対策済み |
| [BL-006](#bl-006-製品のソースに空行の規則の指摘が-11-件ある) | 製品のソースに空行の規則の指摘が 11 件ある | 作業中摘出 | 低 | 対策済み |
| [BL-007](#bl-007-テスト全体の-libs-が-cplat-のインポート-ライブラリを加えるため-windows-で-mock_cplat-を使うテストが個別に除く必要がある) | テスト全体の LIBS が cplat のインポート ライブラリを加えるため、Windows で mock_cplat を使うテストが個別に除く必要がある | 作業中摘出 | 低 | 対策済み |
| [BL-008](#bl-008-windows-の-af_unix-の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される) | Windows の AF_UNIX の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される | 作業中摘出 | 中 | 対策済み (古い版の未確認事項は 261205-process-orchestration-sample-backlog-phase3-backlog.md BL-018 へ移管済) |
| [BL-009](#bl-009-新設した単体テストのディレクトリで対象のソースの条件網羅-c2-を満たしていない) | 新設した単体テストのディレクトリで、対象のソースの条件網羅 (C2) を満たしていない | 検討時見送り | 低 | 移管済 (一部対策済み (Windows 専用 3 件は 261205-process-orchestration-sample-backlog-phase3-backlog.md BL-017 へ移管済)) |
| [BL-010](#bl-010-版の不一致の応答の後に未読のデータを残して閉じると-windows-で応答が失われる場合がある) | 版の不一致の応答の後に、未読のデータを残して閉じると、Windows で応答が失われる場合がある | 作業中摘出 | 低 | 対策済み |

## BL-001 名前付きパイプのリアクターの破棄で受け付けの OVERLAPPED を完了の前に解放する

### 概要と問題点

- **現状の事象**: `ipc_transport_pipe_windows.c` の `pipe_win_reactor_destroy` は、受け付けのパイプに `CancelIoEx` を呼んで閉じた直後に、受け付け用の OVERLAPPED (`reactor->accept_ov`) を含むリアクターを `free` します。`CancelIoEx` は完了を待たないため、OS が取り消しの完了の状態を、解放した領域へ書き込む可能性があります。
- **本来あるべき姿**: 取り消した受け付けの完了を受け取ってから、OVERLAPPED を含む領域を解放すること ([CancelIoEx](https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func) の戻り値の説明)。

### 経緯と見送り理由

- **摘出契機**: 案件の開始時の調査 (2026-11-30)。review-fix の BL-007 の現状を確かめる中で見つけました。
- **今回の見送り理由**: 見送りません。[Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方) と [Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限) の回答 A で、今回の案件で対策すると決まりました。
- **継続作業での経緯と対処**: 対策済み。最終仕様の「名前付きパイプのリアクターの破棄」で、`reactor_drain` の操作の追加として設計しました (2026-11-30)。U3a と U3b で実装し、受け付けの OVERLAPPED と閉じた接続の領域を、完了通知を受け取った後に解放するようにしました。Windows の `ipcTransportPipeWindowsTest` の Drain の 3 テストで確かめました (2026-12-02)。

### 影響範囲とリスク

- **影響対象**: `ipc_transport_pipe_windows.c` の `pipe_win_reactor_destroy`、名前付きパイプのサーバーの停止。
- **放置した場合のリスク**: サーバーの停止の直後に、解放したヒープへの書き込みが起き、別の領域が壊れる可能性があります。

### 推奨される対応策

- **恒久対応案**: リアクターの破棄の前に、受け付けと閉じている途中の接続について、取り消した入出力の完了通知を IOCP から受け取ります (review-fix の BL-007 と同じ仕組みで扱います)。
- **参考情報**: review-fix の BL-007、[Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方)、[Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限)。

## BL-002 テストのコメントと検証手順書が過去の課題 ID を参照する

### 概要と問題点

- **現状の事象**: `ipcUnitTest.cc`、`ipcTransportPipeWindowsTest.cc`、`orchestrationE2ETest.cc` のテストのコメントと、`docs/verification-guide.md` が、`261127-process-orchestration-sample-backlog.md` の課題 ID (`BL-001` 〜 `BL-019` の一部) を、文書名なしで参照しています。
- **本来あるべき姿**: 正本 (テストと検証手順書) が、削除されうる検討の文書の ID に依存せず、単体で意味が通ること。

### 経緯と見送り理由

- **摘出契機**: 案件の開始時の調査 (2026-11-30)。
- **今回の見送り理由**: 見送りません。[Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) の回答 A で、今回の案件で対策すると決まりました。
- **継続作業での経緯と対処**: 対策済み。最終仕様の「過去の課題 ID の参照の整理」で変更する箇所を確定し (2026-11-30)、U11 で、テストと `docs/verification-guide.md` から課題 ID を外しました。`results/` と `docs/prompts/` を除く `grep` の結果が 0 件であることを確かめました (2026-12-02)。

### 影響範囲とリスク

- **影響対象**: 上記のテストのソース 3 件と `docs/verification-guide.md`。テストの結果の Markdown は、テストの再実行で作り直されます。
- **放置した場合のリスク**: review-fix と 261130 の残課題一覧にも同じ番号があるため、参照先を取り違えます。残課題一覧が削除されると、参照先がなくなります。

### 推奨される対応策

- **恒久対応案**: 課題 ID の参照を消し、対応する機能仕様の ID がある場合は、その ID に置き換えます。
- **参考情報**: [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い)。

## BL-003 名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない

### 概要と問題点

- **現状の事象**: `ipc_transport_pipe_windows.c` の `pipe_win_reactor_wait` は、受け付けの完了を処理した後に `(void)start_async_accept(reactor, INVALID_HANDLE_VALUE, NULL);` で次の受け付けを開始します (774 行目)。新しいパイプのインスタンスの作成や IOCP への関連付けが失敗すると、戻り値を捨てるため、以後の接続を受け付けないまま、サーバーは動き続けます。
- **本来あるべき姿**: 受け付けの再開に失敗した場合は、次の `reactor_wait` で再び試みるか、失敗をサーバーへ通知すること。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の作成時の調査 (2026-11-30)。`pipe_win_reactor_wait` の受け付けの処理を確かめる中で見つけました。
- **今回の見送り理由**: 今回の範囲 ([Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲)) の外の新しい指摘で、承認された最終仕様 (2026-12-02) の作業の単位に含まれないため、今回は対策しません。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-process-orchestration-sample-backlog-phase3` (全体管理文書 `261205-process-orchestration-sample-backlog-phase3-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 同日、方針に合意しました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-001): 受け付けの停止を記録して次の `reactor_wait` で再試行する。`PostQueuedCompletionStatus` の失敗も同じ回復の経路で扱う。利用側へは知らせず、公開 API は変えない。最終仕様は未作成です (同じ案件の移設の未決の事項の回答待ち)。 2026-12-05 に、修正の段階の最終仕様 (`261205-process-orchestration-sample-backlog-phase3-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち) 失敗の注入のため、testfw に `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加します。 2026-12-07〜2026-12-08 に、testfw の mock 追加 (`ConnectNamedPipe`、`PostQueuedCompletionStatus`)、リアクターの `accept_stalled` による再試行と `PostQueuedCompletionStatus` 戻り値検査を実装し、Windows の `ipcTransportPipeTest` 14 件の合格を確認しました。さらに同案件の移設の段階で `app/cplat/prod/libsrc/cplat_ipc/` へ移設済みです (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: 名前付きパイプのサーバー (`ipc_transport_pipe_windows.c` の `pipe_win_reactor_wait`、`start_async_accept`)。
- **放置した場合のリスク**: 資源が一時的に不足した後、サーバーが新しい接続を受け付けなくなり、クライアントは `ERROR_PIPE_BUSY` の後に期限切れになります。サーバー側には失敗が記録されません。

### 推奨される対応策

- **恒久対応案**: リアクターに「受け付けが止まっている」状態を持たせ、`pipe_win_reactor_wait` の先頭で、受け付けが止まっていれば再開を試みます。再開の失敗は、`reactor_wait` の戻り値で I/O スレッドへ伝えます。
- **参考情報**: [CreateNamedPipeW](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createnamedpipew)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 受け付けの再開の失敗を捨て、再試行しない問題は有効です。再開の呼び出しは、報告時点では `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c:797` にあります。
    - `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_server.c:634` の I/O スレッドも、戻り値が成功の場合だけイベントを処理し、エラーを記録しません。戻り値で失敗を返すだけでは不十分で、作成済みの ACCEPT イベントを失わない設計が必要です。
    - `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c:1060` では、`PostQueuedCompletionStatus` の失敗を検査せず、`accept_pending = 1` が残ります。完了待ちが進まなくなる可能性は、実際の再現が未確認の推測です。
    - クライアントの失敗は、常に BUSY の後の期限切れになるとは限りません。同ファイルの 317〜337 行では、BUSY 以外のエラーを直ちに変換して返します。
- **対策の選択肢**:
    - 案 A: 受け付け停止を記録し、間隔を置いて再試行します。パイプの状態管理、待機、診断、局所テストを変更する中規模の案です。Windows の動作と、変更する共通サーバー処理の Linux での回帰を確認します。空回りによる CPU 消費、既存接続の処理の遅延、停止処理との不整合がリスクです。
    - 案 B: 回復不能としてサーバーの異常を通知します。サーバー状態、通知方法、利用側まで含む中〜大規模の案で、共通 API を変える場合は両 OS に影響します。一時的な資源不足でもサービスが停止します。
    - 案 C: リアクターを作り直します。接続、IOCP、停止処理まで変更する大規模の案です。主に Windows に影響し、共通管理処理にも波及します。処理中の要求の切断と、完了通知に伴う領域の寿命の管理がリスクです。
- **推奨案**: 案 A を推奨します。一時的な失敗から回復でき、既存接続も維持できます。受け付け待ち、再試行待ち、停止中を区別し、再試行期限、診断、完了通知投入の失敗を一体で扱います。`app/process-orchestration-sample/prod/include_internal/process_orchestration/ipc_transport.h:89` の drain の契約を維持します。
- **着手前に確認する事項**:
    - 回復方針をどうするか。A: 既存接続を維持して再試行する (推奨)、B: 異常を通知して停止する。
    - 完了通知投入の失敗を今回の範囲に含めるか。A: 含める (推奨)、B: 別課題として管理する。
    - 失敗をどう通知するか。A: 既存の診断経路へ出力する (推奨)、B: 利用側が取得できる状態または通知 API を追加する。
- **検証の環境と方法**:
    - Windows/MSVC で、パイプ作成、IOCP 関連付け、接続開始、完了通知投入の失敗を注入し、再試行で復帰することを確かめます。実 IOCP でも、連続失敗後の復帰、既存接続の通信継続、停止、ハンドル解放を確認します。
    - Linux/GCC (WSL2、GNOME なし) では、共通サーバー処理を変更する範囲の局所回帰を確認します。CI では両 OS の対象テストと警告を確認し、CPU 消費と再試行間隔も受入条件に含めます。
    - Windows は 10.0.26300 (26H2) のみで、管理者権限がなく、ドメイン未参加、別の一般ユーザーもいません。他の版や異ユーザーでの検証はできませんが、本項目のパイプの再試行の局所検証はこの環境を対象にします。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- 受け付けの再開は `ipc_transport_pipe_windows.c` の 797 行、`start_async_accept` の定義は 1028 行、`PostQueuedCompletionStatus` の戻り値を捨てる箇所は 1062 行です。I/O スレッドの `reactor_wait` の呼び出しは `ipc_server.c` の 640 行で、詳細エラーの受け取り先は NULL、呼び出しの区切りは `k_idle_sweep_slice` の 100 ms (29 行) です。
- IPC 層 (`ipc_server.c`、`ipc_transport_pipe_windows.c`) には、トレースやログの出力がありません。サーバーのオプションにも、エラーを通知する手段がありません。このため、2026-12-03 の確認事項の「A: 既存の診断経路へ出力する」は、該当する経路がなく成り立ちません。継続案件の Q-003 で選択肢を組み直しました。

## BL-004 共通サービス空間の実装と異ユーザーの実機検証

### 概要と問題点

- **現状の事象**: `POS_IPC_SCOPE_SYSTEM` は `CPLAT_ERR_UNSUPPORTED` を返します (`ipc_endpoint.c` の `pos_ipc_endpoint_resolve`)。`pos_ipc_server_options` に受信バッファーの合計の上限はありません。アクセス権ポリシーの `GROUP` と `AUTHENTICATED_USERS` は予約のままです。
- **本来あるべき姿**: daemon や Windows サービスと一般ユーザーのクライアントの間で、アクセス権ポリシーに従って通信できること。Linux の `SYSTEM` スコープのアドレス方式が、名前の先取りに耐えること。

### 経緯と見送り理由

- **摘出契機**: 対策元の課題の転記 (review-fix の BL-008、BL-001、BL-002。261127 の BL-001)。
- **今回の見送り理由**: [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) の回答 A で、別の案件に分けると決まりました。公開 API の変更と、両 OS の異ユーザーの実機検証を伴うためです。[Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) の回答 A で、`cplat` への統合より先に行うと決まりました。
- **継続作業での経緯と対処**: 継続案件 `261205-process-orchestration-sample-backlog-phase3` では、Windows の別の一般ユーザーと管理者権限がなく実機検証できないため対象外としました (汎用 IPC の `cplat_ipc` への移設は先行して実施)。2026-12-08 に、未対処項目として `261205-process-orchestration-sample-backlog-phase3-backlog.md` の `BL-016` へ転記しました (状態: 移管済)。

### 影響範囲とリスク

- **影響対象**: `ipc.h` の公開 API (`pos_ipc_server_options`、`pos_ipc_access_policy`)、`ipc_endpoint.c`、各トランスポートの `listener_open`、`app/service-sample` との組み合わせ。
- **放置した場合のリスク**: 異ユーザー間の通信を必要とする利用者が、この IPC 層を使えません。

### 推奨される対応策

- **恒久対応案**: 新しい案件で、アドレス方式、受信バッファーの合計の上限、アクセス権ポリシーの実装を Q&A で決め、`docs/verification-guide.md` の「将来フェーズ向け: 共通サービス空間 (POS_IPC_SCOPE_SYSTEM) の検証観点」に沿って実機で検証します。今回の案件で作る名前付きパイプの DACL のテストを、回帰の確認に使います。
- **参考情報**: `../past/261128-process-orchestration-sample-review-fix-backlog.md` の BL-001、BL-002、BL-008。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: SYSTEM スコープの未対応、受信バッファーの合計の上限なし、GROUP と AUTHENTICATED_USERS の予約という前提は有効です。根拠は `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_endpoint.c:108`、`app/process-orchestration-sample/prod/include/process_orchestration/ipc.h:95`、同ヘッダーの 161〜176 行です。
    - 3 トランスポートとも、両側が同じユーザーであることを要求します。SYSTEM スコープでは、アドレスとポリシーに加え、クライアントが正当なサーバーを指定して確認する API の設計も必要です。根拠は `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c:943`、`app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c:438`、`app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c:345` です。Windows の接続相手の確認と保護のテストは origin/main に push 済みです。
    - `app/service-sample` は IPC を使っていないため、サービスとして動く IPC サーバーを用意する必要があります。一般ユーザーが現在のプロセスとトークンの照会方式で LocalSystem のサーバーを確認するとアクセス拒否になる、という報告の見込みは推測であり、実機では未確認です (`app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_win_security.c:158`)。
- **対策の選択肢**:
    - 案 A: 両 OS、Windows の 2 トランスポート、ポリシー 3 種、受信の合計の上限、サービスとの組み合わせ、異ユーザーの実機検証を一括で行います。公開 API、実装、テスト、文書に及ぶ大規模の案で、両 OS に影響します。現在の Windows 環境では完了条件を満たせません。
    - 案 B: 両 OS の API、実装、現在の環境で可能な検証を先に行い、Windows の異ユーザーと LocalSystem の実機検証は手順書付きで残します。変更範囲は案 A と同じ大規模の案です。Windows の未検証の経路が入り、実機検証で作り直すリスクがあります。
    - 案 C: Linux の SYSTEM スコープを先行し、Windows は未対応のまま、受信の合計の上限だけ両 OS に加えます。公開 API、Linux トランスポート、サーバー、文書、テストの中規模の案です。OS 間の非対称と、Windows の実装時の API の再変更がリスクです。
- **推奨案**: 案 B を推奨します。第 1 段階でクライアント側のサーバー指定を含む API を両 OS 分確定し、BL-005 の前提を整えます。Windows の SYSTEM スコープを当初は名前付きパイプに限れば、DACL による許可判定と文書化された API を使えます。異ユーザーを検証できる Windows または VM を用意できる場合は、案 A が適します。
- **着手前に確認する事項**:
    - Windows の実機検証の不足をどう扱うか。A: 環境を用意して一括で行う、B: 検証可能な範囲を先行し、残りを手順書付きの残課題にする (推奨)、C: Linux だけ先行する、D: 全体を保留する。
    - Linux のアドレスをどうするか。A: `/run/<namespace>/<instance>/<target>.sock` を使い、ディレクトリの権限で先取りを防ぐ (推奨)、B: 抽象名前空間と `SO_PEERCRED` を使い、先取りによる起動妨害は許容する。
    - 正当なサーバーをどう指定するか。A: 既定は root または LocalSystem / Administrators とし、他のアカウントは明示する (推奨)、B: 常に期待するアカウントを指定する、C: 場所の権限だけを信頼する。
    - Windows の SYSTEM スコープのトランスポートをどうするか。A: 名前付きパイプだけとし、DEFAULT も同方式へ解決する (推奨)、B: AF_UNIX と名前付きパイプの両方を実装する。
    - 受信の合計の上限の既定値をどうするか。A: 0 は上限なし、B: 0 は有限の既定値を適用し、USER スコープにも同じ既定を使う (推奨)。具体値も設計時に決めます。
    - グループの指定の型をどうするか。A: `cplat_account_id` に置き換え、account の案件の段階 1 のコミットを待つ (推奨)、B: 名前の文字列のまま IPC 層で解決する。
    - 検証用のサービスをどう用意するか。A: `orchestrator-parent` に `--scope system` を加え、systemd と Windows サービスで動かす手順を記載する (推奨)、B: `app/service-sample` に IPC サーバーを組み込む。
- **検証の環境と方法**:
    - 両 OS の単体テストで受信の合計の上限を確認します。Linux (WSL2、GNOME なし) では、一時ディレクトリでソケットの作成、権限、残骸の扱いを検証できます。異ユーザー、グループ、systemd の検証には、ユーザー作成やユニット登録の環境を確保するか、コンテナーでの代替を検討します。CI のコンテナーでユーザーを作れるかは未確認です。
    - Windows 10.0.26300 (26H2) では DACL の読み戻しと同一ユーザーの名前付きパイプを検証できます。管理者権限がなく、ドメイン未参加、別の一般ユーザーもいないため、別ユーザーの許可と拒否、サービスの登録、LocalSystem と一般ユーザーの通信、グループ所属による許可と拒否は検証できません。
    - LocalSystem のサーバーの資格を一般ユーザーから取得できるかは、別途実機で確認します。現在の環境の mock による検証だけでは、この推測の当否を確定できません。

## BL-005 cplat への汎用 IPC の統合

### 概要と問題点

- **現状の事象**: 汎用 IPC 層 (`pos_ipc_*`) は、process-orchestration-sample の中にだけあります。`app/cplat` に IPC の機能はありません (`cplat/net` は TCP と UDP だけ)。
- **本来あるべき姿**: 汎用 IPC 層が `cplat` の公開 API になり、機能仕様、`mock_cplat`、`exportTest`、`api-cheatsheet.md` がそろうこと。

### 経緯と見送り理由

- **摘出契機**: 対策元の課題の転記 (review-fix の BL-009 の後半。261127 の BL-002 の後半)。
- **今回の見送り理由**: [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) の回答 A で、別の案件に分けると決まりました。[Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) の回答 A で、共通サービス空間の案件の後に行うと決まりました。
- **継続作業での経緯と対処**: 移設は未着手。2026-12-05 に、ユーザーから「libcplat から分離し、libcplat_service などの別 DLL にしたほうがよい」という提案があり、同日、継続案件 261205-process-orchestration-sample-backlog-phase3 の Q-014 から Q-017 の回答で、libcplat とは別の DLL `cplat_ipc` (IPC だけを収める) とし、その案件で移設まで行うと決まりました (BL-004 の後に統合するという過去の決定を変更) (`261205-process-orchestration-sample-backlog-phase3-discussion.md`)。 同日、移設の進め方にも合意しました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-006、LADR-007): 不具合の修正の後に、振る舞いを変えずに移す。全体としては cplat で、カテゴリ ipc だけが cplat のサブ DLL という概念で扱う。機能仕様は cplat の側で新しく採番する。IPC のテストは cplat の `test/src/libcplat_ipcTest/` へ移す。Windows の検証は、`cplat_ipc` のテスト、`exportTest`、この app のテストに限り、全体は CI に任せる。回答の検証で、移設の際の cplat の規範への適合 (確保関数、呼び出し規約、重なる処理)、mock の置き場所、実行時の配置、一括のヘッダーの扱いが未決と分かり、追加の確認の回答待ちです (全体管理文書の「回答の検証で見つかった未決の事項」)。最終仕様は未作成です。 2026-12-05 16:31 に、追加の確認の回答を得ました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-006 から LADR-009): 確保の関数は移設の前にこの app の中で `cplat_*` へ置き換える。呼び出し規約は `__stdcall`。cplat と重なる処理は公開 API で置き換えられる部分だけ置き換え、公開関数の不足は残課題にする (`261205-process-orchestration-sample-backlog-phase3-backlog.md` の BL-001 から BL-003)。mock は `mock_cplat_ipc` を新設する。実行時の配置は利用する app だけが選ぶ。`cplat.h` には含めない。最終仕様は修正の段階と移設の段階に分け、移設の段階の最終仕様は後で作成します (状態: 検討中)。 2026-12-08 に移設の段階の最終仕様が承認され、M1〜M10 および作業 6.12 を実施しました。`app/cplat/prod/libsrc/cplat_ipc/`、`cplat/ipc/ipc.h`、`cplat/clock/deadline.h`、`mock_cplat_ipc`、`libcplat_ipcTest` (8 ディレクトリ)、`integration/ipc/ipcIntegrationTest`、機能仕様・チート シート・実機検証手順を整備し、Linux と Windows の局所テスト、機能仕様検査、Doxygen 生成の合格を確認しました。公開関数不足や `mock_cplat_ipc` の実行時委譲確認などの残渣は `261205-process-orchestration-sample-backlog-phase3-backlog.md` で管理します (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: `app/cplat` の公開 API と機能仕様、`mock_cplat`、この app の移行。
- **放置した場合のリスク**: 他の app が同じ IPC を使えず、個別に実装することになります。

### 推奨される対応策

- **恒久対応案**: 共通サービス空間の案件で確定した API を、`cplat` へ移します。今回の案件で作るメモリ確保の失敗のテストは、確保の関数を `cplat_malloc` 系へ移す場合も、mock の差し替え先を変えて使えます。
- **参考情報**: `../past/261128-process-orchestration-sample-review-fix-backlog.md` の BL-009。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: IPC は sample の内部にあり、cplat に汎用 IPC がないという前提は有効です。`app/cplat/prod/include/cplat/net/socket.h:124` 以降の API は IPv4 を扱い、移行対象の公開 API は `app/process-orchestration-sample/prod/include/process_orchestration/ipc.h:204` 以降です。報告時点の移行対象は公開関数 9 個、公開の型 8 個、製品 9 ファイル約 6500 行、内部ヘッダー 3 個、テスト 8 ディレクトリ約 3800 行です。
    - BL-004 の API は未確定です。先に移すと公開 API、mock、exportTest、機能仕様を再変更します。確保関数、期限処理、アカウントの取得と比較には cplat の規範への適合や既存処理との整理が必要です (`app/cplat/docs/coding-guideline.md:569`、`app/cplat/prod/include_internal/cplat/base/wait_deadline.h`)。
    - cplat の account の案件と、`mock_cplat`、`exportTest`、`api-cheatsheet.md` などの変更箇所が重なるため、着手順序の調整が必要です。報告の「未コミット」という表現は採用せず、serviceApiTest の `ChangeServiceConfig2W` の testfw mock への置き換えも push 済み (cplat 09eb0cf0) として扱います。
- **対策の選択肢**:
    - 案 A: BL-004 の API 確定後に `cplat_ipc_*` として一括で移します。cplat の公開 API、実装、mock、exportTest、機能仕様、cheatsheet、テストと、sample の呼び出しを変更する大規模の案です。両 OS に影響し、移行量が多い一方、API の変更は 1 回で済みます。
    - 案 B: アカウント取得やトランスポートの下位部品を先に移し、IPC 層を後で移します。両 OS に及ぶ中規模と大規模の 2 段階です。下位の API を先に固定するため不要な部品が残る可能性があり、mock と exportTest の更新も 2 回になります。
    - 案 C: BL-004 を待たず現在の API を移し、共通サービス空間を cplat 内で実装します。両 OS に及ぶ大規模の案で、未確定 API の公開と破壊的変更を伴い、決定済みの順序 (Q-002 の回答 A、LADR-004) に反します。
- **推奨案**: 案 A を推奨します。BL-004 の公開 API、BL-008 の対応する Windows の版の扱いを確定し、cplat の account の案件との競合を解消してから着手します。
    - BL-005 は独立した cplat の案件にすべき、という報告の意見を支持します。変更の中心が別リポジトリの `app/cplat` であり、機能仕様、mock、exportTest、cheatsheet、Windows の全体テストという固有の完了条件を持つためです。
    - BL-004 の機能追加と、確定済みの仕様を振る舞いを変えずに移す作業を分ければ、既存テストが期待値を変えずに合格することを受入条件にできます。cplat の account や時計・時刻型の案件との順序も cplat 側で調整でき、sample の案件全体を待機させずに済みます。
- **着手前に確認する事項**:
    - Windows の異ユーザーの実機検証が残っても統合を始めるか。A: API の確定と Linux の検証完了で始める (推奨)、B: Windows の実機検証の完了まで待つ。
    - 移行先をどこにするか。A: `cplat/ipc/ipc.h` と `cplat_ipc_*` の新カテゴリにする (推奨)、B: `cplat/net/ipc.h` に置く。
    - 要件 ID と UUID をどうするか。A: cplat 側で新規に採番し、sample は cplat の仕様を参照する (推奨)、B: UUID を引き継ぐ。
    - sample のテストをどう分けるか。A: IPC のテストを cplat へ移し、sample に `orchestrationE2ETest` と `orchestratorClientTest` を残す (推奨)、B: この分け方を再検討する。
    - cplat の Windows 全体テスト (約 2 時間) を実施するか。A: 独立案件の検証計画に少なくとも 1 回含め、実行前に了承を得る (推奨)、B: 実施時期を再検討する。
- **検証の環境と方法**:
    - Linux/GCC (WSL2、GNOME なし) と Windows/MSVC (26H2) で cplat と sample のビルド、移設した IPC テスト、sample の回帰、exportTest、内容のある `.warn` を確認します。機能仕様と Markdown の検査も行います。mock の変更後は cplat をビルドしてから sample を検証します。
    - CI でも両 OS の移行後のテストを確認します。既存テストの期待値を変えずに合格することを受入条件とします。cplat の Windows 全体テストは約 2 時間を要し、実行前の確認が必要です。
    - Windows は管理者権限がなく、ドメイン未参加、別の一般ユーザーもおらず、10.0.26300 (26H2) 以外の実機がありません。BL-004 の異ユーザーと LocalSystem の未検証経路は、統合後も未検証として引き継ぎます。

## BL-006 製品のソースに空行の規則の指摘が 11 件ある

### 概要と問題点

- **現状の事象**: `python3 app/general/bin/check_c_blank_lines.py app/process-orchestration-sample/prod` が、11 件の指摘を出します。内訳は、`ipc/ipc_deadline.c` 2 件、`ipc/ipc_server.c` 3 件、`ipc/ipc_transport_pipe_windows.c` 1 件、`ipc/ipc_transport_unix_linux.c` 1 件、`ipc/ipc_transport_unix_windows.c` 1 件、`src/cmd/orchestrator-parent/main.c` 3 件です。種類は、`after-block` 6 件、`final-return` 3 件、`before-block` 2 件です。
- **本来あるべき姿**: [コーディング規範](../../../../general/docs/coding-guideline.md) の空行の規則に従い、検査の指摘が 0 件であること。

### 経緯と見送り理由

- **摘出契機**: Windows 側の変更を取り込んだ後の、最終仕様の前提の再確認 (2026-12-01)。11 件は、時刻の型の移行のコミット (`109c99a4`) で入った行です。
- **今回の見送り理由**: 見送りません。[Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) の回答 A で、今回の案件で直すと決まりました (2026-12-01)。
- **継続作業での経緯と対処**: 対策済み。最終仕様の「作業の単位」の先頭に、11 件を `--fix` で直す単位 U0 を加え (2026-12-01)、空行 11 行を挿入しました。以後の単位を含め、検査の指摘は 0 件です (2026-12-02)。

### 影響範囲とリスク

- **影響対象**: 上記の 6 つのファイル。振る舞いへの影響はありません。
- **放置した場合のリスク**: 検査の結果が 0 件にならないため、新しい指摘と既存の指摘を件数で見分ける必要があります。

### 推奨される対応策

- **恒久対応案**: `python3 app/general/bin/check_c_blank_lines.py --fix app/process-orchestration-sample/prod` で空行を挿入し、`clang-format` とビルドで確かめます。
- **参考情報**: [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い)。

## BL-007 テスト全体の LIBS が cplat のインポート ライブラリを加えるため、Windows で mock_cplat を使うテストが個別に除く必要がある

### 概要と問題点

- **現状の事象**: `test/makepart.mk` が、すべてのテストの `LIBS` に `process_orchestration cplat` を加えます。Windows では、`mock_cplat` の実装は弱リンクのため、`cplat` のインポート ライブラリを同時にリンクすると、`cplat` の関数がすべて DLL の実体へ解決され、mock を経由しません (Windows 側で `dumpbin /imports` により確認)。`process_orchestration` の静的ライブラリは `CPLAT_STATIC` なしでコンパイルされ、`cplat` を `__imp_` で参照するため、`cplat` だけを外すこともできません。このため、`ipcTransportPipeWindowsTest/makepart.mk` は、Windows で `LIBS` から `process_orchestration` と `cplat` を外し、必要な IPC 層のソース (`ipc_deadline.c`、`ipc_win_security.c`) を `ADD_SRCS` で取り込んでいます。
- **本来あるべき姿**: mock_cplat を使うテストが、個別の `filter-out` なしで構成できること。ほかの app (`porter`、`struct-meta`、`service-sample`) は、テスト全体の `makepart.mk` で `cplat` のインポート ライブラリを加えず、製品のライブラリの代わりに app の mock (`mock_porter`) や `ADD_SRCS` を使う構成で、同じ問題を避けています。testfw と makefw の `LIBS` の順序の誤りではなく、この app のテスト全体の構成の違いが原因です。

### 経緯と見送り理由

- **摘出契機**: U4 (名前付きパイプの保護のテスト) の Windows の実装 (2026-12-02)。
- **今回の見送り理由**: テスト全体の構成の変更は、すべてのテストのディレクトリのリンクに影響し、U4 の範囲を超えるためです。個別の除外は、ほかの app の構成と同じ考え方 (mock_cplat を使うテストは `cplat` のインポート ライブラリをリンクしない) に沿っています。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-process-orchestration-sample-backlog-phase3` (全体管理文書 `261205-process-orchestration-sample-backlog-phase3-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 同日、方針に合意しました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-002): `test/makepart.mk` から実ライブラリの指定を外し、実ライブラリが要るテストごとに指定する。変更はこの app のテストの設定の中に限る。最終仕様は未作成です (同じ案件の移設の未決の事項の回答待ち)。 2026-12-05 に、修正の段階の最終仕様 (`261205-process-orchestration-sample-backlog-phase3-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち)。 2026-12-07〜2026-12-08 に、`test/makepart.mk` から実ライブラリの指定を外し、各テストの `makepart.mk` へ移しました (`filter-out` を削除)。Linux と Windows のテスト合格および `dumpbin /imports` で `libcplat.dll` の不要なインポートがないことを確認済みです。IPC のテストは同案件の移設の段階で `app/cplat/test/src/libcplat_ipcTest/` へ移設しました (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: Windows で `mock_cplat` をリンクするこの app のテスト (現在は `ipcTransportPipeWindowsTest` だけ)。
- **放置した場合のリスク**: mock_cplat を使うテストを増やすたびに、同じ除外と `ADD_SRCS` の列挙が要ります。除外を忘れると、mock の期待が満たされずテストが失敗します (誤って合格することはありません)。

### 推奨される対応策

- **恒久対応案**: `test/makepart.mk` の `LIBS += process_orchestration cplat` を、製品のライブラリを使うテストのディレクトリ (またはその親) の `makepart.mk` へ移すか、`mock_process_orchestration` を設ける構成を検討します。
- **参考情報**: `app/porter/test/makepart.mk`、`app/struct-meta/test/src/structMetaIndexFailureTest/makepart.mk`。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 共通 LIBS による実ライブラリと mock の競合という構成上の問題は有効です。根拠は `app/process-orchestration-sample/test/makepart.mk:2` と `app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/makepart.mk:5` です。パイプの保護テストを含む回避構成は push 済みとして扱います。
    - makefw の LIBS の順序の誤りを示す根拠はありません (`framework/makefw/makefiles/makesrc_c_cpp.mk:203`、同ファイルの 402〜428 行)。共通 LIBS を移しても、製品ライブラリの DLL import 参照は変わらず、mock 利用側の `/DCPLAT_STATIC` と依存ソースは引き続き必要です。
    - `dumpbin /imports` は過去の記録であり、報告の調査では再確認していません。「除外を忘れても誤って合格しない」は一般化できません。現在の保護テストは mock の呼び出し回数の期待で検出できますが、将来のテストにも同じ保証があるとは限りません (`app/process-orchestration-sample/test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/ipcTransportPipeWindowsProtectionTest.cc:198`)。
- **対策の選択肢**:
    - 案 A: 実ライブラリの指定を必要なテストへ移します。この app の共通設定と各テスト設定を変える小〜中規模の案で、両 OS のリンクに影響します。依存ライブラリの指定漏れがリスクです。
    - 案 B: app 内で実ライブラリを使うか宣言する設定を新設します。共通設定と末端設定を変える中規模の案で、両 OS に影響します。設定の評価順や暗黙の既定値への依存が残ります。
    - 案 C: `mock_process_orchestration` を整備します。mock、ヘッダー、テスト構成を変える大規模の案で、両 OS のシンボル解決を確認します。維持する API が増え、本項目だけの対策としては過大です。
- **推奨案**: 案 A を推奨します。実ライブラリを必要なテストが明示すれば、新しい mock 利用テストで個別の除外が不要になります。現在のパイプ テストの `ADD_SRCS` と `/DCPLAT_STATIC` は、別の役割を持つため維持します。
- **着手前に確認する事項**:
    - テストの構成をどうするか。A: 必要なテストごとに実ライブラリを指定する (推奨)、B: app 共通の選択設定を新設する、C: app の mock を整備する。
    - 変更範囲をどこまでにするか。A: この app のテスト設定内に限る (推奨)、B: makefw の共通機能まで拡張する。
- **検証の環境と方法**:
    - Linux/GCC (WSL2、GNOME なし) と Windows/MSVC で、変更した全テストをリンクして実行します。Windows では `dumpbin /imports`、必要なシンボル情報、mock の呼び出し期待を照合します。mock の既定委譲のため、実行時には cplat DLL も配置します。
    - CI でこの app の両 OS のテストを確認します。推奨案では makefw を変更せず、framework 全体テストを最初の検証には含めません。
    - Windows は管理者権限がなく、ドメイン未参加、別の一般ユーザーもおらず、10.0.26300 (26H2) のみです。他の版と異ユーザーの実機検証はできませんが、リンクと mock の経由の確認は現在の環境を対象にします。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- `test/makepart.mk` の 2 行目が `LIBS += process_orchestration cplat` です。テストのディレクトリは 9 個 (`libprocess_orchestrationTest` の 8 個と `integration/orchestrationE2ETest`) で、`makepart.mk` を持つのは 7 個です (`ipcUnitTest` と `orchestrationE2ETest` にはありません)。`mock_cplat` を使うのは `ipcTransportPipeWindowsTest` だけです。

## BL-008 Windows の AF_UNIX の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される

### 概要と問題点

- **現状の事象**: `ipc_transport_unix_windows.c` の `verify_peer_user` は、`SIO_AF_UNIX_GETPEERPID` (Microsoft の公式文書に記載のない値) の `WSAIoctl` が失敗すると、安全側に倒して `CPLAT_ERR_PERMISSION_DENIED` を返し、接続を拒否します。この IOCTL を持たない Windows の版では、既定のトランスポート (`AF_UNIX`) の接続が、クライアントとサーバーの両側ですべて拒否されます。その場合、利用者は名前付きパイプを明示的に指定する必要があります。
- **本来あるべき姿**: 対応する Windows の版の範囲が分かっていること。範囲の外の版での動作 (拒否の理由が分かる案内、または名前付きパイプへの誘導) が、文書またはエラーの詳細で利用者に分かること。

### 経緯と見送り理由

- **摘出契機**: U8 の実装の後の統括の確認 (2026-12-02)。確認済みの版は、Windows 10.0.26300 (26H2) だけです。
- **今回の見送り理由**: ほかの版の実機がなく、この案件の範囲 (U7 の調査は 1 つの環境) を超えるためです。既定は [Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) の回答 A で `AF_UNIX` のままと決まりました。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-process-orchestration-sample-backlog-phase3` (全体管理文書 `261205-process-orchestration-sample-backlog-phase3-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 同日、方針に合意しました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-003): 接続の拒否を維持する。`WSAIoctl` のすべての失敗で `CPLAT_ERR_UNSUPPORTED` を返す。機能仕様は 1903 以降を対象とし、実機の確認、公開の報告、未確認の版を分けて記載する。古い版での実機の確認は行わない。最終仕様は未作成です (同じ案件の移設の未決の事項の回答待ち)。 2026-12-05 に、修正の段階の最終仕様 (`261205-process-orchestration-sample-backlog-phase3-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち)。 2026-12-07〜2026-12-08 に、`WSAIoctl` の失敗を `CPLAT_ERR_UNSUPPORTED` へ変更し、Doxygen コメント、機能仕様 (`app/cplat/docs/functional-spec/ipc.md`)、実機検証手順 (`app/cplat/docs/ipc-manual-verification.md`) を整備して Windows の `ipcTransportUnixWindowsTest` で確認しました (状態: 対策済み)。古い Windows の版 (1803、1809 等) での実機未確認事項は `261205-process-orchestration-sample-backlog-phase3-backlog.md` の `BL-018` へ転記しました。

### 影響範囲とリスク

- **影響対象**: Windows で `POS_IPC_BACKEND_DEFAULT` または `POS_IPC_BACKEND_AF_UNIX` を使う、すべてのクライアントとサーバー。
- **放置した場合のリスク**: IOCTL を持たない版で、IPC の接続がすべて `CPLAT_ERR_PERMISSION_DENIED` で失敗し、原因が分かりにくくなります。保護が弱まる方向の誤りではありません。

### 推奨される対応策

- **恒久対応案**: 対応する Windows の版の範囲を、実機または公開情報で確かめます。範囲の外の版の扱いとして、`docs/verification-guide.md` への案内の記載、`cplat_error` の詳細へ IOCTL の失敗であることを残すこと、または起動時の判定で名前付きパイプを既定にすることを検討します。
- **参考情報**: [WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676)、`docs/verification-guide.md` の「Windows の AF_UNIX の接続相手の確認」。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: IOCTL の失敗で接続を拒否し、Windows の DEFAULT を無条件に AF_UNIX へ解決するという前提は有効です。`verify_peer_user` と関連テストは origin/main に push 済みです。根拠は `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c:1114` と `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_endpoint.c:119` です。
    - クライアント側は WSA のエラー番号をすでに `cplat_error` に残します (同トランスポートの 438 行)。不足するのは、結果コードで「確認手段がない」と「別ユーザー」を区別すること、サーバー側の記録 (946 行では詳細の通知先が NULL)、利用者への案内です。
    - `app/process-orchestration-sample/docs/functional-spec/ipc.md:82` と `app/process-orchestration-sample/prod/include/process_orchestration/ipc.h:24` の Windows の相手確認の記載、および `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_endpoint.c:372` の根拠 URL の 404 は、修正済み (13825114) です。未解決の課題には含めません。
    - 実機で確認済みの版は 10.0.26300 (26H2) だけです。公開の第三者報告は 1903、1909、2004 で PID を取得できたことを示します ([WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676))。1803 と 1809 の可否、および IOCTL を使えない版の実在は未確認です。公開報告を、1903 以降の全版を実機で保証した結果とは扱いません。
- **対策の選択肢**:
    - 案 A: 対応する版の根拠、診断、名前付きパイプの明示指定の案内を整えます。Windows の結果コード、テスト、文書を変える小規模の案で、Linux は文書への影響だけです。非対応の実機のエラー番号が不明なため、判別条件が外れるリスクがありますが、接続の拒否は維持します。
    - 案 B: 案 A に加え、機能の検査で DEFAULT を名前付きパイプへ自動的に切り替えます。解決処理と検査処理も変える中規模の案で、主に Windows に影響します。一時的な検査失敗で両側の判定が一致しない可能性があり、切り替え先の実機検証もできません。
    - 案 C: Windows の既定を名前付きパイプへ変更し、AF_UNIX を明示指定に限ります。解決処理、文書、既定に依存するテストを変える小〜中規模の案です。Linux の動作は変わりませんが、LADR-012 の決定を変更し、持続接続 1 接続で AF_UNIX が上回った性能への影響があります。
- **推奨案**: 案 A を推奨します。使えない版の実在が未確認の段階で、実機で検証できない自動切り替えを追加するリスクを避け、対応範囲と拒否理由、回避策を明確にします。非対応を示すエラー番号の候補による判別は推測であり、実機での裏付けが必要です。
- **着手前に確認する事項**:
    - 確認手段が使えない場合をどう扱うか。A: 拒否を維持して診断と手動の回避策を示す (推奨)、B: DEFAULT を自動切り替えする、C: Windows の既定を名前付きパイプへ変える。
    - 対応する版をどう記載するか。A: 1903 以降を対象とし、実機確認は 26H2、公開報告は 1903〜2004、1803 と 1809 は未確認と明記する (報告の推奨)、B: 実機確認済みの 26H2 に限る、C: 1803 以降のまま案内だけ加える。
    - IOCTL 失敗の結果コードをどうするか。A: 非対応を示す候補の `WSAEOPNOTSUPP`、`WSAEINVAL`、`WSAENOPROTOOPT` の場合だけ `CPLAT_ERR_UNSUPPORTED` にする (推奨。実際のエラー番号は未確認)、B: 全失敗を同コードにする、C: 結果コードは変えない。
    - 1809 の実機または VM を用意するか。A: 用意できれば調査プログラムを動かす (推奨)、B: 用意できない場合は未確認と明記して進める。
- **検証の環境と方法**:
    - Windows 10.0.26300 (26H2) で AF_UNIX の既存テストと E2E を実行し、IOCTL 成功時の動作を確認します。`ipcTransportUnixWindowsTest` では mock で失敗を注入し、結果コードと詳細を確認します。
    - Linux/GCC (WSL2、GNOME なし) で局所回帰を確認し、文書は機能仕様と Markdown の検査を行います。自動切り替えを選ぶ場合も、現在の環境では切り替えの論理を mock で確かめる範囲に限られます。
    - Windows は管理者権限がなく、ドメイン未参加、別の一般ユーザーもいません。1803、1809、1903〜25H2 の実機がないため、IOCTL の実際の対応境界、非対応時のエラー番号、自動切り替えの実動作は確定できません。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- 2026-12-03 の調査の行番号は現在も一致します。機能仕様の「1803 以降」は `docs/functional-spec/ipc.md` の 105 行、既定の優先の記載は 111 行です。

## BL-009 新設した単体テストのディレクトリで、対象のソースの条件網羅 (C2) を満たしていない

### 概要と問題点

- **現状の事象**: U2、U3a、U5、U6 で新設または分割した単体テストのディレクトリ (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`) は、確保の失敗の経路と、この案件で変更した分岐だけを対象にしています。対象のソース全体の条件網羅 (C2) は満たしていません。
- **本来あるべき姿**: [テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の規範に沿い、対象のソースごとのテストのディレクトリで、未到達の条件がないこと。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の作成 (2026-11-30)。最終仕様の「対象外」に、残る未到達の条件をこの一覧に記録すると定めました。
- **今回の見送り理由**: この案件の目的は、確保の失敗の検証とリアクターの破棄の修正であり、ソース全体の網羅は範囲の外とする最終仕様が承認されたためです (2026-12-02)。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-process-orchestration-sample-backlog-phase3` (全体管理文書 `261205-process-orchestration-sample-backlog-phase3-overview.md`) で検討を開始しました (状態: 検討中。範囲に含めるかを確認中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 同日、方針に合意しました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-005): Linux で計測できる 4 つ (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`) を継続案件で充足し、Windows 専用の 3 つは継続案件の残課題に残す。到達できない条件は、製品のソースを変えず、理由を記録する。最終仕様は未作成です (同じ案件の移設の未決の事項の回答待ち)。 2026-12-05 に、修正の段階の最終仕様 (`261205-process-orchestration-sample-backlog-phase3-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち)。 2026-12-07〜2026-12-08 に、Linux で計測できる 4 ディレクトリ (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`) の条件網羅を充足し (到達不能条件はテスト末尾に理由コメントを記録。さらに作業 6.12 で `ipcEndpointTest` も新設)、Linux の gcov で確認しました。未対処の Windows 専用 3 ディレクトリ (`ipcTransportUnixWindowsTest`、`ipcTransportPipeTest`、`ipcWinSecurityTest`) は `261205-process-orchestration-sample-backlog-phase3-backlog.md` の `BL-017` へ転記しました (状態: 一部対策済み、未対処分は移管済)。

### 影響範囲とリスク

- **影響対象**: 上記の 7 つのテストのディレクトリと、その対象の IPC 層のソース。
- **放置した場合のリスク**: 統合テスト (`ipcUnitTest`、`orchestrationE2ETest`) だけが通る経路の誤りを、単体テストで検出できません。

### 推奨される対応策

- **恒久対応案**: カバレッジの結果 (`results/` の cobertura) で未到達の条件を洗い出し、ソースごとに単体テストを加えます。
- **参考情報**: 最終仕様 (`261130-process-orchestration-sample-remaining-backlog-design.md`) の「対象外」。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 7 ディレクトリの条件網羅不足という前提は有効です。ただし `orchestrator_client.c` はサンプルのオーケストレーター層であり、7 本すべてが IPC 層ではありません。Windows の Unix/Security のテストとパイプ保護テストは origin/main に push 済みです。
    - 2026-12-02 の既存 Linux 計測結果の未到達分岐は、Server が 105/251、Client が 84/90、OrchestratorClient が 77/95、UnixLinux が 128/212 です。根拠は `app/process-orchestration-sample/test/src/libprocess_orchestrationTest/` 配下の各テストの `results/all_tests/coverage.xml:3` です。報告での再実行結果ではなく、ソースの MD5 の一致も、テストや依存ライブラリ、ビルド条件の一致を保証しません。
    - 正本は Linux の gcov/gcovr を C2 計測の正本とし、Windows の OpenCppCoverage は行網羅だけで C2 を判定できないとしています (`framework/testfw/docs/how-to-test.md:36`)。Windows 専用の 3 本は Linux では除外され、手元のサマリーも 0 件のため、報告の不足箇所はテスト定義との照合結果であり、実測の未到達条件ではありません。
    - 到達不能な条件は理由の記録が必要です (`framework/testfw/docs/how-to-test.md:52`)。例えば、この環境で同値の EAGAIN と EWOULDBLOCK を OR で比較する条件は、後半だけを真にできません。サーバーの時間設定の検証は現在の `resolve_timeout_setting` も対象にします (`app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_server.c:1215`)。
- **対策の選択肢**:
    - 案 A: 7 本をソース単位で段階的に充足します。テスト、inject、必要な mock を変更する大規模の案です。Linux は実測、Windows は条件対応表と実行証跡で確認します。全体完了まで時間を要し、Windows の完了基準の合意が必要です。
    - 案 B: BL-003、再接続、入力検査、失敗時の解放など、高リスクの条件から補います。両 OS の局所テストを追加する中規模の案で、C2 全体の不足は残ります。
    - 案 C: Windows の条件計測基盤を新設します。CI、計測ツール、集計を変更する特大規模の案です。既存の MSVC 検証と整合させる必要があり、本項目より広い案件になります。
- **推奨案**: 案 A を基本とし、案 B の優先順位で進めることを推奨します。1 ソースにつき 1 テスト ディレクトリを維持し、条件ごとの入力、依存処理の結果、期待動作を対応させます。Linux は実測、Windows は条件別の実行証跡と行網羅を併用し、到達不能な条件は個別に理由を記録します。
- **着手前に確認する事項**:
    - 対象をどこまでにするか。A: 7 本を段階的に完了する (推奨)、B: 高リスクの条件だけ今回対策し、残りは継続管理する。
    - Windows の完了をどう判定するか。A: 条件対応表、実行証跡、MSVC の行網羅を併用する (推奨)、B: 条件計測基盤を先に新設する。
    - 到達不能な条件をどう扱うか。A: 理由を個別に確認して記録する (推奨)、B: 製品ソースの条件整理も対策範囲に含める。
- **検証の環境と方法**:
    - Linux/GCC と gcov/gcovr で 4 本の条件の真偽と未到達分岐を確認します。Windows/MSVC と OpenCppCoverage で 3 本の行網羅を確認し、条件対応表に対応する実行証跡を残します。CI では両 OS の結果を分け、対象ソース、テスト、依存コミットを識別できる形で保存します。
    - Windows の実 IOCP、取消完了、パイプ、AF_UNIX、SID、残骸ソケットを確認し、OS API の失敗は mock で注入します。既存結果は初期一覧に利用し、着手後の変更の検証結果とは扱いません。
    - 現在の Linux は WSL2 で GNOME がなく、Windows は管理者権限なし、ドメイン未参加、別の一般ユーザーなし、10.0.26300 (26H2) のみです。他の Windows の版、異ユーザー、LocalSystem の実動作は検証できず、mock での失敗注入と実機の確認を区別します。Windows 専用ソースの C2 は、Linux の計測でも Windows の行網羅だけでも証明できません。

## BL-010 版の不一致の応答の後に、未読のデータを残して閉じると、Windows で応答が失われる場合がある

### 概要と問題点

- **現状の事象**: `ipc_server.c` の `receive_frame_step` は、版だけが異なる要求に版の不一致の応答を送り、要求の残り (ヘッダーの残りとペイロード) を読まずに接続を閉じます。Windows では、未読のデータを残して閉じると接続のリセットとなり、先に送った応答をクライアントが受け取れない場合があります。
- **本来あるべき姿**: 版の不一致の応答が、OS によらずクライアントに届くこと。

### 経緯と見送り理由

- **摘出契機**: CI 46913374712 (ルート `7471f5b2`、Windows) の `ipcServerTest.FinishHeaderPayloadAllocationFailure` の失敗の調査 (2026-12-03)。同じ原因の確保の失敗の経路は、ペイロードを読み捨ててから応答する形に直しました。
- **今回の見送り理由**: 版が異なる要求は、ヘッダーの長さとペイロード長の位置を信頼できないため、読み捨てる量を決められません。版の不一致のテスト (`VersionMismatchIsReportedThenClosed`) は Linux だけで、Windows での失敗は観測していません。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-process-orchestration-sample-backlog-phase3` (全体管理文書 `261205-process-orchestration-sample-backlog-phase3-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 同日、方針に合意しました (`261205-process-orchestration-sample-backlog-phase3-lightadr.md` の LADR-004): 応答の後に送信側を閉じ、既存の `io_timeout` を期限として読み捨ててから閉じる。送信側を閉じる操作を 3 つのトランスポートに実装する。最終仕様は未作成です (同じ案件の移設の未決の事項の回答待ち)。 2026-12-05 に、修正の段階の最終仕様 (`261205-process-orchestration-sample-backlog-phase3-design.md`) を作成しました (状態: 対応中。第 2 ゲートの承認待ち)。 2026-12-07〜2026-12-08 に、トランスポート操作 `conn_shutdown_send` を 3 トランスポートに実装し、`ipc_server.c` で版の不一致応答の後に送信側を閉じて `io_timeout` 期限付きで読み捨てる形へ変更しました。Linux の `ipcServerTest` と Windows の `ipcIntegrationWindowsRawTest.cc` (AF_UNIX と名前付きパイプの 2 件) で合格を確認し、`app/cplat/prod/libsrc/cplat_ipc/` へ移設済みです (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: Windows のサーバーへ、異なる版のクライアントが接続した場合。
- **放置した場合のリスク**: クライアントが版の不一致ではなく切断 (`CPLAT_ERR_EOF`) を受け取り、原因が分かりにくくなります。

### 推奨される対応策

- **恒久対応案**: 応答の後に送信側を閉じ (`shutdown`)、期限付きで受信を読み捨ててから閉じる形を検討します。Windows の `AF_UNIX` と名前付きパイプで、応答が届くことを実機で確かめます。
- **参考情報**: [RFC 2525 の 2.17](https://www.rfc-editor.org/rfc/rfc2525#section-2.17)、[Graceful Shutdown, Linger Options, and Socket Closure](https://learn.microsoft.com/en-us/windows/win32/winsock/graceful-shutdown-linger-options-and-socket-closure-2)。

### 着手前の調査 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- **前提の確認結果**: 前提は成り立ちます。`ipc_server.c` の `receive_frame_step` は、先頭の 8 バイト (`POS_IPC_FRAME_PREFIX_SIZE`) を読んだ時点で版を判定し、版の不一致の応答を送って、要求の残りを読まずに戻ります (829〜843 行)。同じ原因の確保の失敗の経路は、ペイロードを読み捨ててから応答する形に修正済みです (859〜891 行、915〜925 行)。版の不一致のテスト `IpcLinuxRawTest.VersionMismatchIsReportedThenClosed` は Linux だけです (`ipcUnitTest.cc` の 960 行)。トランスポートの操作の表 (`ipc_transport.h` の 106〜113 行) には、送信側だけを閉じる操作がありません。Windows の Unix ドメイン ソケットの `unix_win_conn_close` は `closesocket` だけです (`ipc_transport_unix_windows.c` の 611〜620 行)。名前付きパイプで同じ事象が起きるかと、Windows での実際の発生は未確認です。
- **対策の選択肢**: 案 A は、応答の後に送信側を閉じ、期限付きで受信を読み捨ててから閉じる (操作の表に操作を追加し、3 つのトランスポートに実装)。案 B は、先に Windows のテストで再現を確かめ、再現したトランスポートだけ対策する。案 C は、コードは変えず、制約として機能仕様に記載する。
- **推奨案**: 案 A。同じ原因の別の経路が Windows の CI (run 46913374712) で実際に失敗しており、再現しないことは、起きないことの証明になりません。読み捨ての期限は、既存の `io_timeout` (既定 5 秒、`ipc.h` の 175 行) を使う案を推奨します。
- **着手前に確認する事項**: 対策の方式 (継続案件の Q-010)、読み捨ての期限 (同 Q-011)。
- **検証の環境と方法**: Linux (WSL) で共通のサーバー処理と Linux のトランスポートを局所テストします。Windows の 2 つのトランスポートは、版の不一致のテストを追加し、Windows 側のセッションまたは CI で確認します。管理者権限と別のユーザーは不要です。

## 着手の順序の提案 (2026-12-03 の調査)

- テストを追加する前に BL-007 でリンク構成を整理し、BL-003 と BL-009 で mock を使う際の個別の除外を減らします。調査対象の Windows の実装とテスト、および cplat 09eb0cf0 は push 済みとして扱い、未コミット差分の解消を着手条件にはしません。
- BL-003 の製品修正と失敗・回復テストを一緒に行い、追加テストを BL-009 のパイプ部分にも算入します。その後、BL-009 の残りをクライアント、オーケストレーターのクライアント、Linux トランスポート、サーバー、Windows 各ソースの単位で進めます。
- 共通サービス空間と cplat 統合の順序は、BL-008 → BL-004 → BL-005 を推奨します。BL-008 の対応する Windows の版とトランスポートの扱いが、BL-004 の Windows の SYSTEM スコープと、BL-005 の cplat の機能仕様の前提になります。13825114 の修正済み事項は、この順序の未完了の作業には含めません。
- BL-008 と BL-004 は `ipc_transport_unix_windows.c`、`ipc.h`、`functional-spec/ipc.md` を共に変更するため、直列に進めます。BL-004 で `cplat_account_id` を採用する場合は、cplat の account の案件の段階 1 のコミットも前提になります。
- BL-005 は独立した cplat の案件とし、BL-004 の公開 API の確定、BL-008 の扱いの確定、cplat の account の案件との競合の解消後に行います。Windows の異ユーザー検証の完了を待つかは、着手前の確認事項として残します。全ファイルを移すため、移行元を変更する他の項目と並行して進めません。
