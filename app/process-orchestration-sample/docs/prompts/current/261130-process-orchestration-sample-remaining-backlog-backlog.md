<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-02 11:35:00 JST
最終更新エージェント: claude code (統括 c-modernization-kit-c6 から起動した担当サブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-design.md` (最終仕様)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。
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
| [BL-003](#bl-003-名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない) | 名前付きパイプのリアクターが受け付けの再開に失敗すると以後の接続を受け付けない | 作業中摘出 | 中 | 未着手 |
| [BL-004](#bl-004-共通サービス空間の実装と異ユーザーの実機検証) | 共通サービス空間の実装と異ユーザーの実機検証 | 見送り | 中 | 未着手 |
| [BL-005](#bl-005-cplat-への汎用-ipc-の統合) | cplat への汎用 IPC の統合 | 見送り | 中 | 未着手 |
| [BL-006](#bl-006-製品のソースに空行の規則の指摘が-11-件ある) | 製品のソースに空行の規則の指摘が 11 件ある | 作業中摘出 | 低 | 対策済み |
| [BL-007](#bl-007-テスト全体の-libs-が-cplat-のインポート-ライブラリを加えるため-windows-で-mock_cplat-を使うテストが個別に除く必要がある) | テスト全体の LIBS が cplat のインポート ライブラリを加えるため、Windows で mock_cplat を使うテストが個別に除く必要がある | 作業中摘出 | 低 | 未着手 |
| [BL-008](#bl-008-windows-の-af_unix-の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される) | Windows の AF_UNIX の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される | 作業中摘出 | 中 | 未着手 |
| [BL-009](#bl-009-新設した単体テストのディレクトリで対象のソースの条件網羅-c2-を満たしていない) | 新設した単体テストのディレクトリで、対象のソースの条件網羅 (C2) を満たしていない | 検討時見送り | 低 | 未着手 |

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
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響対象**: 名前付きパイプのサーバー (`ipc_transport_pipe_windows.c` の `pipe_win_reactor_wait`、`start_async_accept`)。
- **放置した場合のリスク**: 資源が一時的に不足した後、サーバーが新しい接続を受け付けなくなり、クライアントは `ERROR_PIPE_BUSY` の後に期限切れになります。サーバー側には失敗が記録されません。

### 推奨される対応策

- **恒久対応案**: リアクターに「受け付けが止まっている」状態を持たせ、`pipe_win_reactor_wait` の先頭で、受け付けが止まっていれば再開を試みます。再開の失敗は、`reactor_wait` の戻り値で I/O スレッドへ伝えます。
- **参考情報**: [CreateNamedPipeW](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createnamedpipew)。

## BL-004 共通サービス空間の実装と異ユーザーの実機検証

### 概要と問題点

- **現状の事象**: `POS_IPC_SCOPE_SYSTEM` は `CPLAT_ERR_UNSUPPORTED` を返します (`ipc_endpoint.c` の `pos_ipc_endpoint_resolve`)。`pos_ipc_server_options` に受信バッファーの合計の上限はありません。アクセス権ポリシーの `GROUP` と `AUTHENTICATED_USERS` は予約のままです。
- **本来あるべき姿**: daemon や Windows サービスと一般ユーザーのクライアントの間で、アクセス権ポリシーに従って通信できること。Linux の `SYSTEM` スコープのアドレス方式が、名前の先取りに耐えること。

### 経緯と見送り理由

- **摘出契機**: 対策元の課題の転記 (review-fix の BL-008、BL-001、BL-002。261127 の BL-001)。
- **今回の見送り理由**: [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) の回答 A で、別の案件に分けると決まりました。公開 API の変更と、両 OS の異ユーザーの実機検証を伴うためです。[Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) の回答 A で、`cplat` への統合より先に行うと決まりました。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響対象**: `ipc.h` の公開 API (`pos_ipc_server_options`、`pos_ipc_access_policy`)、`ipc_endpoint.c`、各トランスポートの `listener_open`、`app/service-sample` との組み合わせ。
- **放置した場合のリスク**: 異ユーザー間の通信を必要とする利用者が、この IPC 層を使えません。

### 推奨される対応策

- **恒久対応案**: 新しい案件で、アドレス方式、受信バッファーの合計の上限、アクセス権ポリシーの実装を Q&A で決め、`docs/verification-guide.md` の「将来フェーズ向け: 共通サービス空間 (POS_IPC_SCOPE_SYSTEM) の検証観点」に沿って実機で検証します。今回の案件で作る名前付きパイプの DACL のテストを、回帰の確認に使います。
- **参考情報**: `../past/261128-process-orchestration-sample-review-fix-backlog.md` の BL-001、BL-002、BL-008。

## BL-005 cplat への汎用 IPC の統合

### 概要と問題点

- **現状の事象**: 汎用 IPC 層 (`pos_ipc_*`) は、process-orchestration-sample の中にだけあります。`app/cplat` に IPC の機能はありません (`cplat/net` は TCP と UDP だけ)。
- **本来あるべき姿**: 汎用 IPC 層が `cplat` の公開 API になり、機能仕様、`mock_cplat`、`exportTest`、`api-cheatsheet.md` がそろうこと。

### 経緯と見送り理由

- **摘出契機**: 対策元の課題の転記 (review-fix の BL-009 の後半。261127 の BL-002 の後半)。
- **今回の見送り理由**: [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) の回答 A で、別の案件に分けると決まりました。[Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) の回答 A で、共通サービス空間の案件の後に行うと決まりました。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響対象**: `app/cplat` の公開 API と機能仕様、`mock_cplat`、この app の移行。
- **放置した場合のリスク**: 他の app が同じ IPC を使えず、個別に実装することになります。

### 推奨される対応策

- **恒久対応案**: 共通サービス空間の案件で確定した API を、`cplat` へ移します。今回の案件で作るメモリ確保の失敗のテストは、確保の関数を `cplat_malloc` 系へ移す場合も、mock の差し替え先を変えて使えます。
- **参考情報**: `../past/261128-process-orchestration-sample-review-fix-backlog.md` の BL-009。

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

### 影響範囲とリスク

- **影響対象**: Windows で `mock_cplat` をリンクするこの app のテスト (現在は `ipcTransportPipeWindowsTest` だけ)。
- **放置した場合のリスク**: mock_cplat を使うテストを増やすたびに、同じ除外と `ADD_SRCS` の列挙が要ります。除外を忘れると、mock の期待が満たされずテストが失敗します (誤って合格することはありません)。

### 推奨される対応策

- **恒久対応案**: `test/makepart.mk` の `LIBS += process_orchestration cplat` を、製品のライブラリを使うテストのディレクトリ (またはその親) の `makepart.mk` へ移すか、`mock_process_orchestration` を設ける構成を検討します。
- **参考情報**: `app/porter/test/makepart.mk`、`app/struct-meta/test/src/structMetaIndexFailureTest/makepart.mk`。

## BL-008 Windows の AF_UNIX の接続相手の確認が使えない版では既定のトランスポートの接続がすべて拒否される

### 概要と問題点

- **現状の事象**: `ipc_transport_unix_windows.c` の `verify_peer_user` は、`SIO_AF_UNIX_GETPEERPID` (Microsoft の公式文書に記載のない値) の `WSAIoctl` が失敗すると、安全側に倒して `CPLAT_ERR_PERMISSION_DENIED` を返し、接続を拒否します。この IOCTL を持たない Windows の版では、既定のトランスポート (`AF_UNIX`) の接続が、クライアントとサーバーの両側ですべて拒否されます。その場合、利用者は名前付きパイプを明示的に指定する必要があります。
- **本来あるべき姿**: 対応する Windows の版の範囲が分かっていること。範囲の外の版での動作 (拒否の理由が分かる案内、または名前付きパイプへの誘導) が、文書またはエラーの詳細で利用者に分かること。

### 経緯と見送り理由

- **摘出契機**: U8 の実装の後の統括の確認 (2026-12-02)。確認済みの版は、Windows 10.0.26300 (26H2) だけです。
- **今回の見送り理由**: ほかの版の実機がなく、この案件の範囲 (U7 の調査は 1 つの環境) を超えるためです。既定は [Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) の回答 A で `AF_UNIX` のままと決まりました。

### 影響範囲とリスク

- **影響対象**: Windows で `POS_IPC_BACKEND_DEFAULT` または `POS_IPC_BACKEND_AF_UNIX` を使う、すべてのクライアントとサーバー。
- **放置した場合のリスク**: IOCTL を持たない版で、IPC の接続がすべて `CPLAT_ERR_PERMISSION_DENIED` で失敗し、原因が分かりにくくなります。保護が弱まる方向の誤りではありません。

### 推奨される対応策

- **恒久対応案**: 対応する Windows の版の範囲を、実機または公開情報で確かめます。範囲の外の版の扱いとして、`docs/verification-guide.md` への案内の記載、`cplat_error` の詳細へ IOCTL の失敗であることを残すこと、または起動時の判定で名前付きパイプを既定にすることを検討します。
- **参考情報**: [WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676)、`docs/verification-guide.md` の「Windows の AF_UNIX の接続相手の確認」。

## BL-009 新設した単体テストのディレクトリで、対象のソースの条件網羅 (C2) を満たしていない

### 概要と問題点

- **現状の事象**: U2、U3a、U5、U6 で新設または分割した単体テストのディレクトリ (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`) は、確保の失敗の経路と、この案件で変更した分岐だけを対象にしています。対象のソース全体の条件網羅 (C2) は満たしていません。
- **本来あるべき姿**: [テスト方法](../../../../../framework/testfw/docs/how-to-test.md) の規範に沿い、対象のソースごとのテストのディレクトリで、未到達の条件がないこと。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の作成 (2026-11-30)。最終仕様の「対象外」に、残る未到達の条件をこの一覧に記録すると定めました。
- **今回の見送り理由**: この案件の目的は、確保の失敗の検証とリアクターの破棄の修正であり、ソース全体の網羅は範囲の外とする最終仕様が承認されたためです (2026-12-02)。

### 影響範囲とリスク

- **影響対象**: 上記の 7 つのテストのディレクトリと、その対象の IPC 層のソース。
- **放置した場合のリスク**: 統合テスト (`ipcUnitTest`、`orchestrationE2ETest`) だけが通る経路の誤りを、単体テストで検出できません。

### 推奨される対応策

- **恒久対応案**: カバレッジの結果 (`results/` の cobertura) で未到達の条件を洗い出し、ソースごとに単体テストを加えます。
- **参考情報**: 最終仕様 (`261130-process-orchestration-sample-remaining-backlog-design.md`) の「対象外」。
