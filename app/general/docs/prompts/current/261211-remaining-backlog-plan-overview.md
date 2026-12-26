<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 15:34:25 JST
最終更新エージェント: claude code (親セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: 対策元の残課題一覧は、この文書の「棚卸しした残課題一覧のファイル」の表の F01 から F17 です。いずれも削除されている場合があります。
下流文書: `261211-remaining-backlog-plan-discussion.md` (検討用 Markdown)、`261211-remaining-backlog-plan-lightadr.md` (簡易 ADR)、`261211-remaining-backlog-plan-design.md` (最終仕様。推進計画)、`261211-remaining-backlog-plan-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。同一セッション内で会話の文脈が要約 (コンパクション) された後や、長い中断の後に作業を続ける場合も再開として扱います。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS と実態 (対象成果物の内容や差分、生成物、検証結果など) を照合したうえで、`← **CURRENT**` の項目 (並行作業中の待ち状態で `← **CURRENT**` がない場合は実施中 (🔁️) の項目) から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261211 残件の推進計画 全体管理

ファイル名: `261211-remaining-backlog-plan-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261211-remaining-backlog-plan-discussion.md`) に、決定事項は簡易 ADR (`261211-remaining-backlog-plan-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261211-remaining-backlog-plan

検討用 Markdown の版: 3

状態: 実施中

## 作業 WBS と進捗管理

この案件は、推進計画 (最終仕様 `261211-remaining-backlog-plan-design.md`) を作成して承認を受けた後、対策元の残課題一覧を更新し、推進計画のすべての案件 (保留、環境待ち、機材待ちを除く) の対策を順に完了させるところまでを範囲とします ([LADR-001](261211-remaining-backlog-plan-lightadr.md#ladr-001-この案件の範囲))。推進計画の作成の段階では、コード、正本文書、設定を変更しません。小項目 (末端項目) 1 件ごとに、着手直前 (🔁️ への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態の再判定) に、この文書を更新します。

対策元の残課題一覧 (F01 から F17) の更新は、第 2 ゲートの後の 4.1 から 4.3 で行います。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 残課題一覧の棚卸し (ルートと全サブモジュールの `docs/prompts/current/` と `docs/prompts/past/` の `*-backlog.md` 93 ファイルの一覧表の状態を読み取り、未対策の項目を抽出。結果は「対象と参照資料」)
    - ✅ 1.2. 現在のコードと Git の履歴による事実確認 (未対策の項目のうち、コードで前提を確かめられるものを読み取りだけで確認。結果は「事実確認の結果」)
    - ✅ 1.3. 論点の抽出と確認項目 ([Q-001](261211-remaining-backlog-plan-discussion.md#q-001-推進計画に載せる項目の範囲) から [Q-016](261211-remaining-backlog-plan-discussion.md#q-016-記載が食い違う対応策の直し方)) の作成、依頼に含まれる決定の簡易 ADR への記録 ([LADR-001](261211-remaining-backlog-plan-lightadr.md#ladr-001-この案件の範囲)、[LADR-002](261211-remaining-backlog-plan-lightadr.md#ladr-002-作業に使うエージェント))
    - ✅ 1.4. Q&A ターンごとのユーザー回答の受付と記録 (JST 日時、Git ユーザー名または発言者)。版 1 の 16 件と版 2 の 6 件を記録済み
    - ✅ 1.5. 回答に基づく前提の検証、簡易 ADR への決定事項の反映 (LADR-001 から LADR-013)、作業 WBS の見直し
    - ✅ 1.6. Q-016 のための F11 の BL-001 と BL-004 の調査 (Fable に依頼、読み取りのみ。結果は Q-021 と Q-022 の Context)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、解決済み Q の回答またはユーザーの明示的な指示との一致を確認)
- ✅ 3. 最終仕様 (推進計画) の作成と承認の受付
    - ✅ 3.1. `261211-remaining-backlog-plan-design.md` の作成 (案件の単位、順序、担当と環境、各案件の対象項目 (ファイルと課題 ID)、保留と見送りの区分、見直しの時点、案件ごとの体制)。Fable が作成
    - ✅ 3.2. 推進計画の受入条件との整合の確認 (未対策の 70 件がすべて、いずれかの案件または区分に割り当てられていること。案件 54、保留 8、機材待ち 3、閉じる 5、重複なし)
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート)
- 🔁️ 4. 承認された推進計画に従った作業の実施
    - ✅ 4.1. 状態が実態と食い違う項目の状態欄と経緯の更新 (予定: F10 `app/porter/.../261203-past-backlog-inventory-backlog.md` の BL-012、F07 `app/general/.../261203-past-backlog-inventory-backlog.md` の BL-009。Q-004 と Q-005 の回答に従う)
    - ✅ 4.2. 対策元の残課題一覧 F01 から F17 のメタ情報 (最終更新日時、最終更新エージェント、下流文書へのこの案件の文書のパス) の更新
    - ✅ 4.3. 推進計画で保留または見送りと決めた項目の、対策元の状態欄と「継続作業での経緯と対処」への記録 (LADR-007 から LADR-011 で確定した区分。再発待ちの 2 件は、この案件の終了時に再発の記録がないことを確かめて対策不要として閉じる)
    - ✅ 4.4. F11 の BL-001 と BL-004 の恒久対応案の訂正 (LADR-013)
    - ✅ 4.5. past の残課題一覧の状態の表記の揺れの統一 (7 ファイルの 9 行) と、整理状態の「整理済み」への更新 (2 ファイル) (LADR-005)
    - ✅ 4.6. 順序の先頭の案件 (P01 testfw の署名のメモリとテスト用ポート) の全体管理文書と検討用 Markdown の作成 (`framework/testfw/docs/prompts/current/261211-testfw-signature-memory-overview.md` ほか。調査は kiro-cli (auto))
    - 🔁️ 4.7. 推進計画の各案件の対策の推進と完了 (各案件の進行は、それぞれの全体管理文書で管理する)
        - ✅ 4.7.1. P01 testfw の署名のメモリとテスト用ポート (`261211-testfw-signature-memory`)。作業 4 まで完了。2026-12-13 23:26 に成果物の承認を受領し完了
        - ✅ 4.7.2. P02 CI の時間とビルドの予算 (`261211-ci-windows-job-time`)。作業 4 まで完了 (予算 12 を受け入れ、`ci.yml` に根拠を記載、対策元の 3 件を対応済み、残課題 2 件を整理)。第 3 ゲート待ち (`app/general/docs/prompts/current/261211-ci-windows-job-time-overview.md`) (2026-12-26 に成果物を承認)
        - ✅ 4.7.3. P03 cplat の欠陥の疑いと小さな修正 (`261212-cplat-defect-suspects`)。作業 4 まで完了 (cplat b51dbc46 ほか、Linux と Windows で確認)。2026-12-13 23:26 に成果物の承認を受領し完了
        - ✅ 4.7.4. P04 Windows の長いパス (`windows-long-path-cplat`)。前提合意版 7 を承認済み。段階 0 から 7 と段階 9 は完了、段階 10 は porter の行を除き完了 (長い TMP の対策を含む。CI 49206141673 が成功)。段階 8 は porter の packet-trace の案件の後、段階 11 は test-bed での確認でユーザーへの確認が先に要る (`app/cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) (全段階が完了し、2026-12-26 に成果物を承認)
        - ✅ 4.7.5. P05 空白を含む場所での OpenSSL のビルド (`openssl-path-space-build`)。作業 4 まで完了。2026-12-13 23:26 に成果物の承認を受領し完了 (`framework/makefw/docs/prompts/past/261213-openssl-path-space-build-overview.md`)
        - ⏸️ 4.7.6. P06 から P18 (推進計画の順序と並行の想定に従い、着手時に子項目を追加する)
    - ⏸️ 4.8. 作成・更新した Markdown の機械的検証 (`text_style_jp.py --dry-run` と `--in-place`)
    - ⏸️ 4.9. 受入条件への適合確認
    - ⏸️ 4.10. 簡易 ADR の最終確認
    - ⏸️ 4.11. 残課題一覧 (`261211-remaining-backlog-plan-backlog.md`) の再構築と整理 (この案件で生じた見送りがある場合だけ作成)
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 推進計画、対策元の更新の一覧、検証結果の提示
    - ⏸️ 5.2. 対話セッションにおける成果物の承認の受付

## 対象と参照資料

対象成果物: 推進計画 (`261211-remaining-backlog-plan-design.md`)。第 2 ゲートの後は、対策元の残課題一覧 F01 から F17 のメタ情報、状態欄、「継続作業での経緯と対処」(範囲は Q-014 の回答で確定)。

今回の対象範囲: リポジトリ全体 (ルートと全サブモジュール) の未対策の残課題の棚卸しと、順序、案件の単位、担当と環境の計画。個々の残課題の対策は対象外で、計画に従って別の案件として起こします。

書き込み可能な検討文書: この文書、検討用 Markdown (`261211-remaining-backlog-plan-discussion.md`)、簡易 ADR (`261211-remaining-backlog-plan-lightadr.md`)

参照資料と版: ルート `29c236ac`、`app/cplat` `4d3c0428`、`app/porter` `60062b9`、`app/cjson` `e9cb354`、`framework/makefw` `98397d5`、`framework/doxyfw` `dd1dc28`、`framework/docsfw` `368fc9e`、`framework/testfw` `d11fd47` (いずれも 2026-12-11 の作業ツリー。未コミットの変更なし)。

### 棚卸しの方法と件数

- `app/*/docs/prompts/{current,past}/` と `framework/*/docs/prompts/{current,past}/` の `*-backlog.md` を `find` で列挙しました。93 ファイルです (current 17、past 76)。
- 各ファイルの「残課題一覧」の表の状態の欄を読み取りました。表の行は 518 件です。
- 状態が対策済み、対応済み、完了、解消、移管済、次フェーズへ転記、対策不要のいずれかで始まる行は 439 件です。
- 残る 79 件のうち 9 件は past のファイルにあり、状態の語が上記と異なるだけで、対策または判断が済んでいます (下の「past に残る状態の表記の揺れ」)。
- 未対策の項目は 70 件で、すべて current の 17 ファイルにあります。内訳は、未着手 68 件 (「未着手 (再発したら調査)」の 2 件を含む)、対応中 2 件です。
- past の 76 ファイルに、未対策の項目は残っていません。

### 棚卸しした残課題一覧のファイル

current の 17 ファイルです。上流の案件はすべて第 3 ゲートを通過して完了しており、未対策の残課題があるため current に残っています。

| キー | ファイル | 上流の案件の状態 | 表の行 | 未対策 |
| --- | --- | --- | --- | --- |
| F01 | [cplat 261130-cplat-account-session](../../../../cplat/docs/prompts/current/261130-cplat-account-session-backlog.md) | 完了 (2026-12-04)。作業 WBS の 4.1 が ⚠️ のまま | 3 | 2 |
| F02 | [cplat 261201-clock-time-types-followup](../../../../cplat/docs/prompts/current/261201-clock-time-types-followup-backlog.md) | 完了 (2026-12-04) | 3 | 2 |
| F03 | [cplat 261203-past-backlog-inventory](../../../../cplat/docs/prompts/current/261203-past-backlog-inventory-backlog.md) | 棚卸しの記録 (上流の案件なし) | 1 | 1 |
| F04 | [cplat 261204-managed-system](../../../../cplat/docs/prompts/past/261204-managed-system-backlog.md) | 完了 | 2 | 2 |
| F05 | [cplat 261205-service-dispatcher-testfw-mock](../../../../cplat/docs/prompts/past/261205-service-dispatcher-testfw-mock-backlog.md) | 完了 | 1 | 1 |
| F06 | [cplat 261205-systemd-live-verification](../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md) | 完了 | 4 | 4 |
| F07 | [general 261203-past-backlog-inventory](261203-past-backlog-inventory-backlog.md) | 棚卸しの記録 (上流の案件なし) | 27 | 18 |
| F08 | [general 261205-test-hang-and-bin-test-skip](261205-test-hang-and-bin-test-skip-backlog.md) | 完了 | 1 | 1 |
| F09 | [general 261205-test-tag-placement](261205-test-tag-placement-backlog.md) | 完了 | 3 | 3 |
| F10 | [porter 261203-past-backlog-inventory](../../../../porter/docs/prompts/current/261203-past-backlog-inventory-backlog.md) | 棚卸しの記録 (上流の案件なし) | 12 | 11 |
| F11 | [porter 261205-porter-test-diagnostics](../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-backlog.md) | 完了 | 7 | 6 |
| F12 | [porter 261209-porter-bidir-connect-race](../../../../porter/docs/prompts/past/261209-porter-bidir-connect-race-backlog.md) | 完了 (2026-12-09) | 1 | 1 |
| F13 | [pos 261205-process-orchestration-sample-backlog-phase3](../../../../process-orchestration-sample/docs/prompts/current/261205-process-orchestration-sample-backlog-phase3-backlog.md) | 完了 | 11 | 11 |
| F14 | [doxyfw 261203-past-backlog-inventory](../../../../../framework/doxyfw/docs/prompts/current/261203-past-backlog-inventory-backlog.md) | 棚卸しの記録 (上流の案件なし) | 4 | 4 |
| F15 | [makefw 261203-past-backlog-inventory](../../../../../framework/makefw/docs/prompts/current/261203-past-backlog-inventory-backlog.md) | 棚卸しの記録 (上流の案件なし) | 1 | 1 |
| F16 | [makefw 261205-makefw-windows-long-path-remaining](../../../../../framework/makefw/docs/prompts/current/261205-makefw-windows-long-path-remaining-backlog.md) | 転記の記録 (上流の案件は past) | 1 | 1 |
| F17 | [makefw 261205-path-space-doc-alignment-remaining](../../../../../framework/makefw/docs/prompts/past/261205-path-space-doc-alignment-remaining-backlog.md) | 転記の記録 (上流の案件は past) | 1 | 1 |

依頼で確認の対象に挙げられた `app/general` の 2 案件 (F08 の `261205-test-hang-and-bin-test-skip` と F09 の `261205-test-tag-placement`) は、全体管理文書の状態が「完了 (第 3 ゲートで成果物を承認)」で、作業 WBS はすべて ✅ です。進行中の作業はなく、残っているのは残課題 (F08 に 1 件、F09 に 3 件) だけです。

### 未対策の項目の一覧

「まとまり」は、対象と変更箇所が近い項目をこの文書の作成者が仮に束ねたものです。案件の単位として採用するかは [Q-003](261211-remaining-backlog-plan-discussion.md#q-003-案件のまとめ方) で確認します。規模感は、小 (1 つの変更で閉じる)、中 (設計の合意と複数ファイルの変更が要る)、大 (新しい機能の設計か、環境の用意が要る) の目安です。

「Windows」の列の意味は次のとおりです。

- 不要: Linux (WSL) だけで完結します。
- ビルド: Windows のセッションでの make と make test の確認が要ります (一般ユーザーで可)。
- 一般: Windows の実機での操作や測定が要ります (一般ユーザーで可)。
- 管理者: 管理者権限、別のアカウント、ドメイン参加などが要ります。手元の Windows (10.0.26300、管理者権限なし、ドメイン未参加、別の一般ユーザーなし) では実施できません。
- 機材: サスペンドできる実機、複数のホスト、物理ルーター、ReFS のボリューム、古い Windows の版など、手元にない機材が要ります。
- CI: GitHub Actions のランナーで確かめます。

| まとまり | ファイル | 課題 ID | 題名 | 状態 | 優先度 | 規模感 | 依存 | Windows |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| A testfw の改善 | F12 | BL-001 | testfw の入力の署名がライブラリを丸ごとメモリへ読む | 未着手 | 高 | 小 | なし | ビルド |
| A testfw の改善 | F07 | BL-026 | `allocateTestPort()` が Windows で Firewall の確認画面を出させる | 未着手 | 低 | 小 | なし | 一般 |
| B テストのコメントの検査の残り | F09 | BL-001 | 確認のタグを移していない文が残る | 未着手 | 低 | 小 | なし | ビルド |
| B テストのコメントの検査の残り | F09 | BL-002 | 行末のタグで折り返された確認の文を検査が指摘しない | 未着手 | 中 | 中 | なし | 不要 |
| B テストのコメントの検査の残り | F09 | BL-003 | `check_test_comments.py` がヘッダー (.h) を検査しない | 未着手 | 低 | 小 | なし | 不要 |
| B テストのコメントの検査の残り | F11 | BL-007 | 改名したテストのファイルに表記の指摘が残る | 未着手 | 低 | 小 | なし | 不要 |
| B テストのコメントの検査の残り | F13 | BL-022 | cplat の IPC テストに `check_c_blank_lines.py` の指摘が残る | 未着手 | 低 | 小 | なし | ビルド |
| C テスト ディレクトリの再構成の残り | F11 | BL-001 | packetEmissionTest の再構成 (T-15) が規則で決まらない | 未着手 | 中 | 中 | 規則の合意 | ビルド |
| C テスト ディレクトリの再構成の残り | F11 | BL-002 | porter-testTest の新設 (T-19) に必要な mock がない | 未着手 | 中 | 中 | なし | ビルド |
| C テスト ディレクトリの再構成の残り | F11 | BL-003 | ルートの app の再構成 (T-10、T-16、T-17、T-18) が規則で決まらない | 未着手 | 中 | 中 | 規則の合意 | ビルド |
| C テスト ディレクトリの再構成の残り | F11 | BL-005 | cplat の再構成 (7 項目) が規則で決まらない | 未着手 | 中 | 大 | 規則の合意 | ビルド |
| C テスト ディレクトリの再構成の残り | F11 | BL-006 | testfw の 4 つのテスト ディレクトリが規則の例外に列挙されていない | 未着手 | 低 | 小 | なし | 不要 |
| D cplat の欠陥の疑いと小さな修正 | F04 | BL-001 | Windows の引数の引用でバックスラッシュが不足する疑い | 未着手 | 中 | 小 | なし | ビルド |
| D cplat の欠陥の疑いと小さな修正 | F04 | BL-002 | Linux の終了処理のシグナル ハンドラーが排他ロックを取る | 未着手 | 中 | 中 | なし | ビルド |
| D cplat の欠陥の疑いと小さな修正 | F05 | BL-001 | `win32.h` の `extern "C"` のガードの欠落 | 未着手 | 低 | 小 | なし | ビルド |
| D cplat の欠陥の疑いと小さな修正 | F13 | BL-012 | 事前の条件で値が常に決まる製品のソースの条件 | 未着手 | 低 | 中 | なし | ビルド |
| D cplat の欠陥の疑いと小さな修正 | F13 | BL-019 | makepart.mk に残る Windows の `LIBS += ws2_32` | 未着手 | 低 | 小 | なし | ビルド |
| D cplat の欠陥の疑いと小さな修正 | F13 | BL-021 | cplat の IPC の実機検証手順から個別 app への参照の解消 | 未着手 | 低 | 小 | なし | 不要 |
| E Windows の長いパス | F07 | BL-018 | `cplat_remove()` が `MAX_PATH` 以上のパスを削除できない | 未着手 | 中 | 中 | BL-022 と共通化 | 一般 |
| E Windows の長いパス | F07 | BL-019 | 昇格プロセス側の結果のファイルのパスが 780 バイト以上だと受け取れない | 未着手 | 低 | 小 | 昇格の往復は管理者 | 一般 |
| E Windows の長いパス | F07 | BL-020 | porter-test の一時ファイルのパスの配列が固定長 | 未着手 | 低 | 小 | BL-018 | 一般 |
| E Windows の長いパス | F07 | BL-021 | ファイル識別子が 64 ビットで ReFS で一意とは限らない | 未着手 | 低 | 中 | 公開構造体の大きさの変更 | 機材 |
| E Windows の長いパス | F07 | BL-022 | `cplat_path_is_same_file()` が長くなる相対パスを「存在しない」と判定する | 未着手 | 低 | 中 | BL-018 と共通化 | 一般 |
| E Windows の長いパス | F07 | BL-024 | cplat の DLL に依存する実行ファイルを長いディレクトリから起動できない | 未着手 | 中 | 小 | なし | 一般 |
| E Windows の長いパス | F07 | BL-025 | `mt -outputresource` が `activeCodePage` を消す | 未着手 | 低 | 小 | なし | 一般 |
| E Windows の長いパス | F16 | BL-001 | 上限の検査が Windows だけにある obj の成果物を短く数える | 未着手 | 低 | 小 | なし | 不要 |
| F CI の時間とビルドの予算 | F08 | BL-001 | CI の Windows のジョブが 6 時間の上限に近い | 未着手 | 中 | 中 | なし | CI |
| F CI の時間とビルドの予算 | F07 | BL-008 | makefw の並列の予算を Windows の実機で測っていない | 未着手 | 中 | 小 | BL-016 と合わせて判断 | 一般 |
| F CI の時間とビルドの予算 | F07 | BL-016 | 予算の割り振りの前後で CI の所要時間を比べていない | 未着手 | 中 | 小 | BL-008 と合わせて判断 | CI |
| G Windows の管理者権限が要る実機確認 | F01 | BL-002 | 実機での事前の確認 (W0) と手動の検証 (W14) の未実施 | 未着手 | 高 | 大 | 環境の用意 | 管理者 |
| G Windows の管理者権限が要る実機確認 | F06 | BL-004 | Windows の SCM でのサービス基盤 API の実機確認 | 未着手 | 中 | 中 | 環境の用意 | 管理者 |
| G Windows の管理者権限が要る実機確認 | F07 | BL-007 | サービスの制御ハンドラーの直列実行を実機で確かめていない | 未着手 | 低 | 小 | F06 BL-004 と同じ環境 | 管理者 (CI で代替の案あり) |
| G Windows の管理者権限が要る実機確認 | F07 | BL-010 | 別のアカウントで昇格した場合の出力パイプの接続 | 未着手 | 中 | 中 | 環境の用意 | 管理者 |
| G Windows の管理者権限が要る実機確認 | F07 | BL-013 | コンソールへの再接続の後に書き込みが失敗する原因が未特定 | 未着手 | 中 | 中 | 昇格を含む部分は管理者 | 一般と管理者 |
| G Windows の管理者権限が要る実機確認 | F07 | BL-014 | SYSTEM アカウントの一時ディレクトリの選択 | 未着手 | 低 | 小 | 環境の用意 | 管理者 (CI で代替の案あり) |
| H cplat の機能の追加 | F01 | BL-001 | Linux での PAM によるパスワードの検証 | 未着手 | 低 | 大 | testfw の mock | 不要 |
| H cplat の機能の追加 | F03 | BL-001 | プロセス優先度のプラットフォーム共通抽象化 | 未着手 | 中 | 大 | 利用実績の確認 | ビルド |
| H cplat の機能の追加 | F13 | BL-002 | 別のプロセスや接続相手のアカウントを取得する公開関数がない | 未着手 | 中 | 中 | F13 BL-016 と合わせて設計 | ビルド |
| H cplat の機能の追加 | F13 | BL-003 | 所有者だけに許可するセキュリティ属性を作る公開関数がない | 未着手 | 低 | 中 | なし | ビルド |
| H cplat の機能の追加 | F13 | BL-013 | mock_cplat_ipc の実行時の委譲を確かめていない | 未着手 | 低 | 小 | 利用側のテスト | ビルド |
| H cplat の機能の追加 | F13 | BL-016 | 共通サービス空間の実装と異ユーザーの実機検証 | 未着手 | 中 | 大 | 検証は管理者 | 管理者 |
| H cplat の機能の追加 | F13 | BL-017 | Windows 専用の IPC 単体テスト 3 ディレクトリの条件網羅の確認 | 未着手 | 低 | 中 | なし | ビルド |
| H cplat の機能の追加 | F13 | BL-018 | 古い Windows の版での `SIO_AF_UNIX_GETPEERPID` の実機確認 | 未着手 | 低 | 小 | 環境の用意 | 機材 |
| H cplat の機能の追加 | F13 | BL-020 | 権限が 2^32 以上の SID の文字列化の Windows 実機確認 | 未着手 | 低 | 小 | なし | ビルド |
| I Linux の実機と systemd の確認 | F06 | BL-001 | S7 の gdb のノンストップ モードによる確認の不成立 | 未着手 | 中 | 小 | 確認方法の合意 | 不要 |
| I Linux の実機と systemd の確認 | F06 | BL-002 | S2 の start-limit-hit が systemd 239 で示されない | 未着手 | 低 | 小 | 判定基準の合意 | 不要 |
| I Linux の実機と systemd の確認 | F06 | BL-003 | 実機でのサスペンドとシャットダウンの取り消しでのインヒビター ロックの確認 | 未着手 | 低 | 中 | 環境の用意 | 機材 (Linux) |
| I Linux の実機と systemd の確認 | F02 | BL-001 | システム休止を伴う待機の実機確認が未実施 | 未着手 | 低 | 中 | 環境の用意 | 機材 (Linux と Windows) |
| J porter の性能とネットワーク | F10 | BL-001 | Windows/WSL 相互接続試験のスクリプトの Windows での実行の確認 | 未着手 | 低 | 小 | なし | 一般 |
| J porter の性能とネットワーク | F10 | BL-002 | 小さいメッセージと圧縮送信で性能の再評価が済んでいない | 未着手 | 中 | 中 | F10 BL-004 | 一般 |
| J porter の性能とネットワーク | F10 | BL-003 | Linux の 5,000 byte の TCP 送信で処理件数が約 17% 低い | 未着手 | 低 | 小 | なし | 不要 |
| J porter の性能とネットワーク | F10 | BL-004 | Windows の圧縮送信の処理件数が測定ごとに大きく変わる | 未着手 | 低 | 小 | なし | 一般 |
| J porter の性能とネットワーク | F10 | BL-005 | multicast の多数の受信者での確認を複数のホストで行っていない | 未着手 | 低 | 中 | 環境の用意 | 機材 |
| J porter の性能とネットワーク | F10 | BL-007 | Windows で N 対 1 の送出上限を有効にすると処理件数が約 10% 下がる | 未着手 | 低 | 中 | なし | 一般 |
| J porter の性能とネットワーク | F10 | BL-008 | Registered I/O の専用のソケットによる一括の送信が未検討 | 未着手 | 低 | 大 | F10 BL-009 | 一般 |
| J porter の性能とネットワーク | F10 | BL-009 | Windows の一括の送信の性能の基準の扱いが未確定 | 未着手 | 低 | 小 | F10 BL-008、BL-011 | 一般 |
| J porter の性能とネットワーク | F10 | BL-010 | 暗号化と複数経路の UDP の一括の送信の性能を測っていない | 未着手 | 低 | 中 | なし | 一般 |
| J porter の性能とネットワーク | F10 | BL-011 | Windows の p1 の 1,000 byte の blocking の測定が残っている | 未着手 | 低 | 小 | F10 BL-004 | 一般 |
| J porter の性能とネットワーク | F07 | BL-002 | マルチキャストの TTL がルーター越しで効くかを確かめていない | 未着手 | 低 | 中 | 名前空間の作成の許可 | 不要 (実機なら機材) |
| J porter の性能とネットワーク | F07 | BL-003 | 実運用の負荷下での通信停止の時間を測っていない | 未着手 | 中 | 中 | なし | 一般 |
| J porter の性能とネットワーク | F02 | BL-002 | 送出可能キャッシュの格納などが旧版の 2 倍を超える | 未着手 | 低 | 中 | なし | 一般 |
| K doxyfw の Chrome の保存領域 | F14 | BL-001 | Chrome の内部で保存領域の値が失われる原因が未確認 | 未着手 | 低 | 中 | なし | 不要 |
| K doxyfw の Chrome の保存領域 | F14 | BL-002 | Windows での発生有無が未確認 | 未着手 | 低 | 小 | なし | 一般 |
| K doxyfw の Chrome の保存領域 | F14 | BL-003 | 以前の観測が今回の実験で再現しない | 未着手 | 低 | 小 | なし | 不要 |
| K doxyfw の Chrome の保存領域 | F14 | BL-004 | Chromium の不具合トラッカーへの報告が未送信 | 未着手 | 低 | 小 | F14 BL-001、BL-002 | 不要 |
| L 再発待ちとその他 | F07 | BL-017 | porter-test の出力のテストが 1 回だけ終了コード 127 で失敗した | 未着手 (再発したら調査) | 中 | 小 | 再発 | 一般 |
| L 再発待ちとその他 | F15 | BL-001 | MSVC の差分ビルドで古いオブジェクトが残った事象が再現しない | 未着手 (再発したら調査) | 低 | 小 | 再発 | 一般 |
| L 再発待ちとその他 | F17 | BL-001 | 半角空白を含む場所では OpenSSL をソースからビルドできない | 未着手 | 低 | 中 | なし | ビルド |
| M 状態の整合だけが残る項目 | F07 | BL-009 | 受入条件 9 の実機確認の包括項目が残っている | 対応中 (Linux 分) | 中 | 小 | F07 BL-010、BL-013 | 不要 (記録の更新) |
| M 状態の整合だけが残る項目 | F10 | BL-012 | porter-bench の p7 が接続・登録で失敗することがある | 対応中 | 低 | 小 | なし | 不要 (記録の更新) |

まとまりごとの件数は、A 2、B 5、C 5、D 6、E 8、F 3、G 6、H 9、I 4、J 13、K 4、L 3、M 2 で、合計 70 件です。

### 事実確認の結果

2026-12-11 の作業ツリーを読み取りだけで確認しました。make とテストは実行していません。状態の確定は Q で確認します。

すでに解消しているように見える項目は 1 件です。

- F10 の BL-012 (porter-bench の p7 の失敗): 状態は「対応中 (継続案件 261205-porter-test-diagnostics)」です。原因は同案件の BL-004 (双方向の通信種別で最初の送信が破棄される) と特定され、BL-004 は継続案件 `261209-porter-bidir-connect-race` で「対策済み」になっています (F11 の一覧表)。同案件の全体管理文書は、porter のコミット `71db979` の後に、p7 の起動 350 回 (5 つの並び × 50 回) が Linux と Windows の両方で失敗 0 だったと記録しています (受入条件 AC-04 は合格)。F10 の BL-012 の状態と経緯には、この結果が反映されていません。扱いは [Q-004](261211-remaining-backlog-plan-discussion.md#q-004-解消済みに見える-p7-の失敗の項目の状態) で確認します。

状態が実態より古い項目は 1 件です。

- F07 の BL-009 (受入条件 9 の実機確認の包括項目): 状態は「対応中 (Linux 分。継続案件 261205-systemd-live-verification)」ですが、その継続案件は第 3 ゲートを通過して完了しています。Linux 分の個別の項目は、F07 の BL-011 が完了、BL-012 が F06 の BL-001 へ転記済みです。残る内訳は Windows の F07 の BL-010 と BL-013 です。扱いは [Q-005](261211-remaining-backlog-plan-discussion.md#q-005-実機確認の包括項目の閉じ方) で確認します。

現在のコードで前提が今も成り立つことを確かめた項目は次のとおりです。

| ファイル | 課題 ID | 確認した事実 |
| --- | --- | --- |
| F12 | BL-001 | `framework/testfw/bin_internal/compute_test_signature.sh:226` が `hashlib.md5(f.read())` のままです |
| F05 | BL-001 | `app/cplat/prod/include/cplat/win32/win32.h` に `extern "C"` がなく、`serviceApiTest.cc:4` と `fileApiTest.cc:4` に回避の `extern "C"` が残っています |
| F04 | BL-001 | `app/cplat/prod/libsrc/cplat/runtime/process.c` の `append_windows_quoted_arg()` に「2 倍にエスケープする」のコメントが残っています。動作は確かめていません |
| F04 | BL-002 | `app/cplat/prod/libsrc/cplat/runtime/shutdown.c` の `invoke_shutdown_request_callbacks_once()` が `s_shutdown_lock` を使う構成のままです |
| F09 | BL-003 | `app/general/bin/check_test_comments.py:37` の `DEFAULT_PATHSPECS` が `.cc` だけです |
| F11 | BL-007 | `text_style_jp.py --mode cpp --dry-run` で、4 ファイルに記録と同じ 12 件 (1、8、2、1 件) の指摘が出ます |
| F13 | BL-022 | `check_c_blank_lines.py` の指摘が `libcplat_ipcTest` に 51 件、`integration/ipc` に 74 件出ます (記録は 50 件と 74 件) |
| F13 | BL-019 | `app/process-orchestration-sample` の 3 つの `makepart.mk` に `LIBS += ws2_32` が残っています |
| F13 | BL-021 | `app/cplat/docs/ipc-manual-verification.md:86` に個別 app の文書への参照が残っています |
| F13 | BL-016 | `app/cplat/prod/libsrc/cplat_ipc/ipc_endpoint.c:106` に `CPLAT_IPC_SCOPE_SYSTEM` の分岐が残っています |
| F16 | BL-001 | `framework/makefw/bin/check_windows_path_budget.py` に `.exe` や `.link-head` を数える処理が見当たりません |
| F07 | BL-018 | `app/cplat/prod/libsrc/cplat/crt/stdio.c:386` が固定長の `wpath[PLATFORM_PATH_MAX]` のままです |
| F07 | BL-019 | `elevated_process.c:320` の `s_result_target_path` が固定長のままです |
| F07 | BL-020 | `app/porter/prod/src/cmd/porter-test/porter-test.c:1073` の `tmp_path[PLATFORM_PATH_MAX]` と `:1100` の `remove()` が残っています |
| F07 | BL-021 | `file.h:84` の `uint64_t index` と、`file.c:509`、`:564` の `GetFileInformationByHandle()` が残っています |
| F07 | BL-022 | `path_identity.c:124` が固定長の配列のままで、`GetFullPathNameW` の呼び出しがありません |
| F07 | BL-026 | `framework/testfw/libsrc/test_com/testPort_windows.cc:242` が `INADDR_ANY` のままです |
| F08 | BL-001 | `.github/workflows/ci.yml` のジョブは `build-and-test-windows` が 1 つのままです |
| F17 | BL-001 | `app/openssl/bin_internal/build_openssl.py:304` が空白を含む prefix で停止する処理のままです |
| F03 | BL-001 | `app/cplat/prod/include/cplat/runtime/` に `process_priority_linux.h` と `process_priority_windows.h` だけがあります |
| F01 | BL-001 | `app/cplat/prod` に `pam_start` の呼び出しがありません |
| F10 | BL-010 | `porter-bench.cc` に暗号化と経路の数を指定する項目が見当たりません |

上記以外の項目 (実機確認、性能の測定、再発待ち) は、コードの読み取りでは確かめられません。各ファイルの「着手前の調査」(2026-12-03) の記載を前提にしています。

### 記録の不整合

- F11 の BL-001 (packetEmissionTest の再構成): 「推奨される対応策」の恒久対応案が、双方向の通信種別の CONNECTED の条件の見直しになっています。これは同じファイルの BL-004 (対策済み) の内容で、BL-001 の題名と事象 (テストの移し先が規則で決まらない) に対応していません。扱いは [Q-016](261211-remaining-backlog-plan-discussion.md#q-016-記載が食い違う対応策の直し方) で確認します。
- F01 の上流の全体管理文書 (`261130-cplat-account-session-overview.md`) は、状態が完了ですが、作業 WBS の 4.1 (W0 実機での事前の確認) が ⚠️ のまま残っています。未確認の事項は F01 の BL-002 へ送られています。

### past に残る状態の表記の揺れ

次の 9 行は、状態の語が標準の語 (対策済み、移管済など) と異なりますが、記載から対策または判断が済んでいると読み取れます。未対策の 70 件には含めていません。そろえるかは [Q-015](261211-remaining-backlog-plan-discussion.md#q-015-past-の残課題一覧の状態の表記の揺れ) で確認します。

| ファイル (past) | 課題 ID | 状態の記載 |
| --- | --- | --- |
| general 261024-test-assert-comment-followup5 | BL-001 | 実施しない (2026-10-25、ユーザーの判断) |
| general 261108-source-comment-residual | BL-003、BL-004、BL-028 | 後続案件で対処済み |
| general 261114-makefw-windows-backlog | BL-001 | 対策しない |
| general 261130-consumable-backlog-items-phase2 | BL-003 | 移管先で対策済み (makefw `df3c627`) |
| pos 261127-process-orchestration-sample | BL-002 | 前半は対策済み、後半は移管済 |
| pos 261128-process-orchestration-sample-review-fix | BL-009 | 前半は対策済み、後半は移管済 |
| pos 261130-process-orchestration-sample-remaining-backlog | BL-009 | 一部対策済み (残りは F13 の BL-017 へ移管済) |

このほか、past の 2 ファイル (`app/cjson` の `261126-cjson-patch-check-backlog.md` と `app/general` の `261209-agree-before-implement-progress-retro-backlog.md`) は、整理状態が「随時追記中」のままですが、表の行はすべて対策済みです。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 依頼 (残課題を棚卸しし、順序、案件の単位、担当を計画する)。[LADR-001](261211-remaining-backlog-plan-lightadr.md#ladr-001-この案件の範囲) |
| 範囲・境界 | 確認済み | Q-001、Q-014、Q-015、Q-019 で解決済み (LADR-001、LADR-003、LADR-005) |
| 入力・根拠 | 確認済み | Q-004、Q-005、Q-016、Q-021、Q-022 で解決済み (LADR-005、LADR-013) |
| 整合性・依存関係 | 確認済み | [Q-002](261211-remaining-backlog-plan-discussion.md#q-002-優先順位の基準)、[Q-003](261211-remaining-backlog-plan-discussion.md#q-003-案件のまとめ方)、[Q-006](261211-remaining-backlog-plan-discussion.md#q-006-完了済みで-current-に残る案件の文書の置き場所) で解決済み |
| 実現性・例外 | 確認済み | Q-007 から Q-013、Q-017、Q-018、Q-020 で解決済み (LADR-002、LADR-007 から LADR-012) |
| 受入条件・検証 | 確認済み | Q-019 で範囲が確定。受入条件は「対象成果物と合意版」 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261211-remaining-backlog-plan-discussion.md#q-001-推進計画に載せる項目の範囲) | 推進計画に載せる項目の範囲 | 解決済み | なし | [LADR-003](261211-remaining-backlog-plan-lightadr.md#ladr-003-推進計画に載せる範囲と順序の基準) |
| [Q-002](261211-remaining-backlog-plan-discussion.md#q-002-優先順位の基準) | 優先順位の基準 | 解決済み | Q-001 | [LADR-003](261211-remaining-backlog-plan-lightadr.md#ladr-003-推進計画に載せる範囲と順序の基準) |
| [Q-003](261211-remaining-backlog-plan-discussion.md#q-003-案件のまとめ方) | 案件のまとめ方 | 解決済み | Q-002 | [LADR-004](261211-remaining-backlog-plan-lightadr.md#ladr-004-案件の単位と同時に進める数) |
| [Q-004](261211-remaining-backlog-plan-discussion.md#q-004-解消済みに見える-p7-の失敗の項目の状態) | 解消済みに見える p7 の失敗の項目の状態 | 解決済み | なし | [LADR-005](261211-remaining-backlog-plan-lightadr.md#ladr-005-実態と食い違う状態と表記の揺れの更新) |
| [Q-005](261211-remaining-backlog-plan-discussion.md#q-005-実機確認の包括項目の閉じ方) | 実機確認の包括項目の閉じ方 | 解決済み | Q-007 | [LADR-005](261211-remaining-backlog-plan-lightadr.md#ladr-005-実態と食い違う状態と表記の揺れの更新) |
| [Q-006](261211-remaining-backlog-plan-discussion.md#q-006-完了済みで-current-に残る案件の文書の置き場所) | 完了済みで current に残る案件の文書の置き場所 | 解決済み | Q-014 | [LADR-006](261211-remaining-backlog-plan-lightadr.md#ladr-006-完了済みで-current-に残る案件の置き場所) |
| [Q-007](261211-remaining-backlog-plan-discussion.md#q-007-windows-の管理者権限が要る実機確認の扱い) | Windows の管理者権限が要る実機確認の扱い | 解決済み | Q-002 | [LADR-012](261211-remaining-backlog-plan-lightadr.md#ladr-012-まとまり-g-の確認に使う検証機) |
| [Q-008](261211-remaining-backlog-plan-discussion.md#q-008-手元にない機材が要る確認の扱い) | 手元にない機材が要る確認の扱い | 解決済み | Q-007 | [LADR-007](261211-remaining-backlog-plan-lightadr.md#ladr-007-手元にない機材が要る確認の扱い) |
| [Q-009](261211-remaining-backlog-plan-discussion.md#q-009-porter-の性能の調査の扱い) | porter の性能の調査の扱い | 解決済み | Q-002 | [LADR-008](261211-remaining-backlog-plan-lightadr.md#ladr-008-porter-の性能の調査の扱い) |
| [Q-010](261211-remaining-backlog-plan-discussion.md#q-010-doxyfw-の-chrome-の保存領域の調査の扱い) | doxyfw の Chrome の保存領域の調査の扱い | 解決済み | Q-002 | [LADR-009](261211-remaining-backlog-plan-lightadr.md#ladr-009-doxyfw-の-chrome-の保存領域の調査の扱い) |
| [Q-011](261211-remaining-backlog-plan-discussion.md#q-011-再発待ちの項目の扱い) | 再発待ちの項目の扱い | 解決済み | なし | [LADR-010](261211-remaining-backlog-plan-lightadr.md#ladr-010-再発待ちの項目の扱い) |
| [Q-012](261211-remaining-backlog-plan-discussion.md#q-012-cplat-の機能の追加の扱い) | cplat の機能の追加の扱い | 解決済み | Q-002 | [LADR-011](261211-remaining-backlog-plan-lightadr.md#ladr-011-cplat-の機能の追加の扱い) |
| [Q-013](261211-remaining-backlog-plan-discussion.md#q-013-同時に進める案件の数) | 同時に進める案件の数 | 解決済み | Q-003 | [LADR-004](261211-remaining-backlog-plan-lightadr.md#ladr-004-案件の単位と同時に進める数) |
| [Q-014](261211-remaining-backlog-plan-discussion.md#q-014-第-2-ゲートの後にこの案件で行う作業の範囲) | 第 2 ゲートの後にこの案件で行う作業の範囲 | 解決済み | Q-004、Q-005 | [LADR-001](261211-remaining-backlog-plan-lightadr.md#ladr-001-この案件の範囲)、[LADR-002](261211-remaining-backlog-plan-lightadr.md#ladr-002-作業に使うエージェント) |
| [Q-015](261211-remaining-backlog-plan-discussion.md#q-015-past-の残課題一覧の状態の表記の揺れ) | past の残課題一覧の状態の表記の揺れ | 解決済み | Q-014 | [LADR-005](261211-remaining-backlog-plan-lightadr.md#ladr-005-実態と食い違う状態と表記の揺れの更新) |
| [Q-016](261211-remaining-backlog-plan-discussion.md#q-016-記載が食い違う対応策の直し方) | 記載が食い違う対応策の直し方 | 解決済み | Q-014 | [LADR-013](261211-remaining-backlog-plan-lightadr.md#ladr-013-f11-の恒久対応案の訂正) |
| [Q-017](261211-remaining-backlog-plan-discussion.md#q-017-hyper-v-の検証機を用意する時期) | Hyper-V の検証機を用意する時期 | 解決済み | Q-007 | [LADR-012](261211-remaining-backlog-plan-lightadr.md#ladr-012-まとまり-g-の確認に使う検証機) |
| [Q-018](261211-remaining-backlog-plan-discussion.md#q-018-hyper-v-の検証機の操作の方法) | Hyper-V の検証機の操作の方法 | 解決済み | Q-007、Q-017 | [LADR-012](261211-remaining-backlog-plan-lightadr.md#ladr-012-まとまり-g-の確認に使う検証機) |
| [Q-019](261211-remaining-backlog-plan-discussion.md#q-019-この案件で対策を完了させる範囲) | この案件で対策を完了させる範囲 | 解決済み | Q-014、Q-020 | [LADR-001](261211-remaining-backlog-plan-lightadr.md#ladr-001-この案件の範囲) |
| [Q-020](261211-remaining-backlog-plan-discussion.md#q-020-体制を決める時点) | 体制を決める時点 | 解決済み | Q-014、Q-019 | [LADR-002](261211-remaining-backlog-plan-lightadr.md#ladr-002-作業に使うエージェント) |
| [Q-021](261211-remaining-backlog-plan-discussion.md#q-021-f11-の-bl-001-の恒久対応案の置き換え) | F11 の BL-001 の恒久対応案の置き換え | 解決済み | Q-016 | [LADR-013](261211-remaining-backlog-plan-lightadr.md#ladr-013-f11-の恒久対応案の訂正) |
| [Q-022](261211-remaining-backlog-plan-discussion.md#q-022-f11-の-bl-004-の恒久対応案の訂正) | F11 の BL-004 の恒久対応案の訂正 | 解決済み | Q-016、Q-021 | [LADR-013](261211-remaining-backlog-plan-lightadr.md#ladr-013-f11-の恒久対応案の訂正) |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261211-remaining-backlog-plan-design.md` (推進計画)

検討用 Markdown の合意版 (第 1 ゲート): 版 3 (Q-001 から Q-022 がすべて解決済み)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-11 07:46:26 JST 版 (Tetsuo Honda が 2026-12-11 07:49 に承認)

更新予定の成果物: 推進計画 (`261211-remaining-backlog-plan-design.md`)、対策元の残課題一覧 (F01 から F17 と past の表記の揺れの 9 行)、推進計画の各案件の成果物 (各案件の最終仕様で確定)

受入条件:

- 未対策の 70 件のすべてが、推進計画のいずれかの案件、または保留・見送りの区分に、ファイルと課題 ID で割り当てられていること。
- 各案件に、順序、依存、担当 (WSL のセッションと Windows のセッション)、必要な環境が記載されていること。
- 推進計画の作成と対策元の更新の段階で、コード、正本文書、設定に変更がないこと。
- 推進計画のすべての案件 (保留、環境待ち、機材待ちを除く) が、それぞれの第 3 ゲートで承認されていること。
- 対策元の残課題一覧で、各項目の状態と経緯が推進計画の区分と対策の結果に一致していること。

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-11 01:23 | 案件の開始 | 親セッション (c-mod-main-wsl) の依頼を受け、サブエージェントが棚卸しを開始 |
| 2026-12-11 01:26 | 全体管理文書の作成 | 棚卸し (1.1) と事実確認 (1.2) の結果を記録。コーディネーターから、実施中の絵文字は 🔁️ を使い、記録を随時更新するよう注意を受領 (この文書は最初からその表記で作成) |
| 2026-12-11 01:31 | 確認項目の提示 | 検討用 Markdown (版 1、Q-001 から Q-016) と簡易 ADR (LADR-001、LADR-002) を作成。3 文書に `text_style_jp.py` の `--dry-run` と `--in-place` を実施。ユーザーの回答待ちで停止 |
| 2026-12-11 01:33 | 簡易 ADR の照合 | 親セッションが LADR-002 をユーザーの発言の原文と照合し、源泉と決定を原文に合わせて修正 ([LADR-002](261211-remaining-backlog-plan-lightadr.md#ladr-002-作業に使うエージェント)) |
| 2026-12-11 07:24 | ユーザーの回答 (版 1) | Tetsuo Honda が Q-001 から Q-016 に回答して保存 |
| 2026-12-11 07:25 | 回答の記録と追加 Q の提示 | 13 件を解決済みとし LADR-003 から LADR-011 に記録。Q-007、Q-014、Q-016 は未解決とし、Q-017 から Q-020 を追加。Q-016 の調査を Fable に依頼 |
| 2026-12-11 07:28 | 調査結果の反映 (版 2) | Fable の調査結果 (porter `87499af` での BL-001 への誤転記) を確認し、Q-021 と Q-022 を追加。ユーザーの回答待ちで停止 |
| 2026-12-11 07:40 | ユーザーの回答 (版 2) | Tetsuo Honda が Q-017 から Q-022 に回答して保存 |
| 2026-12-11 07:42 | 第 1 ゲートの通過 (版 3) | Q-001 から Q-022 をすべて解決済みとし、LADR-001 (範囲) と LADR-002 (体制) を書き換え、LADR-012 と LADR-013 を追加。作業 WBS の 4. を範囲の拡大に合わせて見直し。最終仕様の作成を Fable に依頼 |
| 2026-12-11 07:47 | 最終仕様の作成 | Fable が `261211-remaining-backlog-plan-design.md` を作成 (18 案件、70 件の割り当て)。親が F10 と F12 の取り違え (p7 の項目) を overview、lightadr、discussion で訂正。第 2 ゲートの承認を依頼 |
| 2026-12-11 07:49 | 第 2 ゲートの通過 | Tetsuo Honda が推進計画を承認 (「承認します。」)。作業 4 に着手 |
| 2026-12-11 07:51 | 作業 WBS の見直し | LADR-005 の past の表記の揺れの統一が作業 WBS に無かったため、4.5 として追加し、以降を繰り下げ |
| 2026-12-11 07:50 | 対策元の更新 | 4.1 から 4.4 を実施。F01 から F17 のメタ情報、F10 の BL-012 (対策済み)、F07 の BL-009 (移管済)、保留 8 件、機材待ち 3 件、F13 の BL-018 (対策不要)、再発待ち 2 件、案件に割り当てた 54 件の経緯、F11 の BL-001 と BL-004 の恒久対応案の訂正 |
| 2026-12-11 07:53 | past の表記の統一と P01 の着手 | 4.5 で past の 7 ファイル 9 行の状態の語をそろえ、2 ファイルを整理済みに更新。4.6 で P01 の着手前の調査を kiro-cli に依頼 |
| 2026-12-11 07:58 | P01 の開始 | P01 の全体管理文書、検討用 Markdown (Q-001 から Q-007)、簡易 ADR を作成。対策元の F12 の BL-001 と F07 の BL-026 を「検討中」へ更新 |
| 2026-12-11 07:59 | P02 の着手 | 推進計画の並行の想定 (P01 と P02) に従い、P02 の着手前の調査を kiro-cli (auto) に依頼 |
| 2026-12-11 08:02 | P02 の開始 | P02 の全体管理文書、検討用 Markdown (Q-001 から Q-005)、簡易 ADR を作成。対策元の F08 の BL-001 と F07 の BL-008、BL-016 を「検討中」へ更新 |
| 2026-12-11 08:45 | P01 と P02 の最終仕様 | 両案件の Q がすべて解決し、最終仕様を作成。第 2 ゲートの承認待ち |
| 2026-12-11 08:47 | P01 と P02 の第 2 ゲート | 両案件の最終仕様の承認 (「承認」) を受け、作業 4 に着手 |
| 2026-12-11 08:58 | P01 の作業の停止 | BL-001 (署名のメモリ) は完了。BL-026 の Windows の方式が Windows の確認で失敗し、方式を再検討。Doxygen 総棚卸しの案件 (261211-public-header-doxygen-inventory) をユーザーの依頼で並行して起案 |
| 2026-12-11 11:45 | P01 の再開 | Windows の方式を一覧の照合に改めた最終仕様が承認され、作業を再開。P02 は割り振りの改善の調査中 |
| 2026-12-13 08:26 | P04 の範囲の変更 | P04 の Q-017 の回答 (testfw の mock の追加を含める) により、P04 の変更するリポジトリに `framework/testfw` が加わります。最終仕様の規則により、testfw を変更している間は、テストを実行するほかの案件 (P05 を含む) と並行させません |
| 2026-12-13 08:38 | P05 の作業の完了 | Linux と Windows で、空白を含む配置先での OpenSSL のビルドとテストが成功しました。第 3 ゲートは全案件の完了時にまとめて提示します |
| 2026-12-13 08:38 | P04 の範囲と後続の案件の扱い | P04 の Q-023 の回答で、変更するリポジトリに `app/override-sample`、`app/process-orchestration-sample`、`app/string-catalog-sample` が加わります。Q-033 の回答で、P04 の一般ユーザーの環境での確認と CI が済んだ時点で P06 を始めてよく、P04 は検証機 (Hyper-V の VM) での確認が済むまで完了にしません |
| 2026-12-13 23:26 | P01、P03、P05 と Doxygen の棚卸しの承認 | ユーザーの指示 (「P01,03,05,公開ヘッダーの Doxygen の棚卸し は承認。past に移せる案件は past に移動して。」) で、4 案件の成果物が承認されました |
| 2026-12-13 23:27 | 完了した案件の past への移動 | 残課題がすべて対策済みか移管済みの案件 (P05、F04、F05、F12、F17) を past へ移し、参照のパスを改めました。P01、P03、Doxygen の棚卸しは未着手の残課題 (12 件) が残るため current に置いたままです |
| 2026-12-13 23:35 | 承認済みの 3 案件の残課題の扱い | ユーザーの指示 (「推進計画の見直しで案件に割り当てるまで、3 案件を current に残す」) で、P01、P03、Doxygen の棚卸しの未着手の残課題 (12 件) は、推進計画の見直しで案件に割り当てるまで、各案件の残課題一覧に置き、3 案件は current に残します |
| 2026-12-14 17:10 | P02 の作業 4 の完了と P04 の段階 10 | P02 は作業 4 まで完了し、第 3 ゲート待ちです。P04 は長い TMP の対策が Windows と CI で確認でき、段階 10 は porter の行だけが残ります |
| 2026-12-26 15:34 | 完了した案件の成果物の承認 | 推進計画の案件と、その継続案件など 24 件の成果物を、ユーザーがまとめて承認した。P02 と P04 を完了とした。P06 以降の残りの進め方は、ユーザーに相談する |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。

- 2026-12-11 17:39: P01 の作業 4 を完了し、ユーザーの許可を受けて framework/testfw に 2fd46ab としてコミットしました (11 ファイル)。親リポジトリのサブモジュールの参照と、対策元の残課題一覧の状態の更新は未コミットです。
- 2026-12-12 07:32: ユーザーから「ここからの作業には codex を優先使用すること」との指示を受けました。以降の委譲は codex を優先します (2026-12-11 の kiro-cli の重点利用の指示を置き換え)。
- 2026-12-12 07:43: codex の利用基準とモデル (`gpt-6.3-astra`、推論の強さは作業に応じて low、medium、high) を、インターネットの評価から決めました。ユーザーから、codex の依頼で安全制限の解除が必要な場合の事前承認を受けました。
- 2026-12-12 08:40: P03 を開始しました (`app/cplat/docs/prompts/current/261212-cplat-defect-suspects-overview.md`)。対策元の 6 件を「検討中」にしました。P02 の最終仕様の改版を終え、承認待ちです。
- 2026-12-12 08:42: codex が 5 時間の利用上限に達しました (12:16 まで)。ユーザーの指示で、codex の代わりに、修正量が少ない作業は agy の Claude Sonnet、多い作業は Claude Code の CLI を使います。
- 2026-12-12 09:53: Doxygen の棚卸しの Q-043 の回答で、IPC クライアントのペイロードの上限を変えられるようにする拡張を、新しい案件として推進計画に加えることになりました (案件の番号と順序は、推進計画の改版の際に決めます)。ユーザーの指示で、通常の確認と調査は kiro-cli、深掘りは Fable を使い、モデルの選定の基準を c-mod-sub-win と同期しました。
- 2026-12-12 10:09: Doxygen の棚卸しの Q-045 の回答で、結果コードの判定の統一 (規範の改定と全 app の書き換え) を、新しい案件として推進計画に加えることになりました (案件の番号と順序は、推進計画の改版の際に決めます)。
- 2026-12-12 10:12: P03 の Q-014 の回答で、第一者管理のヘッダーの `extern "C"` の統一 (規範の追加と 87 本の整理、36 本へのガードの追加) を、新しい案件として推進計画に加えることになりました (案件の番号と順序は、推進計画の改版の際に決めます)。
- 2026-12-12 16:08: CI (実行 48910997108) の ol9 で、cplat_ipc の ipcClientTest が `cplat_local_lock_dispose` の異常終了 (ロックの破棄の失敗) で落ちました。ユーザーの指示で先送りとし、Fable に深掘りを依頼しました。結果: 根因は mock_cplat のコンストラクターが `TESTFW_REGISTER_MOCK_INSTANCE` を待機系 API (`cplat_local_lock_lock` など) の ON_CALL より前に実行していることです (`app/cplat/test/libsrc/mock_cplat/mock_cplat.cc` 1032 行、まとめ役が確認)。この間にサーバーのスレッドが lock を呼ぶと、gmock の既定値 0 が返ってロックを取らずに進み、続く実体の unlock で mutex の利用数がずれ、破棄が EBUSY になります。gdb で決定的に再現し、製品コードの不具合ではないと判断されました。対策の候補は、(1) 登録をコンストラクターの末尾へ移す (testfw の `mock_factory_head.h` はすでにこの順)、(2) バックグラウンドのスレッドが動いている間は mock を生成も破棄もしないテストの規則 (ipcClientTest 7 か所、ipcServerTest 17 か所ほか)、(3) 他 app の mock (calc、cjson、openssl、lua、porter、zlib、sqlite、mock_cplat_ipc) の同じ並びの確認、です。新しい案件として推進計画に加えます (案件の番号と順序は、推進計画の改版の際に決めます)。
- 2026-12-12 16:31: ユーザーの指示で、ipcClientTest の異常終了の修正 (mock_cplat の登録の順序) は P03 (261212-cplat-defect-suspects) の中で行うことになりました。推進計画の新しい案件には加えません。破棄側の競合は P03 の残課題一覧の BL-004 に記録しました。
- 2026-12-12 19:55: P03 が作業 4 まで完了しました。ipcClientTest の異常終了の原因 (mock_cplat の登録の順序) の修正も P03 に含めて完了しています。親項目 4 と 4.7 の状態を、子項目から導き直して実施中にしました (ブロック中の子項目がないため)。
- 2026-12-12 23:54: ユーザーの指示 (「すでに手元は clean なので修正を進めても良さそうです。」) を受け、CI 48973838464 (P03 の修正の確認) を待つ間に、段階 3 の P04 と P05 に並行して着手しました。両案件の着手前の調査を kiro-cli に依頼しました (読み取りだけ)。P03 は作業 4.8 (CI の失敗の修正) を加えて完了しています。
- 2026-12-13 00:17: P04 の全体管理文書と検討用 Markdown (版 1、Q-001 から Q-019) を作成し、対策元の F07 の 7 件と F16 の BL-001 を「検討中」にしました。P05 は、Linux で空白を含む場所への複製のビルドが成功し、Windows での同じ事前検証を c-mod-sub-win に依頼しました。
- 2026-12-13 00:33: P05 の Windows での事前検証が成功しました (c-mod-sub-win、空白を含む場所への複製で make 約 13 分、make test 3 件が成功)。P05 の全体管理文書と検討用 Markdown (版 1) を作成し、対策元の F17 の BL-001 を「検討中」にしました。
