<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-13 23:26:26 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: なし (ユーザーの依頼から開始)
下流文書: `261211-public-header-doxygen-inventory-discussion.md` (検討用 Markdown)、`261211-public-header-doxygen-inventory-lightadr.md` (簡易 ADR)、`261211-public-header-doxygen-inventory-design.md` (最終仕様)、`261211-public-header-doxygen-inventory-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。同一セッション内で会話の文脈が要約 (コンパクション) された後や、長い中断の後に作業を続ける場合も再開として扱います。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS と実態 (対象成果物の内容や差分、生成物、検証結果など) を照合したうえで、`← **CURRENT**` の項目 (並行作業中の待ち状態で `← **CURRENT**` がない場合は実施中 (🔁️) の項目) から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261211 公開ヘッダーの Doxygen 総棚卸し 全体管理

ファイル名: `261211-public-header-doxygen-inventory-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261211-public-header-doxygen-inventory-discussion.md`) に、決定事項は簡易 ADR (`261211-public-header-doxygen-inventory-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261211-public-header-doxygen-inventory

検討用 Markdown の版: 17

状態: 完了 (2026-12-13 23:26 に成果物の承認を受領)

## 作業 WBS と進捗管理

小項目 (末端項目) 1 件ごとに、着手直前 (🔁️ への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態の再判定) に、この文書を更新します。Doxygen コメントの点検と作成・修正の実施主体は agy とし ([LADR-001](261211-public-header-doxygen-inventory-lightadr.md#ladr-001-コメントの作業の実施主体))、記録の文書はまとめ役 (WSL の Claude Code) だけが更新します。着手前の調査は kiro-cli に依頼済みです。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (第一者管理の app の特定、公開ヘッダーの規模、Doxygen の規範の所在、既存の検査の手段、過去の関連案件)
    - ✅ 1.2. 課題・論点の抽出と確認項目の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、作業 WBS の見直し
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定
- ✅ 3. 最終仕様の作成と承認の受付
    - ✅ 3.1. `261211-public-header-doxygen-inventory-design.md` の作成
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. 段階 1: 検出の仕組みの作成 (doxyfw と各 app の `Doxyfile.part*`、kiro-cli)。doxyfw 3bc2294、cjson 4fd7c34、ルート 51817e37 でコミット。12 app の `make doxy` の警告は 0 件 (doxygen-sample の意図した省略のサンプルは Q-064 で削除)
    - ✅ 4.2. 段階 1 の Windows での `make doxy` の確認 (c-mod-sub-win。doxygen-sample で `SAMPLE_STRUCT_NO_BRIEF` の 2 行を検出、自己テスト 3 件成功)
    - ✅ 4.3. ファイルごとの進捗の表の作成 (この文書の「反映と検証の記録」)
    - ✅ 4.4. 段階 2 と 3: 小さい app (subfolder-sample、process-orchestration-sample、string-catalog-sample と生成元、cjson、calc、porter、override-sample、struct-meta、doxygen-sample) の突き合わせと書き込み。段階 2 を kiro-cli (`claude-sonnet-5.5`) に依頼中。段階 2 (突き合わせ) は完了 (不備の一覧 9 件)。段階 3 の 1 回目 (スレッド セーフと、実装の直し方が未決の calc と struct-meta の戻り値を除く書き込み、cjson の `PREDEFINED`) は agy (`gemini-4-neon-medium`) が完了。実装の修正は完了 (0f449b36、app/porter 573b455)。スレッド セーフの 2 回目は 7 app (subfolder-sample、cjson、calc、porter、override-sample、struct-meta、doxygen-sample) を完了 (agy。書き足し 23、直し 14。ルート d3faf997、app/cjson 129ee7a)。process-orchestration-sample はスレッド セーフの不備なし。string-catalog-sample は生成物のため、生成器 (`app/cplat/bin_internal/string_catalog_gen.py`) の修正は cplat の生成器の変更として完了 (生成器のテスト 174 件、string-catalog-sample の make、make test、make doxy は成功)
    - ✅ 4.5. 段階 2 と 3: cplat のサブディレクトリごとの突き合わせと書き込み
        - ✅ 4.5.1. 段階 2 の突き合わせ (4 群、agy。`261211-public-header-doxygen-inventory-findings-cplat-1.md` から `-4.md`)
        - ✅ 4.5.2. 実装の側の誤りの可能性がある項目の Q の作成 (20 項目を Q-025 から Q-042 の 18 問に。agy が下書き、まとめ役が確認して追記)
        - ✅ 4.5.3. Q の回答の受付と、実装の修正の要否の確定。Q-025 から Q-059 は解決済み (結果コードの判定の統一は新しい案件へ、LADR-012)
        - ✅ 4.5.3.1. 最終仕様の改版 (cplat の実装の修正 16 項目、IPC クライアントの上限と `CPLAT_SKIPPED` を返す関数の宣言の記述) と第 2 ゲートの再承認 (2026-12-12 にユーザーが承認)
        - ✅ 4.5.3.2. cplat の実装の修正とテストの追加 (kiro-cli の `claude-opus-5.5`)。18 項目を実装し、Linux の make と make test はすべて成功。Windows での確認は成功 (MSVC で cplat、cplat_ipc、mock_cplat の make、accountTokenWindowsTest 27 件、socketTest 69 件、fileApiTest 18 件、stdioTempTest 10 件、tempFileTest 15 件、pathTest 33 件、mmapTest 20 件、localTimeTest 6 件、errorTest 18 件、errorMessageTest 9 件、hashtableTest 179 件、stringCatalogFilterSlotTest 121 件、exportTest 2 件)。Q-061 と Q-062 の A の修正 (`crt/utf8.h` の `cplat_internal_utf8_is_valid` の追加、Linux の prefix の検査) も完了 (Linux の utf8Test、stdioTempTest、tempFileTest が成功、utf8.c の行と分岐のカバレッジ 100%)。この分の Windows での確認も成功 (utf8Test 3 件、stdioTempTest 10 件、tempFileTest 15 件、fileApiTest 18 件、argparserTest 102 件)。cplat b51dbc46 として push 済み
        - ✅ 4.5.4. 段階 3 の書き込み (agy。スレッド セーフの追記を含む。Q-060 の A で担当を確定。cplat の実装の修正の後に行う)。第 1 群 (findings-cplat-1、スレッド セーフ以外) は cplat 5a019594 で完了。第 2 群は 8712be3a で完了 (`cplat_path_join_n` の境界の判定は Q-063 の回答待ち)。第 3 群は 62d9153d で完了。第 4 群は 69c7a24c で完了。スレッド セーフの記述 (4 群の 15 行、70 関数) は 53af4819 で完了。cplat の `make doxy` の公開ヘッダーの警告は 0 件。`cplat_path_join_n` (Q-063 の A) は 8bed1d35 で完了 (Windows の確認は取り込み時に依頼)。スレッド セーフは別のコミットのため、4 群の後に別の回で行う。Windows でも取り込み後に cplat の make、pathNameTest 59 件、cplat と doxygen-sample の `make doxy` (警告 0 件) が成功
    - ✅ 4.6. 段階 4: `app/general/docs/doxygen-comment-guideline.md` と doxyfw の文書への反映。`doxygen-comment-guideline.md` に「公開ヘッダーの必須記述」と検出の節、doxyfw の `makefile-usage.md` に検出の実行の仕組みを追加 (agy)
    - ✅ 4.7. 機械的検証と受入条件への適合確認 (警告 0 件、`make doxy`、`make`、clang-format、text_style、欠落を 1 件作った検出の確認)。12 app の `make doxy` の警告 0 件 (Linux、Windows は cplat と doxygen-sample)。subfolder-sample の `func` の `@return` を一時的に消すと `return type of member func is not documented` が `doxy_public.warn` に出て、戻すと警告ファイルがなくなることを確認
    - ✅ 4.8. 簡易 ADR の最終確認と、残課題一覧の再構築と整理。簡易 ADR は LADR-001 から LADR-012 が案件終了時点の決定を示すことを確認。残課題一覧に BL-005 を加えて整理済みにした (BL-001 から BL-005)
    - ✅ 4.9. 最終仕様の改版 (実装の修正の節の追加、段階 3 の記述、作業の分担を agy に統一)
    - ✅ 4.10. 改版した最終仕様の承認の受付 (第 2 ゲートの再承認)。2026-12-12 にユーザーが承認
    - ✅ 4.11. 実装の修正とテストの追加 (calc、struct-meta、porter。agy)。ルート 0f449b36、app/porter 573b455 でコミット
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示。ほかの案件と合わせて最後にまとめて提示する
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付

## 対象と参照資料

対象成果物: 第一者管理の app の公開ヘッダー (`app/<name>/prod/include/`) の全メンバーの Doxygen コメント。対象の app と、棚卸しだけか修正まで含めるかは Q で確定します。

今回の対象範囲: 第一者管理の app の `prod/include/` 配下で Git が管理するヘッダー (calc、cplat、cjson、doxygen-sample、override-sample、porter、process-orchestration-sample、string-catalog-sample、struct-meta、subfolder-sample の 128 件)。ご依頼の「第 1 者管理の app」に従い、外部由来の openssl、zlib、lua、sqlite と、framework の公開ヘッダー (`framework/testfw/include`) は対象外です。cjson と生成されるヘッダーの扱いは Q で確定します。

書き込み可能な検討文書: この文書、検討用 Markdown (`261211-public-header-doxygen-inventory-discussion.md`)、簡易 ADR (`261211-public-header-doxygen-inventory-lightadr.md`)

参照資料と版: `app/general/docs/doxygen-comment-guideline.md`、`app/general/docs/coding-guideline.md`、`framework/doxyfw/docs/cheatsheet.md`、`framework/doxyfw/Doxyfile` (いずれも作業ツリーの現状)。初期の確認で、`framework/doxyfw/Doxyfile` は `EXTRACT_ALL = YES` (540 行) と `WARN_IF_UNDOCUMENTED = YES` (898 行) で、`EXTRACT_ALL` が有効なため、未記載のメンバーは `make doxy` の警告に現れないことが分かっています (同ファイルの 893 から 896 行のコメント)。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | Q-001、Q-005 (棚卸しと修正、全公開関数の突き合わせ) |
| 範囲・境界 | 確認済み | Q-001、Q-002、Q-004、Q-008 |
| 入力・根拠 | 確認済み | Q-003、Q-007 |
| 整合性・依存関係 | 確認済み | Q-004、Q-007、Q-011 |
| 実現性・例外 | 確認済み | Q-006、Q-009、Q-010、Q-012、Q-013 |
| 受入条件・検証 | 確認済み | Q-003、Q-005、Q-006 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261211-public-header-doxygen-inventory-discussion.md#q-001-修正まで含めるか) | 修正まで含めるか | 解決済み | - | LADR-002 |
| [Q-002](261211-public-header-doxygen-inventory-discussion.md#q-002-cjson-の対象のヘッダー) | cjson の対象のヘッダー | 解決済み | - | LADR-003 |
| [Q-003](261211-public-header-doxygen-inventory-discussion.md#q-003-必須とする記述の範囲) | 必須とする記述の範囲 | 解決済み | - | LADR-004 |
| [Q-004](261211-public-header-doxygen-inventory-discussion.md#q-004-スレッド-セーフの記述の扱い) | スレッド セーフの記述の扱い | 解決済み | Q-011 | LADR-001、LADR-005 |
| [Q-005](261211-public-header-doxygen-inventory-discussion.md#q-005-内容の正しさの確かめ方) | 内容の正しさの確かめ方 | 解決済み | Q-011 | LADR-001、LADR-005 |
| [Q-006](261211-public-header-doxygen-inventory-discussion.md#q-006-機械的な検出の恒久化) | 機械的な検出の恒久化 | 解決済み | - | LADR-006 |
| [Q-007](261211-public-header-doxygen-inventory-discussion.md#q-007-必須の記述の規範への明文化) | 必須の記述の規範への明文化 | 解決済み | - | LADR-007 |
| [Q-008](261211-public-header-doxygen-inventory-discussion.md#q-008-生成されるヘッダーの扱い) | 生成されるヘッダーの扱い | 解決済み | - | LADR-008 |
| [Q-009](261211-public-header-doxygen-inventory-discussion.md#q-009-agy-の権限の指定) | agy の権限の指定 | 解決済み | - | LADR-001 |
| [Q-010](261211-public-header-doxygen-inventory-discussion.md#q-010-agy-のモデル) | agy のモデル | 解決済み | Q-012、Q-013 | LADR-001 |
| [Q-011](261211-public-header-doxygen-inventory-discussion.md#q-011-実装の読み込みとコメントの書き込みの分担) | 実装の読み込みとコメントの書き込みの分担 | 解決済み | Q-004、Q-005 | LADR-001 |
| [Q-012](261211-public-header-doxygen-inventory-discussion.md#q-012-軽微な作業の範囲) | 軽微な作業の範囲 | 解決済み | Q-010、Q-011 | LADR-001 |
| [Q-013](261211-public-header-doxygen-inventory-discussion.md#q-013-gemini-の枠が尽きた場合の扱い) | Gemini の枠が尽きた場合の扱い | 解決済み | Q-010 | LADR-009 |
| [Q-014](261211-public-header-doxygen-inventory-discussion.md#q-014-doxygen-の設定がない-app-の検出の扱い) | Doxygen の設定がない app の検出の扱い | 解決済み | Q-002、Q-006 | LADR-010 |
| [Q-015](261211-public-header-doxygen-inventory-discussion.md#q-015-前置コメントの-brief-の要否) | 前置コメントの @brief の要否 | 解決済み | - | LADR-011 |
| [Q-016](261211-public-header-doxygen-inventory-discussion.md#q-016-process-orchestration-sample-の公開マクロの説明) | process-orchestration-sample の公開マクロの説明 | 解決済み | - | LADR-011 |
| [Q-017](261211-public-header-doxygen-inventory-discussion.md#q-017-実装側の誤りの可能性の扱い) | 実装側の誤りの可能性の扱い | 解決済み | Q-021、Q-022、Q-023 | LADR-011 |
| [Q-018](261211-public-header-doxygen-inventory-discussion.md#q-018-アドレスを返すだけの引数の方向) | アドレスを返すだけの引数の方向 | 解決済み | - | LADR-011 |
| [Q-019](261211-public-header-doxygen-inventory-discussion.md#q-019-doxygen-sample-の意図の不明な省略) | doxygen-sample の意図の不明な省略 | 解決済み | - | LADR-011 |
| [Q-020](261211-public-header-doxygen-inventory-discussion.md#q-020-doxygen-sample-のスレッド-セーフの記述) | doxygen-sample のスレッド セーフの記述 | 解決済み | - | LADR-011 |
| [Q-021](261211-public-header-doxygen-inventory-discussion.md#q-021-calc-の加算と乗算の範囲外の扱い) | calc の加算と乗算の範囲外の扱い | 解決済み | Q-017 | LADR-011 |
| [Q-022](261211-public-header-doxygen-inventory-discussion.md#q-022-calc-の除算の範囲外の扱い) | calc の除算の範囲外の扱い | 解決済み | Q-017 | LADR-011 |
| [Q-023](261211-public-header-doxygen-inventory-discussion.md#q-023-struct-meta-のファイルを開けない場合の結果コード) | struct-meta のファイルを開けない場合の結果コード | 解決済み | Q-017 | LADR-011 |
| [Q-024](261211-public-header-doxygen-inventory-discussion.md#q-024-コメントの書き込みの担当) | コメントの書き込みの担当 | 解決済み | LADR-001 | LADR-001 |
| [Q-025](261211-public-header-doxygen-inventory-discussion.md#q-025-account_token-の-token_out-の-null-初期化の時期) | account_token の token_out の NULL 初期化の時期 | 解決済み | 段階 2 の突き合わせ (account/account_token.h) | LADR-011 |
| [Q-026](261211-public-header-doxygen-inventory-discussion.md#q-026-cplat_result_to_string-の未登録の結果コード) | cplat_result_to_string の未登録の結果コード | 解決済み | 段階 2 の突き合わせ (base/error_message.h) | LADR-011 |
| [Q-027](261211-public-header-doxygen-inventory-discussion.md#q-027-cplat_error_message-の-linux-gai-ドメインの切り詰め) | cplat_error_message の Linux GAI ドメインの切り詰め | 解決済み | 段階 2 の突き合わせ (base/error_message.h) | LADR-011 |
| [Q-028](261211-public-header-doxygen-inventory-discussion.md#q-028-汎用-errno-報告の-eagain-の変換先) | 汎用 errno 報告の EAGAIN の変換先 | 解決済み | 段階 2 の突き合わせ (base/result.h) | LADR-011 |
| [Q-029](261211-public-header-doxygen-inventory-discussion.md#q-029-cplat_local_time_get_nanosecond-の引数の-const-修飾) | cplat_local_time_get_nanosecond の引数の const 修飾 | 解決済み | 段階 2 の突き合わせ (clock/local_time.h) | LADR-011 |
| [Q-030](261211-public-header-doxygen-inventory-discussion.md#q-030-cplat_local_time_add_days-の乗算オーバーフロー検査) | cplat_local_time_add_days の乗算オーバーフロー検査 | 解決済み | 段階 2 の突き合わせ (clock/local_time.h) | LADR-011 |
| [Q-031](261211-public-header-doxygen-inventory-discussion.md#q-031-cplat_local_time_add_years-の引数検証の順序) | cplat_local_time_add_years の引数検証の順序 | 解決済み | 段階 2 の突き合わせ (clock/local_time.h) | LADR-011 |
| [Q-032](261211-public-header-doxygen-inventory-discussion.md#q-032-cplat_path_get_full-の-linux-におけるバックスラッシュの扱い) | cplat_path_get_full の Linux におけるバックスラッシュの扱い | 解決済み | 段階 2 の突き合わせ (crt/path.h) | LADR-011 |
| [Q-033](261211-public-header-doxygen-inventory-discussion.md#q-033-cplat_fopen_temp-の-prefix-の文字コードと切り詰め) | cplat_fopen_temp の prefix の文字コードと切り詰め | 解決済み | 段階 2 の突き合わせ (crt/stdio.h) | LADR-011 |
| [Q-034](261211-public-header-doxygen-inventory-discussion.md#q-034-cplat_fopen_temp-の-prefix-が空文字列のときの扱い) | cplat_fopen_temp の prefix が空文字列のときの扱い | 解決済み | 段階 2 の突き合わせ (crt/stdio.h) | LADR-011 |
| [Q-035](261211-public-header-doxygen-inventory-discussion.md#q-035-自動拡張ハッシュ-テーブルの現在容量を超える可変長キーの扱い) | 自動拡張ハッシュ テーブルの現在容量を超える可変長キーの扱い | 解決済み | 段階 2 の突き合わせ (hashtable/hashtable.h) | LADR-011 |
| [Q-036](261211-public-header-doxygen-inventory-discussion.md#q-036-ipc-クライアントのペイロード上限の扱い) | IPC クライアントのペイロード上限の扱い | 解決済み | 段階 2 の突き合わせ (ipc/ipc.h) | LADR-011 |
| [Q-037](261211-public-header-doxygen-inventory-discussion.md#q-037-読み取り専用マップに対する-cplat_mmap_flush-の扱い) | 読み取り専用マップに対する cplat_mmap_flush の扱い | 解決済み | 段階 2 の突き合わせ (mmap/mmap.h) | LADR-011 |
| [Q-038](261211-public-header-doxygen-inventory-discussion.md#q-038-ソケット引数不正時の出力ポインターの初期化) | ソケット引数不正時の出力ポインターの初期化 | 解決済み | 段階 2 の突き合わせ (net/socket.h) | LADR-011 |
| [Q-039](261211-public-header-doxygen-inventory-discussion.md#q-039-windows-の-winsock-初期化失敗時の戻り値の扱い) | Windows の Winsock 初期化失敗時の戻り値の扱い | 解決済み | 段階 2 の突き合わせ (net/socket.h) | LADR-011 |
| [Q-040](261211-public-header-doxygen-inventory-discussion.md#q-040-cplat_session_token_from_id-の-linux-での-id-種別検査) | cplat_session_token_from_id の Linux での id 種別検査 | 解決済み | 段階 2 の突き合わせ (session/session.h) | LADR-011 |
| [Q-041](261211-public-header-doxygen-inventory-discussion.md#q-041-cplat_string_catalog_filter_slot_vformat-の引数不正時の-dest-初期化) | cplat_string_catalog_filter_slot_vformat の引数不正時の dest 初期化 | 解決済み | 段階 2 の突き合わせ (string_catalog/filter.h) | LADR-011 |
| [Q-042](261211-public-header-doxygen-inventory-discussion.md#q-042-getvolumepathnameu-の出力バッファー-null-またはサイズ-0-の扱い) | GetVolumePathNameU の出力バッファー NULL またはサイズ 0 の扱い | 解決済み | 段階 2 の突き合わせ (win32/win32.h) | LADR-011 |
| [Q-043](261211-public-header-doxygen-inventory-discussion.md#q-043-ipc-クライアントのペイロードの上限の拡張を行う場所) | IPC クライアントのペイロードの上限の拡張を行う場所 | 解決済み | Q-036 | LADR-011 |
| [Q-044](261211-public-header-doxygen-inventory-discussion.md#q-044-読み取り専用のマップのフラッシュの戻り値) | 読み取り専用のマップのフラッシュの戻り値 | 解決済み | Q-037 | LADR-011 |
| [Q-045](261211-public-header-doxygen-inventory-discussion.md#q-045-結果コードの判定の統一を行う場所) | 結果コードの判定の統一を行う場所 | 解決済み | Q-043、Q-044 | LADR-012 |
| [Q-046](261211-public-header-doxygen-inventory-discussion.md#q-046-規範の成功の定義の書き方) | 規範の成功の定義の書き方 | 解決済み | Q-044、Q-045 | LADR-012 |
| [Q-047](261211-public-header-doxygen-inventory-discussion.md#q-047-失敗の判定の書き方) | 失敗の判定の書き方 | 解決済み | Q-046 | LADR-012 |
| [Q-048](261211-public-header-doxygen-inventory-discussion.md#q-048-完遂の確認--cplat_ok-の扱い) | 完遂の確認 (`== CPLAT_OK`) の扱い | 解決済み | Q-046、Q-049 | LADR-012 |
| [Q-049](261211-public-header-doxygen-inventory-discussion.md#q-049-ret--cplat_ok-の禁止) | `ret != CPLAT_OK` の禁止 | 解決済み | Q-047、Q-048、Q-055 | LADR-012 |
| [Q-050](261211-public-header-doxygen-inventory-discussion.md#q-050-判定の規範を置く場所) | 判定の規範を置く場所 | 解決済み | Q-046、Q-051 | LADR-012 |
| [Q-051](261211-public-header-doxygen-inventory-discussion.md#q-051-独自の結果コードを持つ-app-の判定) | 独自の結果コードを持つ app の判定 | 解決済み | Q-050 | LADR-012 |
| [Q-052](261211-public-header-doxygen-inventory-discussion.md#q-052-判定を書き換える製品コードの範囲) | 判定を書き換える製品コードの範囲 | 解決済み | Q-048、Q-049、Q-051 | LADR-012 |
| [Q-053](261211-public-header-doxygen-inventory-discussion.md#q-053-テストのアサーションの扱い) | テストのアサーションの扱い | 解決済み | Q-054 | LADR-012 |
| [Q-054](261211-public-header-doxygen-inventory-discussion.md#q-054-テストの補助コードの判定) | テストの補助コードの判定 | 解決済み | Q-053 | LADR-012 |
| [Q-055](261211-public-header-doxygen-inventory-discussion.md#q-055-シンボルの再読み込みで設定ファイルがない場合の扱い) | シンボルの再読み込みで設定ファイルがない場合の扱い | 解決済み | Q-049 | LADR-012 |
| [Q-056](261211-public-header-doxygen-inventory-discussion.md#q-056-数値リテラルの-0-との比較の修正) | 数値リテラルの 0 との比較の修正 | 解決済み | Q-055 | LADR-012 |
| [Q-057](261211-public-header-doxygen-inventory-discussion.md#q-057-判定の書き方の機械的な検査) | 判定の書き方の機械的な検査 | 解決済み | Q-049 | LADR-012 |
| [Q-058](261211-public-header-doxygen-inventory-discussion.md#q-058-判定の統一の作業の分け方) | 判定の統一の作業の分け方 | 解決済み | Q-045、Q-052、Q-059 | LADR-012 |
| [Q-059](261211-public-header-doxygen-inventory-discussion.md#q-059-判定の統一の検証の範囲) | 判定の統一の検証の範囲 | 解決済み | Q-058 | LADR-012 |
| [Q-060](261211-public-header-doxygen-inventory-discussion.md#q-060-段階-3-の書き込みの担当) | 段階 3 の書き込みの担当 | 解決済み | Q-013、Q-024 | LADR-001 |
| [Q-061](261211-public-header-doxygen-inventory-discussion.md#q-061-linux-で不正な-utf-8-の-prefix-を渡したときの扱い) | Linux で不正な UTF-8 の prefix の扱い | 解決済み | Q-033、Q-034 | LADR-011 |
| [Q-062](261211-public-header-doxygen-inventory-discussion.md#q-062-linux-の-utf-8-の検査の置き場所) | Linux の UTF-8 の検査の置き場所 | 解決済み | Q-061 | LADR-011 |
| [Q-063](261211-public-header-doxygen-inventory-discussion.md#q-063-cplat_path_join_n-が断片の境界で区切りとみなす文字) | cplat_path_join_n が断片の境界で区切りとみなす文字 | 解決済み | なし | LADR-011 |
| [Q-064](261211-public-header-doxygen-inventory-discussion.md#q-064-doxygen-sample-の意図した説明の省略に出る警告の扱い) | doxygen-sample の意図した説明の省略に出る警告の扱い | 解決済み | Q-019 | LADR-011 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261211-public-header-doxygen-inventory-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 4 (2026-12-11 10:47 に残懸念なしを確認)

最終仕様 (design.md) の合意版 (第 2 ゲート): 実装の修正を加えた改版を Tetsuo Honda が 2026-12-12 07:50 に承認。2026-12-11 の版 (Tetsuo Honda が 2026-12-11 11:17 に承認)

更新予定の成果物: 対象の app の `prod/include/` のヘッダー、string-catalog の生成元、doxyfw の検出の仕組み、`app/general/docs/doxygen-comment-guideline.md`、doxyfw の文書 (詳細は最終仕様)

受入条件: 最終仕様の「受入条件」の節のとおり

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-11 08:50 | 案件の開始 | ユーザーの依頼「第 1 者管理の app の公開 include の全メンバーに正しく doxygen コメントが付与されているかどうかを総棚卸する案件を起案したい」を受け、kiro-cli に着手前の調査を依頼 |
| 2026-12-11 08:51 | 文書の作成 | 全体管理文書と検討用 Markdown (版 1、質問は調査後に追加) を作成 |
| 2026-12-11 08:51 | 体制の指示 | ユーザーの指示により、コメントの作業の実施主体を agy とする (LADR-001)。簡易 ADR を作成 |
| 2026-12-11 08:58 | 調査の完了と Q の提示 | kiro-cli の調査と、一時ディレクトリでの `EXTRACT_ALL = NO` の試行 (警告 117 件) を踏まえ、Q-001 から Q-010 を作成 (版 2) |
| 2026-12-11 10:25 | 回答の検証 | Q-001 から Q-010 の回答 (10:23 保存) を検証。7 件を解決済み、Q-004、Q-005、Q-010 を未解決とし、Q-011 から Q-013 を追加 (版 3)。簡易 ADR に LADR-002 から LADR-008 を追加し、LADR-001 を更新 |
| 2026-12-11 10:47 | 第 1 ゲートの通過 | Q-011 から Q-013 の回答 (2026-12-11 10:46 保存) を検証し、全 Q が解決済み (版 4)。LADR-001 を更新し、LADR-009 を追加。最終仕様の作成に着手 |
| 2026-12-11 10:48 | 最終仕様の作成 | 最終仕様を作成し、第 2 ゲートの承認を依頼 |
| 2026-12-11 11:17 | 第 2 ゲートの通過 | Tetsuo Honda が最終仕様を承認 (「承認します。」)。作業 WBS の 4 を詳細化し、段階 1 を kiro-cli に依頼 |
| 2026-12-11 11:30 | 段階 1 の結果 | kiro-cli が `run_doxyfw_make.sh` に検出の実行を追加し、bin_test を追加。8 app で `make doxy` を実行し、警告は計 107 件 (cplat 95、struct-meta 5、doxygen-sample 2、ほか 0)。cjson と subfolder-sample の扱いのため Q-014 を追加 (版 5)。残課題を 2 件記録 |
| 2026-12-11 11:32 | 段階 2 の開始 | ファイルごとの進捗の表 (128 件) を作成。cplat 以外の 9 app の突き合わせを kiro-cli (`claude-sonnet-5.5`) に依頼 (不備の一覧は `261211-public-header-doxygen-inventory-findings-<app>.md`) |
| 2026-12-11 11:35 | Q-014 の解決 | 回答 (11:32 保存) を検証し解決済み。LADR-010 を追加。cjson と subfolder-sample の `Doxyfile.part.public` の新設を kiro-cli に依頼 |
| 2026-12-11 11:37 | 設定のない app の対応 | kiro-cli が cjson と subfolder-sample に `prod/Doxyfile.part.public` を新設 (cjson は `cJSON.h` と `cJSON_Utils.h` を `EXCLUDE`)。cjson の警告 18 件 (参照の未解決 11、`CJSON_PUBLIC` の読み違い 7)、subfolder-sample は 0 件。索引への掲載を残課題 BL-003 に記録 |
| 2026-12-11 11:54 | 小さい app の段階 2 の完了 | kiro-cli (sonnet) が 9 app の不備の一覧 (`261211-public-header-doxygen-inventory-findings-<app>.md`) を作成。ファイルごとの進捗の表を更新 |
| 2026-12-11 11:55 | 要確認の点の Q の追加 | Q-015 から Q-020 を追加。4.4 を回答待ちで停止 |
| 2026-12-11 12:04 | Q-015 から Q-020 の回答の検証 | 回答 (12:02 保存) を検証。Q-015、016、018、019、020 を解決済み、Q-017 (実装も直す) は直し方の Q-021 から Q-023 を追加して未解決。LADR-011 を追加 |
| 2026-12-11 12:06 | 段階 3 の 1 回目の依頼 | agy (`gemini-4-neon-medium`) に、未決の点とスレッド セーフを除く書き込みを依頼 |
| 2026-12-11 12:19 | 段階 3 の 1 回目の完了 | agy が 21 ファイルのヘッダー、生成器、cjson の設定を変更。9 app の `make doxy` の警告は、未決の 2 行と意図した省略の 2 行だけ |
| 2026-12-13 23:26 | 成果物の承認 | ユーザーの指示 (「P01,03,05,公開ヘッダーの Doxygen の棚卸し は承認。past に移せる案件は past に移動して。」、2026-12-13 23:26:26 JST に受領) で成果物が承認され、第 3 ゲートを通過しました |

## 反映と検証の記録

- 2026-12-11 11:30: 段階 1 (kiro-cli)。`framework/doxyfw/bin_internal/run_doxyfw_make.sh` に、公開用の生成単位 (`Doxyfile.part.public` または `Doxyfile.part`) で `prod/include` だけを入力にした検出の実行 (`EXTRACT_ALL = NO`、`WARN_NO_PARAMDOC`、`WARN_IF_UNDOC_ENUM_VAL`、`MACRO_EXPANSION = YES` など、生成物なし) を追加し、警告を `doxy_<sub>.warn` へ追記するようにしました。ヘッダー自身の `#ifdef DOXYGEN` の定義を展開することで、マクロで修飾した関数の誤検出 (51 件) が消え、`static inline` の関数の欠落 (cplat の `cplat_atomic_*` の 25 関数) が新たに見つかりました。`framework/doxyfw/bin_test/test_undocumented_check.py` (3 件) と既存の 2 本の計 11 件が成功しました。calc の `@param` を 1 行消して警告が出ることを確かめ、元に戻しました。Windows での実行は未確認です。
- 2026-12-11 11:30: 段階 1 の時点の警告。calc 0、cplat 95 (引数の説明の欠落 45、戻り値の説明の欠落 30、列挙子 6、typedef とメンバー 14)、doxygen-sample 2、override-sample 0、porter 0、process-orchestration-sample 0、string-catalog-sample 0、struct-meta 5。cjson と subfolder-sample は検出の対象外 (Q-014)。
- 2026-12-11 11:37: 段階 1 の追加 (kiro-cli)。`app/cjson/prod/Doxyfile.part.public` と `app/subfolder-sample/prod/Doxyfile.part.public` を新設しました (`prod/README.md` がないため `INPUT = include`、`USE_MDFILE_AS_MAINPAGE` は空)。cjson の `EXCLUDE` が検出の実行にも効くことを確かめました (除外なしの 12 件が 0 件)。cjson の `.warn` は 18 件 (`@ref cjson_app_cJSON_Delete` の未解決 11 件、`CJSON_PUBLIC(type)` の展開に起因する `@param` の警告 7 件)、subfolder-sample は 0 件です。

- 2026-12-11 11:54: 段階 2 (kiro-cli の sonnet、ヘッダーとソースの変更なし)。9 app の不備の一覧を作成しました。誤りの例: porter の `porter_const.h` の AAD の長さ (72 と記載、実装は 88)、`porter_type.h` の「満杯の場合はブロッキング」(実装は `POTR_ERR_FULL` を返す)。struct-meta の JSON の 4 関数に説明がありません。string-catalog-sample の生成ヘッダーの不備は、生成器 `app/cplat/bin_internal/string_catalog_gen.py` の側にあります。cjson の `CJSON_PUBLIC` の誤検出 8 行は、`PREDEFINED = "CJSON_PUBLIC(type)=type"` で消えることを一時的な設定で確かめました。要確認の点 (前置コメントの `@brief` の扱い、`export.h` のマクロ、実装側の誤りの可能性、方向タグ、doxygen-sample の意図的な省略) は、Q で確認します。

- 2026-12-11 12:19: 段階 3 の 1 回目 (agy の `gemini-4-neon-medium`)。9 app の 21 ファイルのヘッダーのコメント、生成器 `app/cplat/bin_internal/string_catalog_gen.py` (`\n` の表記と `Table:` の付与)、`app/cjson/prod/Doxyfile.part.public` (`PREDEFINED = "CJSON_PUBLIC(type)=type"`) を変更しました。porter の AAD の長さを 88 [byte] に、`potr_service_send` の満杯時の記述を `POTR_ERR_FULL` に直しています。生成器の単体テスト 171 件は成功し、string-catalog-sample の `make` も成功しました (`.warn` なし)。clang-format の指摘はありません。各 app の `make_doxy.stamp` を消してから直列に `make doxy` を実行した結果、警告は struct-meta の 2 行 (ファイルを開けない場合の戻り値、Q-023 の回答待ちのため未記載) と doxygen-sample の 2 行 (README に明記された `SAMPLE_STRUCT_NO_BRIEF`) だけで、ほかの 7 app は 0 件です。cjson は 18 行から 0 件になりました。

### ファイルごとの進捗

Table: ファイルごとの進捗 (突き合わせは kiro-cli または Fable、書き込みは agy)

| ファイル | 突き合わせ | 書き込み | 検出の警告 | 確認 |
| --- | --- | --- | --- | --- |
| `app/subfolder-sample/prod/include/subfolder-sample.h` | 完了 (不備 3 件 (スレッド セーフの欠落 3 件)) | 未着手 | - | 未着手 |
| `app/process-orchestration-sample/prod/include/process_orchestration/export.h` | 完了 (不備 2 件 (欠落 (形式) 2 件。うち要確認 2 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/process-orchestration-sample/prod/include/process_orchestration/orchestrator.h` | 完了 (不備 8 件 (内容の食い違い 8 件。うち要確認 4 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/string-catalog-sample/prod/include/samplecatalog/samplecatalog.h` | 完了 (不備 1 件 (内容の食い違い 1 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/string-catalog-sample/prod/include/samplecatalog/samplecatalog_context.h` | 完了 (不備 1 件 (欠落 (形式) 1 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/string-catalog-sample/prod/include/samplecatalog/samplecatalog_export.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/cjson/prod/include/cJSON_Integer.h` | 完了 (不備 3 件 (欠落 (形式) 1 件、内容の食い違い 2 件。うち要確認 2 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/cjson/prod/include/cJSON_JSONC.h` | 完了 (不備 2 件 (欠落 (形式) 2 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/cjson/prod/include/cJSON_PatchCheck.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/calc/prod/include/calc.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/calc/prod/include/calc/calc_const.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/calc/prod/include/calc/calc_export.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/calc/prod/include/calc/calc_spec.h` | 完了 (不備 1 件 (内容の食い違い 1 件。うち要確認 1 件)) | 未着手 | - | 未着手 |
| `app/calc/prod/include/calcbase.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/calc/prod/include/calcbase/calcbase_spec.h` | 完了 (不備 2 件 (実装側の誤りの可能性 1 件、内容の食い違い 1 件。うち要確認 2 件)) | 未着手 | - | 未着手 |
| `app/porter/prod/include/porter.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/porter/prod/include/porter/porter_const.h` | 完了 (不備 3 件 (内容の食い違い 2 件、実装側の誤りの可能性 1 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/porter/prod/include/porter/porter_export.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/porter/prod/include/porter/porter_result.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/porter/prod/include/porter/porter_spec.h` | 完了 (不備 4 件 (内容の食い違い 4 件。うち要確認 3 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/porter/prod/include/porter/porter_type.h` | 完了 (不備 3 件 (内容の食い違い 1 件、欠落 (形式) 2 件。うち要確認 2 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/override-sample/prod/include/base.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/override-sample/prod/include/base/base_const.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/override-sample/prod/include/base/base_export.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/override-sample/prod/include/base/base_spec.h` | 完了 (不備 4 件 (内容の食い違い 4 件。うち要確認 4 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/override-sample/prod/include/override.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/override-sample/prod/include/override/override_export.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/override-sample/prod/include/override/override_spec.h` | 完了 (不備 1 件 (内容の食い違い 1 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/access/access.h` | 完了 (不備 4 件 (内容の食い違い 4 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/catalog/catalog.h` | 完了 (不備 4 件 (内容の食い違い 3 件、欠落 (形式) 1 件。うち要確認 2 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/json/file.h` | 完了 (不備 3 件 (欠落 (形式) とスレッド セーフの欠落を兼ねる 2 件、実装側の誤りの可能性 1 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/json/json.h` | 完了 (不備 2 件 (欠落 (形式) とスレッド セーフの欠落を兼ねる 2 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/meta/index.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/meta/meta.h` | 完了 (不備 2 件 (欠落 (形式) 2 件。うち要確認 1 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/parse/parse.h` | 完了 (不備 1 件 (欠落 (形式) 1 件。要確認)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/patch/patch.h` | 完了 (不備 1 件 (内容の食い違い 1 件。要確認)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/print/print.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/struct-meta/prod/include/struct_meta/struct_meta_export.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/doxygen-sample/prod/include/admonition.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/alias.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/bullets.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/code.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/define.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/doxygen-sample/prod/include/direction.h` | 完了 (不備 3 件 (意図的な省略の可能性 2 件、スレッド セーフの欠落 1 件。うち要確認 3 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/doxygen-sample/prod/include/enum.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/doxygen-sample/prod/include/group.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/doxygen-sample/prod/include/merge.h` | 完了 (不備 3 件 (意図的な省略の可能性 1 件、内容の食い違い 1 件、スレッド セーフの欠落 1 件。うち要確認 3 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/doxygen-sample/prod/include/nested_group.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件、対象は 3 関数。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/plain_text.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/struct.h` | 完了 (不備 1 件 (意図的な省略の可能性 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/doxygen-sample/prod/include/table.h` | 完了 (不備 2 件 (意図的な省略の可能性 1 件、スレッド セーフの欠落 1 件、対象は 4 関数。うち要確認 2 件)) | 1 回目済み (スレッド セーフは 2 回目) | - | 未着手 |
| `app/doxygen-sample/prod/include/typedef_void.h` | 完了 (不備なし) | 不要 | - | 未着手 |
| `app/doxygen-sample/prod/include/verbatim.h` | 完了 (不備 1 件 (スレッド セーフの欠落 1 件。要確認)) | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/account/account.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/account/account_token.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/argparser/argparser.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/char_code.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/compiler.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/dll_exports.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/error.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/error_message.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/platform.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/result.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/shared_lib_lifecycle.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/base/windows_sdk.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/clock/clock.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/clock/deadline.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/clock/local_time.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/clock/monotonic_time.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/clock/timespan.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/clock/utc_time.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/compress/compress.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/console/console.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/cplat_export.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/crt.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/fcntl.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/file.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/path.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/select.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/stdio.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/stdlib.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/string.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/sys/stat.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/time.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/unistd.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crt/wchar_conv.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crypto/crypto.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/crypto/random.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/hashtable/hashtable.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/ipc/ipc.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/ipc/ipc_export.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/locale/ui_language.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/mmap/mmap.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/net/byteorder.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/net/endpoint.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/net/socket.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/prompt/pinned_prompt.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/prompt/prompt.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/regex/regex.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/abort.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/elevated_process.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/host.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/memory_lock.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/module.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/process.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/process_priority_linux.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/process_priority_windows.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/shutdown.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/stack_limit_linux.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/runtime/sym_loader.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/service/service.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/session/session.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/session/session_id.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/string_catalog/argument.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/string_catalog/catalog.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/string_catalog/filter.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/string_catalog/language.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/string_catalog/string_catalog.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/sync/atomic.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/sync/sync.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/test/syslog_test.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/trace/etw.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/trace/eventlog.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/trace/syslog.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/trace/trace_file.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/trace/tracer.h` | 未着手 | 未着手 | - | 未着手 |
| `app/cplat/prod/include/cplat/win32/win32.h` | 未着手 | 未着手 | - | 未着手 |
- 2026-12-12 07:32: Q-021 から Q-023 の回答 (2026-12-12 07:28:17 保存、いずれも A) を検証し、解決済みにしました。Q-017 も解決済みにし、LADR-011 に直し方を追記しました。同日、ユーザーから「ここからの作業には codex を優先使用すること」との指示を受けました。最終仕様に「実装の修正」の節を加え、段階 1、2、4 と実装の修正の担当を codex に改めました。段階 3 の書き込みの担当は、先の agy のご意向との関係を確かめる Q-024 を追加しました (検討用 Markdown の版 8)。
- 2026-12-12 07:48: Q-024 の回答 (07:47:20 保存、B: 書き込みは agy のまま) と、対話での「こちらは agy を利用して進めて」の指示を受け、この案件の残りの委譲の作業をすべて agy にしました (LADR-001)。最終仕様の作業の分担を改め、改版を終えました。第 2 ゲートの再承認を求めます (検討用 Markdown の版 9)。
- 2026-12-12 07:50: 改版した最終仕様 (実装の修正の節の追加、担当の agy への統一) を、ユーザーが承認しました (第 2 ゲートの再承認)。ユーザーの許可を受け、段階 3 の 1 回目 (21 ヘッダーと生成器) をコミットしました: ルート be8d1488 (16 ヘッダー)、app/cjson d9ac762、app/porter 5dc5b3a、app/cplat af2ececd (`string_catalog_gen.py`)。実装の修正 (agy) と cplat の突き合わせ (agy) に着手します。
- 2026-12-12 07:51: agy (`gemini-4-neon-medium`) に、実装の修正とテストの追加 (calc、struct-meta、porter) を依頼しました。並行して、cplat の突き合わせの第 1 群 (`cplat.h`、`cplat_export.h`、account、argparser、base、clock、compress、console の 24 ファイル) を依頼しました。不備の一覧は `261211-public-header-doxygen-inventory-findings-cplat-1.md` に出させます。残りの 51 ファイルは 3 群に分けて、第 1 群の結果を確かめてから依頼します。
- 2026-12-12 07:58: cplat の突き合わせの第 1 群 (agy) が終わりました (`261211-public-header-doxygen-inventory-findings-cplat-1.md`、22 ファイル、不備のないファイルは 6 件)。スレッド セーフの欠落が多く (local_time.h の 31 関数など)、実装側の誤りの可能性が 8 件あります (`cplat_result_to_string` の未登録の結果コード、`cplat_local_time_add_days` の桁あふれの検査漏れなど)。実装側の項目は、全群の突き合わせの後に直し方を Q で確認します。第 2 群 (crt、crypto、hashtable、ipc、locale、mmap、net) を agy に依頼しました。
- 2026-12-12 08:04: 実装の修正とテストの追加 (agy) が終わりました。calc は加算と乗算の範囲外と `INT_MIN / -1` を `CALC_ERR_INVALID_ARGUMENT` にし (テスト 14 件を追加)、struct-meta はファイルを開けない場合に `cplat_fopen` の詳細の結果コードを返すようにし (テスト 4 件を追加)、porter は 30 秒の直書きを `POTR_DEFAULT_TCP_FIRST_PKT_TIMEOUT_MS` から作る形にしました。calcbase の 4 テスト (7、11、8、12 件) と struct-meta の fileTest (6 件) はすべて成功し、porter の `thread` の make も成功しました。内容がある `.warn` はなく、clang-format の指摘もありません。まとめ役が calc と struct-meta の `make doxy` を実行し、警告は 0 件でした (struct-meta の `file.h` の 2 行の警告は解消)。
- 2026-12-12 08:31: ユーザーの許可を受け、実装の修正をコミットしました (ルート 0f449b36 の 10 ファイル、app/porter 573b455 の 1 ファイル)。
- 2026-12-12 08:43: cplat の第 2 群 (crt、crypto、hashtable、ipc、locale、mmap、net) の突き合わせが終わりました (`261211-public-header-doxygen-inventory-findings-cplat-2.md`。124 件、うち実装の側の誤りの可能性 9 件)。第 3 群 (prompt、regex、runtime、service、session) を agy に依頼しました。
- 2026-12-12 08:44: c-mod-sub-win から、段階 1 の Windows での確認の結果を受け取りました。パッチ (MD5 一致) はルートとサブモジュールに当たり、`test_undocumented_check.py` は 3 件成功しました。doxygen-sample の `make doxy` で、`doxy_public.warn` に `SAMPLE_STRUCT_NO_BRIEF` の 2 行 (`D:/.../struct.h:48` と `:51`) が出ました。行の形式はパスの接頭部 (ドライブ文字と前向きのスラッシュ) だけが WSL と異なり、自己テストの分岐に合います。subfolder-sample は警告 0 件です。Windows のパッチは当てたままです。
- 2026-12-12 08:48: cplat の第 3 群 (prompt、regex、runtime、service、session。17 ヘッダー) の突き合わせが終わりました (`261211-public-header-doxygen-inventory-findings-cplat-3.md`。要確認 7 件、うち実装の側の誤りの可能性 1 件)。第 4 群を agy に依頼しました。
- 2026-12-12 08:57: cplat の第 4 群 (string_catalog、sync、test、trace、win32、cplat_export.h) の突き合わせが終わり、4 群がそろいました (要確認 17 件、うち実装の側の誤りの可能性 2 件)。実装の側の誤りの可能性がある項目の Q の下書きを agy に依頼しました (Q-025 から)。
- 2026-12-12 09:04: 実装の側の誤りの可能性がある 20 項目の Q の下書き (agy) を受け取りました。agy は 20 項目すべてが今のコードで成り立つことを確かめており、まとめ役も `cplat_result_to_string` と `cplat_session_token_from_id` の 2 件を確かめました。同じ原因の項目をまとめた 18 問 (Q-025 から Q-042) を検討用 Markdown に追記しました (版 10)。
- 2026-12-12 09:31: Q-025 から Q-042 の回答 (09:28:34 保存、すべて A) を検証しました。17 件を解決済みにし、LADR-011 に cplat の実装の修正として記録しました。Q-029、Q-032、Q-033 は推奨ではない選択です。Q-036 (IPC クライアントの上限の拡張) は API の設計が未定のため未解決とし、拡張を行う場所を問う Q-043 を追加しました (版 11)。
- 2026-12-12 09:42: まとめ役が、回答の補足が選択肢と同じ行に書かれた場合を読み落としていたことに気付き、Q-035 と Q-037 の Assessment を訂正しました。Q-035 は、容量が固定のテーブルに影響しないよう慎重に拡張する条件を記録しました。Q-037 は、補足 (正の値の定数を返す) が選択肢 (`CPLAT_OK`) と食い違うため未解決に戻し、Q-044 を追加しました。
- 2026-12-12 09:52: Q-043 (A) と Q-044 (A) の回答 (09:49:55 保存) を検証し、解決済みにしました。Q-036 と Q-037 も食い違いが解消して解決済みです。IPC クライアントの上限の拡張は新しい案件にします。Q-044 の補足「cplat は 0 以上であれば異常ではない。`戻り変数 >= CPLAT_OK` とすれば問題ない。これを規範に盛り込み、利用箇所を統一すると良いと思う。詳細検討して追加 Q をください。」に応えるため、ユーザーの指示 (深掘りは Fable) に従い、調査を Fable に依頼しました。
- 2026-12-12 10:00: Fable の調査 (結果コードの判定の分布、`CPLAT_SKIPPED` を返す関数、書き換えで意味が変わる箇所) を受領し、まとめ役が `result.h`、`sym_loader_resolve.c`、`access.c`、規範の該当行を確かめました。Q-044 の補足に応える追加の Q として Q-045 から Q-059 を追記しました (検討用 Markdown の版 12)。
- 2026-12-12 10:09: Q-045 から Q-059 の回答 (10:07:23 保存) を検証し、すべて解決済みにしました (LADR-012)。結果コードの判定の統一は、新しい案件として推進計画に加えます。Q-055 の選ぶ手段 (API の形) と、Q-050 と Q-051 の補足による規範の書き方は、新しい案件の Q&A で確認します。最終仕様の改版に着手しました。
- 2026-12-12 10:11: 最終仕様の「実装の修正」に、cplat の実装の修正の表 (16 項目、Q-025 から Q-042 と Q-044 の 17 件) と、宣言の記述だけを直すもの (IPC クライアントの上限、`CPLAT_SKIPPED` を返す 6 関数) を加えました。第 2 ゲートの再承認を求めます。
- 2026-12-12 10:16: ユーザーから「2 件とも承認。作業は kiro-cli に」との指示を受け、改版した最終仕様の第 2 ゲートの再承認を記録しました。cplat の実装の修正は kiro-cli に委ねます (P03 の実装と cplat の make が重ならないよう、P03 の後に行います)。段階 3 の書き込みの担当は、Q-024 で agy と決めているため、Q-060 で確認します。
- 2026-12-12 10:21: Q-060 の回答 (10:20:53 保存、A: 段階 3 の書き込みは agy のまま) を検証し、解決済みにしました (LADR-001)。
- 2026-12-12 10:22: 段階 3 の 2 回目 (スレッド セーフ) を、cplat を使う make と重ならない 7 app について agy に依頼しました (`make doxy` だけを実行させます)。
- 2026-12-12 10:29: agy のスレッド セーフの 2 回目の結果を受領しました。まとめ役が差分を読み、`override_calc` などの記述を実装と照らして確かめました。`make doxy` の警告は doxygen-sample の意図した省略の 2 行だけです。ルート d3faf997 と app/cjson 129ee7a としてコミットし、push しました。
- 2026-12-12 11:02: P03 の kiro-cli の作業が終わったため、cplat の実装の修正 (16 項目と宣言の記述の 2 項目) を kiro-cli (`claude-opus-5.5`) に依頼しました。
- 2026-12-12 14:00: kiro-cli から cplat の実装の修正 (18 項目) の結果を受領しました。Linux の make と make test はすべて成功しました。kiro-cli が補った判断 3 点のうち、Windows のサロゲート ペアの数え方と mock のヘッダーの 2 行の変更は、決定の範囲内と判断しました。Linux の不正な UTF-8 の扱いは公開の契約に関わるため、Q-061 を追記しました。Windows での確認を c-mod-sub-win に依頼しました。
- 2026-12-12 14:42: Q-061 の対話での回答 (14:42、B) を記録し、解決済みにしました (LADR-011)。最終仕様の `cplat_fopen_temp` の行を、Linux でも検査する内容に改めました。承認済みの方針の範囲を、ユーザーの回答に沿って具体化したもので、追加の承認は求めません。
- 2026-12-12 15:08: Q-061 の B の修正で、kiro-cli が「Linux で使える既存の UTF-8 の検査の関数がない」と報告して止めました (ファイルの変更なし)。検査の置き場所を問う Q-062 を追記しました。
- 2026-12-12 15:28: Q-062 の対話での回答 (A、補足あり) を記録し、解決済みにしました (LADR-011)。補足の新しい検査の手法は、今回は採用せず残課題一覧の BL-004 に記録しました。最終仕様の `cplat_fopen_temp` の行に検査の置き場所を追記し、修正を kiro-cli に依頼しました。
- 2026-12-12 15:37: c-mod-sub-win から、cplat の実装の修正 (18 項目) の Windows での確認の結果 (すべて成功) を受領しました。Q-061 と Q-062 の修正の分は、完了後に改めて確認を依頼します。
- 2026-12-12 15:43: kiro-cli から UTF-8 の検査の関数の追加の結果を受領しました (Linux の確認はすべて成功)。stdioTempTest の `makepart.mk` への utf8.c の追加は、承認済みの方針から当然に必要となる構成の変更として、まとめ役が認めました。Windows での確認を c-mod-sub-win に依頼しました。
- 2026-12-12 16:38: c-mod-sub-win から、UTF-8 の検査の関数の追加を含むパッチの Windows での確認の結果 (すべて成功) を受領しました。
- 2026-12-12 17:24: 4.5.3.2 を完了にしました (cplat b51dbc46、ルート debab1ca。CI 48951989050)。次は段階 3 (4.5.4、agy) です。
- 2026-12-12 17:26: 段階 3 の第 1 群を agy に依頼しました。依頼の時点の agy の Gemini の残量は、週の枠が 9% (2026-12-13 08:32 JST に回復)、5 時間の枠が 98% です。枠が尽きた場合は止めて、回復後に再開します。
- 2026-12-12 17:37: 第 1 群の差分を確認しました。console.h の「失敗を受けて取れる手段がない」を agy が「失敗を受け取れる手段がない」と意味を変えて書き換えていたため、「失敗を知っても、呼び出し側に取れる手段がない」に直しました。agy が保留した cplat.h のアンブレラ ヘッダーの漏れ (elevated_process.h と filter.h。どちらも両 OS の libcplat の公開 API で、除外ヘッダーの一覧にない) は、#include を加えて直しました (6f3b903e。C と C++ の構文の確認は成功)。第 1 群を 5a019594 として push し、第 2 群を agy に依頼しました。Gemini の週の枠の残りは 7% です。
- 2026-12-12 17:50: 第 2 群 (15 ファイル) の差分を確認しました。agy が保留した 3 件のうち、`cplat_hashtable_attach` の `buf_mgmt` の方向は、関数が読むだけで呼び出し元も同じポインターから読み戻さないため、規範どおり `[in]` にしました。`CPLAT_CRYPTO_RANDOM_MAX_BYTES` の定義は `@{` の内側へ移しました。`ipc.h` の `custom_dir` の重複した記述を整えました。`cplat_path_join_n` の境界の区切りの判定は契約の判断が要るため、Q-063 を追記しました (検討用 Markdown の版 16)。
- 2026-12-12 17:51: 第 2 群を cplat 8712be3a として push し、第 3 群を agy に依頼しました。Gemini の週の枠の残りは 5% です。
- 2026-12-12 17:59: 第 3 群 (11 ファイル) の差分を確認しました。戻り値の一覧から外した `CPLAT_ERR_UNSUPPORTED` (regex) と、Linux でも `result_message` を空にする記述 (elevated_process) は、実装と一致することを確かめました。cplat 62d9153d として push し、第 4 群を agy に依頼しました。Gemini の週の枠の残りは 4% です。
- 2026-12-12 18:10: 第 4 群 (10 ファイル) の差分を確認しました。意味の変わる書き換えが不備の一覧の行に対応することと、破棄の関数の NULL の扱いが両 OS の実装と一致することを確かめ、cplat 69c7a24c として push しました。スレッド セーフの記述 (15 行) を agy に依頼しました。Gemini の週の枠の残りは 3% です。
- 2026-12-12 18:19: スレッド セーフの記述 (70 関数、保留 0) を確認し、cplat 53af4819 として push しました。agy の報告では、cplat の `make doxy` で内容のある `.warn` は 0 件です。cplat の段階 3 で残るのは、Q-063 の回答待ちの `cplat_path_join_n` だけです。
- 2026-12-12 18:20: process-orchestration-sample の不備の一覧に、スレッド セーフの欠落がないことを確かめました。string-catalog-sample の 6 件は生成物のキーごとの関数のため、生成器に `@par スレッド セーフ` を加える修正を kiro-cli に依頼しました (agy の Gemini の週の枠の残りが 2% のため)。
- 2026-12-12 18:44: 生成器の修正 (messages と trace のキーごとの関数への `@par スレッド セーフ`) を確認し、cplat に push しました。関数形式マクロ `<prefix>_key_<name>` は関数ではないため、規範どおり対象外としました。
- 2026-12-12 18:44: cjson の `make doxy` を実行し、内容のある `.warn` がないことを確かめました (`CJSON_PUBLIC(type)` の読み違いは解消済み)。段階 1 の検出の仕組みを push する前に、Doxygen の設定のある 12 app で `make doxy` を直列に実行しています。
- 2026-12-12 18:45: 12 app の `make doxy` はすべて成功し、内容のある `.warn` は doxygen-sample の `SAMPLE_STRUCT_NO_BRIEF` の 2 行 (意図した省略) だけでした。段階 1 を push すると CI の警告のまとめに毎回出るため、扱いを問う Q-064 を追記しました (検討用 Markdown の版 17)。段階 1 の push は回答の後に行います。
- 2026-12-12 18:53: Q-064 の対話での回答 (Y: 統一のため、サンプルを削除して文書での言及だけにする) を記録し、解決済みにしました (LADR-011)。
- 2026-12-12 18:54: Q-064 に従い doxygen-sample の `SAMPLE_STRUCT_NO_BRIEF` を削除し、README に説明のない構造体の出力を記載しました (make と `make doxy` は成功、警告 0 件)。段階 1 を doxyfw 3bc2294 と cjson 4fd7c34 として push し、ルートを 51817e37 としてコミットしました。ルートの push は、実行中の CI が 1 本終わってから行います (CI は 2 本まで)。
- 2026-12-12 18:59: Q-063 の対話での回答 (A: 境界の判定を OS に合わせる) を記録し、解決済みにしました (LADR-011)。修正を kiro-cli に依頼します。
- 2026-12-12 19:00: Q-063 の A に従う `cplat_path_join_n` の修正 (実装、テスト、ヘッダー) を kiro-cli に依頼しました。
- 2026-12-12 19:12: `cplat_path_join_n` の修正を確認し、cplat 8bed1d35 として push しました (pathNameTest 59 件成功、`path_name.c` の行と分岐のカバレッジ 100%、cplat の `make doxy` の警告 0 件)。Windows での確認が残るため、4.5.4 を要注意にしました。
- 2026-12-12 19:18: ユーザーの許可 (CI の 3 本目) を受け、ルート f1afc0ba を push しました (CI 48962345697)。c-mod-sub-win に、段階 1 のパッチを外して取り込み、pathNameTest と `make doxy` を確かめるよう依頼しました。
- 2026-12-12 19:48: c-mod-sub-win から、段階 1 のパッチを外して f1afc0ba を取り込んだ結果を受領しました。cplat の make、pathNameTest 59 件 (新しい 2 件は Windows の期待値で成功)、cplat と doxygen-sample の `make doxy` (`.warn` なし) が成功し、Windows の作業ツリーはすべて空です。4.4、4.5、4.5.4 を完了にし、段階 4 (4.6) に着手します。
- 2026-12-12 19:49: 段階 4 (`doxygen-comment-guideline.md` と doxyfw の文書への反映) を agy (`gemini-4-neon-medium`) に依頼しました。
- 2026-12-12 19:52: 段階 4 の文書を確認しました (経緯を含まず最終の仕様だけ、LADR-011 の 3 つの規則を含む)。doxyfw の文書をコミットし、4.6 を完了にしました。受入条件の確認 (4.7) に着手します。
- 2026-12-12 19:52: 受入条件を確認しました。欠落を 1 件作った検出の確認は、subfolder-sample の `func` の `@return` の行を一時的に削除して行い、警告が出ることと、ヘッダーを写しから戻した後に警告がなくなることを確かめました (ヘッダーは元と同一)。4.7 を完了にし、簡易 ADR と残課題一覧の整理 (4.8) に着手します。
- 2026-12-12 19:53: cplat の `stat.h` の `(詳細 @c EILSEQ )` 8 か所を `EILSEQ` のコード スパンに直しました (text_style の指摘の解消、cplat a1db37bd)。残課題一覧に BL-005 (生成器の messages のスレッド セーフの文面の重複) を加えて整理済みにし、4.8 と 4 を完了にしました。第 3 ゲートは、ほかの案件と合わせて最後にまとめて提示します。
