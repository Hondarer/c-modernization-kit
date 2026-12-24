<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-24 22:10:11 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-design.md` (最終仕様)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。 推進計画 (261211-remaining-backlog-plan): `../../../../general/docs/prompts/current/261211-remaining-backlog-plan-overview.md` (全体管理文書)、`../../../../general/docs/prompts/current/261211-remaining-backlog-plan-design.md` (最終仕様)。 継続案件 `../../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-overview.md` (P03)。 最終仕様 `../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-design.md`。 継続案件 `../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-overview.md` (BL-002、BL-003、BL-020)。 最終仕様 `../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-design.md`。 継続案件 `../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-overview.md` (BL-013、BL-017)。 最終仕様 `../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-design.md`。 残課題一覧 `../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-backlog.md` (BL-017 の移管先 BL-001)。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 残課題一覧

ファイル名: `261205-process-orchestration-sample-backlog-phase3-backlog.md`

## 案件の識別

案件名: `261205-process-orchestration-sample-backlog-phase3`  
作成日: `2026-12-05`  
整理状態: 整理済み

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録したものです。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理しています。当該作業中に解消した問題 (`BL-001`、`BL-011`、`BL-014`、`BL-015`) は整理時に除外し、対策元 (`261130-process-orchestration-sample-remaining-backlog-backlog.md`) の未対処項目および未確認事項を転記しています。後続の継続作業でこの文書の残課題を対策する場合は、このファイルや記載を削除せず、継続作業の開始時から進行に応じて各項目の状態および経緯と対処を随時更新します。各項目はチケット管理システム (GitHub Issues、Jira など) への起票にそのまま利用できる詳細度・具体性で記載しています。

パスは、断りがない限りリポジトリ ルートからの相対パスです。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| [BL-002](#bl-002-cplat-に別のプロセスや接続相手のアカウントを取得する公開関数がない) | cplat に別のプロセスや接続相手のアカウントを取得する公開関数がない | 検討時見送り | 中 | 対応済み (継続案件 261220-cplat-account-of-peer-and-owner-security) |
| [BL-003](#bl-003-cplat-に所有者だけに許可するセキュリティ属性を作る公開関数がない) | cplat に所有者だけに許可するセキュリティ属性を作る公開関数がない | 検討時見送り | 低 | 対応済み (継続案件 261220-cplat-account-of-peer-and-owner-security) |
| [BL-012](#bl-012-事前の条件で値が常に決まる製品のソースの条件) | 事前の条件で値が常に決まる製品のソースの条件 | 作業中摘出 | 低 | 対策済み (継続案件 261212-cplat-defect-suspects) |
| [BL-013](#bl-013-mock_cplat_ipc-の実行時の委譲を確かめていない) | mock_cplat_ipc の実行時の委譲を確かめていない | 検討時見送り | 低 | 対策済み (継続案件 261220-cplat-ipc-test-completion) |
| [BL-016](#bl-016-共通サービス空間の実装と異ユーザーの実機検証) | 共通サービス空間の実装と異ユーザーの実機検証 | 過去 backlog からの転記 | 中 | 未着手 |
| [BL-017](#bl-017-windows-専用の-ipc-単体テスト-3-ディレクトリの条件網羅-c2-の確認) | Windows 専用の IPC 単体テスト 3 ディレクトリの条件網羅 (C2) の確認 | 過去 backlog からの転記 | 低 | 次フェーズへ転記 ([261220-cplat-ipc-test-completion-backlog.md](../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-backlog.md) の BL-001) |
| [BL-018](#bl-018-古い-windows-の版での-sio_af_unix_getpeerpid-の実機確認) | 古い Windows の版での SIO_AF_UNIX_GETPEERPID の実機確認 | 過去 backlog からの転記 | 低 | 対策不要 (古い Windows の版はサポート対象外) |
| [BL-019](#bl-019-process-orchestration-sample-の-makepartmk-に残る-windows-の-libs--ws2_32-の要否調査と整理) | process-orchestration-sample の makepart.mk に残る Windows の LIBS += ws2_32 の要否調査と整理 | 作業中摘出 | 低 | 対策済み (継続案件 261212-cplat-defect-suspects) |
| [BL-020](#bl-020-権限が-232-以上の-sid-の文字列化の-windows-実機確認) | 権限が 2^32 以上の SID の文字列化の Windows 実機確認 | 作業中摘出 | 低 | 対応済み (継続案件 261220-cplat-account-of-peer-and-owner-security) |
| [BL-021](#bl-021-cplat-の-ipc-実機検証手順から個別-app-への参照の解消) | cplat の IPC 実機検証手順から個別 app への参照の解消 | 作業中摘出 | 低 | 対策済み (継続案件 261212-cplat-defect-suspects) |
| [BL-022](#bl-022-cplat-の-ipc-テストのソースに残る-check_c_blank_linespy-の既存指摘の解消) | cplat の IPC テストのソースに残る check_c_blank_lines.py の既存指摘の解消 | 作業中摘出 | 低 | 未着手 |

## BL-002 cplat に別のプロセスや接続相手のアカウントを取得する公開関数がない

### 概要と問題点

- **現状の事象**: `cplat_ipc` は、接続相手のユーザーが自身と同じであることを、OS の API を直接呼んで確かめています。Windows は `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` の `cplat_ipc_internal_win_verify_process_user` (126 行。PID からプロセスを開き、トークンのユーザーを比較)、Linux は `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_linux.c` の 1005〜1010 行 (`SO_PEERCRED` の uid と `geteuid()` を比較) です。`cplat` の公開のアカウント関数 (`app/cplat/prod/include/cplat/account/account.h`) は、現在のプロセスのアカウント取得 (`cplat_account_get_current`) と比較 (`cplat_account_id_equals`) だけを持ち、PID を指定した取得と、ソケットの接続相手の取得がありません。
- **本来あるべき姿**: 別のプロセスや接続相手のアカウントを `cplat` の公開関数で取得でき、`cplat_ipc` が `cplat_account_id` の比較で確認できること。
- **再現または確認の手順**: `app/cplat/prod/include/cplat/account/account.h` の公開関数一覧を確認し、`app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` (126 行) および `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_linux.c` (1005〜1010 行) が OS API を直接呼んでいることを確認します。

### 経緯と見送り理由

- **摘出契機**: 前提検討時に見送り (検討用 Markdown の Q-024、Q-047、Q-049。簡易 ADR の LADR-008)。
- **今回の見送り理由**: `cplat` の公開 API の追加はこの案件の範囲を超えるため、残課題として残すと合意しました (LADR-008)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P09 に割り当てました (状態: 未着手)。 2026-12-20 18:41: 継続案件 261220-cplat-account-of-peer-and-owner-security (全体管理文書 `../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-overview.md`) の最終仕様 (`../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-design.md`) で、接続ハンドルから相手のアカウントを取得する公開 API を libcplat に置く方針にしました (状態: 対応中)。Linux では `cplat_socket_linux_get_peer_account` が接続済みソケットの `SO_PEERCRED` から実効 uid または gid を取得し、Windows では `cplat_named_pipe_get_peer_account` が名前付きパイプの相手の SID を取得します。PID を引数にする取得関数は公開せず、IPC はこれらの公開関数と `cplat_account_id_equals` で同一ユーザーかを判定します。 2026-12-24 22:10: 接続のハンドルから相手のアカウントを取得する 2 つの公開関数 (cplat 83d5c628) と、IPC の両側での確認 (81df59b3) を実装しました。Linux と検証機の Windows のテストが成功しました (状態: 対応済み)。両 OS の CI の結果は、継続案件に記録します。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/include/cplat/account/account.h`、`app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c`、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_pipe_windows.c` (410 行)、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` (1154 行)、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_linux.c` (1005〜1010 行)。共通サービス空間 ([BL-016](#bl-016-共通サービス空間の実装と異ユーザーの実機検証)) のアクセス権ポリシーの実装にも関係します。
- **放置した場合のリスク**: アカウントの取得と比較の処理が、`libcplat` と `libcplat_ipc` に分かれて残ります。

### 推奨される対応策

- **恒久対応案**: `cplat` のアカウント機能に、PID を指定した取得とソケットの接続相手の取得の公開関数を追加するかを、`cplat` の案件として設計します。[BL-016](#bl-016-共通サービス空間の実装と異ユーザーの実機検証) のアクセス権ポリシーの設計とあわせて検討します。
- **参考情報**: `app/cplat/prod/include/cplat/account/account.h`、[BL-016](#bl-016-共通サービス空間の実装と異ユーザーの実機検証)。

## BL-003 cplat に所有者だけに許可するセキュリティ属性を作る公開関数がない

### 概要と問題点

- **現状の事象**: `cplat_ipc` は、名前付きパイプと Windows の Unix ドメイン ソケットのディレクトリを保護するため、所有者だけに許可する `SECURITY_ATTRIBUTES` を `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` の `cplat_ipc_internal_win_make_owner_security` (61 行) で自前作成しています。`cplat` の公開ヘッダーに同じ目的の関数はありません。
- **本来あるべき姿**: Windows のセキュリティ属性の作成が `cplat` の公開関数として用意され、`cplat_ipc` がそれを利用すること。
- **再現または確認の手順**: `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` (61 行)、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_pipe_windows.c` (1109 行)、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` (1392 行) で `cplat_ipc_internal_win_make_owner_security` を呼んでいることを確認します。

### 経緯と見送り理由

- **摘出契機**: 前提検討時に見送り (検討用 Markdown の Q-024、Q-047、Q-049。簡易 ADR の LADR-008)。
- **今回の見送り理由**: `cplat` の公開 API の追加はこの案件の範囲を超えるため、残課題として残すと合意しました (LADR-008)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P10 に割り当てました (状態: 未着手)。 2026-12-20 18:41: 継続案件 261220-cplat-account-of-peer-and-owner-security (全体管理文書 `../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-overview.md`) の最終仕様 (`../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-design.md`) では、ファイル、Windows の名前付きパイプ、プロセス間ロックの作成時に所有者限定を指定します (状態: 対応中)。ファイルは既存の `CPLAT_FILE_OPEN_OWNER_ONLY`、名前付きパイプは `CPLAT_NAMED_PIPE_OWNER_ONLY`、プロセス間ロックは `CPLAT_INTERPROCESS_LOCK_OWNER_ONLY` です。記述子と `SECURITY_ATTRIBUTES` は libcplat が構築して解放し、利用側へ返す公開関数は置かず、IPC のパイプ作成は `cplat_named_pipe_create` へ移します。 2026-12-24 22:10: 所有者限定の指定を、プロセス間ロック (`CPLAT_INTERPROCESS_LOCK_OWNER_ONLY`) と名前付きパイプ (`CPLAT_NAMED_PIPE_OWNER_ONLY`、83d5c628) に加え、重複していた処理を内部関数に集約しました (d4980c46)。Linux と検証機の Windows のテストが成功しました (状態: 対応済み)。両 OS の CI の結果は、継続案件に記録します。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c`、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_pipe_windows.c` (1109 行)、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` (1392 行)。
- **放置した場合のリスク**: Windows のセキュリティ記述子を扱う処理が `cplat_ipc` の内部だけに残ります。ほかの機能が同じ処理を必要とした場合に重複します。

### 推奨される対応策

- **恒久対応案**: `cplat` の Win32 機能またはアカウント機能に、所有者限定のセキュリティ属性を作る公開関数を設けるかを、`cplat` の案件として判断します。
- **参考情報**: `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c`。

## BL-012 事前の条件で値が常に決まる製品のソースの条件

### 概要と問題点

- **現状の事象**: 条件網羅 (C2) の計測および `cplat_ipc` への移設で、事前の条件によって値が常に決まり、片方の分岐に到達できない条件が製品ソースに残っています。各テスト ファイル末尾に、到達できない理由のコメントとして記録しています。
    - `app/cplat/prod/libsrc/cplat_ipc/ipc_server.c`: `release_slot_locked` の 2 つの条件 (`slot->conn != NULL`、`server->active_connections > 0U`)、`handle_accept_event` の `free_slot == NULL`、`worker_thread` の `stopping != 0`、`send_ipc_result` の `cplat_deadline_from_timespan(&no_wait, &deadline) == CPLAT_OK` (時間幅 0 では時計を読まず常に `CPLAT_OK` を返す)。記録先は `app/cplat/test/src/libcplat_ipcTest/ipcServerTest/ipcServerEventTest.cc` (1238〜1251 行) および `ipcServerTest.cc` (1089〜1094 行)。
    - `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_linux.c`: Linux では `EAGAIN` と同じ値の `EWOULDBLOCK` との比較 4 か所と、`unix_linux_reactor_wait` の `entry == NULL`。記録先は `app/cplat/test/src/libcplat_ipcTest/ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` (1777〜1786 行)。
- **本来あるべき姿**: 到達できない条件を製品のソースに残さないか、移植性・防御的記述として残す基準が明確になっていること。
- **再現または確認の手順**: Linux で `app/cplat/test/src/libcplat_ipcTest/ipcServerTest` と `app/cplat/test/src/libcplat_ipcTest/ipcTransportUnixLinuxTest` の `make test` を実行し、`results/all_tests/coverage.xml` の未到達分岐と、上記テスト ファイル末尾の理由コメントを照合します。

### 経緯と見送り理由

- **摘出契機**: 作業 4.7 (F5) および作業 6.4 (M4) の条件網羅の確認で摘出。Q-048 (LADR-005) で、移設の際にそのまま移して残課題に残すと合意しました。
- **今回の見送り理由**: この案件では製品ソースの条件整理を行わず、理由コメントで記録する方針としました (LADR-005)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P03 に割り当てました (状態: 未着手)。 2026-12-12: 推進計画の案件 P03 として継続案件 `261212-cplat-defect-suspects` (全体管理文書 `../../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-overview.md`) を開始しました (状態: 検討中)。 2026-12-12: 継続案件 `261212-cplat-defect-suspects` の Q&A で、方針が決まりました (LADR-004)。表明は static_assert に限り、2 件を削除、EWOULDBLOCK の比較 4 件は static_assert を置いて除き、4 件は理由のコメントを製品のソースにも置いて残します。 2026-12-12: 継続案件の最終仕様 (`../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-design.md`) を作成し、状態を「対応中」にしました。第 2 ゲートの承認の後に実装します。 2026-12-12: 継続案件 `261212-cplat-defect-suspects` で対策しました (状態: 対策済み)。`EAGAIN` と `EWOULDBLOCK` が等しいことを static_assert で確かめ、値が常に決まる条件を整理しました (cplat b51dbc46)。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat_ipc/ipc_server.c`、`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_linux.c`、および対応する単体テスト。
- **放置した場合のリスク**: 条件網羅の測定で、到達できない分岐が残り続けます。なお、`EWOULDBLOCK` の比較は `EAGAIN` と値が異なる OS への移植時には意味を持ちます。

### 推奨される対応策

- **恒久対応案**: 各条件について、削除する、表明 (`assert`) に変える、または移植性・規約準拠 (戻り値を捨てない規範) のために残して理由コメントを維持するかを個別に判断して整理します。
- **参考情報**: `framework/testfw/docs/how-to-test.md` の「到達できない条件への対処」、簡易 ADR の LADR-005。

## BL-013 mock_cplat_ipc の実行時の委譲を確かめていない

### 概要と問題点

- **現状の事象**: 移設の段階 (M8) で、`cplat_ipc` の公開 9 関数の mock ライブラリ `mock_cplat_ipc` (`app/cplat/test/libsrc/mock_cplat_ipc/`、`app/cplat/test/include/mock_cplat_ipc.h`) を新設しました。既定の動作は、`mock_cplat` と同じく実 `libcplat_ipc` を動的に開いて関数を解決し委譲することですが、この案件では両 OS でビルドできることだけを確かめ、実行時の委譲は確かめていません。`mock_cplat_ipc` をリンクするテストがまだ存在しないためです。
- **本来あるべき姿**: `mock_cplat_ipc` を使うテストで、未注入の場合に 9 関数が実 `libcplat_ipc` へ委譲されることと、`EXPECT_CALL` で差し替えられることが両 OS で確かめられていること。
- **再現または確認の手順**: `grep -rn "mock_cplat_ipc" app/` でリンクしているテストがないことを確認します。確認時は `mock_cplat_ipc` をリンクする利用側のテストを作成し、Linux (WSL) と Windows/MSVC で `make` と `make test` を実行します。

### 経緯と見送り理由

- **摘出契機**: 前提検討時に見送り (Q-053。簡易 ADR の LADR-009)。
- **今回の見送り理由**: 確認のためだけのテストは設けず、`mock_cplat_ipc` を使う将来の利用側のテストに実行時の委譲の確認を委ねる方針としました (LADR-009)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P08 に割り当てました (状態: 未着手)。 2026-12-20 19:01: 継続案件 261220-cplat-ipc-test-completion (全体管理文書 `../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-overview.md`、最終仕様 `../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-design.md`) で、`mock_cplat_ipc` を API 表方式へ移し、実行時の委譲と差し替えを `mockCplatIpcTest` で確かめるようにしました (状態: 対応済み)。実装はルート 9b421f77 でコミット済みです。Linux の局所検証は完了し、Windows の確認は実施中です。 2026-12-20 19:25: Windows で exportTest 1 件、mockCplatIpcTest 3 件など 10 ディレクトリが成功し、警告は 0 件でした。2026-12-21 00:11: CI (ルート 9b421f77、実行 50610490851) が全ジョブ成功し、受入条件にすべて適合することを確かめました (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: `app/cplat/test/libsrc/mock_cplat_ipc/` の real delegate と関数ラッパー、`app/cplat/test/include/mock_cplat_ipc.h` の `MOCK_CPLAT_IPC_LINK_IMPL`、`mock_cplat_ipc` を最初に使うテスト。
- **放置した場合のリスク**: 動的に解決する関数名や共有ライブラリ名の誤り、Windows の `MOCK_CPLAT_IPC_LINK_IMPL` の登録漏れはビルドでは見つかりません。最初に `mock_cplat_ipc` を使うテストで実行時終了や委譲の失敗として顕在化し、切り分けに手間がかかります。

### 推奨される対応策

- **恒久対応案**: `mock_cplat_ipc` を使う最初のテスト (`cplat_ipc` を利用するサンプルやコンポーネントの単体テスト) を作る案件で、9 関数の既定の委譲と差し替えを両 OS で確かめます。利用側のテストが長く現れない場合は、`app/cplat/test/src/libcplat_ipcTest/` に委譲確認の小さなテストを設ける案を改めて検討します。
- **参考情報**: `app/cplat/docs/mock-cplat-guideline.md` の「変更時の確認」、簡易 ADR の LADR-009。

## BL-016 共通サービス空間の実装と異ユーザーの実機検証

### 概要と問題点

- **現状の事象**: `CPLAT_IPC_SCOPE_SYSTEM` は `CPLAT_ERR_UNSUPPORTED` を返します (`app/cplat/prod/libsrc/cplat_ipc/ipc_endpoint.c`)。`cplat_ipc_server_options` に受信バッファーの合計の上限はありません。アクセス権ポリシーの `CPLAT_IPC_ACCESS_GROUP` と `CPLAT_IPC_ACCESS_AUTHENTICATED_USERS` は予約のままです (`app/cplat/prod/include/cplat/ipc/ipc.h`)。3 トランスポートとも両側が同一ユーザーであることを要求しています。
- **本来あるべき姿**: daemon や Windows サービスと一般ユーザーのクライアントの間で、アクセス権ポリシーに従って安全に通信できること。Linux の `SYSTEM` スコープのアドレス方式が名前の先取りに耐え、受信バッファーの合計の上限と、クライアント側の正当なサーバー確認の仕組みが備わっていること。
- **再現または確認の手順**: `app/cplat/test/src/integration/ipc/ipcIntegrationTest/ipcIntegrationTest.cc` で `CPLAT_IPC_SCOPE_SYSTEM` が `CPLAT_ERR_UNSUPPORTED` を返すことを確認できます。実装後の実機検証は、`app/cplat/docs/ipc-manual-verification.md` の「将来フェーズ向け: 共通サービス空間 (`CPLAT_IPC_SCOPE_SYSTEM`) の検証観点」に沿って、異ユーザー・グループ・systemd・Windows サービス (LocalSystem) 環境で行います。

### 経緯と見送り理由

- **摘出契機**: 過去 backlog からの転記 (`261130-process-orchestration-sample-remaining-backlog-backlog.md` の `BL-004`)。
- **今回の見送り理由**: Windows の別の一般ユーザーと管理者権限 (サービス登録、LocalSystem との通信) が必要で、現在の環境では実機検証できないため、本案件の対象外としました。汎用 IPC の `cplat_ipc` への移設は本案件で先行して完了しています (LADR-006)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P11 に割り当てました (状態: 未着手)。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/include/cplat/ipc/ipc.h` (`cplat_ipc_server_options`、`cplat_ipc_access_policy`)、`app/cplat/prod/libsrc/cplat_ipc/ipc_endpoint.c`、各トランスポートの `listener_open` と接続相手検証、`app/service-sample` との組み合わせ、`app/cplat/docs/ipc-manual-verification.md`。
- **放置した場合のリスク**: 異ユーザー間の通信 (daemon / Windows サービスと一般ユーザー クライアント) を必要とする利用者が `cplat_ipc` を使えません。

### 推奨される対応策

- **恒久対応案**: 独立した `cplat_ipc` の案件として、Linux のアドレス方式 (`/run/<namespace>/<instance>/<target>.sock` 等)、正当なサーバーの指定・検証 API、Windows の `SYSTEM` スコープのトランスポート、受信バッファー合計の上限、グループ指定の型 (`cplat_account_id` 連携)、検証用サービスの構成を Q&A で合意し実装します。異ユーザー・管理者権限を持つ実機または VM で検証します。
- **参考情報**: `261130-process-orchestration-sample-remaining-backlog-backlog.md` の `BL-004`、`app/cplat/docs/ipc-manual-verification.md`、[BL-002](#bl-002-cplat-に別のプロセスや接続相手のアカウントを取得する公開関数がない)。

## BL-017 Windows 専用の IPC 単体テスト 3 ディレクトリの条件網羅 (C2) の確認

### 概要と問題点

- **現状の事象**: Windows 専用の IPC 単体テスト 3 ディレクトリ (`app/cplat/test/src/libcplat_ipcTest/ipcTransportUnixWindowsTest/`、`app/cplat/test/src/libcplat_ipcTest/ipcTransportPipeTest/`、`app/cplat/test/src/libcplat_ipcTest/ipcWinSecurityTest/`) は、それぞれの対象ソース (`ipc_transport_unix_windows.c`、`ipc_transport_pipe_windows.c`、`ipc_win_security.c`) 全体の条件網羅 (C2) を充足・確認できていません。本案件では Linux で gcov / gcovr により計測できる 4 ディレクトリと新設の `ipcEndpointTest` を充足しました。
- **本来あるべき姿**: [テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の規範に沿い、Windows 専用ソース 3 本についても未到達の条件が洗い出され、テスト追加または到達不能理由の記録が完了していること。
- **再現または確認の手順**: Windows/MSVC で上記 3 ディレクトリの `make test` を実行し、OpenCppCoverage による行網羅結果と、ソース コード上の分岐条件を照合して未到達分岐を洗い出します (OpenCppCoverage は行網羅のみのため、C2 判定には条件対応表と実行証跡の併用が必要です)。

### 経緯と見送り理由

- **摘出契機**: 過去 backlog からの転記 (`261130-process-orchestration-sample-remaining-backlog-backlog.md` の `BL-009` のうち未対処の Windows 専用 3 ディレクトリ)。
- **今回の見送り理由**: 条件網羅の計測の正本は Linux の gcov / gcovr であり、Windows の OpenCppCoverage では C2 を実測できないため、Linux で計測できる 4 ディレクトリのみ本案件で充足し、Windows 専用の 3 ディレクトリは残課題に残すと合意しました (Q-012。簡易 ADR の LADR-005)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P08 に割り当てました (状態: 未着手)。 2026-12-20 19:01: 継続案件 261220-cplat-ipc-test-completion の残課題一覧 (`../../../../cplat/docs/prompts/current/261220-cplat-ipc-test-completion-backlog.md`) の BL-001 へ移管しました (状態: 次フェーズへ転記)。移管先の BL-001 は未着手です。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c`、`ipc_transport_pipe_windows.c`、`ipc_win_security.c`、および対応する `app/cplat/test/src/libcplat_ipcTest/` 配下の 3 テスト ディレクトリ。
- **放置した場合のリスク**: Windows 固有のエラー経路や境界条件に潜む不具合を、単体テストで検出し漏れるおそれがあります。

### 推奨される対応策

- **恒久対応案**: ソース単位で条件対応表を作成し、Windows の OpenCppCoverage の行網羅と実行証跡を併用して未到達分岐を埋めるか、到達不能な条件の理由をテスト末尾へ記録します。必要に応じて、Windows で分岐網羅を計測できるツールの導入を別案件として検討します。
- **参考情報**: `261130-process-orchestration-sample-remaining-backlog-backlog.md` の `BL-009`、`framework/testfw/docs/how-to-test.md`、簡易 ADR の LADR-005。

## BL-018 古い Windows の版での SIO_AF_UNIX_GETPEERPID の実機確認

### 概要と問題点

- **現状の事象**: Windows の Unix ドメイン ソケット (`app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c` の `verify_peer_user`) は `SIO_AF_UNIX_GETPEERPID` で接続相手の PID を取得し、失敗時はすべて `CPLAT_ERR_UNSUPPORTED` を返して接続を拒否します。機能仕様 (`app/cplat/docs/functional-spec/ipc.md`) と実機検証手順 (`app/cplat/docs/ipc-manual-verification.md`) には Windows 10 (1903 以降) または Windows 11 を対象とし、実機確認済みは 10.0.26300 (26H2)、公開報告は 1903〜2004、1803 と 1809 は未確認と明記していますが、1803・1809 を含む古い Windows の版で `SIO_AF_UNIX_GETPEERPID` が実際に使えるか、および使えない版で `WSAIoctl` がどの WSA エラー番号を返すかは実機で未確認です。
- **本来あるべき姿**: 対応する Windows の版の正確な下限と、非対応版で返る WSA エラー番号が実機で確認されていること。
- **再現または確認の手順**: Windows 10 1803 / 1809 等の実機または仮想マシンで `app/cplat/docs/ipc-manual-verification.md` の「Windows の `AF_UNIX` の接続相手の確認」の手順を実行し、`WSAIoctl(sock, SIO_AF_UNIX_GETPEERPID, ...)` の成否と失敗時の `WSAGetLastError()` を記録します。

### 経緯と見送り理由

- **摘出契機**: 過去 backlog からの転記 (`261130-process-orchestration-sample-remaining-backlog-backlog.md` の `BL-008` に残る未確認事項。検討用 Markdown の Q-009、簡易 ADR の LADR-003)。
- **今回の見送り理由**: 利用できる実機が Windows 11 10.0.26300 (26H2) のみであり、古い版の実機や仮想マシンがないため、本案件では結果コードの区別 (`CPLAT_ERR_UNSUPPORTED`) と文書への未確認の明記までを行い、実機確認は見送りました (LADR-003)。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) で、ユーザーの判断により、`SIO_AF_UNIX_GETPEERPID` が使えない古い Windows の版をサポートの対象にしないこととし、対策不要として閉じました (状態: 対策不要)。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat_ipc/ipc_transport_unix_windows.c`、`app/cplat/docs/functional-spec/ipc.md`、`app/cplat/docs/ipc-manual-verification.md`。
- **放置した場合のリスク**: 1803 / 1809 での実際の動作とエラー番号が未確定のままとなります (安全側へ倒して接続を拒否し、名前付きパイプへの手動切り替えを案内しているため、保護が弱まるリスクはありません)。

### 推奨される対応策

- **恒久対応案**: 対象となる古い Windows の版の実機または VM を用意できた際に調査プログラムを実行し、結果を `app/cplat/docs/ipc-manual-verification.md` と `app/cplat/docs/functional-spec/ipc.md` に反映します。非対応版固有のエラー番号が確定した場合は、一時的な失敗との区別が必要かを再評価します。
- **参考情報**: `261130-process-orchestration-sample-remaining-backlog-backlog.md` の `BL-008`、`app/cplat/docs/ipc-manual-verification.md`、[WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676)。

## BL-019 process-orchestration-sample の makepart.mk に残る Windows の LIBS += ws2_32 の要否調査と整理

### 概要と問題点

- **現状の事象**: `cplat_ipc` では作業 6.12 (LADR-010) により、`ws2_32` のリンク指定を `app/cplat/prod/include/cplat/base/windows_sdk.h` の `#pragma comment(lib, "ws2_32.lib")` に一本化し、各 `makepart.mk` から `LIBS += ws2_32` を削除しました。一方、`app/process-orchestration-sample/` では、汎用 IPC を `cplat_ipc` へ移設した後も、次の `makepart.mk` に Windows の `LIBS += ws2_32` が残っています。
    - `app/process-orchestration-sample/prod/libsrc/process_orchestration/makepart.mk` (6 行)
    - `app/process-orchestration-sample/prod/src/cmd/makepart.mk` (9 行)
    - (関連) `app/process-orchestration-sample/test/makepart.mk` (5 行)
    `app/process-orchestration-sample/prod/` のソースとヘッダーを調査したところ、`windows_sdk.h` を直接取り込むファイルはなく、Winsock API の直接呼び出しも見当たりません (`orchestrator_protocol.c` などが `cplat/net/byteorder.h` を取り込むのみ)。
- **本来あるべき姿**: `process-orchestration-sample` が Winsock シンボルを直接参照していないのであれば不要な `LIBS += ws2_32` を削除し、参照している場合は根拠をコメントで明記すること。
- **再現または確認の手順**: `grep -rn "ws2_32" app/process-orchestration-sample/` で残存箇所を確認します。Windows/MSVC 環境で、上記 `makepart.mk` から `LIBS += ws2_32` を外した状態で `app/process-orchestration-sample` の `make clean && make && make test` がリンク エラーなく通るかを確認します。

### 経緯と見送り理由

- **摘出契機**: 作業 6.12 (LADR-010) で `cplat_ipc` の `ws2_32` リンク指定を整理した際に摘出。
- **今回の見送り理由**: LADR-010 の対象は `cplat_ipc` 側であり、`process-orchestration-sample` 側の削除可否を判断するには Windows/MSVC でのリンク検証が必要なため、本案件の整理対象外としました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P03 に割り当てました (状態: 未着手)。 2026-12-12: 推進計画の案件 P03 として継続案件 `261212-cplat-defect-suspects` (全体管理文書 `../../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-overview.md`) を開始しました (状態: 検討中)。 2026-12-12: 継続案件 `261212-cplat-defect-suspects` の Q&A で、方針が決まりました (LADR-005)。3 か所の LIBS += ws2_32 を削除し、test/makepart.mk はファイルごと削除します。 2026-12-12: 継続案件の最終仕様 (`../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-design.md`) を作成し、状態を「対応中」にしました。第 2 ゲートの承認の後に実装します。 2026-12-12: 継続案件 `261212-cplat-defect-suspects` で対策しました (状態: 対策済み)。使っていない Windows の `LIBS += ws2_32` を makepart.mk から除きました (ルート debab1ca)。Linux と Windows の make test は成功しました。

### 影響範囲とリスク

- **影響対象**: `app/process-orchestration-sample/prod/libsrc/process_orchestration/makepart.mk`、`app/process-orchestration-sample/prod/src/cmd/makepart.mk`、`app/process-orchestration-sample/test/makepart.mk`。
- **放置した場合のリスク**: 不要なリンク指定が残り、他の app がテンプレートとして参照した際に不要な `ws2_32` 依存が波及するおそれがあります。

### 推奨される対応策

- **恒久対応案**: `app/process-orchestration-sample` の全ソースが Winsock シンボルを使用していないこと、または `windows_sdk.h` 経由で足りることを Windows/MSVC のビルドとテストで確認したうえで、不要な `LIBS += ws2_32` を削除します。
- **参考情報**: `app/cplat/prod/include/cplat/base/windows_sdk.h` (42 行)、簡易 ADR の LADR-010。

## BL-020 権限が 2^32 以上の SID の文字列化の Windows 実機確認

### 概要と問題点

- **現状の事象**: 移設の段階の M5 で、`app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` の `cplat_ipc_internal_win_get_current_user_sid_string` (38〜57 行) を、Windows API の `ConvertSidToStringSidW` 直接呼び出しから `cplat_account_get_current` + `cplat_account_id_to_string` へ置き換えました。Windows 実機 (AC-35) で通常のローカル ユーザー SID (識別子権限が `UINT32_MAX` 以下) の文字列が置換前と一致することは確認しましたが、識別子権限 (Identifier Authority) が `2^32` 以上の SID については実機で確認していません。`app/cplat/prod/libsrc/cplat/account/account_id.c` の `account_id_format` (360〜378 行) は、`authority > UINT32_MAX` の場合に `0x` + 小文字 16 進 12 桁で書式化します。
- **本来あるべき姿**: 識別子権限が `2^32` 以上の SID でも、`cplat_account_id_to_string` の出力が `ConvertSidToStringSidW` の出力と整合し、`cplat_ipc_internal_win_make_owner_security` (61〜120 行) の SDDL (`ConvertStringSecurityDescriptorToSecurityDescriptorW`) で正しく解釈されることが Windows 実機で確認されていること。
- **再現または確認の手順**: Windows/MSVC 環境で、識別子権限が `2^32` 以上 (例: `0x000100000000`) の合成 `SID` を作成し、`ConvertSidToStringSidW` の結果と `cplat_account_id_to_string` の結果を比較するとともに、生成した SID 文字列を `D:P(A;;GA;;;%s)` に埋め込んで `ConvertStringSecurityDescriptorToSecurityDescriptorW` が成功するかを確認します。

### 経緯と見送り理由

- **摘出契機**: 作業 6.5 (M5) の AC-35 の Windows 実機確認 (2026-12-08) で、現在のローカル ユーザーの SID のみを確認し、権限が `2^32` 以上の SID は未確認として記録。
- **今回の見送り理由**: 通常の Windows アカウントでは権限 `5` (`SECURITY_NT_AUTHORITY`) などの `2^32` 未満の値が使われるため、合成 SID を用いた追加検証は本案件の必須範囲外として残課題へ送りました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P08 に割り当てました (状態: 未着手)。 2026-12-20 18:41: 継続案件 261220-cplat-account-of-peer-and-owner-security (全体管理文書 `../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-overview.md`) の最終仕様 (`../../../../cplat/docs/prompts/current/261220-cplat-account-of-peer-and-owner-security-design.md`) では、識別子権限が 2^32 以上の合成 SID の文字列表現を、`accountIdTest` の Windows の節で恒久的に比較します (状態: 対応中)。Windows が文字列化できる場合は `ConvertSidToStringSidW` の結果と `cplat_account_id_to_string` の全体を比べ、差があれば `account_id_format` を OS の出力に合わせます。Windows が作成または文字列化を拒否した場合は MS-DTYP の `0x` と 12 桁の 16 進を期待値とし、cplat の書式は維持して 2^32 以上の権限を拒否しません。 2026-12-24 22:10: 検証機の Windows 11 LTSC 24H2 で確かめると、`ConvertSidToStringSidW` は、2^32 以上の識別子権限を、先頭の 0 を付けない大文字の 16 進で出力し、cplat の書式と違いました。cplat の出力を合わせ、読み取りは 1 から 12 桁を受け付けるようにしました (b18b43b6)。5 件の値で、OS の出力と一致します (状態: 対応済み)。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c` (`cplat_ipc_internal_win_get_current_user_sid_string`、`cplat_ipc_internal_win_make_owner_security`)、`app/cplat/prod/libsrc/cplat/account/account_id.c` (`account_id_format`)。
- **放置した場合のリスク**: 識別子権限が `2^32` 以上の特殊な SID を持つ環境で、SDDL 文字列の変換が失敗するか、置換前と異なるハッシュや文字列になる可能性があります。

### 推奨される対応策

- **恒久対応案**: `app/cplat/test/src/libcplatTest/` のアカウント関連テストまたは `ipcWinSecurityTest` に、権限が `2^32` 以上の合成 SID を用いた Windows テストを追加し、`ConvertSidToStringSidW` および `ConvertStringSecurityDescriptorToSecurityDescriptorW` との整合を検証します。差異があれば `account_id_format` の書式を Windows の仕様に合わせて修正します。
- **参考情報**: `app/cplat/prod/libsrc/cplat_ipc/ipc_win_security.c`、`app/cplat/prod/libsrc/cplat/account/account_id.c` (360〜378 行)。

## BL-021 cplat の IPC 実機検証手順から個別 app への参照の解消

### 概要と問題点

- **現状の事象**: 汎用層である `app/cplat` の文書 `app/cplat/docs/ipc-manual-verification.md` の「Windows でのトランスポート性能比較結果」(84〜86 行) が、計測コマンドの手順として個別 app の文書 (`../../process-orchestration-sample/docs/verification-guide.md#windows-でのトランスポート性能比較ベンチマーク`) へリンクしています。ルート `AGENTS.md` は「framework や `app/general` などの汎用層から、実在する個別 app の実装を規範として参照しないでください」と定めており、汎用層 (`app/cplat`) が個別 app (`process-orchestration-sample`) のベンチマーク コマンドに依存している状態です。
- **本来あるべき姿**: `app/cplat` の実機検証手順が個別 app に依存せず自己完結していること (計測コマンドを `cplat` 側に用意するか、計測手段の扱いを整理していること)。
- **再現または確認の手順**: `app/cplat/docs/ipc-manual-verification.md` の 84〜86 行を確認します。

### 経緯と見送り理由

- **摘出契機**: 作業 6.7 (M10) で IPC 固有の検証記録を `app/cplat/docs/ipc-manual-verification.md` へ移設した際に摘出。
- **今回の見送り理由**: ベンチマーク コマンド (`orchestrator-bench`) の移設や `cplat` 側への計測ツールの新設は、この案件の移設範囲 (LADR-006、LADR-007) を超えるため、暫定的にリンクを残して残課題としました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P03 に割り当てました (状態: 未着手)。 2026-12-12: 推進計画の案件 P03 として継続案件 `261212-cplat-defect-suspects` (全体管理文書 `../../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-overview.md`) を開始しました (状態: 検討中)。 2026-12-12: 継続案件 `261212-cplat-defect-suspects` の Q&A で、方針が決まりました (LADR-006)。リンクを外し、計測の条件の記述だけにします。 2026-12-12: 継続案件の最終仕様 (`../../../cplat/docs/prompts/current/261212-cplat-defect-suspects-design.md`) を作成し、状態を「対応中」にしました。第 2 ゲートの承認の後に実装します。 2026-12-12: 継続案件 `261212-cplat-defect-suspects` で対策しました (状態: 対策済み)。cplat の IPC の実機検証手順 (`docs/ipc-manual-verification.md`) から、個別 app への参照を除きました (cplat b51dbc46)。

### 影響範囲とリスク

- **影響対象**: `app/cplat/docs/ipc-manual-verification.md`、`app/process-orchestration-sample/docs/verification-guide.md`、`app/process-orchestration-sample/prod/src/cmd/orchestrator-bench/`。
- **放置した場合のリスク**: `app/cplat` 単体で配布・検証する際に、個別 app (`process-orchestration-sample`) がないと性能計測を再現できず、また個別 app の文書変更で `cplat` 側のリンク切れが起きるおそれがあります。

### 推奨される対応策

- **恒久対応案**: 次のいずれかの方針を判断して実施します。
    - 案 A: `cplat` のテストまたは補助ツールとして `cplat_ipc` 単体の性能計測コマンドを用意し、`ipc-manual-verification.md` の手順を `cplat` 内で完結させる。
    - 案 B: `ipc-manual-verification.md` の性能比較結果は「計測当時のベンチマーク条件 (ペイロード長、並列数、反復回数)」の記述にとどめ、個別 app の手順書への相対リンクを外す。
- **参考情報**: `app/cplat/docs/ipc-manual-verification.md` (84〜86 行)、ルート `AGENTS.md` の「文書とスキルの役割」。

## BL-022 cplat の IPC テストのソースに残る check_c_blank_lines.py の既存指摘の解消

### 概要と問題点

- **現状の事象**: `app/cplat` へ移設した IPC のテストのソースに、`app/general/bin/check_c_blank_lines.py` の既存の空行指摘が合計 124 件 (管理対象テスト ソース) 残っています。なお、製品ソース (`app/cplat/prod/libsrc/cplat_ipc/`) の指摘は 0 件です。
    - `app/cplat/test/src/libcplat_ipcTest/`: 9 ファイルに 50 件 (`comment` 42、`final-return` 4、`before-block` 4)。内訳は `exportTest/exportTest.cc` 2 件、`ipcClientTest/ipcClientTest.cc` 3 件、`ipcEndpointTest/ipcEndpointTest.cc` 1 件、`ipcServerTest/ipcServerApiTest.cc` 1 件、`ipcServerTest/ipcServerTest.cc` 4 件、`ipcTransportPipeTest/ipcTransportPipeProtectionTest.cc` 17 件、`ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` 16 件、`ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTestSupport.h` 4 件、`ipcWinSecurityTest/ipcWinSecurityTest.cc` 2 件。(未再ビルドの `TEST_SRCS` 複製 `ipcServerTest/ipc_server.c` にも 1 件出ますが、元ソースの `app/cplat/prod/libsrc/cplat_ipc/ipc_server.c` は 0 件です。)
    - `app/cplat/test/src/integration/ipc/ipcIntegrationTest/`: 4 ファイルに 74 件 (`comment` 73、`final-return` 1)。内訳は `ipcIntegrationBackendTest.cc` 57 件、`ipcIntegrationLinuxRawTest.cc` 11 件、`ipcIntegrationTest.cc` 5 件、`ipcIntegrationTestSupport.h` 1 件。
- **本来あるべき姿**: `app/cplat/test/src/libcplat_ipcTest` および `app/cplat/test/src/integration/ipc` の管理対象ソースに対する `check_c_blank_lines.py` の指摘が 0 件であること。
- **再現または確認の手順**: リポジトリ ルートで次のコマンドを実行します。
    - `python3 app/general/bin/check_c_blank_lines.py app/cplat/test/src/libcplat_ipcTest`
    - `python3 app/general/bin/check_c_blank_lines.py app/cplat/test/src/integration/ipc`

### 経緯と見送り理由

- **摘出契機**: 作業 6.9 (AC-16 の確認) で、製品ソースは 0 件である一方、移設元のテストに由来する既存の空行指摘がテスト ソースに残っていることを確認。
- **今回の見送り理由**: AC-16 の対象は製品ソースであり、テスト ソースの既存指摘の一括修正は本案件の必須範囲外として残課題に記録しました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P06 に割り当てました (状態: 未着手)。

### 影響範囲とリスク

- **影響対象**: 上記 13 個のテスト ソース ファイル (`app/cplat/test/src/libcplat_ipcTest/` と `app/cplat/test/src/integration/ipc/ipcIntegrationTest/`)。振る舞いへの影響はありません。
- **放置した場合のリスク**: `check_c_blank_lines.py` をディレクトリ単位で実行した際に既存指摘が大量に出るため、新規に混入した空行違反を見分けにくくなります。

### 推奨される対応策

- **恒久対応案**: 対象の 13 ファイルに対して `python3 app/general/bin/check_c_blank_lines.py --fix` を実行 (または手作業で空行を調整) し、`clang-format`、Linux / Windows でのビルドとテスト、および `check_c_blank_lines.py` の指摘 0 件を確認します。
- **参考情報**: `app/general/docs/coding-guideline.md`、`app/general/bin/check_c_blank_lines.py`。
