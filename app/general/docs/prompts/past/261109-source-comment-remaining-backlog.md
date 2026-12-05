<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新エージェント: claude code / セッション ID: session_01KJc53SxAJ1aEypd18coD8r
上流文書: `261109-source-comment-remaining-discussion.md`、`261109-source-comment-remaining-design.md`。削除されている場合があります。
対処元: `../past/261109-source-comment-backlog-followup-backlog.md`
再開手順: agree-before-implement スキルと存在する上流文書を読み、CURRENT と承認範囲を確認してください。この一覧は、実装、Windows の局所検証、CI の確認を終えた時点の残件です。
-->

# 261109 コメント残課題 11 件の対処 残課題一覧

案件名: `source-comment-remaining-20261109`  
整理状態: 整理済み

対処元の残課題 11 件のうち、BL-011、BL-014 から BL-019、BL-021 を対処しました。  
BL-008 は、根拠を確認できた項目だけを対処し、残る 162 項目を引き継ぎます。  
BL-024 と BL-025 は、ユーザーの回答に従って引き継ぎます。  
対処の結果は、[対処元の残課題一覧](../past/261109-source-comment-backlog-followup-backlog.md) の「2026-11-10 の対処結果」に記録しています。

実装と局所検証は Windows の作業ツリーで行いました。  
Linux のビルドとテストは、プッシュ後の CI で確認しました。結果は「CI で確認した対象と結果」に記載しています。  
基準のコミットは、ルートが `7a1abf70`、cplat が `a04a4c16`、porter が `e9549ec8` です。

## 引き継ぐ残課題

Table: 引き継ぐ残課題

| 課題 ID | 引き継ぐ内容 | 状態 |
| --- | --- | --- |
| BL-008 | 理由の根拠を確認できなかった 162 項目 | 対策済み (261120-source-comment-bl003-remaining-57-backlog.md までの連鎖で全件対処。実機確認と原因調査の残件は ../current/261203-past-backlog-inventory-backlog.md の BL-009、BL-013 へ移管済)。それまでの状態: 未対処 (`261113-source-comment-bl029-backlog.md` の BL-002 へ転記) |
| BL-024 | Windows の対話操作を含む実機検証 | 対策済み (261113-source-comment-bl029-backlog.md の BL-003)。それまでの状態: 未対処 (`261113-source-comment-bl029-backlog.md` の BL-003 へ転記) |
| BL-025 | TCP 双方向 N:1 通信の実施要否と実装 | 完了 (実施しない。261113-source-comment-bl029-backlog.md の BL-004 を経て、porter の 261123-porter-remaining-backlog-phase2-backlog.md の BL-001 で 2026-12-01 にユーザーが判断)。それまでの状態: 未対処 (`261113-source-comment-bl029-backlog.md` の BL-004 へ転記) |
| BL-029 | 今回の作業中に見つけた、対象範囲外の規範との差 4 件 | 対応済み (案件 `source-comment-bl029-20261113`) |

## BL-008 確認できない設計理由を推測で補わず引き継ぐ

### 今回の結果

元の 187 項目を、元の列挙順に付けた枝番号 001〜187 で照合しました。  
10 項目は今回の作業で対処し、15 項目は現行の実装で元報告の問題を確認しませんでした。  
残る 162 項目 (app/cplat の 116 項目と、それ以外の 46 項目) は、理由の根拠を確認できていないため引き継ぎます。

対処した 10 項目は、次のとおりです。

- 001: `calcbase_subtract` の減算を、加算の呼び出し経路を維持したまま修正しました (BL-021 と一体)。
- 023〜027: `cplat_fclose`、`cplat_fflush`、`cplat_fwrite`、`cplat_setenv`、`cplat_unsetenv` の、errno が 0 の場合に EIO へ補完する理由を記載しました。
- 147: porter の `payload_len` のオフセットに、ワイヤ レイアウトを根拠とする名前を付けました (BL-019 と一体)。
- 174、176、178: struct-meta の `print.c` の、理由を問われていた書き込みを削除しました (BL-014 と一体)。

現行で解消していた 15 項目は、035、050、109、119、122、125、126、127、130、133 (app/cplat) と、144、162、164、165、171 (app/cplat 以外) です。  
165 は、報告された Sleep (1000) が現存せず、停止状態を照会する 50U の間隔へ変更されていました。  
171 は、破棄経路の差は残りますが、自動破棄の既存の根拠を確認できたため、解消していたと分類しました。  
枝番号ごとの分類は、対処元の残課題一覧の「2026-11-10 の対処結果」に記載しています。

### 引き継ぐ理由と次回の進め方

根拠を確認できる項目から対処し、確認できない項目は引き継ぐというユーザーの回答 (検討用 Markdown の Q-003) に従いました。  
推測の理由をコメントへ追加すると、将来の保守者がそれを契約や OS の仕様として扱うおそれがあります。  
数値に名前を付けたことや、実装が移動したことだけでは、値の選定理由や失敗を処理しない理由まで確認できたとは扱っていません。  
たとえば 036 は、未設定の行位置 9999 に `PINNED_PROMPT_ROW_UNSET` の名前を付けましたが、値の選定理由は未確認のままです。

次回は、対象関数の契約、仕様、実装上の依存関係を照合し、確認できなければ設計者へ理由または変更方針を確認します。  
各行の「確認した事実と未確認点」が、次に確認する事項です。

### app/cplat の 116 項目

パスは app/cplat からの相対パスです。  
「基準時点の対象と位置」は基準のコミットでの位置、「作業後の位置」は今回の変更後の位置です。

Table: BL-008 で引き継ぐ app/cplat の 116 項目

| 枝番号 | 報告時のパスと行 | 基準時点の対象と位置 | 作業後の位置 | 確認した事実と未確認点 |
| --- | --- | --- | --- | --- |
| 006 | `prod/include/cplat/base/compiler.h:89` | `COMPILER_GCC の処理系判定 (関数外)` (`prod/include/cplat/base/compiler.h:89`) | `prod/include/cplat/base/compiler.h:89` | `prod/include/cplat/base/compiler.h:89` では、`__GNUC__` と `!defined(__clang__)` の併用が残る。Clang を GCC 判定から除外する選択理由は要確認。 |
| 007 | `prod/include/cplat/base/dll_exports.h:120` | `CPLAT_DLL_EXPORT の前処理分岐 (関数外)` (`prod/include/cplat/base/dll_exports.h:120`) | `prod/include/cplat/base/dll_exports.h:120` | `prod/include/cplat/base/dll_exports.h:120` では、`__INTELLISENSE__` の分岐で CPLAT_DLL_EXPORT が空定義になる。IntelliSense でエクスポート修飾を空にする理由は要確認。 |
| 008 | `prod/include/cplat/crt/path.h:106` | `CPLAT_PATH_CONCAT_COUNT (関数外)` (`prod/include/cplat/crt/path.h:106`) | `prod/include/cplat/crt/path.h:106` | `prod/include/cplat/crt/path.h:106` では、可変長マクロの引数数列が 16 から 1 のままである。断片数の上限を 16 とした選定理由は要確認。 |
| 009 | `prod/include/cplat/test/syslog_test.h:69` | `cplat_syslog_test_fd_write` (`prod/libsrc/cplat/test/syslog_test.c:20`) | `prod/libsrc/cplat/test/syslog_test.c:20` | `prod/libsrc/cplat/test/syslog_test.c:20` では、実体がヘッダーから .c へ移り、write の戻り値を (void) で破棄している。write の失敗を返却結果に反映しない理由は要確認であり、BL-018 は同じ関数の FD 変換を変更するが、理由は引き継ぐ (仕様:102、111、275)。 |
| 010 | `prod/include/cplat/trace/eventlog.h:7` | `inttypes.h の include (関数外)` (`prod/include/cplat/trace/eventlog.h:7`) | `prod/include/cplat/trace/eventlog.h:7` | `prod/include/cplat/trace/eventlog.h:7` では、inttypes.h の include が残る。int64_t の取り込みに inttypes.h を選ぶ理由は要確認。 |
| 011 | `prod/include/cplat/trace/tracer.h:74` | `inttypes.h の include (関数外)` (`prod/include/cplat/trace/tracer.h:74`) | `prod/include/cplat/trace/tracer.h:74` | `prod/include/cplat/trace/tracer.h:74` では、int64_t の用途コメントはあるが inttypes.h を選ぶ説明はない。int64_t の取り込みに inttypes.h を選ぶ理由は要確認。 |
| 012 | `prod/include_internal/cplat/base/error_message_internal.h:6` | `ファイル Doxygen (関数外)` (`prod/include_internal/cplat/base/error_message_internal.h:6`) | `prod/include_internal/cplat/base/error_message_internal.h:6` | `prod/include_internal/cplat/base/error_message_internal.h:6` では、@hideincludedbygraph が残り、非表示にする理由のコメントはない。このヘッダーで include 元グラフを非表示にする理由は要確認。 |
| 013 | `prod/libsrc/cplat/argparser/argparser.c:31` | `ARGPARSER_USAGE_DESC_COLUMN (関数外)` (`prod/libsrc/cplat/argparser/argparser.c:31`) | `prod/libsrc/cplat/argparser/argparser.c:31` | `prod/libsrc/cplat/argparser/argparser.c:31` では、直上コメントは列の用途を説明するが、28 の算出方法は述べていない。表示開始列 28 の算出根拠は要確認。 |
| 014 | `prod/libsrc/cplat/argparser/argparser.c:34` | `ARGPARSER_ERROR_MESSAGE_BYTES (関数外)` (`prod/libsrc/cplat/argparser/argparser.c:34`) | `prod/libsrc/cplat/argparser/argparser.c:34` | `prod/libsrc/cplat/argparser/argparser.c:34` では、直上コメントはバッファーの用途を説明するが、512 の算出方法は述べていない。メッセージ容量 512 [byte] の算出根拠は要確認。 |
| 015 | `prod/libsrc/cplat/base/error.c:887` | `cplat_internal_error_report_gai_error` (`prod/libsrc/cplat/base/error.c:883、885、889`) | `prod/libsrc/cplat/base/error.c:883` | `prod/libsrc/cplat/base/error.c:883、885、889` では、`else if (error_cause_from_gai_error(error_code) == CPLAT_CAUSE_NOT_FOUND)` が残る。NOT_FOUND 以外の GAI 要因を UNKNOWN にまとめる選択理由は要確認。 |
| 016 | `prod/libsrc/cplat/clock/clock.c:104` | `clock_utc_offset_minutes` (`prod/libsrc/cplat/clock/clock.c:106、114、116`) | `prod/libsrc/cplat/clock/clock.c:106` | `prod/libsrc/cplat/clock/clock.c:106、114、116` では、日をまたぐ計算の説明はあるが、tm_gmtoff を採用しない理由はない。tm_gmtoff を使わず通算日から計算する理由は要確認。 |
| 017 | `prod/libsrc/cplat/clock/clock.c:119` | `clock_utc_offset_minutes` (`prod/libsrc/cplat/clock/clock.c:121`) | `prod/libsrc/cplat/clock/clock.c:121` | `prod/libsrc/cplat/clock/clock.c:121` では、delta_seconds / 60 が残り、丸め方向の説明はない。秒差を 60 で割る際の 0 方向への切り捨ての意図は要確認。 |
| 018 | `prod/libsrc/cplat/clock/clock.c:123` | `clock_format_iso8601_utc_from_tm` (`prod/libsrc/cplat/clock/clock.c:125、130、138、141`) | `prod/libsrc/cplat/clock/clock.c:125` | `prod/libsrc/cplat/clock/clock.c:125、130、138、141` では、0 / -1 の意味は直上に記載されているが、共通結果コードの対象外理由はない。私有書式化関数を共通結果コードの対象外とする理由は要確認。 |
| 019 | `prod/libsrc/cplat/clock/clock.c:143` | `clock_format_iso8601_local_from_tm` (`prod/libsrc/cplat/clock/clock.c:145、155、177、180`) | `prod/libsrc/cplat/clock/clock.c:145` | `prod/libsrc/cplat/clock/clock.c:145、155、177、180` では、0 / -1 の意味は直上に記載されているが、共通結果コードの対象外理由はない。私有書式化関数を共通結果コードの対象外とする理由は要確認。 |
| 020 | `prod/libsrc/cplat/console/console.c:101` | `reopen_crt_std_fd` (`prod/libsrc/cplat/console/console.c:101`) | `prod/libsrc/cplat/console/console.c:101` | `prod/libsrc/cplat/console/console.c:101` では、`if (new_fd != expected_fd)` が残る。想定外の FD をログ出力だけで受理する理由は要確認。 |
| 021 | `prod/libsrc/cplat/console/console.c:663` | `cplat_console_attach_parent` (`prod/libsrc/cplat/console/console.c:663`) | `prod/libsrc/cplat/console/console.c:667` | `prod/libsrc/cplat/console/console.c:663` では、既存コメントは症状と cplat_console_write の使用方針を述べ、根本原因は述べていない。再接続後の FILE 経由出力拒否についての OS / CRT レベルの根本原因は要確認。 |
| 022 | `prod/libsrc/cplat/console/console.c:681` | `cplat_console_attach_parent` (`prod/libsrc/cplat/console/console.c:682`) | `prod/libsrc/cplat/console/console.c:686` | `prod/libsrc/cplat/console/console.c:682` では、stdin の reopen 後に setvbuf がなく、stdout / stderr にはある。標準入力の再接続後に setvbuf を呼ばない理由は要確認。 |
| 028 | `prod/libsrc/cplat/crt/sys_stat.c:122` | `path_root_prefix_len` (`prod/libsrc/cplat/crt/sys_stat.c:122`) | `prod/libsrc/cplat/crt/sys_stat.c:122` | `prod/libsrc/cplat/crt/sys_stat.c:122` では、先頭の 2 セパレーターからサーバー名を走査する実装が残る。UNC 接頭辞の検査でデバイス名前空間を考慮しない理由は要確認。 |
| 029 | `prod/libsrc/cplat/crt/sys_stat.c:309` | `cplat_mkdir` (`prod/libsrc/cplat/crt/sys_stat.c:305`) | `prod/libsrc/cplat/crt/sys_stat.c:305` | `prod/libsrc/cplat/crt/sys_stat.c:305` では、`result = mkdir(path, 0755);` が残る。mkdir のパーミッションを 0755 に固定する理由は要確認。 |
| 030 | `prod/libsrc/cplat/crypto/crypto_linux.c:281` | `cplat_passphrase_to_key` (`prod/libsrc/cplat/crypto/crypto_linux.c:291、297、300`) | `prod/libsrc/cplat/crypto/crypto_linux.c:291` | `prod/libsrc/cplat/crypto/crypto_linux.c:291、297、300` では、pass_data を空文字列に置き換えて EVP_DigestUpdate へ渡している。長さ 0 の NULL 入力を空文字列へ置き換える必要性は要確認。 |
| 031 | `prod/libsrc/cplat/crypto/crypto_windows.c:232` | `cplat_passphrase_to_key` (`prod/libsrc/cplat/crypto/crypto_windows.c:258、265、266、282`) | `prod/libsrc/cplat/crypto/crypto_windows.c:258` | `prod/libsrc/cplat/crypto/crypto_windows.c:258、265、266、282` では、data を empty に置き換え、data_len = 0UL で BCryptHashData へ渡している。長さ 0 の NULL 入力を非 NULL バッファーへ置き換える必要性は要確認。 |
| 032 | `prod/libsrc/cplat/crypto/crypto_windows.c:61、68、114、245、253、260、113、252、259` | `bcrypt_aes_gcm` (`prod/libsrc/cplat/crypto/crypto_windows.c:79、86、131、132`)、`cplat_passphrase_to_key` (`prod/libsrc/cplat/crypto/crypto_windows.c:278、285、286、292、293`) | `prod/libsrc/cplat/crypto/crypto_windows.c:79`、`prod/libsrc/cplat/crypto/crypto_windows.c:278` | `prod/libsrc/cplat/crypto/crypto_windows.c:79、86、131、132、278、285、286、292、293` では、報告された各 BCryptCloseAlgorithmProvider / BCryptDestroyKey / BCryptDestroyHash の戻り値は現在も検査していない。BCrypt の各解放処理の失敗を結果へ反映しない理由は要確認。 |
| 033 | `prod/libsrc/cplat/locale/ui_language_tag.c:166` | `cplat_internal_ui_language_normalize` (`prod/libsrc/cplat/locale/ui_language_tag.c:166`) | `prod/libsrc/cplat/locale/ui_language_tag.c:166` | `prod/libsrc/cplat/locale/ui_language_tag.c:166` では、使用可能な tag_out を空にして引数エラーを返す分岐が残る。不正引数の場合に使用可能な出力先を空にする理由は要確認。 |
| 034 | `prod/libsrc/cplat/net/endpoint_linux.c:65` | `cplat_ipv4_resolve` (`prod/libsrc/cplat/net/endpoint_linux.c:65`) | `prod/libsrc/cplat/net/endpoint_linux.c:65` | `prod/libsrc/cplat/net/endpoint_linux.c:65` では、`hints.ai_socktype = SOCK_DGRAM;` が残る。IPv4 名前解決の socktype に SOCK_DGRAM を選ぶ理由は要確認。 |
| 036 | `prod/libsrc/cplat/prompt/pinned_prompt.c:1096` | `cplat_pinned_prompt_create` (`prod/libsrc/cplat/prompt/pinned_prompt.c:1096`) | `prod/libsrc/cplat/prompt/pinned_prompt.c:1098` | `prod/libsrc/cplat/prompt/pinned_prompt.c:1096` では、prev_main_bottom_row = 9999 が残り、114 行のコメントも未設定という意味だけを説明する。未設定行位置として 9999 を選ぶ根拠は要確認であり、BL-019 は同じ 9999 に名前を付けるが、選定理由は引き継ぐ (仕様:103、111、302)。 |
| 037 | `prod/libsrc/cplat/prompt/pinned_prompt.c:178` | `pinned_prompt_set_prompt` (`prod/libsrc/cplat/prompt/pinned_prompt.c:183、194`) | `prod/libsrc/cplat/prompt/pinned_prompt.c:185` | `prod/libsrc/cplat/prompt/pinned_prompt.c:183、194` では、pinned_prompt_set_prompt が成功 0 / メモリ不足 -1 を返す説明を持つが、共通結果コードの対象外理由はない。内部関数の成否を 0 / -1 で返す選択理由は要確認。 |
| 038 | `prod/libsrc/cplat/prompt/pinned_prompt.c:240` | `pinned_prompt_render_separator` (`prod/libsrc/cplat/prompt/pinned_prompt.c:241`)、`pinned_prompt_render_status_line` (`prod/libsrc/cplat/prompt/pinned_prompt.c:268`) | `prod/libsrc/cplat/prompt/pinned_prompt.c:243`、`prod/libsrc/cplat/prompt/pinned_prompt.c:270` | `prod/libsrc/cplat/prompt/pinned_prompt.c:241、268` では、separator_width と line_width がともに screen->cols - 1 である。区切り線とステータス行を端末幅より 1 列短くする理由は要確認。 |
| 039 | `prod/libsrc/cplat/prompt/pinned_prompt.c:729` | `pinned_prompt_find_or_create_history_ctx` (`prod/libsrc/cplat/prompt/pinned_prompt.c:729`) | `prod/libsrc/cplat/prompt/pinned_prompt.c:731` | `prod/libsrc/cplat/prompt/pinned_prompt.c:729` では、`new_cap = 4U;` が残る。履歴配列の初期容量 4U の選定理由は要確認。 |
| 040 | `prod/libsrc/cplat/prompt/pinned_prompt.c:964` | `pinned_prompt_format_prompt` (`prod/libsrc/cplat/prompt/pinned_prompt.c:964`) | `prod/libsrc/cplat/prompt/pinned_prompt.c:966` | `prod/libsrc/cplat/prompt/pinned_prompt.c:964` では、`screen->fmt_cap = 256U;` が残る。書式化バッファーの初期容量 256U の選定理由は要確認。 |
| 041 | `prod/libsrc/cplat/runtime/abort.c:124` | `cplat_abort_at` (`prod/libsrc/cplat/runtime/abort.c:124`) | `prod/libsrc/cplat/runtime/abort.c:124` | `prod/libsrc/cplat/runtime/abort.c:124` では、`cplat_sleep_ms(1000);` が残る。異常終了待ちの待機間隔 1000 [ms] の選定根拠は要確認。 |
| 042 | `prod/libsrc/cplat/runtime/elevated_process.c:1114` | `cplat_elevated_process_run_piped` (`prod/libsrc/cplat/runtime/elevated_process.c:1114`) | `prod/libsrc/cplat/runtime/elevated_process.c:1114` | `prod/libsrc/cplat/runtime/elevated_process.c:1114` では、1114〜1118 行に制約の説明と DuplicateHandle の see: があるが、元報告が問う 2 制約を裏付ける記述まではリポジトリ内で確認できない。runas のハンドル継承制約と整合性レベルをまたぐ PROCESS_DUP_HANDLE の根拠は要確認。 |
| 043 | `prod/libsrc/cplat/runtime/elevated_process.c:1348` | `cplat_elevated_process_attach_output_pipes` (`prod/libsrc/cplat/runtime/elevated_process.c:1349`) | `prod/libsrc/cplat/runtime/elevated_process.c:1349` | `prod/libsrc/cplat/runtime/elevated_process.c:1349` では、1348 行は無バッファー化の目的を説明するが、直後の setvbuf 失敗を無視する理由は述べていない。setvbuf の失敗を無視する理由は要確認。 |
| 044 | `prod/libsrc/cplat/runtime/elevated_process.c:249` | `reopen_std_stream` (`prod/libsrc/cplat/runtime/elevated_process.c:249`) | `prod/libsrc/cplat/runtime/elevated_process.c:249` | `prod/libsrc/cplat/runtime/elevated_process.c:249` では、`(void)fflush(stream);` が残る。fflush の失敗を無視する理由は要確認。 |
| 045 | `prod/libsrc/cplat/runtime/elevated_process.c:250` | `reopen_std_stream` (`prod/libsrc/cplat/runtime/elevated_process.c:250`) | `prod/libsrc/cplat/runtime/elevated_process.c:250` | `prod/libsrc/cplat/runtime/elevated_process.c:250` では、`(void)_close(expected_fd);` が残る。標準 FD の _close の失敗を無視する理由は要確認。 |
| 046 | `prod/libsrc/cplat/runtime/elevated_process.c:263` | `reopen_std_stream` (`prod/libsrc/cplat/runtime/elevated_process.c:263`) | `prod/libsrc/cplat/runtime/elevated_process.c:263` | `prod/libsrc/cplat/runtime/elevated_process.c:263` では、`(void)_close(new_fd);` が残る。dup2 失敗後の一時 FD の _close の失敗を無視する理由は要確認。 |
| 047 | `prod/libsrc/cplat/runtime/elevated_process.c:267` | `reopen_std_stream` (`prod/libsrc/cplat/runtime/elevated_process.c:267`) | `prod/libsrc/cplat/runtime/elevated_process.c:267` | `prod/libsrc/cplat/runtime/elevated_process.c:267` では、`(void)_close(new_fd);` が残る。dup2 成功後の一時 FD の _close の失敗を無視する理由は要確認。 |
| 048 | `prod/libsrc/cplat/runtime/elevated_process.c:271` | `reopen_std_stream` (`prod/libsrc/cplat/runtime/elevated_process.c:271`) | `prod/libsrc/cplat/runtime/elevated_process.c:271` | `prod/libsrc/cplat/runtime/elevated_process.c:271` では、`(void)SetStdHandle(std_handle_id, (HANDLE)_get_osfhandle(expected_fd));` が残る。SetStdHandle の失敗を無視して成功を返す理由は要確認。 |
| 049 | `prod/libsrc/cplat/runtime/elevated_process.c:445、745、1097` | `cplat_elevated_process_run_if_needed` (`prod/libsrc/cplat/runtime/elevated_process.c:446`)、`cplat_elevated_process_run_with_result` (`prod/libsrc/cplat/runtime/elevated_process.c:746`)、`cplat_elevated_process_run_piped` (`prod/libsrc/cplat/runtime/elevated_process.c:1098`) | `prod/libsrc/cplat/runtime/elevated_process.c:446`、`prod/libsrc/cplat/runtime/elevated_process.c:746`、`prod/libsrc/cplat/runtime/elevated_process.c:1098` | `prod/libsrc/cplat/runtime/elevated_process.c:446、746、1098` では、3 箇所の説明が残り、79〜83 行の Doxygen に Interactive Services の see: があるが、UAC 制約を裏付ける別の記述は確認できない。セッション 0 と UAC 表示制約を結び付ける根拠は要確認。 |
| 051 | `prod/libsrc/cplat/runtime/host.c:41` | `cplat_host_get_name` (`prod/libsrc/cplat/runtime/host.c:41`) | `prod/libsrc/cplat/runtime/host.c:41` | `prod/libsrc/cplat/runtime/host.c:41` では、41〜43 行に既存の POSIX.1-2008 / ENAMETOOLONG の説明と see: があるが、両者の対応を裏付ける別の記述は確認できない。POSIX.1-2008 と ENAMETOOLONG を結び付ける記述の根拠は要確認。 |
| 052 | `prod/libsrc/cplat/runtime/host.c:64` | `cplat_host_get_name` (`prod/libsrc/cplat/runtime/host.c:62`) | `prod/libsrc/cplat/runtime/host.c:62` | `prod/libsrc/cplat/runtime/host.c:62` では、62〜64 行に既存の 15 文字制限の説明と GetComputerNameExW の see: があるが、Winsock との対応を裏付ける別の記述は確認できない。Winsock の gethostname と NetBIOS の 15 文字制限を結び付ける根拠は要確認。 |
| 053 | `prod/libsrc/cplat/runtime/memory_lock.c:119` | `memory_lock_unlock` (`prod/libsrc/cplat/runtime/memory_lock.c:119`) | `prod/libsrc/cplat/runtime/memory_lock.c:119` | `prod/libsrc/cplat/runtime/memory_lock.c:119` では、`(void)cplat_local_lock_unlock(s_memory_lock_lock);` が残る。内部ロックの unlock の戻り値を破棄する理由は要確認。 |
| 054 | `prod/libsrc/cplat/runtime/memory_lock.c:139` | `prefault_stack_recursive` (`prod/libsrc/cplat/runtime/memory_lock.c:139`) | `prod/libsrc/cplat/runtime/memory_lock.c:139` | `prod/libsrc/cplat/runtime/memory_lock.c:139` では、`stack_page[0] = (unsigned char)remaining;` が残る。再帰呼び出し後に stack_page[0] を再代入する理由は要確認。 |
| 055 | `prod/libsrc/cplat/runtime/memory_lock.c:237` | `prefault_stack` (`prod/libsrc/cplat/runtime/memory_lock.c:237`) | `prod/libsrc/cplat/runtime/memory_lock.c:237` | `prod/libsrc/cplat/runtime/memory_lock.c:237` では、`(void)pthread_attr_destroy(&attr);` が残る。pthread_attr_destroy の戻り値を破棄する理由は要確認。 |
| 056 | `prod/libsrc/cplat/runtime/memory_lock.c:858` | `cplat_memory_lock_self` (`prod/libsrc/cplat/runtime/memory_lock.c:858`) | `prod/libsrc/cplat/runtime/memory_lock.c:858` | `prod/libsrc/cplat/runtime/memory_lock.c:858` では、`(void)convert_flags_to_mlockall_flags(options->flags, &native_flags);` が残る。convert_flags_to_mlockall_flags の戻り値を破棄する理由は要確認。 |
| 057 | `prod/libsrc/cplat/runtime/memory_lock.c:87` | `init_memory_lock_lock` (`prod/libsrc/cplat/runtime/memory_lock.c:87`) | `prod/libsrc/cplat/runtime/memory_lock.c:87` | `prod/libsrc/cplat/runtime/memory_lock.c:87` では、`(void)cplat_local_lock_create(&s_memory_lock_lock);` が残る。初期化時の cplat_local_lock_create の戻り値を破棄する理由は要確認。 |
| 058 | `prod/libsrc/cplat/runtime/module.c:165` | `get_self_path_w` (`prod/libsrc/cplat/runtime/module.c:165`) | `prod/libsrc/cplat/runtime/module.c:172` | `prod/libsrc/cplat/runtime/module.c:165` では、直前の 163〜164 行で容量を検査するが、cplat_wcscpy の戻り値を捨てる理由は記載されていない。容量検査後の cplat_wcscpy の戻り値を破棄する理由は要確認。 |
| 059 | `prod/libsrc/cplat/runtime/module.c:278` | `cplat_module_get_basename` (`prod/libsrc/cplat/runtime/module.c:278`) | `prod/libsrc/cplat/runtime/module.c:293` | `prod/libsrc/cplat/runtime/module.c:278` では、`char path_buf[4096];` が残る。パス容量として PLATFORM_PATH_MAX ではなく 4096 を選ぶ理由は要確認。 |
| 060 | `prod/libsrc/cplat/runtime/process_priority_linux.c:195` | `sched_setattr_call` (`prod/libsrc/cplat/runtime/process_priority_linux.c:199`)、`sched_getattr_call` (`prod/libsrc/cplat/runtime/process_priority_linux.c:215`) | `prod/libsrc/cplat/runtime/process_priority_linux.c:199`、`prod/libsrc/cplat/runtime/process_priority_linux.c:215` | `prod/libsrc/cplat/runtime/process_priority_linux.c:199、215` では、sched_setattr_call / sched_getattr_call で syscall の直接呼び出しが残る。sched_setattr / sched_getattr を syscall で呼ぶ選択理由は要確認。 |
| 061 | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:1301` | `string_catalog_filter_compile_record` (`prod/libsrc/cplat/string_catalog/filter/filter_compile.c:1345、1347`) | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:1345` | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:1345、1347` では、state_storage の実体と、そのアドレスを state へ格納する処理が残る。ローカルの compiler 実体をポインター経由で操作する理由は要確認。 |
| 062 | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:923` | `parse_operator` (`prod/libsrc/cplat/string_catalog/filter/filter_compile.c:949、953、955〜964`) | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:949` | `prod/libsrc/cplat/string_catalog/filter/filter_compile.c:949、953、955〜964` では、operator_word の pad と各要素の 0U 初期化が残るが、ここには理由の説明がない。operator_word の pad と各 0U 初期化の理由は要確認。 |
| 063 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:313` | `append_constant` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:313`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:313` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:313` では、39〜40 行に最大表記容量の式はあるが、313 行で変換結果を無視する理由は明記されていない。定数表記の変換結果を破棄する理由は要確認。 |
| 064 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:430` | `append_argument` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:430`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:430` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:430` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, instruction->operand,` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 065 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:477` | `append_argument` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:477`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:477` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:477` では、`(void)snprintf(text, sizeof(text), "{%u} ", (unsigned int)instruction->argument);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 066 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:483` | `append_argument` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:483`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:483` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:483` では、`(void)snprintf(text, sizeof(text), "{%u}", (unsigned int)instruction->argument);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 067 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:516` | `append_subject` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:516`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:516` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:516` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, instruction->operand,` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 068 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:540` | `append_constants` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:540`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:540` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:540` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, offset, &constant);` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 069 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:611` | `is_category_matched` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:611`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:611` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:611` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, offset, &constant);` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 070 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:613` | `is_category_matched` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:613`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:613` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:613` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, constant.next_offset,` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 071 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:622` | `is_category_matched` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:622`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:622` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:622` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, offset, &constant);` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 072 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:773` | `append_predicate` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:773`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:773` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:773` では、HAS 分岐で append_subject の返却オフセットを破棄する処理が残る。HAS の主語出力で返却オフセットを破棄する理由は要確認。 |
| 073 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:783` | `append_predicate` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:783`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:783` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:783` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, offset, &constant);` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 074 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:786` | `append_predicate` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:786`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:786` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:786` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, constant.next_offset,` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 075 | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:971` | `append_mixed_notes` (`prod/libsrc/cplat/string_catalog/filter/filter_describe.c:971`) | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:971` | `prod/libsrc/cplat/string_catalog/filter/filter_describe.c:971` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, instruction.operand,` が残るが、`prod/libsrc/cplat/string_catalog/filter/filter.h:315` の検証済みレコードという前提は、ここで戻り値を破棄する理由まで明記していない。定数読み取りの戻り値を破棄する理由は要確認。 |
| 076 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1053` | `write_predicate` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:1053`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1053` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1053` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, offset, &constant);` が残る。定数読み取りの戻り値を破棄する理由は要確認。 |
| 077 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1059` | `write_predicate` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:1059`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1059` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1059` では、`(void)snprintf(buffer, sizeof(buffer), "arg[%u]", (unsigned int)instruction->argument);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 078 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1095` | `write_predicate` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:1095`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1095` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:1095` では、`(void)string_catalog_filter_read_constant(context->constants, context->constant_size, offset, &constant);` が残る。定数読み取りの戻り値を破棄する理由は要確認。 |
| 079 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:884` | `writer_append_escaped_byte` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:898、903、905`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:898` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:898、903、905` では、0x20 未満と 0x7F はエスケープするが、0x80 以上は else でそのまま 1 [byte] 出力する。0x80 以上のバイトをエスケープしない理由は要確認。 |
| 080 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:900` | `writer_append_escaped_byte` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:900`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:900` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:900` では、`(void)snprintf(buffer, sizeof(buffer), "\\x%02X", (unsigned int)byte);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 081 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:919` | `write_constant` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:919`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:919` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:919` では、`(void)snprintf(buffer, sizeof(buffer), "0x%" PRIX64, constant->magnitude);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 082 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:923` | `write_constant` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:923`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:923` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:923` では、`(void)snprintf(buffer, sizeof(buffer), "-%" PRIu64, constant->magnitude);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 083 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:927` | `write_constant` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:927`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:927` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:927` では、`(void)snprintf(buffer, sizeof(buffer), "%" PRIu64, constant->magnitude);` が残る。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 084 | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:937` | `write_constant` (`prod/libsrc/cplat/string_catalog/filter/filter_image.c:937`) | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:937` | `prod/libsrc/cplat/string_catalog/filter/filter_image.c:937` では、934 行は倍精度の往復に必要な桁数を述べるが、snprintf の失敗を無視する理由は述べていない。書式化の戻り値を破棄する理由と作業バッファーの十分性は要確認。 |
| 085 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1720` | `apply_image_locked` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1720`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1723` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1720` では、`(void)cplat_local_rwlock_unlock_exclusive(slot->plane_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 086 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1754` | `cplat_string_catalog_filter_slot_apply` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1754`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1757` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1754` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 087 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1951` | `cplat_string_catalog_filter_slot_check` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1951`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1954` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:1951` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 088 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2024` | `refresh_from_source` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2024`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2027` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2024` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 089 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2045` | `refresh_from_source` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2045`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2048` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2045` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 090 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2080` | `refresh_from_source` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2080`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2083` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2080` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 091 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2106` | `refresh_from_source` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2106`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2109` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2106` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 092 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2182` | `cplat_string_catalog_filter_slot_get_source_status` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2182`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2185` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2182` では、`(void)cplat_local_lock_unlock(slot->apply_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 093 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2214` | `cplat_string_catalog_filter_slot_snapshot` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2214`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2217` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2214` では、`(void)cplat_local_rwlock_unlock_shared(slot->plane_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 094 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2248` | `cplat_string_catalog_filter_slot_get_line_error` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2248`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2251` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2248` では、`(void)cplat_local_rwlock_unlock_shared(slot->plane_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 095 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2278` | `cplat_string_catalog_filter_slot_test` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2278`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2281` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2278` では、`(void)cplat_local_rwlock_unlock_shared(slot->plane_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 096 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2348` | `cplat_string_catalog_filter_slot_describe_line` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2348`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2351` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2348` では、`(void)cplat_local_rwlock_unlock_shared(slot->plane_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 097 | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2461` | `cplat_string_catalog_filter_slot_vformat` (`prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2461`) | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2472` | `prod/libsrc/cplat/string_catalog/filter/filter_slot.c:2461` では、`(void)cplat_local_rwlock_unlock_shared(slot->plane_lock);` が残る。取得済みロックの解放結果を無視する理由は要確認。 |
| 098 | `prod/libsrc/cplat/sync/sync_descriptor.c:53` | `cplat_internal_interprocess_sync_descriptor_export` (`prod/libsrc/cplat/sync/sync_descriptor.c:54`) | `prod/libsrc/cplat/sync/sync_descriptor.c:54` | `prod/libsrc/cplat/sync/sync_descriptor.c:54` では、8 [byte] を 0 にする実装と予約領域という説明はあるが、拡張用途の記載はない。offset 12-19 の予約領域で想定する将来拡張は要確認。 |
| 099 | `prod/libsrc/cplat/sync/sync_windows.c:135` | `app_lock_open_identity` (`prod/libsrc/cplat/sync/sync_windows.c:136`) | `prod/libsrc/cplat/sync/sync_windows.c:136` | `prod/libsrc/cplat/sync/sync_windows.c:136` では、`handle = CreateFileU(identity, GENERIC_READ \| GENERIC_WRITE, FILE_SHARE_READ \| FILE_SHARE_WRITE \| FILE_SHARE_DELETE,` が残る。同期用ファイルで削除・名前変更の共有を許す理由は要確認。 |
| 100 | `prod/libsrc/cplat/sync/sync_windows.c:22` | `INTERPROCESS_SYNC_RANGE_LOW / HIGH (関数外)` (`prod/libsrc/cplat/sync/sync_windows.c:22、23`) | `prod/libsrc/cplat/sync/sync_windows.c:22` | `prod/libsrc/cplat/sync/sync_windows.c:22、23` では、LOW = 1U / HIGH = 0U が残り、選定理由のコメントはない。先頭 1 [byte] をロック領域とする選定理由は要確認。 |
| 101 | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:226` | `read_uint32_field` (`prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:226〜228`) | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:226` | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:226〜228` では、uint32 の 4 バイトをシフトとビット OR で組み立てる式が残る。UserData の uint32 をバイト単位で組み立てる選択理由は要確認。 |
| 102 | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:291` | `extract_event_fields` (`prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:290`) | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:290` | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:290` では、`if ((prop->Flags & PropertyStruct) != 0)` が残る。PropertyStruct で消費バイト数を進めず読み飛ばす理由は要確認。 |
| 103 | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:402` | `event_record_callback` (`prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:402〜408`) | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:402` | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:402〜408` では、`if (payload_process_id != 0U)` が残る。payload の ProcessId が 0 のときヘッダー値へ代替する理由は要確認。 |
| 104 | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:643` | `cplat_etw_session_stop` (`prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:643、647`) | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:643` | `prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c:643、647` では、残イベントを処理して戻るという既存コメントは残るが、対応を裏付ける根拠記載は確認できない。フラッシュと ProcessTrace の終了を結び付ける根拠は要確認。 |
| 105 | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:149` | `map_level` (`prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:149〜150`) | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:149` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:149〜150` では、`*category = 0;` が残る。範囲外レベルの category と event_id を 0 とする理由は要確認。 |
| 106 | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:203` | `init_executable_path_cache` (`prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:203〜207`) | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:203` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:203〜207` では、`for (p = path; *p != '\0'; p++)` が残る。実行ファイルの区切りを / からバックスラッシュへ戻す理由は要確認。 |
| 107 | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:292` | `format_identifier_string` (`prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:292`) | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:292` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:292` では、`return 0;` が残る。識別子の書式化失敗を識別子なしと同じ 0 で返す理由は要確認。 |
| 108 | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:548` | `cplat_eventlog_register_source` (`prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:548`) | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:548` | `prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c:548` では、LoadLibraryEx で読むため区切りを変換する既存コメントが残るが、その OS 仕様を裏付ける根拠記載は確認できない。Event Log サービスが LoadLibraryEx で読むという説明の根拠は要確認。 |
| 110 | `prod/libsrc/cplat/trace/backends/file/trace_file.c:447` | `close_file` (`prod/libsrc/cplat/trace/backends/file/trace_file.c:453`) | `prod/libsrc/cplat/trace/backends/file/trace_file.c:453` | `prod/libsrc/cplat/trace/backends/file/trace_file.c:453` では、`(void)cplat_file_close(&p->file, NULL);` が残る。cplat_file_close の失敗を無視する理由は要確認。 |
| 111 | `prod/libsrc/cplat/trace/tracer.c:1524` | `cplat_tracer_write_at` (`prod/libsrc/cplat/trace/tracer.c:1525`) | `prod/libsrc/cplat/trace/tracer.c:1525` | `prod/libsrc/cplat/trace/tracer.c:1525` では、`if (has_output_target(handle, level) == 0 && timestamp == NULL)` が残る。出力先なしでも明示 timestamp があれば出力処理を続ける理由は要確認。 |
| 112 | `prod/libsrc/cplat/trace/tracer.c:1566` | `cplat_tracer_vwritef_at` (`prod/libsrc/cplat/trace/tracer.c:1567`) | `prod/libsrc/cplat/trace/tracer.c:1567` | `prod/libsrc/cplat/trace/tracer.c:1567` では、`if (has_output_target(handle, level) == 0 && timestamp == NULL)` が残る。出力先なしでも明示 timestamp があれば出力処理を続ける理由は要確認。 |
| 113 | `prod/libsrc/cplat/trace/tracer.c:1762` | `cplat_tracer_write_hex_at` (`prod/libsrc/cplat/trace/tracer.c:1763`) | `prod/libsrc/cplat/trace/tracer.c:1763` | `prod/libsrc/cplat/trace/tracer.c:1763` では、`if (has_output_target(handle, level) == 0 && timestamp == NULL)` が残る。出力先なしでも明示 timestamp があれば出力処理を続ける理由は要確認。 |
| 114 | `prod/libsrc/cplat/trace/tracer.c:1792` | `cplat_tracer_vwrite_hexf_at` (`prod/libsrc/cplat/trace/tracer.c:1793`) | `prod/libsrc/cplat/trace/tracer.c:1793` | `prod/libsrc/cplat/trace/tracer.c:1793` では、`if (has_output_target(handle, level) == 0 && timestamp == NULL)` が残る。出力先なしでも明示 timestamp があれば出力処理を続ける理由は要確認。 |
| 115 | `prod/libsrc/cplat/trace/tracer.c:2324` | `cplat_internal_trace_registry_dispose_all_on_shutdown` (`prod/libsrc/cplat/trace/tracer.c:2326、2328、2334`) | `prod/libsrc/cplat/trace/tracer.c:2326` | `prod/libsrc/cplat/trace/tracer.c:2326、2328、2334` では、管理リストの切り離しとロック解放後の解放という手順のコメントは残るが、その順序の理由は記載されていない。shutdown 時に管理リストを切り離しロック解放後に各ハンドルを解放する理由は要確認。 |
| 116 | `prod/libsrc/cplat/win32/file_api.c:164` | `WriteConsoleU` (`prod/libsrc/cplat/win32/file_api.c:163、165`) | `prod/libsrc/cplat/win32/file_api.c:164` | `prod/libsrc/cplat/win32/file_api.c:163、165` では、全書き込みが成功した場合だけ utf8_length を返す条件が残る。部分書き込み時に UTF-8 の対応バイト数を逆算しない設計理由は要確認であり、BL-015 の written_length の改名が同じ条件式と代入先に重なる (仕様:218)。 |
| 117 | `prod/src/cmd/bench-hashtable/bench-hashtable.c:157` | `bench_make_config` (`prod/src/cmd/bench-hashtable/bench-hashtable.c:157`) | `prod/src/cmd/bench-hashtable/bench-hashtable.c:151` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:157` では、lifetime = 5 が残り、prod/src/cmd/bench-hashtable/benchmark-method.md:16 も設定値だけを示す。ベンチマークの lifetime 5 の選定根拠は要確認であり、BL-015 の config 引数の改名が同じ lifetime の代入文に重なる (仕様:219)。 |
| 118 | `prod/src/cmd/bench-hashtable/bench-hashtable.c:462` | `main` (`prod/src/cmd/bench-hashtable/bench-hashtable.c:462`) | `prod/src/cmd/bench-hashtable/bench-hashtable.c:458` | `prod/src/cmd/bench-hashtable/bench-hashtable.c:462` では、max_capacity = 16384u が残り、prod/src/cmd/bench-hashtable/benchmark-method.md:45 も測定範囲だけを示す。max_capacity の既定値 16384u の選定根拠は要確認。 |
| 120 | `prod/src/cmd/bench-io/bench-io.c:388` | `xorshift64_next` (`prod/src/cmd/bench-io/bench-io.c:393、399、400、404`) | `prod/src/cmd/bench-io/bench-io.c:393` | `prod/src/cmd/bench-io/bench-io.c:393、399、400、404` では、390〜391 行に Marsaglia の原典への既存説明と see: が残るが、対応を裏付ける別の記述は確認できない。原典とシフト量 13 / 7 / 17 の対応の根拠は要確認。 |
| 121 | `prod/src/cmd/bench-io/bench-io.c:536、563、601、740、748、765、794、804`、`prod/src/cmd/bench-io/bench_report.c:244 以降` | `execute_case` (`prod/src/cmd/bench-io/bench-io.c:539、569`)、`run_size` (`prod/src/cmd/bench-io/bench-io.c:605`)、`main` (`prod/src/cmd/bench-io/bench-io.c:754、762、779、808、818`)、`bench_report_begin_csv` (`prod/src/cmd/bench-io/bench_report.c:244〜248`) と `bench_report_row` (`prod/src/cmd/bench-io/bench_report.c:308`) | `prod/src/cmd/bench-io/bench-io.c:539`、`prod/src/cmd/bench-io/bench-io.c:605`、`prod/src/cmd/bench-io/bench-io.c:754`、`prod/src/cmd/bench-io/bench_report.c:244`、`prod/src/cmd/bench-io/bench_report.c:308` | `prod/src/cmd/bench-io/bench-io.c:539、569、605、754、762、779、808、818` では、診断出力と `prod/src/cmd/bench-io/bench_report.c:244〜248、308` の CSV 出力で、cplat_fprintf の戻り値を破棄する処理が残る。診断出力と CSV 出力で cplat_fprintf の失敗を無視する理由は要確認。 |
| 123 | `prod/src/cmd/bench-io/bench-io.c:608、664` | `run_size` (`prod/src/cmd/bench-io/bench-io.c:618、674、677`) | `prod/src/cmd/bench-io/bench-io.c:618` | `prod/src/cmd/bench-io/bench-io.c:618、674、677` の 618 行の失敗経路では結果を破棄する一方、674〜677 行では削除失敗を検査して failures を加算する。前段の失敗経路で cplat_remove の結果を無視する理由は要確認。 |
| 124 | `prod/src/cmd/bench-io/bench-io.c:822` | `main` (`prod/src/cmd/bench-io/bench-io.c:836`) | `prod/src/cmd/bench-io/bench-io.c:836` | `prod/src/cmd/bench-io/bench-io.c:836` では、huge != 0 && failures == 0 の条件が残り、条件の選択理由は記載されていない。failures が 0 の場合に限り追加サイズを測定する理由は要確認。 |
| 128 | `prod/src/cmd/bench-io/bench_mmap.c:41` | `accumulate` (`prod/src/cmd/bench-io/bench_mmap.c:41`) | `prod/src/cmd/bench-io/bench_mmap.c:41` | `prod/src/cmd/bench-io/bench_mmap.c:41` では、`return record->id + (uint64_t)(uint32_t)record->value_a + (uint64_t)(uint32_t)record->value_b;` が残る。value_a / value_b を uint32_t 経由で uint64_t に変換する理由は要確認。 |
| 129 | `prod/src/cmd/bench-io/bench_report.c:134` | `collect_cpu_model` (`prod/src/cmd/bench-io/bench_report.c:134`) | `prod/src/cmd/bench-io/bench_report.c:134` | `prod/src/cmd/bench-io/bench_report.c:134` では、model name のコロンの直後を copy_text へ渡し、trim_trailing だけを行う処理が残る。/proc/cpuinfo の model name 書式の根拠とコロン直後の空白を残す理由は要確認。 |
| 131 | `prod/src/cmd/bench-io/bench_report.c:182` | `collect_fs_type` (`prod/src/cmd/bench-io/bench_report.c:182`) | `prod/src/cmd/bench-io/bench_report.c:182` | `prod/src/cmd/bench-io/bench_report.c:182` では、178〜180 行は magic 値を記録する理由を説明するが、snprintf の失敗を無視する理由は述べていない。ファイル システム種別の cplat_snprintf の失敗を無視する理由は要確認。 |
| 132 | `prod/src/cmd/bench-io/bench_stdio.c:43` | `accumulate` (`prod/src/cmd/bench-io/bench_stdio.c:43`) | `prod/src/cmd/bench-io/bench_stdio.c:43` | `prod/src/cmd/bench-io/bench_stdio.c:43` では、最適化除去を避ける集計目的は 39 行にあるが、uint32_t を経由する理由はない。value_a / value_b を uint32_t 経由で uint64_t に変換する理由は要確認。 |
| 134 | `prod/src/cmd/bench-io/bench_timer.c:178、219` | `bench_timer_measure` (`prod/src/cmd/bench-io/bench_timer.c:192`)、`bench_timer_measure_cold` (`prod/src/cmd/bench-io/bench_timer.c:233`) | `prod/src/cmd/bench-io/bench_timer.c:192`、`prod/src/cmd/bench-io/bench_timer.c:233` | `prod/src/cmd/bench-io/bench_timer.c:192、233` では、ソート後に samples[trial_count / 2U] を採る処理が両関数に残る。偶数試行で中央の上側 1 値を中央値とする根拠は要確認。 |
| 135 | `prod/src/cmd/compress-cli/compress-cli.c:277` | `compress_cli_run_compress` (`prod/src/cmd/compress-cli/compress-cli.c:277`) | `prod/src/cmd/compress-cli/compress-cli.c:277` | `prod/src/cmd/compress-cli/compress-cli.c:277` では、276 行は膨張とヘッダーを見込む目的だけを説明し、2 倍と下限 256 の算出根拠はない。圧縮容量を入力の 2 倍とヘッダーの和にし、下限を 256 [byte] とする算出根拠は要確認。 |
| 136 | `prod/src/cmd/hashtable-required-size/hashtable-required-size.c:166` | `main` (`prod/src/cmd/hashtable-required-size/hashtable-required-size.c:166`) | `prod/src/cmd/hashtable-required-size/hashtable-required-size.c:166` | `prod/src/cmd/hashtable-required-size/hashtable-required-size.c:166` では、165 行は有効な最小寿命であることを説明するが、その値を採用する追加根拠はない。最小の有効な有限寿命であることを超える lifetime 2 の採用根拠は要確認。 |

### app/cplat 以外の 46 項目

パスはリポジトリ ルートからの相対パスです。  
「作業後の位置」が「基準時点と同じ」の行は、実装の担当から位置の報告がなかった項目です。  
porter の `potr_peer_table.c`、`potr_connect_thread.c`、`potr_recv_thread.c`、`potr_send_thread.c`、`porter-test.c`、`tcpServer_windows.c` は今回の変更で行が移動しているため、これらのファイルの項目は関数名で位置を特定してください。

Table: BL-008 で引き継ぐ app/cplat 以外の 46 項目

| 枝番号 | 報告時のパスと行 | 基準時点の対象と位置 | 作業後の位置 | 確認した事実と未確認点 |
| --- | --- | --- | --- | --- |
| 002 | `app/calc/prod/src/cmd/calc/calc.c:80` | `main` (定義 38); `app/calc/prod/src/cmd/calc/calc.c:80` | `main`、`app/calc/prod/src/cmd/calc/calc.c:80` | `app/calc/prod/src/cmd/calc/calc.c:80` に対象の記述が残る (先頭: `if (operator_value[0] == 0x00 &#124;&#124; operator_value[1] != 0x00)`)。終端文字の判定に '\0' ではなく 0x00 を使う理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 003 | `app/calc/prod/src/cmd/calc/calc.c:99` | `main` (定義 38); `app/calc/prod/src/cmd/calc/calc.c:99` | `main`、`app/calc/prod/src/cmd/calc/calc.c:99` | `app/calc/prod/src/cmd/calc/calc.c:99` に対象の記述が残る (先頭: `case 'x':`)。乗算の演算子に '*' ではなく 'x' を使う理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 004 | `app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:140` | `main` (定義 40); `app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:140` | `main`、`app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:140` | `app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:140` に対象の記述が残る (先頭: `case 'x':`)。乗算の演算子に '*' ではなく 'x' を使う理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 005 | `app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:82` | `main` (定義 40); `app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:82` | `main`、`app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:82` | `app/calc/prod/src/cmd/shared-and-static-calc/shared-and-static-calc.c:82` に対象の記述が残る (先頭: `if (operator_value[0] == 0x00 &#124;&#124; operator_value[1] != 0x00)`)。終端文字の判定に '\0' ではなく 0x00 を使う理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 137 | `app/override-sample/prod/libsrc/base/console_output.c:24` | `base_console_output` (定義 20); `app/override-sample/prod/libsrc/base/console_output.c:24` | 基準時点と同じ | `app/override-sample/prod/libsrc/base/console_output.c:24` に対象の記述が残る (先頭: `vprintf(format, args);`)。vprintf() の戻り値を確認しない理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 138 | `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:64` | `onLoad` (定義 30); `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:56,65-69` | 基準時点と同じ | `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:56,65-69` に対象の記述が残る (先頭: `if (cplat_path_get_temp_dir(tmpdir, sizeof(tmpdir), &error) == CPLAT_OK)`)。cplat_path_get_temp_dir() が CPLAT_CAUSE_NAME_TOO_LONG 以外で失敗したとき、長さ超過の分岐と異なり診断メッセージを出さない理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 139 | `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:81` | `onUnload` (定義 86); `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:86-97` | 基準時点と同じ | 現行の `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:90-97` は Windows では process_terminating を参照し、非 Windows では破棄する。非 Windows で参照しない理由は要確認。 |
| 140 | `app/porter/prod/include_internal/porter/protocol/config_parse_common.h:66, 81, 93, 109, 115` | `config_read_jsonc` (定義 37); `app/porter/prod/include_internal/porter/protocol/config_parse_common.h:68,84,96,110,116` | 基準時点と同じ | `app/porter/prod/include_internal/porter/protocol/config_parse_common.h:68,84,96,110,116` に対象の記述が残る (先頭: `cplat_secure_zero(text, length);`)。設定ファイル読み込みバッファー (chunk および text) を cplat_secure_zero でゼロクリアしているが、暗号鍵などの機密情報の消去を意図したものか、一見不要な防御なのか、コードや関連文書から根拠となる明確な理由を確認できないため、推測を避けてコメントを記述しなかったは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 141 | `app/porter/prod/libsrc/porter/api/potr_service_open.c:148` | `open_validate_config` (定義 132); `app/porter/prod/libsrc/porter/api/potr_service_open.c:160-165` | 基準時点と同じ | `app/porter/prod/libsrc/porter/api/potr_service_open.c:160-165` に対象の記述が残る (先頭: `if (ctx->global.send_queue_depth < 2U)`)。send_queue_depth の下限を 2 とする理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 142 | `app/porter/prod/libsrc/porter/api/potr_service_open.c:214` | `alloc_context_buffers` (定義 202); `app/porter/prod/libsrc/porter/api/potr_service_open.c:226` | 基準時点と同じ | `app/porter/prod/libsrc/porter/api/potr_service_open.c:226` に対象の記述が残る (先頭: `ctx->compress_buf_size = CPLAT_COMPRESS_HEADER_SIZE + (size_t)ctx->global.max_message_size + 64U;`)。compress_buf_size に加える 64U の算出根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 143 | `app/porter/prod/libsrc/porter/api/potr_service_open.c:64` | `generate_session` (定義 55)、`potr_service_open` (定義 453); `app/porter/prod/libsrc/porter/api/potr_service_open.c:70-71,496` | 基準時点と同じ | `app/porter/prod/libsrc/porter/api/potr_service_open.c:70-71,496` に対象の記述が残る (先頭: `cplat_atomic_store_u64(&ctx->last_ping_send_ms, 0U, CPLAT_MEMORY_ORDER_RELAXED);`)。memset で 0 にした後に last_ping_send_ms と last_valid_data_send_ms を再度 0 で格納する理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 145 | `app/porter/prod/libsrc/porter/thread/potr_recv_thread.c:158` | `recv_thread_func` (定義 144); `app/porter/prod/libsrc/porter/thread/potr_recv_thread.c:158-164` | `app/porter/prod/libsrc/porter/thread/potr_recv_thread.c:158-166` | `app/porter/prod/libsrc/porter/thread/potr_recv_thread.c:158-164` に対象の記述が残る (先頭: `poll_ms = ctx->health_timeout_ms / 3U;`)。UDP/BIDIR 受信時のポーリング間隔の下限値を 100 [ms] としている理由、およびヘルス チェック無効時の規定ポーリング間隔を 500 [ms] としている算出根拠が文書やコードで特定できないため、推測でのコメント記述を行わなかったは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 146 | `app/porter/prod/libsrc/porter/thread/potr_send_thread.c:207` | `tcp_write_all_paths` (定義 128); `app/porter/prod/libsrc/porter/thread/potr_send_thread.c:159-161` | `app/porter/prod/libsrc/porter/thread/potr_send_thread.c:159-165` | `app/porter/prod/libsrc/porter/thread/potr_send_thread.c:159-161` にしきい値 10 が残る。BL-016 と式が重なるが、`app/general/docs/prompts/current/261109-source-comment-remaining-design.md:259-261` は値の選定理由を未確認として引き継ぐ。 |
| 148 | `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:103` | `thread_recv_authenticate_packet` (定義 46); `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:127` | 基準時点と同じ | `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:127` に対象の記述が残る (先頭: `pkt->flags = (uint16_t)(pkt->flags & ~POTR_FLAG_ENCRYPTED);`)。DATA と PING の復号成功後に ENCRYPTED を落とす理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 149 | `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:186` | `thread_recv_authenticate_packet` (定義 46); `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:213` | 基準時点と同じ | `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:213` に対象の記述が残る (先頭: `pkt->flags = (uint16_t)(pkt->flags & ~POTR_FLAG_ENCRYPTED);`)。制御パケットのタグ検証成功後に ENCRYPTED を落とす理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 150 | `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:66` | `thread_recv_authenticate_packet` (定義 46); `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:50-85` | 基準時点と同じ | `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c:50-85` に対象の記述が残る (先頭: `* 暗号化を要求するサービスは、ENCRYPTED のないパケットを破棄する。`)。ENCRYPTED のないパケットは直前の分岐で戻るため、DATA と PING の条件で POTR_FLAG_ENCRYPTED を重ねて判定する理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 151 | `app/porter/prod/src/cmd/porter-test/porter-test.c:158` | `porter_test_shutdown_request_callback` (定義 150); `app/porter/prod/src/cmd/porter-test/porter-test.c:150-159` | 基準時点と同じ | `app/porter/prod/src/cmd/porter-test/porter-test.c:150-159` に対象の記述が残る (先頭: `static void porter_test_shutdown_request_callback(const cplat_shutdown_event *event, void *context)`)。Linux 環境で別スレッドから `cplat_close(STDIN_FILENO, NULL)` を呼び出して `readline` (`fgets`) のブロッキングを解除する動作について、その根拠となる公式仕様や man ページの記載 (see: URL) を確認できなかったためは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 152 | `app/porter/prod/src/cmd/porter-test/porter-test.c:793` | `do_open` (定義 777); `app/porter/prod/src/cmd/porter-test/porter-test.c:795-819` | 基準時点と同じ | `app/porter/prod/src/cmd/porter-test/porter-test.c:795-819` に対象の記述が残る (先頭: `/*`)。サービス種別の判定において、receiver の場合に `POTR_TYPE_TCP_BIDIR` を双方向 (`is_bidir = 1`) として扱わない根本的な設計理由について、過去のコマンド実装を踏襲したこと以上の経緯をコードや文書から確認できなかったためは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 153 | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_linux.c:124` | `create_listen_socket` (定義 98); `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_linux.c:123` | 基準時点と同じ | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_linux.c:123` に対象の記述が残る (先頭: `if (listen(server_fd, 128) < 0)`)。listen(server_fd, 128) のバックログ数 128 の算出根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 154 | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:122` | `create_listen_socket` (定義 169); `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:204` | 基準時点と同じ | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:204` に対象の記述が残る (先頭: `if (listen(listen_socket, 128) == SOCKET_ERROR)`)。listen(listen_socket, 128) のバックログ数 128 の算出根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 155 | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:235` | `worker_loop` (定義 239); `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:311` | 基準時点と同じ | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:311` に対象の記述が残る (先頭: `cplat_sleep_ms(10);`)。cplat_sleep_ms (10) の待機時間 10 [ms] の算出根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 156 | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:248` | `worker_loop` (定義 239); `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:324` | 基準時点と同じ | `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c:324` に対象の記述が残る (先頭: `struct timeval tv = {0, 10000}; /* 10 [ms] */`)。struct timeval tv = {0, 10000} (10 [ms]) のタイムアウト値の算出根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 157 | `app/service-sample/prod/src/cmd/service-sample/service-sample_linux.c:373` | `svc_os_install` (定義 299); `app/service-sample/prod/src/cmd/service-sample/service-sample_linux.c:380-381` | 基準時点と同じ | `app/service-sample/prod/src/cmd/service-sample/service-sample_linux.c:380-381` に対象の記述が残る (先頭: `"RestartSec=5\n"`)。生成するユニット ファイル内の `RestartSec=5` および `WatchdogSec=30` の設定値の選定理由・算出根拠がドキュメントで確認できないため記載を見送ったは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 158 | `app/service-sample/prod/src/cmd/service-sample/service-sample_linux_events.c:57` | ファイル スコープ; `app/service-sample/prod/src/cmd/service-sample/service-sample_linux_events.c:57` | 基準時点と同じ | `app/service-sample/prod/src/cmd/service-sample/service-sample_linux_events.c:57` に対象の記述が残る (先頭: `#define SVC_EVENTS_JOIN_TIMEOUT_MS 5000`)。イベント監視スレッドの終了待機タイムアウト `SVC_EVENTS_JOIN_TIMEOUT_MS` (5000 [ms]) の設定値の選定理由・算出根拠がドキュメントで確認できないため記載を見送ったは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 159 | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:256` | `svc_os_notify_stopping` (定義 249)、`service_ctrl_handler` (定義 350)、`service_main` (定義 409); `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:256,358,369,427` | 基準時点と同じ | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:256,358,369,427` に対象の記述が残る (先頭: `set_service_status(SERVICE_STOP_PENDING, 0, 1, 3000);`)。dwWaitHint の 3000 の算出根拠。422 行目の 3000、358 行目と 369 行目の 5000 も同じは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 160 | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:313` | `handle_session_change` (定義 310); `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:313` | 基準時点と同じ | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:313` に対象の記述が残る (先頭: `char session_id_buf[16];`)。session_id_buf の要素数 16 の根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 161 | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:327` | `handle_session_change` (定義 310); `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:327` | 基準時点と同じ | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:327` に対象の記述が残る (先頭: `(void)cplat_snprintf(session_id_buf, sizeof(session_id_buf), "%lu", (unsigned long)notification->dwSessionId);`)。cplat_snprintf() の戻り値を捨てる理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 163 | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:597` | `svc_os_install` (定義 514); `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:602,607` | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:604` | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:602,607` に対象の記述が残る (先頭: `ChangeServiceConfig2U(svc, SERVICE_CONFIG_DESCRIPTION, def->description);`)。ChangeServiceConfig2U() の戻り値を見ない理由。直後の ChangeServiceConfig2W() は失敗を記録しているは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 166 | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:96` | `set_service_status` (定義 87)、`set_service_stopped` (定義 109)、`service_ctrl_handler` (定義 350); `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:96,125,387` | 基準時点と同じ | `app/service-sample/prod/src/cmd/service-sample/service-sample_windows.c:96,125,387` に対象の記述が残る (先頭: `SetServiceStatus(s_status_handle, &s_status);`)。SetServiceStatus() の戻り値を見ない理由。125 行目と 387 行目も同じは要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 167 | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:2258` | `main` (定義 2035); `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:2254` | `main`、`app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:2253` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:2254` に対象の記述が残る (先頭: `(void)cplat_string_catalog_filter_slot_attach_source(slot, NULL, 0U, NULL);`)。main 関数の終了処理で cplat_string_catalog_filter_slot_attach_source(slot, NULL, 0U, NULL) の戻り値を (void) で無視している理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 168 | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:330` | `emit_worker_started` (定義 328)、`emit_worker_cycle` (定義 371); `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:328-371` | `emit_worker_started`、`emit_worker_cycle`、`app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:328-371` | `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c:328-371` に対象の記述が残る (先頭: `static void emit_worker_started(const uint32_t worker_index)`)。emit_* 関数群で各 sample_worker_trace_key_* の戻り値を (void) で無視している理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 169 | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:135` | `print_library_messages` (定義 121); `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:134-135` | `print_library_messages`、`app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:134-135` | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:134-135` に対象の記述が残る (先頭: `/* 第 3 引数は要求されたサイズ、第 4 引数はライブラリが受け付ける上限である。 */`)。上限超過の書式へ渡す 4096 と 1024 の具体値を選んだ算出根拠は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 170 | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:183` | `main` (定義 152); `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:183,191,200` | `main`、`app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:183,191,200` | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:183,191,200` に対象の記述が残る (先頭: `fflush(stdout);`)。fflush(stdout) を呼ぶ理由と、その戻り値を見ない理由 (191 行と 200 行も同じ) は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 172 | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:201` | `main` (定義 152); `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:201` | `main`、`app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:201` | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:201` に対象の記述が残る (先頭: `(void)samplecatalog_trace_key_lookup_performed("epsilon");`)。samplecatalog_trace_key_lookup_performed() の戻り値を無視する理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 173 | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:56` | `create_stderr_tracer` (定義 45); `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:56` | `create_stderr_tracer`、`app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:56` | `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c:56` に対象の記述が残る (先頭: `if (cplat_tracer_set_stderr_level(tracer, CPLAT_TRACE_LEVEL_DEBUG) != CPLAT_OK)`)。標準エラー出力のしきい値に CPLAT_TRACE_LEVEL_DEBUG を選んだ理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 175 | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:33` | `print_indent` (定義 27); `app/struct-meta/prod/libsrc/struct_meta/print/print.c:33` | `print_indent`、`app/struct-meta/prod/libsrc/struct_meta/print/print.c:33` | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:33` に対象の記述が残る (先頭: `fputc(' ', out);`)。fputc の戻り値を見ない理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 177 | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:58` | `format_scalar_value` (定義 43)、`print_element` (定義 107)、`print_field` (定義 161)、`struct_meta_print_write` (定義 275); `app/struct-meta/prod/libsrc/struct_meta/print/print.c:58,71,79,87,95,118,132,148,201,235,305` | `format_scalar_value`、`print_element`、`print_field`、`struct_meta_print_write`、`app/struct-meta/prod/libsrc/struct_meta/print/print.c:57,69,77,85,110,124,140,193,227,286`。失敗時の snprintf 1 箇所は BL-014 で削除し、残る無視理由は引き継ぎます。 | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:58,71,79,87,95` の snprintf は戻り値を使わず、118,132,148,201,305 の fprintf は失敗を検査する。58,71,79,87,95,235 の snprintf の無視理由は要確認であり、95 は BL-014 と重なる。 |
| 179 | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:78` | `format_scalar_value` (定義 43); `app/struct-meta/prod/libsrc/struct_meta/print/print.c:78` | `format_scalar_value`、`app/struct-meta/prod/libsrc/struct_meta/print/print.c:76` | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:78` は float を memcpy で読み、`app/struct-meta/docs/architecture.md:178` はアラインメントと大きさの一致を述べるが、memcpy の選択理由は未確認 (要確認)。BL-018 は共通の幅検査を追加するが、この選択理由の解消は定めていない。 |
| 180 | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:86` | `format_scalar_value` (定義 43); `app/struct-meta/prod/libsrc/struct_meta/print/print.c:86` | `format_scalar_value`、`app/struct-meta/prod/libsrc/struct_meta/print/print.c:84` | `app/struct-meta/prod/libsrc/struct_meta/print/print.c:86` は double を memcpy で読み、`app/struct-meta/docs/architecture.md:178` はアラインメントと大きさの一致を述べるが、memcpy の選択理由は未確認 (要確認)。BL-018 は共通の幅検査を追加するが、この選択理由の解消は定めていない。 |
| 181 | `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:612` | `emit_catalog_index_image` (定義 607); `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:612` | `emit_catalog_index_image`、`app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:612` | `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:612` に対象の記述が残る (先頭: `config.capacity = count * 2U;`)。ハッシュ表の capacity を記述子数の 2 倍にする理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 182 | `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:618` | `emit_catalog_index_image` (定義 607); `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:618` | `emit_catalog_index_image`、`app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:618` | `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c:618` に対象の記述が残る (先頭: `config.lifetime = CPLAT_HASHTABLE_LIFETIME_INFINITE;`)。lifetime に CPLAT_HASHTABLE_LIFETIME_INFINITE を選ぶ理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 183 | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:372` | `cmd_dumpjson` (定義 351); `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:371-372` | `cmd_dumpjson`、`app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:371-372` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:371-372` に対象の記述が残る (先頭: `const size_t text_length = strlen(text);`)。cJSON_Print の結果の strlen を SIZE_MAX と比較する理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 184 | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:400` | `cmd_dumpjson` (定義 351)、`cmd_catjson` (定義 486)、`cmd_dumpbin` (定義 628)、`cmd_catbin` (定義 644); `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:400,557,631,689` | `cmd_dumpjson`、`cmd_catjson`、`cmd_dumpbin`、`cmd_catbin`、`app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:400,557,631,689` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:400,557,631,689` に対象の記述が残る (先頭: `(void)cplat_fflush(stdout, NULL);`)。cplat_fflush の戻り値を見ない理由 (549, 623, 673 行も同じ) は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 185 | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:428` | `cmd_savebin` (定義 413)、`cmd_loadbin` (定義 446)、`cmd_catjson` (定義 486); `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:428,463,472,529,552` | `cmd_savebin`、`cmd_loadbin`、`cmd_catjson`、`app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:428,463,472,529,552` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:428,463,472,529,552` に対象の記述が残る (先頭: `(void)cplat_fclose(stream, NULL);`)。失敗経路で cplat_fclose の戻り値を見ない理由 (463, 472, 521, 544 行も同じ) は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 186 | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:862` | `main` (定義 855); `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:873` | `main`、`app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:873` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:873` に対象の記述が残る (先頭: `(void)cplat_argparser_print_register_error_messages(stderr);`)。登録エラー表示の戻り値を見ない理由は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |
| 187 | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:874` | `main` (定義 855); `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:885,891-892` | `main`、`app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:885,891-892` | `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c:885,891-892` に対象の記述が残る (先頭: `(void)cplat_argparser_print_usage(stdout);`)。使用方法と解析エラー表示の戻り値を見ない理由 (880, 881 行も同じ) は要確認であり、最終仕様の BL-008 節 (149-170 行) に従って引き継ぐ。 |

139 は、元報告の「参照せず破棄」が全 OS には当てはまりません。  
Windows では `app/override-sample/prod/libsrc/base/libbase_lifecycle.c:91` で参照し、非 Windows の破棄だけが残ります。

### 2026-11-13 の転記

案件 `source-comment-bl029-20261113` では、この項目を対象にしていません。  
未対処のまま、`261113-source-comment-bl029-backlog.md` の BL-002 へ転記しました。  
同じ案件の一括整形と波括弧の追加で、枝番号 146、148〜150、153〜156、159〜161、163、166 のファイルは行が移動している可能性があります。  
これらの項目は、関数名と先頭の記述で位置を特定してください。

## BL-024 Windows の実機で ABI と実資源の動作を確認する

### 未確認の範囲

対話操作が必要な UAC、実サービスの登録・停止・削除、EventLog の省略時の動作、prefork ワーカーへのソケット複製と実資源の解放を、Windows の実機で確認する作業が残っています。  
元の対象には、cplat の時刻演算、暗号の範囲検査と認証エラー、IPv4 初期化、Windows エラーの変換、シンボル解決、文字列変換の C++ リンク、syslog のライフサイクル、サービスの停止待ちなどが含まれます。

今回の変更では、Win32 UTF-8 ラッパー 14 関数の引数名と型の表記を W 版の API に合わせました。  
`ChangeServiceConfig2U` は第 3 引数を `LPVOID lpInfo` (`SERVICE_DESCRIPTIONA` を UTF-8 として扱う) に、`StartServiceCtrlDispatcherU` の構造体は `SERVICE_TABLE_ENTRYU` に変更しています。  
この 2 関数は、W 版の API を差し替えた単体テストと、service-sample のビルドおよび単体テストで確認しました。  
実際のサービス制御マネージャーに対するサービスの登録、説明文の設定、ディスパッチャーへの接続は実行していません。

### 今回の Windows の局所検証で確認した範囲

この作業ツリー (Windows、MSVC) で、cplat、calc、struct-meta、string-catalog-sample、service-sample、porter の影響する範囲をビルドし、局所テストを実行しました。  
結果は検討用 Markdown の「局所検証の結果」に記載しています。  
この確認は単体テストの範囲であり、上の「未確認の範囲」の対話操作と実資源の確認を代替しません。

### 見送り理由と次回の受入条件

対話操作を含む実機検証を未対処として引き継ぐというユーザーの回答 (検討用 Markdown の Q-001) に従います。

次回は、`app/porter/test/src/integration/tcpServerPreforkTest` の逐次・多重処理を実行します。  
ACK 後の親側ソケット参照の解放、DONE 後の接続枠の再利用、ワーカー終了・パイプ障害・復元失敗による親の待機解除を確認します。  
service-sample は、管理者権限でサービスを登録し、説明文の表示、開始、停止、削除を確認します。  
対話操作の結果は別途記録し、失敗があれば原因を修正して同じ範囲を再検証します。

### 2026-11-13 の転記

案件 `source-comment-bl029-20261113` では、この項目を対象にしていません。  
未対処のまま、`261113-source-comment-bl029-backlog.md` の BL-003 へ転記しました。

## BL-025 TCP 双方向 N:1 通信の判断と実装を先送りする

公開の通信種別には、過去に予定として `POTR_TYPE_TCP_BIDIR_N1 = 11` がコメントで残っていました。  
その無効なコードはすでに削除されており、この予定は実装済みの機能ではありません。  
今回の見送りは「機能を追加しない」という恒久的な採否の決定でもありません。

ユーザーは、実施要否の判断と対処をともに残課題として先送りするよう回答しました。  
実施する場合は利用目的、要求元、接続関係、送信先の識別、切断時の扱い、公開 API と列挙値の互換性を確認してから設計します。  
Linux と Windows の検証方法も別途定めます。  
利用目的が決まらないまま列挙子だけを復活させると、利用者が実装済みと誤認するおそれがあります。

### 2026-11-13 の転記

案件 `source-comment-bl029-20261113` では、この項目を対象にしていません。  
未対処のまま、`261113-source-comment-bl029-backlog.md` の BL-004 へ転記しました。

## BL-029 作業中に見つけた対象範囲外の規範との差

今回の実装の担当が、台帳にない差として報告した事項です。  
最終仕様の対象範囲に含まれないため、変更していません。

- `app/porter/prod/libsrc/porter/thread/potr_send_thread.c` の `tcp_write_all_paths` には、今回の対象の条件式のほかに、149 行と 179 行の単文の if に波括弧の省略が残っています。
- `app/cplat/prod/src/cmd/bench-tracer/bench-tracer.c` は、各引数が int に収まっていても、`messages * processes` の積の範囲を検査していません。
- `app/cplat/docs/coding-guideline.md:97` の `cplat_mmap_attach` の呼び出し例は、公開宣言で必要な第 5 引数 `detail_out` が省略されています。
- `app/cplat/test/src/libcplatTest/trace/traceCommonTest/traceCommonTest.cc` の `clock_failure_preserves_timestamp` にある既存の `EXPECT_EQ(456, resolved.tv_nsec)` には、確認タグのコメントがありません。

次回は、それぞれを現行の実装と規範に照合し、対処するかどうかを決めます。  
bench-tracer の積の範囲は、検査を追加する場合の上限と、範囲外の場合の終了値を決める必要があります。

### 2026-11-13 の対処

案件 `source-comment-bl029-20261113` で、上の 4 件を対処しました。  
この節の「次回は」で予定していた照合と対処も、同じ案件で行いました。  
単文の `if` は、第一者管理の C と C++ で、`if`、`else if`、`else`、`for`、`while`、`do` の本体に波括弧を必須とする規則にしました。  
`switch` 自体は対象外です。  
リポジトリ直下の `.clang-format` に追加したキーは `InsertBraces: true` だけです。  
第一者管理の実ファイル 1631 件を `clang-format` し、130 件が変わりました。  
第三者管理ソース、生成物、テストのシンボリック リンクのパスは入力にしていません。  
`potr_send_thread.c` の単文 `if` は、この一括整形で波括弧が入りました。  
clang-format 22.1.4 で波括弧が入らない空の `while` は、`app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_linux.c` で波括弧だけにしました。  
マクロ継続行の `if` 11 箇所は、`framework/testfw/include/mock_factory_head.h` で波括弧を足しました。  
`bench-tracer` は、プロセス数とメッセージ数の積が `int` の最大値を超える入力を、測定の前に終了値 1 で拒否します。  
標準エラーは、積が `int` に収まらない旨の行と、既存の usage の行です。  
プロセス数とメッセージ数の個別上限はありません。  
拒否のテスト `rejects_product_that_does_not_fit_in_int` を追加し、Linux で 2 件のテストが成功しました。  
`cplat_mmap_attach` の例は 5 引数になり、第 5 引数は `NULL` です。  
`traceCommonTest` の `clock_failure_preserves_timestamp` では、ナノ秒の `EXPECT_EQ` に確認タグを 1 行足しました。  
そのテストだけを実行して成功しました。  
変更したファイルをコンパイルする Linux の局所検証は、ビルドとテストの 69 ディレクトリが成功し、失敗は 0 でした。  
新しい `.warn` もありません。  
未対処の BL-008、BL-024、BL-025 は、`261113-source-comment-bl029-backlog.md` の BL-002、BL-003、BL-004 へ転記しました。

## CI で確認した対象と結果

ユーザーの回答 (検討用 Markdown の Q-009 と Q-010) に従い、Linux 向けの変更を CI で最終確認しました。  
この節の対象は確認を終えており、残課題ではありません。

CI の実行 42786336853 (ルートのコミット `21a30657`) では、Linux (ol8、ol9、ol10) と Windows のジョブがすべて成功しました。  
警告は、Linux の 3 環境に共通する app/struct-meta のテスト 5 ファイルの `-Wpadded` だけでした。  
この警告を対処した実行 42821358874 (ルートのコミット `3d94d303`) では、全ジョブが成功し、警告アーティファクトは作られていません。  
経緯は検討用 Markdown の「CI の結果」に記載しています。

### Windows でコンパイルされない Linux 向けの変更

次の対象は、CI の Linux ビルドが最初のコンパイルでした。3 環境ともビルドとテストに成功しています。  
行番号は、cplat のコミット `1d0172c9` の時点のものです。

Table: CI の Linux ビルドで確認した app/cplat の対象

| パス | 関数と変更箇所 |
| --- | --- |
| `app/cplat/prod/libsrc/cplat/net/socket_linux.c` | `wait_connect_completion` (445 行)、差分位置: 438 行 |
| `app/cplat/prod/libsrc/cplat/prompt/prompt_linux.c` | `prompt_platform_os_enter_raw` (59 行)、差分位置: 62、96 行 |
| `app/cplat/prod/libsrc/cplat/runtime/process_priority_linux.c` | `to_os_thread_id` (103 行)、`to_os_policy` (119 行)、`from_os_policy` (150 行)、`is_valid_static_priority` (182 行)、`sched_setattr_call` (196 行)、`sched_getattr_call` (212 行)、`cplat_process_priority_linux_set_policy` (237 行)、`cplat_process_priority_linux_get_policy` (269 行)、`cplat_process_priority_linux_set_deadline` (310 行)、`cplat_process_priority_linux_get_deadline` (342 行)、`cplat_process_priority_linux_set_nice` (371 行)、`cplat_process_priority_linux_get_nice` (394 行)、`cplat_process_priority_linux_set_io_priority` (423 行)、`cplat_process_priority_linux_get_io_priority` (467 行)、`cplat_process_priority_linux_set_utilization_clamp` (506 行)、`cplat_process_priority_linux_get_utilization_clamp` (548 行)、差分位置: 103、119、150、182、196、212、237〜238、269、310〜312、342〜343、371、394、423〜425、467、506〜507、548〜549 行 |
| `app/cplat/prod/libsrc/cplat/crypto/crypto_linux.c` | `cplat_passphrase_to_key` (261 行)、差分位置: 261、272、301 行 |
| `app/cplat/prod/libsrc/cplat/crypto/random_linux.c` | `cplat_random_bytes` (28 行)、差分位置: 28、30、35、41、50 行 |
| `app/cplat/prod/libsrc/cplat/mmap/mmap_linux.c` | `open_backing_file` (37 行)、`cplat_mmap_attach` (112 行)、差分位置: 40、50〜51、53、56〜57、60、67、70、80〜81、86、94〜95、97、100〜101、104、112、121、181 行 |
| `app/cplat/prod/libsrc/cplat/test/syslog_test.c` | `cplat_syslog_test_fd_write` (8 行)、差分位置: 2、18 行 |
| `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c` | `write_locked` (289 行)、`dispose_sink` (472 行)、`cplat_syslog_sink_dispose` (491 行)、`cplat_internal_syslog_sink_dispose_on_shutdown` (534 行)、差分位置: 311、472、491〜497、536 行 |
| `app/cplat/prod/libsrc/cplat/crt/file.c` | `cplat_file_open` (62 行)、Linux 側の差分位置: 137 行 |
| `app/cplat/prod/libsrc/cplat/crt/path.c` | `compare_normalized_paths` (52 行)、Linux 側の差分位置: 25、74、83 行 |
| `app/cplat/prod/libsrc/cplat/runtime/module.c` | `get_self_path_posix` (92 行)、Linux 側の差分位置: 112 行 |
| `app/cplat/prod/libsrc/cplat/crt/sys_stat.c` | `cplat_stat` (255 行)、Linux 側の差分位置: 266 行 |
| `app/cplat/prod/libsrc/cplat/runtime/memory_lock.c` | `cplat_memory_lock_self` (836 行)、Linux 側の差分位置: 881 行 |
| `app/cplat/prod/libsrc/cplat/runtime/process.c` | `cplat_process_start` (1217 行)、Linux 側の差分位置: 1269 行 |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | `cplat_elevated_process_is_elevated` (360 行)、`cplat_elevated_process_run_if_needed` (410 行)、`cplat_elevated_process_run_with_result` (701 行)、`cplat_elevated_process_run_piped` (1058 行)、Linux 側の差分位置: 360、410、673、911、1219 行 |
| `app/cplat/test/src/libcplatTest/test/syslogFdTest/syslogFdTest.cc` | 不正な FD 5 入力と有効な FD の 2 テスト。Linux のみのため Windows では実行していません。 |

`trace_syslogTest`、`promptLinuxTest`、`processPriorityTest` の Linux 専用のテストは、Windows では実行していません。CI の Linux のジョブは成功しています。

### Linux で未実行だった共通コード

calc、struct-meta、string-catalog-sample、doxygen-sample、porter、service-sample の変更は、OS 共通のソースまたは Windows 向けのソースです。  
Windows の局所テストに加えて、CI の Linux/GCC のビルドとテストに成功しました。  
今回追加したテスト ディレクトリ (`app/cplat/test/src/cmd/bench-tracerTest`、`app/cplat/test/src/libcplatTest/test/syslogFdTest`、`app/cplat/test/src/libcplatTest/win32/serviceApiTest`) を含むジョブも成功しています。  
ジョブの成功から確認したものであり、テストごとの実行件数は CI のログで照合していません。

### Doxygen と文書の生成

calc、struct-meta、string-catalog-sample、doxygen-sample、cplat の `make doxy` は Windows で実行し、警告と内容のある `.warn` がないことを確認しました。  
porter の `make doxy` と、ワークスペース全体の `make docs` は手元では実行していません。  
CI の実行 42821358874 では、文書の生成と deploy-pages が成功し、`docs-warns` は作られていません。
