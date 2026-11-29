<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-11-29 22:59:00 JST
最終更新エージェント: grok / セッション ID: 01a22791-0695-71a3-aa8b-f75885b2898f
稼働 OS: Linux (WSL)
上流文書: `261128-process-orchestration-sample-review-fix-overview.md` (全体管理文書)、`261128-process-orchestration-sample-review-fix-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
下流文書: `261128-process-orchestration-sample-review-fix-design.md` (最終仕様)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従います。Q を解決済みにしたら、その回答が既存の決定の対象に該当するかを確認し、該当する決定の「決定」を書き換えて「経緯」に追記するか、新しい決定を追加します。
-->

# process-orchestration-sample のレビュー指摘の対処 簡易 ADR

ファイル名: `261128-process-orchestration-sample-review-fix-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-レビュー指摘の残課題を継続案件として対策する) | レビュー指摘の残課題を継続案件として対策する | 2026-11-28 | 対話での指示 |
| [LADR-002](#ladr-002-タイムアウト指定を呼び出し全体の期限とする) | タイムアウト指定を呼び出し全体の期限とする | 2026-11-28 | [Q-006](261128-process-orchestration-sample-review-fix-discussion.md#q-006-タイムアウト指定の意味) |
| [LADR-003](#ladr-003-起動中と停止中の子への操作を拒否する) | 起動中と停止中の子への操作を拒否する | 2026-11-28 | [Q-008](261128-process-orchestration-sample-review-fix-discussion.md#q-008-起動中または停止中の子への操作の扱い) |
| [LADR-004](#ladr-004-親が要求していない子の正常終了を-exited-と記録する) | 親が要求していない子の正常終了を EXITED と記録する | 2026-11-28 | [Q-009](261128-process-orchestration-sample-review-fix-discussion.md#q-009-子の正常終了の記録方法) |
| [LADR-005](#ladr-005-代替配置先のディレクトリの検証に失敗したら権限エラーで失敗する) | 代替配置先のディレクトリの検証に失敗したら権限エラーで失敗する | 2026-11-29 | [Q-011](261128-process-orchestration-sample-review-fix-discussion.md#q-011-代替配置先の検証に失敗した場合の扱い) |
| [LADR-006](#ladr-006-名前付きパイプの接続を作成ユーザーと-localsystem-に限定する) | 名前付きパイプの接続を作成ユーザーと LocalSystem に限定する | 2026-11-28 | [Q-012](261128-process-orchestration-sample-review-fix-discussion.md#q-012-名前付きパイプに接続を許可するアカウント) |
| [LADR-007](#ladr-007-空行の不足を修正ツールで直してから残りを手作業で直す) | 空行の不足を修正ツールで直してから残りを手作業で直す | 2026-11-28 | [Q-014](261128-process-orchestration-sample-review-fix-discussion.md#q-014-空行の規範の修正方法) |
| [LADR-008](#ladr-008-要件-id-の参照を今回追加または変更するテストに付ける) | 要件 ID の参照を今回追加または変更するテストに付ける | 2026-11-28 | [Q-015](261128-process-orchestration-sample-review-fix-discussion.md#q-015-要件-id-の参照コメントを付けるか) |
| [LADR-009](#ladr-009-文字列コピーが収まらない場合はエラーにする) | 文字列コピーが収まらない場合はエラーにする | 2026-11-28 | [Q-016](261128-process-orchestration-sample-review-fix-discussion.md#q-016-文字列コピーが収まらない場合の扱い) |
| [LADR-010](#ladr-010-不具合ごとに両-os-の再現テストを追加する) | 不具合ごとに両 OS の再現テストを追加する | 2026-11-29 | [Q-017](261128-process-orchestration-sample-review-fix-discussion.md#q-017-不具合ごとの再現テストの追加方針) |
| [LADR-011](#ladr-011-対処内容を理想の最終形の観点で見直す) | 対処内容を理想の最終形の観点で見直す | 2026-11-28 | 対話での指示 |
| [LADR-012](#ladr-012-bl-003-bl-019-の全件を今回の案件で対策する) | BL-003 〜 BL-019 の全件を今回の案件で対策する | 2026-11-29 | [Q-001](261128-process-orchestration-sample-review-fix-discussion.md#q-001-今回の案件で対策する残課題の範囲)、[Q-018](261128-process-orchestration-sample-review-fix-discussion.md#q-018-受信途中の接続がワーカーを占有する問題-bl-016-を今回対策するか)、[Q-019](261128-process-orchestration-sample-review-fix-discussion.md#q-019-os-api-の-mock-bl-014-を今回整備するか) |
| [LADR-013](#ladr-013-受信を-io-スレッドで組み立てそろったフレームだけをワーカーへ渡す) | 受信を I/O スレッドで組み立て、そろったフレームだけをワーカーへ渡す | 2026-11-29 | [Q-018](261128-process-orchestration-sample-review-fix-discussion.md#q-018-受信途中の接続がワーカーを占有する問題-bl-016-を今回対策するか) |
| [LADR-014](#ladr-014-os-api-の-mock-を今回整備し-bl-005-を確定的なテストにする) | OS API の mock を今回整備し、BL-005 を確定的なテストにする | 2026-11-29 | [Q-019](261128-process-orchestration-sample-review-fix-discussion.md#q-019-os-api-の-mock-bl-014-を今回整備するか) |
| [LADR-015](#ladr-015-持続接続は失敗後に閉じ次の呼び出しで接続し直す) | 持続接続は失敗後に閉じ、次の呼び出しで接続し直す | 2026-11-29 | [Q-003](261128-process-orchestration-sample-review-fix-discussion.md#q-003-持続接続で送受信に失敗した後の扱い)、[Q-004](261128-process-orchestration-sample-review-fix-discussion.md#q-004-破損した持続接続で返す結果コード)、[Q-020](261128-process-orchestration-sample-review-fix-discussion.md#q-020-持続接続で失敗した後の扱い) |
| [LADR-016](#ladr-016-プロトコルの版-2-は-32-バイトのヘッダーと-64-ビットの要求番号にする) | プロトコルの版 2 は 32 バイトのヘッダーと 64 ビットの要求番号にする | 2026-11-29 | [Q-005](261128-process-orchestration-sample-review-fix-discussion.md#q-005-要求と応答の照合方法)、[Q-021](261128-process-orchestration-sample-review-fix-discussion.md#q-021-プロトコルの版-2-のヘッダー構成) |
| [LADR-017](#ladr-017-検証に失敗した接続は閉じ版の不一致は応答で知らせる) | 検証に失敗した接続は閉じ、版の不一致は応答で知らせる | 2026-11-29 | [Q-022](261128-process-orchestration-sample-review-fix-discussion.md#q-022-不正なフレームを受信した場合の扱い) |
| [LADR-018](#ladr-018-ipc-層の結果と処理側の結果を区別して返す) | IPC 層の結果と処理側の結果を区別して返す | 2026-11-29 | [Q-023](261128-process-orchestration-sample-review-fix-discussion.md#q-023-ipc-層の結果と処理側の結果の区別) |
| [LADR-019](#ladr-019-windows-のファイル操作は-cplat-の既存-api-で実装する) | Windows のファイル操作は cplat の既存 API で実装する | 2026-11-29 | [Q-002](261128-process-orchestration-sample-review-fix-discussion.md#q-002-windows-のファイル操作の置き換え方法)、[Q-028](261128-process-orchestration-sample-review-fix-discussion.md#q-028-windows-のファイル操作の実装方法) |
| [LADR-020](#ladr-020-windows-の既定のバックエンドは-af_unix-のままとする) | Windows の既定のバックエンドは AF_UNIX のままとする | 2026-11-29 | [Q-026](261128-process-orchestration-sample-review-fix-discussion.md#q-026-windows-の既定のバックエンド) |
| [LADR-021](#ladr-021-名前付きパイプのクライアントはサーバーの作成ユーザーを確かめる) | 名前付きパイプのクライアントはサーバーの作成ユーザーを確かめる | 2026-11-29 | [Q-030](261128-process-orchestration-sample-review-fix-discussion.md#q-030-名前付きパイプのクライアントがサーバーの作成ユーザーを確かめるか) |
| [LADR-022](#ladr-022-サーバー停止は期限付きとし期限後も継続できるようにする) | サーバー停止は期限付きとし、期限後も継続できるようにする | 2026-11-29 | [Q-007](261128-process-orchestration-sample-review-fix-discussion.md#q-007-サーバー停止の期限を過ぎた場合の扱い)、[Q-024](261128-process-orchestration-sample-review-fix-discussion.md#q-024-サーバー停止-api-の期限の引数)、[Q-031](261128-process-orchestration-sample-review-fix-discussion.md#q-031-サーバー停止が期限を過ぎた後の扱い)、[Q-032](261128-process-orchestration-sample-review-fix-discussion.md#q-032-サーバー停止の期限の値) |
| [LADR-023](#ladr-023-linux-の-user-と-custom-スコープは抽象名前空間の-af_unix-を使う) | Linux の USER と CUSTOM スコープは抽象名前空間の AF_UNIX を使う | 2026-11-29 | [Q-010](261128-process-orchestration-sample-review-fix-discussion.md#q-010-同じ宛先のサーバーの二重起動を防ぐ方式)、[Q-025](261128-process-orchestration-sample-review-fix-discussion.md#q-025-linux-の-af_unix-のアドレス方式)、[Q-033](261128-process-orchestration-sample-review-fix-discussion.md#q-033-linux-の-system-スコープのアドレス方式を今決めるか)、[Q-035](261128-process-orchestration-sample-review-fix-discussion.md#q-035-抽象アドレスの長さが上限を超える場合の扱い) |
| [LADR-024](#ladr-024-windows-の-af_unix-の保護はディレクトリの-acl-に依存する) | Windows の AF_UNIX の保護はディレクトリの ACL に依存する | 2026-11-29 | [Q-036](261128-process-orchestration-sample-review-fix-discussion.md#q-036-windows-の-af_unix-でサーバーの作成ユーザーを確かめるか)、[Q-037](261128-process-orchestration-sample-review-fix-discussion.md#q-037-windows-の-af_unix-のディレクトリの権限の扱い) |
| [LADR-025](#ladr-025-同じ宛先のサーバーの二重起動を-os-の機能で防ぐ) | 同じ宛先のサーバーの二重起動を OS の機能で防ぐ | 2026-11-29 | [Q-010](261128-process-orchestration-sample-review-fix-discussion.md#q-010-同じ宛先のサーバーの二重起動を防ぐ方式)、[Q-027](261128-process-orchestration-sample-review-fix-discussion.md#q-027-windows-の-af_unix-バックエンドの二重起動の防止方式)、[Q-038](261128-process-orchestration-sample-review-fix-discussion.md#q-038-名前付きミューテックスの名前の先取りへの対応) |
| [LADR-026](#ladr-026-windows-での検証は-claude-code-のセッション間通信で進める) | Windows での検証は Claude Code のセッション間通信で進める | 2026-11-29 | [Q-013](261128-process-orchestration-sample-review-fix-discussion.md#q-013-windows-での検証の実施方法)、[Q-029](261128-process-orchestration-sample-review-fix-discussion.md#q-029-windows-側へ修正を渡す方法)、[Q-039](261128-process-orchestration-sample-review-fix-discussion.md#q-039-windows-側へ複製するファイルの範囲)、[Q-040](261128-process-orchestration-sample-review-fix-discussion.md#q-040-windows-側の-claude-code-との調停手段) |
| [LADR-027](#ladr-027-受信バッファーの合計のメモリ上限は設けない) | 受信バッファーの合計のメモリ上限は設けない | 2026-11-29 | [Q-041](261128-process-orchestration-sample-review-fix-discussion.md#q-041-受信バッファーのメモリ上限) |
| [LADR-028](#ladr-028-root-と-localsystem-の扱いの違いは差を明記する) | root と LocalSystem の扱いの違いは差を明記する | 2026-11-29 | [Q-034](261128-process-orchestration-sample-review-fix-discussion.md#q-034-linux-の-root-と-windows-の-localsystem-の扱いの違い) |
| [LADR-029](#ladr-029-cplat-の子プロセスの起動を直し子の-pid-を取得する関数を追加する) | cplat の子プロセスの起動を直し、子の PID を取得する関数を追加する | 2026-11-29 | 対話での指示 |
| [LADR-030](#ladr-030-起動確認で子の-pid-を照合する) | 起動確認で子の PID を照合する | 2026-11-29 | 対話での指示 |
| [LADR-031](#ladr-031-af_unix-のアドレス長の超過を両-os-で引数不正にそろえる) | AF_UNIX のアドレス長の超過を両 OS で引数不正にそろえる | 2026-11-29 | 対話での指示 |
| [LADR-032](#ladr-032-static-関数の前方宣言に原則-doxygen-コメントを付ける) | static 関数の前方宣言に原則 Doxygen コメントを付ける | 2026-11-29 | 対話での指示 |
| [LADR-033](#ladr-033-名前付きパイプの保護を直接確かめるテストは要否を評価してから作る) | 名前付きパイプの保護を直接確かめるテストは要否を評価してから作る | 2026-11-29 | 対話での指示 |

## LADR-001 レビュー指摘の残課題を継続案件として対策する

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`app/process-orchestration-sample` の成果物のレビューで、不具合と規範との差を残課題 BL-003 〜 BL-019 として `261127-process-orchestration-sample-backlog.md` に追加しました。元の案件は第 3 ゲートを通過して完了しているため、これらの対策の進め方を決める必要がありました。

### 得られた事実

- 元の案件の全体管理文書 `261127-process-orchestration-sample-overview.md` は、作業 WBS がすべて完了 (✅) です。
- 残課題 BL-003 〜 BL-019 は、2026-11-27 の Claude Code (Opus) によるレビューで追加したもので、状態はすべて「未着手」でした。

### 決定

残課題 BL-003 〜 BL-019 の対策を、元の案件とは別の継続案件 `261128-process-orchestration-sample-review-fix` として、agree-before-implement の手順で進めます。対象とする課題の範囲は Q&A で決めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 05:56 | 対話での指示 (Tetsuo Honda) | 「対処計画を進めて」 | なし | 新規に決定 |

## LADR-002 タイムアウト指定を呼び出し全体の期限とする

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`pos_ipc_call` と `pos_ipc_client_call` は、接続、ヘッダーの送信、ペイロードの送信、ヘッダーの受信、ペイロードの受信のそれぞれで `timeout_ms` から期限を計り直すため、指定値の最大 5 倍待ちます (BL-011)。

### 得られた事実

- 公開ヘッダー `ipc.h` は `timeout_ms` を「タイムアウト [ms]」「送受信タイムアウト [ms]」と説明し、段階ごとか全体かを明記していません。
- Linux と Windows の `AF_UNIX` バックエンドの待機関数 (`wait_fd_ready`、`wait_socket_ready`) は、期限の時刻 (`deadline_ms`) を受け取る形になっています。
- `orchestrator-parent` の `stop_child` は、停止要求の送信と終了待ちのそれぞれに `child_stop_timeout_ms` を使います。

### 決定

`timeout_ms` は、関数の呼び出しから戻るまで全体の期限とします。呼び出しの開始時に期限 (単調時計の時刻) を 1 回だけ計算し、内部のトランスポートの送受信には期限を渡します。持続接続で接続し直す場合は、接続し直す時間も同じ期限に含めます。`orchestrator-parent` の子の停止も、停止要求と終了待ちを合わせた 1 つの期限とします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-006](261128-process-orchestration-sample-review-fix-discussion.md#q-006-タイムアウト指定の意味) | A: 呼び出し全体の期限とし、内部の送受信に期限を渡す。`stop_child` も 1 つの期限にする | なし | 新規に決定 |

## LADR-003 起動中と停止中の子への操作を拒否する

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`orchestrator-parent` の `child-stop` は、`STARTING` の子を `STOPPED` に書き換えて成功を返すため、停止したはずの子が動き続け、続く `child-start` で管理外の子が残ります (BL-006)。

### 得られた事実

- `start_child` は状態を `STARTING` にしてロックを外し、子の起動と起動確認を行います。この間は `slot->proc` が `NULL` です。
- `child-start` は、`STARTING` と `STOPPING` の子に対して `CPLAT_ERR_BUSY` を返します。

### 決定

`child-start` と `child-stop` は、状態が `STARTING` または `STOPPING` の子に対して `CPLAT_ERR_BUSY` を返し、呼び出し側が再試行します。起動確認では、応答した子のプロセス ID を、起動したプロセスのプロセス ID と照合します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-008](261128-process-orchestration-sample-review-fix-discussion.md#q-008-起動中または停止中の子への操作の扱い) | A: `child-stop` も `STARTING` と `STOPPING` の子に `CPLAT_ERR_BUSY` を返す | なし | 新規に決定。プロセス ID の照合は対策元の BL-006 の対応策による |

## LADR-004 親が要求していない子の正常終了を EXITED と記録する

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`reap_exited_children_locked` は、親が要求していない子の終了を、終了コードに関係なく `CRASHED` と記録します (BL-017)。

### 得られた事実

- 子の状態 `pos_child_state` (`orchestrator.h`) は、`STOPPED`、`STARTING`、`RUNNING`、`STOPPING`、`CRASHED` の 5 つです。
- 状態は IPC のペイロードで数値として送られ、`pos_orch_decode_status` が範囲を確認します。

### 決定

`pos_child_state` に状態 `EXITED` を追加し、親が要求していない終了のうち終了コードが 0 の場合に記録します。それ以外の終了コードと異常終了は `CRASHED` と記録します。`pos_orch_decode_status` の範囲確認と機能仕様を合わせて更新します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-009](261128-process-orchestration-sample-review-fix-discussion.md#q-009-子の正常終了の記録方法) | B: 新しい状態 `EXITED` を追加する | なし | 新規に決定 |

## LADR-005 代替配置先のディレクトリの検証に失敗したら権限エラーで失敗する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

Linux で `XDG_RUNTIME_DIR` がない場合の配置先 `/tmp/pos-u<uid>` は、他のユーザーが先に作れますが、既存のディレクトリの所有者と権限を確認していません (BL-008)。

### 得られた事実

- `create_single_dir` (`ipc_endpoint.c`) は、既存のディレクトリであれば所有者も権限も確認しません。
- 配置先はクライアントとサーバーが同じ規則で計算するため、別の名前へ逃がすことはできません。

### 決定

Linux はディレクトリを使わなくなるため ([LADR-023](#ladr-023-linux-の-user-と-custom-スコープは抽象名前空間の-af_unix-を使う))、この決定の適用対象はありません。Windows の `AF_UNIX` のディレクトリは、所有者の検証を行いません ([LADR-024](#ladr-024-windows-の-af_unix-の保護はディレクトリの-acl-に依存する))。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-011](261128-process-orchestration-sample-review-fix-discussion.md#q-011-代替配置先の検証に失敗した場合の扱い) | A: 権限エラーで失敗し、権限を自動では直さない | なし | 新規に決定 |
| 2026-11-29 09:55 以前 | [Q-025](261128-process-orchestration-sample-review-fix-discussion.md#q-025-linux-の-af_unix-のアドレス方式) の回答、[Q-037](261128-process-orchestration-sample-review-fix-discussion.md#q-037-windows-の-af_unix-のディレクトリの権限の扱い) の回答 (2026-11-29 10:59 以前) | Q-025: A: 抽象名前空間にする。Q-037: A: 継承に任せる | なし | Linux のディレクトリがなくなったため、決定を適用対象なしに書き換え。Windows は所有者を検証しない |

## LADR-006 名前付きパイプの接続を作成ユーザーと LocalSystem に限定する

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`POS_IPC_ACCESS_CURRENT_USER` の名前付きパイプは、セキュリティ記述子を指定していないため、既定の権限 (Everyone と匿名アカウントに読み取りを許可) で作られます (BL-009)。

### 得られた事実

- `CreateNamedPipe` の説明では、`lpSecurityAttributes` が NULL の場合の既定の ACL は、LocalSystem、Administrators、作成者に完全な制御を、Everyone と匿名アカウントに読み取りを許可します ([CreateNamedPipeA](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createnamedpipea))。
- 公開ヘッダーは `POS_IPC_ACCESS_CURRENT_USER` を「作成ユーザーのみ許可」と説明しています。

### 決定

`POS_IPC_ACCESS_CURRENT_USER` の名前付きパイプには、作成ユーザーと LocalSystem だけに接続を許可する DACL (SDDL `D:P(A;;GA;;;<作成ユーザーの SID>)(A;;GA;;;SY)`) を設定します。あわせて、`PIPE_REJECT_REMOTE_CLIENTS` でリモートからの接続を拒否し、クライアントは `SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION` で偽装レベルを識別に制限します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-012](261128-process-orchestration-sample-review-fix-discussion.md#q-012-名前付きパイプに接続を許可するアカウント) | A: 作成ユーザーと LocalSystem に許可する | なし | 新規に決定 |

## LADR-007 空行の不足を修正ツールで直してから残りを手作業で直す

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`check_c_blank_lines.py` が、この app の `prod/` と `test/src/` で約 500 件の空行の不足を検出しています (BL-013)。

### 得られた事実

- `app/general/docs/coding-guideline.md` は、`check_c_blank_lines.py` の `--fix` で自動修正の対象となる箇所に空行を挿入できると説明しています。

### 決定

`check_c_blank_lines.py --fix` で自動修正し、差分を確認してから、自動修正の対象外の箇所を手作業で直します。修正後に `clang-format` の確認と、ビルドとテストを行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-014](261128-process-orchestration-sample-review-fix-discussion.md#q-014-空行の規範の修正方法) | A: `--fix` で自動修正し、残りを手作業で直す | なし | 新規に決定 |

## LADR-008 要件 ID の参照を今回追加または変更するテストに付ける

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

この app の機能仕様の要件 36 件に対して、ソースとテストからの参照が 0 件です (BL-013)。

### 得られた事実

- `app/general/docs/functional-spec-guideline.md` は、下流成果物から要件 ID を参照できるとしており、参照を必須としていません。

### 決定

今回の修正で追加または変更するテストにだけ、確認する要件の参照 (`pos-req`) を付けます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-015](261128-process-orchestration-sample-review-fix-discussion.md#q-015-要件-id-の参照コメントを付けるか) | A: 今回追加または変更するテストにだけ参照を付ける | なし | 新規に決定 |

## LADR-009 文字列コピーが収まらない場合はエラーにする

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

`strncpy` は MSVC で警告 C4996 になり、収まらない場合に黙って切り詰めます (BL-019)。

### 得られた事実

- cplat の `cplat_strcpy(dest, dest_size, src)` (`cplat/crt/string.h`) は、収まらない場合にエラーを返します。
- `orchestrator-parent` の `--instance` と `--base-dir` は利用者の入力で、コピー先の大きさを超える可能性があります。

### 決定

`strncpy` を `cplat_strcpy` に置き換え、収まらない場合はエラーにします。`orchestrator-parent` では、引数が長すぎることを表示して終了コード 2 で終了します。Linux 向けのソースの `strncpy` も同じ方針でそろえます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-016](261128-process-orchestration-sample-review-fix-discussion.md#q-016-文字列コピーが収まらない場合の扱い) | A: `cplat_strcpy` に置き換え、収まらない場合はエラーにする | なし | 新規に決定。Linux 向けのソースの扱いは対策元の BL-019 の対応策による |

## LADR-010 不具合ごとに両 OS の再現テストを追加する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

既存のテストは、BL-003 や BL-006 などの不具合を確認していなかったため、検出できませんでした。

### 得られた事実

- Linux で再現できる不具合は BL-003、BL-006、BL-008、BL-010、BL-011、BL-012、BL-017、BL-019 です。Windows でだけ再現できる不具合は BL-004、BL-005、BL-009 です。
- BL-005 は期限を過ぎるタイミングに依存します。

### 決定

Linux で再現できる不具合と Windows でだけ再現できる不具合のそれぞれに、再現テストを既存の `ipcUnitTest` と `orchestrationE2ETest` へ追加します。BL-005 は、OS API の mock による確定的なテストとします ([LADR-014](#ladr-014-os-api-の-mock-を今回整備し-bl-005-を確定的なテストにする))。名前付きパイプの保護 (DACL、リモート接続の拒否、作成ユーザーの確認) を直接確かめるテストは、要否の評価が終わるまで作りません ([LADR-033](#ladr-033-名前付きパイプの保護を直接確かめるテストは要否を評価してから作る))。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | [Q-017](261128-process-orchestration-sample-review-fix-discussion.md#q-017-不具合ごとの再現テストの追加方針) | A: 両 OS の不具合に再現テストを追加し、BL-005 は繰り返し実行のテストにとどめる | なし | 新規に決定 |
| 2026-11-29 09:55 以前 | [Q-019](261128-process-orchestration-sample-review-fix-discussion.md#q-019-os-api-の-mock-bl-014-を今回整備するか) の回答 | A: OS API の mock を整備し、BL-005 の再現テストも mock による確定的なテストにする | なし | BL-005 を繰り返し実行のテストにとどめる部分を、mock による確定的なテストに書き換え |
| 2026-11-29 | 対話での指示 (Tetsuo Honda、2026-11-29 の対話セッション) | 名前付きパイプの保護を直接確かめるテストは、評価し、不要であれば削除する。一旦 backlog にし、テストはすぐには作らない | 評価を行い、不要であれば削除になる認識。一旦 backlog にして、テストを即作成しない | 当該テストを、要否の評価が終わるまで作らない例外として追記。詳細は LADR-033 |

## LADR-011 対処内容を理想の最終形の観点で見直す

決定者: Tetsuo Honda  
最終更新日: 2026-11-28

### 背景と課題

検討用 Markdown の版 1 (Q-001 〜 Q-017) の推奨には、既存の実装、プロトコル、API の維持や変更量の抑制を基準にしたものが多く含まれていました。

### 得られた事実

- この app は製造中の PoC で、利用側はこの app の実行ファイルとテストだけです。
- この app は、将来 cplat へ統合することを前提としています (app の `AGENTS.md`)。

### 決定

対処内容を次の観点で見直し、検討用 Markdown の版 2 として確認します。

- 既存の実装、プロトコル、API の温存を理由にした選択肢は推奨しません。
- 将来の cplat への統合を前提に、最終形として正しく、単純で、両 OS で等価な設計を推奨します。cplat に足りない機能は、cplat の正当な強化として追加することも選択肢に含めます。その場合は `mock_cplat` とテストの追加も範囲に含めます。
- 不具合の対症療法ではなく、不具合が構造的に起きない設計を優先します。
- 次フェーズへの先送りは、本当に今やる価値がない場合に限ります。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42 | 対話での指示 (Tetsuo Honda) | 版 1 の回答の記入後に見直しを指示 | 「まだ作成途中なのに保守的な方針が多い。より良い形態への変更は初期であるほうが重要で推奨される。観点を変えて対処内容を見直してください。」 | 新規に決定 |

## LADR-012 BL-003 〜 BL-019 の全件を今回の案件で対策する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

対策元の残課題 BL-003 〜 BL-019 のうち、今回の案件で対策する範囲を決める必要がありました。版 1 では BL-014 (OS API の mock) と BL-016 (受信途中の接続がワーカーを占有する) を次フェーズとしていましたが、版 2 では先送りを「本当に今やる価値がない場合」に限る方針に改めました。

### 得られた事実

- BL-016 の対策は、受信の経路を変更します。この経路は、期限の変更 (LADR-002)、プロトコルの版 2、不正なフレームの扱いでも変更するため、別に行うと同じ処理を作り直すことになります。
- BL-014 の mock は、版 2 で決めるトランスポートが使う OS API を対象にできます。

### 決定

BL-003 〜 BL-019 の全件を今回の案件で対策します。BL-001 と BL-002 は対象外です (元の案件で次フェーズとした課題)。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-001](261128-process-orchestration-sample-review-fix-discussion.md#q-001-今回の案件で対策する残課題の範囲) の回答 | B: BL-014 と BL-016 を除く 15 件を対策する | なし | BL-014 と BL-016 を次フェーズとする内容で記録 (Q-018 と Q-019 の回答まで保留) |
| 2026-11-29 09:55 以前 | [Q-018](261128-process-orchestration-sample-review-fix-discussion.md#q-018-受信途中の接続がワーカーを占有する問題-bl-016-を今回対策するか) の回答、[Q-019](261128-process-orchestration-sample-review-fix-discussion.md#q-019-os-api-の-mock-bl-014-を今回整備するか) の回答 | 両問とも A: 今回の案件で対策する | なし | BL-014 と BL-016 を対象に含め、全件を対策する決定に書き換え |

## LADR-013 受信を I/O スレッドで組み立て、そろったフレームだけをワーカーへ渡す

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-016 では、受信途中の接続がワーカー スレッドを最大 `io_timeout_ms` 占有します。ヘッダーだけを送って止まる接続が、ワーカーの数だけあれば、他の要求を処理できません。

### 得られた事実

- 現在の I/O スレッドは、接続が読み取り可能になった時点でワーカーへ渡します。ワーカーはフレーム全体を受信し終えるまで、最大 `io_timeout_ms` (既定 5 秒) 待ちます (`ipc_server.c` の `worker_thread`)。
- ワーカー スレッドの既定は 4 本です。

### 決定

I/O スレッドが、接続ごとのバッファーへヘッダーとペイロードを非ブロッキングで受信し、フレームがそろった接続だけをワーカーへ渡します。ワーカーは、処理側の関数の呼び出しと応答の送信だけを行います。ペイロードの領域は、ヘッダーを検証してから確保します。ヘッダーの受信を始めてから `io_timeout_ms` を過ぎた接続は、I/O スレッドが閉じます。名前付きパイプと `AF_UNIX` の両バックエンドで、同じ構造にします。合計の受信バイト数の上限は設けません ([LADR-027](#ladr-027-受信バッファーの合計のメモリ上限は設けない))。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-018](261128-process-orchestration-sample-review-fix-discussion.md#q-018-受信途中の接続がワーカーを占有する問題-bl-016-を今回対策するか) の回答 | A: 今回の案件で対策する。I/O スレッドでフレームを組み立て、そろったフレームだけをワーカーへ渡す | なし | 新規に決定 |

## LADR-014 OS API の mock を今回整備し、BL-005 を確定的なテストにする

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-014 は、OS API の直接利用により、異常系を単体テストで再現できない課題です。BL-003 〜 BL-005 は、異常系を再現できなかったため、既存のテストで検出されませんでした。

### 得られた事実

- リポジトリの運用では、新しく使う OS API には testfw の mock を用意して経路を確かめます。
- Windows の取り消した入出力の完了の順序 (BL-004、BL-005) は、mock で完了を遅らせれば確定的に再現できます。

### 決定

版 2 で決めたトランスポートが使う OS API の mock を `framework/testfw` に追加し、主要な失敗経路の単体テストを作ります。BL-005 の再現テストも、mock による確定的なテストにします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-019](261128-process-orchestration-sample-review-fix-discussion.md#q-019-os-api-の-mock-bl-014-を今回整備するか) の回答 | A: 今回の案件で対策する。BL-005 の再現テストも mock による確定的なテストにする | なし | 新規に決定。LADR-010 の BL-005 の扱いを更新 |

## LADR-015 持続接続は失敗後に閉じ、次の呼び出しで接続し直す

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-003 では、持続接続がタイムアウトなどで失敗した後も使い続けられ、次の呼び出しが前の要求の応答を受け取ります。

### 得られた事実

- サーバーは、持続接続を 30 秒 (既定の `idle_timeout_ms`) 使わないと閉じます。
- 公開ヘッダーは、相手側の切断を検出した場合に「暗黙の再接続を行わず、`CPLAT_ERR_EOF` 等のエラーを返します」と説明していました。

### 決定

呼び出しが失敗した接続は閉じます。次の呼び出しは、送信の前に接続し直します。接続が生きているように見えても、送信の前に相手の切断を待ち時間 0 で確かめ、切断されていれば接続し直します。失敗した要求は再送しません。接続し直す時間も、その呼び出しの期限に含めます (LADR-002)。送信の直後に相手が切断した場合は、要求が処理されたかを判断できないため `CPLAT_ERR_EOF` を返し、再送しません。この契約は、公開ヘッダーの説明を改めて明記します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-003](261128-process-orchestration-sample-review-fix-discussion.md#q-003-持続接続で送受信に失敗した後の扱い) の回答 (2026-11-28 08:42:56) | A: 失敗した接続を破損状態にし、以後の呼び出しはエラーを返す | なし | 破損状態を残す内容で記録 (Q-020 の回答まで保留) |
| 2026-11-29 09:55 以前 | [Q-004](261128-process-orchestration-sample-review-fix-discussion.md#q-004-破損した持続接続で返す結果コード) の回答 (2026-11-28 08:42:56) | A: `CPLAT_ERR_EOF` を返す | なし | Q-020 の回答により、対象がなくなった |
| 2026-11-29 09:55 以前 | [Q-020](261128-process-orchestration-sample-review-fix-discussion.md#q-020-持続接続で失敗した後の扱い) の回答 | B: 失敗した接続は閉じ、次の呼び出しで送信の前に接続し直す。失敗した要求は再送しない | なし | 破損状態を残さない内容に書き換え |

## LADR-016 プロトコルの版 2 は 32 バイトのヘッダーと 64 ビットの要求番号にする

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-003 では、クライアントが応答の `method_id` を確認しておらず、要求と応答を 1 対 1 で照合できません。製造中のため、互換性ではなくプロトコルの正確性を重視して、フレーム ヘッダーを見直す必要がありました。

### 得られた事実

- 版 1 のヘッダーは 24 バイトで、`reserved` (4 バイト、0 固定) があります (`ipc_protocol.h`)。
- ローカルのストリーム (`AF_UNIX`、名前付きパイプ) では、カーネルがデータの欠落や破損を起こしません。

### 決定

フレーム ヘッダーを 32 バイトにします。`magic` (4)、`version` (2、値は 2)、`flags` (2)、`request_id` (8)、`method_id` (4)、`status_code` (4)、`payload_size` (4)、`reserved` (4、0 固定) の順です。`magic` と `version` は、将来の版でも先頭に置きます。`reserved` が 0 以外のフレームは不正です。クライアントは、接続ごとに 1 から増える要求番号を要求に付け、サーバーは同じ値を応答へ写します。クライアントは、応答の要求番号と `method_id` が送った要求と一致することを確かめます。CRC とヘッダー長の欄は設けません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-005](261128-process-orchestration-sample-review-fix-discussion.md#q-005-要求と応答の照合方法) の回答 (2026-11-28 08:42:56) | D: その他 | 製造中であり互換性優先ではなくプロトコルの正確性を重視して再検討して | 版 2 の質問で再検討 |
| 2026-11-29 09:55 以前 | [Q-021](261128-process-orchestration-sample-review-fix-discussion.md#q-021-プロトコルの版-2-のヘッダー構成) の回答 | A: 32 バイトのヘッダーとし、64 ビットの要求番号を加える。CRC とヘッダー長の欄は設けない | なし | 新規に決定 |

## LADR-017 検証に失敗した接続は閉じ、版の不一致は応答で知らせる

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

現在のサーバーは、ヘッダーの検証に失敗すると応答せずに接続を閉じます。クライアントは、不正を検出しても接続を閉じず、以後の受信がずれます (BL-003)。

### 得られた事実

- ヘッダーの検証に失敗した時点で、以後のバイト列のどこがフレームの境界かは分かりません。
- 応答のペイロードが呼び出し側のバッファーより大きいだけの場合は、フレームとして正しいため、読み捨てて接続を使い続けられます。

### 決定

検証に失敗した接続は、受信側がそれ以上読まずに閉じます。版だけが異なる要求に対して、サーバーは自身の版で `CPLAT_ERR_VERSION_MISMATCH` の応答 (要求番号 0、ペイロードなし) を 1 つ返してから閉じます。クライアントは、版の不一致は `CPLAT_ERR_VERSION_MISMATCH`、それ以外の不正は `CPLAT_ERR_CORRUPT_DATA` を返して接続を閉じます。応答のペイロードが呼び出し側のバッファーより大きい場合は、読み捨てて `CPLAT_ERR_BUFFER_TOO_SMALL` を返し、接続は使い続けます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-022](261128-process-orchestration-sample-review-fix-discussion.md#q-022-不正なフレームを受信した場合の扱い) の回答 | A: 検証に失敗した接続は閉じる。版だけが異なる場合は、サーバーが `CPLAT_ERR_VERSION_MISMATCH` の応答を 1 つ返してから閉じる | なし | 新規に決定 |

## LADR-018 IPC 層の結果と処理側の結果を区別して返す

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

応答の `status_code` には、処理側の関数の戻り値と、サーバーの IPC 層の判定が混在しています。処理側が `CPLAT_ERR_TIMEOUT` や `CPLAT_ERR_BUFFER_TOO_SMALL` を返すと、呼び出し側が IPC 層の失敗と区別できません。

### 得られた事実

- クライアントは `status_code` を関数の戻り値としてそのまま返します (`ipc_client.c` の `perform_call_locked`)。
- 利用側は `orchestrator_client.c` とテストだけです。

### 決定

`pos_ipc_call` と `pos_ipc_client_call` の戻り値は、IPC 層の結果だけにし、正しい応答を受け取れば `CPLAT_OK` を返します。処理側の結果は、新しい引数 `int *status_out` に格納します。サーバーの IPC 層が処理側を呼ばずに返した結果 (未登録のメソッドなど) は、応答の `flags` の専用のビットで区別し、関数の戻り値として返します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-023](261128-process-orchestration-sample-review-fix-discussion.md#q-023-ipc-層の結果と処理側の結果の区別) の回答 | A: 戻り値は IPC 層の結果だけとし、処理側の結果は `status_out` に格納する | なし | 新規に決定 |

## LADR-019 Windows のファイル操作は cplat の既存 API で実装する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-018 では、cplat にない `GetFileAttributesU`、`DeleteFileU`、`CreateDirectoryU` を使っているため、Windows でリンクに失敗します。

### 得られた事実

- `cplat_stat` は Windows で `_wstat64` を使い、ソケットのファイル (リパース ポイント) を判別できません (`cplat/crt/sys/stat.h`)。
- `cplat_remove` は、cplat の結果コードを返しません (`cplat/crt/stdio.h`)。
- cplat の `CreateFileU` は、UTF-8 のパスでハンドルを開けます (`cplat/win32/win32.h`)。

### 決定

Windows の `AF_UNIX` バックエンドは、ディレクトリを cplat の `cplat_makedirs` で作り、ソケットのファイルを `CreateFileU` で開きます。`FILE_FLAG_OPEN_REPARSE_POINT` と `DELETE` を指定し、`GetFileInformationByHandleEx` の `FileAttributeTagInfo` でタグが `IO_REPARSE_TAG_AF_UNIX` であることを確かめ、同じハンドルで `SetFileInformationByHandle` の `FileDispositionInfo` により削除します。cplat のファイル操作の API は変更しません (cplat の変更は LADR-029 の 2 点に限ります)。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42:56 | [Q-002](261128-process-orchestration-sample-review-fix-discussion.md#q-002-windows-のファイル操作の置き換え方法) の回答 | A: cplat の既存の `cplat_stat`、`cplat_mkdir`、`cplat_remove` を使う | A ですべての要件を満たし、単純で両 OS で等価な API なら A でよい。B も cplat の強化として正当。精査のこと | 版 2 の質問で再検討 |
| 2026-11-29 09:55 以前 | [Q-028](261128-process-orchestration-sample-review-fix-discussion.md#q-028-windows-のファイル操作の実装方法) の回答 | A: `cplat_makedirs` と `CreateFileU` を使い、確認と削除を同じハンドルで行う。cplat は変更しない | なし | 新規に決定 |
| 2026-11-29 (Windows の検証後) | 対話での指示 (Tetsuo Honda、Claude Code の対話セッション。指揮役の Claude Code の転記) | cplat を直す (「cplat を変更しない」の改訂) | Windows で子の起動が NUL デバイスのハンドルの継承で失敗するため | cplat の変更を LADR-029 へ切り出し、この決定はファイル操作に限る記載に書き換え |

## LADR-020 Windows の既定のバックエンドは AF_UNIX のままとする

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

Windows の既定のバックエンド (`POS_IPC_BACKEND_DEFAULT`) を、`AF_UNIX` のままにするか、名前付きパイプにするかを決める必要がありました。

### 得られた事実

- 元の案件の LADR-012 (`261127-process-orchestration-sample-lightadr.md`) は、Windows の既定を `AF_UNIX` とし、名前付きパイプとの性能の比較を Windows の実機で行うことにしています (BL-002、未実施)。
- 名前付きパイプは、ファイルを作らず、`FILE_FLAG_FIRST_PIPE_INSTANCE` で排他できます。

### 決定

Windows の既定を `AF_UNIX` のままにします。名前付きパイプは、明示的に選んだ場合のバックエンドです。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-026](261128-process-orchestration-sample-review-fix-discussion.md#q-026-windows-の既定のバックエンド) の回答 | B: Windows の既定を `AF_UNIX` のまま (元の案件の LADR-012 のまま) とする | なし | 新規に決定 |

## LADR-021 名前付きパイプのクライアントはサーバーの作成ユーザーを確かめる

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

LADR-006 はサーバー側の DACL でクライアントを制限しますが、サーバーの正しさは確かめません。他のユーザーが先に同じ名前のパイプを作ると、クライアントは他のユーザーのサーバーへ接続します。

### 得られた事実

- パイプ名は規則から推測できます。
- 他のユーザーが先に同じ名前のパイプを作ると、正しいサーバーは `FILE_FLAG_FIRST_PIPE_INSTANCE` で起動に失敗します。

### 決定

名前付きパイプのクライアントは、接続後に `GetNamedPipeServerProcessId` でサーバーのプロセス ID を取得し、そのプロセスのトークンのユーザーの SID が自身と一致しない場合は、接続を閉じて `CPLAT_ERR_PERMISSION_DENIED` を返します。この決定は名前付きパイプのバックエンドだけが対象です。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-030](261128-process-orchestration-sample-review-fix-discussion.md#q-030-名前付きパイプのクライアントがサーバーの作成ユーザーを確かめるか) の回答 | A: 確かめる。サーバーのプロセスのユーザーの SID を照合し、一致しなければ `CPLAT_ERR_PERMISSION_DENIED` を返す | なし | 新規に決定 |

## LADR-022 サーバー停止は期限付きとし、期限後も継続できるようにする

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-012 では、`pos_ipc_server_stop` が `timeout_ms` を検証するだけで使わず、スレッドの終了を期限なしで待ちます。処理側の関数が戻らない場合、終了処理が停止します。

### 得られた事実

- cplat には、期限付きでスレッドの終了を待つ `cplat_thread_timed_join` があります (`cplat/sync/sync.h`)。
- 期限を過ぎても、I/O スレッドとワーカー スレッドはサーバーの構造体を参照し続けるため、呼び出し側は資源を解放できません。
- `pos_ipc_server_dispose` は、内部で停止を `CPLAT_WAIT_FOREVER` で待ちます。
- `orchestrator-parent`、`orchestrator-child`、`orchestrator-bench` の終了処理は、現在 `CPLAT_WAIT_FOREVER` を渡しています。

### 決定

`pos_ipc_server_stop` は `cplat_thread_timed_join` で期限付きの停止を実装し、期限を過ぎたら `CPLAT_ERR_TIMEOUT` を返します。期限後のサーバーは「停止が未完了」の状態で残り、再度の stop を呼べます。`pos_ipc_server_dispose` は期限なしで待つ契約のままです。3 つのコマンドの終了処理は、`POS_IPC_DEFAULT_STOP_TIMEOUT_MS` (10000 ms。公開ヘッダーに定義) を渡し、TIMEOUT の場合はログを残して、dispose を呼ばずにプロセスを終了します (意図的なリーク)。資源のリークがあっても、処理の継続 (終了処理が停止しないこと) を優先します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42:56 | [Q-007](261128-process-orchestration-sample-review-fix-discussion.md#q-007-サーバー停止の期限を過ぎた場合の扱い) の回答 | A: `cplat_thread_timed_join` で期限付きの停止を実装する | なし | 新規に決定 |
| 2026-11-29 09:55 以前 | [Q-024](261128-process-orchestration-sample-review-fix-discussion.md#q-024-サーバー停止-api-の期限の引数) の回答 | B: 期限付きの停止を実装する (引数を削除しない) | 異常終了に至らず処理が途中で止まってしまう懸念がある。資源がリークしても処理の継続に重きを置くべき。考え方に嫌疑があれば再確認すること | 期限付きの停止を維持。期限後の扱いを追加で確認 |
| 2026-11-29 10:59 以前 | [Q-031](261128-process-orchestration-sample-review-fix-discussion.md#q-031-サーバー停止が期限を過ぎた後の扱い) の回答 | A: 期限後は「停止が未完了」で残し、dispose は期限なし。終了処理は TIMEOUT 時にログを残して終了する | なし | 期限後の扱いを記載 |
| 2026-11-29 10:59 以前 | [Q-032](261128-process-orchestration-sample-review-fix-discussion.md#q-032-サーバー停止の期限の値) の回答 | A: 公開ヘッダーに既定の期限を設ける | もう少し余裕を見てほしい。10 [s] など | 値を 10000 ms に決定 (選択肢の 5000 ms を置き換え) |

## LADR-023 Linux の USER と CUSTOM スコープは抽象名前空間の AF_UNIX を使う

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-008 (代替配置先の検証)、BL-010 (残骸ソケットの回収の競合)、BL-015 (close-on-exec の競合) は、Linux のソケットがファイルとディレクトリであることに由来します。ユーザーは、できれば両 OS でファイルを生成したくないとの意向を示しました。

### 得られた事実

- 抽象名前空間の `AF_UNIX` は、ファイル システムと関係せず、最後の参照を閉じると名前が自動で消えます。同じ名前の `bind` は `EADDRINUSE` で失敗します ([unix(7)](https://man7.org/linux/man-pages/man7/unix.7.html))。
- scratchpad の試験 (WSL2、カーネル 6.6) で、1 つ目の `bind` は成功し、2 つ目は `EADDRINUSE`、閉じた後は成功し、`SO_PEERCRED` で相手の uid を確認できました。
- ファイルの権限は効かないため、他のユーザーが先に同じ名前を `bind` すると、サーバーは起動できません。
- 抽象名前空間はネットワーク名前空間ごとに分かれます。
- `sun_path` は 108 バイトで、抽象アドレスは先頭の NUL を含みます (`POS_IPC_UNIX_PATH_MAX`)。
- SYSTEM スコープは、現在 `CPLAT_ERR_UNSUPPORTED` を返します (`ipc_endpoint.c`)。

### 決定

Linux の `POS_IPC_SCOPE_USER` と `POS_IPC_SCOPE_CUSTOM` のエンドポイントは、抽象名前空間の `AF_UNIX` とし、ディレクトリとファイルを作りません。名前は、USER スコープが `pos-u<euid>-<ns>-<inst>-<target>`、CUSTOM スコープが `pos-c-<hash>-<ns>-<target>` (`<hash>` は `custom_dir` の FNV-1a 64 ビットのハッシュ) です。サーバーとクライアントは、`SO_PEERCRED` で相手の uid が自身の実効 uid と一致することを確かめ、一致しない場合はサーバーが接続を閉じ、クライアントは `CPLAT_ERR_PERMISSION_DENIED` を返します。名前が 107 バイトを超える場合は `CPLAT_ERR_INVALID_ARGUMENT` で失敗します。他のユーザーによる名前の先取りで起動できない場合は `CPLAT_ERR_BUSY` を返します。`accept4` で `SOCK_CLOEXEC` を指定します (BL-015)。Linux の SYSTEM スコープは、現在と同じく `CPLAT_ERR_UNSUPPORTED` を返し、アドレス方式は BL-001 で決めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42:56 | [Q-010](261128-process-orchestration-sample-review-fix-discussion.md#q-010-同じ宛先のサーバーの二重起動を防ぐ方式) の回答 | A: ロック ファイルで排他する | できれば両 OS でファイルを生成したくないが、ロックの都合で必要であれば許容する。精査を | 版 2 の質問で再検討 |
| 2026-11-29 09:55 以前 | [Q-025](261128-process-orchestration-sample-review-fix-discussion.md#q-025-linux-の-af_unix-のアドレス方式) の回答 | A: 抽象名前空間のアドレスにし、`SO_PEERCRED` で相手の uid を確かめる | A としたいが、実効ユーザーが同一でないといけない点が気になる。systemd のサービスと一般ユーザーの CLI は通信できるか、注意点は何かを解説してほしい | 新規に決定。解説は Assessment に記載 |
| 2026-11-29 10:59 以前 | [Q-033](261128-process-orchestration-sample-review-fix-discussion.md#q-033-linux-の-system-スコープのアドレス方式を今決めるか) の回答 | A: USER と CUSTOM に限る。SYSTEM は BL-001 で決める | なし | 適用範囲を限定 |
| 2026-11-29 10:59 以前 | [Q-035](261128-process-orchestration-sample-review-fix-discussion.md#q-035-抽象アドレスの長さが上限を超える場合の扱い) の回答 | A: 107 バイトを超える場合は `CPLAT_ERR_INVALID_ARGUMENT` で失敗する | なし | 名前の長さの扱いを追加 |

## LADR-024 Windows の AF_UNIX の保護はディレクトリの ACL に依存する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

Windows の既定のバックエンドは `AF_UNIX` のままです (LADR-020)。名前付きパイプの保護 (LADR-006、LADR-021) は、既定ではないバックエンドだけが対象で、既定の `AF_UNIX` の保護を決める必要がありました。

### 得られた事実

- Windows の `AF_UNIX` のソケット ファイルは、一時ディレクトリの配下 (`<temp>/<ns>/<inst>`) に作ります (`ipc_endpoint.c`)。
- Windows の `AF_UNIX` で接続相手のプロセス ID を返す `SIO_AF_UNIX_GETPEERPID` は、SDK のヘッダーに由来し、公式の Win32 リファレンスに専用の説明が見つかりませんでした。この app と cplat に使用実績はなく、実機で未確認です。
- `cplat_makedirs` は Windows で権限を指定せず、親ディレクトリの ACL を継承します。
- CUSTOM スコープの `custom_dir` は、`ipc.h` でテスト隔離向けと説明されています。

### 決定

Windows の `AF_UNIX` のクライアントは、サーバーの作成ユーザーを確かめません。保護は、ソケット ファイルを置くディレクトリの ACL によります。ディレクトリは `cplat_makedirs` で作り、所有者の検証は行いません。USER スコープは配置先 (作成ユーザーの一時ディレクトリ) の ACL に依存し、CUSTOM スコープは呼び出し側の責任であることを、公開ヘッダーと機能仕様に明記します。Linux (`SO_PEERCRED` による相手の確認) との違いも明記します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 10:59 以前 | [Q-036](261128-process-orchestration-sample-review-fix-discussion.md#q-036-windows-の-af_unix-でサーバーの作成ユーザーを確かめるか) の回答 | B: 確かめない。ディレクトリの ACL による保護とし、違いを明記する | なし | 新規に決定 |
| 2026-11-29 10:59 以前 | [Q-037](261128-process-orchestration-sample-review-fix-discussion.md#q-037-windows-の-af_unix-のディレクトリの権限の扱い) の回答 | A: 継承に任せ、USER は配置先の ACL に依存、CUSTOM は呼び出し側の責任と明記する | なし | ディレクトリの権限の扱いを追加 |

## LADR-025 同じ宛先のサーバーの二重起動を OS の機能で防ぐ

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-010 では、残骸ソケットの確認、削除、`bind` の間に排他がなく、同時に起動すると両方が成功する場合があります。Windows の `AF_UNIX` は、確認を 100 ms で打ち切り、稼働中のサーバーのソケットを削除する場合があります。

### 得られた事実

- Linux は、LADR-023 により、`bind` の結果で排他が決まります。
- Windows の名前付きパイプは、`FILE_FLAG_FIRST_PIPE_INSTANCE` の最初のインスタンスの作成で排他が決まります。同じ名前のパイプがあると `ERROR_ACCESS_DENIED` で失敗します。
- Windows の `AF_UNIX` のソケット ファイルは、閉じた後も残ります。
- 名前付きミューテックスは、`Global\` の名前空間にあり、ソケット ファイルのディレクトリの ACL の外にあります。他のユーザーが同じ名前を先に作ると、`CreateMutexW` は `ERROR_ACCESS_DENIED` で失敗します。

### 決定

Linux は `bind` の結果、Windows の名前付きパイプは `FILE_FLAG_FIRST_PIPE_INSTANCE` で排他します。Windows の `AF_UNIX` は、名前付きミューテックス (名前に作成ユーザーの SID を含み、DACL は作成ユーザーだけ) の存在で排他し、ロック ファイルは作りません。`ERROR_ALREADY_EXISTS` は `CPLAT_ERR_BUSY`、`ERROR_ACCESS_DENIED` は `CPLAT_ERR_PERMISSION_DENIED` に対応づけます。ミューテックスのハンドルは、リスナーを閉じるまで保持します。排他を得てから、残ったソケット ファイルを LADR-019 の方法 (種類を確かめて削除) で削除し、`bind` します。名前の先取りによる起動の妨害は許容します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 09:55 以前 | [Q-027](261128-process-orchestration-sample-review-fix-discussion.md#q-027-windows-の-af_unix-バックエンドの二重起動の防止方式) の回答 | A: 名前付きミューテックスの存在で排他し、ファイルを作らない | なし | 新規に決定 |
| 2026-11-29 10:59 以前 | [Q-038](261128-process-orchestration-sample-review-fix-discussion.md#q-038-名前付きミューテックスの名前の先取りへの対応) の回答 | A: 名前に SID を含め、結果コードを対応づける。先取りによる妨害は許容する | なし | 名前の先取りへの対応を追加 |

## LADR-026 Windows での検証は Claude Code のセッション間通信で進める

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

BL-007 では、この環境 (Linux (WSL)) で Windows/MSVC のビルドとテストを実行できません。Windows だけのコードの修正の正しさを、Windows で確認する必要があります。

### 得られた事実

- ルートの `AGENTS.md` により、ステージ、コミット、push はユーザーの個別の指示が必要です。
- 同じワーク ツリーで 2 つの `make` を同時に実行すると、成果物が壊れます。
- この app は、コミット `98d21f5a` で Git の追跡下にあります。
- `framework/testfw` は Git のサブモジュールで、OS API の mock の追加先です (LADR-014)。
- cplat の変更は、LADR-029 の 2 点 (NUL デバイスのハンドルの継承、`cplat_process_get_child_pid`) に限る。ファイル操作の API は変更しない (LADR-019)。

### 決定

待機している Windows 側の Claude Code と調停し、自動で進めます。担当と手段は次のとおりです。

- セッション間の通信は、指揮役の Claude Code が、Claude Code 組み込みのセッション間通信で行います。
- Linux の実装と局所検証は、この Linux の kiro-cli が担当します。
- Windows の検証は、Windows 側の Claude Code が、その環境の kiro-cli に頼んで行います。

Windows 側のクローンは、Linux 側と同じコミットにそろえます。Windows 側は、WSL のワーク ツリーから、Linux 側で差分のあるファイルをすべて複製し (サブモジュール内の変更と追跡外の新しいファイルを含み、`.gitignore` の対象を除く)、自身のクローンでビルドします。ビルドの成果物は複製せず、Git の書き込み操作は行いません。Windows 側は、複製したファイルの一覧を結果と合わせて返し、修正の判断はせずに結果だけを返します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-28 08:42:56 | [Q-013](261128-process-orchestration-sample-review-fix-discussion.md#q-013-windows-での検証の実施方法) の回答 | D: その他 | 待機している Windows 側の Claude と調停して自動で進める | 新規に決定 |
| 2026-11-29 09:55 以前 | [Q-029](261128-process-orchestration-sample-review-fix-discussion.md#q-029-windows-側へ修正を渡す方法) の回答 | A: Windows 側が WSL のワーク ツリーから複製してビルドする。成果物は複製せず、Git の書き込み操作は行わない | なし | 修正の渡し方を追加 |
| 2026-11-29 10:59 以前 | [Q-039](261128-process-orchestration-sample-review-fix-discussion.md#q-039-windows-側へ複製するファイルの範囲) の回答 | A: Linux 側で差分のあるファイルをすべて複製する | なし | 複製の範囲を追加 |
| 2026-11-29 10:59 以前 | [Q-040](261128-process-orchestration-sample-review-fix-discussion.md#q-040-windows-側の-claude-code-との調停手段) の回答 | C: その他 | Claude Code 組み込みのセッション間通信を利用する。そのため、作業の実推進は Claude Code に限定される | 調停の手段と担当を追加 |
| 2026-11-29 (承認後) | 対話での指示 (Claude Code の対話セッション。指揮役の Claude Code の転記) | 最終仕様の承認 (「承認します」) と、担当の変更の指示 | セッション間の通信は Claude Code が行い、Linux の実装はこの Linux の kiro-cli、Windows の検証は Windows の Claude Code がその環境の kiro-cli に頼む | 担当を上記に書き換え (「実推進は Claude Code に限定」を改訂) |

## LADR-027 受信バッファーの合計のメモリ上限は設けない

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

受信を I/O スレッドへ移す (LADR-013) と、同時に受信中の接続の数だけ、ペイロードの領域が必要になります。

### 得られた事実

- `POS_IPC_DEFAULT_MAX_PAYLOAD_SIZE` は 1 MiB、`POS_IPC_DEFAULT_MAX_CONNECTIONS` は 128 です (`ipc.h`)。
- ペイロードの領域は、ヘッダーの検証後に、宣言された長さだけ確保します。すべての接続が上限の長さを宣言して受信を止めると、最大 128 MiB を使います。
- USER スコープで接続できるのは、同じユーザーのプロセスだけです (LADR-023)。

### 決定

合計の受信バイト数の上限は設けません。最悪値 (`max_connections` × `max_payload_size`) を公開ヘッダーに明記します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 10:59 以前 | [Q-041](261128-process-orchestration-sample-review-fix-discussion.md#q-041-受信バッファーのメモリ上限) の回答 | A: 合計の上限は設けず、最悪値を公開ヘッダーに明記する | なし | 新規に決定 |

## LADR-028 root と LocalSystem の扱いの違いは差を明記する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

Windows の名前付きパイプは LocalSystem の接続を許可します (LADR-006)。Linux の抽象名前空間は、同じ実効 uid だけを許可します (LADR-023)。

### 得られた事実

- Windows の USER スコープのパイプ名は、一時ディレクトリのパスのハッシュを含みます (`ipc_endpoint.c`)。LocalSystem の一時ディレクトリは作成ユーザーのものと異なるため、USER スコープでは別の名前を計算します。
- Windows の CUSTOM スコープのパイプ名は、`custom_dir` のハッシュを含みます。同じ `custom_dir` を指定すれば、LocalSystem も同じ名前を計算できます。
- Linux の USER スコープの名前は実効 uid を含み、CUSTOM スコープでも `SO_PEERCRED` の uid の一致を確認します。

### 決定

差を許容し、公開ヘッダーと機能仕様に明記します。Windows の DACL は変更しません。Windows は OS の仕様上、Linux より広い範囲 (LocalSystem の接続) を利用できるものとして記載します。両プラットフォームで同一の仕様範囲を使うか、Windows の広い権限の部分を使うかは、アプリケーション開発者の判断とします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 10:59 以前 | [Q-034](261128-process-orchestration-sample-review-fix-discussion.md#q-034-linux-の-root-と-windows-の-localsystem-の扱いの違い) の回答 | A: 差を許容し、公開ヘッダーと機能仕様に明記する。Windows の DACL は変更しない | Windows 側は OS 仕様上、Linux より広いものとしてドキュメントに明記し、両プラットフォームで同一の仕様範囲を利用するか、Windows の広い権限部分を利用するかは、アプリケーション開発者にまかせる | 新規に決定 |

## LADR-029 cplat の子プロセスの起動を直し、子の PID を取得する関数を追加する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

この案件では、cplat を変更しない方針でした (LADR-019 の当初の決定)。Windows の検証で、cplat の子プロセスの起動が失敗することが分かりました。また、起動確認で子の PID を照合するには、cplat に起動した子の PID を取得する関数が必要でした (整理前の当該作業の残課題一覧の BL-004。対処済みのため整理時に除外)。

### 得られた事実

- Windows の `cplat_process_start` で、標準入出力に `CPLAT_PROCESS_STDIO_NULL_DEVICE` を指定すると、NUL デバイスのハンドルを、セキュリティ属性 NULL (継承不可) の `CreateFileU` で開きます (`app/cplat/prod/libsrc/cplat/runtime/process.c` の `open_windows_null_device`)。
- `PROC_THREAD_ATTRIBUTE_HANDLE_LIST` に渡すハンドルは継承可能である必要があり、継承不可のハンドルを渡すと子の起動が失敗します (Windows の検証の結果)。
- cplat の `cplat_process` には、起動した子の PID を取得する公開関数がありません (`cplat/runtime/process.h`)。
- 2026-11-29 の Windows の再検証で、cplat の `processTest` 24 件 (`StartOpensNullDeviceAsInheritableHandle` と `RunSyncWithNullDeviceStdioSucceeds` を含む) と `exportTest` 2 件、この app の `orchestrationE2ETest` 4 件が合格した (ユーザーの指示による記録。cplat のコミット `96dc0ca0`)。
- Windows 側の修正 4 と 5 (`orchestrator-parent` と E2E テストでの NUL の回避) は、この修正により回避なしで E2E が合格したため、取り込まなかった (ユーザーの指示による記録)。

### 決定

cplat を次の 2 点に限って変更します。

- Windows で NUL デバイスのハンドルを継承可能なハンドルとして開き、子の起動の失敗を直します。根拠 URL を `see:` で残し、Windows の再現を確かめる単体テストを cplat に追加します。
- 起動した子の PID を取得する公開関数を、`cplat_process_*` の命名規則に合わせて追加します (`cplat_process_get_child_pid`)。公開ヘッダー、Doxygen、機能仕様、`exportTest`、`mock_cplat`、単体テスト、`api-cheatsheet.md` を同じ変更で整えます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 (Windows の検証後) | 対話での指示 (Tetsuo Honda、Claude Code の対話セッション。指揮役の Claude Code の転記) | cplat を直す (この案件の「cplat を変更しない」の改訂)。子の PID を取得する関数を追加する | NUL ハンドルが継承不可のため `PROC_THREAD_ATTRIBUTE_HANDLE_LIST` の要件に合わず、子の起動が失敗する。継承可能なハンドルにして直す | 新規に決定 |
| 2026-11-29 | 対話での指示 (検証結果を記録する指示) | 修正 4 と 5 (NUL の回避) は取り込まない | cplat の NULL_DEVICE の修正により、回避なしで E2E が合格した | 決定は変えない。回避の修正は成果物に含めない |

## LADR-030 起動確認で子の PID を照合する

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

`orchestrator-parent` の起動確認は、応答した子の ID だけを照合していました。cplat に子の PID を取得する関数がなかったため、PID の照合を見送っていました (整理前の当該作業の残課題一覧の BL-004。対処済みのため整理時に除外)。

### 得られた事実

- LADR-029 により、cplat に `cplat_process_get_child_pid` を追加します。

### 決定

`orchestrator-parent` の起動確認 (`wait_for_child_ping`) は、応答した子の PID を、`cplat_process_get_child_pid` で取得した起動したプロセスの PID と照合します。一致しない応答は、起動の確認として扱いません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 (Windows の検証後) | 対話での指示 (Tetsuo Honda、Claude Code の対話セッション。指揮役の Claude Code の転記) | BL-004 (起動確認での子の PID の照合) を実装する | なし | 新規に決定 |

## LADR-031 AF_UNIX のアドレス長の超過を両 OS で引数不正にそろえる

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

Linux の抽象名の長さの超過は `CPLAT_ERR_INVALID_ARGUMENT`、Windows の `AF_UNIX` のパスの長さの超過は既存の実装のとおり別の結果コードを返していました (整理前の当該作業の残課題一覧の BL-006。対処済みのため整理時に除外)。

### 得られた事実

- Windows の検証で、`ipcUnitTest` の `ScopeAndAddressLimit` が、Windows で `CPLAT_ERR_LIMIT_EXCEEDED` を返して失敗しました。

### 決定

パスが長すぎる場合の結果コードを、Linux と Windows の `AF_UNIX` の両方で `CPLAT_ERR_INVALID_ARGUMENT` にそろえます。`ipcUnitTest` の `ScopeAndAddressLimit` と機能仕様 (POS-IPC-CONS-002) を合わせます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 (Windows の検証後) | 対話での指示 (Tetsuo Honda、Claude Code の対話セッション。指揮役の Claude Code の転記) | 両 OS で `CPLAT_ERR_INVALID_ARGUMENT` にそろえる (BL-006) | Windows では今 `CPLAT_ERR_LIMIT_EXCEEDED` を返して失敗している | 新規に決定 |

## LADR-032 static 関数の前方宣言に原則 Doxygen コメントを付ける

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

最終仕様は static 関数の前方宣言に Doxygen コメントを付けるとしていましたが、正本の Doxygen 規範は、役割が自明な static 関数にはコメント不要としていました (整理前の当該作業の残課題一覧の BL-005。対処済みのため整理時に除外)。

### 得られた事実

- cplat のソースは、static 関数の前方宣言に Doxygen コメントを付けていません。

### 決定

static 関数の前方宣言には、原則として Doxygen コメントを付けます。今回の変更範囲の `.c` すべてに適用します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 (Windows の検証後) | 対話での指示 (Tetsuo Honda、Claude Code の対話セッション。指揮役の Claude Code の転記) | 原則として付ける。今回の変更範囲の `.c` すべてに適用する (BL-005) | なし | 新規に決定 |

## LADR-033 名前付きパイプの保護を直接確かめるテストは要否を評価してから作る

決定者: Tetsuo Honda  
最終更新日: 2026-11-29

### 背景と課題

作業 WBS 4.6 は、名前付きパイプの DACL、リモート接続の拒否、作成ユーザーの確認を直接確かめるテストが `test/` にないことを要注意としていました。最終仕様の再現テストの表は、対策元 BL-009 について、この 3 点を Windows で確かめるとしています。

### 得られた事実

- `app/process-orchestration-sample/test/` のソースに、DACL、リモート接続の拒否、作成ユーザーの確認を直接確かめるテストは見当たりません (継続案件の全体管理文書「Windows での検証と CI」、2026-11-29)。
- 名前付きパイプのバックエンドの 11 件は、保護を設定する実装を通って合格しています (同上)。
- `ipc_transport_pipe_windows.c` は、作成ユーザーと LocalSystem の DACL と `PIPE_REJECT_REMOTE_CLIENTS` を設定しています。`ipc_win_security.c` は、接続先プロセスのユーザー SID を自身と照合しています (2026-11-29 時点のソース)。

### 決定

名前付きパイプの保護 (DACL、リモート接続の拒否、作成ユーザーの確認) を直接確かめるテストは、今は作りません。まず要否を評価し、不要と判断すれば削除し、必要と判断すればテストを作ります。評価が終わるまで、当該作業の残課題一覧に残します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-29 | 対話での指示 (Tetsuo Honda、2026-11-29 の対話セッション) | 評価を行い、不要であれば削除する。一旦 backlog にし、テストはすぐには作らない | 評価を行い、不要であれば削除になる認識。一旦 backlog にして、テストを即作成しない | 新規に決定。LADR-010 に、このテストを要否の評価が終わるまで作らない例外を追記 |
