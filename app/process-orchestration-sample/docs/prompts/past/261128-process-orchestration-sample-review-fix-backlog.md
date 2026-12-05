<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-02 11:30:00 JST
最終更新エージェント: claude code (統括 c-modernization-kit-c6 から起動した担当サブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261128-process-orchestration-sample-review-fix-overview.md` (全体管理文書)、`261128-process-orchestration-sample-review-fix-design.md` (最終仕様)、`261128-process-orchestration-sample-review-fix-discussion.md` (検討用 Markdown)、`261128-process-orchestration-sample-review-fix-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。BL-001、BL-002、BL-003、BL-007、BL-008、BL-009、BL-010 の継続案件 `261130-process-orchestration-sample-remaining-backlog`: `../current/261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`../current/261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`../current/261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)、`../current/261130-process-orchestration-sample-remaining-backlog-backlog.md` (残課題一覧)。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。対策元 `261127-process-orchestration-sample-backlog.md` の BL-001 と BL-002 は、この文書の BL-008 と BL-009 へ転記済みです。名前付きパイプの保護を直接確かめるテストの要否は、この文書の BL-010 です。
-->

# 261128 プロセス サンプル レビュー修正 残課題一覧

ファイル名: `261128-process-orchestration-sample-review-fix-backlog.md`

## 案件の識別

案件名: `261128-process-orchestration-sample-review-fix`  
作成日: `2026-11-29`  
整理状態: 整理済み

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録したものです。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理しています。当該作業中に解消した問題や、仕様・制約として容認した問題点は整理時に除外しています。後続の継続作業でこの文書の残課題を対策する場合は、このファイルや記載を削除せず、継続作業の開始時から進行に応じて各項目の状態および経緯と対処を随時更新します。また、フェーズ分けした対策で未対処の項目がある場合は、最新作業の backlog にも転記します。各項目はチケット管理システム (GitHub Issues、Jira など) への起票にそのまま利用できる詳細度・具体性で記載されています。

整理時に除外した項目 (欠番): 旧 BL-004 (起動確認で子の PID を照合できない。LADR-029 と LADR-030 で対処)、旧 BL-005 (static 関数の前方宣言の Doxygen。LADR-032 で対処)、旧 BL-006 (Windows の AF_UNIX のパス長超過の結果コード。LADR-031 で対処)。

対策元 `261127-process-orchestration-sample-backlog.md` の BL-001 と BL-002 は、この文書の BL-008 と BL-009 へ転記しました。対策元の状態は「次フェーズへ転記」です。2026-11-29 に、名前付きパイプの保護を直接確かめるテストの要否の評価を BL-010 として追記しました。対策元の BL-003 〜 BL-019 の状態は、同日に更新しました。BL-014 のうち、メモリ確保の失敗を注入する単体テストの要否の評価は、2026-11-30 に [`261130-process-orchestration-sample-backlog.md` の BL-001](../current/261130-process-orchestration-sample-backlog.md) へ移管しました。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| [BL-001](#bl-001-linux-の-system-スコープのアドレス方式の決定) | Linux の SYSTEM スコープのアドレス方式の決定 | 検討時見送り | 中 | 移管済 (../current/261130-process-orchestration-sample-remaining-backlog-backlog.md の BL-004)。それまでの状態: 次フェーズへ転記 |
| [BL-002](#bl-002-system-スコープでの受信バッファーの合計上限) | SYSTEM スコープでの受信バッファーの合計上限 | 検討時見送り | 低 | 移管済 (../current/261130-process-orchestration-sample-remaining-backlog-backlog.md の BL-004)。それまでの状態: 次フェーズへ転記 |
| [BL-003](#bl-003-windows-の-af_unix-で接続相手を確かめる手段の調査) | Windows の AF_UNIX で接続相手を確かめる手段の調査 | 検討時見送り | 低 | 対策済み |
| [BL-007](#bl-007-サーバー停止時に名前付きパイプの取り消し待ちの接続が解放されない) | サーバー停止時に名前付きパイプの取り消し待ちの接続が解放されない | 作業中摘出 | 低 | 対策済み |
| [BL-008](#bl-008-共通サービス空間の異ユーザー権限と実機検証) | 共通サービス空間の異ユーザー権限と実機検証 | 過去 backlog からの転記 | 中 | 移管済 (../current/261130-process-orchestration-sample-remaining-backlog-backlog.md の BL-004)。それまでの状態: 次フェーズへ転記 |
| [BL-009](#bl-009-windows-の性能比較と-cplat-への-ipc-統合) | Windows の性能比較と cplat への IPC 統合 | 過去 backlog からの転記 | 中 | 前半は対策済み、後半は移管済 (../current/261130-process-orchestration-sample-remaining-backlog-backlog.md の BL-005)。それまでの状態: 前半は対策済み、後半は次フェーズへ転記 |
| [BL-010](#bl-010-名前付きパイプの保護-daclリモート接続の拒否作成ユーザーの確認-を直接確かめるテストの要否の評価) | 名前付きパイプの保護 (DACL、リモート接続の拒否、作成ユーザーの確認) を直接確かめるテストの要否の評価 | 検討時見送り | 中 | 対策済み |

## BL-001 Linux の SYSTEM スコープのアドレス方式の決定

### 概要と問題点

- **現状の事象**: Linux の USER と CUSTOM スコープは抽象名前空間の `AF_UNIX` にする決定をしましたが、SYSTEM スコープは `CPLAT_ERR_UNSUPPORTED` を返す未実装のままです。抽象名前空間はファイルの権限が効かないため、一般ユーザーが system サービスより先に同じ名前を `bind` して、サービスの起動を妨害できます。
- **本来あるべき姿**: 異なるユーザー間 (root のサービスと一般ユーザーの CLI など) で、起動の妨害に耐えて通信できること。

### 経緯と見送り理由

- **摘出契機**: 簡易 ADR の LADR-023 の検討 (Q-025、Q-033)。
- **今回の見送り理由**: SYSTEM スコープの実装は、対策元の BL-001 (異ユーザー権限の適用。この文書の [BL-008](#bl-008-共通サービス空間の異ユーザー権限と実機検証)) の範囲で、今回の対象外です。
- **継続作業での経緯と対処**: 2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-11-30 の Q-001 と Q-002 の回答 A (継続案件の LADR-004) で、共通サービス空間は別案件とし、この案件の範囲外にしました。継続案件の残課題一覧 `../current/261130-process-orchestration-sample-remaining-backlog-backlog.md` の BL-004 へ転記しました (2026-12-02、状態: 次フェーズへ転記)。

### 影響範囲とリスク

- **影響対象**: `ipc_endpoint.c` の SYSTEM スコープの解決、Linux のトランスポート。
- **放置した場合のリスク**: 抽象名前空間を SYSTEM スコープへ流用すると、サービス全体が起動を妨害されます。

### 推奨される対応策

- **恒久対応案**: [BL-008](#bl-008-共通サービス空間の異ユーザー権限と実機検証) の実装時に、ファイルのソケット (`/run` 配下のディレクトリの権限) と、抽象名前空間と `SO_PEERCRED` の uid と gid による判定を比較して決めます。
- **参考情報**: Q-025、Q-033、LADR-023、対策元 `261127-process-orchestration-sample-backlog.md` の BL-001、この文書の BL-008。

## BL-002 SYSTEM スコープでの受信バッファーの合計上限

### 概要と問題点

- **現状の事象**: 受信を I/O スレッドで組み立てる構造で、合計の受信バイト数の上限を設けていません。最悪値は `max_connections` × `max_payload_size` (既定で 128 MiB) です。
- **本来あるべき姿**: 接続できる主体が同じユーザーに限られない SYSTEM スコープでは、合計の上限があること。

### 経緯と見送り理由

- **摘出契機**: LADR-027 の検討 (Q-041)。
- **今回の見送り理由**: USER スコープでは同じユーザーのプロセスだけが接続でき、影響が本人に限られるため。
- **継続作業での経緯と対処**: 2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-11-30 の Q-001 と Q-002 の回答 A (継続案件の LADR-004) で、共通サービス空間は別案件とし、この案件の範囲外にしました。継続案件の残課題一覧 `../current/261130-process-orchestration-sample-remaining-backlog-backlog.md` の BL-004 へ転記しました (2026-12-02、状態: 次フェーズへ転記)。

### 影響範囲とリスク

- **影響対象**: `pos_ipc_server_config` (公開 API の構造体)、受信バッファーの確保。
- **放置した場合のリスク**: SYSTEM スコープの実装後、他のユーザーによるメモリ消費の攻撃を受けます。

### 推奨される対応策

- **恒久対応案**: サーバーの設定に合計の受信バイト数の上限 (`max_inflight_bytes` など) を加え、超える場合は新しい接続の受信を始めずに閉じます。
- **参考情報**: Q-041、LADR-027、この文書の [BL-008](#bl-008-共通サービス空間の異ユーザー権限と実機検証)。

## BL-003 Windows の AF_UNIX で接続相手を確かめる手段の調査

### 概要と問題点

- **現状の事象**: Windows の `AF_UNIX` のクライアントは、サーバーの作成ユーザーを確かめません。保護はディレクトリの ACL に依存します。接続相手のプロセス ID を返す `SIO_AF_UNIX_GETPEERPID` は、公式の Win32 リファレンスに専用の説明が見つからず、実機で未確認です。
- **本来あるべき姿**: Linux の `SO_PEERCRED` に相当する、接続相手の確認の手段が、公式の文書と実機で確認できること。

### 経緯と見送り理由

- **摘出契機**: LADR-024 の検討 (Q-036)。
- **今回の見送り理由**: 実機で未確認の API を既定の経路へ入れると、検証の往復が増えるため。ディレクトリの ACL で名前の先取りは防げます。
- **継続作業での経緯と対処**: 2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-12-02 に最終仕様 (`../current/261130-process-orchestration-sample-remaining-backlog-design.md`) がユーザーに承認され、実機の調査 (作業の単位 U7) と、使える場合の両側の SID の照合 (U8) で対策します (状態: 対応中)。2026-12-02 の Windows の実機の調査で、`SIO_AF_UNIX_GETPEERPID` が使えると判定し (Windows 10.0.26300、SDK 10.0.26100.0)、`ipc_transport_unix_windows.c` の `verify_peer_user` でクライアントとサーバーの両側の SID を照合しました。調査の結果は `docs/verification-guide.md` の「Windows の AF_UNIX の接続相手の確認」に記録しました (状態: 対策済み)。この IOCTL を持たない版での扱いは、継続案件の残課題一覧の BL-008 に記録しました。

### 影響範囲とリスク

- **影響対象**: `ipc_transport_unix_windows.c`。
- **放置した場合のリスク**: ディレクトリの権限が保証されない場合 (CUSTOM スコープで他のユーザーが書き込める場所を指定した場合) に、他のユーザーのサーバーへ接続します。

### 推奨される対応策

- **恒久対応案**: Windows の実機で `SIO_AF_UNIX_GETPEERPID` の動作を確認し、PID からプロセスのトークンのユーザーの SID を照合する処理を追加します。
- **参考情報**: Q-036、Q-037、LADR-024、[WSL の課題 #9455](https://github.com/microsoft/WSL/issues/9455)。

## BL-007 サーバー停止時に名前付きパイプの取り消し待ちの接続が解放されない

### 概要と問題点

- **現状の事象**: 名前付きパイプの接続を閉じるとき、IOCP に投入した読み込みの完了通知が届いていない場合は、解放をリアクターへ任せます (解放後の参照である対策元 BL-004 の対策)。サーバーの停止では、接続を閉じた直後にリアクター (IOCP) を破棄するため、取り消した読み込みの完了通知を受け取らずに終わり、その接続の領域 (数十バイト) が解放されません。
- **本来あるべき姿**: サーバーの停止で、取り消した読み込みの完了通知を受け取ってから接続を解放すること。

### 経緯と見送り理由

- **摘出契機**: 実装作業中 (WBS 4.3.6、対策元 BL-004 の対処)。
- **今回の見送り理由**: 停止 1 回あたりの接続の数だけの小さなリークで、解放後の参照は起きないため。Windows で検証できない状態で、停止の手順を複雑にしないため。
- **継続作業での経緯と対処**: 2026-11-29 の Windows の検証では、このリークを直す変更は入っていません。2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-12-02 に最終仕様 (`../current/261130-process-orchestration-sample-remaining-backlog-design.md`) がユーザーに承認され、トランスポートの `reactor_drain` の操作とサーバーの停止の手順の変更 (作業の単位 U3a、U3b) で対策します (状態: 対応中)。2026-12-02 に、`reactor_drain` で取り消した入出力の完了通知を受け取ってから接続とリアクターを解放するよう変更し、Windows の `ipcTransportPipeWindowsTest` と Linux と Windows の `ipcServerTest` で確かめました (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: `ipc_transport_pipe_windows.c` の `pipe_win_reactor_destroy`。
- **放置した場合のリスク**: サーバーの起動と停止を何度も繰り返すプロセスで、メモリの使用量がわずかに増えます。

### 推奨される対応策

- **恒久対応案**: `pipe_win_reactor_destroy` で、閉じ中の接続の完了通知を `GetQueuedCompletionStatus` で期限付きで受け取ってから IOCP を閉じます。
- **参考情報**: 対策元 `261127-process-orchestration-sample-backlog.md` の BL-004、最終仕様の「Windows の入出力の完了待ち」。

## BL-008 共通サービス空間の異ユーザー権限と実機検証

### 概要と問題点

- **現状の事象**: 公開 API は `POS_IPC_SCOPE_SYSTEM` とアクセス権ポリシーを備えますが、実装と自動テストは同一ユーザー空間 (`USER`) とテスト用の任意空間 (`CUSTOM`) に限られ、`SYSTEM` スコープの呼び出しは `CPLAT_ERR_UNSUPPORTED` を返します。
- **本来あるべき姿**: Linux の root やサービス ユーザーで起動する daemon (`/run` 配下の共通ディレクトリ、グループ所有、`SO_PEERCRED` による認可) と、Windows のサービス (`SYSTEM` アカウント、`%ProgramData%` 配下の NTFS ACL、または名前付きパイプの DACL) に対して、一般ユーザーのプロセスから安全に同期 IPC で接続し、応答を取得できること。

### 経緯と見送り理由

- **摘出契機**: 対策元 `261127-process-orchestration-sample-backlog.md` の BL-001。前提検討時の見送り (対策元の Q-005、Q-015)。
- **今回の見送り理由**: 元の案件で次フェーズとした課題であり、今回の案件の対象外です (最終仕様の「対象外」)。アドレス方式の細部はこの文書の [BL-001](#bl-001-linux-の-system-スコープのアドレス方式の決定)、受信バッファーの合計上限は [BL-002](#bl-002-system-スコープでの受信バッファーの合計上限) に分けて記録しています。
- **継続作業での経緯と対処**: この案件では検討の対象にせず、整理時にこの文書へ転記しました。対策元の状態は「次フェーズへ転記」で、転記先はこの文書の BL-008 です。2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-11-30 の Q-001 と Q-002 の回答 A (継続案件の LADR-004) で、共通サービス空間は別案件とし、この案件の範囲外にしました。継続案件の残課題一覧 `../current/261130-process-orchestration-sample-remaining-backlog-backlog.md` の BL-004 へ転記しました (2026-12-02、状態: 次フェーズへ転記)。

### 影響範囲とリスク

- **影響対象**: `ipc_endpoint`、`ipc_transport_*`、および将来 `app/cplat` へ移す汎用 IPC 層。
- **放置した場合のリスク**: Windows のサービスや systemd の daemon として親プロセスを常駐させたとき、一般ユーザーからの制御が接続できません。

### 推奨される対応策

- **恒久対応案**: `POS_IPC_SCOPE_SYSTEM` のパス解決、Linux の権限と `SO_PEERCRED` の検証、Windows の親ディレクトリの ACL (`AF_UNIX`) とパイプの DACL (`named_pipe`) を実装し、`app/service-sample` と組み合わせた異ユーザーの実機検証を別案件で行います。アドレス方式は [BL-001](#bl-001-linux-の-system-スコープのアドレス方式の決定)、受信の合計上限は [BL-002](#bl-002-system-スコープでの受信バッファーの合計上限) と合わせて決めます。
- **参考情報**: 対策元 `261127-process-orchestration-sample-backlog.md` の BL-001、対策元の LADR-013、この文書の BL-001 と BL-002。

## BL-009 Windows の性能比較と cplat への IPC 統合

### 概要と問題点

- **現状の事象**: この PoC は `app/cplat` を拡張せず、独立したサンプル app (`app/process-orchestration-sample`) として実装しています。Linux (WSL) では、Windows ネイティブの `AF_UNIX` と名前付きパイプの実測の性能比較を直接実行できません。
- **本来あるべき姿**: Windows の実機で `orchestrator-bench` を使い、`AF_UNIX` と名前付きパイプの単発と持続接続のレイテンシおよびスループットを比較し、既定のトランスポートを確定したうえで、汎用 IPC 層を `app/cplat` の正式機能 (機能仕様、`mock_cplat`、`exportTest`、`api-cheatsheet.md` を含む) として統合すること。

### 経緯と見送り理由

- **摘出契機**: 対策元 `261127-process-orchestration-sample-backlog.md` の BL-002。前提検討時の見送り (対策元の Q-003、Q-012、Q-014)。
- **今回の見送り理由**: 元の案件で、まず独立 app として技術実証し、`cplat` への統合は検証完了後の別案件とする方針にしたためです。今回の案件の対象外です (最終仕様の「対象外」)。
- **継続作業での経緯と対処**: 今回の Windows の検証は、レビュー指摘の対処のビルドとテストであり、性能比較と `cplat` への統合は行っていません。整理時にこの文書へ転記しました。対策元の状態は「次フェーズへ転記」で、転記先はこの文書の BL-009 です。2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-12-02 に最終仕様 (`../current/261130-process-orchestration-sample-remaining-backlog-design.md`) がユーザーに承認され、前半の Windows の性能比較と既定のトランスポートの確定 (作業の単位 U9、U10) を対策します (状態: 対応中)。後半の `cplat` への統合は別案件とし、継続案件の残課題一覧の BL-005 へ転記します。2026-12-02 に Windows で計測し、結果が条件で分かれたため、継続案件の Q-012 の回答 A (LADR-012) で Windows の既定を `AF_UNIX` のままとし、`docs/verification-guide.md` に計測の結果と判定の理由を記録しました (前半の状態: 対策済み)。後半の `cplat` への統合は、継続案件の残課題一覧の BL-005 へ転記しました (後半の状態: 次フェーズへ転記)。

### 影響範囲とリスク

- **影響対象**: `app/cplat` (IPC の機能の追加)、`app/process-orchestration-sample` (統合後の移行)。
- **放置した場合のリスク**: 汎用 IPC の機能がサンプル app の中に残り、他の app から再利用できません。

### 推奨される対応策

- **恒久対応案**: Windows の実機で `orchestrator-bench` の計測結果を集め、既定のトランスポートを確定します。[BL-008](#bl-008-共通サービス空間の異ユーザー権限と実機検証) の共通空間の対応と合わせて、`app/cplat` への正式な統合の案件を行います。
- **参考情報**: 対策元 `261127-process-orchestration-sample-backlog.md` の BL-002、対策元の LADR-010 と LADR-012。

## BL-010 名前付きパイプの保護 (DACL、リモート接続の拒否、作成ユーザーの確認) を直接確かめるテストの要否の評価

### 概要と問題点

- **現状の事象**: 名前付きパイプの保護 (作成ユーザーと LocalSystem に限る DACL、リモート接続の拒否、クライアントによるサーバーの作成ユーザーの確認) を、その 3 点として直接確かめるテストが `test/` にありません。名前付きパイプのバックエンドの 11 件は、保護を設定する実装を通って合格しています。
- **本来あるべき姿**: この直接テストが必要かを評価し、不要と判断すれば確認項目を削除し、必要と判断すればテストを作ること。

### 経緯と見送り理由

- **摘出契機**: 作業 WBS 4.6 の要注意 (2026-11-29)。最終仕様の再現テストの表は、対策元 BL-009 について、DACL、リモート接続の拒否、サーバーの作成ユーザーの確認を Windows で確かめるとしています。
- **今回の見送り理由**: 2026-11-29 の対話で、ユーザー (Tetsuo Honda) が、評価を行い、不要であれば削除する認識であり、一旦 backlog にして、テストをすぐには作らないと決めたためです (LADR-033)。
- **継続作業での経緯と対処**: 2026-11-30 に、継続案件 `261130-process-orchestration-sample-remaining-backlog` (全体管理文書 `../current/261130-process-orchestration-sample-remaining-backlog-overview.md`) で検討を始めました (状態: 検討中)。2026-12-02 に最終仕様 (`../current/261130-process-orchestration-sample-remaining-backlog-design.md`) がユーザーに承認され、名前付きパイプの保護の 3 つのテスト (作業の単位 U4) で対策します (状態: 対応中)。2026-12-02 に、`ipcTransportPipeWindowsProtectionTest` の 3 つのテスト (DACL、`PIPE_REJECT_REMOTE_CLIENTS`、サーバーの作成ユーザーの確認) を加え、DACL のテストが SDDL の誤りを検出することを確かめました (状態: 対策済み)。

### 影響範囲とリスク

- **影響対象**: `ipc_transport_pipe_windows.c` と `ipc_win_security.c` の名前付きパイプの保護、および `test/` のテスト。
- **放置した場合のリスク**: 保護の実装が変わっても、DACL、リモート接続の拒否、作成ユーザーの確認のずれを、テストが直接は検出しません。

### 推奨される対応策

- **恒久対応案**: まず要否を評価します。不要と判断すれば、この直接テストを作る確認項目を削除します。必要と判断すれば、名前付きパイプの DACL、リモート接続の拒否、作成ユーザーの確認を直接確かめるテストを作ります。
- **参考情報**: LADR-033、LADR-006、LADR-021、最終仕様の「Windows の名前付きパイプ」と再現テストの表、対策元 `261127-process-orchestration-sample-backlog.md` の BL-009。
