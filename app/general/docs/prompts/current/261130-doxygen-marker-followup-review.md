<!--
生成元: agree-before-implement スキル
文書種別: 作業用の記録 (review)
最終更新日時: 2026-11-30 07:48:37 JST
最終更新エージェント: grok
稼働 OS: Windows
上流文書: `261130-doxygen-marker-followup-overview.md`、`261130-doxygen-marker-followup-design.md`
-->

# 261130 Doxygen マーカー残課題対処 突き合わせ記録

ファイル名: `261130-doxygen-marker-followup-review.md`

この文書は、作業 WBS 4.3 で、前方宣言の Doxygen コメントを実装と突き合わせた結果です。

対象は、前案件のコミット (root `f98cda40`、`app/porter` `7dba478`、`app/cplat` `20efdee1`、`app/cjson` `9fe4f05`。各リポジトリの HEAD) の `HEAD~1` から `HEAD` の差分です。前方宣言のコメントに `@param`、`@return`、`@retval`、単位が純増した関数と、BL-004 の例 (`poll_with_cancel`、`process_shared_event`、`send_once`) を対象にしました。`app/porter` の純増は 0 件です。`send_once` は Linux と Windows の両方を見ました。`process_shared_event` は純増に含まれます。`poll_with_cancel` だけが純増 0 です。`test/` 配下は対象外です。

対象は 173 関数、追加行の合計は 483 です。内訳は root 80、`app/cplat` 88、`app/cjson` 5 です。結果は、一致 169、修正 4、報告 0 です。コメントの修正 3 は `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` です。`process_shared_event` は、作業 4.6 で実装に NULL の確認を追加しました。ほかの関数の本体、シグネチャ、並び順は変えていません。

長さを「バイト数」と書いている箇所は、意味が実装と一致するため、`[byte]` へは書き換えていません。`deadline_remaining` の期限にも単位がありません。この関数は純増の一覧にも BL-004 の例にも無いため、コメントを変えていません。

## 関数ごとの結果

| ファイル | 関数 | 結果 | 内容 |
| --- | --- | --- | --- |
| `app/cjson/prod/libsrc/cjson/integer/cJSON_Integer.c` | `is_plain_integer_token` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cjson/prod/libsrc/cjson/integer/cJSON_Integer.c` | `create_signed_integer` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cjson/prod/libsrc/cjson/integer/cJSON_Integer.c` | `try_get_signed` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cjson/prod/libsrc/cjson/integer/cJSON_Integer.c` | `get_signed_ranged` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cjson/prod/libsrc/cjson/integer/cJSON_Integer.c` | `get_unsigned_ranged` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | `cancel_is_signaled` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | `poll_with_cancel` | 修正 | BL-004 の例として加えた。タグと単位の純増は 0 行である。解除時は errno を ECANCELED にして -2 を返す。戻り値の説明へ解除時の -2 を足した。fds は poll が revents を書くため [in,out] にした。timeout_ms と deadline_ms の説明へ [ms] を足した。本体とシグネチャは変えていない。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | `wait_one_with_deadline` | 修正 | 純増は `@param` が 1 行です (追加 1 行)。timeout_ms と deadline_ms はミリ秒だが、説明に単位がなかった。説明の末尾へ [ms] を足した。方向、NULL の可否、戻り値、概要は実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | `wait_one` | 一致 | 純増は `@param` が 6 行、`@return` が 1 行、単位 [ms] です (追加 7 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | `send_once` | 修正 | 純増は `@param` が 5 行、`@return` が 1 行です (追加 6 行)。概要の「送信可能の競合状態を報告します」は、この実装にない。実装は send を EINTR で再試行し、失敗はソケットの errno、送った長さが len を超えるときは EIO、成功時は sent_out へ書く。概要を「登録済みソケットへ送信を 1 回実行します。」へ合わせた。本体とシグネチャは変えていない。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | `transfer_all` | 一致 | 純増は `@param` が 9 行、`@return` が 1 行、単位 [ms] です (追加 10 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `cancel_is_signaled` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `watch_lock` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `watch_unlock` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `store_internal_error_locked` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `signal_directions_locked` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `enumerate_network_events_locked` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `process_shared_event` | 修正 (実装に NULL の確認を追加) | 純増は `@param` が 1 行です (追加 1 行)。戻り値の 1、0、-1 は実装と一致する。wait_error のコメントは NULL 可のままである。作業 4.6 で、WSA_WAIT_FAILED と WSA_WAIT_EVENT_0 以外の失敗での書き込み 2 か所を `if (wait_error != NULL)` で囲んだ。前方宣言のコメントは変えていない。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `poll_current_state` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `inspect_direction` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `get_deadline_remaining` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行、単位 [ms] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `wait_native_events` | 一致 | 純増は `@param` が 6 行です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `make_read_wait_events` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `make_one_wait_events` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `wait_readable_many` | 一致 | 純増は `@param` が 6 行、`@return` が 1 行、単位 [ms] です (追加 7 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `wait_one_direction_with_deadline` | 一致 | 純増は `@param` が 7 行、`@return` が 1 行、単位 [ms] です (追加 8 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `wait_one_direction` | 一致 | 純増は `@param` が 6 行、`@return` が 1 行、単位 [ms] です (追加 7 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `send_once` | 一致 | 純増は `@param` が 10 行、`@return` が 1 行です (追加 11 行)。概要の送信可能の世代は、write_gen の記録と、WSAEWOULDBLOCK のときの writable の更新と一致する。interrupted_out は NULL 検査がある。detail_out はヘルパーへ渡す。 |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | `transfer_all` | 一致 | 純増は `@param` が 8 行、`@return` が 1 行、単位 [ms] です (追加 9 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/prompt/pinned_prompt.c` | `pinned_prompt_readline_core` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/prompt/prompt.c` | `prompt_readline_core` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `write_to_own_std_stream` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `is_valid_pipe_token` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `generate_pipe_token` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行、単位 [byte] です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `build_pipe_name` | 一致 | 純増は `@param` が 5 行、`@return` が 1 行です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `dispose_pipe_security` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `init_pipe_security` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `cancel_and_close_pipe_channel` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `init_pipe_channel` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `verify_pipe_client_pid` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `pump_output_pipe` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `process_pipe_channel` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `read_quoted_byte` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `emit_constant` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `parse_literal` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `parse_pattern` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `parse_binary` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `trim_line` | 一致 | 純増は `@param` が 4 行、単位 [byte] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | `compile_text` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行、単位 [byte] です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `append_sentence` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `key_of_constant` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `find_argument` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `append_argument` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `append_key_predicate` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `append_category_predicate` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `append_node` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | `append_mixed_notes` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_image.c` | `is_constant_allowed` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_image.c` | `write_node` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `compare_numbers` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `match_pattern` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `is_argument_comparable` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `evaluate_line` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `resolve_category_constant` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `resolve_category_predicates` | 一致 | 純増は `@param` が 6 行、`@return` が 1 行です (追加 7 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `compile_line_patterns` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `apply_image_locked` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `collect_line_warnings` | 一致 | 純増は `@param` が 6 行です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | `refresh_from_source` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `dispose_session` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `parse_guid` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `guid_equal` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `get_trace_event_info` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `get_event_name` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `read_ansi_string_field` | 一致 | 純増は `@param` が 4 行、単位 [byte] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `read_uint32_field` | 一致 | 純増は `@param` が 4 行、単位 [byte] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `extract_event_fields` | 一致 | 純増は `@param` が 5 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `event_record_callback` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `deliver_event` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `trace_thread_proc` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | `close_trace_handle` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `sink_registry_lock` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `base_open_flags` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `sink_points_to_current_file` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `close_file` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `rotate_file` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | `free_sink` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。解放の前にメンバーへ代入するが、呼び出し側はその値を受け取らない。方向は [in] のままとした。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c` | `advance_backoff` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c` | `close_and_backoff_locked` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c` | `try_open_socket_locked` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/tracer.c` | `registry_lock` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/libsrc/cplat/trace/tracer.c` | `registry_unregister_handle` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/cplat/prod/src/cmd/eventlog-register/eventlog-register.c` | `report_status` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_endpoint.c` | `resolve_abstract_name` | 一致 | 純増は 単位 [byte] です (追加 1 行)。名前の上限 107 [byte] は、パス上限 108 から先頭の NUL を除いた長さと一致する。長すぎるときは CPLAT_ERR_INVALID_ARGUMENT、成功時は CPLAT_OK である。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-command-sample/string-catalog-command-sample.c` | `verify_catalog` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `emit_worker_cycle` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `filter_sample_trace_hook` | 一致 | 純増は `@param` が 6 行です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `begin_command_section` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `end_command_section` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `print_context_table` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `print_level_table` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `print_slot_lines` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `command_draft` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `command_load` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `command_apply` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `command_language` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | `command_status` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `count_attributes` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `count_fields` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `find_attribute` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `is_explicit_byte_type` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `field_is_byte_array` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `validate_meta_attributes` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `copy_attributes` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `find_entry` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `build_field` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | `build_one` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/catalog.c` | `max_name_bytes` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/catalog.c` | `create_index` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/catalog.c` | `register_descriptors` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/catalog.c` | `create_from_structs` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/decode.c` | `scalar_from_json` | 一致 | 純増は `@param` が 5 行、`@return` が 1 行、単位 [byte] です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/decode.c` | `element_from_json` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/decode.c` | `field_from_json` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/decode.c` | `struct_from_json` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/encode.c` | `scalar_to_json` | 一致 | 純増は `@param` が 5 行、`@return` が 1 行、単位 [byte] です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/encode.c` | `element_to_json` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/encode.c` | `field_to_json` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/json/encode.c` | `struct_to_json` | 一致 | 純増は `@return` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/meta/index.c` | `find_record` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/meta/index.c` | `reserve_added_descriptor` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/meta/index.c` | `rollback_added_descriptors` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/meta/index.c` | `unregister_descriptor` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `append_path` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `append_field_path` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `append_index_path` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `format_scalar_value` | 一致 | 純増は `@param` が 6 行、単位 [byte] です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `parse_int` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `find_field_by_name` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `parse_signed_integer` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `parse_unsigned_integer` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `patch_scalar` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `patch_element` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `patch_array_field` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `patch_struct` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `path_has_terminal_index` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | `patch_target` | 一致 | 純増は `@param` が 5 行、`@return` が 1 行です (追加 6 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `path_basename` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `header_stem` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行、単位 [byte] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `stem_prefix` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行、単位 [byte] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `header_out_path` | 一致 | 純増は `@param` が 3 行、`@return` が 1 行、単位 [byte] です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `generated_header_include` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。header_out は生成ヘッダーのパス文字列であり、方向は [in] のままとした。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `field_kind_name` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `field_is_declared_array` | 一致 | 純増は `@param` が 1 行、`@return` が 1 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `emit_attributes` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `emit_layout_assertions` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `formatted_fits` | 一致 | 純増は `@param` が 2 行、単位 [byte] です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `report_name_too_long` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `emit_struct` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `emit_catalog_header` | 一致 | 純増は `@param` が 4 行、`@return` が 1 行です (追加 5 行)。header_out は書き出すヘッダーのパス文字列であり、方向は [in] のままとした。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `max_struct_name_bytes` | 一致 | 純増は `@param` が 2 行、`@return` が 1 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `emit_catalog_index_image` | 一致 | 純増は `@param` が 4 行です (追加 4 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | `emit_catalog_source` | 一致 | 純増は `@param` が 5 行です (追加 5 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_main.c` | `print_diagnostic` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `print_builtin_catalog_names` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `ensure_selected` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_dumpjson` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_savebin` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_loadbin` | 一致 | 純増は `@param` が 2 行です (追加 2 行)。target は const sample_target * だが、instance は void * で、fread がその先を書く。コメントの [in,out] は、この書き換えと一致するため変えていない。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_catjson` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_dumpbin` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_catbin` | 一致 | 純増は `@param` が 1 行です (追加 1 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | `cmd_init` | 一致 | 純増は `@param` が 3 行です (追加 3 行)。方向、NULL の可否、単位、戻り値、概要と詳細は、実装と一致する。 |
