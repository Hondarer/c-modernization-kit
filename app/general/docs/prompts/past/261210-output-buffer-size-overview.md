<!--
生成元: agree-before-implement スキル
文書種別: 全体管理 (overview)
最終更新日時: 2026-12-10 09:13:43 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53S9PCyM4B1NyxiMone
稼働 OS: Linux (WSL)
関連する上流文書 / 下流文書: 261210-output-buffer-size-discussion.md、261210-output-buffer-size-lightadr.md、261210-output-buffer-size-design.md、261210-output-buffer-size-backlog.md。未作成または削除されている場合があります。
再開手順: スキル、全体管理、最新の検討の順に読み、現在の WBS と差分を照合してください。
-->

# 261210 出力バッファーの公開サイズ 全体管理

## 案件の識別

検討 ID: 261210-output-buffer-size

検討用 Markdown の版: 3

状態: 完了

## 作業 WBS と進捗管理

- ✅ 1.1. 既存調査と規範を照合し、質問票と初期決定を記録する
- ✅ 1.2. 回答の受付と検証、簡易 ADR への反映
- ✅ 1.3. 引き取り時の確認で追加した [Q-005](261210-output-buffer-size-discussion.md#q-005-公開定数の名前の-buf-と-buffer) と [Q-006](261210-output-buffer-size-discussion.md#q-006-8-バイト単位に切り上げる理由の書き方) の回答の受付
- ✅ 2.1. 6 観点の残懸念を確認し、合意版を記録する (第 1 ゲート、第 3 版で再通過)
- ✅ 2.2. 最終仕様を作成し、ユーザーの承認を受ける (第 2 ゲート、2026-12-10 08:03 に承認)
- ✅ 3.1. 共通コーディング規範の「名前付きの整数定数」に、確保用定数の公開条件、単位、終端、丸めと API レビュー時の確認方法を追記する (担当: Claude のサブエージェント、WSL)
- ✅ 3.2. cplat の crt/time.h、clock/utc_time.h、clock/local_time.h に定数と Doxygen を追加し、各実装のサイズ計算と照合する (担当: Claude のサブエージェント、WSL)
- ✅ 3.3. cplat の API 逆引きに配列宣言と sizeof の利用例を記載し、最小容量と推奨容量を書き分ける (担当: Claude のサブエージェント、WSL)
- ✅ 3.4. porter-test.c、string-catalog-filter-sample.c、etw-viewer.c、trace_common.h とその利用箇所を確認し、合意した範囲の配列を更新する (担当: Claude のサブエージェント、WSL。etw-viewer は Windows 専用の処理のため、編集は WSL、ビルドと確認は 3.7 で Windows)
- ✅ 3.5. timeTest、utcTimeTest、localTimeTest の正常系と境界値を確認し、不足する検証を追加する (担当: Claude のサブエージェント、WSL)
- ✅ 3.6. 変更した翻訳単位とテストの局所ビルド、局所テスト、警告ファイル、cplat の make doxy と文書整形を確認する (担当: Claude のサブエージェント、WSL)
- ✅ 3.7. Windows/MSVC で、変更した cplat の翻訳単位、etw-viewer、timeTest、utcTimeTest、localTimeTest、porter-test、string-catalog-filter-sample を局所ビルドとテストで確認する (担当: c-mod-sub-win。WSL の変更をコミットして push した後)
- ✅ 3.8. サブエージェントの成果を確認し、差分を最終仕様と照合する (担当: まとめ役)
- ✅ 4.1. 受入条件と照合し、簡易 ADR と残課題を整理する
- ✅ 4.2. 差分と検証結果を提示し、成果物の承認を受ける (第 3 ゲート)

## 対象と参照資料

参照版は案件開始時の作業ツリーです。現段階の記入先は案件の全体管理、質問票、簡易 ADR です。

- [共通コーディング規範](../../coding-guideline.md) の R1 から R5 を基礎に、個別 app 名を含まない形で設計とレビューの判断基準を記載します。
- [ctime の契約](../../../../cplat/prod/include/cplat/crt/time.h)、[UTC の容量判定](../../../../cplat/prod/libsrc/cplat/clock/utc_time.c)、[ローカル時刻の書式化](../../../../cplat/prod/libsrc/cplat/clock/local_time.c)、[API 逆引き](../../../../cplat/docs/api-cheatsheet.md) を照合します。
- 調査で特定した 3 関数の提供側と利用側を扱います。可変長出力と既存定数の扱いは [Q-002](261210-output-buffer-size-discussion.md#q-002-規範で定数を求める条件)、既存配列の移行は [Q-004](261210-output-buffer-size-discussion.md#q-004-既存配列の移行範囲) で確認します。

## 観点別の確認

- 目的・利用者 (確認済み): 呼び出し側が書式ごとの必要容量を調べずに配列を宣言できるようにします。
- 範囲・境界 (確認済み): [Q-002](261210-output-buffer-size-discussion.md#q-002-規範で定数を求める条件)、[Q-004](261210-output-buffer-size-discussion.md#q-004-既存配列の移行範囲)
- 入力・根拠 (確認済み): 公開ヘッダー、容量判定、各コマンドの配列宣言と共通規範を確認しました。
- 整合性・依存関係 (確認済み、公開名の表記は [Q-005](261210-output-buffer-size-discussion.md#q-005-公開定数の名前の-buf-と-buffer)): 公開名と規範の適用範囲を [Q-001](261210-output-buffer-size-discussion.md#q-001-公開定数の単位)、[Q-003](261210-output-buffer-size-discussion.md#q-003-丸めの適用範囲) で確認します。
- 実現性・例外 (確認済み、丸めの理由は [Q-006](261210-output-buffer-size-discussion.md#q-006-8-バイト単位に切り上げる理由の書き方)): 実際の必要量と配列宣言用の推奨値を区別します。固定書式専用の領域は [Q-004](261210-output-buffer-size-discussion.md#q-004-既存配列の移行範囲) で扱います。
- 受入条件・検証 (確認済み): 容量と移行範囲の回答を受け、下記の境界値を最終仕様に反映します。

## 質問一覧

- [Q-001](261210-output-buffer-size-discussion.md#q-001-公開定数の単位) 公開定数の単位 (解決済み、LADR-002)
- [Q-002](261210-output-buffer-size-discussion.md#q-002-規範で定数を求める条件) 規範で定数を求める条件 (解決済み、LADR-003)
- [Q-003](261210-output-buffer-size-discussion.md#q-003-丸めの適用範囲) 丸めの適用範囲 (解決済み、LADR-004)
- [Q-004](261210-output-buffer-size-discussion.md#q-004-既存配列の移行範囲) 既存配列の移行範囲 (解決済み、LADR-005)
- [Q-005](261210-output-buffer-size-discussion.md#q-005-公開定数の名前の-buf-と-buffer) 公開定数の名前の BUF と BUFFER (解決済み、LADR-006)
- [Q-006](261210-output-buffer-size-discussion.md#q-006-8-バイト単位に切り上げる理由の書き方) 8 バイト単位に切り上げる理由の書き方 (解決済み、LADR-007)

## 対象成果物と合意版

最終仕様の予定名は `261210-output-buffer-size-design.md` です。第 1 ゲートの合意版は第 3 版、第 2 ゲートは 2026-12-10 08:03、第 3 ゲートは 2026-12-10 09:13 に承認されました。

受入条件は、推奨配列での成功、既存の最小容量での成功、1 バイト不足時の従来のエラーです。ctime は 26 と 25、UTC は小数秒 0 桁で 21 と 20、9 桁で 31 と 30、ローカル時刻はそれぞれ 26 と 25、36 と 35 バイトを確認します。関数のシグネチャと公開構造体の配置を維持し、Linux と Windows で使える宣言にします。

## 経緯

- 2026-12-10 07:26:39 JST 案件を開始しました。
- 2026-12-10 07:26:39 JST 4 件の質問を作成し、回答待ちにしました。

- 2026-12-10 07:34:20 JST 保存された回答 4 件を受け付けました。

- 2026-12-10 07:34:20 JST 全回答と補足を照合し、第 2 版で第 1 ゲートを通過しました。

- 2026-12-10 07:34:20 JST 最終仕様を作成しました。

- 2026-12-10 07:39:43 JST claude code (c-mod-main-wsl) が案件を引き取りました。内容を確認し、公開名の表記 (Q-005) と丸めの理由の書き方 (Q-006) を追加質問として第 3 版を作成しました。最終仕様の移行対象に、Q-004 の回答から一意に決まる UTC 実装の作業配列を追記しました。

- 2026-12-10 07:42:31 JST 07:39 のメタ情報の更新で、claude code の処理の誤り (書き込み用に開いてから読んだため) により検討用 Markdown が空になりました。会話の記録に残っていた内容 (Q-001〜Q-006 と回答) から復元しました。

- 2026-12-10 07:43:36 JST Q-005 と Q-006 の回答 (いずれも A) が保存されました。

- 2026-12-10 07:43:41 JST 回答を検証し、簡易 ADR (LADR-002 の名前、LADR-004 の経緯、LADR-006、LADR-007) と最終仕様 (公開名を BUFFER に、規範に書く丸めの理由) に反映しました。第 3 版で第 1 ゲートを再通過し、最終仕様の承認待ちにしました。

- 2026-12-10 08:03 JST Tetsuo Honda が最終仕様を承認しました (第 2 ゲート通過)。Windows との分業で進める指示を受けました。

- 2026-12-10 08:03:46 JST 3.1〜3.6 を Claude のサブエージェントへ委譲しました。Windows/MSVC の確認 (3.7) は c-mod-sub-win に依頼します。

- 2026-12-10 08:19:10 JST サブエージェントの実装 (3.1〜3.6) を受け取り、差分を最終仕様と照合しました (3.8)。コミットして push し、Windows/MSVC の確認 (3.7) を c-mod-sub-win に依頼します。

- 2026-12-10 08:43:22 JST c-mod-sub-win から Windows/MSVC での確認の合格の報告を受けました (3.7)。受入条件と簡易 ADR を照合し (4.1)、成果物の承認の受付 (第 3 ゲート) に移りました。

- 2026-12-10 09:13:43 JST Tetsuo Honda が成果物を承認しました (第 3 ゲート通過)。残課題がないため、案件の記録を past へ移します。

## 反映と検証の記録

- 共通コーディング規範の「名前付きの整数定数」に「R6 出力領域の大きさを公開する」を追加し、C++ に適用する範囲の文を「R1 から R6」に改めました。
- cplat の公開ヘッダーに `CPLAT_CTIME_BUFFER_SIZE` (32U)、`CPLAT_UTC_TIME_RFC3339_BUFFER_SIZE` (32U)、`CPLAT_LOCAL_TIME_RFC3339_BUFFER_SIZE` (40U) を追加し、各関数の Doxygen に定数、推奨値、最小容量を書きました。実装に、定数が最大必要量 (26、31、36) 以上であることの `static_assert` を置き、UTC とローカル時刻の作業用の配列を定数に置き換えました。
- API 逆引きに対応表と配列の宣言の例を追加しました。
- porter-test、string-catalog-filter-sample、etw-viewer の配列を公開の定数に置き換え、各アプリの独自の定数を削除しました。トレース専用の容量は維持しました。
- テストを追加しました (timeTest 1 件、utcTimeTest 2 件、localTimeTest 2 件)。Linux で timeTest 16/16、utcTimeTest 13/13、localTimeTest 22/22 が成功し、警告と内容のある .warn はありません。cplat の make doxy は警告 0 件です。変更した C ファイルの clang-format と規範検査の指摘は 0 件です。
- Windows/MSVC (c-mod-sub-win、ルート 67edf768): libcplat、etw-viewer、mock_cplat、porter-test、string-catalog-filter-sample の make がすべて rc=0 でした。timeTest 16/16、utcTimeTest 13/13、localTimeTest 2/2 (TZ を固定するテストは Linux だけで実行)、etw-viewerTest 18/18 が成功しました。内容のある .warn と、ログの warning、error はありません。
- 受入条件 (推奨配列での成功、最小容量での成功、1 バイト不足での従来のエラー、シグネチャと公開構造体の配置の維持、Linux と Windows での宣言) をすべて満たしました。新しい残課題はありません。
