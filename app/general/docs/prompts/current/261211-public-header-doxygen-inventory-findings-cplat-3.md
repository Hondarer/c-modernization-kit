# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (cplat 第 3 群)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/cplat/prompt/pinned_prompt.h` | 不備 8 件 (欠落 (形式) 6 件、内容の食い違い 2 件) |
| `prod/include/cplat/prompt/prompt.h` | 不備 4 件 (内容の食い違い 3 件、スレッド セーフの欠落 1 関数。うち要確認 1 件) |
| `prod/include/cplat/regex/regex.h` | 不備 1 件 (内容の食い違い 1 件) |
| `prod/include/cplat/runtime/abort.h` | 不備 1 件 (欠落 (形式) 1 件) |
| `prod/include/cplat/runtime/elevated_process.h` | 不備 4 件 (内容の食い違い 4 件。うち要確認 3 件) |
| `prod/include/cplat/runtime/host.h` | 不備なし |
| `prod/include/cplat/runtime/memory_lock.h` | 不備なし |
| `prod/include/cplat/runtime/module.h` | 不備なし |
| `prod/include/cplat/runtime/process.h` | 不備なし |
| `prod/include/cplat/runtime/process_priority_linux.h` | 不備なし |
| `prod/include/cplat/runtime/process_priority_windows.h` | 不備なし |
| `prod/include/cplat/runtime/shutdown.h` | 不備 2 件 (欠落 (形式) 2 件) |
| `prod/include/cplat/runtime/stack_limit_linux.h` | 不備なし |
| `prod/include/cplat/runtime/sym_loader.h` | 不備 3 件 (欠落 (形式) 2 件、内容の食い違い 1 件。うち要確認 1 件) |
| `prod/include/cplat/service/service.h` | 不備 1 件 (欠落 (形式) 1 件) |
| `prod/include/cplat/session/session.h` | 不備 6 件 (欠落 (形式) 4 件、内容の食い違い 1 件、実装側の誤りの可能性 1 件。うち要確認 2 件) |
| `prod/include/cplat/session/session_id.h` | 不備 2 件 (欠落 (形式) 2 件) |

`make` は実行していません。既存の `app/cplat/doxy_public.warn` から第 3 群の 17 ファイルに該当する警告を数えたところ、計 10 件でした (`pinned_prompt.h` 6 件、`abort.h` 1 件、`shutdown.h` 2 件、`sym_loader.h` 1 件。ほかの 13 ファイルは 0 件)。

なお、契約の食い違い以外の軽微な誤字として、`prod/include/cplat/runtime/process.h:428` (`cplat_process_dispose`) に「失敗を受けて取れる」とあります (正しくは「失敗を受け取れる」)。また、`prod/include/cplat/prompt/pinned_prompt.h:329` (`cplat_pinned_prompt_readline_with_initial_at`) と `prod/include/cplat/prompt/prompt.h:363` (`cplat_prompt_readline_with_initial_at`) に「制御文字 (0x00 から 0x1F、および 0x7F)」とありますが、C 文字列では 0x00 が終端であり実装 (`prod/libsrc/cplat/prompt/prompt_edit.c:245-256`) は 0x01 から 0x1F と 0x7F を検査します (`prompt.h:122` の `cplat_prompt_completions_add` は `0x01〜0x1F、0x7F` と記載)。

## 不備

Table: cplat 第 3 群の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/cplat/prompt/pinned_prompt.h:59-61` | 関数 `cplat_pinned_prompt_completion_set` の `screen`、`user_data` | 内容の食い違い | `@param[in,out] screen` および `@param[in,out] user_data` とありますが、`screen` は不透明ハンドル (`cplat_pinned_prompt *`) であり、コーディング規範 (`app/general/docs/coding-guideline.md:4495-4499`) では常に `[in]` とします (同ヘッダーの他関数も `[in]`)。また `user_data` も関数内ではポインター値を保存するだけです (`prod/libsrc/cplat/prompt/pinned_prompt.c:705-706`)。 | `@param[in] screen` と `@param[in] user_data` に変更します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:77` | 列挙子 `CPLAT_PINNED_PROMPT_CHANNEL_STDOUT` | 欠落 (形式) | 列挙子の Doxygen コメントがありません (`app/cplat/doxy_public.warn` で警告)。 | 後置コメント `/**< 標準出力。 */` を追加します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:78` | 列挙子 `CPLAT_PINNED_PROMPT_CHANNEL_STDERR` | 欠落 (形式) | 列挙子の Doxygen コメントがありません (`app/cplat/doxy_public.warn` で警告)。 | 後置コメント `/**< 標準エラー出力。 */` を追加します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:87` | 列挙子 `CPLAT_PINNED_PROMPT_STATUS_POSITION_TOP` | 欠落 (形式) | 列挙子の Doxygen コメントがありません (`app/cplat/doxy_public.warn` で警告)。 | 後置コメント `/**< 画面上部のステータス領域。 */` を追加します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:88` | 列挙子 `CPLAT_PINNED_PROMPT_STATUS_POSITION_BOTTOM` | 欠落 (形式) | 列挙子の Doxygen コメントがありません (`app/cplat/doxy_public.warn` で警告)。 | 後置コメント `/**< 画面下部のステータス領域。 */` を追加します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:98` | 列挙子 `CPLAT_PINNED_PROMPT_STATUS_ALIGN_LEFT` | 欠落 (形式) | 列挙子の Doxygen コメントがありません (`app/cplat/doxy_public.warn` で警告)。 | 後置コメント `/**< 左寄せ。 */` を追加します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:99` | 列挙子 `CPLAT_PINNED_PROMPT_STATUS_ALIGN_RIGHT` | 欠落 (形式) | 列挙子の Doxygen コメントがありません (`app/cplat/doxy_public.warn` で警告)。 | 後置コメント `/**< 右寄せ。 */` を追加します。 |
| `prod/include/cplat/prompt/pinned_prompt.h:490` | 関数 `cplat_pinned_prompt_stop_input` の `screen` | 内容の食い違い | `@param[in,out] screen` とありますが、`screen` は不透明ハンドル (`cplat_pinned_prompt *`) であり、コーディング規範 (`app/general/docs/coding-guideline.md:4495-4499`) では `_stop` 系も含め常に `[in]` とします (`prod/libsrc/cplat/prompt/pinned_prompt.c:716-724`)。 | `@param[in] screen` に変更します。 |
| `prod/include/cplat/prompt/prompt.h:105-106` | 型 `cplat_prompt_completion_fn` の `completions`、`user_data` | 内容の食い違い (要確認) | `@param[in,out] completions` および `@param[in,out] user_data` とありますが、`completions` は不透明ハンドル (`cplat_prompt_completions *`) であり、コーディング規範 (`app/general/docs/coding-guideline.md:4495-4499`) では `[in]` です。`user_data` も登録時の値をそのまま渡します (`prod/libsrc/cplat/prompt/prompt_edit.c:673`)。コールバック型の方向タグも同規範に合わせて `[in]` に揃えるか確認してください。 | `@param[in] completions` と `@param[in] user_data` に変更します。 |
| `prod/include/cplat/prompt/prompt.h:115-129` | 関数 `cplat_prompt_completions_add` | スレッド セーフの欠落 | `@par スレッド セーフ` の記述がありません。実装 (`prod/libsrc/cplat/prompt/prompt_edit.c:609-662`) はロックを持たず、補完コールバックの呼び出し中に渡された `completions` を直接更新します。 | `@par スレッド セーフ` を追加し、「本関数はスレッド セーフではありません。補完コールバックを呼び出したスレッドから、その呼び出し中だけ使用してください。」と記載します。 |
| `prod/include/cplat/prompt/prompt.h:117` | 関数 `cplat_prompt_completions_add` の `completions` | 内容の食い違い | `@param[in,out] completions` とありますが、`completions` は不透明ハンドル (`cplat_prompt_completions *`) であり、コーディング規範 (`app/general/docs/coding-guideline.md:4495-4499`) では常に `[in]` とします (`prod/libsrc/cplat/prompt/prompt_edit.c:609-662`)。 | `@param[in] completions` に変更します。 |
| `prod/include/cplat/prompt/prompt.h:133-135` | 関数 `cplat_prompt_completion_set` の `prompt`、`user_data` | 内容の食い違い | `@param[in,out] prompt` および `@param[in,out] user_data` とありますが、`prompt` は不透明ハンドル (`cplat_prompt *`) であり、コーディング規範 (`app/general/docs/coding-guideline.md:4495-4499`) では常に `[in]` とします (同ヘッダーの他関数も `[in]`)。`user_data` も関数内ではポインター値を保存するだけです (`prod/libsrc/cplat/prompt/prompt.c:325-326`)。 | `@param[in] prompt` と `@param[in] user_data` に変更します。 |
| `prod/include/cplat/regex/regex.h:129-132` | 関数 `cplat_regex_create` の `@return` | 内容の食い違い | `@return` に `@ref CPLAT_ERR_UNSUPPORTED` を記載していますが、実装 (`prod/libsrc/cplat/regex/regex.cc:602-657`、例外変換 `438-484`) に `CPLAT_ERR_UNSUPPORTED` を返す経路がありません。 | `@return` から `@ref CPLAT_ERR_UNSUPPORTED 、` を削除します。 |
| `prod/include/cplat/runtime/abort.h:57-65` | 型 `cplat_abort_kind` | 欠落 (形式) | コメント内に `@enum cplat_abort_kind` を明示しているため、Doxygen が `typedef` 側の `cplat_abort_kind` を未文書化として警告します (`app/cplat/doxy_public.warn` の `abort.h:65`)。 | `@enum cplat_abort_kind` の行を削除し、宣言直前のコメントとして `typedef enum` に紐づけます。 |
| `prod/include/cplat/runtime/elevated_process.h:87-88` | 関数 `cplat_elevated_process_run_if_needed` の `exit_code_out`、`handled_out` | 内容の食い違い (要確認) | 実装 (`prod/libsrc/cplat/runtime/elevated_process.c:377-380`) では `exit_code_out` または `handled_out` が NULL の場合に `CPLAT_ERR_INVALID_ARGUMENT` を返しますが、各 `@param` に NULL を渡してはならない契約の記載がありません。 | `@param[out] exit_code_out` と `@param[out] handled_out` に「NULL を渡してはなりません。」を追記します。 |
| `prod/include/cplat/runtime/elevated_process.h:119-120` | 関数 `cplat_elevated_process_run_with_result` の `exit_code_out`、`handled_out` | 内容の食い違い (要確認) | 実装 (`prod/libsrc/cplat/runtime/elevated_process.c:674-677`) では `exit_code_out` または `handled_out` が NULL の場合に `CPLAT_ERR_INVALID_ARGUMENT` を返しますが、各 `@param` に NULL を渡してはならない契約の記載がありません。 | `@param[out] exit_code_out` と `@param[out] handled_out` に「NULL を渡してはなりません。」を追記します。 |
| `prod/include/cplat/runtime/elevated_process.h:138-139` | 関数 `cplat_elevated_process_run_with_result` の本文 (`result_message`) | 内容の食い違い | 「Linux では `cplat_elevated_process_run_if_needed()` と同じ判定を行い、`@p result_message` は変更しません」とありますが、実装 (`prod/libsrc/cplat/runtime/elevated_process.c:682-685`) ではプラットフォーム分岐の前に `result_message != NULL && result_message_size > 0` なら `result_message[0] = '\0'` を設定しており、Linux でも空文字列で上書きします。 | 「Linux では `cplat_elevated_process_run_if_needed()` と同じ判定を行います。`@p result_message` が NULL でなく `@p result_message_size` が 1 以上の場合は空文字列を格納します。」のように実装へ合わせます (Linux で変更しない動作が意図であれば実装側の修正要否を判断してください)。 |
| `prod/include/cplat/runtime/elevated_process.h:199-200` | 関数 `cplat_elevated_process_run_piped` の `exit_code_out`、`handled_out` | 内容の食い違い (要確認) | 実装 (`prod/libsrc/cplat/runtime/elevated_process.c:1048-1051`) では `exit_code_out` または `handled_out` が NULL の場合に `CPLAT_ERR_INVALID_ARGUMENT` を返しますが、各 `@param` に NULL を渡してはならない契約の記載がありません。 | `@param[out] exit_code_out` と `@param[out] handled_out` に「NULL を渡してはなりません。」を追記します。 |
| `prod/include/cplat/runtime/shutdown.h:47-56` | 型 `cplat_shutdown_reason` | 欠落 (形式) | コメント内に `@enum cplat_shutdown_reason` を明示しているため、Doxygen が `typedef` 側の `cplat_shutdown_reason` を未文書化として警告します (`app/cplat/doxy_public.warn` の `shutdown.h:56`)。 | `@enum cplat_shutdown_reason` の行を削除します。 |
| `prod/include/cplat/runtime/shutdown.h:59-69` | 型 `cplat_shutdown_code_kind` | 欠落 (形式) | コメント内に `@enum cplat_shutdown_code_kind` を明示しているため、Doxygen が `typedef` 側の `cplat_shutdown_code_kind` を未文書化として警告します (`app/cplat/doxy_public.warn` の `shutdown.h:69`)。 | `@enum cplat_shutdown_code_kind` の行を削除します。 |
| `prod/include/cplat/runtime/sym_loader.h:83-100` | 型 `cplat_sym_loader_reject_reason` | 欠落 (形式) | コメント内に `@enum cplat_sym_loader_reject_reason` を明示しているため、Doxygen が `typedef` 側の `cplat_sym_loader_reject_reason` を未文書化として警告します (`app/cplat/doxy_public.warn` の `sym_loader.h:100`)。 | `@enum cplat_sym_loader_reject_reason` の行を削除します。 |
| `prod/include/cplat/runtime/sym_loader.h:104` | 型 `cplat_sym_loader_entry_impl` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief 移譲先の列と診断の列を保持する非公開の管理構造体です。 */` のように `@brief` を明示します。 |
| `prod/include/cplat/runtime/sym_loader.h:274, 280` | 関数 `cplat_sym_loader_reject_get` の `fobj` と `@retval CPLAT_ERR_INVALID_ARGUMENT` | 内容の食い違い (要確認) | `@retval CPLAT_ERR_INVALID_ARGUMENT` に「添字が範囲外、または出力引数が NULL。」とありますが、実装 (`prod/libsrc/cplat/runtime/sym_loader_resolve.c:267-270`) では `fobj` が NULL の場合も `CPLAT_ERR_INVALID_ARGUMENT` を返します (`@param[in] fobj` にも NULL 不可の記載なし)。 | `@param[in] fobj` に「NULL を渡してはなりません。」を追記し、`@retval CPLAT_ERR_INVALID_ARGUMENT` を「`@p fobj` または出力引数が NULL、あるいは添字が範囲外。」に変更します。 |
| `prod/include/cplat/service/service.h:163` | マクロ `CPLAT_SERVICE_EVENT_FLAG_REMOTE` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief @ref cplat_service_event_info の ` flags ` に設定する、リモートからのセッションを表すフラグ。 */` のように `@brief` を明示するか、後置コメント (`/**< ... */`) に変更します。 |
| `prod/include/cplat/session/session.h:58` | 型 `cplat_session_state` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief セッションの状態。 */` のように `@brief` を明示します。 |
| `prod/include/cplat/session/session.h:72` | 型 `cplat_session_info` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief 列挙したセッションの情報。 */` のように `@brief` を明示します。 |
| `prod/include/cplat/session/session.h:81` | 型 `cplat_session_token_elevation` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief セッションのユーザーのトークンの昇格の指定。 */` のように `@brief` を明示します。 |
| `prod/include/cplat/session/session.h:93` | 型 `cplat_session_process_options` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief セッション上でのプロセスの起動オプション。 */` のように `@brief` を明示します。 |
| `prod/include/cplat/session/session.h:185-186, 220, 250, 279-281` | 関数 `cplat_session_token_open_user`、`cplat_session_token_logon`、`cplat_session_token_from_id`、`cplat_session_process_start` の `session_id` | 内容の食い違い (要確認) | 実装では `session_id` が空または形式不正 (Linux は英数字以外・非 NUL 終端、Windows は 10 進の `uint32_t` 表現でない) の場合も `CPLAT_ERR_INVALID_ARGUMENT` を返しますが (`prod/libsrc/cplat/session/session_linux.c:256, 326, 347, 370`、`prod/libsrc/cplat/session/session_windows.c:279, 314, 356, 391`)、宣言には NULL の条件のみ記載されています。 | 各関数の本文に、`session_id` の内容が空または形式不正の場合も `@ref CPLAT_ERR_INVALID_ARGUMENT` を返す旨を追記します。 |
| `prod/include/cplat/session/session.h:250` | 関数 `cplat_session_token_from_id` の `id->kind` | 実装側の誤りの可能性 (要確認) | Windows 実装 (`prod/libsrc/cplat/session/session_windows.c:356-362`) は `id->kind != CPLAT_ACCOUNT_KIND_USER` の場合に `CPLAT_ERR_INVALID_ARGUMENT` を返しますが、Linux 実装 (`prod/libsrc/cplat/session/session_linux.c:347-359`) は `id == NULL` のみ検査し、`id->kind != CPLAT_ACCOUNT_KIND_USER` でも `CPLAT_ERR_UNSUPPORTED` を返します。また宣言には `id->kind` の条件が記載されていません。 | Linux 実装でも引数検証として `id->kind != CPLAT_ACCOUNT_KIND_USER` を検査して `CPLAT_ERR_INVALID_ARGUMENT` に揃えたうえで宣言へ明記すべきか、あるいは Linux では `CPLAT_ERR_UNSUPPORTED` を返すプラットフォーム差として宣言に記述するかを判断してください。 |
| `prod/include/cplat/session/session_id.h:44` | マクロ `CPLAT_SESSION_ID_TEXT_SIZE` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief セッション識別子の文字列を収める配列の大きさ [byte]。 */` のように `@brief` を明示するか、後置コメント (`/**< ... */`) に変更します。 |
| `prod/include/cplat/session/session_id.h:47` | 型 `cplat_session_id` | 欠落 (形式) | 前置 Doxygen コメント (`/** ... */`) に `@brief` がありません。 | `/** @brief ログイン セッションの識別子。 */` のように `@brief` を明示します。 |
