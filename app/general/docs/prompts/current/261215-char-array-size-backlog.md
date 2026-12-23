<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-24 08:02:49 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261215-char-array-size-overview.md`、`261215-char-array-size-design.md`、`261215-char-array-size-discussion.md`、`261215-char-array-size-lightadr.md` (削除あり)
下流文書: (この残課題一覧を対策する継続作業の生成物パスを追記。未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。「整理状態」が「随時追記中」なら第 3 ゲート前に整理します。残課題を対策する場合は新規案件として開始し、このファイルは削除せず継続作業の進行に合わせて随時更新します。
-->

# 261215 文字列の大きさ 残課題一覧

## 案件の識別

案件名: 文字列の大きさ  
作成日: 2026-12-17  
整理状態: 整理済み

## 残課題一覧

Table: 残課題

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | 非公開の関数とローカル変数に旧来の長さの名前が残る | 作業中に摘出 | 低 | 未着手 |
| BL-002 | accountLsaLogonFailureTest のパラメーターに PrintTo がない | 作業中に摘出 | 低 | 対応済み |

## BL-001 非公開の関数とローカル変数に旧来の長さの名前が残る

### 概要と問題点

公開の `cplat_hashtable_*_with_key_length` は `*_with_key_size` に改めましたが、cplat の hashtable の非公開の関数 (`hashtable_entry_key_length`、`hashtable_stored_key_length`、`hashtable_default_key_length`、`hashtable_rejects_key_length`) と、レコードの配置の説明の `key_length` は旧来の名前のままです。バイナリ キーの [byte] の大きさなので、R7 では `_size` で表します。ほかに、`src_len` が、cplat の `crt/wchar_conv.c` と `crt/wchar_conv_internal.h` の非公開の関数の引数と、`crt/string.c` のローカル変数に残ります。`hashtable_rejects_key_length` などの関数と、cplat の `session_linux.c` のローカル変数の `key_length` も同じです。

本来は、[byte] の大きさを表す名前を、公開の API と同じ `_size` にそろえるべきです。

### 経緯と見送り理由

WBS 4.12 と 4.16 の旧名の検索 (受入条件 A-3) で見つかりました。porter の `packet.c` の `static_assert` のメッセージに残っていた `payload_len` は 4.16 で直しました。`pinned_prompt.c` の `line_width` は表示の桁数で、R7 の改名の対象ではないため、ここには含めません。最終仕様の改名の対象は定数、引数、構造体のメンバーと公開の関数の名前で、非公開の関数の名前とローカル変数は対象外のため、この案件では改めていません。機械検査も関数の名前とローカル変数を検出しません。

### 影響範囲とリスク

動作への影響はありません。公開の API と非公開の実装で同じ量の名前が異なり、読み手が単位と終端 NUL の扱いを取り違えるおそれがあります。

### 推奨される対応策

各箇所が文字列の長さ (終端 NUL を含まない) か [byte] の大きさかを 1 か所ずつ確かめ、[byte] の大きさのものを `_size` に改めます。関数の名前とローカル変数を機械検査の対象に加えるかも、あわせて検討します。

## BL-002 accountLsaLogonFailureTest のパラメーターに PrintTo がない

### 概要と問題点

cplat の `app/cplat/test/src/libcplatTest/account/accountLsaTest/accountLsaLogonFailureTest.cc` のパラメーター テスト `logon_failure/0` から `logon_failure/2` で、Windows の `make test` が警告を 3 件出します。メッセージは「パラメーターがバイト列で印字されています。パラメーターの型に PrintTo() を定義してください。」です。パラメーターの構造体 `LogonFailureCase` に `PrintTo()` がないため、テストの値がバイト列 (例: `8-byte object <2E-05 00-00 FC-FF FF-FF>`) で表示されます。テストは成功しています。

本来は、パラメーターの値が読める形で表示され、警告が出ない状態であるべきです。

### 経緯と見送り理由

WBS 4.14 の Windows の全体テストで見つかりました。このテストは今回の案件で変えておらず、文字列の大きさの規則とは関係がないため、この案件では直していません。

- **継続作業での経緯と対処**: 2026-12-22 に、時機に左右されるテストの案件 (`261220-cplat-timing-test-flakes`) の中で `PrintTo()` を加えました (cplat 10a74f34)。

### 影響範囲とリスク

Windows 専用のテストの 3 件だけです。テストの判定には影響しません。警告が常に出るため、新しい警告を見落とすおそれがあります。

### 推奨される対応策

`LogonFailureCase` に `PrintTo()` を定義し、各値を名前付きで表示します。テストの方法の規範 (`framework/testfw/docs/how-to-test.md` など) にパラメーターの表示の規則があれば、それに従います。ほかのパラメーター テストに同じ警告がないかも、Windows の全体テストのログで確かめます。
