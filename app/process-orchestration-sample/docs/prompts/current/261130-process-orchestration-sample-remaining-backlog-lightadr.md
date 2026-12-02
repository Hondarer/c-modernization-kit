<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-01 19:08:00 JST
最終更新エージェント: claude code (指揮役の Claude Code から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 プロセス サンプル残課題対策 簡易 ADR

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-案件の名前と置き場所と検討の対象) | 案件の名前と置き場所と検討の対象 | 2026-11-30 | ユーザーの指示 (2026-11-30) |
| [LADR-002](#ladr-002-推奨は互換性より正しい最終形を優先する) | 推奨は互換性より正しい最終形を優先する | 2026-11-30 | ユーザーの指示 (2026-11-30) |
| [LADR-003](#ladr-003-フェーズ-1-で書き込む文書と禁止する操作) | フェーズ 1 で書き込む文書と禁止する操作 | 2026-11-30 | ユーザーの指示 (2026-11-30) |
| [LADR-004](#ladr-004-今回の範囲と別案件の順序) | 今回の範囲と別案件の順序 | 2026-12-01 | [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲)、[Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序)、[Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) |
| [LADR-005](#ladr-005-名前付きパイプのリアクターの破棄と待つ期限) | 名前付きパイプのリアクターの破棄と待つ期限 | 2026-11-30 | [Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方)、[Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限) |
| [LADR-006](#ladr-006-名前付きパイプの保護を直接確かめるテスト) | 名前付きパイプの保護を直接確かめるテスト | 2026-11-30 | [Q-005](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-005-名前付きパイプの保護を直接確かめるテストの要否) |
| [LADR-007](#ladr-007-メモリ確保の失敗のテスト) | メモリ確保の失敗のテスト | 2026-11-30 | [Q-006](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-006-メモリ確保の失敗のテストの要否と時期)、[Q-007](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-007-メモリ確保の失敗のテストの範囲) |
| [LADR-008](#ladr-008-windows-の-af_unix-の接続相手の確認) | Windows の AF_UNIX の接続相手の確認 | 2026-11-30 | [Q-008](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-008-windows-の-af_unix-の接続相手の確認の扱い) |
| [LADR-009](#ladr-009-windows-の既定のトランスポートの決め方) | Windows の既定のトランスポートの決め方 | 2026-11-30 | [Q-009](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-009-windows-の既定のトランスポートを決める基準) |
| [LADR-010](#ladr-010-過去の課題-id-の参照の整理) | 過去の課題 ID の参照の整理 | 2026-11-30 | [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) |
| [LADR-011](#ladr-011-既存の空行の規則の指摘の修正) | 既存の空行の規則の指摘の修正 | 2026-12-01 | [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) |

## LADR-001 案件の名前と置き場所と検討の対象

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

review-fix の案件の完了後に、process-orchestration-sample の残課題が、3 つの残課題一覧に分かれて残りました。これらを対策する継続案件の名前、文書の置き場所、検討の対象を決める必要がありました。

### 得られた事実

- review-fix の案件は、2026-11-30 に第 3 ゲートで承認され、文書は `app/process-orchestration-sample/docs/prompts/past/` へ移りました (ユーザーの指示、2026-11-30)。
- Windows 側の修正 1 〜 3 は取り込み済みで、修正 4 と 5 は cplat の NULL_DEVICE の修正で不要になり、取り込んでいません (ユーザーの指示、2026-11-30)。
- `261127-process-orchestration-sample-backlog.md` で「次フェーズへ転記」の課題は BL-001 と BL-002 で、転記先は review-fix の BL-008 と BL-009 です (同文書の「残課題一覧」)。

### 決定

- 案件名は `261130-process-orchestration-sample-remaining-backlog` とし、文書は `app/process-orchestration-sample/docs/prompts/current/` に置きます。
- 検討の対象は、`261130-process-orchestration-sample-backlog.md` の BL-001、`261128-process-orchestration-sample-review-fix-backlog.md` の BL-001、BL-002、BL-003、BL-007、BL-008、BL-009、BL-010、`261127-process-orchestration-sample-backlog.md` で次フェーズへ転記済みの BL-001 と BL-002 です。
- 各課題の現状は、コードと文書で確かめてから論点にします。
- 最初の質問で、今回の案件で扱う範囲 (対象にする課題と、次に回す課題) をユーザーに問います。cplat への汎用 IPC の統合 (review-fix の BL-009) を別の案件に分ける案を、選択肢に入れます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:58 | ユーザーの指示 (Tetsuo Honda、Claude Code の対話) | 「process-orchestration-sample の残課題の案件を開始して検討しましょう」 | cplat への汎用 IPC の統合は規模が大きいので、別の案件に分ける案も選択肢に入れる | 新規に決定 |

## LADR-002 推奨は互換性より正しい最終形を優先する

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

各質問の推奨案を選ぶ基準を決める必要がありました。この app は製造中の PoC です。

### 得られた事実

- この app は、将来の cplat 統合を見据えた汎用同期要求応答 IPC 層と、プロセスとりまとめサンプルの PoC 実装です (`app/process-orchestration-sample/AGENTS.md`)。

### 決定

- 推奨案は、互換性より正しい最終形を優先して選びます。
- 先送りを推奨するのは、今やる価値がない場合に限ります。
- 推奨には根拠を書きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:58 | ユーザーの指示 (Tetsuo Honda、Claude Code の対話) | 製造中の PoC なので、互換性より正しい最終形を推奨する | 先送りは、今やる価値がない場合に限る。推奨には根拠を書く | 新規に決定 |

## LADR-003 フェーズ 1 で書き込む文書と禁止する操作

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

フェーズ 1 で作成・変更してよい文書と、行ってはならない操作を決める必要がありました。`app/cplat` と `app/porter` などには、別のセッションの未コミットの変更が多数あります。

### 得られた事実

- 2026-11-30 時点で、`app/cplat` のワーク ツリーに 272 件の未コミットの変更があります (`git status --short` の行数)。

### 決定

- 作成するのは、この案件の全体管理文書、検討用 Markdown、簡易 ADR、残課題一覧だけです。
- 対象の残課題の元の文書 (`261130-process-orchestration-sample-backlog.md` と、past の 2 つの残課題一覧) には、継続作業の開始の記録と下流文書のパスだけを追記します。
- Git の書き込み操作、`make` の実行、ソースの変更をしません。`app/cplat` と `app/porter` などには触れません。
- Markdown は `framework/docsfw/bin/text_style_jp.py` を `--dry-run`、`--in-place` の順に実行します。
- フェーズ 1 では、ユーザーの回答の受付の項目を `← **CURRENT**` にして止めます。
- フェーズ 2 (最終仕様の作成) で書き込むのは、この案件の文書 (`261130-process-orchestration-sample-remaining-backlog-*.md`) だけです。最終仕様を作成し、第 2 ゲート (最終仕様の承認) で止めます。対策元の 3 つの残課題一覧への状態の反映は、書き込みが許された段階で行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 07:58 | ユーザーの指示 (Tetsuo Honda、Claude Code の対話) | フェーズ 1 (情報収集、Q&A の作成、初期の簡易 ADR、残課題一覧、全体管理文書の作成) まで進める | app/cplat と app/porter などには、別のセッションの未コミットの変更が多数あるので触れない | 新規に決定 |
| 2026-11-30 20:05 | 指揮役の Claude Code からの依頼 (版 1 の回答の検証と最終仕様の作成) | 書き込みは `261130-process-orchestration-sample-remaining-backlog-*.md` だけ。Git の書き込み操作、`make` の実行、サブエージェントの起動をしない | 別のセッション (現在時刻の型の見直し) の未コミットの変更には触れない | 決定を補足 (フェーズ 2 の書き込み範囲を追加) |

## LADR-004 今回の範囲と別案件の順序

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

対象の残課題には、小規模な修正と評価から、公開 API と異ユーザーの実機検証を伴う大規模な作業までが含まれます。今回の案件で扱う範囲と、別の案件に分ける作業の順序を決める必要がありました。

### 得られた事実

- `SYSTEM` スコープは `CPLAT_ERR_UNSUPPORTED` を返します (`ipc_endpoint.c` の `pos_ipc_endpoint_resolve`)。
- `app/cplat` に IPC の機能はありません (`cplat/net` は TCP と UDP だけ)。
- `verification-guide.md` の性能の記録の表は、すべて `-` のままです。

### 決定

- 今回の範囲は、次の 7 件です。
    - 名前付きパイプのリアクターの破棄の修正 (review-fix BL-007 と、受け付けの OVERLAPPED を完了の前に解放する新しい指摘)
    - 名前付きパイプの保護を直接確かめるテスト (review-fix BL-010)
    - メモリ確保の失敗のテスト (261130 BL-001)
    - Windows の `AF_UNIX` の接続相手の確認 (review-fix BL-003)
    - Windows の性能の計測と既定のトランスポートの確定 (review-fix BL-009 の前半)
    - 過去の課題 ID の参照の整理
    - 製品のソースにすでにある、空行の規則の指摘 11 件の修正 ([LADR-011](#ladr-011-既存の空行の規則の指摘の修正))
- 共通サービス空間 (review-fix BL-008、BL-001、BL-002) と、`cplat` への統合 (review-fix BL-009 の後半) は、それぞれ別の案件にします。
- 別の案件は、共通サービス空間を先に、`cplat` への統合を後に行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) | A: 小規模な 6 件を今回扱い、共通サービス空間と `cplat` への統合は別の案件に分ける | なし | 新規に決定 |
| 2026-11-30 19:52 | [Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) | A: 共通サービス空間の案件を先に、`cplat` への統合の案件を後に行う | なし | 決定を補足 (別案件の順序) |
| 2026-12-01 19:01 | [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) | A: 既存の空行の規則の指摘 11 件を、この案件で直す | なし | 今回の範囲に、空行の規則の指摘 11 件の修正を追加 (6 件から 7 件へ) |

## LADR-005 名前付きパイプのリアクターの破棄と待つ期限

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

名前付きパイプのリアクターの破棄 (`pipe_win_reactor_destroy`) は、取り消した受け付けの完了を待たずに、受け付けの OVERLAPPED を含む領域を解放します。また、閉じている途中の接続は、完了通知を受け取る前にリアクターが終わるため解放されません。直し方と、完了を待つ期限を決める必要がありました。

### 得られた事実

- `CancelIoEx` は取り消しを要求するだけで、完了を待ちません。取り消した入出力が完了するまで、その OVERLAPPED を解放または再利用してはなりません ([CancelIoEx](https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func))。
- `pos_ipc_server_stop` は、スレッドの終了を期限まで待ち、間に合わなければ `CPLAT_ERR_TIMEOUT` を返して、再度の停止を受け付けます。`close_all_connections` の中で `started` を 0 にします (`ipc_server.c`)。

### 決定

- 受け付けと、閉じている途中のすべての接続について、取り消した入出力の完了通知を受け取ってから、領域を解放し IOCP を閉じます。
- 待つ期限は、`pos_ipc_server_stop` の期限の残りです。間に合わなければ、領域を解放せずに `CPLAT_ERR_TIMEOUT` を返し、再度の停止で続きを待てるようにします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方) | A: 受け付けと閉じている途中の接続の完了通知を受け取ってから解放する | なし | 新規に決定 |
| 2026-11-30 19:52 | [Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限) | A: 停止の期限の残りを使い、間に合わなければ解放せずに `CPLAT_ERR_TIMEOUT` を返す | なし | 決定を補足 (期限) |

## LADR-006 名前付きパイプの保護を直接確かめるテスト

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

名前付きパイプの保護 (DACL、リモート接続の拒否、サーバーの作成ユーザーの確認) は、誤っても動作の異常として表に出ません。保護の内容を直接確かめるテストを作るかを決める必要がありました。

### 得られた事実

- 名前付きパイプの Windows 向けテストは、`TimedOutReadWaitsForCancelledIoBeforeReturning` の 1 件だけです。
- testfw の `mock_windows.h` に、`GetNamedPipeServerProcessId` の mock はありません。パイプは `cplat` の `CreateNamedPipeU` で作り、`mock_cplat` に `CreateNamedPipeU` の mock があります。

### 決定

- 3 点を直接確かめるテストを、今回の案件で作ります。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-005](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-005-名前付きパイプの保護を直接確かめるテストの要否) | A: 必要と判断し、今回の案件で 3 点を直接確かめるテストを作る | なし | 新規に決定 |

## LADR-007 メモリ確保の失敗のテスト

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

IPC 層のメモリ確保は 28 か所あり、失敗の経路を単体テストで確かめていません。テストを作るか、いつ作るか、どの確保を対象にするかを決める必要がありました。

### 得られた事実

- 確保の呼び出しは、`ipc_server.c` 7、`ipc_transport_unix_linux.c` 7、`ipc_transport_unix_windows.c` 7、`ipc_transport_pipe_windows.c` 4、`ipc_client.c`、`ipc_win_security.c`、`orchestrator_client.c` 各 1 の 28 か所です。
- testfw の `mock_malloc` と `mock_calloc` は、呼び出し元のファイル、行、関数名を受け取ります (`framework/testfw/include/mock_stdlib.h`)。
- `pos_ipc_win_verify_process_user` は、トークンのユーザー情報の確保の失敗を `CPLAT_ERR_PERMISSION_DENIED` として返します (`ipc_win_security.c`)。

### 決定

- メモリ確保の失敗のテストを、今回の案件で作ります。
- 28 か所すべてを対象にし、各確保を 1 か所ずつ失敗させて、結果コードと、確保済みの資源の解放を確かめます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-006](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-006-メモリ確保の失敗のテストの要否と時期) | A: 必要と判断し、今回の案件で作る | なし | 新規に決定 |
| 2026-11-30 19:52 | [Q-007](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-007-メモリ確保の失敗のテストの範囲) | A: 28 か所すべてを、1 か所ずつ失敗させて確かめる | なし | 決定を補足 (範囲) |

## LADR-008 Windows の AF_UNIX の接続相手の確認

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

Windows の `AF_UNIX` は、クライアントとサーバーのどちらも接続相手を確かめず、保護はソケットを置くディレクトリの ACL だけです。接続相手の PID を得る `SIO_AF_UNIX_GETPEERPID` の扱いを決める必要がありました。

### 得られた事実

- `SIO_AF_UNIX_GETPEERPID` は、Microsoft Learn の Winsock の IOCTL の一覧に記載がありません (2026-11-30 に確認)。
- MinGW-w64 の `afunix.h` は、`SIO_AF_UNIX_GETPEERPID` を `_WSAIOR(IOC_VENDOR, 256)` と定義しています。
- 戻りの長さが設定されない不具合の報告があります ([WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676))。

### 決定

- Windows の実機で `SIO_AF_UNIX_GETPEERPID` の動作を確かめます。
- 使える場合は、クライアントとサーバーの両方で、接続相手のユーザーの SID を確かめる処理を実装します。
- 使えない場合は、結果を記録して review-fix BL-003 を閉じます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-008](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-008-windows-の-af_unix-の接続相手の確認の扱い) | A: 実機で確かめ、使える場合は両側で SID を確かめる処理を実装し、使えない場合は記録して閉じる | なし | 新規に決定 |

## LADR-009 Windows の既定のトランスポートの決め方

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

Windows の既定のトランスポート (`POS_IPC_BACKEND_DEFAULT`) は `AF_UNIX` で、性能の計測はまだ行っていません。2 つのトランスポートは、性能のほかに保護の内容も違います。既定を決める基準を決める必要がありました。

### 得られた事実

- 名前付きパイプは、DACL、リモート接続の拒否、クライアントによるサーバーの作成ユーザーの確認があります。
- Windows の `AF_UNIX` の保護は、ディレクトリの ACL だけです。

### 決定

- 保護の水準を先に比べ、接続相手を確かめられるトランスポートを既定にします。
- 両方が確かめられる場合は、計測の結果 (持続接続の p50 とスループット) で決めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-009](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-009-windows-の既定のトランスポートを決める基準) | A: 保護の水準を先に比べ、両方が確かめられる場合は計測の結果で決める | なし | 新規に決定 |

## LADR-010 過去の課題 ID の参照の整理

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

テストのコメントと検証手順書が、過去の案件の課題 ID を文書名なしで参照しています。課題 ID は残課題一覧ごとに番号が重なり、残課題一覧は削除される場合があります。参照の扱いを決める必要がありました。

### 得られた事実

- 課題 ID を参照するテストには、すべて要件コメント (`// pos-req: id=...; uuid=...`) があります (`ipcUnitTest.cc`、`ipcTransportPipeWindowsTest.cc`、`orchestrationE2ETest.cc`)。
- `docs/verification-guide.md` は、`BL-001` と `BL-002` を参照しています。

### 決定

- 課題 ID の参照を消します。対応する機能仕様の ID がある場合は、その ID に置き換えます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:52 | [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) | A: 課題 ID の参照を消し、機能仕様の ID がある場合は置き換える | なし | 新規に決定 |

## LADR-011 既存の空行の規則の指摘の修正

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

最終仕様は、製品のソースを変えた単位の受入条件に、空行の規則の検査 (`check_c_blank_lines.py`) を使います。Windows 側の変更を取り込んだ後のソースには、この案件の変更とは関係のない指摘がすでにあります。この指摘をこの案件で直すか、受入条件を件数の比較のままにするかを決める必要がありました。

### 得られた事実

- `python3 app/general/bin/check_c_blank_lines.py app/process-orchestration-sample/prod` は、11 件の指摘を出します (ルート `d9201f97`、2026-12-01 の 15:30 と 19:05 に実行)。内訳は、`ipc/ipc_deadline.c` 2 件、`ipc/ipc_server.c` 3 件、`ipc/ipc_transport_pipe_windows.c` 1 件、`ipc/ipc_transport_unix_linux.c` 1 件、`ipc/ipc_transport_unix_windows.c` 1 件、`src/cmd/orchestrator-parent/main.c` 3 件です。種類は、`after-block` 6 件、`final-return` 3 件、`before-block` 2 件です。
- 11 件は、時刻の型の移行のコミット (`109c99a4`) で入った行です。
- 11 件のうち 6 件は、この案件で変更する 4 つのファイルにあります。5 件は、この案件のほかの作業では変更しない 2 つのファイル (`ipc_deadline.c`、`orchestrator-parent/main.c`) にあります。
- セッションの一時ディレクトリへ複製した `prod/` で `--fix` を実行すると、6 つのファイルに空行が合計 11 行入り、ほかの行は変わりません。修正の後の検査は 0 件で、6 つのファイルに `clang-format --dry-run --Werror` と `check_c_doxygen_marker.py` の指摘はありません (2026-12-01 19:05 に確認)。
- `clang-format`、`check_c_topdown.py`、`check_c_doxygen_marker.py` は、現在のソースで指摘を出しません (2026-12-01 15:30 の前提の再確認)。

### 決定

- 11 件を、この案件で直します。
- 最終仕様の作業の単位の先頭に、11 件を `check_c_blank_lines.py --fix` で直す単位を加えます。対象には、`ipc_deadline.c` と `orchestrator-parent/main.c` を含みます。
- 以後の単位の受入条件は、空行の規則の検査の「指摘が 0 件」にします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 19:01 | [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) | A: この案件で直す。作業の単位の先頭に `--fix` で直す単位を加え、以後の受入条件を「指摘が 0 件」にする | なし | 新規に決定 |

## LADR-012 Windows の既定のトランスポート

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

U7 で `SIO_AF_UNIX_GETPEERPID` が使えると判定し、U8 で Windows の `AF_UNIX` に接続相手のユーザーの確認を実装したため、2 つのトランスポートの保護の水準は同じです。最終仕様の決定の規則 ([LADR-009](#ladr-009-windows-の既定のトランスポートの決め方) の基準) は、計測の 3 条件のすべてで持続接続の p50 が小さく、かつスループットが大きいトランスポートを既定にします。計測の結果が条件で分かれたため、規則では決まりませんでした。

### 得られた事実

- 計測の環境: Windows 10.0.26300.10075、Xeon Gold 6254、127.7 GiB、Release 構成。各条件を 3 回実行し、スループットが中央値の回を採用 (2026-12-02、Windows 側の Claude Code)。
- 持続接続の p50 とスループット: 256 [byte] の 1 接続は `AF_UNIX` 74.30 [us]、11572.6 [req/s] に対し名前付きパイプ 82.80 [us]、10724.7 [req/s]。256 [byte] の 4 並列は `AF_UNIX` 193.70 [us]、19734.0 [req/s] に対し名前付きパイプ 179.30 [us]、20026.7 [req/s]。64 [KiB] の 1 接続は `AF_UNIX` 98.60 [us]、8193.5 [req/s] に対し名前付きパイプ 136.30 [us]、6877.0 [req/s]。
- 単発接続では、名前付きパイプが 3 条件のすべてで p50 が小さくなりました。

### 決定

- Windows の既定のトランスポートは、`AF_UNIX` のままにします。コードと機能仕様は変更しません。
- 計測の結果と判定の理由を、`docs/verification-guide.md` に記録します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-02 10:50 | [Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) | A: `AF_UNIX` を既定のままにする | なし | 新規に決定 |
