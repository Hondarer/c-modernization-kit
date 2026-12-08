<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-08 06:00:32 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53QX58Mr98Ysb42caFt
稼働 OS: Linux (WSL)
上流文書: `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-design.md` (最終仕様)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)、`261205-process-orchestration-sample-backlog-phase3-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 残課題一覧

ファイル名: `261205-process-orchestration-sample-backlog-phase3-backlog.md`

## 案件の識別

案件名: `261205-process-orchestration-sample-backlog-phase3`  
作成日: `2026-12-05`  
整理状態: 随時追記中

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録するための文書です。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理します。対策元の残課題一覧 (`261130-process-orchestration-sample-remaining-backlog-backlog.md`) のうち、この案件で対処しない項目は、整理の段階でこの文書へ転記します。

パスは、断りがない限り `app/process-orchestration-sample/` からの相対パスです。行番号は、ルート 71e500cb、`app/cplat` 55a19892 で確かめたものです。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| [BL-001](#bl-001-cplat-に待機の期限を計算する公開関数がない) | cplat に待機の期限を計算する公開関数がない | 検討時見送り | 低 | 対応予定 (移設の段階で解消する。LADR-008) |
| [BL-002](#bl-002-cplat-に別のプロセスや接続相手のアカウントを取得する公開関数がない) | cplat に別のプロセスや接続相手のアカウントを取得する公開関数がない | 検討時見送り | 中 | 未着手 |
| [BL-003](#bl-003-cplat-に所有者だけに許可するセキュリティ属性を作る公開関数がない) | cplat に所有者だけに許可するセキュリティ属性を作る公開関数がない | 検討時見送り | 低 | 未着手 |
| [BL-011](#bl-011-確保の失敗の注入を-mock_cplat-へ移す方式が決まらない-f6) | 確保の失敗の注入を mock_cplat へ移す方式が決まらない (F6) | 作業中摘出 | 中 | 未着手 |
| [BL-012](#bl-012-事前の条件で値が常に決まる製品のソースの条件) | 事前の条件で値が常に決まる製品のソースの条件 | 作業中摘出 | 低 | 未着手 |

## BL-001 cplat に待機の期限を計算する公開関数がない

### 概要と問題点

- **現状の事象**: 汎用 IPC は、時間幅の検査、単調時計の期限の計算、残り時間の計算、OS の待機のミリ秒への変換を、自前の `prod/libsrc/process_orchestration/ipc/ipc_deadline.c` (5 つの関数。19、31、68、109、145 行) で持ちます。cplat には、同じ目的の処理が内部ヘッダー `app/cplat/prod/include_internal/cplat/base/wait_deadline.h` にありますが、公開ヘッダー (`app/cplat/prod/include/cplat/`) にはありません。`cplat_ipc` は cplat の公開関数だけを利用するため、移設の後も、cplat の中に同じ目的の処理が 2 つ残ります。
- **本来あるべき姿**: 期限の計算が cplat の中で 1 つにまとまり、libcplat と `cplat_ipc` が同じ処理を使うこと。

### 経緯と見送り理由

- **摘出契機**: 前提検討時に見送り (検討用 Markdown の Q-024 の回答 B と補足。簡易 ADR の LADR-008)。
- **今回の見送り理由**: 公開関数の不足。ユーザーの補足「公開関数に不足があるなど、最終的に整理が必要な課題が残る場合は、残課題とする」に従います。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響対象**: `ipc_deadline.c` と、その関数を使う IPC の 5 つのソース (`ipc_client.c`、`ipc_server.c`、3 つのトランスポート)、`prod/src/cmd/orchestrator-parent/main.c`。移設の後は `cplat_ipc`。
- **放置した場合のリスク**: 期限の扱い (時間幅の検査の条件、0 の時間幅の扱いなど) が、libcplat と `cplat_ipc` で食い違うおそれがあります。

### 推奨される対応策

- **恒久対応案**: cplat に、待機の期限を扱う公開の API を設けるか、`cplat_ipc` に cplat の内部ヘッダーの利用を認めるかを、cplat の案件として判断します。
- **参考情報**: `app/cplat/prod/include_internal/cplat/base/wait_deadline.h`。

## BL-002 cplat に別のプロセスや接続相手のアカウントを取得する公開関数がない

### 概要と問題点

- **現状の事象**: 汎用 IPC は、接続相手のユーザーが自身と同じことを、OS の関数を直接呼んで確かめます。Windows は `prod/libsrc/process_orchestration/ipc/ipc_win_security.c` の `pos_ipc_win_verify_process_user` (143 行。PID からプロセスを開き、トークンのユーザーを比べる)、Linux は `ipc_transport_unix_linux.c` の 945 行から 955 行 (`SO_PEERCRED` の uid と `geteuid()` を比べる) です。cplat の公開のアカウントの関数 (`app/cplat/prod/include/cplat/account/account.h`) は、現在のプロセスのアカウントの取得と比較だけを持ち、PID を指定した取得と、ソケットの接続相手の取得がありません。
- **本来あるべき姿**: 別のプロセスや接続相手のアカウントを cplat の公開関数で取得でき、`cplat_ipc` が `cplat_account_id` の比較で確認できること。

### 経緯と見送り理由

- **摘出契機**: 前提検討時に見送り (検討用 Markdown の Q-024 の回答 B と補足。簡易 ADR の LADR-008)。
- **今回の見送り理由**: 公開関数の不足。cplat の公開 API の追加は、この案件の範囲を超えます。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響対象**: `ipc_win_security.c`、`ipc_transport_pipe_windows.c` (352 行)、`ipc_transport_unix_windows.c` (1133 行)、`ipc_transport_unix_linux.c`。移設の後は `cplat_ipc`。対策元の BL-004 (共通サービス空間) のアクセス権ポリシーの実装にも関係します。
- **放置した場合のリスク**: アカウントの取得と比較の処理が、libcplat と `cplat_ipc` に分かれて残ります。

### 推奨される対応策

- **恒久対応案**: cplat のアカウントの機能に、PID を指定した取得と、ソケットの接続相手の取得を追加するかを、cplat の案件として判断します。対策元の BL-004 の設計とあわせて検討します。
- **参考情報**: `261130-process-orchestration-sample-remaining-backlog-backlog.md` の BL-004。

## BL-003 cplat に所有者だけに許可するセキュリティ属性を作る公開関数がない

### 概要と問題点

- **現状の事象**: 汎用 IPC は、名前付きパイプと、Windows の Unix ドメイン ソケットのディレクトリを保護するために、所有者だけに許可するセキュリティ属性を、`prod/libsrc/process_orchestration/ipc/ipc_win_security.c` の `pos_ipc_win_make_owner_security` (90 行) で作ります。cplat の公開ヘッダーに、同じ目的の関数はありません。
- **本来あるべき姿**: Windows のセキュリティ属性の作成が cplat の公開関数として用意され、`cplat_ipc` がそれを使うこと。

### 経緯と見送り理由

- **摘出契機**: 前提検討時に見送り (検討用 Markdown の Q-024 の回答 B と補足。簡易 ADR の LADR-008)。
- **今回の見送り理由**: 公開関数の不足。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響対象**: `ipc_win_security.c`、`ipc_transport_pipe_windows.c` (1003 行)、`ipc_transport_unix_windows.c` (1351 行)。移設の後は `cplat_ipc`。
- **放置した場合のリスク**: Windows のセキュリティ記述子を扱う処理が、`cplat_ipc` の中だけに残ります。ほかの機能が同じ処理を必要とした場合に、重複します。

### 推奨される対応策

- **恒久対応案**: cplat の Win32 の機能またはアカウントの機能に、公開の関数として設けるかを、cplat の案件として判断します。
- **参考情報**: なし。

## BL-011 確保の失敗の注入を mock_cplat へ移す方式が決まらない (F6)

### 概要と問題点

- **現状の事象**: 最終仕様の F6 は、IPC の 6 つのソースの確保と解放の関数 (72 行) を `cplat_*` へ置き換え、確保の失敗を注入する 6 つのテストのディレクトリの注入先を `mock_cplat` へ移し、注入の値と確認の内容は変えないと定めています。次の 2 つの理由で、既存のテストをそのまま移せません。
    - 既存のテストは、testfw の `mock_libc` が渡す呼び出し元の関数名で注入先を選んでいます (`fail_nth_calloc(mock_stdlib, "pos_ipc_server_create", 2, record)` など)。`mock_cplat` の `cplat_calloc`、`cplat_malloc`、`cplat_free` は呼び出し元の情報を持ちません (`app/cplat/test/include/mock_cplat.h`)。注入先には、別のスレッドで動く static 関数 (`finish_header`、`accept_peer`、`pipe_win_reactor_wait`、`read_token_user`) も含まれます。
    - Linux では、`libcplat.so` の中の `cplat_calloc` などの呼び出しも、テストの `mock_cplat` を通ります (`objdump -R` で `R_X86_64_JUMP_SLOT` を確認)。cplat の内部の確保が順番に割り込み、何回目の確保かが OS で変わります (例: `pos_ipc_server_create` の slots の確保は、Windows で 2 回目、Linux で 4 回目)。
- **本来あるべき姿**: IPC のソースが確保に `cplat_*` を使い、確保の失敗の注入のテストが、両方の OS で同じ注入の値と確認の内容で動くこと。

### 経緯と見送り理由

- **摘出契機**: 2026-12-07 の作業 4.6 の着手時に、委譲先 (kiro-cli の claude-opus-5.5) が報告しました。製品のソースとテストは変更していません。
- **今回の見送り理由**: 注入先の選び方 (OS ごとに回数を変える、スレッドや確保の大きさで絞る、`mock_cplat` に呼び出し元の情報を加える、テストの inject に記録の仕組みを置く) と、「注入の値と確認の内容は変えない」(AC-14、AC-21) の読み方が、最終仕様から一意に決まりません。ユーザーの自走の指示のもとでは問い合わせずに残課題とし、F5 (作業 4.7) を現在の確保の関数のまま先に進めました。

### 影響範囲とリスク

- **影響対象**: `prod/libsrc/process_orchestration/ipc/` の 6 つのソース、確保の失敗を注入する 6 つのテストのディレクトリ、`app/cplat/test/include/mock_cplat.h`。
- **F5 への影響**: 作業 4.7 (F5) で、cplat の関数の失敗を起こさないと到達できない 14 分岐 (ipcServerTest 12、ipcClientTest 1、ipcTransportUnixLinuxTest 1) が残りました。入力や実際の OS の状態では失敗を起こせず、注入には `mock_cplat` が要ります。`mock_cplat` の導入はテストのリンクの構成を変え、この課題の注入先の判断と重なるため、テストも理由のコメントも書いていません。このため、受入条件 AC-13 (条件網羅) は満たしていません。
- **放置した場合のリスク**: IPC が cplat の確保の関数を使わない状態が続き、移設の段階 (`cplat_ipc`) で、置き換えとテストの書き直しをまとめて行うことになります。F5 で追加するテストのうち確保の失敗を注入するものも、置き換えの際に書き直しが要ります。

### 推奨される対応策

- **恒久対応案**: `mock_cplat` の確保の関数に、testfw の `mock_libc` と同じく呼び出し元の情報を渡す仕組みを加える (create-mock-cplat-mock スキル) か、注入先の選び方を確認項目として合意したうえで、F6 を実施します。移設の段階の最終仕様の検討 (作業 5.1) で併せて扱うのが自然です。

## BL-012 事前の条件で値が常に決まる製品のソースの条件

### 概要と問題点

- **現状の事象**: 作業 4.7 (F5) の条件網羅の調査で、事前の条件によって値が常に決まり、片方の分岐に到達できない条件が見つかりました。テストのファイルの末尾に、到達できない理由のコメントとして記録しています。
    - `prod/libsrc/process_orchestration/ipc/ipc_server.c`: `release_slot_locked` の 2 つの条件、`handle_accept_event` の `free_slot == NULL`、`worker_thread` の `stopping != 0`。
    - `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c`: Linux では `EAGAIN` と同じ値の `EWOULDBLOCK` との比較 4 か所と、`entry == NULL`。
- **本来あるべき姿**: 到達できない条件を製品のソースに残さず、条件網羅の対象の分岐がすべて意味を持つこと。

### 経緯と見送り理由

- **摘出契機**: 2026-12-07 の作業 4.7 で、委譲先 (kiro-cli の claude-opus-5.5) が報告しました。
- **今回の見送り理由**: 最終仕様の F5 の範囲はテストの追加で、製品のソースの整理を含みません。

### 影響範囲とリスク

- **影響対象**: 上記の 2 つのソース。
- **放置した場合のリスク**: 条件網羅の測定で、到達できない分岐が残り続けます。`EWOULDBLOCK` の比較は、`EAGAIN` と値が異なる OS への移植の際には意味を持つため、消すかどうかは移設の段階 (`cplat_ipc`) の方針と合わせて判断します。

### 推奨される対応策

- **恒久対応案**: 移設の段階で `cplat_ipc` へ移す際に、各条件を消すか、表明 (assert) に変えるか、移植性のために残すかを決めます。
