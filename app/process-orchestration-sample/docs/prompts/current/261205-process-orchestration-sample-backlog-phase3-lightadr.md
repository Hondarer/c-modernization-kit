<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-08 22:57:04 JST
最終更新エージェント: agy
稼働 OS: Linux (WSL)
上流文書: `261205-process-orchestration-sample-backlog-phase3-overview.md` (全体管理文書)、`261205-process-orchestration-sample-backlog-phase3-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 プロセスとりまとめサンプル残課題 第 3 段 簡易 ADR

ファイル名: `261205-process-orchestration-sample-backlog-phase3-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

パスは、断りがない限り `app/process-orchestration-sample/` からの相対パスです。行番号は、ルート 5b6312c5 (2026-12-05) の内容で確かめたものです。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-名前付きパイプの受け付けの再開の失敗からの回復) | 名前付きパイプの受け付けの再開の失敗からの回復 | 2026-12-06 | [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針)、[Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い)、[Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段)、[Q-030](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-030-完了通知の投入の失敗を注入する手段) |
| [LADR-002](#ladr-002-テストのリンクの構成) | テストのリンクの構成 | 2026-12-05 | [Q-004](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-004-mock-を使うテストと実ライブラリのリンクの構成)、[Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲) |
| [LADR-003](#ladr-003-接続相手の確認が使えない-windows-の版の扱い) | 接続相手の確認が使えない Windows の版の扱い | 2026-12-05 | [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い)、[Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載)、[Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード)、[Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) |
| [LADR-004](#ladr-004-版の不一致の応答の届け方) | 版の不一致の応答の届け方 | 2026-12-06 | [Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式)、[Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限)、[Q-031](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-031-名前付きパイプで版の不一致の応答を届ける方法) |
| [LADR-005](#ladr-005-単体テストの条件網羅の充足の範囲) | 単体テストの条件網羅の充足の範囲 | 2026-12-08 | [Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲)、[Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い)、[Q-048](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-048-残課題-bl-012-の到達できない条件の扱い) |
| [LADR-006](#ladr-006-汎用-ipc-の-cplat_ipc-への移設) | 汎用 IPC の cplat_ipc への移設 | 2026-12-08 | [Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先)、[Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲)、[Q-016](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-016-別の-dll-の名前)、[Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲)、[Q-023](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-023-公開関数の呼び出し規約)、[Q-026](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-026-libcplat_ipc-の実行時の配置)、[Q-027](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-027-一括のヘッダーへの取り込み)、[Q-038](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-038-windows-の-dll-の名前)、[Q-039](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-039-os-から見える名前に含まれる-pos-を変えるか)、[Q-040](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-040-runtime-bundle-で-cplat_ipc-を選ぶ方式)、[Q-041](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-041-cplat_ipc-グループの定義の置き場所)、[Q-043](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-043-内部の識別子の接頭辞)、[Q-046](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-046-内部ヘッダーの置き場所)、[Q-050](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-050-電文の署名の値-pos_ipc_frame_magic-を変えるか)、[Q-056](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-056-移すテストが明示している名前空間-pos-の置き換え先) |
| [LADR-007](#ladr-007-移設の進め方と検証の範囲) | 移設の進め方と検証の範囲 | 2026-12-08 | [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序)、[Q-019](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-019-機能仕様の要件-id-と-uuid-の扱い)、[Q-020](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-020-テストの分け方)、[Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲)、[Q-028](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-028-最終仕様の段階の分け方)、[Q-032](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-032-成果物の承認の単位)、[Q-035](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-035-cplat_snprintf-の戻り値の誤用の扱い)、[Q-045](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-045-テストの分け方の読み替えと-ipcintegrationtest-の移し先)、[Q-054](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-054-verification-guidemd-の-ipc-の検証手順の置き場所) |
| [LADR-008](#ladr-008-移設の前に行う-cplat-の規範への適合) | 移設の前に行う cplat の規範への適合 | 2026-12-08 | [Q-022](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-022-移設の際のメモリの確保の関数の扱い)、[Q-024](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-024-cplat-と重なる処理の整理)、[Q-029](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-029-メモリの確保の関数を置き換える時期)、[Q-033](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-033-確保の失敗の注入を-mock_cplat-へ移す方式)、[Q-034](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-034-確保の関数の置き換えを行う時期)、[Q-036](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-036-規範との差のうち任意の項目を移設で揃えるか)、[Q-037](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-037-現在のユーザーの取得で-os-ごとに-real-と-effective-を分けるか)、[Q-044](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-044-確保の注入の補助の関数を共通のテストのヘッダーへまとめるか)、[Q-051](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-051-非ブロッキングの-connect-の-eintr-の扱いを移設で直すか)、[Q-052](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-052-mock_cplat-の-_caller-追加に合わせて-create-mock-cplat-mock-スキルを更新するか)、[Q-055](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-055-bl-001-の解消の範囲と内部-wait_deadlineh-の統合の扱い)、[Q-057](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-057-期限の計算の統合での時間幅-0-の扱い)、[Q-058](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-058-内部の期限の計算を統合する形)、[Q-059](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-059-待機のミリ秒の上限を呼び出し元ごとに変える方法) |
| [LADR-009](#ladr-009-cplat_ipc-の公開関数の-mock) | cplat_ipc の公開関数の mock | 2026-12-08 | [Q-025](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-025-cplat_ipc-の公開関数の-mock-の置き場所)、[Q-053](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-053-mock_cplat_ipc-の既定の委譲の動作をどう確かめるか) |
| [LADR-010](#ladr-010-移設の段階で摘出した-bl-014-と-bl-015-の解消) | 移設の段階で摘出した BL-014 と BL-015 の解消 | 2026-12-08 | [Q-060](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-060-bl-014-の-ipc_endpointc-の単体テストの置き方)、[Q-061](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-061-bl-015-の-ws2_32-のリンクの指定の整理の範囲) |

## LADR-001 名前付きパイプの受け付けの再開の失敗からの回復

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

Windows の名前付きパイプのサーバーは、接続を 1 つ受け付けるたびに、次の接続のためのパイプのインスタンスを作り、受け付けを開始し直します。この開始に失敗しても戻り値を捨てるため、サーバーは動いたまま、以後の接続を受け付けません (対策元の BL-003)。回復の方式、同じ関数の中の別の未検査の失敗を範囲に含めるか、失敗を利用側へ知らせるかを決める必要がありました。

### 得られた事実

- 受け付けの再開の呼び出しは `prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` の 797 行で、`start_async_accept` の戻り値を `(void)` で捨てています。`reactor_drain` の開始後 (`reactor->draining` が 0 でない場合) は再開しません。
- 同じ関数の `ERROR_PIPE_CONNECTED` の経路 (同 1062 行) は、`PostQueuedCompletionStatus` の戻り値を検査しません。この投入が失敗した場合に受け付けが止まることは、コードの読み取りからの推測で、実際の発生は未確認です。
- I/O スレッドは、`reactor_wait` を 100 ミリ秒の区切り (`k_idle_sweep_slice`) で繰り返し呼びます (`prod/libsrc/process_orchestration/ipc/ipc_server.c` の 640 行)。詳細エラーの受け取り先には `NULL` を渡します。
- IPC 層 (`ipc_server.c`、`ipc_transport_pipe_windows.c`) には、トレースやログを出力する経路がありません。公開ヘッダー `prod/include/process_orchestration/ipc.h` のサーバーのオプションは、エラーを通知するコールバックを持ちません。
- パイプのインスタンスの作成の失敗は、`mock_cplat` の `CreateNamedPipeU` で注入できます。`PostQueuedCompletionStatus` の失敗の経路へ入るのに要る `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock は、testfw にありません (ルート 71e500cb で確認)。

### 決定

- リアクターに「受け付けが止まっている」状態を持たせ、次の `reactor_wait` の先頭で受け付けの再開を再試行します。既存の接続は維持します。`reactor_drain` の開始後は受け付けを再開しない、という既存の契約は維持します。
- `PostQueuedCompletionStatus` の失敗も、この案件の範囲に含めます。失敗を検査し、受け付けの再開の失敗と同じ回復の経路 (パイプを閉じ、受け付けが止まった状態として再試行する) で扱います。
- 受け付けの失敗は、利用側へ知らせません。公開 API は変えません。
- `PostQueuedCompletionStatus` の失敗からの回復は、testfw の `mock_windows` に `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加し、テストで確かめます。testfw への書き込みは、testfw へ書き込むほかの案件のコミットの後に行います。条件網羅の充足 (LADR-005) で、OS の API の失敗の注入に足りない mock が見つかった場合も、同じ規則で testfw へ追加します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-001](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-001-受け付けの再開に失敗した場合の回復の方針) | A: 受け付けの停止を記録し、次の `reactor_wait` で再試行する。既存の接続は維持する (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-002](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-002-完了通知の投入の失敗の扱い) | A: この案件に含め、受け付けの再開の失敗と同じ回復の経路で扱う (推奨) | なし | 決定を補足 (完了通知の投入の失敗を範囲に追加) |
| 2026-12-05 09:23 | [Q-003](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-003-受け付けの失敗を利用側へ知らせる手段) | A: 利用側へは知らせず、再試行による回復だけにする。公開 API は変えない (この Q に推奨はなし) | なし | 決定を補足 (通知の手段を追加しないことを追加) |
| 2026-12-06 11:25 | [Q-030](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-030-完了通知の投入の失敗を注入する手段) | A: testfw に `ConnectNamedPipe` と `PostQueuedCompletionStatus` の mock を追加し、テストで確かめる (推奨) | なし | 決定を補足 (失敗の注入の手段と、不足する mock の扱いを追加) |

## LADR-002 テストのリンクの構成

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

Windows では `mock_cplat` の実装が弱リンクのため、cplat のインポート ライブラリを同時にリンクすると、cplat の関数がすべて DLL の実体へ解決され、mock を経由しません。テスト共通の設定がすべてのテストに実ライブラリを加えるため、mock を使うテストが個別に除いています (対策元の BL-007)。構成の改め方と、変更の範囲を決める必要がありました。

### 得られた事実

- `test/makepart.mk` の 2 行目が、すべてのテストに `LIBS += process_orchestration cplat` を加えます。
- `test/src/libprocess_orchestrationTest/ipcTransportPipeWindowsTest/makepart.mk` だけが `mock_cplat` を使い、Windows で `LIBS := $(filter-out process_orchestration cplat,$(LIBS))` により除いています。
- テストのディレクトリは 9 個 (`libprocess_orchestrationTest` の 8 個と `integration/orchestrationE2ETest`) で、`makepart.mk` を持たないのは `ipcUnitTest` と `orchestrationE2ETest` の 2 個です。
- 対策元の着手前の調査では、makefw の `LIBS` の順序に誤りを示す根拠はありませんでした。

### 決定

- `test/makepart.mk` から実ライブラリ (`process_orchestration`、`cplat`) の指定を外し、実ライブラリが要るテストの `makepart.mk` で個別に指定します。`makepart.mk` を持たないテストには、`makepart.mk` を加えます。
- `ipcTransportPipeWindowsTest` の `ADD_SRCS` と `/DCPLAT_STATIC` は、役割が別のため維持します。
- 変更は、この app のテストの設定の中に限ります。makefw とほかの app は変更しません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-004](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-004-mock-を使うテストと実ライブラリのリンクの構成) | A: 共通の指定を外し、実ライブラリが要るテストごとに指定する (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-005](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-005-リンクの構成の変更の範囲) | A: この app のテストの設定の中に限る (推奨) | なし | 決定を補足 (範囲をこの app に限定) |

## LADR-003 接続相手の確認が使えない Windows の版の扱い

決定者: Tetsuo Honda  
最終更新日: 2026-12-05

### 背景と課題

Windows の既定のトランスポートは Unix ドメイン ソケットで、接続の両側が `SIO_AF_UNIX_GETPEERPID` で相手のユーザーを確かめます。この確認が使えない版では、既定のトランスポートの接続がすべて拒否されます (対策元の BL-008)。その場合の扱い、対応する版の記載、失敗の結果コード、古い版での実機の確認の要否を決める必要がありました。

### 得られた事実

- `verify_peer_user` は `prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` の 1114 行にあり、`WSAIoctl` (同 1126 行) の失敗で `CPLAT_ERR_PERMISSION_DENIED` を返します。相手が別のユーザーだった場合も同じ結果コードです。
- サーバー側の呼び出し (同 946 行) は、詳細エラーの受け取り先に `NULL` を渡します。
- 機能仕様の「前提と制約」は「Windows 10 (1803 以降) または Windows 11 が必要です」と記載しています (`docs/functional-spec/ipc.md` の 105 行)。
- 実機で確認済みの版は 10.0.26300 だけです。公開の第三者の報告 ([WSL の課題 #4676](https://github.com/microsoft/WSL/issues/4676)) は、1903、1909、2004 で PID を取得できたことを示します。1803 と 1809 での可否、使えない版が実在するか、その版で `WSAIoctl` が返すエラー番号は、未確認です。
- 利用できる Windows は 10.0.26300 だけで、古い版の実機や仮想マシンはありません。

### 決定

- 確認が使えない場合の接続の拒否を維持します。既定のトランスポートは変えず、名前付きパイプへの自動の切り替えも行いません。名前付きパイプを明示的に指定する回避策を案内します。
- `SIO_AF_UNIX_GETPEERPID` の `WSAIoctl` のすべての失敗で、`CPLAT_ERR_UNSUPPORTED` を返します。相手が別のユーザーだった場合の `CPLAT_ERR_PERMISSION_DENIED` と区別します。一時的な失敗も `CPLAT_ERR_UNSUPPORTED` になることを、結果コードの説明に明記します。
- 機能仕様には、対象を Windows 10 (1903 以降) または Windows 11 とし、実機で確認した版 (10.0.26300)、公開の報告による確認 (1903、1909、2004)、未確認の版 (1803、1809) を分けて記載します。
- 古い版での実機の確認は行わず、未確認と明記して進めます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-006](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-006-接続相手の確認が使えない-windows-の版での扱い) | A: 拒否を維持し、診断と手動の回避策の案内を整える (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-007](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-007-対応する-windows-の版の記載) | A: 1903 以降を対象とし、実機の確認、公開の報告、未確認の版を分けて記載する (推奨) | なし | 決定を補足 (版の記載を追加) |
| 2026-12-05 09:23 | [Q-008](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-008-接続相手の確認の失敗の結果コード) | B: `WSAIoctl` のすべての失敗で `CPLAT_ERR_UNSUPPORTED` にする (推奨) | なし | 決定を補足 (結果コードを追加) |
| 2026-12-05 09:23 | [Q-009](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-009-古い-windows-の版での実機確認) | A: 実機の確認は行わず、未確認と明記して進める (推奨) | なし | 決定を補足 (実機の確認を行わないことを追加) |

## LADR-004 版の不一致の応答の届け方

決定者: Tetsuo Honda  
最終更新日: 2026-12-06

### 背景と課題

サーバーは、版だけが異なる要求に「版の不一致」の応答を 1 つ返し、要求の残りを読まずに接続を閉じます。Windows のソケットは、未読のデータを残して閉じると接続のリセットになり、先に送った応答が相手で失われる場合があります (対策元の BL-010)。対策の方式と、応答の後に受信を読み捨てる時間の上限を決める必要がありました。

### 得られた事実

- 版の不一致の応答は `prod/libsrc/process_orchestration/ipc/ipc_server.c` の 829 行から 843 行で、先頭の 8 バイト (`POS_IPC_FRAME_PREFIX_SIZE`) を読んだ時点で返します。要求の残りは未読で残ります。
- 同じ原因の別の経路 (ペイロードの確保の失敗) は、Windows の CI (run 46913374712) でテストが失敗し、読み捨ててから応答する形に修正済みです。版の不一致の経路は、相手の版のヘッダーを信頼できないため、読み捨てる量を決められません。
- 版の不一致のテスト (`IpcLinuxRawTest.VersionMismatchIsReportedThenClosed`) は Linux だけで、Windows での失敗は観測していません。名前付きパイプで同じ事象が起きるかは未確認です。
- トランスポートの操作の表 (`prod/include_internal/process_orchestration/ipc_transport.h`) には、送信側だけを閉じる操作がありません。
- サーバーには、1 要求の送受信の期限 `io_timeout` (既定 5 秒) があり、超えた接続は I/O スレッドの見回りで閉じられます。
- 名前付きパイプには、送信側だけを閉じる OS の操作がありません。名前付きパイプの接続を閉じる処理 (`ipc_transport_pipe_windows.c` の `pipe_win_conn_close`) は、`CancelIoEx` の後に `CloseHandle` を呼び、`FlushFileBuffers` と `DisconnectNamedPipe` は呼びません。サーバーの受信は、I/O スレッドの 1 本が全接続を扱います。
- 未読のデータを残して閉じた場合の動作の根拠は、[RFC 2525 の 2.17](https://www.rfc-editor.org/rfc/rfc2525#section-2.17) と [Graceful Shutdown, Linger Options, and Socket Closure](https://learn.microsoft.com/en-us/windows/win32/winsock/graceful-shutdown-linger-options-and-socket-closure-2) です。

### 決定

- 版の不一致の応答の後に、送信側だけを閉じ、相手が閉じるか期限が来るまで受信を読み捨ててから、接続を閉じます。
- トランスポートの操作の表に、送信側を閉じる操作を追加し、3 つのトランスポート (Linux の Unix ドメイン ソケット、Windows の Unix ドメイン ソケット、名前付きパイプ) に実装します。名前付きパイプの送信側を閉じる操作は、何もせずに成功を返し、期限付きの読み捨てだけを行います。`FlushFileBuffers` による相手の読み取りの待機は行いません。
- 読み捨ての期限は、既存の `io_timeout` を使います。新しい設定と公開 API の変更は加えません。
- Windows の版の不一致のテストを加えて確かめます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-010](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-010-版の不一致の応答を確実に届ける方式) | A: 応答の後に送信側を閉じ、期限付きで読み捨ててから閉じる。3 つのトランスポートに実装する (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-011](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-011-版の不一致の応答の後の読み捨ての期限) | A: 既存の `io_timeout` を使う (推奨) | なし | 決定を補足 (読み捨ての期限を追加) |
| 2026-12-06 11:25 | [Q-031](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-031-名前付きパイプで版の不一致の応答を届ける方法) | A: 送信側を閉じる操作は何もせず、期限付きの読み捨てだけを行う (推奨) | なし | 決定を補足 (名前付きパイプの実装を追加) |

## LADR-005 単体テストの条件網羅の充足の範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-08

### 背景と課題

前の案件で新設または分割した 7 つの単体テストのディレクトリは、対象のソースの全体の条件網羅 (C2) を満たしていません (対策元の BL-009)。この案件の範囲に含めるかと、テストから到達できない条件の扱いを決める必要がありました。

### 得られた事実

- 2026-12-02 の Linux の計測の未到達の分岐は、`ipcServerTest` が 251 のうち 105、`ipcClientTest` が 90 のうち 84、`orchestratorClientTest` が 95 のうち 77、`ipcTransportUnixLinuxTest` が 212 のうち 128 です (対策元の着手前の調査)。この案件の検討では、計測をやり直していません。
- 条件網羅の計測の正本は、Linux の gcov と gcovr です。Windows の OpenCppCoverage は行の網羅だけのため、Windows 専用の 3 つ (`ipcTransportUnixWindowsTest`、`ipcTransportPipeWindowsTest`、`ipcWinSecurityTest`) は、実測で完了を判定する手段がありません。
- `framework/testfw/docs/how-to-test.md` の「到達できない条件への対処」は、inject、mock の順に試し、それでも到達できない条件は理由をテスト コードのコメントに残すと定めています。

### 決定

- Linux で計測できる 4 つ (`ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest`) の条件網羅を、この案件で充足します。Windows 専用の 3 つは、残課題に残します。
- 到達できない条件が見つかった場合は、製品のソースを変えず、条件ごとに理由を確かめて、規範の定める場所に記録します。
- 事前の条件により到達できない製品のソースの条件 (残課題 BL-012) は、移設の際にそのまま移し、テスト ファイル末尾の理由コメントとあわせて残課題に残します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:23 | [Q-012](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-012-単体テストの条件網羅の充足の範囲) | A: Linux で計測できる 4 つを充足し、Windows 専用の 3 つは残課題に残す (推奨) | なし | 新規に決定 |
| 2026-12-05 09:23 | [Q-013](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-013-到達できない条件の扱い) | A: 製品のソースは変えず、理由を確かめて記録する (推奨) | なし | 決定を補足 (到達できない条件の扱いを追加) |
| 2026-12-08 05:42 | [Q-048](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-048-残課題-bl-012-の到達できない条件の扱い) | A: そのまま移して残課題に残す (推奨) | なし | 決定を補足 (BL-012 の到達できない条件の移設時の扱いを追加) |

## LADR-006 汎用 IPC の cplat_ipc への移設

決定者: Tetsuo Honda  
最終更新日: 2026-12-08

### 背景と課題

汎用 IPC 層 (`pos_ipc_*`) を cplat へ移す件 (対策元の BL-005) は、共通サービス空間 (対策元の BL-004) の API の確定の後に libcplat へ統合すると、過去の案件で決まっていました。2026-12-05 に、ユーザーから「このサブ機能は、libcplat から分離し、libcplat_service などの別 DLL にしたほうが何かと良い」という提案があり、格納先、収める範囲、名前、この案件で扱うかを決める必要がありました。

### 得られた事実

- 汎用 IPC は、この app の静的ライブラリ `libprocess_orchestration` の中の `prod/libsrc/process_orchestration/ipc/` にあります (`.c` が 9 ファイル)。同じライブラリに、オーケストレーターの部分 (`orchestrator/` の 2 ファイル) があります。
- IPC のソースとヘッダーが取り込む cplat のヘッダーは、すべて公開ヘッダー (`cplat/base`、`cplat/clock`、`cplat/crt`、`cplat/net/byteorder.h`、`cplat/sync`、`cplat/win32`) です。cplat の内部ヘッダー (`app/cplat/prod/include_internal/`) には依存していません。
- libcplat は 1 つの共有ライブラリです (`app/cplat/prod/libsrc/cplat/`。Windows は `CPLAT_EXPORTS` の DLL、Linux は `exports.map` で公開シンボルを限定)。`app/cplat/prod/libsrc/makelocal.mk` の `SUBDIRS` には、`cplat` と `cplat_eventlog_messages` があります。
- cplat のサービスの機能 (`app/cplat/prod/libsrc/cplat/service/`) は、cplat の内部ヘッダーに依存しています。
- 現在の IPC の公開関数は 9 個で、接頭辞は `pos_ipc_*`、公開ヘッダーは `prod/include/process_orchestration/ipc.h` です。
- 現在の公開関数の呼び出し規約 `POS_API` は、Windows で `__cdecl` です (`prod/include/process_orchestration/export.h` の 31 行)。cplat の `CPLAT_API` は、Windows で `__stdcall` です (`app/cplat/prod/include/cplat/cplat_export.h`)。cplat の公開のコールバック型は、呼び出し規約を付けていません。
- `app/cplat/prod/runtime-bundle.mk` は、cplat の実行時ライブラリを app の `prod/cbin` へ複製する断片で、5 つの app (`cplat`、`process-orchestration-sample`、`service-sample`、`struct-meta`、`tutorial`) の `prod/makelocal.mk` が取り込みます。IPC を使う app は `process-orchestration-sample` だけです。
- `app/cplat/prod/include/cplat.h` は、カテゴリの公開ヘッダーを 58 行の `#include` で取り込みます。

### 決定

- 汎用 IPC を、cplat のリポジトリの中の、libcplat とは別の DLL へ移します。cplat の `prod/libsrc/` のサブフォルダーとして、別のコンポーネントにします。
- 別の DLL には、汎用 IPC だけを収めます。cplat のサービスの機能は libcplat に残し、オーケストレーターはこの app に残します。
- ライブラリの名前は `cplat_ipc` (`libcplat_ipc.so`、`libcplat_ipc.dll`)、公開 API の接頭辞は `cplat_ipc_*`、公開ヘッダーは `cplat/ipc/ipc.h` とします。
- 移設は、この案件で行います。共通サービス空間 (対策元の BL-004) の確定の後に統合するという過去の決定 (`261130-process-orchestration-sample-remaining-backlog-discussion.md` の Q-002 の回答 A) を変更します。
- `cplat_ipc` の公開関数の Windows の呼び出し規約は、cplat の `CPLAT_API` と同じ `__stdcall` にします。
- `libcplat_ipc` の実行時の配置は、利用する app だけが選んで複製します。cplat を使うすべての app へは配りません。選択は、`app/cplat/prod/runtime-bundle.mk` を取り込む前に変数 `CPLAT_RUNTIME_BUNDLE_IPC := 1` を設定する方式とします。
- 一括のヘッダー `cplat.h` には `cplat/ipc/ipc.h` を含めません。利用側が個別に取り込みます。Doxygen のグループ定義 `@defgroup CPLAT_IPC` は、`cplat.h` のグループ一覧のコメントに置きます。
- OS から見える IPC の既定の名前や接頭辞に含まれる `pos` は、PoC 固有でない名前へ変えます。既定の名前空間は `"cplat-ipc"` とし、Linux の抽象名前空間の接頭辞は `cplat-ipc-u<euid>-<ns>-<inst>-<target>` および `cplat-ipc-c-<hash>-<ns>-<target>`、Windows の Unix ドメイン ソケットの排他ミューテックス名は `Global\cplat-ipc-<hash>` とします。
- cplat へ移すテストが明示している名前空間 `"pos"` も、既定の名前空間と同じ `"cplat-ipc"` へ替えます。
- 電文ヘッダーの署名の値 (`CPLAT_IPC_INTERNAL_FRAME_MAGIC`) は `0x43504943U` (`"CPIC"`) とし、プロトコルの版 (`CPLAT_IPC_INTERNAL_FRAME_VERSION`) は現在の値 `2U` を維持します。
- 内部の関数・型・マクロの識別子の接頭辞は、既存の `cplat_internal_*` に倣い `cplat_ipc_internal_*` (マクロは `CPLAT_IPC_INTERNAL_*`) とします。
- 内部ヘッダーは、集約のヘッダー `app/cplat/prod/include_internal/cplat_ipc_internal.h` と、ディレクトリ `app/cplat/prod/include_internal/cplat_ipc/` (`ipc_protocol.h`、`ipc_transport.h`、`ipc_win_security.h`) に置きます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:26 | 対話での提案 ([Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先) の Context に転記) | 選択なし (提案) | 「このサブ機能は、libcplat から分離し、libcplat_service などの別 DLL にしたほうが何かと良い」 | 提案を Q-014 から Q-017 に分けて確認 |
| 2026-12-05 09:32 | [Q-014](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-014-汎用-ipc-を-cplat-へ移す際の格納先) | A: cplat のリポジトリの中の、libcplat とは別の DLL にする (推奨) | 「libsrc のサブフォルダーはサポート済みであり、抽象化ではあるが、ややアプリケーション寄りの ipc は別のコンポーネントにしておいたほうがよいだろう。」 | 新規に決定 |
| 2026-12-05 09:32 | [Q-015](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-015-別の-dll-に収める範囲) | A: 汎用 IPC だけを収める (推奨) | なし | 決定を補足 (収める範囲を追加) |
| 2026-12-05 09:32 | [Q-016](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-016-別の-dll-の名前) | A: `cplat_ipc` (接頭辞 `cplat_ipc_*`、ヘッダー `cplat/ipc/ipc.h`) にする (推奨) | なし | 決定を補足 (名前を追加) |
| 2026-12-05 09:32 | [Q-017](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-017-この案件で扱う範囲) | B: この案件で、別の DLL への移設まで行う (推奨は A: この案件では移設せず、方針を改めるだけにする) | なし | 決定を補足 (この案件で移設すること、過去の決定の変更を追加) |
| 2026-12-05 16:31 | [Q-023](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-023-公開関数の呼び出し規約) | A: cplat の `CPLAT_API` と同じ規約 (`__stdcall`) にする (推奨) | なし | 決定を補足 (呼び出し規約を追加) |
| 2026-12-05 16:31 | [Q-026](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-026-libcplat_ipc-の実行時の配置) | B: 利用する app だけが選んで複製する (推奨) | なし | 決定を補足 (実行時の配置を追加) |
| 2026-12-05 16:31 | [Q-027](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-027-一括のヘッダーへの取り込み) | B: `cplat.h` には含めず、利用側が個別に取り込む (推奨) | なし | 決定を補足 (一括のヘッダーの扱いを追加) |
| 2026-12-08 05:42 | [Q-038](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-038-windows-の-dll-の名前) | A: makefw の既定の `libcplat_ipc.dll` にし、LADR-006 の記載を直す (推奨) | なし | 決定を補足 (Windows の DLL 名を `libcplat_ipc.dll` に修正) |
| 2026-12-08 05:42 | [Q-039](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-039-os-から見える名前に含まれる-pos-を変えるか) | B: `cplat-ipc` などへ変え、PoC 固有の名前を除く (推奨) | なし | 決定を補足 (OS から見える名前の `pos` を変更) |
| 2026-12-08 05:42 | [Q-040](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-040-runtime-bundle-で-cplat_ipc-を選ぶ方式) | B: `runtime-bundle.mk` を取り込む前に変数 (`CPLAT_RUNTIME_BUNDLE_IPC := 1` など) を設定して選ぶ (推奨) | なし | 決定を補足 (runtime-bundle の選択方式を追加) |
| 2026-12-08 05:42 | [Q-041](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-041-cplat_ipc-グループの定義の置き場所) | A: `cplat.h` のグループ一覧コメントに置く (`#include` はしない) (推奨) | なし | 決定を補足 (Doxygen の `CPLAT_IPC` グループの定義の置き場所を追加) |
| 2026-12-08 05:42 | [Q-043](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-043-内部の識別子の接頭辞) | A: `cplat_ipc_internal_*` (`cplat_internal_*` に倣う) にする (推奨) | なし | 決定を補足 (内部の識別子の接頭辞を追加) |
| 2026-12-08 05:42 | [Q-046](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-046-内部ヘッダーの置き場所) | C: その他 (推奨は B) | 「`app/cplat/prod/include_internal/cplat_ipc_internal.h`, `app/cplat/prod/include_internal/cplat_ipc/` に置くのが自然かと思うがいかがか。」 | 決定を補足 (内部ヘッダーの置き場所を追加) |
| 2026-12-08 08:48 | [Q-050](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-050-電文の署名の値-pos_ipc_frame_magic-を変えるか) | A: 値を変え、cplat の IPC に合った値 (例: `0x43504943U`、`"CPIC"`) にする (推奨) | なし | 決定を補足 (電文の署名の値を追加) |
| 2026-12-08 08:48 | [Q-056](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-056-移すテストが明示している名前空間-pos-の置き換え先) | A: 既定の名前空間と同じ `"cplat-ipc"` へ替える (この Q に推奨はなし) | 「先行する他の例を参照して判断してほしい。」 | 決定を補足 (移すテストが明示する名前空間の置き換え先を追加) |

## LADR-007 移設の進め方と検証の範囲

決定者: Tetsuo Honda  
最終更新日: 2026-12-08

### 背景と課題

この案件で汎用 IPC を `cplat_ipc` へ移すと決まったため、不具合の修正との順序、機能仕様の要件 ID と UUID の扱い、テストの移し方、移設の後の Windows の検証の範囲を決める必要がありました。

### 得られた事実

- 不具合の修正の対象の 3 ファイル (`ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_windows.c`) は、すべて移設の対象です。
- IPC の要件は `docs/functional-spec/ipc.md` にあります。cplat の機能仕様は `app/cplat/docs/functional-spec/` に、機能のカテゴリごとのファイルがあります。cplat の要件 ID は `CPLAT-<CATEGORY>-<TYPE>-NNN` の形式で、カテゴリはファイル名と一対一で対応します (`app/cplat/docs/functional-spec-guideline.md`)。
- この app の `test/src/libprocess_orchestrationTest/` には、IPC のテストが 7 ディレクトリ (`ipcClientTest`、`ipcServerTest`、`ipcTransportPipeWindowsTest`、`ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcUnitTest`、`ipcWinSecurityTest`) と、オーケストレーターのテスト (`orchestratorClientTest`) があります。結合テストは `test/src/integration/` にあります。
- cplat の単体テストは `app/cplat/test/src/libcplatTest/` にあり、公開シンボルの確認は `libcplatTest/exportTest` です。
- cplat の Windows の全体テストは、約 2 時間かかります。IPC の Windows のテストは、WSL ではコンパイルできません。

### 決定

- 先に、この app の中で不具合を直し、テストの合格を確かめます。その後に、振る舞いを変えずに `cplat_ipc` へ移します。
- 最終仕様は、「修正の段階」(不具合の修正、メモリの確保の関数の置き換え、条件網羅の充足) と「移設の段階」の 2 つに分けます。修正の段階の最終仕様を先に作成して承認を受け、移設の段階の最終仕様は後で作成して、あらためて承認を受けます。
- 成果物の承認 (第 3 ゲート) は 1 回にまとめ、移設の段階の完了時に、案件全体 (修正の段階と移設の段階) の成果物について受けます。修正の段階の完了時には成果物の承認を受けず、対策元の項目の状態は、移設の段階の完了まで「対応中」のままにします。
- 全体としては cplat であり、カテゴリ ipc だけが cplat のサブ DLL である、という概念で扱います。
- 機能仕様の要件 ID と UUID は、cplat の側で新しく採番します。この app の仕様は、cplat の仕様を参照する形にします。
- IPC の単体テスト 6 ディレクトリ (`ipcTransportPipeTest` を含む) を cplat の `test/src/libcplat_ipcTest/` へ、結合テスト `ipcIntegrationTest` を `app/cplat/test/src/integration/ipc/ipcIntegrationTest` へ移し、`cplat_ipc` の公開シンボルの確認を加えます。この app には、`orchestratorClientTest` と `orchestrationE2ETest` を残します。
- IPC 層固有の検証の記録と観点は `app/cplat/docs/ipc-manual-verification.md` へ移し、この app の `docs/verification-guide.md` にはオーケストレーターの手順を残して cplat 側へリンクします。
- `ipc_endpoint.c` で `cplat_snprintf` の戻り値を文字数として扱っている誤用 (5 か所) は、移設の際に直し、結果コードを判定したうえで `strlen` で長さを検査する形へ改めます。
- 移設の後の Windows の検証は、Windows 側のセッションで、`cplat_ipc` のテスト、cplat の `exportTest`、この app のテストだけを実行します。libcplat の全体テストは CI に任せます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 09:38 | [Q-018](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-018-移設と不具合の修正の順序) | A: 先に、この app の中で不具合を直し、その後に振る舞いを変えずに移す (推奨) | なし | 新規に決定 |
| 2026-12-05 09:38 | [Q-019](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-019-機能仕様の要件-id-と-uuid-の扱い) | A: cplat の側で新しく採番し、この app の仕様は cplat の仕様を参照する (推奨) | 「全体としては cplat であり、カテゴリ ipc のみ cplat のサブ DLL である。という概念で扱うこと。」 | 決定を補足 (要件 ID と UUID の扱い、cplat のカテゴリとして扱う概念を追加) |
| 2026-12-05 09:38 | [Q-020](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-020-テストの分け方) | A: IPC のテストを cplat の `libcplat_ipcTest` へ移し、この app にはオーケストレーターと結合のテストを残す (推奨) | なし | 決定を補足 (テストの分け方を追加) |
| 2026-12-05 09:38 | [Q-021](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-021-windows-の検証の範囲) | A: `cplat_ipc` のテスト、`exportTest`、この app のテストだけを実行し、全体は CI に任せる (推奨) | なし | 決定を補足 (Windows の検証の範囲を追加) |
| 2026-12-05 16:31 | [Q-028](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-028-最終仕様の段階の分け方) | A: 2 つの段階に分け、修正の段階の最終仕様を先に作成して承認を受ける (推奨) | なし | 決定を補足 (最終仕様の段階の分け方を追加) |
| 2026-12-06 11:25 | [Q-032](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-032-成果物の承認の単位) | B: 1 回にまとめ、移設の段階の完了時に、案件全体の成果物の承認を受ける (推奨は A: 2 回に分ける) | なし | 決定を補足 (成果物の承認の単位を追加) |
| 2026-12-08 05:42 | [Q-035](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-035-cplat_snprintf-の戻り値の誤用の扱い) | A: 移設の際に直し、結果コードの判定と `strlen` で長さを検査する (推奨) | なし | 決定を補足 (`cplat_snprintf` の戻り値の誤用の修正を追加) |
| 2026-12-08 05:42 | [Q-045](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-045-テストの分け方の読み替えと-ipcintegrationtest-の移し先) | A: `ipcIntegrationTest` は `app/cplat/test/src/integration/ipc/ipcIntegrationTest` へ移し、この app には `orchestratorClientTest` と `orchestrationE2ETest` を残す (推奨) | なし | 決定を補足 (`ipcIntegrationTest` の移し先とテストの分け方の読み替えを追加) |
| 2026-12-08 08:48 | [Q-054](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-054-verification-guidemd-の-ipc-の検証手順の置き場所) | A: IPC 固有の検証記録と観点を cplat 側 (例: `app/cplat/docs/ipc-manual-verification.md`) へ移し、この app にはオーケストレーターの手順を残して cplat 側へリンクする (推奨) | なし | 決定を補足 (IPC 固有の検証記録と観点の移し先を追加) |

## LADR-008 移設の前に行う cplat の規範への適合

決定者: Tetsuo Honda  
最終更新日: 2026-12-08

### 背景と課題

汎用 IPC を「振る舞いを変えずに」cplat へ移すと決めた一方で、IPC のソースには、cplat の規範に合わない記述 (標準のメモリの確保の関数の直接の呼び出し) と、cplat の既存の処理と目的が重なる処理 (期限の計算、ユーザーの取得と比較) があります。これらを置き換えるか、置き換える場合はいつ行うかを決める必要がありました。

### 得られた事実

事実は、ルート 71e500cb、`app/cplat` 55a19892 で確かめました。

- 移設の対象の IPC のソースは、`prod/libsrc/process_orchestration/ipc/` の `.c` の 9 ファイルです。このうち 6 ファイルに、`malloc`、`calloc`、`free` の呼び出しを含む行が合計 72 行あります。
- `app/cplat/docs/coding-guideline.md` の標準関数の代替の表 (569 行から 571 行) は、これらを `cplat_malloc` 系と `cplat_free` へ置き換えると定めています。
- IPC のテストは、testfw の `mock_libc` で確保の失敗を注入しています。`mock_cplat` には、`cplat_malloc`、`cplat_calloc`、`cplat_free` の mock があります。
- cplat の公開ヘッダー (`app/cplat/prod/include/cplat/`) に、待機の期限を計算する関数はありません。`deadline` を名前に含む公開の宣言は、`runtime/process_priority_linux.h` のスケジューリングのパラメーターだけです。期限の計算は、内部ヘッダー `app/cplat/prod/include_internal/cplat/base/wait_deadline.h` にあります。`ipc_deadline.c` の 5 つの関数 (19、31、68、109、145 行) は、すでに cplat の公開の時計の関数 (`cplat_monotonic_time_now`、`cplat_monotonic_time_add_timespan` など) で実装されています。
- cplat の公開のアカウントの関数 (`app/cplat/prod/include/cplat/account/account.h`) は、現在のプロセスのアカウントの取得 (`cplat_account_get_current`、117 行)、文字列への変換 (`cplat_account_id_to_string`、214 行)、比較 (`cplat_account_id_equals`、252 行) を持ちます。PID を指定して別のプロセスのアカウントを取得する関数、ソケットの接続相手のアカウントを取得する関数、所有者だけに許可するセキュリティ属性を作る関数は、公開ヘッダーにありません。
- cplat と重なる処理と、置き換え先の有無は、次のとおりです。

Table: cplat と重なる処理と置き換え先

| 処理 | 場所 | cplat の公開関数 | 扱い |
| --- | --- | --- | --- |
| 時間幅の検査、期限の計算、残り時間、待機のミリ秒への変換 | `ipc_deadline.c` の `pos_ipc_timespan_is_valid_timeout` (19 行)、`pos_ipc_deadline_from_timeout` (31 行)、`pos_ipc_deadline_remaining` (68 行)、`pos_ipc_timespan_to_wait_ms` (109 行)、`pos_ipc_deadline_remaining_ms` (145 行) | なし (内部ヘッダーだけ) | 置き換えない。残課題 |
| 現在のユーザーの SID の文字列の取得 (Windows) | `ipc_win_security.c` の `pos_ipc_win_get_current_user_sid_string` (38 行)。呼び出しは `ipc_transport_unix_windows.c` の 1340 行 | `cplat_account_get_current` と `cplat_account_id_to_string` | 置き換えの候補。出力は UTF-8 で、現在の関数はワイド文字のため変換が要る。書式の一致は未確認 |
| 現在のユーザーの実効 uid の取得 (Linux、アドレスの組み立て) | `ipc_endpoint.c` の 305 行の `geteuid()` | `cplat_account_get_current` と `cplat_account_id_to_string` (Linux は符号なし 10 進) | 置き換えの候補 |
| 相手のプロセスのユーザーが自身と同じことの確認 (Windows) | `ipc_win_security.c` の `pos_ipc_win_verify_process_user` (143 行)。呼び出しは `ipc_transport_pipe_windows.c` の 352 行、`ipc_transport_unix_windows.c` の 1133 行 | 自身の側と比較はあり。PID を指定した取得はなし | 置き換えない。残課題 |
| 接続相手の実効 uid が自身と同じことの確認 (Linux) | `ipc_transport_unix_linux.c` の 945 行から 955 行 (`SO_PEERCRED` と `geteuid()`) | 自身の側と比較はあり。接続相手の取得はなし | 置き換えない。残課題 |
| 所有者だけに許可するセキュリティ属性の作成 (Windows) | `ipc_win_security.c` の `pos_ipc_win_make_owner_security` (90 行)。呼び出しは `ipc_transport_pipe_windows.c` の 1003 行、`ipc_transport_unix_windows.c` の 1351 行 | なし | 置き換えない。残課題 |

- 上の表のほかに重なる処理があるかの網羅の調査は、行っていません。
- 確保の失敗の注入に関わる記述は、IPC とオーケストレーターのテストの 7 ディレクトリに約 49 行あります (検索による概算)。Windows では、`mock_cplat` を使うテストは cplat のインポート ライブラリをリンクできず、`ipcTransportPipeWindowsTest` と同じ形 (IPC のソースの直接の取り込みと `/DCPLAT_STATIC`) にする必要があります。
- オーケストレーターのソース (`prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c`) にも確保の関数の呼び出しを含む行が 2 行ありますが、移設の対象ではありません。

### 決定

- メモリの確保の関数は、移設の前に、この app の中で `cplat_*` へ置き換えてテストを通し、その後に移します。`mock_cplat` の拡張を先に行い、置き換えとテストの合格を済ませてから移設へ進みます。
- 確保の失敗の注入は、`mock_cplat` に呼び出し元の情報を渡す確保の関数 (`cplat_calloc_caller` など) と有効化マクロ (`MOCK_CPLAT_ENABLE_CALLER`) を加え、実ライブラリをリンクしないテスト構成と合わせて移します。各単体テストに重複する確保の注入の補助関数 (`record_free`、`fail_nth_calloc`、`fail_nth_malloc`) は、共通のテストのヘッダーへまとめます。
- `mock_cplat` への `*_caller` 関数の追加に合わせ、正本の `app/cplat/docs/mock-cplat-guideline.md` に加えて `create-mock-cplat-mock` スキルにも、`MOCK_WEAK_IMPL` を使わない例外と正本への参照先を追記します。
- cplat の規範との差のうち、違反ではない任意の 4 件 (`Sleep`、リアクターの `poll` の `EINTR`、ワイド文字の書式化、`windows.h` の直接の取り込み) も、移設の際に揃えます。
- Linux の非ブロッキングの `connect` が `EINTR` を返した場合も、移設の際に cplat の規範に合わせて書き込み可能待ちと `SO_ERROR` の確認で完了を判定するよう直し、単体テストを加えます。
- cplat と重なる処理は、cplat の公開 API で置き換えられる部分だけ、移設の際に置き換えます。`cplat_ipc` は cplat の公開関数だけを利用し、cplat の内部ヘッダーは使いません。現在のユーザーの取得を `cplat_account_get_current` へ置き換える際は、現在の動作と完全に同じ対象を取得するため、Linux は `CPLAT_ACCOUNT_CURRENT_EFFECTIVE`、Windows は `CPLAT_ACCOUNT_CURRENT_REAL` を指定します。
- 公開関数の不足などで置き換えられない部分は、残課題とします (`261205-process-orchestration-sample-backlog-phase3-backlog.md` の BL-002 と BL-003)。
- 待機の期限の計算 (BL-001) は、移設の段階で cplat の `clock` に公開の期限計算関数を加えるとともに、cplat の内部の `wait_deadline.h` も公開関数と統合して期限の計算を 1 つにまとめます。`cplat_ipc` と `orchestrator-parent/main.c` はこの公開関数を使います。内部の `wait_deadline.h` は削除し、libsrc の呼び出しを公開関数へ直接置き換えます。時間幅 0 の期限は、時計を読まずに「待たない」とし、公開の型にその印を持たせます。残り時間のミリ秒は公開関数が `INT32_MAX` で飽和させ、より小さい上限が要る呼び出し元は自分で比べます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 16:31 | [Q-022](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-022-移設の際のメモリの確保の関数の扱い) | C: 移設の前に、この app の中で置き換えてテストを通し、その後に移す (推奨) | なし | 新規に決定 |
| 2026-12-05 16:31 | [Q-024](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-024-cplat-と重なる処理の整理) | B: cplat の公開 API で置き換えられる部分だけ、置き換える (推奨は A: そのまま移し、重なりの整理は残課題にする) | 「cplat + cplat_ipc = 全機能であり、cplat の公開関数のみを利用すべきだから。ただし、公開関数に不足があるなど、最終的に整理が必要な課題が残る場合は、残課題とする。」 | 決定を補足 (重なる処理の置き換えと、置き換えられない部分の残課題への記録を追加) |
| 2026-12-06 11:25 | [Q-029](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-029-メモリの確保の関数を置き換える時期) | B: 修正の段階の中で、不具合の修正の後、条件網羅の充足の前に行う (推奨) | なし | 決定を補足 (置き換えの時期を追加) |
| 2026-12-08 00:17 | 実施の結果 (作業 4.6、4.7) | なし (ユーザーの判断を要しない記録) | なし | 決定どおりには実施できていない。確保の関数の置き換え (F6) は、`mock_cplat` の確保の関数が呼び出し元の情報を持たず、Linux では cplat の内部の確保も mock を通るため、既存の注入の値と確認の内容のままでは移せないと分かり、実施していない (残課題 BL-011)。ユーザーの自走の指示により問い合わせず、条件網羅の充足 (F5) は `mock_libc` の注入のまま先に行った。扱いは移設の段階の事前の調査 (作業 5.1) の確認項目で決める |
| 2026-12-08 05:42 | [Q-033](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-033-確保の失敗の注入を-mock_cplat-へ移す方式) | A: `mock_cplat` に呼び出し元の情報を渡す確保の関数と有効化マクロ (`MOCK_CPLAT_ENABLE_CALLER`) を加え、実ライブラリをリンクしないテスト構成と合わせる (推奨) | なし | 決定を補足 (`mock_cplat` への確保の失敗の注入の移行方式を追加) |
| 2026-12-08 05:42 | [Q-034](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-034-確保の関数の置き換えを行う時期) | A: 移設の前に、この app の中で置き換えてテストを通す (LADR-008 の決定どおり) (この Q に推奨はなし) | なし | 決定を補足 (確保の関数の置き換えを移設の前にこの app の中で行うことを再確認) |
| 2026-12-08 05:42 | [Q-036](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-036-規範との差のうち任意の項目を移設で揃えるか) | A: 任意の 4 件も移設の際に揃える (推奨は B) | なし | 決定を補足 (規範との差のうち任意の 4 件も移設で揃えることを追加) |
| 2026-12-08 05:42 | [Q-037](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-037-現在のユーザーの取得で-os-ごとに-real-と-effective-を分けるか) | A: Linux は `EFFECTIVE`、Windows は `REAL` にし、現在と完全に同じにする (推奨) | なし | 決定を補足 (現在のユーザーの取得での `EFFECTIVE` と `REAL` の使い分けを追加) |
| 2026-12-08 05:42 | [Q-044](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-044-確保の注入の補助の関数を共通のテストのヘッダーへまとめるか) | A: 共通のテストのヘッダーへまとめる (推奨) | なし | 決定を補足 (確保の注入の補助関数の共通ヘッダー化を追加) |
| 2026-12-08 05:58 | [Q-042](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-042-orchestrator-parent-の期限の計算) | A: BL-001 を解消し、cplat の公開関数を使う (推奨は C) | なし | 決定を補足 (`orchestrator-parent/main.c` の期限計算) |
| 2026-12-08 05:58 | [Q-047](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-047-残課題-bl-001-から-bl-003-を移設の段階で解消するか) | A: 3 件とも残課題のままにする (推奨)。Q-049 の回答により、BL-001 だけを解消する扱い (案 B に当たる) とした | なし | 決定を補足 (BL-002 と BL-003 は残課題のまま) |
| 2026-12-08 05:58 | [Q-049](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-049-bl-001-を移設の段階で解消するか) | A: BL-001 を移設の段階で解消する (推奨) | なし | 決定を変更 (BL-001 を残課題から外し、移設の段階で解消) |
| 2026-12-08 08:48 | [Q-051](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-051-非ブロッキングの-connect-の-eintr-の扱いを移設で直すか) | A: 移設の際に直し、`EINTR` でも書き込み可能待ちと `SO_ERROR` で完了を判定する (推奨) | なし | 決定を補足 (非ブロッキングの `connect` の `EINTR` の扱いを追加) |
| 2026-12-08 08:48 | [Q-052](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-052-mock_cplat-の-_caller-追加に合わせて-create-mock-cplat-mock-スキルを更新するか) | A: 正本のガイドラインと合わせて、`create-mock-cplat-mock` スキルにも `*_caller` の扱いを簡潔に追記する (推奨) | なし | 決定を補足 (`create-mock-cplat-mock` スキルの更新を追加) |
| 2026-12-08 08:48 | [Q-055](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-055-bl-001-の解消の範囲と内部-wait_deadlineh-の統合の扱い) | A: 移設の段階で、内部の `wait_deadline.h` も公開関数と統合する (推奨) | なし | 決定を補足 (cplat 内部の `wait_deadline.h` の統合を追加) |
| 2026-12-08 10:54 | [Q-057](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-057-期限の計算の統合での時間幅-0-の扱い) | A: 時計を読まずに「待たない」とする扱い (`wait_deadline.h`) にそろえる (推奨) | なし | 決定を補足 (期限の計算の統合の形を追加) |
| 2026-12-08 10:54 | [Q-058](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-058-内部の期限の計算を統合する形) | B: `wait_deadline.h` を削除し、呼び出しを公開関数へ直接置き換える (推奨) | なし | 決定を補足 (期限の計算の統合の形を追加) |
| 2026-12-08 10:54 | [Q-059](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-059-待機のミリ秒の上限を呼び出し元ごとに変える方法) | A: 公開関数は `INT32_MAX` で飽和させ、より小さい上限は呼び出し元で比べる (推奨) | なし | 決定を補足 (期限の計算の統合の形を追加) |

## LADR-009 cplat_ipc の公開関数の mock

決定者: Tetsuo Honda  
最終更新日: 2026-12-08

### 背景と課題

cplat の規則は、公開関数の追加と同じ変更で mock を加えることを求めています。`cplat_ipc` は libcplat と別の DLL のため、mock を既存の `mock_cplat` に加えるか、別に用意するかを決める必要がありました。

### 得られた事実

- `app/cplat/AGENTS.md` は、「公開関数を追加する場合は、`mock_cplat` にも同じ変更で mock を追加してください」と定めています。
- `mock_cplat` は、mock が未注入の場合に、実 libcplat の関数へ委譲します (`app/cplat/docs/mock-cplat-guideline.md`)。`app/cplat/test/libsrc/makepart.mk` は、`LIBS += cplat` を指定しています。
- 追加の対象の公開関数は 9 個です。

### 決定

- `cplat_ipc` の公開関数の mock は、既存の `mock_cplat` に加えず、別の mock ライブラリ `mock_cplat_ipc` として新設します。
- `mock_cplat_ipc` は両 OS でのビルドの確認だけにとどめ、実行時の実 `libcplat_ipc` への委譲の確認は将来の利用側のテストに委ねます。実行時の委譲が未確認であることは、残課題一覧に記録します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-05 16:31 | [Q-025](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-025-cplat_ipc-の公開関数の-mock-の置き場所) | B: 別の mock ライブラリ `mock_cplat_ipc` を新設する (推奨) | なし | 新規に決定 |
| 2026-12-08 08:48 | [Q-053](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-053-mock_cplat_ipc-の既定の委譲の動作をどう確かめるか) | C: ビルドの確認だけにとどめ、実行時の委譲の確認は将来の利用側テストに委ねる (推奨は A) | 「むやみにテストを増やすことは歓迎されない。最終的にサンプルを作成した場合は、そのテストで呼び出すことになる。」 | 決定を補足 (`mock_cplat_ipc` の確認範囲と残課題への記録を追加) |

## LADR-010 移設の段階で摘出した BL-014 と BL-015 の解消

決定者: Tetsuo Honda  
最終更新日: 2026-12-08

### 背景と課題

移設の段階の M5 の作業中に、`ipc_endpoint.c` の分岐の網羅を計測するテストがないこと (BL-014) と、`ws2_32` のリンクの指定が重複していること (BL-015) を摘出し、残課題一覧に記録しました。ユーザーから、この作業で解消できないかとの指示を受け、解消の方法を決める必要がありました。

### 得られた事実

- `app/cplat/prod/libsrc/cplat_ipc/ipc_endpoint.c` は、4 つのテスト (`ipcClientTest`、`ipcServerTest`、`ipcTransportUnixWindowsTest`、`ipcIntegrationTest`) の `ADD_SRCS` で取り込まれるだけで、どのテストの `TEST_SRCS` にもありません。gcov と gcovr は `TEST_SRCS` のソースだけを計測します。
- `ws2_32` のリンクは、`app/cplat/prod/include/cplat/base/windows_sdk.h` の `#pragma comment(lib, "ws2_32.lib")` で指定されています。libcplat 本体は、この指定だけに頼っています。`cplat_ipc` には、`ipc_transport_unix_windows.c` の同じ pragma と、`makepart.mk` の 8 か所の `LIBS += ws2_32` があります。

### 決定

- BL-014 と BL-015 を、移設の段階で解消します。
- `app/cplat/test/src/libcplat_ipcTest/ipcEndpointTest/` を新設し、`ipc_endpoint.c` を `TEST_SRCS` に置きます。ほかのテストの `ADD_SRCS` は変えません。
- `ipc_transport_unix_windows.c` の `ws2_32` の pragma と、`makepart.mk` の 8 か所の `LIBS += ws2_32` を削除し、`windows_sdk.h` の指定だけにします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-08 20:13 | [Q-060](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-060-bl-014-の-ipc_endpointc-の単体テストの置き方) | A: `ipcEndpointTest` を新設する (推奨) | 「A, B でどちらも推奨としてください。」(対話) | 新規に決定 |
| 2026-12-08 20:13 | [Q-061](261205-process-orchestration-sample-backlog-phase3-discussion.md#q-061-bl-015-の-ws2_32-のリンクの指定の整理の範囲) | B: pragma と `makepart.mk` の指定を削除し、`windows_sdk.h` の指定だけにする (推奨) | 同上 | 新規に決定 |
