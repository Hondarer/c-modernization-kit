<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-04 14:04:00 JST
最終更新エージェント: claude code (Opus 5.5。一括進行の統括 session_01KJc53RVYNGgfcitng7LYAm)
稼働 OS: Linux (WSL)
上流文書: `261130-process-orchestration-sample-backlog.md` (対策元の残課題一覧)、`../past/261128-process-orchestration-sample-review-fix-backlog.md` (対策元の残課題一覧)、`../past/261127-process-orchestration-sample-backlog.md` (対策元の残課題一覧)。削除されている場合があります。
下流文書: `261130-process-orchestration-sample-remaining-backlog-discussion.md` (検討用 Markdown)、`261130-process-orchestration-sample-remaining-backlog-lightadr.md` (簡易 ADR)、`261130-process-orchestration-sample-remaining-backlog-design.md` (最終仕様)、`261130-process-orchestration-sample-remaining-backlog-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261130 プロセス サンプル残課題対策 全体管理

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261130-process-orchestration-sample-remaining-backlog-discussion.md`) に、決定事項は簡易 ADR (`261130-process-orchestration-sample-remaining-backlog-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261130-process-orchestration-sample-remaining-backlog

検討用 Markdown の版: 3

状態: 完了 (2026-12-04、第 3 ゲート通過。ユーザーが対話で一括進行の 8 案件の成果物を承認)

## 作業 WBS と進捗管理

この案件の作業 WBS です。フェーズ 4 の作業項目は、最終仕様 (`261130-process-orchestration-sample-remaining-backlog-design.md`) の「作業の単位」に対応します。

凡例: ⏸ 未着手、🔁️ 実施中、🚫 ブロック中、⚠ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対象の残課題の現状をコードと文書で確認し、対策元の 3 つの `backlog.md` に継続案件の開始を記録)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 (Q-001 〜 Q-010) の作成、初期の簡易 ADR と当該作業の残課題一覧の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (版 1 の Q-001 〜 Q-010 は、2026-11-30 19:52 にすべて A で回答済み)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映 (LADR-004 〜 LADR-010)、WBS の見直し
    - ✅ 1.5. Windows のマージ後の前提の再確認 (ルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`) と、版 2 の確認項目 (Q-011) の作成
    - ✅ 1.6. 版 2 の Q-011 の回答の受付と記録 (2026-12-01 19:01 に A で回答済み。補足なし)
    - ✅ 1.7. Q-011 の回答の検証、簡易 ADR への決定事項の反映 (LADR-011 の追加と LADR-004 の範囲の更新)、WBS の見直し (フェーズ 4 の先頭に U0 を追加)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認 (回答から生じた論点は、既存の回答の範囲で決まるか、実装時の判定条件として最終仕様に定めたため、版 2 の質問は不要)
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答の一致を確認)
    - ✅ 2.3. 版 2 の Q-011 の解決の確認 (Q-001 〜 Q-011 がすべて解決済みで、観点別の確認に未解決がないこと、簡易 ADR の LADR-004 〜 LADR-011 が回答と一致することを確認。版 3 を合意版にして第 1 ゲートを再通過)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261130-process-orchestration-sample-remaining-backlog-design.md` の作成
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. Windows のマージ後の前提に合わせた最終仕様の改訂 (行番号、Doxygen の誘導マーカーの規範、時間の型、作業の単位ごとの対象ファイルと検証のコマンド)
    - ✅ 3.4. Q-011 の回答に合わせた最終仕様の改訂 (作業の単位の先頭に U0 を追加、空行の規則の受入条件を「指摘が 0 件」に変更、依存の表と図、Windows 側への依頼、作業対象、受入条件の整合)
    - ✅ 3.5. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート)。2026-12-02 にユーザーが対話で 2026-12-01 19:10 の版を承認
    - ✅ 3.6. 対策元の 3 つの `backlog.md` へ、確定した方針と状態を反映。`261130-process-orchestration-sample-backlog.md` の BL-001 と、review-fix の BL-003、BL-007、BL-009、BL-010 を「対応中」に、review-fix の BL-001、BL-002、BL-008 を「次フェーズへ転記」(転記先は当該作業の残課題一覧の BL-004) にした (2026-12-02)。`261127-process-orchestration-sample-backlog.md` の BL-001 と BL-002 は「次フェーズへ転記」のまま (転記先の review-fix 側で管理)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. U0 既存の空行の規則の指摘 11 件の修正 (Linux)。Windows でのビルドは U3b と U12 で確認
    - ✅ 4.2. U1 testfw の mock の追加 (Windows)。WSL 側で作成し、Windows でのビルドを Windows 側が確認
    - ✅ 4.3. U2 `ipcTransportTest` の分割 (Linux)
    - ✅ 4.4. U3a `reactor_drain` の操作の追加とサーバーの停止の手順 (Linux)
    - ✅ 4.5. U3b 名前付きパイプの `reactor_drain` と破棄 (Windows)
    - ✅ 4.6. U4 名前付きパイプの保護の 3 テスト (Windows)。最終仕様との差異あり (「反映と検証の記録」)
    - ✅ 4.7. U5 確保の失敗のテスト (Linux の 16 か所)。Windows での実行は U6 で確認
    - ✅ 4.8. U6 確保の失敗のテスト (Windows の 12 か所) と `pos_ipc_win_verify_process_user` の変更
    - ✅ 4.9. U7 `SIO_AF_UNIX_GETPEERPID` の調査 (Windows)。Windows 側の W2 で「使える」と判定 (結果は「反映と検証の記録」)
    - ✅ 4.10. U8 `AF_UNIX` の接続相手の確認の実装 (U7 で使える場合だけ。Windows)
    - ✅ 4.11. U9 性能の計測 (Windows)
    - ✅ 4.12. U10 既定のトランスポートの確定と反映 (Linux と Windows)。[Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) の回答 A (2026-12-02 10:50) で `AF_UNIX` を既定のままにする ([LADR-012](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-012-windows-の既定のトランスポート))。`verification-guide.md` に判定の理由を記録。コードは変えないため、テストは U12 で確認
    - ✅ 4.13. U11 過去の課題 ID の参照の整理 (Linux)
    - ✅ 4.14. 正本ドキュメントおよびコード コメントへの永続的知見の反映 (最終仕様の「知見の反映計画」の 6 項目を、`ipc_transport.h`、`ipc.h`、`ipc_win_security.h`、`ipc_transport_pipe_windows.c` と `ipc_transport_unix_windows.c` の `see:`、`docs/verification-guide.md` で確認)
    - ✅ 4.15. U12 全体の確認 (`make`、`make test`、`clang-format`、`check_c_topdown.py`、`check_c_doxygen_marker.py`、`check_c_blank_lines.py`、`text_style_jp.py`)。Linux: `make`、`make test`、静的検査 4 種、課題 ID の `grep`、Markdown の検査は合格。Windows: W1、U8、U9 の各段階で Windows 側が `make -C framework/testfw`、app の `make` と `make test` の合格を確認済み。CI はルート `b60643c5` の run 46826883799 で、ビルドとテストの全ジョブが成功
    - ✅ 4.16. 受入条件への適合確認
    - ✅ 4.17. 簡易 ADR の最終確認 (LADR-001 〜 LADR-012 と、解決済みの Q-001 〜 Q-012 の回答が一致)
    - ✅ 4.18. 残課題一覧の再構築と整理 (対策元の `backlog.md` の最終状態の確定)。当該作業の残課題一覧を整理済みにした (対策済み 3 件、未着手 6 件)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示。第 3 ゲートの承認は、統括の指示により全案件の完了時にまとめて受け付ける
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (2026-12-04、ユーザーが対話で承認)

## 対象と参照資料

対象成果物: 最終仕様の「作業対象 (更新予定の成果物)」のとおりです。

今回の対象範囲: review-fix の BL-007、BL-010、BL-003、BL-009 の前半、261130 の BL-001、当該作業の BL-001、BL-002、BL-006 (既存の空行の規則の指摘 11 件の修正) です ([LADR-004](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-004-今回の範囲と別案件の順序)、[LADR-011](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-011-既存の空行の規則の指摘の修正))。review-fix の BL-008、BL-001、BL-002 (共通サービス空間) と BL-009 の後半 (`cplat` への統合) は、別の案件にします。検討の対象とした残課題は次のとおりです (ユーザーの指示、2026-11-30)。

Table: 検討の対象とする残課題

| 対策元 | 課題 ID | 題名 |
| --- | --- | --- |
| `261130-process-orchestration-sample-backlog.md` | BL-001 | IPC 層のメモリ確保の失敗を注入する単体テストの要否の評価 |
| `../past/261128-process-orchestration-sample-review-fix-backlog.md` | BL-001 | Linux の SYSTEM スコープのアドレス方式の決定 |
| 同上 | BL-002 | SYSTEM スコープでの受信バッファーの合計上限 |
| 同上 | BL-003 | Windows の AF_UNIX で接続相手を確かめる手段の調査 |
| 同上 | BL-007 | サーバー停止時に名前付きパイプの取り消し待ちの接続が解放されない |
| 同上 | BL-008 | 共通サービス空間の異ユーザー権限と実機検証 |
| 同上 | BL-009 | Windows の性能比較と cplat への IPC 統合 |
| 同上 | BL-010 | 名前付きパイプの保護を直接確かめるテストの要否の評価 |
| `../past/261127-process-orchestration-sample-backlog.md` | BL-001 | 共通サービス空間の異ユーザー権限適用と実機検証 (review-fix の BL-008 へ転記済み) |
| 同上 | BL-002 | Windows 実機でのトランスポート性能比較と cplat への汎用 IPC 統合 (review-fix の BL-009 へ転記済み) |

書き込み可能な検討文書: この文書、最終仕様 (`261130-process-orchestration-sample-remaining-backlog-design.md`)、検討用 Markdown (`261130-process-orchestration-sample-remaining-backlog-discussion.md`)、簡易 ADR (`261130-process-orchestration-sample-remaining-backlog-lightadr.md`)、当該作業の残課題一覧 (`261130-process-orchestration-sample-remaining-backlog-backlog.md`)。対策元の 3 つの `backlog.md` には、継続作業の開始の記録と下流文書のパスだけを追記します (2026-12-01 に、ユーザーから「対策元の backlog への検討中への遷移は記録してもよい」との許可を受けた。これ以外の更新は、別途ユーザーの許可を確かめます)。

参照資料と版: 2026-12-01 の `main` (ワークスペースのルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`app/cjson` `02d5fab`、`framework/testfw` `5778b41`)。最終仕様の行番号と前提は、この版で確かめ直しました。各課題の現状の確認に、次の資料を使いました。

- `prod/libsrc/process_orchestration/ipc/` の `ipc_endpoint.c`、`ipc_server.c`、`ipc_transport_pipe_windows.c`、`ipc_transport_unix_linux.c`、`ipc_transport_unix_windows.c`、`ipc_win_security.c`、`ipc_client.c`、および `orchestrator/orchestrator_client.c`
- `prod/include/process_orchestration/ipc.h`
- `test/src/libprocess_orchestrationTest/` と `test/src/integration/` のテストのソース
- `docs/verification-guide.md`
- `app/cplat/prod/include/cplat/` (IPC の機能の有無の確認だけ。変更なし)
- `app/general/docs/coding-guideline.md` の「確保失敗の検査」、`framework/testfw/include/mock_stdlib.h`
- Microsoft Learn の [CancelIoEx](https://learn.microsoft.com/en-us/windows/win32/fileio/cancelioex-func)、[GetQueuedCompletionStatus](https://learn.microsoft.com/en-us/windows/win32/api/ioapiset/nf-ioapiset-getqueuedcompletionstatus) と Winsock の IOCTL の一覧 (2026-11-30 に参照)
- `framework/testfw/docs/how-to-test.md`、`framework/testfw/include/mock_windows.h`、`mock_winsock.h`、`framework/testfw/libsrc/mock_libc/mock_stdlib.cc`、`app/cplat/test/include/mock_cplat.h`、`app/struct-meta/test/src/structMetaIndexFailureTest/makepart.mk` (最終仕様の作成時に参照)
- `docs/functional-spec/ipc.md`、`docs/functional-spec/orchestration.md`、`app/general/docs/functional-spec-guideline.md` (最終仕様の作成時に参照)
- `app/general/docs/doxygen-comment-guideline.md`、`app/general/docs/coding-guideline.md` の空行の規則、`app/general/bin/check_c_doxygen_marker.py`、`check_c_blank_lines.py`、`check_c_topdown.py`、`framework/makefw/docs/build-configurations.md`、`framework/makefw/docs/makeparts.md`、`framework/testfw/docs/how-to-mock.md`、`app/cplat/prod/include/cplat/clock/timespan.h` (2026-12-01 の前提の再確認で参照)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | ユーザーの指示 (2026-11-30)。PoC の残課題を、正しい最終形に向けて対策する ([LADR-001](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-001-案件の名前と置き場所と検討の対象)、[LADR-002](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-002-推奨は互換性より正しい最終形を優先する)) |
| 範囲・境界 | 確認済み | 既存の空行の規則の指摘 11 件は、[Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) の回答 A で、この案件で直す ([LADR-011](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-011-既存の空行の規則の指摘の修正))。範囲の外だった `ipc_deadline.c` と `orchestrator-parent/main.c` の変更を含む。今回の範囲と別案件の順序は [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) と [Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) の回答 A ([LADR-004](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-004-今回の範囲と別案件の順序)) |
| 入力・根拠 | 確認済み | 対策元の 3 つの残課題一覧と、2026-11-30 のワーク ツリーで各課題の現状を確認 (「対象と参照資料」)。2026-12-01 の `main` で確かめ直し、対象の残課題がいずれも未解消であること、確保の呼び出しが 28 か所のままであること、製品のソースの変化が Doxygen コメントの移動と誘導マーカーだけであることを確認 |
| 整合性・依存関係 | 確認済み | 課題 ID の参照は [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) の回答 A。既定のトランスポートは、接続相手の確認の調査の結果に依存し、分岐を最終仕様に定めた ([Q-008](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-008-windows-の-af_unix-の接続相手の確認の扱い)、[Q-009](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-009-windows-の既定のトランスポートを決める基準))。テストの構成は `how-to-test.md` の規範に合わせる |
| 実現性・例外 | 確認済み | リアクターの破棄の順序と期限は [Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方) と [Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限) の回答 A。Windows の実機が要る単位は、Windows 側の Claude Code のセッションへ依頼する。実装時に回答だけでは決まらない 2 つの場合 (SDK に定義がなく動作だけする場合、計測の結果が分かれる場合) は、作業を止めて確認すると最終仕様に定めた |
| 受入条件・検証 | 確認済み | テストの要否と範囲は [Q-005](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-005-名前付きパイプの保護を直接確かめるテストの要否)、[Q-006](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-006-メモリ確保の失敗のテストの要否と時期)、[Q-007](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-007-メモリ確保の失敗のテストの範囲) の回答 A。空行の規則の検査は、U0 で既存の 11 件を直した後、「指摘が 0 件」で判定する ([Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) の回答 A)。受入条件は最終仕様の「受入条件」 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-001-今回の案件で扱う残課題の範囲) | 今回の案件で扱う残課題の範囲 | 解決済み | Q-002 〜 Q-011 | LADR-004 |
| [Q-002](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-002-別案件にする共通サービス空間と-cplat-統合の順序) | 別案件にする共通サービス空間と cplat 統合の順序 | 解決済み | Q-001 | LADR-004 |
| [Q-003](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-003-名前付きパイプのリアクターの破棄の直し方) | 名前付きパイプのリアクターの破棄の直し方 | 解決済み | Q-001、Q-004 | LADR-005 |
| [Q-004](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-004-取り消した入出力の完了を待つ期限) | 取り消した入出力の完了を待つ期限 | 解決済み | Q-003 | LADR-005 |
| [Q-005](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-005-名前付きパイプの保護を直接確かめるテストの要否) | 名前付きパイプの保護を直接確かめるテストの要否 | 解決済み | Q-001 | LADR-006 |
| [Q-006](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-006-メモリ確保の失敗のテストの要否と時期) | メモリ確保の失敗のテストの要否と時期 | 解決済み | Q-001、Q-007 | LADR-007 |
| [Q-007](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-007-メモリ確保の失敗のテストの範囲) | メモリ確保の失敗のテストの範囲 | 解決済み | Q-006 | LADR-007 |
| [Q-008](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-008-windows-の-af_unix-の接続相手の確認の扱い) | Windows の AF_UNIX の接続相手の確認の扱い | 解決済み | Q-001、Q-009 | LADR-008 |
| [Q-009](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-009-windows-の既定のトランスポートを決める基準) | Windows の既定のトランスポートを決める基準 | 解決済み | Q-001、Q-008 | LADR-009 |
| [Q-010](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-010-過去の課題-id-を参照するコメントと文書の扱い) | 過去の課題 ID を参照するコメントと文書の扱い | 解決済み | Q-001 | LADR-010 |
| [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) | 時刻の型の移行で入った空行の規則の指摘の扱い | 解決済み | Q-001 | LADR-004、LADR-011 |
| [Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) | 計測の結果が条件で分かれた場合の Windows の既定のトランスポート | 解決済み | Q-008、Q-009 | LADR-012 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261130-process-orchestration-sample-remaining-backlog-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 3 (2026-11-30 19:52 の Q-001 〜 Q-010 の回答と、2026-12-01 19:01 の Q-011 の回答)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-01 19:10 の版 (2026-12-02 にユーザーが対話で承認)

更新予定の成果物: 最終仕様の「作業対象 (更新予定の成果物)」のとおりです。

受入条件: 最終仕様の「受入条件」と、各作業の単位の受入条件のとおりです。

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-30 07:58 | 案件の開始 | ユーザー (Tetsuo Honda) の指示 (2026-11-30、Claude Code の対話)「process-orchestration-sample の残課題の案件を開始して検討しましょう」により、全体管理文書を作成。簡易 ADR に LADR-001 〜 LADR-003 を記録 |
| 2026-11-30 08:05 | 対策元の残課題一覧の更新 | `261130-process-orchestration-sample-backlog.md` の BL-001 と、review-fix の残課題一覧の BL-001、BL-002、BL-003、BL-007、BL-008、BL-009、BL-010 を「検討中」にし、継続案件の開始と下流文書を記録。`261127-process-orchestration-sample-backlog.md` は、BL-001 と BL-002 に継続案件の開始を追記し、状態は「次フェーズへ転記」のまま |
| 2026-11-30 08:35 | 検討用 Markdown の版 1 の作成 | Q-001 〜 Q-010 を作成。調査で見つけた 2 件を、当該作業の残課題一覧の BL-001 と BL-002 に記録。ユーザーの回答待ちで停止 |
| 2026-11-30 19:52 | 版 1 の回答 | ユーザー (Tetsuo Honda) が Q-001 〜 Q-010 をすべて A で回答 (補足なし) |
| 2026-11-30 20:05 | 作業の再開 | 指揮役の Claude Code から起動したサブエージェント (claude code、Linux (WSL)) が、回答の検証と最終仕様の作成を引き継ぎ。前回の担当は kiro |
| 2026-11-30 20:30 | 回答の検証と第 1 ゲートの通過 | 全 Q を解決済みにし、簡易 ADR に LADR-004 〜 LADR-010 を記録。回答から生じた論点は版 2 の質問を要しないと判断。当該作業の残課題一覧に BL-003 (新しい指摘) と BL-004、BL-005 (別案件への見送り) を追記 |
| 2026-11-30 20:40 | 最終仕様の作成 | `261130-process-orchestration-sample-remaining-backlog-design.md` を作成。第 2 ゲート (ユーザーの承認) で停止。対策元の 3 つの `backlog.md` の「対応中」などへの更新は、書き込みの範囲の制約のため保留 (現在の WBS 3.6。「検討中」への遷移は 2026-11-30 08:05 に記録済みで、2026-12-01 にユーザーの許可を確認) |
| 2026-12-01 15:30 | Windows のマージ後の前提の再確認 | 指揮役の Claude Code から起動したサブエージェント (claude code、Linux (WSL)) が、Windows 側の変更の取り込み (ルート `d9201f97`、`app/cplat` `8a6caad2`、`app/porter` `672da04`、`app/cjson` `02d5fab`) と時刻の型の移行の後のソースで、最終仕様の前提を確かめ直した。対象の残課題はいずれも未解消。製品のソースは、Doxygen コメントの前方宣言への移動と誘導マーカーの追加で行番号が変わり、振る舞いの変更はなし。最終仕様を改訂 (行番号、Doxygen の誘導マーカーの規範と `check_c_doxygen_marker.py`、時間の型、取り込まれる製品のソースの扱い、計測の手順、作業の単位ごとの対象ファイルと検証のコマンド、U6 の依存に U5 を追加) |
| 2026-12-01 15:30 | 検討用 Markdown の版 2 の作成 | 再確認で、製品のソースに空行の規則の指摘が 11 件あると分かり、扱いを問う [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) を追記。当該作業の残課題一覧に BL-006 を追記し、BL-003 の行番号を更新。第 2 ゲートの受付は、Q-011 の解決の後に行う。ユーザーの回答待ちで停止 |
| 2026-12-01 19:01 | 版 2 の回答 | ユーザー (Tetsuo Honda) が [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) を A で回答 (補足なし) |
| 2026-12-01 19:08 | 回答の検証と第 1 ゲートの再通過 | 指揮役の Claude Code から起動したサブエージェント (claude code、Linux (WSL)) が、Q-011 を解決済みにし、検討用 Markdown を版 3 にした。Q-001 〜 Q-010 の回答が前回の検証から変わっていないことを確認。現在のソースで検査をやり直し、指摘が 11 件のままであること、一時ディレクトリの複製で `--fix` が空行 11 行の挿入だけを行い、修正の後に 0 件になることを確認。簡易 ADR に [LADR-011](261130-process-orchestration-sample-remaining-backlog-lightadr.md#ladr-011-既存の空行の規則の指摘の修正) を追加し、LADR-004 の範囲を 7 件に更新。作業 WBS のフェーズ 4 の先頭に U0 を加え、以後の項目番号を 1 つずつ繰り下げた |
| 2026-12-01 19:10 | 最終仕様の改訂 | [Q-011](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-011-時刻の型の移行で入った空行の規則の指摘の扱い) の回答 A に合わせて最終仕様を改訂。作業の単位の先頭に U0 (既存の空行の規則の指摘 11 件の修正。対象は 6 つのファイル) を追加し、共通の確認の空行の規則を「0 件」に変更。U2 と U3a の依存に U0 を追加し、一覧の表、依存の図、Windows 側への依頼 W1 の前提、作業対象、受入条件を合わせた。U1 〜 U12 の番号は変えていない。当該作業の残課題一覧の BL-006 を「対応中」に更新。第 2 ゲート (ユーザーの承認) で停止 |
| 2026-12-01 19:35 | 対策元の残課題一覧の「検討中」への遷移の許可の確認 | ユーザーの許可 (「対策元の backlog への検討中への遷移は記録してもよい」、2026-12-01、対話) を受け、`261130-process-orchestration-sample-backlog.md` の BL-001、review-fix の残課題一覧の BL-001、BL-002、BL-003、BL-007、BL-008、BL-009、BL-010 が「検討中」であること、`261127-process-orchestration-sample-backlog.md` の BL-001 と BL-002 に継続案件の開始が追記されていること、3 つのメタ情報の下流文書が記録済みであることを確認 (追加の変更なし)。「対応中」と「別案件への見送り」への更新は許可の範囲の外のため、WBS 3.6 は ⚠ のまま |
| 2026-12-02 04:55 | 最終仕様の承認 (第 2 ゲート) | ユーザー (Tetsuo Honda) が 2026-12-02 に対話で最終仕様 (2026-12-01 19:10 の版) を承認。統括の Claude Code (WSL の主セッション) から起動したサブエージェント (claude code、Linux (WSL)) が作業の実施を開始。対策元の 3 つの残課題一覧の状態を更新 (WBS 3.6) |
| 2026-12-03 05:10 | Windows の CI の失敗の修正 | 統括の Claude Code から起動したサブエージェント (claude code、Linux (WSL)) が、CI 46913374712 (ルート `7471f5b2`) の Windows の `ipcServerTest.FinishHeaderPayloadAllocationFailure` の失敗を調べ、製品の不具合として直した (「反映と検証の記録」) |
| 2026-12-02 19:00 | 作業の実施の完了と CI の合格 | 統括の Claude Code から起動したサブエージェント (claude code、Linux (WSL)) と Windows 側の Claude Code のセッションが、U0 〜 U12 を実施。U10 は Q-012 の回答 A (LADR-012)。CI は、`ea552751` などの古い実行が porter の C4576 (Windows) と `ipcServerTest` の解放の判定 (Linux) で失敗し、`b60643c5` の run 46826883799 で全ジョブが成功。第 3 ゲートの手前で停止 |

## 反映と検証の記録

- 2026-12-02 05:50 の引き継ぎの時点の作業ツリー (前の担当は 05:28 頃に停止): U0 の空行 11 行、U1 の mock (WSL 側で作成。`framework/testfw` は未コミット)、U2 の分割、U3a の製品のソースと `ipcServerTest`、U5 の `ipcServerTest`、`ipcClientTest`、`orchestratorClientTest`、`ipcTransportUnixLinuxTest` の確保の失敗のテスト、U11 の課題 ID の削除が未コミットで存在した。いずれもビルドとテストは未実施だった。
- U7 (Windows 側の W2 の結果): 環境は OS 10.0.26300、Visual Studio 18.3.0、cl 19.50.35724、Windows SDK 10.0.26100.0。`afunix.h` の 28 行目に `#define SIO_AF_UNIX_GETPEERPID _WSAIOR(IOC_VENDOR, 256)` (値 0x58000100) がある。ブロッキングと非ブロッキングの両方で、サーバーとクライアントの各 100 回すべてが `rc == 0` で、PID が相手と一致し、エラーは 0 件。判定は「使える」。`lpcbBytesReturned` は `rc == 0` でも常に 0 のため、U8 では `bytes` を検証しない (最終仕様のとおり)。未確認の事項: 非ブロッキングの `connect` が `WSAEWOULDBLOCK` を経由したかどうか。
- 2026-12-02 09:00 の Linux の検証 (U0、U2、U3a、U5、U11): `check_c_blank_lines.py`、`check_c_doxygen_marker.py`、`check_c_topdown.py` は 0 件、変更した `prod/` の `.c` と `.h` と新しいテストに `clang-format --dry-run --Werror` の指摘なし。課題 ID の `grep` は 0 件、`verification-guide.md` に `text_style_jp.py --dry-run` の指摘なし。`make -C app/process-orchestration-sample` と `make test` が成功 (`ipcServerTest` 8 件、`ipcClientTest` 1 件、`orchestratorClientTest` 1 件、`ipcTransportUnixLinuxTest` 15 件、`ipcUnitTest`、`orchestrationE2ETest` 4 件が合格。`ipcTransportPipeWindowsTest` は Linux でビルドでき 0 件)。内容のある `.warn` はなし。U0 の受入条件の `git diff --numstat` は、同じファイルに U3a の変更が重なるため 6 行の一致では確かめられない。代わりに、11 か所の追加行が空行だけであることを差分で確かめた。
- 検証で直したテストの不具合: (1) `ServerStartResponseBufferAllocationFailure` が、解放の後に同じアドレスが再び確保されると「1 回ずつ解放」の判定を誤った。アドレスごとに確保と `free` の回数を比べる判定に改めた。(2) `ipcTransportUnixLinuxTest` の確保の失敗のテストが、同じファイルの別の関数 (`accept_peer` と `unix_linux_client_connect`) の `calloc` を予期しない呼び出しとして失敗にすることがあった (実行の順序に依存)。対象の関数以外の確保を `Times(AnyNumber())` で許す期待を先に置いた。(3) ラムダの捕捉による `-Wpadded` の警告を、捕捉する値を `size_t` にして解消した。
- Windows 側 (W1、U8、U9) の結果: ルート `4bd7486b` (U3b、U4、U6、U8)、`ba0cafba` (U6 の名前付きパイプの確保の失敗の 4 件)、`554c8406` (U9 の計測結果)、testfw `a14b10f` (`WSAIoctl` の mock)。Windows で `ipcTransportPipeWindowsTest` 11 件 (既存 1、Drain 3、確保の失敗 4、保護 3)、`ipcTransportUnixWindowsTest` (確保の失敗 7、接続相手の確認 2)、`ipcWinSecurityTest` 4 件、`ipcServerTest` 8 件、`ipcClientTest` 1 件、`orchestratorClientTest` 1 件、`ipcUnitTest` 25 件、`orchestrationE2ETest` 4 件が合格。DACL のテストは、SDDL から `(A;;GA;;;SY)` を除くと失敗することを確かめてから戻した。静的検査は 0 件、内容のある `.warn` はなし。
- 最終仕様との差異 (U4): (1) `PipeRejectsRemoteClients` は、2 つ目のインスタンスが受け付けの後の `start_async_accept` で作られるため、`client_connect` と `reactor_wait` で 1 回受け付けてから、すべての `CreateNamedPipeU` の呼び出しに `PIPE_REJECT_REMOTE_CLIENTS` が付くことを確かめる形にした。(2) `mock_cplat` のリンクは、最終仕様の形 (`LIBS += mock_cplat mock_libc` と `/DCPLAT_STATIC`) では mock を経由しなかったため、Windows で `LIBS` から `process_orchestration` と `cplat` を外し、`ipc_deadline.c` と `ipc_win_security.c` を `ADD_SRCS` で取り込んだ。ほかの app の構成との比較と恒久対応は、当該作業の残課題一覧の BL-007 に記録した。
- 最終仕様との差異 (U6): 名前付きパイプの確保の失敗の 4 件は、U9 の後の別のコミット (`ba0cafba`) で加えた。結果として、12 か所のすべてにテストがある。
- U9 の計測 (Windows 10.0.26300.10075、Xeon Gold 6254、127.7 GiB、Release): 決定の規則では、256 [byte] の単一接続と 64 [KiB] の単一接続で `AF_UNIX` が、256 [byte] の 4 並列で名前付きパイプが上回り、結果が分かれた。最終仕様のとおり既定を決めずに、[Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) を追加した (統括がユーザーに確認中)。
- 2026-12-02 10:50: ユーザー (Tetsuo Honda) が [Q-012](261130-process-orchestration-sample-remaining-backlog-discussion.md#q-012-計測の結果が条件で分かれた場合の-windows-の既定のトランスポート) を対話で A と回答。簡易 ADR に LADR-012 を追加。統括の確認による残る懸念 (`SIO_AF_UNIX_GETPEERPID` を持たない版で既定の接続がすべて拒否される) を、当該作業の残課題一覧の BL-008 に記録した。
- 2026-12-02 11:40: U12 の Linux の確認 (`check_c_blank_lines.py`、`check_c_doxygen_marker.py`、`check_c_topdown.py` は 0 件、`prod/` と新しいテストに `clang-format` の指摘なし、課題 ID の `grep` は 0 件、`verification-guide.md`、`README.md`、`docs/functional-spec/ipc.md` に `text_style_jp.py` の指摘なし、内容のある `.warn` はなし)。対策元の残課題一覧を更新 (`261130-process-orchestration-sample-backlog.md` の BL-001、review-fix の BL-003、BL-007、BL-010 を「対策済み」、review-fix の BL-009 を「前半は対策済み、後半は次フェーズへ転記」)。当該作業の残課題一覧に BL-009 (新設したテストの条件網羅) を加えて整理済みにした。
- 2026-12-02 15:45: CI の Linux (`ea552751` の run 46790744486 ほか) で、`ipcServerTest.ServerStartResponseBufferAllocationFailure` が毎回失敗した。原因は、解放の判定がアドレスごとの `free` の回数を数えていたことで、対象の外の確保 (別のサーバーの `calloc` など) が解放済みのアドレスを再び使って `free` されると、回数が合わなくなる。記録を「記録した確保のうち未解放のもの」に改め、同じ判定を持つ `ipcTransportUnixLinuxTest`、`ipcTransportUnixWindowsTest`、`ipcWinSecurityTest` も同じ形に直した (`b60643c5`)。WSL で `--gtest_repeat=30` と app の `make test` の合格を確かめた。
- 2026-12-02 19:00: ルート `b60643c5` の CI (run 46826883799) で、`build-and-test-linux` (ol8、ol9、ol10)、`build-and-test-windows`、`docs`、`verify-gen`、`warnings-summary` が成功。warnings-summary の注釈と `*-warns` の成果物はなし。`ea552751` などの古い実行の失敗は、porter の C4576 (Windows。`fbed70e` で修正済み) と `ipcServerTest` の解放の判定 (Linux) によるもので、`b60643c5` で解消した。`deploy-pages` は GitHub Pages の公開の時間切れで失敗し、統括が再実行 (コードとは無関係)。
- 2026-12-03 05:10: CI 46913374712 (ルート `7471f5b2`) の `build-and-test-windows` で、`ipcServerTest.FinishHeaderPayloadAllocationFailure` が失敗した (`CPLAT_ERR_OUT_OF_MEMORY` を期待し、`CPLAT_ERR_EOF` を受け取った。Linux の 3 ジョブは成功。`b60643c5` の run 46826883799 では Windows も成功しており、間欠的)。原因は製品の不具合で、サーバーがペイロードの確保に失敗すると、判定の応答を送った直後に、未読のペイロードを残して接続を閉じていた。Windows の `AF_UNIX` では、未読のデータを残した `closesocket` が接続のリセットとなり、クライアントは先に届いた応答を読む前に `WSAECONNRESET` (`CPLAT_ERR_EOF`) を受け取る場合がある。`ipc_server.c` を、確保に失敗した要求のペイロードを最後まで読み捨ててから応答して閉じる形に直した。テストは、1000 バイトのペイロードで、サーバーが閉じる時点までに要求を最後まで受け取ったことも確かめる形にした (修正の前の手順では、サーバーはヘッダーの 32 バイトだけを受け取って閉じるため、この確認は OS によらず失敗する)。同じ形の版の不一致の経路は、当該作業の残課題一覧の BL-010 に記録した。
- 2026-12-03 07:38: f8002772 の Windows での確認 (Windows 側のセッションが実施し、統括が伝達): `ipcServerTest` は 8 件が合格。`FinishHeaderPayloadAllocationFailure` の `--gtest_repeat=100` は 100 回すべて合格し、`CPLAT_ERR_EOF` (-40) は出なかった。app 全体の `make test` は 7 ディレクトリで合格 55 件、失敗 0 件。内容のある `.warn` はなし。修正前の版での再現は確かめていない。根因の説明 (未読のデータを残した `closesocket` による接続のリセット) は、Windows の実機で裏付けたものではなく、推定のままとする。
