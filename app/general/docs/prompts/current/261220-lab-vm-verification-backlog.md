<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-26 23:04:01 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TUGH5Ji1XgS4Kgsn6
稼働 OS: Linux (WSL)
上流文書: `261220-lab-vm-verification-overview.md`、`261220-lab-vm-verification-design.md`、`261220-lab-vm-verification-discussion.md`、`261220-lab-vm-verification-lightadr.md` (削除あり)
下流文書: `../../../../cplat/docs/prompts/current/261226-cplat-service-suspend-overview.md` (全体管理文書。未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。「整理状態」が「随時追記中」なら第 3 ゲート前に整理します。残課題を対策する場合は新規案件として開始し、このファイルは削除せず継続作業の進行に合わせて随時更新します。
-->

# 261220 4 台の検証機での残件消化 残課題一覧

## 案件の識別

案件名: 4 台の検証機での残件消化  
作成日: 2026-12-20  
整理状態: 整理済み

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | 依存先の app が生成したヘッダーの変化で再コンパイルされない | 作業中摘出 | 中 | 未着手 |
| BL-002 | Oracle Linux 9 の既定の Python 3.9 でビルドが失敗する | 作業中摘出 | 中 | 未着手 |
| BL-003 | systemd の実機検証手順の一時ディレクトリが SELinux の Enforcing で使えない | 作業中摘出 | 低 | 対応済み (継続案件 261226-cplat-service-suspend) |
| BL-004 | アカウントとセッションの実機検証手順の付録のプログラムが、Linux の M9 でサービスを開始できない | 作業中摘出 | 中 | 対応済み (継続案件 261226-cplat-service-suspend) |
| BL-005 | 相互接続試験の逆向きとフロー制御のシナリオを、Windows で実行していない (所管: porter) | 検討時見送り | 低 | 対応済み (継続案件 261212-porter-packet-trace) |

## BL-001 依存先の app が生成したヘッダーの変化で再コンパイルされない

### 概要と問題点

- **現状の事象**: makefw は依存先の app のヘッダー (例: `app/zlib/prod/include`) を `-isystem` で読み込みます。GCC の `-MMD` はシステムのヘッダーを依存関係の記録 (`.d`) に載せないため、依存先の app がヘッダーを生成し直しても、それを使うオブジェクトが再コンパイルされません。cmk-lab1 では、1 回目の make の途中の zlib のヘッダーでコンパイルした `app/cplat/prod/libsrc/cplat/compress/obj/compress.o` が残り、2 回目の make で zlib のヘッダーを生成し直した後も使われました。その結果、`libcplat.so` が zlib にない名前 (`zlib_app_inflateInit2`、`zlib_app_deflateInit2`) を参照し、cplat を使う実行ファイルのリンクが失敗しました。`compress.c` を作り直すと、正しい名前 (`zlib_app_inflateInit2_` など) を参照して成功しました。WSL の `compress.d` にも zlib のヘッダーは載っていません。
- **本来あるべき姿**: 依存先の app のヘッダーが変わったら、それを使うオブジェクトが再コンパイルされること。

### 経緯と見送り理由

- **摘出契機**: cmk-lab1 のルートの make のやり直しで、リンクの失敗を調べて発見しました (2026-12-20)。
- **今回の見送り理由**: makefw の依存関係の扱いの変更であり、この案件 (検証機での確認) の範囲外です。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- 依存先の app (zlib、openssl、cjson など) を更新した後の差分ビルドで、古いヘッダーでコンパイルしたオブジェクトが残り、リンクの失敗や、構造体の配置の食い違いによる実行時の誤動作が起きるおそれがあります。開発者と CI の差分ビルドに共通です。

### 推奨される対応策

- `-MD` (システムのヘッダーも記録する) へ変える、または依存先の app のヘッダーを `-isystem` ではなく依存関係に載る形で扱い、依存先の app の生成の印 (stamp) をオブジェクトの依存に加えることを検討します。警告の抑止 (`-isystem` の目的) を保つ方法と合わせて、makefw の案件として設計します。

## BL-002 Oracle Linux 9 の既定の Python 3.9 でビルドが失敗する

### 概要と問題点

- **現状の事象**: Oracle Linux 9 の既定の `python3` は 3.9 です。リポジトリのスクリプトは `Path.write_text(newline=...)` (Python 3.10 以降) などを使うため、cmk-lab1 のルートの make で `app/openssl/bin_internal/build_openssl.py` が失敗しました。`python3.12` を入れ、`~/bin` で優先させると通りました。
- **本来あるべき姿**: 必要な Python の版が文書に明記され、満たさない場合は分かりやすい誤りで止まること。

### 経緯と見送り理由

- **摘出契機**: cmk-lab1 の準備 (G0) のルートの make で発見しました (2026-12-20)。
- **今回の見送り理由**: 要件の文書化と版の確認の追加は、この案件の範囲外です。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- Oracle Linux 9 の既定の環境で利用する開発者が、途中のスクリプトの誤りで止まります。CI のイメージは別の Python を使うため、CI では検出されません。

### 推奨される対応策

- 必要な Python の最小の版を、ビルドの前提の文書に記載し、make の最初に版を確かめて、満たさない場合は導入の方法を示して止めます。

## BL-003 systemd の実機検証手順の一時ディレクトリが SELinux の Enforcing で使えない

### 概要と問題点

- **現状の事象**: systemd の実機検証手順 (`app/cplat/docs/service-systemd-manual-verification.md`) は、確認用プログラムを `mktemp -d /tmp/cplatverify.XXXXXX` の一時ディレクトリに置き、`install` が生成する unit の `ExecStart=` からその実行ファイルを起動します。SELinux が `Enforcing` の Oracle Linux 9.9 では、`/tmp` の配下のファイルのラベルが `user_tmp_t` のため、systemd が実行ファイルを起動できず、`status=203/EXEC` (`Failed to locate executable ...: Permission denied`) になります。起動回数の制限 (S2) の数え方は同じですが、`on_start` に到達しないため、手順書の期待 (`status=10`) と異なります。
- **本来あるべき姿**: SELinux が有効な環境でも、手順書のとおりに実行して期待どおりの結果が得られること。たとえば、準備の節で実行ファイルのラベルを `bin_t` に変える (`chcon -t bin_t`) 手順か、SELinux の状態を確かめる手順を示すこと。

### 経緯と見送り理由

- **摘出契機**: G4 で、cmk-lab1 (SELinux は `Enforcing`) で S2 を実施した際に発見しました (2026-12-21)。`chcon -t bin_t` で実行ファイルのラベルを変えて、手順書のとおりの結果を得ました。
- **今回の見送り理由**: この案件では、手順書は「結果の記録」の節だけを変える定めです。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響範囲**: systemd の実機検証手順のうち、`install` で unit を登録して systemd から起動する項目 (S1、S2、S3、S5 の (3)、S7)。WSL の Oracle Linux 8 (SELinux が無効) では起きません。
- **放置リスク**: SELinux が有効な Linux で手順を実行した人が、cplat の不具合と誤って判断するおそれがあります。

### 推奨される対応策

- 手順書の「準備」の節に、SELinux が `Enforcing` の場合の扱い (実行ファイルへの `chcon -t bin_t`、または一時ディレクトリの場所の変更) と、その確かめ方 (`getenforce`) を加えます。

### 継続作業での経緯と対処

- 2026-12-26: [261226-cplat-service-suspend](../../../../cplat/docs/prompts/current/261226-cplat-service-suspend-overview.md) で検討を始めました。
- 2026-12-26: 手順書の準備に、実行ファイルのラベルを変える手順を加えました。SELinux が Enforcing の Oracle Linux 9.9 で、S1、S2、M9 を実施できました。

## BL-004 アカウントとセッションの実機検証手順の付録のプログラムが、Linux の M9 でサービスを開始できない

### 概要と問題点

- **現状の事象**: `app/cplat/docs/account-session-manual-verification.md` の付録の `cplatverify` は、`service-events` で `cplat_service_prepare_run()` を呼ばずに `cplat_service_run()` を呼びます。Linux では `SIGHUP` がブロックされていないためイベント監視スレッドを起動できず、`CPLAT_ERR_UNKNOWN` (終了コード 1) で終わります。記録の出力先がないため、理由は表示されません。また、時間切れの表示が、手順書の期待は `wait: result=-12 (CPLAT_ERR_TIMEOUT)` ですが、実際は `wait: result=-12 ((other))` です。M6 の手順 4 の表示の例は `detail.domain=2` ですが、実際は `detail.domain=0 detail.code=0` です。
- **本来あるべき姿**: 付録のソースをそのまま使って、手順書のとおりに M9 を実施でき、表示が期待と一致すること。

### 経緯と見送り理由

- **摘出契機**: G4 で M9 (Linux) を実施した際に発見しました (2026-12-22)。`main` の `service-events` の分岐で `cplat_service_prepare_run()` を呼ぶ複製を作ると、期待どおりに動きました。
- **今回の見送り理由**: この案件では、手順書は「結果の記録」の節だけを変える定めです。
- **継続作業での経緯と対処**: 未着手。

### 影響範囲とリスク

- **影響範囲**: 手順書の M9 (Linux)。SELinux が `Enforcing` の環境では、BL-003 と同じく、一時ディレクトリの実行ファイルのラベルの変更も要ります。
- **放置リスク**: 手順を実行した人が、cplat のサービスの不具合と誤って判断するおそれがあります。

### 推奨される対応策

- 付録のソースの `service` と `service-events` の分岐の先頭で `cplat_service_prepare_run()` を呼び、結果コードの名前の表に `CPLAT_ERR_TIMEOUT` を加えます。M6 の手順 4 の表示の例を、実際の値に直します。準備の節に、BL-003 と同じ SELinux の扱いを加えます。

### 継続作業での経緯と対処

- 2026-12-26: [261226-cplat-service-suspend](../../../../cplat/docs/prompts/current/261226-cplat-service-suspend-overview.md) で検討を始めました。
- 2026-12-26: 付録のプログラムを直し、変更を加えずに M9 のサービスを開始できることを、両方の版の Linux で確かめました。

## BL-005 相互接続試験の逆向きとフロー制御のシナリオを、Windows で実行していない (所管: porter)

### 概要と問題点

- **現状の事象**: `app/porter/bin/interop_matrix.py` のうち、`--scenario basic` の既定の向き (`windows-to-wsl`) の 12 組み合わせだけを確かめました。`--direction wsl-to-windows` と、`--scenario flow-control` の両方の向きは実行していません。
- **本来あるべき姿**: スクリプトが用意するすべての向きとシナリオで、結果が記録されていること。

### 経緯と見送り理由

- **摘出契機**: G8 で、対策元の範囲 (元の 12 組み合わせ) を確かめた際に、範囲の外として残りました (2026-12-22)。
- **今回の見送り理由**: 最終仕様で、両方向とフロー制御はこの案件で行わず、起票すると定めています。
- **継続作業での経緯と対処**: 2026-12-26 10:10: 継続案件 [261212 porter の通信記録](../../../../porter/docs/prompts/current/261212-porter-packet-trace-overview.md) の受入条件の確認で、Linux の検証機 (cmk-lab1) と Windows の検証機 (cmk-lab3) の間で実行しました。`basic` の 24 件と `flow-control` の 8 件が、両方の向きですべて成功しました。Windows に WSL がないため、Linux 側の起動だけを SSH に差し替えています。`unicast_raw_group` を組み合わせに加えることは、行っていません。

### 影響範囲とリスク

- **影響範囲**: Windows と Linux の間の porter の通信。
- **放置リスク**: 向きによる違いと、Windows と Linux の間のフロー制御の不具合に気付けません。G6 では、Linux の受信者の受信バッファーが原因の欠落が見つかっています (porter の棚卸しの残課題一覧の BL-013)。

### 推奨される対応策

- `--direction both` で `basic` と `flow-control` を実行し、結果を記録します。同じ機械と同じ手順で、数分で実行できる見込みです。`unicast_raw_group` を組み合わせに加えることも検討します。
