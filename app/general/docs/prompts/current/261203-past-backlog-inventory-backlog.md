<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-25 04:56:31 JST
最終更新エージェント: claude code (session_01KJc53T1R1GDcwNHSVt5a4a)
稼働 OS: Linux (WSL)
上流文書: 転記元の過去の残課題一覧は次の 3 つです。`../past/261016-test-assert-comment-followup-backlog.md`、`../past/261123-remaining-backlog-items-backlog.md`、`../past/261125-consumable-backlog-items-backlog.md`。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。継続案件 (BL-027): `261205-blank-line-migration-overview.md` (全体管理文書)、`261205-blank-line-migration-discussion.md` (検討用 Markdown)、`261205-blank-line-migration-design.md` (最終仕様)。 継続案件 (BL-001): `261205-test-tag-placement-overview.md` (全体管理文書)、`261205-test-tag-placement-discussion.md` (検討用 Markdown)、`261205-test-tag-placement-lightadr.md` (簡易 ADR)、`261205-test-tag-placement-design.md` (最終仕様)。 継続案件 (BL-004、BL-005、BL-006、BL-009、BL-011、BL-012、BL-015): `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md` (全体管理文書)、`../../../../cplat/docs/prompts/current/261205-systemd-live-verification-discussion.md` (検討用 Markdown)、`../../../../cplat/docs/prompts/current/261205-systemd-live-verification-lightadr.md` (簡易 ADR)、`../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` (最終仕様)。 継続案件 (BL-023): `../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-overview.md` (全体管理文書)、`../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-discussion.md` (検討用 Markdown)、`../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-design.md` (最終仕様)。 推進計画 (261211-remaining-backlog-plan): `261211-remaining-backlog-plan-overview.md` (全体管理文書)、`261211-remaining-backlog-plan-design.md` (最終仕様)。 継続案件 P01 (BL-026): `../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-overview.md` (全体管理文書)、`../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-discussion.md` (検討用 Markdown)。 継続案件 P02 (BL-008、BL-016): `261211-ci-windows-job-time-overview.md` (全体管理文書)、`261211-ci-windows-job-time-discussion.md` (検討用 Markdown)。 `../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-design.md` (最終仕様)。 `261211-ci-windows-job-time-design.md` (最終仕様)。 継続案件 (P04): `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md` (全体管理文書)、`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-discussion.md` (検討用 Markdown)。 継続案件 261213-windows-long-path-cplat の最終仕様: `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`。 継続案件 261220-lab-vm-verification (BL-003、BL-007、BL-010、BL-013、BL-014): `261220-lab-vm-verification-overview.md` (全体管理文書)、`261220-lab-vm-verification-discussion.md` (検討用 Markdown)、`261220-lab-vm-verification-lightadr.md` (簡易 ADR)。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261203 過去の残課題の棚卸し (app/general の past の backlog) 残課題一覧

ファイル名: `261203-past-backlog-inventory-backlog.md`

## 案件の識別

案件名: `261203-past-backlog-inventory`  
作成日: `2026-12-03`  
整理状態: 整理済み

この文書は、`app/general/docs/prompts/past/` にある過去の残課題一覧のうち、一覧表の状態が「未着手」のまま残っていた項目を 2026-12-03 に棚卸しし、今も成り立つ課題だけを `current/` へ移管して記録したものです。棚卸しは、各項目の根拠を `origin/main` のコードと正本文書で照合して行いました (読み取りのみで、make とテストは実行していません)。解消済みの項目と、ほかの記録へ転記済みの項目は、過去の一覧表の状態の列だけを更新し、この文書には記載しません。後続の継続作業でこの文書の残課題を対策する場合は、このファイルや記載を削除せず、継続作業の開始時から進行に応じて各項目の状態および経緯と対処を随時更新します。各項目はチケット管理システム (GitHub Issues、Jira など) への起票にそのまま利用できる詳細度・具体性で記載されています。

この文書の範囲外の項目があります。`../past/261125-consumable-backlog-items-backlog.md` の BL-006、BL-008、BL-009 は、継続案件 `261130-consumable-backlog-items-phase2` の対象であり、この文書へ転記していません。`framework/makefw` と `framework/doxyfw` の過去の一覧、および `app/general` 以外の過去の一覧は、別の担当が棚卸しします。

> [!NOTE]
> 「着手前の調査」の節は、2026-12-03 時点の `origin/main` に対する読み取りの調査です。対策や検証を実行した結果ではありません。行番号は `origin/main` の内容に対するものです。

## 残課題一覧

| 課題 ID | 題名 | 摘出元 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | 状態と手順の説明文の関数名に付ける `()` の診断が、「網羅的な点検」を保証していない | 261016 followup の BL-007 | 低 | 対応済み (継続案件 261205-test-tag-placement) |
| BL-002 | マルチキャストの TTL が、実ネットワークのルーター越しで効くかを確かめていない | 261123 の BL-010 | 低 | 未着手 |
| BL-003 | 実運用の負荷下での通信停止の時間を測っていない | 261123 の BL-011 | 中 | 完了 (継続案件 261220-lab-vm-verification) |
| BL-004 | systemd 239 の D-Bus の呼び出しとインヒビター fd を、実 logind で確かめていない | 261123 の BL-014 | 中 | 次フェーズへ転記 (実機でのサスペンドの確認。261205-systemd-live-verification の BL-003) |
| BL-005 | `STOPPING=1` の後に届いた通知の systemd での扱いを確かめていない | 261123 の BL-015 | 低 | 完了 (継続案件 261205-systemd-live-verification) |
| BL-006 | unit の起動回数の制限 (`StartLimitBurst`) を実機で確かめていない | 261123 の BL-016 | 低 | 次フェーズへ転記 (261205-systemd-live-verification の BL-002) |
| BL-007 | Windows のサービスの制御ハンドラーの直列実行を実機で確かめていない | 261123 の BL-017 | 低 | 完了 (継続案件 261220-lab-vm-verification) |
| BL-008 | makefw のコンパイルの並列の予算を、Windows の実機で測っていない | 261123 の BL-018 | 中 | 対応済み (継続案件 261211-ci-windows-job-time) |
| BL-009 | 受入条件 9 の実機確認の包括項目が、個別の項目へ分解された後も残っている | 261123 の BL-019 | 中 | 移管済 (F07 の BL-010、BL-013 と、cplat の 261205-systemd-live-verification の BL-001) |
| BL-010 | 別のアカウントで昇格した場合の出力パイプの接続を、実機で確かめていない | 261123 の BL-021 | 中 | 対応済み (継続案件 261220-lab-vm-verification) |
| BL-011 | イベント監視スレッドの起動失敗と watchdog、`ExecReload` なしのリロード拒否を、systemd の実機で確かめていない | 261123 の BL-022 | 中 | 完了 (継続案件 261205-systemd-live-verification) |
| BL-012 | 切り離したイベント監視スレッドの異常終了 (30 秒超過のコア ダンプと 90 秒の `SIGKILL`) を、実機で確かめていない | 261123 の BL-023 | 中 | 次フェーズへ転記 (261205-systemd-live-verification の BL-001) |
| BL-013 | コンソールへの再接続の後に書き込みが失敗する事象の原因が未特定である | 261123 の BL-025 | 中 | 対応済み (継続案件 261220-lab-vm-verification) |
| BL-014 | SYSTEM アカウントの一時ディレクトリの選択を、実機で確かめていない | 261123 の BL-026 | 低 | 完了 (継続案件 261220-lab-vm-verification) |
| BL-015 | `sd_notify()` がブロックする状態での通知の直列化の待ち時間を、実機で測っていない | 261123 の BL-027 | 中 | 完了 (継続案件 261205-systemd-live-verification) |
| BL-016 | makefw の予算の割り振りの前後で、CI のビルドの所要時間を比べていない | 261123 の BL-032 | 中 | 対応済み (継続案件 261211-ci-windows-job-time) |
| BL-017 | porter-test の出力のテストが、1 回だけ終了コード 127 で失敗した | 261123 の BL-033 | 中 | 未着手 (再発待ち。推進計画の終了時に閉じる) |
| BL-018 | `cplat_remove()` が Windows で `MAX_PATH` 以上の長いパスを削除できない | 261125 の BL-001 | 中 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-019 | 昇格プロセス側の結果のファイルのパスが 780 バイト以上だと受け取れない | 261125 の BL-002 | 低 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-020 | porter-test の一時ファイルのパスの配列が固定長で、一時ディレクトリが長いと保存に失敗する | 261125 の BL-003 | 低 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-021 | `cplat_file_get_path_id()` と `cplat_file_get_id()` が、Windows で 64 ビットのファイル識別子を使い、ReFS で一意とは限らない | 261125 の BL-004 | 低 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-022 | `cplat_path_is_same_file()` が、絶対化すると `MAX_PATH` を超える相対パスを「存在しない」と判定する | 261125 の BL-005 | 低 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-023 | porter-test を子プロセスとして使う結合テストで、待ち受けの失敗の理由が出力に出ない | 261125 の BL-007 | 低 | 対応済み (継続案件 261205-porter-test-diagnostics) |
| BL-024 | cplat の DLL に依存する実行ファイルを、`MAX_PATH` を超えるディレクトリから `\\?\` なしで起動できない | 261125 の BL-010 | 中 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-025 | `mt -outputresource` の単独指定が、既存のマニフェストの `activeCodePage` を消す | 261125 の BL-011 | 低 | 対応済み (継続案件 261213-windows-long-path-cplat) |
| BL-026 | testfw の `allocateTestPort()` が、Windows で新しいテストの実行ファイルごとに Firewall の確認画面を出させる | 261125 の BL-012 | 低 | 対応済み (継続案件 261211-testfw-signature-memory) |
| BL-027 | Git 管理下の製品のコードに、`check_c_blank_lines.py` の指摘が 2,789 件ある | 2026-12-03 の CI 外のチェックの一括実行 | 中 | 対策済み (継続案件 261205-blank-line-migration) |
| BL-028 | testfw のエビデンスで、回数を付けた `[手順 回数=…]` のタグが手順の節に出ない | 継続案件での摘出 | 低 | 未着手 |

## BL-001 状態と手順の説明文の関数名に付ける () の診断が、「網羅的な点検」を保証していない

### 概要と問題点

- **現状の事象**: テストのエビデンス コメントの状態と手順の説明文で、関数名に `()` を付ける規則は、`text_style_jp.py` の常設の診断 (docsfw `2f8fe23`) として導入済みです。ただし診断は、コード中で呼び出し以外に現れる識別子、2 文字以下の名前、大文字の名前などを除外します (`framework/docsfw/bin_internal/text_style_jp_frontends.py:1432`、同 `:1447`)。このため「付け忘れがないこと」を機械的には保証しません。
- **本来あるべき姿**: 説明文の関数名を機械的に判定できる仕組みで点検し、保証する範囲が文書に示されている状態です。

### 影響範囲とリスク

- **影響対象**: 全テストの状態と手順の説明文、`framework/docsfw/bin_internal/text_style_jp_frontends.py` の診断。
- **放置した場合のリスク**: `()` のない関数名が一部残り、表記が揺れます。新たな修正必須箇所が見つかっているわけではありません。

### 推奨される対応策

- **恒久対応案**: 現在の診断の保証範囲を受入条件として明文化するか、除外条件に該当する実例を調べて、実際に付け忘れが確認できた条件だけ診断を拡張します。
- **参考情報**: 後続の検討 (`../past/261016-test-assert-comment-followup2-discussion.md` の Q-014) では、この方式の常設が選択されています。

### 経緯と見送り理由

- **摘出契機**: 作業後の点検 (2026-10-16)。
- **転記元**: `../past/261016-test-assert-comment-followup-backlog.md` の BL-007 (2026-12-03 の棚卸しで転記。常設の診断の導入は解消済みのため、残る「保証範囲」の部分だけを課題にした)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-test-tag-placement` (全体管理文書 `261205-test-tag-placement-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 09:04 に方針を合意しました。現在の診断の範囲を完了条件とし、保証する範囲と対象外の条件を正本 (`framework/docsfw/docs/text_style_jp.md`) に明記します。診断の実装は変更しません。同日に最終仕様 `261205-test-tag-placement-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。 2026-12-08: 継続案件 261205-test-tag-placement で、text_style_jp.md の test-comment-function-paren の説明に、保証する範囲と対象外の条件 (呼び出しが現れない関数を含む) を記載し、実装と一致することを確認した (同案件の AC-15)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 診断の導入は完了しており、残るのは保証範囲の判断だけです。現在も除外条件があり、「網羅的」とは言えません。
- **対策の選択肢**:
    - 案 A: 現在の検出範囲を受入条件とし、「網羅的な点検」という元の記述を整理して完了扱いにする。文書だけの小変更です。
    - 案 B: 除外条件に該当する実例を調べ、実際の付け忘れが確認できた条件だけ診断を拡張する。診断と単体テストの小〜中規模の変更です。
    - 案 C: C/C++ の構文・型情報を使って関数名を収集する仕組みへ置き換える。大規模で、保守費用が増えます。
- **推奨案**: 案 A。合意済みの診断は実装されています。完全性を新たな要求にする場合は、まず案 B で検出漏れの実在と対応費用を確かめます。
- **着手前に確認する事項**:
    - 完了条件をどうするか。A: 合意済みの診断の実装で十分とする (推奨)、B: 除外対象も追加調査する、C: 構文解析による網羅性を求める。
    - 調査範囲をどうするか。A: エビデンス タグの説明だけ (推奨。現行の診断の対象に合わせる)、B: 通常のコメントも含める。
- **検証の環境と方法**: 案 A は、正本文書・実装・後続の合意の静的な照合で確認できます。案 B を選ぶ場合は、除外条件ごとの診断用の入力と実在するコメントを照合し、Linux と Windows の Python で局所検証します。改行と文字コードの差も確認します。専用の実機、管理者権限、別ユーザーは不要です。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- 除外条件は `_find_cpp_function_paren_findings` (`text_style_jp_frontends.py` の 1426 行目から。条件は 1447〜1450 行目) にあります。同じファイルで呼び出し以外にも現れる識別子、キーワード、すべて大文字の識別子、2 文字以下の識別子に加え、そのファイルのコードに呼び出しが現れない関数 (説明文だけで言及する関数) も対象外です。診断の対象は、エビデンスのタグの説明文 (` - ` の後ろ) だけです。

## BL-002 マルチキャストの TTL が、実ネットワークのルーター越しで効くかを確かめていない

### 概要と問題点

- **現状の事象**: `cplat_socket_set_multicast_ttl()` (`app/cplat/prod/include/cplat/net/socket.h`) と `open_socket_multicast()` (`app/porter/prod/libsrc/porter/api/api_open_paths_udp.c`) の設定値は、`socketTest` の `getsockopt(IP_MULTICAST_TTL)` による読み戻しと `porterSendRecvTest` のループバックの通信で確認しています。実際の NIC、経路、ルーターのマルチキャスト設定による転送は確認していません。
- **本来あるべき姿**: ルーターのある環境で、設定した TTL に応じてマルチキャストのパケットが届く範囲を制御できると確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_socket_set_multicast_ttl()`、`open_socket_multicast()`、マルチキャスト送信を使う環境。
- **放置した場合のリスク**: ルーターを越える実ネットワークで届かない事象が起きたときに、ネットワーク側の転送制限と製品側の設定失敗を切り分けられません。設定と読み戻し、ループバックの送受信は確認済みのため、優先度は低です。

### 推奨される対応策

- **恒久対応案**: TTL 1 と 2 以上で、同一リンクとルーター越しの受信を比べます。NIC ごとのキャプチャで設定の適用を確認し、ネットワークの転送制限と製品の設定失敗を区別します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「cplat のマルチキャストの送信の TTL の設定」と「マルチキャストの送信の TTL の設定」の節。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-010 (2026-12-03 の棚卸しで転記)。名前の似た「porter の UDP のまとめ送り」の BL-010 (コミット `dbc28819`) とは別の項目です。
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P17 に割り当てました (状態: 未着手)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。2 つの関数は `origin/main` に存在し、ルーター越しの転送を確認した記録はありません。
- **対策の選択肢**:
    - 案 A: Linux のネットワーク名前空間 (veth とルーター役の名前空間) で、ルーター越しの転送を再現する。名前空間の作成、マルチキャスト ルーティングの設定、キャプチャが要る中規模の作業です。
    - 案 B: 実機 2 台とルーターで測る。機材の確保が要ります。
    - 案 C: 設定と読み戻しのテストで足りるとして閉じる。
- **推奨案**: 案 A。TTL のしきい値による転送の制御は OS の経路処理であり、NIC の差は結果に影響しません。
- **着手前に確認する事項**:
    - 名前空間での再現を「実ネットワークの確認」の代わりとして受け入れるか。A: 受け入れる (推奨)、B: 実機を要求する。
    - ネットワーク名前空間の作成と、`tcpdump`・`smcroute` の導入 (`dnf`) を許可するか。現在の sudo の許可は、テスト用のユーザーと systemd のユニットの作成と後片付けに限られるため、この作業には別途の許可が要ります。A: 許可を得て実施する (推奨)、B: 許可が得られなければ案 C へ縮小する。
- **検証の環境と方法**: Linux (WSL、Oracle Linux 8.10) で `ip netns` と veth により 3 つの名前空間をつなぎ、中央の名前空間で `ip_forward` を有効にして `smcroute` で転送を設定し、`tcpdump` で IP の TTL を確認します。`ip`、`strace`、`gdb` は導入済みで、`tcpdump` と `smcroute` は未導入です。実際の NIC と物理ルーターの確認は、この環境ではできません (Windows も単一ホストです)。

## BL-003 実運用の負荷下での通信停止の時間を測っていない

### 概要と問題点

- **現状の事象**: `app/porter` の局所結合テスト (`integration/porterSendRecvTest/`、`integration/certificateTest/`、`integration/porterCancelFailureTest/`) は、基本の解除を確認しています。実 NIC、多数ピア、送信バッファーの逼迫、実運用の負荷下での停止時間 (`potr_service_close()` など) は確認していません。
- **本来あるべき姿**: 負荷がかかる環境でも、設定した TCP close の期限 (`tcp_close_timeout`) と待機の解除が想定どおりの時間で終わり、ハンドルとメモリが残らないと確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `app/porter/prod/libsrc/porter/api/potr_service_close.c`、`potr_handle.c`、`thread/potr_recv_thread.c`、`thread/potr_connect_thread.c`。
- **放置した場合のリスク**: 高負荷時に停止が遅れたり、送信バッファーが詰まった状態で資源の回収に時間がかかったりしても、事前に把握できません。

### 推奨される対応策

- **恒久対応案**: UDP の各種別、N 対 1、TCP の複数経路、認証中、相手が読まない状態で停止を反復し、FIN の期限、解除から `join` までの時間、ハンドルとメモリの残留を記録します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「非ブロッキング通信と待機の解除による安全な停止」の節。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-011 (2026-12-03 の棚卸しで転記。設定名は `tcp_close_timeout_ms` から `tcp_close_timeout` へ変わっているため補正した)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P17 に割り当てました (状態: 未着手)。 2026-12-20 17:01: 推進計画の順序を待たずに、継続案件 261220-lab-vm-verification (全体管理文書 `261220-lab-vm-verification-overview.md`) で、4 台の検証機での確認として検討を開始しました (状態: 検討中)。 2026-12-23 02:47: 4 台の検証機で 8,250 回測り、期限の超過は最大 4.6 ms、戻らない close と異常終了は 0 でした。同案件の Q-042 で完了としました (状態: 完了)。証明書方式の TCP の認証中に送信を呼んだ場合の close は含まれず、porter の棚卸しの BL-019 に残っています。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。`potr_service_close()` は存在します。設定名は `tcp_close_timeout` です (`app/porter/prod/include/porter/porter_spec.h:401` から `:425`)。
- **対策の選択肢**:
    - 案 A: 反復する停止の負荷テストを、porter の結合テストの枠に任意実行の試験として追加する。
    - 案 B: 名前空間とトラフィック整形 (`tc`) で送信バッファーの逼迫を作り、手動で測る。
    - 案 C: 実運用の環境が得られるまで保留する。
- **推奨案**: まず案 B で測り、有効と分かれば案 A として定着させます。
- **着手前に確認する事項**:
    - 合格の基準をどう定めるか。A: `tcp_close_timeout` の設定値に対する超過ゼロとし、残留は valgrind と `/proc/self/fd` の数で見る (推奨)、B: 別の基準を定める。
    - 常設のテストに入れるか。A: 時間依存の不安定さを避けるため、手動の測定として記録だけ残す (推奨)、B: 任意実行の試験として入れる。
    - 名前空間と `tc` の作成は、現在の sudo の許可の範囲外のため、許可を得るか。
- **検証の環境と方法**: Linux (WSL) で、名前空間と `tc` により帯域と遅延を絞った経路を作り、`porterSendRecvTest` と `porterCancelFailureTest` を土台に測ります。Windows の実 NIC の測定はこの環境で単独に行えます (管理者権限は不要ですが、Firewall の確認画面が出る可能性があり、BL-026 と同根です)。

## BL-004 systemd 239 の D-Bus の呼び出しとインヒビター fd を、実 logind で確かめていない

### 概要と問題点

- **現状の事象**: インヒビター ロックの非同期の呼び出し (`request_inhibit_lock_async()`)、期限切れ、取り消し (`cancel_inhibit_request()`)、メッセージ解放後の fd の複製 (`store_inhibit_fd()`)、サスペンドと復帰、シャットダウンの取り消しでの取得と解放は、systemd 239 のソースの読み取りとモックのテストで確認しています。Oracle Linux 8 の実 logind では確認していません。
- **本来あるべき姿**: 実 logind が動く環境で、期限切れ、取り消し、複製した fd の有効性、ロックの取得と解放が期待どおりに動くと確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat/service/service_linux_events.c` の D-Bus と logind の連携処理 (旧記載の `app/service-sample/.../service-sample_linux_events.c` は、案件 `261127-service-commonization` で cplat へ移った)。
- **放置した場合のリスク**: 実機の logind の応答や権限との噛み合いにより、モックのテストでは見つけられない fd の無効化や取得漏れが起きるおそれがあります。

### 推奨される対応策

- **恒久対応案**: 実機で次の 4 点を確認します。(1) logind が応答しない状態で、期限切れのコールバックが `NoReply` で呼ばれ、起動時の同期呼び出しが約 20 [s] 以内に終わること。(2) スロットの解放により、期限切れの前の取り消しがその後のコールバックを起こさないこと。(3) `sd_bus_message_read_basic('h')` で得た fd が、応答の解放の後も複製により有効であること。(4) サスペンドと復帰、シャットダウンの取り消しの流れで、ロックの取得と解放が同期の方式と同じ結果になること。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「運転中の D-Bus の呼び出しの非同期化と期限の明示」の節。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-014 (2026-12-03 の棚卸しで転記。対象のコードの移動に合わせて参照先を補正した)。`app/cplat/docs/prompts/past/261130-cplat-service-backlog.md` の BL-001 (サービス基盤 API の実機確認) と内容が重なります。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: (1) 期限切れと (2) 取り消しは、専用のバスと応答しない偽の logind で確認します (実 logind は止めません)。(3) fd の複製は実 logind で確認します。(4) サスペンドとシャットダウンの取り消しは、専用のバスの上のシグナルの模擬で確認し、実際にサスペンドできる Linux での確認は継続案件の残課題一覧に残します。 2026-12-07 に WSL の systemd 239 で S5 を確かめ、合格しました (偽の logind での同期の期限切れと非同期の NoReply の記録、取り消し、実 logind での delay ロック 2 件と fd の保持、開始と終了での解放と再取得)。結果は 手順書 `app/cplat/docs/service-systemd-manual-verification.md` の S5 に記録しました。 実機でのサスペンドとシャットダウンの取り消しの確認は、継続案件の残課題一覧 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md` の BL-003 へ転記しました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 論理は cplat へ移って残っています (`service_linux_events.c` の `request_inhibit_lock_async` 144 行と 569 行、`cancel_inhibit_request` 143 行と 561 行、`store_inhibit_fd` 140 行と 457 行)。この WSL では systemd 239 が PID 1 で動いており (`systemctl is-system-running` は `running`)、logind も system バスにあります。パスワードなしの sudo も使えます。したがって、`261130-cplat-service-backlog.md` と過去の記録にある「WSL では systemd を確かめられない」という前提は誤りです。
- **対策の選択肢**:
    - 案 A: この WSL の実 logind で、(1) から (3) を確かめる。
    - 案 B: 公開 API の確認用 CLI を、一時 unit (`systemd-run`) で動かして確かめる。
    - 案 C: (4) のサスペンドとシャットダウンの取り消しだけ、専用のバス上の偽の logind で代替する。
- **推奨案**: 案 A と案 B で (1) から (3) を確かめ、(4) は案 C で代替します。
- **着手前に確認する事項**:
    - logind を止めて応答しない状態を作ってよいか。A: 止めずに、専用のバスと偽の logind へ向けて実行する (推奨。OS 全体への影響を避ける)、B: 実 logind を一時的に止める (sudo の許可の範囲外)。
    - (4) の再現をどうするか。A: WSL では実際のサスペンドが起きないため、再現を試みず代替とする (推奨)、B: 実機の別環境を用意する。
- **検証の環境と方法**: Linux (WSL、Oracle Linux 8.10) で、`systemd-inhibit --list` と `busctl --system` により実 logind を観察します。`dbus-daemon --session` による専用のバスで、応答しない logind を模擬します。一時 unit の作成と後片付けは、許可された sudo の範囲です。`strace` と `gdb` は導入済みです。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- cplat 797d22a3 の `service_linux_events.c` での位置: `store_inhibit_fd` は 155 行 (宣言) と 492 行 (定義)、`cancel_inhibit_request` は 158 行と 599 行、`request_inhibit_lock_async` は 159 行と 607 行です。同期の呼び出し `sd_bus_call` は 541 行 (期限 `SVC_INHIBIT_CALL_TIMEOUT_MS` は 10000、52 行)、`sd_bus_open_system` は 1259 行、サスペンドとシャットダウンの解放と再取得は 691〜729 行です。
- 環境 (読み取り): Oracle Linux 8.10、systemd 239-82.0.13.el8_10.19。`systemctl is-system-running` は `running`、`sudo -n true` は成功、`systemd-logind` は active です。`systemd-run`、`systemd-notify`、`busctl`、`systemd-inhibit`、`coredumpctl`、`dbus-daemon`、`strace`、`gdb` は導入済みです。

## BL-005 STOPPING=1 の後に届いた通知の systemd での扱いを確かめていない

### 概要と問題点

- **現状の事象**: `STOPPING=1` の後に `READY=1`、`RELOADING=1`、`WATCHDOG=1` が届いた場合に、systemd が unit の状態をどう扱うかは、資料でも実機でも確認していません。現在の実装は、通知ロックで直列化して後続の通知を送らないことで、この状況をなくしています (`app/cplat/prod/libsrc/cplat/service/service_linux.c` の 197 行、228 行、243 行と `service_linux_events.h` の `cplat_internal_service_linux_events_notify_lock`)。
- **本来あるべき姿**: `STOPPING=1` の後に各通知が届いたときの systemd の状態遷移と watchdog の扱いを実機で確かめ、仕様の根拠として記録した状態です。

### 影響範囲とリスク

- **影響対象**: 通知処理の前提 (`service_linux.c`、`service_linux_events.c`)。
- **放置した場合のリスク**: 将来、通知の仕様を変えるときに、実測のデータがありません。通常の運用では後続の通知を送らないため、影響は小さいです。

### 推奨される対応策

- **恒久対応案**: 実機で `STOPPING=1` の後の各通知を人為的に送り、unit の状態と watchdog の扱い (`STOPPING=1` が watchdog を止めるか) を確認します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「リロードの完了の通知と停止の通知の直列化」の節。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-015 (2026-12-03 の棚卸しで転記。対象のコードの移動に合わせて参照先を補正した)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: `sd_notify()` を直接呼ぶ確認用プログラムを `systemd-run` の一時 unit で動かし、`STOPPING=1` の後の `READY=1`、`RELOADING=1`、`WATCHDOG=1` の扱いを観察して、手順書に記録します。 2026-12-07 に WSL の systemd 239 で S4 を確かめました。STOPPING=1 の後は deactivating (stop-sigterm) へ移り、READY=1、RELOADING=1、WATCHDOG=1 の有無によらず状態は変わらず、watchdog の期限切れも起きません。結果は 手順書 `app/cplat/docs/service-systemd-manual-verification.md` の S4 に記録しました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。後続の通知を送らない仕様は維持されており、実測のデータは不足したままです。
- **対策の選択肢**:
    - 案 A: 実機で `STOPPING=1` の後に各通知を人為的に送る。
    - 案 B: systemd のソースとマニュアルで挙動を確定し、実機確認を省く。
    - 案 C: 後続の通知を送らない仕様なので、閉じる。
- **推奨案**: 案 A。BL-004、BL-006、BL-011、BL-012、BL-015 と同じ実験環境を使うため、追加の費用は小さいです。
- **着手前に確認する事項**:
    - 優先度が低いままでも、ほかの systemd の確認と同時に行うか。A: 同時に行う (推奨)、B: 単独では行わず、案 C で閉じる。
- **検証の環境と方法**: Linux (WSL) で、`Type=notify` の一時 unit (`systemd-run`) に対し、`systemd-notify` または短い C プログラムで `STOPPING=1` の後に `READY=1` と `WATCHDOG=1` を送り、`systemctl status` と journal で確認します。一時 unit の作成と後片付けは、許可された sudo の範囲です。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- cplat 797d22a3 の `service_linux.c` での位置: `READY=1` はロック 197 行と送信 206 行、`STOPPING=1` は送信 232 行、`RELOADING=1` は送信 253 行です。サービス基盤が停止中の通知を抑止するため、確認には `sd_notify()` を直接呼ぶプログラムが要ります。

## BL-006 unit の起動回数の制限 (StartLimitBurst) を実機で確かめていない

### 概要と問題点

- **現状の事象**: サービス基盤が生成する unit の `StartLimitIntervalSec` と `StartLimitBurst` (`app/cplat/prod/libsrc/cplat/service/service_linux.c` の 76 行と 443 行) で、6 回目の起動が拒否される状態の表示 (`start-limit-hit` など) と、`systemctl reset-failed` による復旧を、実機で確認していません。unit 生成の単体テストと `static_assert` で、設定値と条件は確認済みです。
- **本来あるべき姿**: systemd が動く実機で、すぐ失敗するサービスの再起動が約 20 [s] で止まり、`systemctl reset-failed` で起動し直せると確かめた状態です。

### 影響範囲とリスク

- **影響対象**: サービス基盤の `install` の処理 (`service_linux.c`)、`app/service-sample/docs/service-events.md`。
- **放置した場合のリスク**: 対象の systemd 環境で、起動制限の動作や表示が期待と異なっていても、実運用で試すまで気付けません。

### 推奨される対応策

- **恒久対応案**: 起動がすぐに失敗するサービスを `install` し、約 20 [s] で再起動が止まること、`reset-failed` の後に再び起動できることを確認します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「unit の起動の回数の制限の明示」の節。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-016 (2026-12-03 の棚卸しで転記。対象のコードの移動に合わせて参照先を補正した)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: すぐ失敗する定義の確認用プログラムを `cplat-verify-failstart` の名前で `install` し、`start-limit-hit` と `reset-failed` による復旧を確認して、`uninstall` で戻します。 2026-12-07 に WSL の systemd 239 で S2 を確かめました。止まった状態での起動の拒否と reset-failed の後の受け付けは合格しましたが、Result は start-limit-hit ではなく exit-code のままでした。継続案件の残課題一覧の BL-002 に記録しました。 期待と異なった start-limit-hit の扱いは、継続案件の残課題一覧 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md` の BL-002 へ転記しました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。出力と到達可能性の検査はコードにあり、実機での `start-limit-hit` と `reset-failed` の確認の記録はありません。
- **対策の選択肢**:
    - 案 A: 即失敗するサービスを、実際の `install` で登録して確かめる。生成した unit をそのまま使うため、`install` の経路も同時に確認できます。
    - 案 B: 手書きの unit (同じ値) で、systemd の挙動だけを確かめる。
    - 案 C: 見送る。
- **推奨案**: 案 A。確認の後に `uninstall` で戻します。
- **着手前に確認する事項**:
    - `install` の書き込み先 (`/etc/systemd/system` など) を、着手の最初に確認するか。A: 確認し、書き込み先が system の場合は、許可された範囲 (ユニットの作成と後片付け) で実施する (推奨)、B: `--user` の unit で代替できるかを先に調べる。
- **検証の環境と方法**: Linux (WSL、Oracle Linux 8.10) で `systemctl status` と `systemctl reset-failed` を使います。確認の後に `uninstall` で戻し、永続的な変更を残しません。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- cplat 797d22a3 の `service_linux.c` での位置: 到達可能性の検査は 76 行、StartLimit の出力は 448 行です。unit の書き込み先は `SYSTEMD_UNIT_DIR "/etc/systemd/system"` (41 行) で固定のため、`--user` の unit では代替できません。install は root を検査し、`daemon-reload` と `enable` を実行します (344 行、345 行)。
- service-sample はサービス名が `service-sample` 固定で、`on_reload` を持ちます。「すぐ失敗する」条件は service-sample では作れず、公開 API を呼ぶ確認用プログラムが要ります。

## BL-007 Windows のサービスの制御ハンドラーの直列実行を実機で確かめていない

### 概要と問題点

- **現状の事象**: サービスの制御ハンドラーが、サービスのメイン スレッドのディスパッチャーで直列に呼ばれるという読み取りは、公式資料に基づいており、実機では確認していません (`app/cplat/prod/libsrc/cplat/service/service_windows.c` の `service_ctrl_handler`、88 行と 760 行)。Windows の単体テストで、状態報告の順序と通知ロックの抑止は確認済みです。
- **本来あるべき姿**: 長く動く `on_reload` の実行中に `sc stop` を送っても、実機の SCM 上で期待どおりの順序で状態が報告されると確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `service_windows.c`、`app/service-sample` の `svc_dispatch_reload()` (旧記載の `service-sample_windows.c` のパスは、cplat へ移った)。
- **放置した場合のリスク**: 実機の SCM の挙動が資料の読み取りと違った場合に、リロードと停止が重なったときの待機や状態遷移を事前に確認できません。

### 推奨される対応策

- **恒久対応案**: `on_reload` を長く実行している間に `sc stop` を送り、`on_reload` の完了まで STOP が処理されないこと、`SERVICE_STOP_PENDING` の後に `SERVICE_RUNNING` が報告されないことを確認します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「リロードの完了の通知と停止の通知の直列化」の節、[LPHANDLER_FUNCTION_EX](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nc-winsvc-lphandler_function_ex)。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-017 (2026-12-03 の棚卸しで転記。対象のコードの移動に合わせて参照先を補正した)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P15 に割り当てました (状態: 未着手)。 2026-12-20 17:01: 推進計画の順序を待たずに、継続案件 261220-lab-vm-verification (全体管理文書 `261220-lab-vm-verification-overview.md`) で、4 台の検証機での確認として検討を開始しました (状態: 検討中)。 2026-12-22 06:57: 検証機 (Windows 11 24H2) で、`on_reload` を 20 秒実行している間に `sc stop` を送り、`on_reload` の完了まで STOP が処理されず、状態は RUNNING のままで、`STOP_PENDING` の後に `RUNNING` が出ないことを確かめました (状態: 完了)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。実機の確認の記録はありません。手元の Windows (10.0.26300) は管理者権限がないため、`sc create` でサービスを登録できません。
- **対策の選択肢**:
    - 案 A: 管理者権限のある検証用の Windows を用意し、`sc stop` と `on_reload` の重なりを確かめる。
    - 案 B: GitHub Actions の Windows ランナー (管理者権限あり) で、確認用のジョブを手動実行 (`workflow_dispatch`) で回す。
    - 案 C: 公式資料で足りるとして見送る。
- **推奨案**: 案 B。通常の CI には入れません。
- **着手前に確認する事項**:
    - CI に使い捨ての確認ジョブを足してよいか。A: 手動実行だけの確認ジョブとして足す (推奨)、B: 足さず、検証用の Windows の確保を待つ。
    - 結果を「実機」の確認として扱ってよいか。A: 「ランナー上の Windows で確認」と明記して受け入れる (推奨)、B: 検証用の実機を要求する。
- **検証の環境と方法**: CI のランナーで `sc create`、`sc start`、`sc stop` を使い、`on_reload` の完了まで STOP が処理されないことを確認します。手元の Windows では実施できません (管理者権限なし)。

## BL-008 makefw のコンパイルの並列の予算を、Windows の実機で測っていない

### 概要と問題点

- **現状の事象**: makefw の並列の予算 (`framework/makefw/makefiles/_parallel.mk` の `_MAKEFW_RESOLVE_PARALLEL_SHELL` と `_MAKEFW_APP_BUDGET_SHELL` など) が、`cl.exe` と MSBuild の同時のプロセス数を予算 (`MAKEFW_APP_COMPILE_BUDGET`) 以下にすることは、変数の解決の計算 (`test_app_compile_budget.py`) で確認しています。実機の同時プロセス数と空きメモリは測っていません。
- **本来あるべき姿**: CI の Windows のジョブで、ビルド中の `cl.exe` と MSBuild の同時プロセス数が予算以下であること、`C1060` の再試行が増えていないことを実測で確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `framework/makefw` の Windows の並列ビルド、`.github/workflows/ci.yml` の Windows ジョブ (`MAKEFW_CPU_BUDGET: "8"`)。BL-016 と関連します。
- **放置した場合のリスク**: 予算の割り振りで特定の app の並列度が不足したり、同時に動くプロセスがメモリを圧迫して `C1060` の再試行が増えたりしても、検出できません。

### 推奨される対応策

- **恒久対応案**: Windows でビルド中の `cl.exe` の最大数と空きメモリの最小を記録し、予算以下であること、`C1060` の再試行が増えていないことを確認します。BL-016 の結果と合わせて、予算の既定値を見直す材料にします。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「makefw の並列の上限の共有」の節。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-018 (2026-12-03 の棚卸しで転記)。`framework/makefw` の `261125-makefw-backlog` の一覧には転記されていません。
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P02 に割り当てました (状態: 未着手)。 2026-12-11: 推進計画の案件 P02 として継続案件 `261211-ci-windows-job-time` (全体管理文書 `261211-ci-windows-job-time-overview.md`) で検討を開始しました。着手前の調査 (直近の CI の所要時間の集計を含む) を終え、確認項目 Q-001 から Q-005 の回答待ちです (状態: 検討中)。 2026-12-11: 継続案件 `261211-ci-windows-job-time` の最終仕様 (`261211-ci-windows-job-time-design.md`) を作成しました。最終仕様の承認待ちです (状態: 対応中)。 2026-12-14: 継続案件 `261211-ci-windows-job-time` で、CI のランナー (Windows は 4 論理 CPU、16 GB) の CPU 数、メモリ、CPU の型番、リージョン、30 秒ごとのコンパイラのプロセス数と CPU の使用率と空きメモリ、`C1060` の回数を毎回採取するようにし、予算 8 と 12 の実測から Windows の Build の予算を 12 に決めました。根拠は `.github/workflows/ci.yml` のコメントに残しました (状態: 対応済み)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。`_MAKEFW_APP_BUDGET_SHELL` は存在し、CI は `MAKEFW_CPU_BUDGET: "8"` を設定しています (`.github/workflows/ci.yml` の 112 行、140 行、543 行、555 行)。同時プロセス数の実測の記録はありません。
- **対策の選択肢**:
    - 案 A: CI の Windows ジョブに、`cl.exe` の数と空きメモリを一定間隔で記録するサンプリングを一時的に足す。
    - 案 B: 手元の Windows で `make` を動かして測る。
    - 案 C: 実測を見送り、`C1060` の再試行の件数だけを CI のログから集計する。
- **推奨案**: 案 B。手元で測れるため、CI の時間を使いません。結果が必要なら案 A で補います。
- **着手前に確認する事項**:
    - 手元の Windows の論理 CPU 数が CI (4 CPU) と違う点をどう扱うか。A: `MAKEFW_CPU_BUDGET` を 4 に設定して条件を揃える (推奨)、B: 手元の CPU 数のまま測り、CI との差を注記する。
- **検証の環境と方法**: Windows (10.0.26300、一般ユーザー) で、`Get-Process cl` の定期サンプリングと、`framework/makefw/bin_internal/msvc_compile.ps1` の `C1060` 再試行の記録を使います。管理者権限は不要です。並行 make による成果物の破損を避けるため、同じ対象の make は直列で行います。

## BL-009 受入条件 9 の実機確認の包括項目が、個別の項目へ分解された後も残っている

### 概要と問題点

- **現状の事象**: モックやコンテナーで再現できない Windows の長いパス、コンソール、昇格と、Linux の systemd の watchdog、停止などの実機確認を束ねた包括の項目です (`../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-041)。内訳のうち、長いパスと途中の NUL の表示は `261123` の BL-020 と BL-024 で対策済みです。残る確認は、この文書の BL-010 (昇格の出力パイプ)、BL-011 と BL-012 (systemd の起動失敗、watchdog、停止)、BL-013 (コンソール再接続) として個別に起票されています。
- **本来あるべき姿**: 内訳の個別の項目がすべて完了し、期待と異なる結果が新しい残課題として記録された状態です。

### 影響範囲とリスク

- **影響対象**: `app/cplat` の `runtime/module.c`、`runtime/process.c`、`runtime/elevated_process.c`、`win32/file_api.c`、`app/cplat/prod/src/cmd/eventlog-register`、サービス基盤の Linux の実装と unit。
- **放置した場合のリスク**: 個別の項目と二重に追跡され、どちらが正本か分からなくなります。

### 推奨される対応策

- **恒久対応案**: 個別の 4 項目 (BL-010 から BL-013) に吸収し、この項目は「親」として、それらの完了をもって閉じます。個別の項目と重複して追いません。
- **参考情報**: `../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-041、同案件の最終仕様の「実機での確認が要る事項」と「CI でも確かめられない事項」の節。

### 経緯と見送り理由

- **摘出契機**: `../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-041。実機確認は後にする方針 (`../past/261123-remaining-backlog-items-lightadr.md` の LADR-002)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-019 (2026-12-03 の棚卸しで転記。判定は「一部有効」で、内訳の一部が対策済みのため、残る分を個別の項目へ分けて参照する形にした)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。Linux 分。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: Linux 分 (BL-011 と BL-012) の結果だけを反映します。Windows の個別の項目が残るため、この項目は閉じません。 2026-12-07 に、Linux 分の個別の項目 (S1 から S7) を WSL の systemd 239 で確かめました。Windows の個別の項目が残るため、この項目は閉じません。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) で、内訳がすべて個別の項目 (この文書の BL-010、BL-013 と、`app/cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md` の BL-001) として起票済みで、Linux 分の継続案件も完了していることを確認し、移管済として閉じました。以後は個別の項目だけを追います (状態: 移管済)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 一部が成り立ちます。包括の項目としての内訳は、対策済みの BL-020 と BL-024 (261123) を除き、この文書の BL-010 から BL-013 に個別に起票されています。
- **対策の選択肢**:
    - 案 A: 個別の 4 項目に吸収し、この項目は親として、個別の項目の完了で閉じる。
    - 案 B: この項目を単独の確認手順書にまとめ、個別の項目を子として扱う。
- **推奨案**: 案 A。重複して追わないためです。
- **着手前に確認する事項**:
    - 吸収してよいか。A: 吸収する (推奨)、B: 手順書として残す。
- **検証の環境と方法**: 個別の項目に従います。

## BL-010 別のアカウントで昇格した場合の出力パイプの接続を、実機で確かめていない

### 概要と問題点

- **現状の事象**: 名前付きパイプ化 (`app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` で `CreateNamedPipeW` に `FILE_FLAG_FIRST_PIPE_INSTANCE` と `PIPE_REJECT_REMOTE_CLIENTS` を指定し、`GetNamedPipeClientProcessId` で照合し、昇格したプロセスが `SECURITY_SQOS_PRESENT | SECURITY_ANONYMOUS` で開く構成) は実装済みです。別の管理者アカウントでの接続、ACL、PID 照合の実機確認が残っています。
- **本来あるべき姿**: 昇格したプロセスが別のユーザーでも出力を受け渡せ、失敗した場合は利用者に原因が表示されると、実機で確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_elevated_process_run_piped`、`cplat_elevated_process_attach_output_pipes` と、利用側の `eventlog-register` (`app/cplat/prod/src/cmd/eventlog-register/eventlog-register.c`)。
- **放置した場合のリスク**: 別の管理者アカウントで昇格した場合のパイプの作成、接続、アクセス許可の実際の動作を、単体テストでは再現できず、確かめていません。

### 推奨される対応策

- **恒久対応案**: 同一ユーザーと別の管理者アカウントで昇格し、接続と失敗診断 (別の管理者アカウント、パイプのアクセス許可、プロセス ID の照合) を記録します。失敗した場合は、表示された診断と終了コードを新しい残課題として記録します。
- **参考情報**: `../past/261120-source-comment-bl003-remaining-57-design.md` の「実機での確認が要る事項」の 4 (手順 1 から 9)。

### 経緯と見送り理由

- **摘出契機**: `../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-006。対話操作を伴う昇格の実機確認が必要 (`../past/261123-remaining-backlog-items-lightadr.md` の LADR-002)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-021 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P15 に割り当てました (状態: 未着手)。 2026-12-20 17:01: 推進計画の順序を待たずに、継続案件 261220-lab-vm-verification (全体管理文書 `261220-lab-vm-verification-overview.md`) で、4 台の検証機での確認として検討を開始しました (状態: 検討中)。 2026-12-22 07:30: 検証機で、同じ管理者での昇格は合格し、別の管理者の資格情報での昇格は失敗しました。原因は、パイプのアクセス制御が管理者に `FILE_READ_ATTRIBUTES` を許していないことでした。許す権利に加える修正 (app/cplat 5f42b0bd) の後は、登録と解除の両方で、呼び出し元が出力と終了コードを受け取れました。プロセス ID の照合は、一致しないと接続を拒否するため、接続の成功で確かめました (状態: 対応済み)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。`PIPE_REJECT_REMOTE_CLIENTS` と `FIRST_PIPE_INSTANCE` は `origin/main` にあり (`elevated_process.c:1782` ほか)、別の管理者アカウントでの確認の記録はありません。
- **対策の選択肢**:
    - 案 A: 別の管理者アカウントと UAC の対話がある検証機で、手動で確認する。
    - 案 B: CI のランナーで、ローカル ユーザーを作成して別アカウントでの実行を再現する。UAC は無効のため、昇格の対話は再現できません。
    - 案 C: ACL と PID 照合を単体のテストで補い、実機確認を見送る。
- **推奨案**: 案 B と案 C を併用し、昇格の対話が要る部分は検証機の確保まで保留します。
- **着手前に確認する事項**:
    - UAC の対話を伴う確認を、検証機が用意できるまで保留してよいか。A: 保留する (推奨)、B: 検証機の確保を先に依頼する。
- **検証の環境と方法**: 手元の Windows (10.0.26300) は、管理者権限なし、ドメイン未参加、別の一般ユーザーなしのため、実施できません。CI のランナーは UAC が無効で、昇格の経路を実質通らない可能性があります (未確認)。別の管理者資格情報を使える検証機が必要です。

## BL-011 イベント監視スレッドの起動失敗と watchdog、ExecReload なしのリロード拒否を、systemd の実機で確かめていない

### 概要と問題点

- **現状の事象**: Linux のサービス基盤は、イベント監視スレッドの起動に失敗した場合に失敗の終了コードを返し、`on_run` の進行を確かめた場合だけ `WATCHDOG=1` を送る実装です。systemd の実機での起動失敗の記録、`WATCHDOG=1` の途絶による `SIGABRT` と再起動、`ExecReload=` がない unit への `systemctl reload` の拒否は、確認していません。
- **本来あるべき姿**: 実機で、systemd が起動の失敗を記録すること、`WATCHDOG=1` の途絶で `SIGABRT` を送って再起動すること、`ExecReload=` がない unit へのリロードを拒否することを確かめた状態です。

### 影響範囲とリスク

- **影響対象**: `app/cplat/prod/libsrc/cplat/service/service_linux.c`、`service_linux_events.c`。
- **放置した場合のリスク**: systemd の実環境で、起動失敗と watchdog の扱いが意図と違う可能性が残ります。

### 推奨される対応策

- **恒久対応案**: systemd が動作する Linux で、起動失敗の記録と再起動、watchdog による `SIGABRT`、`ExecReload` がない unit のリロード拒否を確認します。
- **参考情報**: `../past/261120-source-comment-bl003-remaining-57-design.md` の「Linux 実機 (systemd 環境) での確認事項」の 1 から 3。

### 経緯と見送り理由

- **摘出契機**: `../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-007。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-022 (2026-12-03 の棚卸しで転記。対象のコードの移動に合わせて参照先を補正した)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: 確認用プログラムを条件ごとの名前 (`cplat-verify-failstart`、`cplat-verify-stall`、`cplat-verify-noreload`) で `install` して確認します。起動の失敗は、`on_start` が失敗を返す条件で確認します。 2026-12-07 に WSL の systemd 239 で S3 を確かめ、合格しました (起動の失敗の記録、READY=1 から 30.18 秒の watchdog の SIGABRT と Result=watchdog、5 秒後の再起動、ExecReload= なしのリロードの終了コード 3 の拒否)。DefaultLimitCORESoft=0 のためコア ダンプは採取されず、journal の SIGABRT の終了の記録を証跡にしました。結果は 手順書 `app/cplat/docs/service-systemd-manual-verification.md` の S3 に記録しました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。起動と watchdog の論理は cplat (`service_linux.c`、`service_linux_events.c`) に残り、実機確認の記録はありません。旧記載の `svc_wait_for_stop` は、cplat の `cplat_service_wait_for_stop` へ移った可能性が高く、着手の最初にコードで再確認します。
- **対策の選択肢**:
    - 案 A: この WSL の systemd で、起動失敗、`WatchdogSec=` 途絶の `SIGABRT`、`ExecReload` なしのリロード拒否を確かめる。
    - 案 B: 即時の確認を見送り、BL-004 から BL-006 と同じ環境で一括して行う。
- **推奨案**: 案 B。同じ環境のため、1 回の実機作業にまとめる方が手間が少ないです。
- **着手前に確認する事項**:
    - 参照する関数名とパスが cplat へ移った後の名前に合うか。A: 着手の最初に記録を更新する (推奨)、B: そのまま着手する。
- **検証の環境と方法**: Linux (WSL、Oracle Linux 8.10) で、`systemd-run` の `Type=notify` と `WatchdogSec=` を使う一時 unit を作って確認します。unit の作成と後片付けは、許可された sudo の範囲です。journal と終了状態で確認します。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- 旧記載の `svc_wait_for_stop` は、公開 API の `cplat_service_wait_for_stop()` (`service.h` の 404 行) です。`ExecReload=/bin/kill -HUP $MAINPID` は、`on_reload` がある場合だけ出力されます (`service_linux.c` の 490 行)。

## BL-012 切り離したイベント監視スレッドの異常終了 (30 秒超過のコア ダンプと 90 秒の SIGKILL) を、実機で確かめていない

### 概要と問題点

- **現状の事象**: イベント監視スレッドの回収が期限 (`SVC_EVENTS_JOIN_TIMEOUT_MAX_MS`、30000 [ms]) を超えた場合に、資源を解放せず `CPLAT_ABORT` で終了させる実装 (`app/cplat/prod/libsrc/cplat/service/service_linux_events.c` の 64 行から 73 行と 335 行) です。停止が 30 秒を超えた場合のコア ダンプと、systemd の停止タイムアウトは確認していません。旧記載の定数名 `SVC_EVENTS_JOIN_TIMEOUT_MS` は、現在は上限と下限の 2 つに分かれ、`static_assert` で systemd の既定の停止タイムアウトより短いことを検査しています。
- **本来あるべき姿**: 30 [s] を超えたときにコア ダンプが出ること、停止が 90 [s] (`TimeoutStopSec=` の既定) を超えたときに systemd が `SIGKILL` を送ることを、実機で確かめた状態です。

### 影響範囲とリスク

- **影響対象**: サービス基盤の Linux の停止の処理 (`service_linux_events.c`、`service_linux_events.h`)。
- **放置した場合のリスク**: 停止の期限超過時の実際の動作が未確認のまま残ります。

### 推奨される対応策

- **恒久対応案**: systemd の実機で、30 秒を超える経路と `TimeoutStopSec` の扱いを確認します。
- **参考情報**: `../past/261120-source-comment-bl003-remaining-57-design.md` の「Linux 実機 (systemd 環境) での確認事項」の 4。

### 経緯と見送り理由

- **摘出契機**: `../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-008。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-023 (2026-12-03 の棚卸しで転記。定数名とパスを補正した)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: `gdb` でイベント監視スレッドを止めて、30 秒の経路と 90 秒の経路を確認します。製品のコードと OS のコア ダンプの設定は変えません。`coredumpctl` に記録されない場合は、journal の終了の記録を証跡にします。 2026-12-07 に S7 を試みましたが、合意した gdb のノンストップ モードでは、continue がほかのスレッドの停止の通知で戻り、プロセスの終了まで待てませんでした。簡易 ADR の LADR-013 により、方法を切り替えずに未確認とし、継続案件の残課題一覧の BL-001 に記録しました。 継続案件の残課題一覧 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md` の BL-001 へ転記しました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。実機確認の記録はありません。この WSL の systemd の既定は `DefaultTimeoutStopUSec=1min 30s` です。
- **対策の選択肢**:
    - 案 A: 停止を 30 秒より遅くする細工を入れた確認用プログラムで、コア ダンプと systemd の `SIGKILL` (90 秒) を確かめる。
    - 案 B: `gdb` で回収の待機を止めて、同じ経路を作る。
    - 案 C: `static_assert` による静的な検査で足りるとして閉じる。
- **推奨案**: 案 B。本番のコードへ細工を入れずに済みます。
- **着手前に確認する事項**:
    - コア ダンプの出力先 (`coredumpctl`、`ulimit -c`) が、この WSL でどう設定されているか。A: 着手時に確かめて記録する (推奨)、B: 設定を変更して採取する (変更は一時的にし、後片付けを行う)。
- **検証の環境と方法**: Linux (WSL) で、90 秒の待ちを含めて約 2 分の確認です。`gdb` は導入済みです。一時 unit の作成と後片付けは、許可された sudo の範囲です。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- `SVC_EVENTS_JOIN_TIMEOUT_MAX_MS` は `service_linux_events.c` の 70 行、回収の待機と `CPLAT_ABORT` は 387〜403 行です。
- コア ダンプの環境 (読み取り): `/proc/sys/kernel/core_pattern` は `|/usr/lib/systemd/systemd-coredump ...`、`systemd-coredump.socket` は active、`DefaultLimitCORE=infinity`、対話シェルの `ulimit -c` は 0、`DefaultTimeoutStopUSec=1min 30s` です。設定の変更なしで `coredumpctl` に記録される見込みですが、実際に記録されるかは未確認です。

## BL-013 コンソールへの再接続の後に書き込みが失敗する事象の原因が未特定である

### 概要と問題点

- **現状の事象**: `app/cplat/prod/libsrc/cplat/console/console.c` の `cplat_console_attach_parent()` による再接続の後に、CRT の書き込み (`printf`、`fprintf`) の失敗と、`ERROR_INVALID_HANDLE` による `cplat_console_write()` の間欠的な失敗が記録されています。原因と再現手順は未特定です。診断ログ (`console_diag_logf()` など) は追加済みで、既知の制限として `app/cplat/prod/libsrc/cplat/console/README.md` と `console.h` に記載されています。コード中にも「再接続後の書き込みで確認した現象の原因は未特定」とあります (`console.c:512`)。
- **本来あるべき姿**: 現象の原因が特定され、回避できるか、回避できない条件が公開ヘッダーの契約として示されている状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_console_attach_parent` で親のコンソールへ再接続した後の、CRT のストリームと `cplat_console_write` の出力 (Windows だけ)。昇格したプロセスの出力をコンソールへ直接書く利用側が該当します。
- **放置した場合のリスク**: 昇格したプロセスの出力が、利用者に表示されないことがあります。回避の手段 (`cplat_elevated_process_run_piped`、`cplat_elevated_process_run_with_result`) を使わない利用側は、対策を判断できません。

### 推奨される対応策

- **恒久対応案**: 昇格と再接続を反復し、`CPLAT_CONSOLE_ATTACH_DIAG=1` で `console_diag_logf` と `GetLastError` を記録して、原因を絞ります。原因が分かった後に、回避の方法を設計するか、回避できない条件を公開ヘッダーの契約へ書くかを決めます。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「cplat のコンソールの診断の記録」の節。

### 経緯と見送り理由

- **摘出契機**: `../past/261120-source-comment-bl003-remaining-57-backlog.md` の BL-011。UAC 対話を伴う間欠的な実機調査は扱わず、診断の追加と既知の制限の記載にとどめた。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-025 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P15 に割り当てました (状態: 未着手)。 2026-12-20 17:01: 推進計画の順序を待たずに、継続案件 261220-lab-vm-verification (全体管理文書 `261220-lab-vm-verification-overview.md`) で、4 台の検証機での確認として検討を開始しました (状態: 検討中)。 2026-12-20 18:07: 継続案件 261220-lab-vm-verification ([全体管理文書](261220-lab-vm-verification-overview.md)) で、Windows の検証機 (cmk-lab3) で、3 種の出力先 (既存のコンソール、新規のコンソール、リダイレクト) ごとに昇格と再接続を 100 回反復し、`CPLAT_CONSOLE_ATTACH_DIAG=1` で診断ログと `GetLastError` を記録して調べることに決まりました。再現して原因が特定できた場合は、その案件で修正を試みます (修正の方法は、原因が分かった時点で確かめてから決めます)。再現しない場合は、反復の条件と回数を記録し、「再発したら診断ログを添えて再起票する」条件を付けて閉じます (既知の制限の記載は変えません)。再現したが原因が分からない場合は、閉じずに、診断ログと反復の結果をこの経緯に記録し、状態を未着手に戻して残します (状態: 検討中)。 2026-12-22 06:57: 検証機で 3 種の出力先のすべてで再現し (100 回のうち 67 から 80 回)、原因を特定しました。`FreeConsole()` の後も CRT の fd 0〜2 が閉じ済みのハンドルの値を持ち、再び使われた値を `_close()` が閉じていました。`FreeConsole()` の前に、元の値と重ならない NUL のハンドルへ付け替える修正 (app/cplat 5f13808c) の後は、3 種 × 100 回のすべてで失敗が 0 回でした。既知の制限の記載は、原因と対策の説明に替えました (状態: 対応済み)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。診断の仕組みは入っており (`console_diag_logf` 系)、原因の特定と回避の判断の記録はありません。
- **対策の選択肢**:
    - 案 A: 一般ユーザーで可能な再接続と出力先 (既存のコンソール、新規のコンソール、リダイレクト) の組み合わせで再現条件を絞り、診断ログと戻り値を比べる。
    - 案 B: 昇格を含む環境を用意し、診断ログを採取して原因を調べる。
    - 案 C: 原因の特定を諦め、既知の制限として契約に記載して閉じる。
- **推奨案**: 案 A を先に行い、昇格が再現条件となる部分は案 B へ分離します。案 A で再現しない場合は、「再発したら診断ログを添えて再起票する」条件を付けて案 C で閉じます。
- **着手前に確認する事項**:
    - 目標をどこまでにするか。A: 原因の特定まで行う、B: 一般ユーザーで再現しない場合は、既知の制限の記載のまま閉じる (推奨)。
- **検証の環境と方法**: Windows 10.0.26300 の一般ユーザーで、診断ログと戻り値を比べます。UAC の昇格は管理者権限がないためできず、昇格を含む確認は別環境が要ります。ほかの Windows ビルドへの一般化はできません。

## BL-014 SYSTEM アカウントの一時ディレクトリの選択を、実機で確かめていない

### 概要と問題点

- **現状の事象**: `cplat_internal_get_temp_dir_w()` (`app/cplat/prod/include_internal/cplat/crt/temp_dir_internal.h`) と、その呼び出し元 (`cplat_path_get_temp_dir()`、`cplat_fopen_temp()`、`build_console_diag_log_path()`、`runtime/elevated_process.c`) について、`GetTempPath2W` の有無と `SystemTemp` の設定に応じた選択は、公式資料と差し替えによる試験 (`tempDirTest`) で扱っています。SYSTEM アカウントでの実行は確認していません。
- **本来あるべき姿**: 実機の SYSTEM アカウントで実行したときに、`SystemTemp` と `GetTempPath2W` の有無に応じて OS が期待どおりの場所を選ぶと確かめた状態です。

### 影響範囲とリスク

- **影響対象**: 上記の関数と、SYSTEM アカウントで動作するプロセス。
- **放置した場合のリスク**: 実機の選択が資料の記載と違った場合に、一時ファイルや診断ログの出力先が想定とずれるおそれがあります。

### 推奨される対応策

- **恒久対応案**: SYSTEM で `SystemTemp` の設定あり・なしを確認し、取得機能がない Windows の代替 (`GetTempPathW`) と、SYSTEM 以外の昇格済みプロセスの選択も記録します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「cplat の一時ディレクトリの取得の集約」の節、[GetTempPath2W](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-gettemppath2w)、[GetTempPathW](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-gettemppathw)。

### 経緯と見送り理由

- **摘出契機**: 最終仕様の検討時に見送り (261123)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-026 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P15 に割り当てました (状態: 未着手)。 2026-12-20 17:01: 推進計画の順序を待たずに、継続案件 261220-lab-vm-verification (全体管理文書 `261220-lab-vm-verification-overview.md`) で、4 台の検証機での確認として検討を開始しました (状態: 検討中)。 2026-12-22 06:57: 検証機で、SYSTEM では `SystemTemp` の設定のありとなしの両方で `cplat_path_get_temp_dir()` が `GetTempPath2W` と同じ場所を返し、SYSTEM 以外の昇格したプロセスと制限付きのプロセスでは利用者の一時ディレクトリを返すことを確かめました。`GetTempPath2W` がない Windows での代替の経路は、検証機の OS では確かめられません (状態: 完了)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。`cplat_internal_get_temp_dir_w` は `origin/main` に残り、SYSTEM での実行確認の記録はありません。
- **対策の選択肢**:
    - 案 A: 管理者権限のある環境で、SYSTEM として確認用プログラムを動かす。
    - 案 B: CI のランナー (管理者権限あり) で、SYSTEM のスケジュール タスク (`schtasks /ru SYSTEM`) として確認する。追加のツールは要りません。
    - 案 C: 公式資料と差し替えテストで足りるとして閉じる。
- **推奨案**: 案 B。手元の環境に案 A の条件がないためです。
- **着手前に確認する事項**:
    - CI に使い捨ての確認ジョブを足してよいか。A: 手動実行 (`workflow_dispatch`) だけの確認ジョブとして足す (推奨)、B: 検証用の Windows の確保を待つ。
- **検証の環境と方法**: 手元の Windows (10.0.26300) は管理者権限がなく、SYSTEM を作れません。CI のランナーで、`SystemTemp` の設定あり・なしを確認します。

## BL-015 sd_notify() がブロックする状態での通知の直列化の待ち時間を、実機で測っていない

### 概要と問題点

- **現状の事象**: サービス基盤は、通知のロックを持ったまま `sd_notify()` を呼びます (`app/cplat/prod/libsrc/cplat/service/service_linux.c` の 197 行、228 行、243 行)。systemd の通知のソケット (`NOTIFY_SOCKET`) が詰まって `sd_notify()` がブロックした場合に、停止やリロードの処理がどれだけ待つかは、モックのテストだけで確認し、実機では確認していません。ブロックし得る条件と結果は、文書と Doxygen に明記済みです。
- **本来あるべき姿**: `sd_notify()` がブロックする状態を実機で作り、停止やリロードが待つ時間と watchdog による終了の扱いを、記録した状態です。

### 影響範囲とリスク

- **影響対象**: サービス基盤の通知処理 (`service_linux.c`、`service_linux_events.c`)。
- **放置した場合のリスク**: 通知のソケットが詰まったときに、`STOPPING=1` や `WATCHDOG=1` が通知ロック待ちになり、`TimeoutStopSec=` や `WatchdogSec=` で終了させられるまでの実際の待ち時間が未確認のまま残ります。

### 推奨される対応策

- **恒久対応案**: 通知の受信を遅らせる条件 (受信側を止めるなど) を作り、停止とリロードの時間と、watchdog の扱いを記録します。
- **参考情報**: `../past/261123-remaining-backlog-items-design.md` の「リロードの完了の通知と停止の通知の直列化」の節、`app/service-sample/docs/service-events.md`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261123 の作業 WBS 4.5.8)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-027 (2026-12-03 の棚卸しで転記。対象のコードの移動に合わせて参照先を補正した)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-systemd-live-verification` (全体管理文書 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 12:40 に全 11 問の回答に基づく方針を合意し、最終仕様 `../../../../cplat/docs/prompts/current/261205-systemd-live-verification-design.md` を作成しました (状態: 対応中。最終仕様の承認待ち)。合意した方針: 受信しない専用のソケットを `NOTIFY_SOCKET` に指定し、確認用プログラムを systemd の外で動かして、停止とリロードの待ち時間を測ります。systemd 本体の通知のソケットは詰まらせません。 2026-12-07 に WSL の systemd 239 で S6 を測りました。受信の待ち行列を満たした状態で、リロードはイベント監視スレッドが、停止はメイン スレッドが sendmsg でブロックし、120 秒を超えて待ち続け、受信の再開から 0.1 秒以内に進みました。結果は 手順書 `app/cplat/docs/service-systemd-manual-verification.md` の S6 に記録しました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。通知ロックを持ったまま通知を送る作りは、cplat へ移って維持されています。ブロックした場合の待ち時間は未測定です。
- **対策の選択肢**:
    - 案 A: 専用の Unix データグラム ソケットを `NOTIFY_SOCKET` に指定し、受信バッファーを満たして、停止とリロードの待ち時間を測る。
    - 案 B: `strace` で、ブロックする `sendmsg` を観測するだけにする。
- **推奨案**: 案 A。ただし systemd 本体の通知ソケットは詰まらせず、専用のソケットで代替します。
- **着手前に確認する事項**:
    - systemd 自体の通知ソケットを詰まらせてよいか。A: 詰まらせず、専用のソケットで模擬する (推奨。WSL の systemd 全体への影響を避ける)、B: systemd 本体の通知ソケットで測る。
- **検証の環境と方法**: Linux (WSL、Oracle Linux 8.10) で、専用のソケットを `NOTIFY_SOCKET` に指定して、停止とリロードの待ち時間を測ります。`strace` は導入済みです。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- 通知の送信の位置は、BL-005 の追記 (2026-12-05) のとおりです。

## BL-016 makefw の予算の割り振りの前後で、CI のビルドの所要時間を比べていない

### 概要と問題点

- **現状の事象**: makefw が app の間でコンパイルの予算を割り振るようにした後、CI の Linux (ol8) のビルドの所要時間が、約 160 分 (コミット `5542b692`) から約 188 分 (コミット `0f3dd230`) になりました。2 つの実行の間にテストが数百ファイル加わったため、割り振りだけの影響とは切り分けられていません。CI の Windows (4 CPU) では、同時に動く app の並列度がそれぞれ 1 になります。
- **本来あるべき姿**: 同じ条件で割り振りあり・なしの所要時間を比べ、割り振りが CI の所要時間へ与える影響を把握したうえで、適切な既定値を設定している状態です。

### 影響範囲とリスク

- **影響対象**: `framework/makefw` の予算の割り振り、`.github/workflows/ci.yml` の Linux と Windows のビルド。BL-008 と関連します。
- **放置した場合のリスク**: 割り振りで CI のビルド時間が延びていても、テスト数の増加と切り分けられず、予算の既定値を見直す機会を逃します。

### 推奨される対応策

- **恒久対応案**: 同じコミットで、割り振りあり・なしの CI の所要時間を比べ、必要なら予算の既定値を見直します。BL-008 の結果と合わせて判断します。
- **参考情報**: `../past/261123-remaining-backlog-items-overview.md` の作業 WBS 4.5.9 と 4.5.10、コミット `5542b692` と `0f3dd230`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261123 の作業 WBS 4.5.10)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-032 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P02 に割り当てました (状態: 未着手)。 2026-12-11: 推進計画の案件 P02 として継続案件 `261211-ci-windows-job-time` (全体管理文書 `261211-ci-windows-job-time-overview.md`) で検討を開始しました。着手前の調査 (直近の CI の所要時間の集計を含む) を終え、確認項目 Q-001 から Q-005 の回答待ちです (状態: 検討中)。 2026-12-11: 継続案件 `261211-ci-windows-job-time` の最終仕様 (`261211-ci-windows-job-time-design.md`) を作成しました。最終仕様の承認待ちです (状態: 対応中)。 2026-12-14: 継続案件 `261211-ci-windows-job-time` で、変更前の 6 回と変更後の 3 回以上の CI の所要時間を、変更していない app のビルド時間を指標にした相対時間でも比べ、結果を同案件の全体管理文書の「反映と検証の記録」に残しました (状態: 対応済み)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は成り立ちます。予算の導入 (makefw の `b7e48cb`、`a697793`) と、CI の `MAKEFW_CPU_BUDGET: "8"` は存在します。同一コミットでの所要時間の比較の記録はありません。
- **対策の選択肢**:
    - 案 A: 同じコミットで、割り振りあり・なしの CI を 2 回回して比べる。
    - 案 B: 過去の CI の実行履歴 (`gh run list` の所要時間) を、予算の導入の前後で集計する。テスト数の増加の補正が要ります。
    - 案 C: 所要時間の悪化を許容範囲として閉じる。
- **推奨案**: まず案 B で傾向を見て、必要なら案 A を行います。案 B は、テスト数の増加と切り分けにくいためです。
- **着手前に確認する事項**:
    - CI を余分に 2 回回す費用 (1 回が約 3 時間) をかけてよいか。A: まず案 B の集計だけを行い、判断材料が足りない場合に再度確認する (推奨)、B: 案 A を直ちに行う。
- **検証の環境と方法**: GitHub Actions だけです (ローカルでは再現できません)。案 B の `gh run view` と `gh run list` は読み取りですが、この調査では実行していません (ネットワークと認証の要否は未確認です)。

## BL-017 porter-test の出力のテストが、1 回だけ終了コード 127 で失敗した

### 概要と問題点

- **現状の事象**: `app/porter/test/src/cmd/porterTestOutputTest` の `help_returns_exit_failure_when_print_or_stream_fails` が、Windows の全体のテストの最初の実行で終了コード 127 (実行体が起動できない) で失敗しました。共有のライブラリの作り直しが落ち着いた後の再実行では成功しました (2026-11-24、実装の担当の報告)。原因は未確定で、並行のビルドで DLL が作り直されている途中に当たった可能性があります。
- **本来あるべき姿**: 共有ライブラリの更新と実行体の起動が競合せず、どの実行でも終了コード 127 が起きない状態です。

### 影響範囲とリスク

- **影響対象**: `app/porter/test/src/cmd/porterTestOutputTest`、および Windows で共有ライブラリを参照しながら並行でビルドとテストを動かす構成。
- **放置した場合のリスク**: 並行ビルドのタイミングによって実行体が起動できず、変更と無関係にテストが失敗する可能性があります。

### 推奨される対応策

- **恒久対応案**: 再発した場合は、そのときの DLL の更新時刻と、実行体の起動の失敗の理由を記録します。
- **参考情報**: `app/porter/test/src/cmd/porterTestOutputTest`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (2026-11-24、実装の担当の報告)。
- **転記元**: `../past/261123-remaining-backlog-items-backlog.md` の BL-033 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) で、再現せず再発の記録もないことから、推進計画の終了時に再発の記録がないことを確かめて対策不要として閉じると決めました (状態: 未着手 (再発待ち))。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 対象のテストは `origin/main` に存在します (6 ファイル)。再発の報告や調査の記録はありません。
- **対策の選択肢**:
    - 案 A: 現状のまま、再発したら調査する (記録の方針)。
    - 案 B: 実行体の起動の失敗理由 (終了コード 127 の時点の DLL の更新時刻など) を、テストの失敗時に自動で出力する仕組みを足す。
    - 案 C: 再発しないまま一定期間が過ぎたら閉じる。
- **推奨案**: 案 C と案 A の組み合わせです。期限付きで監視し、再発したら案 B を行います。
- **着手前に確認する事項**:
    - 閉じる条件をどうするか。A: 次回以降の Windows の全体テストを 5 回以上通して再発しなければ閉じる (推奨)、B: 期間 (1 か月など) で閉じる。
- **検証の環境と方法**: Windows のローカルで、DLL の作り直しと並行して `porterTestOutputTest` を繰り返し動かせます (管理者権限は不要です)。並行 make による成果物の破損に注意し、同じ対象の make は直列で行います。

## BL-018 cplat_remove() が Windows で MAX_PATH 以上の長いパスを削除できない

### 概要と問題点

- **現状の事象**: `app/cplat/prod/libsrc/cplat/crt/stdio.c` の `cplat_remove()` は、Windows の分岐 (386 行) で `wchar_t wpath[PLATFORM_PATH_MAX]` (260 要素) の固定長の配列へ UTF-8 のパスを変換し、`_wremove()` へ渡します。`MAX_PATH` 文字以上のパスは変換が失敗し、`-1` を返します。`cplat_fopen_temp()` は、一時ディレクトリが長い場合に拡張パス (`//?/C:/...`) の `path_out` を返しますが、そのパスを `cplat_remove()` へ渡しても削除できません。この制限は `app/cplat/prod/include/cplat/crt/stdio.h` (527 行付近) と `app/cplat/docs/api-cheatsheet.md` (140 行) に明記済みです。同じ固定長の配列は、`cplat_fopen()` (67 行)、`cplat_freopen()` (139 行)、`cplat_rename()` にもあります。
- **本来あるべき姿**: `cplat_fopen_temp()` が返した `path_out` を、そのまま `cplat_remove()` へ渡して削除できる状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_remove()`、`cplat_fopen()`、`cplat_freopen()`、`cplat_rename()`、および長いパスの一時ファイルを削除する利用側。
- **放置した場合のリスク**: 利用者に、`DeleteFileW()` などの Windows 固有の削除の迂回策を求め続けます。

### 推奨される対応策

- **恒久対応案**: パスの長さに応じた領域を確保し、絶対化と拡張パスへの変換を、cplat の内部の共通処理へまとめます。BL-022 と同じ変更で適用します。
- **参考情報**: [Maximum Path Length Limitation](https://learn.microsoft.com/en-us/windows/win32/fileio/maximum-file-path-limitation)、`app/cplat/prod/include_internal/cplat/crt/temp_file_internal.h`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U7、2026-11-26)。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-001 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、crt 全体を長いパスに対応させ、拡張パスの形の入力も受け付ける方針に合意しました (LADR-003)。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: CRT のラッパーのパスの変換を、長さの上限のない共通の内部処理に置き換えました。`cplat_remove()` は、260 文字以上のパスのファイルを削除できます。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は現在も成り立ちます。`stdio.c:386` は固定長の `wpath` を使い、`stdio.h:527` と `api-cheatsheet.md:140` に制限の記載が残っています。
- **対策の選択肢**:
    - 案 A: 内部の共通変換処理で必要量を確保し、絶対化と拡張パスへの変換を統一する。`fopen`、`freopen`、`rename` への適用範囲も同時に決める中規模の変更です。
    - 案 B: `cplat_remove()` だけを長いパスに対応させ、ほかの CRT ラッパーは別案件にする。小規模ですが、同じ制約が残ります。
- **推奨案**: 案 A。BL-022 と共通化します。
- **着手前に確認する事項**:
    - 対象をどこまでにするか。A: 同じ固定長の配列を使う CRT の API 群にする (推奨)、B: 削除だけにする。
    - ファイルと空ディレクトリに対する既存の `remove()` の意味を維持する (確認事項ではなく制約です)。
- **検証の環境と方法**: Windows 10.0.26300 の一般ユーザーが所有する一時ディレクトリで、260 文字の境界、非 ASCII、相対パス、拡張パスを確認します。管理者権限による設定変更は前提にしません。Linux (WSL) では既存の削除の動作とエラーの伝達を確認します。Linux/GCC と Windows/MSVC の双方で局所テストを行います。

## BL-019 昇格プロセス側の結果のファイルのパスが 780 バイト以上だと受け取れない

### 概要と問題点

- **現状の事象**: `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` は、昇格プロセス側の結果の報告先のパスを、固定長の配列 `s_result_target_path[PLATFORM_PATH_UTF8_MAX]` (320 行) に保持します。`PLATFORM_PATH_UTF8_MAX` は Windows で `MAX_PATH * 3` = 780 バイトです (`app/cplat/prod/include/cplat/crt/path.h` の 81 行)。`--cplat-result-file=` の値が配列長以上の場合は拒否されます (960 行付近)。結果のファイルは `cplat_internal_create_temp_file_w()` が作るため、長い一時ディレクトリでは `\\?\` 付きの長いパスになり得ます。UTF-8 で 780 バイトを超えると、昇格プロセスは結果を返せません。
- **本来あるべき姿**: 結果のファイルのパスの長さが、受け取る側の固定長の配列で制限されず、Windows のパスの上限までの長さを受け取れる状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_elevated_process_extract_result_target()`、`cplat_elevated_process_run_with_result()`、結果を返す昇格プロセスを使う app。
- **放置した場合のリスク**: UTF-8 で 780 バイトを超える一時ディレクトリの環境で、昇格プロセスが結果を返せません。失敗は `CPLAT_ERR_BUFFER_TOO_SMALL` として検出でき、データの破壊は伴いません。

### 推奨される対応策

- **恒久対応案**: 静的な配列をやめ、`value_len + 1` バイトを動的に確保した領域に保持します。確保の失敗は `CPLAT_ERR_OUT_OF_MEMORY` 相当で通知します。長い一時ディレクトリを使う `elevatedProcessTest` のテストを追加します。
- **参考情報**: `app/cplat/prod/include/cplat/crt/path.h` の `PLATFORM_PATH_UTF8_MAX`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U7、2026-11-26)。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-002 (2026-12-03 の棚卸しで転記。行番号は `origin/main` に合わせて補正した)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、報告先のパスを動的に確保し、cplat の内部の終了処理で解放する方針に合意しました (LADR-004)。実際の昇格を含む往復は検証機で確かめます (LADR-010)。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: 昇格プロセスの報告先のパスを、長さに合わせて確保するようにしました。cmk-lab3 で、実際に昇格した場合の受け取りも確かめました。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は現在も成り立ちます (`elevated_process.c:320` と `:960`、`path.h:81`)。
- **対策の選択肢**:
    - 案 A: 受け取った値を動的に保持し、再設定時と使用終了時の解放規則を定める。
    - 案 B: 明示した上限まで固定長の配列を拡張する。
- **推奨案**: 案 A。固定長を広げるだけでは、別の長さで同じ制約が残ります。
- **着手前に確認する事項**:
    - 保持領域の寿命をどうするか。A: 繰り返しの呼び出しも扱える、明示的な終了処理で解放する (推奨)、B: 結果の書き込みの後に解放する。
    - パス単体とは別に、起動引数全体の長さの制約を確認する。
- **検証の環境と方法**: Windows (10.0.26300) で、779、780、781 バイトの境界、非 ASCII、再設定、確保の失敗、非昇格で呼べる抽出と書き込みの経路を確認します。実際の昇格を含む往復の確認は、管理者権限がない現在の環境では完了できず、管理者資格情報を使える別環境が要ります (BL-010 と同じ条件です)。

## BL-020 porter-test の一時ファイルのパスの配列が固定長で、一時ディレクトリが長いと保存に失敗する

### 概要と問題点

- **現状の事象**: `app/porter/prod/src/cmd/porter-test/porter-test.c` は、受信したバイナリ データの保存で `char tmp_path[PLATFORM_PATH_MAX]` (1067 行) を `cplat_fopen_temp()` の `path_out` に渡します。Windows の `PLATFORM_PATH_MAX` は 260 バイトです。一時ディレクトリが長く `path_out` に収まらない場合、`cplat_fopen_temp()` は作成したファイルを削除して `NULL` を返すため、保存に失敗します。保存の失敗の出力は、原因 (パスが長いこと) を示しません (詳細エラーを受け取っていません)。失敗時の削除も CRT の `remove()` です (1090 行)。
- **本来あるべき姿**: 一時ディレクトリが長くても受信データを保存できる状態、または保存できない場合にパスの長さが原因だと分かる出力をする状態です。

### 影響範囲とリスク

- **影響対象**: `porter-test` のバイナリ データの受信の保存の経路。
- **放置した場合のリスク**: 長い一時ディレクトリの環境で、`porter-test` がバイナリ データを保存できません。対象はテスト用のコマンドで、作ったファイルは削除され、残骸は残りません。

### 推奨される対応策

- **恒久対応案**: `tmp_path` を `PLATFORM_PATH_UTF8_MAX` の大きさにします。パスの長さが原因の失敗が分かるよう、`cplat_fopen_temp()` の `detail_out` を受け取って出力へ含めます。削除は、BL-018 が解消するまで `cplat_remove()` でも拡張パスを削除できないため、BL-018 の対策と合わせて見直します。
- **参考情報**: `app/cplat/prod/include/cplat/crt/stdio.h` の `cplat_fopen_temp()`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U7、2026-11-26)。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-003 (2026-12-03 の棚卸しで転記。行番号は `origin/main` に合わせて補正した)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、porter-test の領域を拡張パスの上限まで広げ、長い一時ディレクトリでの porter の結合テストを加える方針に合意しました (LADR-005)。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: porter-test の一時ファイルのパスを、長いパスを格納できる領域で受け取るようにしました。cmk-lab3 で、`TMP` が 246 から 1,000 文字の場合の保存、保存先の表示、失敗した後の削除を確かめました。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は現在も成り立ちます (`porter-test.c:1067` の固定長の配列、`:1068` の詳細エラーを受け取らない呼び出し、`:1090` の `remove()`)。
- **対策の選択肢**:
    - 案 A: 必要量を扱える一時ファイルの API を整備し、`porter-test` で利用する。
    - 案 B: 配列を拡大し、詳細エラーの表示と削除の処理を改善する。`PLATFORM_PATH_UTF8_MAX` へ変えるだけでは、任意の長いパスは扱えません。
- **推奨案**: 案 A。案 B は短期の対策になります。
- **着手前に確認する事項**:
    - 保証の範囲をどうするか。A: cplat の一時ファイルの作成と同じ範囲を保証する (推奨)、B: 一定の長さまでの対応にとどめる。返すパスの所有権と解放方法も決める。
- **検証の環境と方法**: Windows (10.0.26300) のユーザー所有のディレクトリで、長い `TEMP` を指定し、バイナリの受信、保存先の表示、書き込みの失敗の後の削除を確認します。Linux (WSL) でも、長い `TMPDIR` と保存の失敗時の診断を確認します。BL-018 の対策と連動させます。

## BL-021 cplat_file_get_path_id() と cplat_file_get_id() が、Windows で 64 ビットのファイル識別子を使い、ReFS で一意とは限らない

### 概要と問題点

- **現状の事象**: `app/cplat/prod/libsrc/cplat/crt/file.c` (509 行、564 行) の `cplat_file_get_path_id()` と `cplat_file_get_id()` は、Windows で `GetFileInformationByHandle()` の結果を `cplat_file_id` (`prod/include/cplat/crt/file.h` の 80 行、`index` は `uint64_t`) へ格納します。ReFS のファイル識別子は 128 ビットで、64 ビットの値は一意とは限りません。`cplat_file_get_path_id()` は `FILE_FLAG_BACKUP_SEMANTICS` を指定せずに開くため、ディレクトリの識別子も取得できません。一方、`path_identity.c` (156 行) は 128 ビットの識別子を使う理由を明記しています。
- **本来あるべき姿**: `GetFileInformationByHandleEx(FileIdInfo)` の 128 ビットの識別子とボリュームのシリアル番号で同一性を表し、ファイル システムによらず一意な状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_file_get_id()`、`cplat_file_get_path_id()`、`cplat_file_id` を比べて、同じパスにファイルが作り直されたことを検出する利用側 (トレースのファイル出力の再オープンの判定など)。
- **放置した場合のリスク**: ReFS のボリュームで、異なるファイルを同じファイルと誤判定する可能性があります。発生は ReFS の利用環境に限られます。

### 推奨される対応策

- **恒久対応案**: `cplat_file_id` の `index` を 128 ビットへ広げ、Windows の取得を `GetFileInformationByHandleEx(FileIdInfo)` へ改めます。`cplat_file_get_path_id()` は `FILE_FLAG_BACKUP_SEMANTICS` を指定して、ディレクトリも扱えるようにします。`exportTest`、`mock_cplat`、`api-cheatsheet.md` を同じ変更で更新します。
- **参考情報**: [FILE_ID_INFO structure](https://learn.microsoft.com/en-us/windows/win32/api/winbase/ns-winbase-file_id_info)、`app/cplat/prod/libsrc/cplat/crt/path_identity.c`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U8、2026-11-26)。構造体の変更は公開 API と ABI の変更を伴うため、当時の範囲外とした。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-004 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、`cplat_file_id` の識別子を 16 バイトの配列にし、比較の公開関数を加え、`FileIdInfo` を使えない場合は従来の照会へ切り替える方針に合意しました (LADR-001、LADR-002)。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: `cplat_file_id` のファイルの識別子を 128 ビットにしました。cmk-lab3 と cmk-lab4 で、NTFS、ReFS、FAT 系の動作を確かめました。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は現在も成り立ちます (`file.h:80` の `uint64_t index`、`file.c:509` と `:564` の `GetFileInformationByHandle()`)。
- **対策の選択肢**:
    - 案 A: 既存の公開構造体を 128 ビットの識別子へ変更し、利用側を一括して移行する。
    - 案 B: 128 ビットの識別子の新しい API を追加し、既存の API は制約付きで段階的に移行する。
- **推奨案**: 案 B。公開構造体のサイズの変更による ABI への影響を分離できます。ただし初期段階の案件では、互換性より正しい最終形を優先する方針のため、案 A も選択肢に残します。
- **着手前に確認する事項**:
    - ABI をどう扱うか。A: 一括して変更する、B: 移行期間を設ける (推奨)。
    - ディレクトリの識別子の取得も、同時に対象にするか。A: 同時に対象にする (推奨)、B: 別の項目にする。
- **検証の環境と方法**: Windows (10.0.26300) では、NTFS 上の同一性、リネーム、置換と、上位 64 ビットだけが異なる識別子の比較を、mock で確認します。ReFS の実ボリュームを使えるかは未確認で、管理者権限がない現在の環境では、新しいボリュームを構成する前提にできません。ReFS の実機確認は別の枠です。Linux (WSL) では `st_dev` と `st_ino` の動作を確認します。

## BL-022 cplat_path_is_same_file() が、絶対化すると MAX_PATH を超える相対パスを「存在しない」と判定する

### 概要と問題点

- **現状の事象**: `app/cplat/prod/libsrc/cplat/crt/path_identity.c` の Windows の分岐は、入力の UTF-8 を `PLATFORM_PATH_MAX` 要素の配列へ変換し (123 行)、絶対化せずに `CreateFileW()` へ渡します (140 行)。入力が短い相対パスで、カレント ディレクトリと合わせた完全なパスが `MAX_PATH` を超える場合、長いパスを宣言していないプロセスでは `ERROR_PATH_NOT_FOUND` で失敗します。この関数は `ERROR_PATH_NOT_FOUND` を「存在しない」として扱う (146 行) ため、`CPLAT_OK` と `*same_out = 0` を返し、実在するファイルを異なる実体と判定します。
- **本来あるべき姿**: 長いパスのために照会できない場合は、存在しない場合と区別して失敗を返すか、拡張パスの接頭辞を付けて照会できる状態です。

### 影響範囲とリスク

- **影響対象**: `cplat_path_is_same_file()` と、その呼び出し元の `compress-cli` (`compress_cli_resolve_paths()`)。
- **放置した場合のリスク**: 深いカレント ディレクトリで相対パスを指定すると、入力と出力に同じファイルを指定した誤りを検出できず、入力を上書きする可能性があります。

### 推奨される対応策

- **恒久対応案**: `GetFullPathNameW` で完全なパスへ直してから長さを判定し、`MAX_PATH` 以上なら拡張パスの接頭辞 (UNC は `\\?\UNC\`) を前置して `CreateFileW` へ渡します。長いパスの扱いを cplat の内部の共通関数へまとめ、BL-018 の `cplat_remove()` と同じ変更で適用します。
- **参考情報**: [Maximum Path Length Limitation](https://learn.microsoft.com/en-us/windows/win32/fileio/maximum-file-path-limitation)、`app/cplat/prod/include_internal/cplat/crt/temp_file_internal.h`。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U8、2026-11-26)。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-005 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、長いパスも照会し、長さの失敗は `CPLAT_ERR_BUFFER_TOO_SMALL` にする方針に合意しました (LADR-003)。UNC のパスは共有を用意して確かめます (LADR-010)。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: 絶対化した結果が長い相対パスでも、実体を比べられるようにしました。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提はコード上は現在も成り立ちます (`path_identity.c:123`、`:140`、`:146`)。ただし、Windows 10.0.26300 での実際の発生は、この棚卸しでは確認していません。
- **対策の選択肢**:
    - 案 A: 絶対化と拡張パスへの変換を共通化して、実体を照会する。
    - 案 B: 対応範囲外の長さを事前に検出し、不存在と区別して失敗を返す。
- **推奨案**: 案 A。BL-018 と同じ内部処理を使う構成です。
- **着手前に確認する事項**:
    - 長い相対パスをどう扱うか。A: 正常に照会する (推奨)、B: 明示的に拒否する。
    - 通常の不存在、アクセス拒否、長さの制限を区別する契約を決める。
- **検証の環境と方法**: Windows (10.0.26300) の所有ディレクトリ内で、絶対化後に 260 文字を超える相対パスを作り、同一、別の実体、不存在を確認します。`compress-cli` の同一の入出力の拒否も対象です。UNC は、利用できる共有環境を確保してから追加します。Linux (WSL) では既存の同一性判定を確認します。

## BL-023 porter-test を子プロセスとして使う結合テストで、待ち受けの失敗の理由が出力に出ない

### 概要と問題点

- **現状の事象**: `app/porter/test/src/integration/porterSendRecvTest/porterSendRecvTest.cc` は、`porter-test` を受信側と送信側の子プロセスとして起動します。子プロセスは `-l` を指定せずに起動するため、`porter-test` のトレーサーは何も出力しません (`porter-test.c:177` のトレースの初期値は `CPLAT_TRACE_LEVEL_NONE`)。子プロセスの待ち受け (bind) が失敗した場合、テストの失敗は `tryWaitForOutput()` の時間切れとして現れ、OS のエラー コードは出力に残りません。
- **本来あるべき姿**: 子プロセスの待ち受けが失敗した場合に、その理由 (OS のエラー コード) がテストの出力から分かる状態です。

### 影響範囲とリスク

- **影響対象**: `porterSendRecvTest.cc` のテスト、`porterTestOutputTest.cc` の実際に待ち受けるテスト。
- **放置した場合のリスク**: まれな待ち受けの失敗の原因を、CI のログから特定できません。ポートの払い出しで衝突の大半は避けられます。

### 推奨される対応策

- **恒久対応案**: 標準エラー出力を検査しないテストに限り、`porter-test` の起動の引数へ `-l ERROR` を加えます。テストの失敗時に `getStderr()` の内容を出力するよう、`TearDown` で `HasFailure()` を見て、子プロセスの標準エラー出力を表示します。`porterTestOutputTest.cc` は、`porter-test` のトレーサーの開始の手順と矛盾しない方法を、`porter-test.c` の設計と合わせて決めます。
- **参考情報**: `app/porter/prod/src/cmd/porter-test/porter-test.c` の `-l` の説明、`framework/testfw/docs/how-to-test.md` の「待ち受けのポートは allocateTestPort() で払い出す」。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U10、2026-11-26)。標準エラー出力を検査するテストへ ERROR の行が混ざる可能性があり、テストごとの判断が要るため、当時は見送った。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-007 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-porter-test-diagnostics` (全体管理文書 `../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-overview.md`) で検討を開始しました (状態: 検討中。次のイテレーションに向けて検討文書を先行して作成し、確認項目の回答待ちです)。 2026-12-05 09:05 の回答で、テストの診断だけを改善すると合意しました。子プロセスの起動に `-l ERROR` を指定し、待機の失敗時に子プロセスの標準出力と標準エラーを示す補助関数を、porter のテストの共通ヘッダー (`app/porter/test/include/`) に置きます。`porter-test` の出力の契約と testfw のプロセス制御は変えません (簡易 ADR `../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-lightadr.md` の LADR-003 と LADR-004)。同じ案件の命名の範囲に追加の確認項目が要るため、最終仕様は未作成です (状態: 検討中)。 2026-12-05 の最終仕様 (`../../../../porter/docs/prompts/current/261205-porter-test-diagnostics-design.md`) で、`app/porter/test/include/porter_child_process_test.h` に補助関数 `waitForChildOutput()` を新設し、`porterSendRecvTest.cc` の `"受信待機中"` を待つ 23 か所を置き換え、受信側の起動に `-l ERROR` を加えると決めました。最終仕様の承認待ちです (状態: 対応中)。 2026-12-07: 継続案件 261205-porter-test-diagnostics で、結合テストの子プロセスの待機を app/porter/test/include/porter_child_process_test.h に置き換え、待ち受けの失敗時に子プロセスの標準出力、標準エラー、OS のエラーを含むトレースの行が出るようにした (AC-13 で確認)。CI (ルート 98512ca9) で確認済み。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提は現在も成り立ちます (`porterSendRecvTest.cc:358` の受信側の起動に `-l` がなく、`:361` で文字列出力を待つ)。
- **対策の選択肢**:
    - 案 A: 結合テストの子プロセスに ERROR レベルを指定し、失敗時に標準エラーを提示する。
    - 案 B: `porter-test` の起動の失敗を、ログ レベルに関係なく標準エラーへ通知する。コマンド全体の出力の契約が変わります。
- **推奨案**: 案 A。まず結合テストの診断を改善し、案 B は別の判断にします。
- **着手前に確認する事項**:
    - 対象をどこまでにするか。A: テストの診断だけ (推奨)、B: コマンドの常時のエラー出力まで変える。標準出力と標準エラーを検査する既存のテストへの影響を確認する。
- **検証の環境と方法**: Linux (WSL) と Windows で、同じユーザーの補助プロセスにポートを占有させます。子の起動の失敗時に OS のエラーが残ること、通常の通信時の期待出力が成立することを確認します。別のユーザーと管理者権限は不要です。

### 着手前の調査の追記 (2026-12-05)

継続案件の検討文書の作成に伴う読み取りの調査です (ルート 6284ce14 の作業ツリー)。対策や検証を実行した結果ではありません。

- `porter-test` は、サービスを開けなかった場合、ログ レベルによらず、標準エラーへ「エラー: サービス N を開けませんでした (POTR_ERR_...)。」を出します (`porter-test.c` の 1862〜1883 行目)。不足は、テストが待機の失敗時に子プロセスの出力を示さないことと、既定の出力に OS のエラーが含まれないことの 2 つです。
- `"受信待機中"` を待つ箇所は `porterSendRecvTest.cc` に 23 か所、`startProcessAsync` は 85 か所で、`-l` の指定は 5 か所です。testfw の `tryWaitForOutput()` は期限切れで false を返すだけで、出力は `getStderr()` などで別に取得できます。

## BL-024 cplat の DLL に依存する実行ファイルを、MAX_PATH を超えるディレクトリから \\?\ なしで起動できない

### 概要と問題点

- **現状の事象**: Windows 実機の確認 (261125 の U11、2026-11-26、`LongPathsEnabled=1`、conhost 10.0.26100) で、`libcplat.dll` に依存する実行ファイルを `MAX_PATH` を超えるディレクトリに置くと、接頭辞なしのパスでは起動できませんでした。`CreateProcessW` は成功しますが、子プロセスが `0xC0000106` (`STATUS_NAME_TOO_LONG`) で即座に終了します。マニフェストの `longPathAware` の有無で変わりません。`lpApplicationName` へ `\\?\` 付きのパスを渡すと、起動に成功します。`libcplat.dll` に依存しない実行ファイルは、同じ場所から接頭辞なしでも起動するため、長いディレクトリから DLL を読み込む段階で起きていると推測されます (ローダーの内部は未確認です)。
- **本来あるべき姿**: 長いパスへ配置する運用で、起動側が `\\?\` を付けることが前提であること、または配置を `MAX_PATH` 以内に制限することが、利用者に分かる文書に記載されている状態です。原因が特定されていれば、cplat 側で回避できるかも判断されている状態です。

### 影響範囲とリスク

- **影響対象**: `libcplat.dll` に依存する実行ファイル全般を、`MAX_PATH` を超えるディレクトリへ配置する運用。
- **放置した場合のリスク**: 長いパスへ配置した実行ファイルが、起動側によっては起動できず、終了コード `0xC0000106` だけが残るため、原因を特定しにくくなります。

### 推奨される対応策

- **恒久対応案**: まず原因を特定します。cplat 側で回避できない場合は、`app/cplat` または `app/porter` の文書へ、起動側が `\\?\` 付きのパスを `lpApplicationName` へ渡す必要があること、または配置を `MAX_PATH` 以内に制限することを記載します。
- **参考情報**: `../past/261123-remaining-backlog-items-backlog.md` の BL-020 と BL-009、[Maximum Path Length Limitation](https://learn.microsoft.com/en-us/windows/win32/fileio/maximum-file-path-limitation)。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U11、2026-11-26)。原因はローダーの依存 DLL の探索と推測され、特定と文書化は当時の範囲外とした。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-010 (2026-12-03 の棚卸しで転記。判定は「一部有効」で、残るのは配置の制約の文書化と現環境での再確認だけにした)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、ローダーの原因の特定まで行い、cplat に依存しない DLL も比べる方針に合意しました (LADR-006)。特定の手段と到達点は追加の質問で確かめます。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: 原因は、マニフェストを埋め込んだ DLL の完全なパスが 251 文字以上になることでした。makefw は、マニフェストを EXE だけに埋め込みます。第三者の DLL の制約と回避策は `framework/makefw/docs/path-restrictions.md` に記載しました。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 一部が成り立ちます。cplat の正本文書から、この配置の制約を説明する記載は確認できませんでした。残るのは制約の文書化と現環境での再確認です。ローダーの原因の説と、Windows 10.0.26300 への適用は未確認です。
- **対策の選択肢**:
    - 案 A: 観測した環境を明示して、運用上の回避策を文書化し、現環境で比較する。
    - 案 B: ローダーの内部の調査を先行し、原因を特定してから文書化する。
- **推奨案**: 案 A。原因を断定しなくても、配置と起動に関する実用的な情報を提供できます。
- **着手前に確認する事項**:
    - 受入条件をどうするか。A: 回避策の確認までにする (推奨)、B: 内部の原因の特定まで求める。
    - 10.0.26100 の過去の観測と、10.0.26300 の結果を分けて記録する。
- **検証の環境と方法**: Windows (10.0.26300) のユーザー所有のディレクトリで、短い配置と長い配置、DLL 依存あり・なし、接頭辞あり・なしを比べ、子の終了コードを取得します。Process Monitor の導入と利用 (管理者権限が必要) は前提にしません。ほかの Windows ビルドへの一般化には、追加の環境が要ります。

## BL-025 mt -outputresource の単独指定が、既存のマニフェストの activeCodePage を消す

### 概要と問題点

- **現状の事象**: Windows 実機の確認 (261125 の U11、2026-11-26) で、`mt -manifest longpath.manifest -outputresource:tcpServer.exe;1` により `longPathAware` のマニフェストを組み込むと、実行ファイルの元のマニフェストが置き換わり、`activeCodePage=UTF-8` が消えました。元のマニフェストと結合する場合 (`mt -manifest orig.manifest longpath.manifest`) は、両方が残ります。また、`mt.exe` は長いパスのファイルのリソースを更新できません (exit 31)。makefw はすでにリンカーの `/MANIFEST:EMBED /MANIFESTINPUT` を使っており (`framework/makefw/makefiles/_flags.mk:176`)、結合の動作を `docs/windows-utf8-console.md` (139 行) に説明しています。
- **本来あるべき姿**: `longPathAware` を導入する場合に、既存の `activeCodePage=UTF-8` を保ったまま組み込む手順が、makefw の文書に定まっている状態です。

### 影響範囲とリスク

- **影響対象**: 将来 `longPathAware` を導入する際の、Windows 向けの実行ファイルのマニフェストの組み込み手順 (makefw のテンプレートを含む)。
- **放置した場合のリスク**: 導入時に `mt -outputresource` を単独で使うと、UTF-8 のコード ページの指定が失われ、日本語を含む引数や出力の扱いが変わる可能性があります。現状では導入の予定がありません。

### 推奨される対応策

- **恒久対応案**: `longPathAware` を導入する場合は、リンカーの `/MANIFESTINPUT` で追加するか、`mt -manifest orig.manifest longpath.manifest` で結合する手順とし、`mt.exe` を長いパスのファイルに対して使わないことを、makefw の文書に記載します。導入後は、組み込み後のマニフェストに `activeCodePage` と `longPathAware` の両方が残ることを確かめます。
- **参考情報**: [Application manifests](https://learn.microsoft.com/en-us/windows/win32/sbscs/application-manifests)。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (261125 の U11、2026-11-26)。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-011 (2026-12-03 の棚卸しで転記。判定は「一部有効」で、makefw がすでに `/MANIFEST:EMBED /MANIFESTINPUT` を使っているため、残るのは `longPathAware` を追加する場合の具体的な手順の文書化と、`mt` による置換への注意だけにした)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P04 に割り当てました (状態: 未着手)。 2026-12-13 00:17: 推進計画の P04 として継続案件 261213-windows-long-path-cplat (全体管理文書 `../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`) で検討を開始しました (状態: 検討中)。 2026-12-13 08:26: 継続案件 261213-windows-long-path-cplat の版 1 の回答で、`longPathAware` を既定で導入し、`activeCodePage` と両方が残ることを確かめる方針に合意しました (LADR-007)。既定にする方法は追加の質問で確かめます。 2026-12-13 09:15: 継続案件の最終仕様 (`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md`) を作成し、対策の方針を確定しました。状態を「対応中」にしました (最終仕様の承認待ち)。 2026-12-25 04:56: makefw の既定のマニフェストが `activeCodePage` と `longPathAware` の両方を宣言し、独自のマニフェストを使う手順を `framework/makefw/docs/windows-utf8-console.md` に記載しました。 両 OS のテストと CI が成功しました。状態を「対応済み」にしました。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 一部が成り立ちます。現在のテンプレートが UTF-8 の指定を消す欠陥とは確認できません。残るのは手順の文書化です。
- **対策の選択肢**:
    - 案 A: 正本文書に、既存の UTF-8 の指定を保持する追加の手順と確認方法を記載する。
    - 案 B: 複数のマニフェストを指定するテンプレートの機能を整備する。
- **推奨案**: 案 A。まず既存の機能で扱える範囲を明確にします。
- **着手前に確認する事項**:
    - 範囲をどこまでにするか。A: 手順の整備にとどめる (推奨)、B: `longPathAware` の既定の導入まで行う。既定の導入は、別の動作変更として判断する。
- **検証の環境と方法**: Windows/MSVC の短い作業パスで、両方の設定を含むマニフェストを埋め込み、取り出した XML に `activeCodePage` と `longPathAware` が残ることを確認します。SDK の `mt.exe` の利用可否を先に確かめます。長い配置先への複製は、埋め込みの後に行います。管理者権限は不要です。

## BL-026 testfw の allocateTestPort() が、Windows で新しいテストの実行ファイルごとに Firewall の確認画面を出させる

### 概要と問題点

- **現状の事象**: `framework/testfw/libsrc/test_com/testPort_windows.cc` のポートの使用の確認 (`try_bind()`、228 行から) は、`INADDR_ANY` へ bind します (242 行)。`SO_EXCLUSIVEADDRUSE` の設定はありません。このため、新しく作ったテストの実行ファイルが最初にポートの払い出しを行うと、Windows Defender Firewall の受信の許可の確認画面が出ます。2026-11-26 の Windows の検証で、`testPortTest.exe` の受信の規則が新しく増えていました。
- **本来あるべき姿**: テストの実行ファイルを新しく作っても、ポートの使用の確認だけでは確認画面が出ない状態です。

### 影響範囲とリスク

- **影響対象**: `allocateTestPort()` を使う Windows 側のテストの実行ファイル全般。
- **放置した場合のリスク**: 対話の環境で、テストの初回の実行のたびに確認画面が出ます。CI や無人の実行では、画面が出ても bind は成功し止まらない見込みですが、確かめていません。結果には影響しません。

### 推奨される対応策

- **恒久対応案**: 確認を `127.0.0.1` への bind にすると、確認画面は避けられます。ただし Windows では、ほかのプロセスが `0.0.0.0` へ bind している番号でも、`SO_EXCLUSIVEADDRUSE` がなければ特定のアドレスへの bind が成功するため、使用中の番号を見逃すおそれがあります。対象のテスト自体も、`0.0.0.0` で待ち受けるなら確認画面が出ます。これらを調べたうえで、確認の方式 (loopback と `SO_EXCLUSIVEADDRUSE` の組み合わせなど) と、テストの待ち受けのアドレスを決めます。
- **参考情報**: `../past/261123-remaining-backlog-items-backlog.md` の BL-001。

### 経緯と見送り理由

- **摘出契機**: 実装作業中に発見 (2026-11-26、Windows 側のセッションの報告)。
- **転記元**: `../past/261125-consumable-backlog-items-backlog.md` の BL-012 (2026-12-03 の棚卸しで転記)
- **継続作業での経緯と対処**: なし 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P01 に割り当てました (状態: 未着手)。 2026-12-11: 推進計画の案件 P01 として継続案件 `261211-testfw-signature-memory` (全体管理文書 `../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-overview.md`) で検討を開始しました。着手前の調査を終え、確認項目 Q-001 から Q-007 の回答待ちです (状態: 検討中)。 2026-12-11: 継続案件 `261211-testfw-signature-memory` の最終仕様 (`../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-design.md`) を作成しました。最終仕様の承認待ちです (状態: 対応中)。 2026-12-11: Windows の空きの確認を、TCP と UDP の使用中の一覧 (IPv4 と IPv6) の照合と `127.0.0.1` への bind に変更し、`testPortTest` のソケットも `127.0.0.1` に改めました。Linux と Windows の make test は 12 件すべて成功し、新しい名前の実行ファイルで確認画面が出ないことをユーザーが目視で確かめました。porter のテストの子プロセスが `0.0.0.0` で確認画面を出す件は、継続案件の残課題一覧の BL-003 に記録しました (状態: 対応済み。コミットと成果物の承認は継続案件で行います)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 前提はコード上は現在も成り立ちます (`testPort_windows.cc:242` は `INADDR_ANY`、`:228` からの処理に `SO_EXCLUSIVEADDRUSE` の設定がない)。確認画面の発生は過去の観測であり、現環境での発生は未確認です。
- **対策の選択肢**:
    - 案 A: loopback と排他的な bind の組み合わせを調べ、使用中のポートの検出の精度を維持する。
    - 案 B: loopback 用と全アドレスの待ち受け用で、払い出しと検証の契約を分ける。
- **推奨案**: 案 A を先に実験し、検出漏れが残る場合に案 B を選びます。
- **着手前に確認する事項**:
    - 払い出した番号の保証をどうするか。A: 既存の利用側が必要とする保証を維持する (推奨)、B: loopback だけで使える保証に変える。対象のテスト自身の待ち受けによる画面の表示とは分けて扱う。
- **検証の環境と方法**: Windows (10.0.26300) で、TCP と UDP、全アドレスと loopback、排他設定あり・なしの占有を組み合わせて確認します。Firewall の規則の追加・削除は行わず、画面の発生と、許可しない場合の動作を観測します。規則を初期化した反復の確認や、ドメイン ポリシー下の確認には、別環境が要ります。

## BL-027 Git 管理下の製品のコードに、check_c_blank_lines.py の指摘が 2,789 件ある

### 概要と問題点

- **現状の事象**: 2026-12-03 の CI 外のチェックの一括実行で、`origin/main` (ルートの `13825114` 相当) を Windows で `check_c_blank_lines.py app/*/prod` により検査したところ、Git 管理下の製品のコードに 2,789 件の指摘がありました (Git 管理外の展開ソースと生成物は除いた数です)。内訳は、porter 1,690 件 (59 ファイル)、cplat 975 件 (65 ファイル)、cjson 79 件、struct-meta 18 件、calc 8 件、service-sample 6 件、string-catalog-sample 4 件、override-sample 3 件、zlib 3 件、tutorial 2 件、subfolder-sample 1 件です。種別は `after-block`、`before-block`、`comment`、`final-return` が中心です (porter は `after-block` 973 件、`before-block` 475 件、`comment` 173 件、`final-return` 68 件、`comment-before-else` 1 件。cplat は `after-block` 628 件、`before-block` 155 件、`comment` 67 件、`final-return` 125 件)。
- **本来あるべき姿**: 規範 (`app/general/docs/coding-guideline.md` の 448 行目付近、「処理を区切る空行」節の「検証」) の「対象 app の `prod` で指摘 0 件」を、全 app が満たしている状態です。

### 影響範囲とリスク

- **影響対象**: `app/*/prod` の `.c`、`.h` ファイル (porter と cplat で 2,665 件、全体の 95% 以上)。
- **放置した場合のリスク**: 規範と実際のコードが一致せず、規範の「検証」の手順を実行すると、変更と無関係な指摘が大量に出ます。変更したファイルだけを検証する運用でも、既存の指摘が混ざり、新しい違反と区別できません。

### 推奨される対応策

- **恒久対応案**: `check_c_blank_lines.py --fix` で空行を挿入して一括して移行し、`comment-before-else` と `comment-before-marker` のように `--fix` が直さない指摘は手作業で直します。移行の後に、再発を防ぐ手段 (CI や make での実行など) を決めます。
- **参考情報**: `app/general/bin/check_c_blank_lines.py`、`app/general/bin_test/test_check_c_blank_lines.py`、`app/general/docs/coding-guideline.md` の検出種別の表。

### 経緯と見送り理由

- **摘出契機**: 2026-12-03 の CI 外のチェックの一括実行。
- **転記元**: なし (この文書で新規に起票した)。
- **継続作業での経緯と対処**: 2026-12-05 に継続案件 `261205-blank-line-migration` で検討を開始しました (状態: 検討中)。 2026-12-05 の最終仕様 (`261205-blank-line-migration-design.md`) で、Git 管理下の `app/*/prod` を app ごとに `--fix` で移し、再発の防止の仕組みは設けず手作業の運用のままとすると決めました (状態: 対応中)。

### 着手前の調査 (2026-12-03)

- **前提の確認結果**: 指摘の件数は、`origin/main` の各リポジトリの `prod` を Linux で再検査して再現しました。porter 1,690 件、cplat 975 件、calc 8 件、cjson 79 件 (`cJSON_Integer.c` が 43 件、`cJSON_JSONC.c` が 36 件)、zlib 3 件 (`zlib_sample.c`) です。そのほかの app の件数は、再計算していません。
    - **cjson と zlib の指摘は、外部由来のソースではありません**。cjson の指摘は、このワークスペースが書いた拡張 (`prod/libsrc/cjson/integer/cJSON_Integer.c`、`prod/libsrc/cjson/jsonc/cJSON_JSONC.c`) にあります。どちらも冒頭に作成者と著作権の表記があり、cJSON 本体の `cJSON.c` と `cJSON_Utils.c` は Git の管理外 (`.gitignore`) で、指摘の対象に含まれていません。zlib の指摘は、このワークスペースのサンプル (`prod/src/cmd/zlib_sample/zlib_sample.c`) にあり、zlib 本体の展開ソース (`zutil.c`、`zutil.h` など) は Git の管理外です。したがって、対象外にはなりません。
    - **検出の種別の増加が原因ではありません**。`bf4b3cf6` (2026-11-27) の直前の版の `check_c_blank_lines.py` でも、porter 1,690 件、cplat 975 件、calc 8 件と、現在の版と同じ件数でした。`bf4b3cf6` が加えた 2 種 (`doxygen-marker-blank` と `comment-before-marker`) の指摘は、この 3 つの app では 0 件です。中心の 4 種は、規則の整備時 (`f9078c6d`、2026-11-07) からあります。porter は、`f9078c6d` の時点では指摘 0 件で、`bf4b3cf6` の時点では 1,559 件でした。すなわち、規則の整備と全 app への適用の後、2026-11-07 から 2026-11-27 の間のコードの変更で指摘が積み上がり、その後も移行されていないことになります。
    - CI も make も、このチェッカーを実行していません (`.github`、`app/*/makefile`、`framework/*/makefiles` に呼び出しがない)。このため、規範の「検証」を手作業で実行しない限り、指摘が積み上がっても検出されません。
    - `--fix` の効果は、`origin/main` の porter、cplat、calc の `prod` を、作業ツリーの外へ展開した複製に適用して確認しました。porter は 1,690 件から 1 件 (`security/potr_auth.c:1419` の `comment-before-else`) に、cplat と calc は 0 件になりました。残る `comment-before-else` は、手作業で直す必要があります。
- **対策の選択肢**:
    - 案 A: `--fix` で全 app を一括して移し、1 つの変更で完了する。変更は空行の挿入だけで、実行時の動作は変わりません。差分が非常に大きく、レビューと統合の競合の負担が高まります。
    - 案 B: app ごとに分けて移す (porter、cplat、残りの app をまとめて)。各変更が小さく、app ごとにビルドと局所テストで確認できます。複数の変更に分かれます。
    - 案 C: 規則を見直し、誤検出が多い種別は検出を緩める。件数の多くが誤検出であることを確認した場合だけ選べます。現時点では、`zlib_sample.c` などの指摘は規範のとおり (空行がない) で、誤検出の証拠はありません。
    - 再発の防止: 一括移行の後に、チェッカーを CI または make の確認の手順へ組み込む。組み込まない場合は、同じ指摘が再び積み上がります。
- **推奨案**: 案 B。app ごとに `--fix` を適用し、手作業の指摘 (`comment-before-else`) を直し、ビルドと局所テストで確認する単位にします。規範を新設したら既存のコードも全 app を移す方針のため、案 B でも全 app を同じ案件で移し、再発の防止の手段を同じ案件で決めます。
- **着手前に確認する事項**:
    - 移行の単位をどうするか。A: app ごとの変更にする (推奨)、B: 1 つの変更で一括する。
    - 再発の防止をどうするか。A: CI の確認に組み込む (推奨。組み込みの費用とコンテナーの導入を別途確認する)、B: make のターゲットとして用意するだけにする、C: 手作業の運用のままにする。
    - 検証の範囲をどうするか。A: 空行の挿入だけで動作が変わらないため、app ごとの局所ビルドと局所テストにとどめる (推奨)、B: 全体のテストも行う。全体のテストは、費用を説明したうえでユーザーに確認する。
    - 対象の範囲を、`prod` だけにするか。A: 規範の記載どおり `prod` だけにする (推奨)、B: `test` も含める。規範は `<対象 app>/prod` と記載している。
- **検証の環境と方法**: Linux (WSL、Oracle Linux 8.10) で、`check_c_blank_lines.py` の指摘が 0 件になること、`clang-format` の整形結果が変わらないこと (`MaxEmptyLinesToKeep` の範囲で、挿入した空行が保持されること)、`git diff` が空白行の追加だけであること (`git diff -w` が空であること) を確認します。app ごとに局所ビルドと局所テストを行い、`.warn` ファイルを確認します。同じ app の make は直列で行います。Windows/MSVC では、空行の挿入だけで構文は変わらないため、porter と cplat は局所ビルドで確認します。専用の実機、管理者権限、別ユーザーは不要です。Doxygen の出力で、コメントの直前へ挿入した空行の影響がないことも確認します。

## 着手の順序と継続案件の切り方の提案 (2026-12-03 の棚卸し)

以下は、採用前の提案です。この棚卸しでは、対策や検証を実行していません。

### 検証環境の共通事項

- Linux は WSL (Oracle Linux 8.10) で、systemd 239 が PID 1 として動いています (`systemctl is-system-running` は `running`、logind も system バスにあります)。パスワードなしの sudo が使えます。GNOME のセッションはありません。ユーザーが sudo の利用を許可しているのは、テスト用のユーザーと systemd のユニットの作成と後片付けに限られます。ネットワーク名前空間の作成、パッケージの導入 (`tcpdump`、`smcroute`)、logind の停止は、この許可の範囲に含まれないため、実施の前にユーザーへ確認します。
- Windows は、管理者権限なし、ドメイン未参加、別の一般ユーザーなし、10.0.26300 のみです。管理者権限、ドメイン、別のユーザー、別のバージョンを要する確認は、現在の環境ではできません。
- 過去の記録の「WSL では systemd を確かめられない」(`app/cplat/docs/prompts/past/261130-cplat-service-backlog.md` の BL-001 など) は、この環境では誤りです。

### 継続案件の提案

| 優先度 | 継続案件案 | まとめる項目 | 進め方 |
| --- | --- | --- | --- |
| 高 | Linux の systemd の実機確認 | BL-004、BL-005、BL-006、BL-011、BL-012、BL-015、BL-009 の Linux 分 | 同じ実験環境を共有できる。着手できる環境がそろっているため、最も容易。`app/cplat/docs/prompts/past/261130-cplat-service-backlog.md` の BL-001 の systemd の部分と統合し、各項目の関数名とパスを cplat 側の現行の名前へ更新してから着手する。確認用の unit は、一時 unit または `--user` の unit にし、永続的な変更を残さない。 |
| 高 | 空行規則の一括移行と再発の防止 | BL-027 | 規範の新設後に既存を移していない状態を解消する。app ごとに `--fix` を適用し、局所ビルドで確認する。再発の防止 (CI への組み込みなど) を同じ案件で決める。 |
| 高 | Windows の長いパスと一時ファイルの整合 | BL-018、BL-019、BL-020、BL-022 | 長いパスの共通変換と寿命管理を先に決める。削除不能の BL-018 と、誤った同一性判定を伴う BL-022 を先行する。昇格の往復の確認は、BL-010 と同じ別環境の工程へ分ける。 |
| 中 | CI と並列の予算の測定 | BL-008、BL-016、BL-017 | いずれも makefw と CI の測定で性質が同じ。BL-016 は、まず CI の履歴の集計で傾向を見る。BL-008 は手元の Windows で `MAKEFW_CPU_BUDGET` を 4 に揃えて測る。BL-017 は再発待ちで、期限を付けて閉じる。 |
| 中 | Windows の配置、マニフェスト、Firewall、porter-test の診断 | BL-023、BL-024、BL-025、BL-026 | 同じ最小の実行ファイルで比較できる。観測の文書化と原因の調査は分ける。BL-023 は現環境で完結し、以後の Windows の検証の原因調査にも役立つ。 |
| 低から中 | ネットワークの実測 | BL-002、BL-003 | `ip netns` と `tc` を共有できる。名前空間の作成と `tcpdump`、`smcroute` の導入の許可を先にユーザーへ確認する。BL-003 は中、BL-002 は低。 |
| 低 | ファイル識別子の完全性と API の移行 | BL-021 | ABI の判断と ReFS の環境の確保が必要なため、長いパスの案件から分離する。 |
| 保留 | Windows の管理者権限が要る実機確認 | BL-007、BL-010、BL-013、BL-014、BL-009 の Windows 分 | 検証機または CI のランナー (`workflow_dispatch` の手動ジョブ) を用意できるまで保留する。CI のランナーは UAC が無効で、昇格の対話を再現できない見込みのため、BL-010 と BL-013 は検証機が要る。BL-007 と BL-014 は CI で足りる見込み。`app/cplat/docs/prompts/current/261130-cplat-account-session-backlog.md` の BL-002 (実機での事前の確認) も統合の候補。 |
| 低 | 関数名の `()` の診断の保証範囲の確認 | BL-001 | まず合意済みの診断の範囲で完了とできるかを判断する。追加調査を選んだ場合だけ、実際の検出漏れを調べる。 |

### 補足

- BL-009 は、BL-010 から BL-013 の親の項目です。これらが完了した時点で閉じます。
- `../past/261115-local-lock-unlock-bl005-006-backlog.md` の BL-001 (確認できない設計理由 122 項目) は、転記先の記録 (`../past/261115-source-comment-bl001-deep-dive-backlog.md` の BL-001 以降) を起点に扱い、重複した案件を作りません。
- 過去の一覧の「未着手」の多くは、後続の案件で解消済みでした。解消済みの項目は、過去の一覧の状態の列へ根拠を記録し、この文書には転記していません。

## BL-028 testfw のエビデンスで、回数を付けた [手順 回数=…] のタグが手順の節に出ない

### 概要と問題点

- **現状の事象**: テストのコメントに `[手順 回数=…]` と回数を付けて書くと、生成されるテストの結果の手順の節に出ません。porter の `porterSendRecvHandleConcurrencyTest` に既存の例が 1 か所あります。
- **本来あるべき姿**: 回数を付けた手順も、手順の節に回数とともに出ること。使えない書き方であれば、生成のときに誤りとして知らせること。

### 経緯と見送り理由

- **摘出の契機**: 継続案件 261220-lab-vm-verification で porter のテストを加えたときに見つかりました (2026-12-22)。
- **今回の見送り理由**: testfw の生成の処理の問題で、案件の範囲に含まれないため。

### 影響範囲とリスク

- **影響対象**: testfw のテストの結果を読む利用者。
- **放置した場合のリスク**: 実施した手順が、エビデンスから抜けます。

### 推奨される対応策

- **恒久対応案**: `framework/testfw/docs/about-test-phase.md` の書き方の定めを確かめ、対応する書き方なら生成の処理を直し、対応しない書き方なら検査で知らせます。
