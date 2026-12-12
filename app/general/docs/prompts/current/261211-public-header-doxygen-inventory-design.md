<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-12 15:28:16 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261211-public-header-doxygen-inventory-overview.md` (全体管理文書)、`261211-public-header-doxygen-inventory-discussion.md` (検討用 Markdown)、`261211-public-header-doxygen-inventory-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261211 公開ヘッダーの Doxygen 総棚卸し 最終仕様

ファイル名: `261211-public-header-doxygen-inventory-design.md`

## 目的と範囲

第一者管理の app の公開ヘッダーのすべての要素に、規範に沿った正しい Doxygen コメントが付いている状態にします。棚卸し (不備の一覧の作成) から修正までを行い、説明の欠落を検出する仕組みを恒久的に組み込みます。

### 対象のヘッダー

各 app の `prod/include/` 配下で Git が管理するヘッダー (`.h`、`.hpp`) を対象にします。

Table: 対象のヘッダー

| app | ファイル数 | 備考 |
| --- | ---: | --- |
| cplat | 75 | |
| doxygen-sample | 15 | |
| struct-meta | 10 | |
| override-sample | 7 | |
| calc | 6 | |
| porter | 6 | |
| cjson | 3 | `cJSON_Integer.h`、`cJSON_JSONC.h`、`cJSON_PatchCheck.h` だけ |
| string-catalog-sample | 3 | Git で管理するヘッダー |
| process-orchestration-sample | 2 | |
| subfolder-sample | 1 | |

生成されるヘッダー (string-catalog-sample の `samplecatalog_messages.h` と `samplecatalog_trace.h` など) は、生成器が出力するコメントを同じ基準で点検し、不備は生成元 (生成器と、その入力の `*.jsonc`) を直します。

外部由来の配布物 (openssl、zlib、lua、sqlite、cjson の `cJSON.h` と `cJSON_Utils.h`) と、framework の公開ヘッダーは対象外です。

## 判定の基準

公開ヘッダーの各要素に、次の記述を必須とします。

Table: 要素ごとの必須の記述

| 要素 | 必須の記述 |
| --- | --- |
| ファイル | `@file` と、機能を述べる `@brief` |
| 関数 | `@brief`、すべての引数の `@param` と方向 (`[in]`、`[out]`、`[in,out]`)、`void` 以外の戻り値の説明 (`@return` または `@retval`)、`@par スレッド セーフ` |
| マクロ | `@brief` または後置コメント (`/**< ... */`) |
| 型、typedef | `@brief` または後置コメント |
| 構造体と共用体のメンバー | 後置コメントまたは前置の Doxygen コメント |
| 列挙子 | 後置コメントまたは前置の Doxygen コメント |

あわせて、記述の内容が実装 (`prod/libsrc/`) と一致していることを求めます。NULL の可否、バッファーの大きさ、所有権、戻り値の意味、スレッド安全性が実装と食い違う記述は、不備とします。書式は既存の規範 (`app/general/docs/doxygen-comment-guideline.md`、`app/general/docs/coding-guideline.md`) に従います。

> [!NOTE]
> 別の宣言の説明を `@see` だけで参照し、自身の引数の説明を省いた関数も不備とします。利用者が VS Code のホバーで見るのは、その宣言の説明だけだからです。

## 作業の段階

### 段階 1: 検出の仕組みの作成

`make doxy` で、公開ヘッダーの説明の欠落を警告として出す仕組みを作ります。

- 公開用の Doxygen の実行 (`Doxyfile.part.public` の生成単位) とは別に、公開ヘッダーだけを入力にして `EXTRACT_ALL = NO`、`WARN_IF_UNDOCUMENTED = YES`、`WARN_NO_PARAMDOC = YES`、`WARN_IF_UNDOC_ENUM_VAL = YES` で Doxygen を実行し、HTML と XML を生成せずに警告だけを集めます。既存の生成物と文書の出力は変えません。
- 関数の修飾のマクロ (`CPLAT_EXPORT`、`CPLAT_API`、`CJSON_PUBLIC(type)` など) を Doxygen が読み違えないよう、`PREDEFINED` などで展開を指定します。マクロで修飾した `void` の関数を「戻り値の説明がない」と誤検出しない状態にします。
- 集めた警告は、既存の `make doxy` の警告と同じ経路 (`.warn` と CI の警告のまとめ) に出します。
- 実装の詳細 (スクリプトの配置、doxyfw と各 app の `Doxyfile.part*` の分担) は、doxyfw の既存の構成 (`framework/doxyfw/bin_internal/run_doxyfw_make.sh`) に合わせて決めます。Windows (MSVC 環境の `make doxy`) でも動くようにします。

段階 1 の作業は agy が行います。完成した時点の警告の一覧が、段階 2 の形式の不備の一覧の起点になります。

### 段階 2: ファイルごとの読み込みと突き合わせ

agy (`gemini-4-neon-medium`) が、ヘッダーのファイルごとに、宣言の説明と実装を突き合わせ、不備の一覧を作ります。判断できない箇所は、Claude Code の Fable で確かめます。読み込みと突き合わせの担当はファイルを変えません。

不備の一覧は、app ごとに `261211-public-header-doxygen-inventory-findings-<app>.md` (この文書と同じディレクトリ) に、次の列で記録します。

Table: 不備の一覧の列

| 列 | 内容 |
| --- | --- |
| ファイルと行 | 対象の宣言の位置 |
| 要素 | 関数、マクロ、型、メンバー、列挙子、ファイル |
| 種別 | 欠落 (形式)、内容の食い違い、スレッド セーフの欠落 |
| 内容 | 何が欠けているか、実装と何が食い違うか (実装の位置を含む) |
| 修正案 | 書き込む記述の案 |

### 段階 3: コメントの書き込み

agy (`--dangerously-skip-permissions`) が、不備の一覧と修正案を受けて、ヘッダーのコメントを書き込みます。

Table: agy のモデルの使い分け

| 作業 | モデル |
| --- | --- |
| 内容の判断を伴わない形式だけの作業 (既存の説明からの `@param` の方向の補完、書式の統一、警告に従った修正など) | `gemini-4-hydrogen-high` |
| それ以外 (契約、戻り値の意味、スレッド セーフ、実装との食い違いの修正) | `gemini-4-neon-medium` |

- `@par スレッド セーフ` の追加は、ほかの修正とは別のコミットにします。
- 書き込みでは、コメント以外 (宣言、型、値) を変えません。実装の側の誤りは、次の「実装の修正」で直します。
- 生成されるヘッダーの不備は、生成元を直します。

### 実装の修正

段階 2 で実装の側の誤りと判断したものは、この案件の中で実装を直し、宣言の説明を直した実装に合わせます。

Table: 実装の修正

| app | 対象 | 修正の内容 |
| --- | --- | --- |
| calc | `calcbase_add`、`calcbase_multiply` (`app/calc/prod/libsrc/calcbase/`) | `calcbase_subtract` と同じく、結果が `int` の範囲を超える場合を演算の前に検出し、`CALC_ERR_INVALID_ARGUMENT` を返します。`*result` は変えません。 |
| calc | `calcbase_divide` | 被除数が `INT_MIN` で除数が `-1` の場合を検出し、`CALC_ERR_INVALID_ARGUMENT` を返します。`*result` は変えません。 |
| struct-meta | `struct_meta_json_file_save`、`struct_meta_json_file_load` (`app/struct-meta/prod/libsrc/struct_meta/json/file.c`) | `cplat_fopen` に詳細の出力先を渡し、ファイルを開けない場合は、固定の `CPLAT_ERR_NOT_FOUND` ではなく、詳細の結果コードをそのまま返します。 |
| porter | `potr_connect_thread.c` の最初のパケットの待ち時間 | 30 秒を直接書いている 2 か所を、既存のマクロ `POTR_DEFAULT_TCP_FIRST_PKT_TIMEOUT_MS` に置き換えます。値と動作は変わりません。 |

cplat の公開ヘッダーの突き合わせで見つかった実装の側の誤りは、次のとおり直します。

Table: cplat の実装の修正

| 対象 | 修正の内容 |
| --- | --- |
| `cplat_account_token_logon`、`cplat_account_token_from_id` (Windows) | `token_out` へ NULL を格納する時期を、引数の検証の後、処理を始める前に移します。 |
| `cplat_result_to_string` | 変換表にない 4 個の共通の結果コードを加え、宣言の `@param[in] result` に `CPLAT_SKIPPED` を書き加えます。 |
| `cplat_error_message` (Linux の `CPLAT_ERROR_DOMAIN_GAI`) | 出力のバッファーが足りない場合に、ほかの種別と Windows と同じく切り詰めて `CPLAT_OK` を返します。 |
| `cplat_internal_error_report_errno` | `EAGAIN` と `EWOULDBLOCK` を特別に扱う分岐を除き、`cplat_internal_result_from_errno` と同じく `CPLAT_ERR_BUSY` にします。 |
| `cplat_local_time_get_nanosecond` | 第 1 引数を `const cplat_local_time *` にします。宣言、実装、mock、輸出のテストを合わせて変えます。 |
| `cplat_local_time_add_days` | 乗算の前に日数の範囲を検査し、範囲外では未定義動作を起こさず `CPLAT_ERR_OUT_OF_RANGE` を返します。 |
| `cplat_local_time_add_years` | `add_days` と `add_months` と同じく、NULL と入力の妥当性の検査を `years` の範囲の検査より先に行います。 |
| `cplat_path_get_full` (Linux) | `\` を通常の文字として扱うよう、`path.c` の `cplat_path_normalize_sep` の呼び出しを除き、既存のテスト 2 件の期待値を改めます。 |
| `cplat_fopen_temp` の `prefix` | Windows で UTF-8 から変換し (不正な場合は `CPLAT_ERR_INVALID_ENCODING`)、Linux でも UTF-8 の妥当性を検査し (不正な場合は `CPLAT_ERR_INVALID_ENCODING`。検査は内部ヘッダー `crt/utf8.h` に加える両 OS 共通の関数で、Unicode の Table 3-7 に沿って行う)、文字の境界で先頭の 3 文字に切り詰めます。空文字列は NULL と同じく既定の接頭辞 `cu_` を使い、宣言に書きます。 |
| `cplat_hashtable_create_growable` で作るテーブル | 1 つの可変長の文字列のキーが今の `key_storage_size` を超えても、`max_key_storage_size` の範囲で自動で拡張します。容量が固定のテーブルの振る舞いは変えず、既存のテストで確かめます。 |
| `cplat_mmap_flush` | 読み取り専用のマップでは、両 OS とも引数の検証の後に何もせず `CPLAT_SKIPPED` を返し、宣言に「`CPLAT_OK` との一致だけで判定すると失敗と扱う」注意を書きます。 |
| `cplat_socket_accept`、`cplat_socket_watch_attach` | `sock` が `CPLAT_INVALID_SOCKET` の場合も、出力引数が NULL でなければ無効値を格納します (両 OS)。 |
| `cplat_socket_wait_cancel_create`、`cplat_socket_watch_attach` (Windows) | `cplat_internal_socket_startup` が失敗した場合、その戻り値をそのまま返します。 |
| `cplat_session_token_from_id` (Linux) | `id->kind` が `CPLAT_ACCOUNT_KIND_USER` 以外の場合に `CPLAT_ERR_INVALID_ARGUMENT` を返し、宣言に書きます。 |
| `cplat_string_catalog_filter_slot_vformat`、`cplat_string_catalog_filter_slot_format` | `slot` または `matched_out` が NULL の場合も、`dest` が有効なら空文字列を格納します。 |
| `GetVolumePathNameU` (Windows) | `lpszVolumePathName` が NULL または `cchBufferLength` が 0 の場合に、`ERROR_INVALID_PARAMETER` を設定して `FALSE` を返します。 |

宣言の記述だけを直すものは、次のとおりです。

- `cplat_ipc_call` と `cplat_ipc_client_call`: クライアントの要求と応答のペイロードの上限が `CPLAT_IPC_DEFAULT_MAX_PAYLOAD_SIZE` (1 MiB) に固定されていることを、`ipc.h` の宣言に書きます。
- `CPLAT_SKIPPED` を返す公開関数 (`cplat_hashtable_insert_direct`、`cplat_hashtable_insert_direct_with_key_length`、`cplat_sym_loader_init`、`cplat_stack_limit_linux_raise_to_hard_limit`、`cplat_process_priority_windows_begin_background_mode`、`cplat_process_priority_windows_end_background_mode`): `@return` に `CPLAT_SKIPPED` と省略の条件を書き、注意がない宣言には「`CPLAT_OK` との一致だけで判定すると省略を失敗と扱う」注意を書きます。

- calc と struct-meta の新しい戻り値の経路には、既存の単体テスト (`app/calc/test/src/libcalcbaseTest/` の該当のディレクトリ、`app/struct-meta/test/src/fileTest/`) にテストを加えます。テストの書き方は create-unit-test スキルと testfw の規範に従います。
- cplat の修正には、`app/cplat/test/src/libcplatTest/` の該当のディレクトリにテストを加えます。Windows だけの修正と、両 OS の修正の Windows 側は、c-mod-sub-win で該当のディレクトリの `make test` を実行して確かめます。
- `cplat_local_time_get_nanosecond` の mock を変えた後は、`app/cplat` で `make` を実行してから、mock を使う app のテストを実行します。
- 修正した関数の宣言の `@return` と `@retval` を、直した実装に合わせます。
- 実装の修正は、コメントの書き込みとは別のコミットにします。

### 段階 4: 規範の明文化

`app/general/docs/doxygen-comment-guideline.md` に、「判定の基準」の表と同じ要素ごとの必須の記述を追加します。段階 1 の検出の仕組みについても、`make doxy` の警告として出ることを同じ文書に記載します。maintain-doxygen-comment スキルは正本への入口のため、内容を複製しません。

## 作業の順序と進捗の管理

- 段階 1 を先に完成させます。段階 2 と段階 3 は、app ごとに、ファイル数の少ない app から進め、cplat はサブディレクトリごとに分けて最後に行います。
- 進捗は、ヘッダーのファイルごとに、全体管理文書の「反映と検証の記録」の表で管理します。列は、ファイル、突き合わせ (未着手、完了)、書き込み (未着手、完了、不要)、検出の警告 (件数)、確認 (未着手、完了) とします。
- agy の Gemini の利用の枠が尽きた場合は、作業を止め、`agy usage` で回復の日時を確認して記録します。枠の回復の後、表の未完了のファイルから再開します。

## 確認の方法

ファイルを書き換えた app ごとに、次を確かめます。

1. 段階 1 の仕組みで、対象のヘッダーの警告が 0 件であること。
2. その app で `make doxy` を実行し、内容のある `.warn` がないこと。
3. 変更を含む最も狭いディレクトリで `make` を実行し、コンパイルの警告とエラーが増えていないこと。
4. 実装を直した場合は、変更を含む最も狭いディレクトリと、加えたテストのディレクトリで `make test` を実行し、すべて成功すること。
5. 変更したヘッダーとソースに `clang-format --dry-run --Werror` を実行し、差分がないこと。
6. 変更した Markdown に `text_style_jp.py --dry-run` を実行し、問題がないこと。

Windows での `make doxy` の確認は、段階 1 の仕組みの完成時に c-mod-sub-win で 1 回行います。

## 作業の分担

Table: 作業の分担

| 作業 | 担当 |
| --- | --- |
| 段階 1 の検出の仕組み、段階 4 の規範の文書 | agy (`gemini-4-neon-medium`) |
| 段階 2 の読み込みと突き合わせ | agy (`gemini-4-neon-medium`)。判断できない箇所は Fable |
| 実装の修正とテストの追加 | calc、struct-meta、porter は agy (`gemini-4-neon-medium`)、cplat は kiro-cli (`claude-opus-5.5`) |
| 段階 3 のコメントの書き込み | agy (Gemini) |
| Windows の `make doxy` の確認 | c-mod-sub-win |
| 記録の更新、委譲の指示と結果の確認、Git の操作の依頼 | まとめ役 (WSL の Claude Code) |

委譲の指示には、推進計画の 10 項目の制約 (Git の書き込みの禁止、変更してよい範囲、生成物と外部由来の配布物の編集の禁止、make の範囲、mock のヘッダー、text_style、記録の文書の編集の禁止、パターンでの停止の禁止、未決の判断での停止、日本語での報告) を必ず含めます。

## 正本文書への反映

- 要素ごとの必須の記述と、検出の仕組み: `app/general/docs/doxygen-comment-guideline.md`
- 検出の仕組みの使い方と設定: doxyfw の文書 (`framework/doxyfw/docs/` の該当の文書)

## 受入条件

- 対象のすべてのヘッダーで、段階 1 の仕組みの警告が 0 件であること。
- 全公開関数について、宣言の説明と実装の突き合わせが完了し、食い違いが直されていること。実装の側の誤りは、「実装の修正」の表のとおりに直され、加えたテストが成功すること。
- 全公開関数に `@par スレッド セーフ` があること。
- `make doxy` が、公開ヘッダーの説明の欠落を警告として出すこと (欠落を 1 件作って確かめ、確認後に戻す)。Linux と Windows で動くこと。
- `doxygen-comment-guideline.md` に、要素ごとの必須の記述があること。
- 変更した app で、`make doxy`、`make`、clang-format、text_style の確認に新しい指摘がないこと。
