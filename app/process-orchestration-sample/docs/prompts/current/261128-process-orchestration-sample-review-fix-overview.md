<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-11-30 06:12:58 JST
最終更新エージェント: grok / セッション ID: 01a22922-f43f-7743-bf60-2ed67aa6916a
稼働 OS: Linux (WSL)
上流文書: `261127-process-orchestration-sample-backlog.md` (対策元の残課題一覧)。削除されている場合があります。
下流文書: `261128-process-orchestration-sample-review-fix-discussion.md` (検討用 Markdown)、`261128-process-orchestration-sample-review-fix-lightadr.md` (簡易 ADR)、`261128-process-orchestration-sample-review-fix-design.md` (最終仕様)、`261128-process-orchestration-sample-review-fix-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# process-orchestration-sample のレビュー指摘の対処 全体管理

ファイル名: `261128-process-orchestration-sample-review-fix-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261128-process-orchestration-sample-review-fix-discussion.md`) に、決定事項は簡易 ADR (`261128-process-orchestration-sample-review-fix-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: `261128-process-orchestration-sample-review-fix`

検討用 Markdown の版: 3

状態: 完了 (第 3 ゲートの承認を受領)

## 作業 WBS と進捗管理

この案件の作業 WBS です。検討用 Markdown のための情報収集と質問の実施、残懸念がないことの確認 (第 1 ゲート: 最終仕様作成への着手)、最終決定事項 (最終仕様) を記載した `261128-process-orchestration-sample-review-fix-design.md` の作成、最終仕様の承認の受付 (第 2 ゲート)、承認された最終仕様に従った作業の実施、および作業完了後の成果物の承認の受付 (第 3 ゲート) に至る手順を記載します。  
具体的な作業対象は、Q&A での合意内容に応じて各ターンで見直します。各ゲートの通過・承認および作業の進行に従って、小項目 (末端項目) 1 件ごとに着手直前 (🔄 への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態再判定) に都度この文書を更新します。決定事項は、Q を解決済みにした時点、またはユーザーが決定を明示した時点で `261128-process-orchestration-sample-review-fix-lightadr.md` へ反映します。見送りの決定や範囲外の気付きは、生じた時点で `261128-process-orchestration-sample-review-fix-backlog.md` に追記します。対策元の `261127-process-orchestration-sample-backlog.md` の状態と経緯も、進行の各段階で随時更新します。

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対策元 `261127-process-orchestration-sample-backlog.md` の BL-003 〜 BL-019 の状態を「検討中」へ更新し継続案件の開始を記録、cplat の既存 API (`cplat_stat`、`cplat_mkdir`、`cplat_remove`、`cplat_strcpy`、`cplat_thread_timed_join`、`cplat_once_flag`) と結果コード、機能仕様の記載規範、CI の Windows のジョブの確認)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 ([Q-001](261128-process-orchestration-sample-review-fix-discussion.md#q-001-今回の案件で対策する残課題の範囲) 〜 [Q-017](261128-process-orchestration-sample-review-fix-discussion.md#q-017-不具合ごとの再現テストの追加方針)) の作成、および初期決定事項の簡易 ADR ([LADR-001](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-001-レビュー指摘の残課題を継続案件として対策する)) への記録
    - ✅ 1.3. ターン 1 (Q-001 〜 Q-017) のユーザー回答の受付と記録
    - ✅ 1.4. ターン 1 回答の検証、簡易 ADR への決定事項の反映、WBS の見直し (対策元 `backlog.md` へ合意方針と見送り決定を反映)
    - ✅ 1.5. 版 2 の作成 (理想の最終形を基準とした全 Q の全面見直しと Q-018 〜 Q-030 の追記)
    - ✅ 1.6. ターン 2 (版 2: Q-018 〜 Q-030) のユーザー回答の受付と記録 (検討用 Markdown の最終保存 2026-11-29 09:55:25 JST で回答を確認)
    - ✅ 1.7. ターン 2 回答の検証、簡易 ADR への決定事項の反映 (LADR-010、LADR-012 〜 LADR-021)、対策元 `backlog.md` の更新、および版 3 (Q-031 〜 Q-041) の作成
    - ✅ 1.8. ターン 3 (版 3: Q-031 〜 Q-041) のユーザー回答の受付と記録 (検討用 Markdown の最終保存 2026-11-29 10:59:06 JST で回答を確認)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答またはユーザーの明示的な指示との一致を確認し、懸念がないことをもってフェーズ 2 へ着手)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261128-process-orchestration-sample-review-fix-design.md` の作成 (対策元 `backlog.md` の該当課題の状態を「対応中」へ更新)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. 対話セッションにおける最終仕様 (design.md) の承認の受付 (第 2 ゲート: 作業着手の合意) (2026-11-29、ユーザーが Claude Code の対話セッションで承認。発言「承認します」)
- ✅ 4. 承認された最終仕様に従った作業の実施 (対象 app: `app/process-orchestration-sample`、OS API の mock の追加先 `framework/testfw`、`app/cplat` (LADR-029 の 2 点)。小項目は最終仕様の確定時に課題単位へ詳細化する)
    - ✅ 4.1. Windows のビルドの修正 (BL-018、BL-019)
        - ✅ 4.1.1. `g_wsa_once` を `cplat_once_flag` に変更し、Windows の `AF_UNIX` のファイル操作を `cplat_makedirs` と `CreateFileU` に置き換える (BL-018)
        - ✅ 4.1.2. `strncpy` を `cplat_strcpy` に置き換える (BL-019。`orchestrator-parent` の引数が長すぎる場合は終了コード 2)
    - ✅ 4.2. cplat の変更 (LADR-029。NUL デバイスのハンドルの継承の修正と、子の PID を取得する関数の追加)
        - ✅ 4.2.1. Windows の NUL デバイスのハンドルを継承可能にし、Windows の再現の単体テストを追加する
        - ✅ 4.2.2. `cplat_process_get_child_pid` を追加する (公開ヘッダー、Doxygen、機能仕様、exportTest、mock_cplat、単体テスト、api-cheatsheet)
    - ✅ 4.3. 汎用 IPC 層の修正 (プロトコルの版 2、トランスポート、エンドポイント解決。BL-003、BL-004、BL-005、BL-008、BL-009、BL-010、BL-011、BL-012、BL-015、BL-016。受信は I/O スレッドで組み立てる構造にする)
        - ✅ 4.3.1. プロトコル版 2 (`ipc_protocol.h`、`ipc_protocol.c`。32 バイトのヘッダー、フラグ、要求番号、検証)
        - ✅ 4.3.2. トランスポート操作表の変更 (期限の引数、非ブロッキング受信) とエンドポイント解決 (抽象名前空間のアドレス)
        - ✅ 4.3.3. Linux のトランスポート (抽象名前空間、`SO_PEERCRED`、`accept4`、`bind` による排他)
        - ✅ 4.3.4. 公開 API とクライアント (`status_out`、全体の期限、持続接続の再接続)
        - ✅ 4.3.5. サーバー (I/O スレッドでのフレーム組み立て、期限付きの停止、メモリ確保の失敗)
        - ✅ 4.3.6. Windows のトランスポート (`AF_UNIX` のミューテックスと残骸の削除、名前付きパイプの DACL とサーバー確認、取り消した入出力の完了待ち、非ブロッキング受信。Linux ではコンパイルできないため、目視と静的な確認にとどめる) (Windows の `make` とテストの合格、内容のある `.warn` なしで確認)
        - ✅ 4.3.7. AF_UNIX のアドレス長の超過を両 OS で `CPLAT_ERR_INVALID_ARGUMENT` にそろえる (LADR-031、BL-006)
    - ✅ 4.4. 親・子プロセス制御の修正 (BL-006、BL-017)
        - ✅ 4.4.1. 起動確認で子の PID を照合する (LADR-030、BL-004)
    - ✅ 4.5. OS API の mock の整備 (BL-014。`framework/testfw` に、版 2 のトランスポートが使う OS API の mock を追加する) (testfw の `5778b41`。Windows で `CancelIoEx` と `GetOverlappedResult` を使う BL-005 のテストが合格)
    - ✅ 4.6. 再現テストの追加 ([Q-017](261128-process-orchestration-sample-review-fix-discussion.md#q-017-不具合ごとの再現テストの追加方針) の決定に従う) (Linux の再現テストは合格。Windows の BL-004 と BL-005 の再現テストは合格。名前付きパイプの保護を直接確かめるテストは作らず、要否の評価を残課題一覧の [BL-010](261128-process-orchestration-sample-review-fix-backlog.md#bl-010-名前付きパイプの保護-daclリモート接続の拒否作成ユーザーの確認-を直接確かめるテストの要否の評価) と [LADR-033](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-033-名前付きパイプの保護を直接確かめるテストは要否を評価してから作る) に記録した)
    - ✅ 4.7. リポジトリ規範との差の解消 (BL-013) (コミット後の `check_c_topdown.py` は対象 16 ファイル、エラー 0 件、警告 0 件。テストの確認タグの直前の空行は、cplat のテストと同じく入れない)
        - ✅ 4.7.1. 変更範囲の .c の static 関数の前方宣言に Doxygen コメントを付ける (LADR-032、BL-005)
    - ✅ 4.8. 正本ドキュメント (公開ヘッダーの Doxygen、機能仕様、README) およびコード コメントへの永続的知見の反映
    - ✅ 4.9. Linux での局所ビルド、`.warn` 確認、`make test`、および機械的検証 (`check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format`、`text_style_jp.py`)
    - ✅ 4.10. Windows 側の Claude Code セッションと調停した Windows での検証 (セッション間の通信は指揮役の Claude Code が行い、Windows 側は Windows の Claude Code が、その環境の kiro-cli に頼む。Linux の実装はこの Linux の kiro-cli が担当する) (BL-007。[Q-013](261128-process-orchestration-sample-review-fix-discussion.md#q-013-windows-での検証の実施方法) と [Q-029](261128-process-orchestration-sample-review-fix-discussion.md#q-029-windows-側へ修正を渡す方法) の決定に従う)
        - ✅ 4.10.1. 修正を Windows 側へ渡す ([Q-029](261128-process-orchestration-sample-review-fix-discussion.md#q-029-windows-側へ修正を渡す方法)、[Q-039](261128-process-orchestration-sample-review-fix-discussion.md#q-039-windows-側へ複製するファイルの範囲)、[Q-040](261128-process-orchestration-sample-review-fix-discussion.md#q-040-windows-側の-claude-code-との調停手段) で決めた方法) (成果物のコミットは「反映と検証の記録」に記載。Windows の Claude Code が 2026-11-29 に検証している)
        - ✅ 4.10.2. 指揮役の Claude Code から Windows 側の Claude Code セッションへの検証の依頼 (依頼内容: 依存する app を含むビルド (`make`)、この app の `make test`、`.warn` の確認、`ipcUnitTest` の `AF_UNIX` と名前付きパイプの両パラメーターでの実行、BL-004 と BL-005 の繰り返し実行のテスト、`results/` の集計と `.warn` の内容の返送。Windows 側は修正の判断をせず、結果を返す) (2026-11-29 に Windows の Claude Code が検証し、結果が返っている)
        - ✅ 4.10.3. 結果の受領と失敗の修正 (Linux 側で修正し、4.9 の局所確認を行ってから 4.10.1 へ戻る) (失敗による 4.9 への差し戻しはなし。修正 1 〜 3 は適用済み。修正 4 と 5 は取り込まなかった)
        - ✅ 4.10.4. 完了条件の確認 (Windows/MSVC で、ライブラリ、実行ファイル 4 本、テストのビルドが通り、対象範囲の `.warn` に C4013、C4996、LNK2019 を含む警告がないこと。`ipcUnitTest` が両バックエンドで全件合格し、`orchestrationE2ETest` が既定のバックエンドで合格すること。BL-004 と BL-005 の繰り返し実行のテストが合格すること) (`make` 7 本の成功、内容のある `.warn` なし、`ipcUnitTest` 23 件は両バックエンドの定義と一致、E2E 4 件合格、BL-004 と BL-005 のテストは合格)
    - ✅ 4.11. 受入条件への適合確認 (全作業の完了確認) (照合結果は「受入条件の照合」。名前付きパイプの保護の直接テストは 4.6 で残課題へ記録。対策元 backlog の状態更新は 4.13)
    - ✅ 4.12. 簡易 ADR (`261128-process-orchestration-sample-review-fix-lightadr.md`) の最終確認 (LADR-001 〜 LADR-032 の「決定」は終了時点の内容。LADR-026 の「得られた事実」から、覆った「cplat は変更しない」を除き、LADR-029 の経緯に修正 4 と 5 を取り込まない記録を追加した)
    - ✅ 4.13. 残課題一覧 (`261128-process-orchestration-sample-review-fix-backlog.md`) の再構築と整理 (次フェーズとした課題の転記、および対策元 `261127-process-orchestration-sample-backlog.md` の最終状態・転記先の確定) (当該 backlog は整理済み。対策元 BL-001 と BL-002 は次フェーズへ転記。BL-003 〜 BL-013 と BL-015 〜 BL-019 の最終状態を記録。BL-014 は要確認)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示 (「反映と検証の記録」「受入条件の照合」、整理済みの残課題一覧)
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了) (2026-11-30 06:12:58 JST の Claude Code の対話で、ユーザー (Tetsuo Honda) が「service-commonization (cplat), cjson-patch-marker (cjson), review-fix (process-orchestration-sample) の成果を承認します。」と発言し承認)

## 対象と参照資料

対象成果物: `app/process-orchestration-sample` のソース (`prod/`)、テスト (`test/src/`)、公開ヘッダーの Doxygen、機能仕様 (`docs/functional-spec/`)、`framework/testfw` の OS API の mock。BL-013 の対処に含める場合は `app/c-modernization-kit/docs/demo-app-composition.md`。

今回の対象範囲: 対策元の残課題一覧の BL-003 〜 BL-019 の全件 ([LADR-012](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-012-bl-003-bl-019-の全件を今回の案件で対策する))。BL-001 と BL-002 は対象外 (元の案件で次フェーズとした課題)。

書き込み可能な検討文書: この文書、検討用 Markdown (`261128-process-orchestration-sample-review-fix-discussion.md`)、簡易 ADR (`261128-process-orchestration-sample-review-fix-lightadr.md`)、残課題一覧 (対策元 `261127-process-orchestration-sample-backlog.md` と、当該作業の `261128-process-orchestration-sample-review-fix-backlog.md`)

参照資料と版:

| 資料 | 版 | 用途 |
| --- | --- | --- |
| `261127-process-orchestration-sample-backlog.md` | 2026-11-27 23:47:24 JST 更新版 | 対策元の残課題 |
| `app/process-orchestration-sample/` | 2026-11-29 時点のワーク ツリー (コミット `98d21f5a` で追跡済み) | 対象のソースとテスト |
| `app/cplat/prod/include/cplat/` | 2026-11-28 時点のワーク ツリー | 利用する cplat の API と結果コード |
| ルートと app の `AGENTS.md` | 2026-11-28 時点のワーク ツリー | Git 操作の制約、両 OS 対応、Markdown の整形 |
| `app/general/docs/coding-guideline.md`、`doxygen-comment-guideline.md`、`functional-spec-guideline.md` | 2026-11-28 時点のワーク ツリー | 規範との差の確認 |
| `.github/workflows/ci.yml` | 2026-11-28 時点のワーク ツリー | Windows のジョブの内容 |

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | ユーザーの指示 (2026-11-28、「対処計画を進めて」、および理想の最終形の観点での見直しの指示)。[LADR-001](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-001-レビュー指摘の残課題を継続案件として対策する)、[LADR-011](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-011-対処内容を理想の最終形の観点で見直す) |
| 範囲・境界 | 確認済み | BL-003 〜 BL-019 の全件を対象とする ([LADR-012](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-012-bl-003-bl-019-の全件を今回の案件で対策する))。Linux の SYSTEM スコープは対象外で、残課題一覧へ記録 (Q-033)。Windows 側へ複製する範囲は Q-039 で決定 |
| 入力・根拠 | 確認済み | 対策元の残課題一覧、参照資料の表、抽象名前空間の試験 (scratchpad、WSL2 のカーネル 6.6) |
| 整合性・依存関係 | 確認済み | 簡易 ADR (LADR-001 〜 LADR-028) の各決定と、根拠となった解決済み Q の回答との一致を確認。Q-003、Q-004 と Q-020、Q-001 と Q-018、Q-019 のように回答が置き換わった箇所は、簡易 ADR の経緯に記録 |
| 実現性・例外 | 確認済み | Q-025 (ネットワーク名前空間と名前の先取りの制約)、Q-035 (名前の長さ)、Q-027 と Q-038 (名前の先取り)、Q-037 (ディレクトリの権限)、Q-041 (メモリ上限) をすべて解決済み。実機で未確認の API (`SIO_AF_UNIX_GETPEERPID`) は採用せず、残課題一覧へ記録 |
| 受入条件・検証 | 確認済み | 完了条件は作業 WBS の 4.10.4 と、最終仕様の「受入条件」の章。照合結果は「受入条件の照合」にある。承認時に確認する残課題は、名前付きパイプの保護を直接確かめるテストの要否 (残課題一覧の BL-010)。対策元 BL-014 の最終状態は要確認 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。Q-ID には検討用 Markdown の該当見出しへのリンクを設けます。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261128-process-orchestration-sample-review-fix-discussion.md#q-001-今回の案件で対策する残課題の範囲) | 今回の案件で対策する残課題の範囲 | 解決済み | Q-013、Q-018、Q-019 | [LADR-012](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-012-bl-003-bl-019-の全件を今回の案件で対策する) |
| [Q-002](261128-process-orchestration-sample-review-fix-discussion.md#q-002-windows-のファイル操作の置き換え方法) | Windows のファイル操作の置き換え方法 (BL-018) | 解決済み | Q-025、Q-028、Q-037 | [LADR-019](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-019-windows-のファイル操作は-cplat-の既存-api-で実装する) |
| [Q-003](261128-process-orchestration-sample-review-fix-discussion.md#q-003-持続接続で送受信に失敗した後の扱い) | 持続接続で送受信に失敗した後の扱い (BL-003) | 解決済み | Q-004、Q-005、Q-020 | [LADR-015](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-015-持続接続は失敗後に閉じ次の呼び出しで接続し直す) |
| [Q-004](261128-process-orchestration-sample-review-fix-discussion.md#q-004-破損した持続接続で返す結果コード) | 破損した持続接続で返す結果コード (BL-003) | 解決済み | Q-003、Q-020 | [LADR-015](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-015-持続接続は失敗後に閉じ次の呼び出しで接続し直す) |
| [Q-005](261128-process-orchestration-sample-review-fix-discussion.md#q-005-要求と応答の照合方法) | 要求と応答の照合方法 (BL-003) | 解決済み | Q-003、Q-021、Q-022、Q-023 | [LADR-016](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-016-プロトコルの版-2-は-32-バイトのヘッダーと-64-ビットの要求番号にする)、[LADR-017](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-017-検証に失敗した接続は閉じ版の不一致は応答で知らせる)、[LADR-018](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-018-ipc-層の結果と処理側の結果を区別して返す) |
| [Q-006](261128-process-orchestration-sample-review-fix-discussion.md#q-006-タイムアウト指定の意味) | タイムアウト指定の意味 (BL-011) | 解決済み | なし | [LADR-002](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-002-タイムアウト指定を呼び出し全体の期限とする) |
| [Q-007](261128-process-orchestration-sample-review-fix-discussion.md#q-007-サーバー停止の期限を過ぎた場合の扱い) | サーバー停止の期限を過ぎた場合の扱い (BL-012) | 解決済み | Q-024、Q-031、Q-032 | [LADR-022](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-022-サーバー停止は期限付きとし期限後も継続できるようにする) |
| [Q-008](261128-process-orchestration-sample-review-fix-discussion.md#q-008-起動中または停止中の子への操作の扱い) | 起動中または停止中の子への操作の扱い (BL-006) | 解決済み | なし | [LADR-003](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-003-起動中と停止中の子への操作を拒否する) |
| [Q-009](261128-process-orchestration-sample-review-fix-discussion.md#q-009-子の正常終了の記録方法) | 子の正常終了の記録方法 (BL-017) | 解決済み | なし | [LADR-004](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-004-親が要求していない子の正常終了を-exited-と記録する) |
| [Q-010](261128-process-orchestration-sample-review-fix-discussion.md#q-010-同じ宛先のサーバーの二重起動を防ぐ方式) | 同じ宛先のサーバーの二重起動を防ぐ方式 (BL-010) | 解決済み | Q-025、Q-026、Q-027、Q-038 | [LADR-023](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-023-linux-の-user-と-custom-スコープは抽象名前空間の-af_unix-を使う)、[LADR-025](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-025-同じ宛先のサーバーの二重起動を-os-の機能で防ぐ) |
| [Q-011](261128-process-orchestration-sample-review-fix-discussion.md#q-011-代替配置先の検証に失敗した場合の扱い) | 代替配置先の検証に失敗した場合の扱い (BL-008) | 解決済み | Q-025 | [LADR-005](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-005-代替配置先のディレクトリの検証に失敗したら権限エラーで失敗する) |
| [Q-012](261128-process-orchestration-sample-review-fix-discussion.md#q-012-名前付きパイプに接続を許可するアカウント) | 名前付きパイプに接続を許可するアカウント (BL-009) | 解決済み | Q-030 | [LADR-006](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-006-名前付きパイプの接続を作成ユーザーと-localsystem-に限定する) |
| [Q-013](261128-process-orchestration-sample-review-fix-discussion.md#q-013-windows-での検証の実施方法) | Windows での検証の実施方法 (BL-007) | 解決済み | Q-001、Q-029、Q-039、Q-040 | [LADR-026](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-026-windows-での検証は-claude-code-のセッション間通信で進める) |
| [Q-014](261128-process-orchestration-sample-review-fix-discussion.md#q-014-空行の規範の修正方法) | 空行の規範の修正方法 (BL-013) | 解決済み | なし | [LADR-007](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-007-空行の不足を修正ツールで直してから残りを手作業で直す) |
| [Q-015](261128-process-orchestration-sample-review-fix-discussion.md#q-015-要件-id-の参照コメントを付けるか) | 要件 ID の参照コメントを付けるか (BL-013) | 解決済み | なし | [LADR-008](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-008-要件-id-の参照を今回追加または変更するテストに付ける) |
| [Q-016](261128-process-orchestration-sample-review-fix-discussion.md#q-016-文字列コピーが収まらない場合の扱い) | 文字列コピーが収まらない場合の扱い (BL-019) | 解決済み | なし | [LADR-009](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-009-文字列コピーが収まらない場合はエラーにする) |
| [Q-017](261128-process-orchestration-sample-review-fix-discussion.md#q-017-不具合ごとの再現テストの追加方針) | 不具合ごとの再現テストの追加方針 | 解決済み | Q-001、Q-013、Q-019 | [LADR-010](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-010-不具合ごとに両-os-の再現テストを追加する) |
| [Q-018](261128-process-orchestration-sample-review-fix-discussion.md#q-018-受信途中の接続がワーカーを占有する問題-bl-016-を今回対策するか) | BL-016 を今回対策するか | 解決済み | Q-001、Q-024、Q-041 | [LADR-013](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-013-受信を-io-スレッドで組み立てそろったフレームだけをワーカーへ渡す) |
| [Q-019](261128-process-orchestration-sample-review-fix-discussion.md#q-019-os-api-の-mock-bl-014-を今回整備するか) | BL-014 を今回整備するか | 解決済み | Q-001、Q-017 | [LADR-014](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-014-os-api-の-mock-を今回整備し-bl-005-を確定的なテストにする)、[LADR-010](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-010-不具合ごとに両-os-の再現テストを追加する) |
| [Q-020](261128-process-orchestration-sample-review-fix-discussion.md#q-020-持続接続で失敗した後の扱い) | 持続接続で失敗した後の扱い (BL-003) | 解決済み | Q-003、Q-004、Q-006、Q-022 | [LADR-015](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-015-持続接続は失敗後に閉じ次の呼び出しで接続し直す) |
| [Q-021](261128-process-orchestration-sample-review-fix-discussion.md#q-021-プロトコルの版-2-のヘッダー構成) | プロトコルの版 2 のヘッダー構成 (BL-003) | 解決済み | Q-005、Q-022、Q-023 | [LADR-016](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-016-プロトコルの版-2-は-32-バイトのヘッダーと-64-ビットの要求番号にする) |
| [Q-022](261128-process-orchestration-sample-review-fix-discussion.md#q-022-不正なフレームを受信した場合の扱い) | 不正なフレームを受信した場合の扱い (BL-003) | 解決済み | Q-005、Q-020、Q-021 | [LADR-017](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-017-検証に失敗した接続は閉じ版の不一致は応答で知らせる) |
| [Q-023](261128-process-orchestration-sample-review-fix-discussion.md#q-023-ipc-層の結果と処理側の結果の区別) | IPC 層の結果と処理側の結果の区別 | 解決済み | Q-005、Q-020、Q-021 | [LADR-018](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-018-ipc-層の結果と処理側の結果を区別して返す) |
| [Q-024](261128-process-orchestration-sample-review-fix-discussion.md#q-024-サーバー停止-api-の期限の引数) | サーバー停止 API の期限の引数 (BL-012) | 解決済み | Q-007、Q-018、Q-031、Q-032 | [LADR-022](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-022-サーバー停止は期限付きとし期限後も継続できるようにする) |
| [Q-025](261128-process-orchestration-sample-review-fix-discussion.md#q-025-linux-の-af_unix-のアドレス方式) | Linux の AF_UNIX のアドレス方式 (BL-008、BL-010) | 解決済み | Q-010、Q-011、Q-026、Q-028、Q-033、Q-034、Q-035 | [LADR-023](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-023-linux-の-user-と-custom-スコープは抽象名前空間の-af_unix-を使う) |
| [Q-026](261128-process-orchestration-sample-review-fix-discussion.md#q-026-windows-の既定のバックエンド) | Windows の既定のバックエンド (BL-010) | 解決済み | Q-010、Q-012、Q-025、Q-027、Q-030、Q-036、Q-037 | [LADR-020](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-020-windows-の既定のバックエンドは-af_unix-のままとする) |
| [Q-027](261128-process-orchestration-sample-review-fix-discussion.md#q-027-windows-の-af_unix-バックエンドの二重起動の防止方式) | Windows の AF_UNIX バックエンドの二重起動の防止方式 (BL-010) | 解決済み | Q-010、Q-026、Q-028、Q-038 | [LADR-025](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-025-同じ宛先のサーバーの二重起動を-os-の機能で防ぐ) |
| [Q-028](261128-process-orchestration-sample-review-fix-discussion.md#q-028-windows-のファイル操作の実装方法) | Windows のファイル操作の実装方法 (BL-018) | 解決済み | Q-002、Q-025、Q-027 | [LADR-019](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-019-windows-のファイル操作は-cplat-の既存-api-で実装する) |
| [Q-029](261128-process-orchestration-sample-review-fix-discussion.md#q-029-windows-側へ修正を渡す方法) | Windows 側へ修正を渡す方法 (BL-007) | 解決済み | Q-013、Q-039、Q-040 | [LADR-026](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-026-windows-での検証は-claude-code-のセッション間通信で進める) |
| [Q-030](261128-process-orchestration-sample-review-fix-discussion.md#q-030-名前付きパイプのクライアントがサーバーの作成ユーザーを確かめるか) | 名前付きパイプのクライアントがサーバーの作成ユーザーを確かめるか (BL-009) | 解決済み | Q-012、Q-025、Q-026、Q-036 | [LADR-021](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-021-名前付きパイプのクライアントはサーバーの作成ユーザーを確かめる) |
| [Q-031](261128-process-orchestration-sample-review-fix-discussion.md#q-031-サーバー停止が期限を過ぎた後の扱い) | サーバー停止が期限を過ぎた後の扱い | 解決済み | Q-024、Q-032 | [LADR-022](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-022-サーバー停止は期限付きとし期限後も継続できるようにする) |
| [Q-032](261128-process-orchestration-sample-review-fix-discussion.md#q-032-サーバー停止の期限の値) | サーバー停止の期限の値 | 解決済み | Q-024、Q-031 | [LADR-022](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-022-サーバー停止は期限付きとし期限後も継続できるようにする) |
| [Q-033](261128-process-orchestration-sample-review-fix-discussion.md#q-033-linux-の-system-スコープのアドレス方式を今決めるか) | Linux の SYSTEM スコープのアドレス方式を今決めるか | 解決済み | Q-025、Q-034 | [LADR-023](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-023-linux-の-user-と-custom-スコープは抽象名前空間の-af_unix-を使う) |
| [Q-034](261128-process-orchestration-sample-review-fix-discussion.md#q-034-linux-の-root-と-windows-の-localsystem-の扱いの違い) | Linux の root と Windows の LocalSystem の扱いの違い | 解決済み | Q-012、Q-025、Q-033 | [LADR-028](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-028-root-と-localsystem-の扱いの違いは差を明記する) |
| [Q-035](261128-process-orchestration-sample-review-fix-discussion.md#q-035-抽象アドレスの長さが上限を超える場合の扱い) | 抽象アドレスの長さが上限を超える場合の扱い | 解決済み | Q-016、Q-025 | [LADR-023](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-023-linux-の-user-と-custom-スコープは抽象名前空間の-af_unix-を使う) |
| [Q-036](261128-process-orchestration-sample-review-fix-discussion.md#q-036-windows-の-af_unix-でサーバーの作成ユーザーを確かめるか) | Windows の AF_UNIX でサーバーの作成ユーザーを確かめるか | 解決済み | Q-026、Q-030、Q-037 | [LADR-024](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-024-windows-の-af_unix-の保護はディレクトリの-acl-に依存する) |
| [Q-037](261128-process-orchestration-sample-review-fix-discussion.md#q-037-windows-の-af_unix-のディレクトリの権限の扱い) | Windows の AF_UNIX のディレクトリの権限の扱い | 解決済み | Q-011、Q-025、Q-028、Q-036 | [LADR-024](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-024-windows-の-af_unix-の保護はディレクトリの-acl-に依存する) |
| [Q-038](261128-process-orchestration-sample-review-fix-discussion.md#q-038-名前付きミューテックスの名前の先取りへの対応) | 名前付きミューテックスの名前の先取りへの対応 | 解決済み | Q-010、Q-025、Q-027 | [LADR-025](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-025-同じ宛先のサーバーの二重起動を-os-の機能で防ぐ) |
| [Q-039](261128-process-orchestration-sample-review-fix-discussion.md#q-039-windows-側へ複製するファイルの範囲) | Windows 側へ複製するファイルの範囲 | 解決済み | Q-013、Q-019、Q-029、Q-040 | [LADR-026](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-026-windows-での検証は-claude-code-のセッション間通信で進める) |
| [Q-040](261128-process-orchestration-sample-review-fix-discussion.md#q-040-windows-側の-claude-code-との調停手段) | Windows 側の Claude Code との調停手段 | 解決済み | Q-013、Q-029、Q-039 | [LADR-026](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-026-windows-での検証は-claude-code-のセッション間通信で進める) |
| [Q-041](261128-process-orchestration-sample-review-fix-discussion.md#q-041-受信バッファーのメモリ上限) | 受信バッファーのメモリ上限 | 解決済み | Q-018 | [LADR-027](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-027-受信バッファーの合計のメモリ上限は設けない) |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261128-process-orchestration-sample-review-fix-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 3 (2026-11-29 10:59:06 JST の保存内容。全 Q が解決済み)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-11-29 11:05:35 JST 作成の版を承認済み (ユーザー Tetsuo Honda が 2026-11-29 に Claude Code の対話セッションで承認。発言「承認します」。指揮役の Claude Code の転記による)

更新予定の成果物: 最終仕様 (`261128-process-orchestration-sample-review-fix-design.md`) の「作業対象」の章に記載

受入条件: 最終仕様 (`261128-process-orchestration-sample-review-fix-design.md`) の「受入条件」の章に記載

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-28 05:56 | 案件の開始 | ユーザーの指示 (「対処計画を進めて」) により、全体管理文書、検討用 Markdown (版 1、Q-001 〜 Q-017)、簡易 ADR (LADR-001) を作成。対策元 `261127-process-orchestration-sample-backlog.md` の BL-003 〜 BL-019 を「検討中」に更新 |
| 2026-11-28 08:42 | ターン 1 の回答の受領 | ユーザーが検討用 Markdown の Q-001 〜 Q-017 に回答を記入し (保存時刻 08:42:56)、対処内容を理想の最終形の観点で見直すよう指示 ([LADR-011](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-011-対処内容を理想の最終形の観点で見直す)) |
| 2026-11-28 09:30 | ターン 1 の回答の記録と検証 | Q-006、Q-008、Q-009、Q-011、Q-012、Q-014 〜 Q-017 を解決済みとし、簡易 ADR に LADR-002 〜 LADR-010 を追加。対策元 `261127-process-orchestration-sample-backlog.md` の継続作業の経緯を更新。作業 WBS のフェーズ 4 を見直し (cplat の強化、OS API の mock、Windows 側との調停の手順を追加) |
| 2026-11-28 09:30 | 版 2 の作成 | Q-001 〜 Q-005、Q-007、Q-010、Q-013 を見直しの観点で再検討し、Q-018 〜 Q-030 を追記 (検討用 Markdown の版 2)。同日 agy が着手したが利用枠の枯渇で中断し、claude code が WBS 1.3 の途中から引き継いだ |
| 2026-11-29 09:55 | ターン 2 の回答の受領 | ユーザーが検討用 Markdown の Q-018 〜 Q-030 に回答を記入 (最終保存時刻 09:55:25)。Q-024 の補足 (期限付きの停止を選び、考え方の確認を依頼) と Q-025 の補足 (systemd と一般ユーザーの CLI の通信の解説を依頼) を含む |
| 2026-11-29 10:10 | ターン 2 の回答の記録と検証 | Q-001、Q-003 〜 Q-005、Q-018 〜 Q-023、Q-026、Q-028、Q-030 を解決済みとし、簡易 ADR に LADR-012 〜 LADR-021 を追加、LADR-010 を更新。対策元 `261127-process-orchestration-sample-backlog.md` の BL-003、BL-004、BL-005、BL-007、BL-010、BL-012、BL-014、BL-016、BL-018 の経緯を更新。Q-025 の補足へ回答 (Assessment)。Git 未追跡の記述が古いことを訂正 |
| 2026-11-29 10:10 | 版 3 の作成 | Q-031 〜 Q-041 を追記 (検討用 Markdown の版 3)。第 1 ゲートは、未解決の Q があるため未通過 |
| 2026-11-29 11:02 | ターン 3 の回答の受領と第 1 ゲートの通過 | ユーザーが Q-031 〜 Q-041 に回答 (保存 10:59:06)。Q-032 の補足 (期限を 10 秒程度にする)、Q-034 の補足 (Windows の広い権限の範囲は開発者にまかせる)、Q-040 の補足 (Claude Code のセッション間通信を使い、実推進は Claude Code に限定) を含む。全 Q を解決済みとし、簡易 ADR に LADR-022 〜 LADR-028 を追加、LADR-005 と LADR-013 を更新。当該作業の `backlog.md` を作成 (BL-001 〜 BL-003)。観点別の確認はすべて確認済みとなり、第 1 ゲートを通過。最終仕様の作成に着手 |
| 2026-11-29 11:05 | 最終仕様の作成 | `261128-process-orchestration-sample-review-fix-design.md` を作成。対策元 `261127-process-orchestration-sample-backlog.md` の BL-003 〜 BL-019 を「対応中」に更新。第 2 ゲート (最終仕様の承認) の確認待ち |
| 2026-11-29 11:13 | 第 2 ゲートの通過 | ユーザー (Tetsuo Honda) が、Claude Code の対話セッションで、最終仕様 `261128-process-orchestration-sample-review-fix-design.md` (2026-11-29 11:05:35 JST 作成の版) を承認 (発言「承認します」)。指揮役の Claude Code の指示により記録。担当の変更を [LADR-026](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-026-windows-での検証は-claude-code-のセッション間通信で進める) に記録。作業 WBS 4 の作業を開始 |
| 2026-11-29 11:53 | 実装と Linux での局所検証の完了 | 作業 WBS 4.1 〜 4.9 を実施。Windows でしか確認できない項目を含む 4.3.6、4.5、4.6 と、最終仕様から外れた判断を記録した 4.4、4.7 を要注意とした。Windows 側の検証 (4.10) の直前で停止 |
| 2026-11-29 12:48 | Windows の検証結果に基づく決定の反映 | ユーザー (Tetsuo Honda) が Claude Code の対話セッションで 4 点を決定 (cplat の修正と子の PID の関数の追加、起動確認の PID の照合、AF_UNIX のアドレス長の結果コードの統一、static 関数の前方宣言の Doxygen)。LADR-029 〜 LADR-032 を追加し、LADR-019 を改訂。最終仕様と残課題一覧 (BL-004 〜 BL-006) を追随させ、作業 WBS に 4.2.1、4.2.2、4.3.7、4.4.1、4.7.1 を追加 |
| 2026-11-29 13:46 | Windows 側の修正の取り込み | 指揮役の Claude Code が `windows-fixes.patch` の修正 1 〜 3 をワーク ツリーに適用。修正 4 と 5 は未適用 (cplat の修正で不要になる見込み。Windows の再検証で最終判断)。「反映と検証の記録」に記載 |
| 2026-11-29 22:40 | Windows の検証結果の受領と 4.10.1 の再開 | ユーザーの指示 (検証結果を記録し、第 3 ゲートの直前まで進める) により、停止していた 4.10.1 を再開。記録する検証結果は「反映と検証の記録」へ追記する |
| 2026-11-29 22:45 | 簡易 ADR の最終確認 | LADR-001 〜 LADR-032 の「決定」は、案件終了時点の内容と一致していることを確認した。LADR-026 の「得られた事実」にあった「cplat は変更しない」は LADR-029 と矛盾するため、変更は LADR-029 の 2 点に限る旨へ改めた。「決定」は変えていない。LADR-029 の経緯に、修正 4 と 5 を取り込まない記録を追加した |
| 2026-11-29 22:45 | 残課題一覧の整理と第 3 ゲートでの停止 | 当該 backlog を再構築し、解消した旧 BL-004 〜 BL-006 を除外した。対策元 BL-001 と BL-002 を BL-008 と BL-009 へ転記した。対策元ファイルは変更範囲外のため未更新。BL-009 の専用の再現テストは見当たらない。成果物の承認の受付 (WBS 5.2) で停止 |
| 2026-11-29 22:56 | 名前付きパイプの保護の直接テストを残課題にする決定 | ユーザー (Tetsuo Honda) の対話での指示により、DACL、リモート接続の拒否、作成ユーザーの確認を直接確かめるテストは作らず、要否の評価を残課題一覧の BL-010 と LADR-033 に記録。作業 WBS 4.6 を完了 |
| 2026-11-29 22:56 | 対策元 backlog の状態更新 | 作業 WBS 4.13 で、対策元 `261127-process-orchestration-sample-backlog.md` の BL-001 と BL-002 を次フェーズへ転記し、BL-003 〜 BL-019 の対処結果を記録。BL-014 は要確認。成果物の承認の受付 (WBS 5.2) で停止 |
| 2026-11-30 06:12 | 第 3 ゲートの通過 | 2026-11-30 06:12:58 JST の Claude Code の対話で、ユーザー (Tetsuo Honda) が「service-commonization (cplat), cjson-patch-marker (cjson), review-fix (process-orchestration-sample) の成果を承認します。」と発言し承認。作業 WBS 5.2 と 5 を完了。対策元 BL-014 は要確認のまま |

## 反映と検証の記録

Linux (WSL) で、最終仕様に従った実装と局所検証を行いました (2026-11-29、kiro)。この時点では、Windows での検証は未実施です。

Table: Linux での検証結果

| 検証 | 結果 |
| --- | --- |
| `app/cplat` の `make` (依存のビルド、cplat は変更なし) | 成功 |
| `app/process-orchestration-sample` の `make` | 成功。内容のある `.warn` なし |
| `app/process-orchestration-sample` の `make test` | 27 件すべて合格 (`ipcUnitTest` 15 件、`ipcTransportTest` 8 件、`orchestrationE2ETest` 4 件) |
| `framework/testfw/libsrc/mock_libc` の `make` | 成功 (`lib/linux_el8_x64/libmock_libc.a` を再生成) |
| `check_c_topdown.py` | エラー 0 件、警告 0 件 (Git 未追跡の新規 2 ファイルは対象外) |
| `check_c_blank_lines.py` | 指摘なし |
| `clang-format` | この app の C/C++ に違反なし |
| `check_functional_spec.py` | OK (process-orchestration-sample 37 件) |
| `make doxy` | 警告なし |
| `text_style_jp.py` | 変更した Markdown に指摘なし (検討用 Markdown のユーザー回答の本文の指摘は対象外) |

この時点の未完了: Windows でのビルドとテスト (WBS 4.10)。完了の記録は、後続の「Windows での検証と CI」にあります。

2026-11-29 の決定 (LADR-029 〜 LADR-032) の反映後に、Linux (WSL) で再検証しました (kiro)。

Table: 決定の反映後の Linux での検証結果

| 検証 | 結果 |
| --- | --- |
| `app/cplat/prod` と `app/cplat/test/libsrc` の `make` | 成功。内容のある `.warn` なし |
| cplat の `processTest` (`make quicktest`) | 48 件すべて合格 (追加の Linux 2 件を含む。Windows 2 件は Linux では対象外) |
| cplat の `exportTest` (`make quicktest`) | 2 件すべて合格 |
| `app/process-orchestration-sample` の `make` と `make test` | 27 件すべて合格。`.warn` なし。E2E を 5 回繰り返して合格 |
| `check_functional_spec.py` | OK (cplat 274 件、process-orchestration-sample 37 件) |
| この app と cplat の `make doxy` | この app は警告なし。cplat の警告は、変更していない `service_internal.h` の既存のものだけ |
| `clang-format`、`check_c_topdown.py`、`check_c_blank_lines.py` | 変更箇所に新しい指摘なし (cplat の既存の指摘は対象外) |

この時点の未完了: Windows でのビルドとテスト (WBS 4.10)。完了の記録は、後続の「Windows での検証と CI」にあります。

### Windows 側の修正の取り込み (2026-11-29)

Windows での検証で見つかった修正 (`windows-fixes.patch`) のうち、指揮役の Claude Code が、修正 1 〜 3 をワーク ツリーに適用しました。

Table: Windows 側の修正の取り込み状況

| 修正 | 対象ファイル | 内容 | 状態 |
| --- | --- | --- | --- |
| 1 | `ipc_transport_unix_windows.c` | `map_wsa_result` から `WSAENOENT` の判定を削除 | 適用済み |
| 2 | `ipc_win_security.c`、`ipc_transport_unix_windows.c` | `_snwprintf` を `_snwprintf_s` (`_TRUNCATE`) に変更 | 適用済み |
| 3 | `ipc_transport_pipe_windows.c` | 名前付きパイプの IOCP の完了を、完了キーではなく OVERLAPPED のアドレスで見分ける (受け付けたパイプは受け付け時の完了キーのまま関連付けられ、変更できないため) | 適用済み |
| 4 | `orchestrator-parent/main.c` | 子の標準入出力の NUL デバイスの回避 | 取り込まなかった。cplat の NULL_DEVICE の修正により、回避なしで E2E が合格したため |
| 5 | `orchestrationE2ETest.cc` | テストの子の標準入出力の NUL デバイスの回避 | 取り込まなかった。修正 4 と同じ理由 |

修正 4 と 5 は、取り込みません。2026-11-29 の Windows の再検証で、cplat の NULL_DEVICE の修正 (cplat のコミット `96dc0ca0`、[LADR-029](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-029-cplat-の子プロセスの起動を直し子の-pid-を取得する関数を追加する)) により、回避なしで E2E が合格したためです。

修正 1 〜 3 の取り込みと、static 関数の前方宣言への Doxygen コメントの追加 (`@brief`、すべての仮引数の `@param`、戻り値がある場合の `@return`) の後に、Linux (WSL) で再検証しました (kiro)。

Table: 修正の取り込みと前方宣言のコメントの追加後の Linux での検証結果

| 検証 | 結果 |
| --- | --- |
| `app/cplat/prod` の `make` | 成功。内容のある `.warn` なし |
| cplat の `processTest` (`make quicktest`) | 48 件すべて合格 |
| cplat の `exportTest` (`make quicktest`) | 2 件すべて合格 |
| `app/process-orchestration-sample` の `make` と `make test` | 27 件すべて合格 (`ipcUnitTest` 15 件、`ipcTransportTest` 8 件、`orchestrationE2ETest` 4 件)。内容のある `.warn` なし |
| `clang-format` | この app の C/C++ に違反なし。cplat の `process.c` は変更箇所に違反なし (既存の 5 件は対象外) |
| `check_c_topdown.py` | エラー 0 件、警告 0 件 (Git 未追跡の新規 2 ファイルは対象外) |
| `check_c_blank_lines.py` | この app は指摘なし。cplat の `process.c` は、`cplat_process_get_child_pid` で新たに出た空行の指摘 2 件を修正し、既存の指摘だけが残る |
| `check_functional_spec.py` | OK (cplat 274 件、process-orchestration-sample 37 件) |
| この app の `make doxy` | 警告なし |

この時点の未完了: Windows でのビルドとテスト (WBS 4.10)。完了の記録は、後続の「Windows での検証と CI」にあります。

### Windows での検証と CI (2026-11-29)

Windows の Claude Code が、2026-11-29 に検証しました。ユーザーの指示 (2026-11-29) により、次の結果を記録します。

Table: 成果物のコミット

| リポジトリ | コミット | 内容 |
| --- | --- | --- |
| ルート | `e997deb2` | 対処一式 |
| ルート | `04b4bdf0` | デモ app の構成の文書 |
| ルート | `91104bff` | CI の警告の解消 |
| cplat | `96dc0ca0` | NULL_DEVICE の継承の修正と `cplat_process_get_child_pid` の追加 |
| testfw | `5778b41` | `CancelIoEx`、`GetOverlappedResult`、`sys/socket` の mock |

Table: Windows の検証結果 (Windows の Claude Code、2026-11-29)

| 検証 | 結果 |
| --- | --- |
| `make` | 7 本すべて成功 |
| cplat の `processTest` | 24 件すべて合格。`StartOpensNullDeviceAsInheritableHandle` と `RunSyncWithNullDeviceStdioSucceeds` を含む |
| cplat の `exportTest` | 2 件すべて合格 |
| `process-orchestration-sample` のテスト | 28 件すべて合格。`orchestrationE2ETest` 4 件、`ipcTransportTest` 1 件、`ipcUnitTest` 23 件。`ScopeAndAddressLimit` を含む |
| `.warn` | 内容があるファイルなし |

報告の件数は、現行のテスト定義と次のとおり対応します (2026-11-29、grok。`test/src/` のテスト定義を読んだ結果)。

- `ipcUnitTest` は、Windows ではパラメーター化 11 件を `AF_UNIX` と名前付きパイプの 2 バックエンドで実行し、`ScopeAndAddressLimit` を加えて 23 件です (`ipcUnitTest.cc` の `INSTANTIATE_TEST_SUITE_P`)。報告の 23 件はこの定義と一致します。対策元 BL-004 の `RepeatedIdleDisconnectsAreSafe` はこの 11 件に含まれ、両バックエンドで合格しています。
- `ipcTransportTest` の Windows 向けは 1 件 (`TimedOutReadWaitsForCancelledIoBeforeReturning`) です。対策元 BL-005 の、取り消した入出力の完了待ちのテストです。報告の 1 件の合格はこのテストです。
- `orchestrationE2ETest` は 4 件で、報告と一致します。既定のバックエンドでの E2E が合格しています。
- 対策元 BL-009 (名前付きパイプの DACL、リモート接続の拒否、サーバーの作成ユーザーの確認) を直接確かめるテストは、`test/` のソースに見当たりません。名前付きパイプのバックエンドの 11 件は、DACL を設定する実装を通って合格しています。

Table: CI の結果

| run | 対象 | 結果 |
| --- | --- | --- |
| `46229065733` | ルートの `e997deb2` | 全ジョブ成功。警告のファイルあり (`c_cpp_properties.json` の同期漏れ、service-sample と cplat の Doxygen の参照) |
| `46245983300` | `91104bff` で警告のファイルを直した後 | 全ジョブ成功。警告の注釈なし |

コミット後の `check_c_topdown.py` を、2026-11-29 に grok が実行しました。対象は `app/process-orchestration-sample/prod` と `app/cplat/prod/libsrc/cplat/runtime/process.c` です。対象 16 ファイル、エラー 0 件、警告 0 件です。

### 受入条件の照合 (2026-11-29)

最終仕様の「受入条件」と、上記の検証記録を照合しました (grok)。

Table: 受入条件の照合

| 条件 | 判定 | 根拠 |
| --- | --- | --- |
| Linux の `make`、内容のある `.warn` がないこと、`make test` | 適合 | 2026-11-29 の局所検証 (27 件合格)。CI run `46229065733` と `46245983300` の全ジョブ成功 |
| `check_c_topdown.py`、`check_c_blank_lines.py`、`clang-format` | 適合 | 局所検証の記録。コミット後の `check_c_topdown.py` は対象 16 ファイルでエラー 0 件、警告 0 件 |
| 変更した Markdown の `text_style_jp.py` | 適合 (この追記の直前まで) | 2026-11-29 の局所検証。この追記分は、文書の確定時に同じコマンドで確認する |
| 公開ヘッダーの Doxygen と機能仕様 | 適合 | この app の `make doxy` は警告なし。`check_functional_spec.py` は OK |
| Windows のビルドと、内容のある `.warn` がないこと (C4013、C4996、LNK2019 を含む) | 適合 | `make` 7 本の成功。内容がある `.warn` なし |
| `ipcUnitTest` の両バックエンド、`orchestrationE2ETest` の既定バックエンド | 適合 | 23 件は Windows の 2 バックエンドの定義と一致。E2E 4 件は合格 |
| BL-004 と BL-005 の再現テスト | 適合 | `RepeatedIdleDisconnectsAreSafe` と `TimedOutReadWaitsForCancelledIoBeforeReturning` が合格 |
| cplat の NUL デバイスと子の PID | 適合 | `processTest` 24 件 (`StartOpensNullDeviceAsInheritableHandle`、`RunSyncWithNullDeviceStdioSucceeds` を含む) と `exportTest` 2 件が合格 |
| BL-009 の再現テスト (DACL、リモート拒否、作成ユーザーの確認) | 要否を評価するまで作らない | `test/` に、この内容を直接確かめるテストは見当たらない。名前付きパイプの 11 件は実装経路を通って合格。2026-11-29 のユーザーの決定 ([LADR-033](261128-process-orchestration-sample-review-fix-lightadr.md#ladr-033-名前付きパイプの保護を直接確かめるテストは要否を評価してから作る)) により、テストは作らず、要否の評価を残課題一覧の [BL-010](261128-process-orchestration-sample-review-fix-backlog.md#bl-010-名前付きパイプの保護-daclリモート接続の拒否作成ユーザーの確認-を直接確かめるテストの要否の評価) に残した。作業 WBS 4.6 は完了 |
| 対策元 backlog の全対象項目の最終状態と対処結果 | 記録済み (BL-014 は要確認) | `261127-process-orchestration-sample-backlog.md` の BL-001 と BL-002 は次フェーズへ転記。BL-003 〜 BL-013 と BL-015 〜 BL-019 は対処結果を記録。BL-014 は、メモリ確保の失敗の単体テストが見当たらず、最終状態を判断できない |

承認時に確認する事項: 名前付きパイプの保護 (DACL、リモート接続の拒否、作成ユーザーの確認) を直接確かめるテストの要否の評価は、残課題一覧の [BL-010](261128-process-orchestration-sample-review-fix-backlog.md#bl-010-名前付きパイプの保護-daclリモート接続の拒否作成ユーザーの確認-を直接確かめるテストの要否の評価) として残ります。テストは作っていません。対策元 BL-014 (OS API の mock と異常系の単体テスト) の最終状態は要確認です。メモリ確保の失敗を注入する単体テストが `test/` に見当たらず、対処済み、見送り、残課題への転記のどれにするかを決めていません。

2026-11-30 06:12:58 JST の Claude Code の対話で、ユーザー (Tetsuo Honda) が成果を承認しました。BL-010 は残課題のまま、対策元 BL-014 は「要確認」のままです。
