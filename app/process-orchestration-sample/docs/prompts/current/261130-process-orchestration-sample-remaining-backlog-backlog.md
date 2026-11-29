<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-11-30 08:35:00 JST
最終更新エージェント: kiro / セッション ID: sess_99d7c6d5-982e-4a6a-8329-a2bba4f14201
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-remaining-backlog-overview.md` (全体管理文書)、`261130-process-orchestration-sample-remaining-backlog-design.md` (最終仕様)、`261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 プロセス サンプル残課題対策 残課題一覧

## 案件の識別

案件名: `261130-process-orchestration-sample-remaining-backlog`  
作成日: `2026-11-30`  
整理状態: 随時追記中

この文書は、見送る決定がなされた問題点や、作業中に潜在的な問題や別問題として判明したものの、今回は対策しなかった最終的な残渣 (残課題) を記録するための文書です。作業期間中は気付いた時点で随時追記し、設計および実装・検証作業がすべて完了した後に、再構築して整理します。今回の範囲外にした対策元の残課題は、整理の段階でこの文書へ転記します。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| [BL-001](#bl-001-名前付きパイプのリアクターの破棄で受け付けの-overlapped-を完了の前に解放する) | 名前付きパイプのリアクターの破棄で受け付けの OVERLAPPED を完了の前に解放する | 作業中摘出 | 高 | 検討中 |
| [BL-002](#bl-002-テストのコメントと検証手順書が過去の課題-id-を参照する) | テストのコメントと検証手順書が過去の課題 ID を参照する | 作業中摘出 | 低 | 検討中 |

## BL-001 名前付きパイプのリアクターの破棄で受け付けの OVERLAPPED を完了の前に解放する

### 概要と問題点

- **現状の事象**: `ipc_transport_pipe_windows.c` の `pipe_win_reactor_destroy` は、受け付けのパイプに `CancelIoEx` を呼んで閉じた直後に、受け付け用の OVERLAPPED (`reactor->accept_ov`) を含むリアクターを `free` します。`CancelIoEx` は完了を待たないため、OS が取り消しの完了の状態を、解放した領域へ書き込む可能性があります。
- **本来あるべき姿**: 取り消した受け付けの完了を受け取ってから、OVERLAPPED を含む領域を解放すること ([CancelIoEx](https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func) の戻り値の説明)。

### 経緯と見送り理由

- **摘出契機**: 案件の開始時の調査 (2026-11-30)。review-fix の BL-007 の現状を確かめる中で見つけました。
- **今回の見送り理由**: 見送りは未定です。対処の方針を [Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方) で確認しています。
- **継続作業での経緯と対処**: 検討中。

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
- **今回の見送り理由**: 見送りは未定です。扱いを [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) で確認しています。
- **継続作業での経緯と対処**: 検討中。

### 影響範囲とリスク

- **影響対象**: 上記のテストのソース 3 件と `docs/verification-guide.md`。テストの結果の Markdown は、テストの再実行で作り直されます。
- **放置した場合のリスク**: review-fix と 261130 の残課題一覧にも同じ番号があるため、参照先を取り違えます。残課題一覧が削除されると、参照先がなくなります。

### 推奨される対応策

- **恒久対応案**: 課題 ID の参照を消し、対応する機能仕様の ID がある場合は、その ID に置き換えます。
- **参考情報**: [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い)。
