<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-11 07:50:06 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261205-test-tag-placement-overview.md` (全体管理文書)、`261205-test-tag-placement-design.md` (最終仕様)、`261205-test-tag-placement-discussion.md` (検討用 Markdown)、`261205-test-tag-placement-lightadr.md` (簡易 ADR)、および対策元の残課題一覧 `261130-consumable-backlog-items-phase2-backlog.md` (BL-004)、`261203-past-backlog-inventory-backlog.md` (BL-001)。いずれも削除されている場合があります。
下流文書: この残課題一覧を対策する継続作業が開始された場合は、その全体管理文書・検討用 Markdown・最終仕様・残課題一覧のパスを追記します。未作成の場合や、削除されている場合があります。 推進計画 (261211-remaining-backlog-plan): `261211-remaining-backlog-plan-overview.md` (全体管理文書)、`261211-remaining-backlog-plan-design.md` (最終仕様)。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。「整理状態」が「随時追記中」であれば、案件の作業中です。気付いた事項を追記し、第 3 ゲートの前に文書を再構築して整理します。上流文書が存在する場合は、各課題の背景と見送りの判断を上流文書で確認します。存在しない場合は、この文書を単体の残課題一覧として扱います。このファイルの残課題を参照して新たな成果物の作成または更新を始めるときは、元案件の再開とは別の作業として扱います。その開始には agree-before-implement を原則として使い、新しい全体管理文書と検討用 Markdown から開始してください。継続作業によってこのファイルの残課題を対策する場合は、このファイルや各項目の記載を削除することなく、継続作業の開始時 (全体管理文書と検討用 Markdown の作成時) から検討・設計・実装・整理の各段階において、このファイルのメタ情報、各項目の状態、および経緯と対処を随時更新することを原則とします。また、フェーズ分けした対策で対処できていない項目がある場合は、当該継続作業の backlog にも必ず転記し、最新作業の backlog を見れば残件が把握できるようにしてください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 確認タグの置き場所の拡張 残課題一覧

## 案件の識別

案件名: `261205-test-tag-placement`  
作成日: `2026-12-05`  
整理状態: 整理済み (2026-12-08)

この文書は、案件 `261205-test-tag-placement` の作業中に判明した問題点のうち、今回は対策しなかった残課題を記録したものです。当該作業中に解消した問題や、確認項目で別に扱う事項は含めていません。後続の継続作業でこの文書の残課題を対策する場合は、このファイルや記載を削除せず、進行に応じて各項目の状態および経緯と対処を更新します。

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | 移すとエビデンスの要約が変わるため、確認のタグを移していない文が残る | 作業中摘出 | 低 | 未着手 |
| BL-002 | 新しく書いたテストで、行末のタグのために折り返された確認の文を検査が指摘しない | 作業中摘出 | 中 | 未着手 |
| BL-003 | check_test_comments.py がヘッダー (.h) を検査しない | 作業中摘出 | 低 | 未着手 |

## BL-001 移すとエビデンスの要約が変わるため、確認のタグを移していない文が残る

### 概要と問題点

- **現状の事象**: 既存のテストを確認のタグの新しい置き場所 (文の直前のコメント行) へ移す作業で、次の文を移さずに残しています。
    - 必要なタグを直後のコメント行に頼る 48 文 (`.cc`)。いずれも文内にタグまたはサブ手順の参照を持ち、タグを直前の行へ移すと `test_summary.py` の出力 (エビデンスの要約) が変わります。
        - `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc:266`
        - `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc:286`
        - `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc:509`
        - `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc:656`
        - `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc:671`
        - `app/cplat/test/src/cmd/compress-cliTest/compress-cliTest.cc:749`
        - `app/cplat/test/src/cmd/trace-cliTest/trace-cliTest.cc:251`
        - `app/cplat/test/src/libcplatTest/crt/timeTest/timeTest.cc:86`
        - `app/cplat/test/src/libcplatTest/crt/timeTest/timeTest.cc:99`
        - `app/cplat/test/src/libcplatTest/crt/timeTest/timeTest.cc:407`
        - `app/cplat/test/src/libcplatTest/crt/timeTest/timeTest.cc:420`
        - `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc:375`
        - `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc:395`
        - `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc:493`
        - `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc:513`
        - `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc:575`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:1047`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:1059`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:1127`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:1926`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:4701`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:4981`
        - `app/cplat/test/src/libcplatTest/net/socketTest/socketTest.cc:5196`
        - `app/cplat/test/src/libcplatTest/runtime/processPriorityTest/processPriorityLinuxTest.cc:243`
        - `app/cplat/test/src/libcplatTest/runtime/processTest/processTest.cc:1197`
        - `app/cplat/test/src/libcplatTest/runtime/processTest/processTest.cc:1219`
        - `app/cplat/test/src/libcplatTest/runtime/stackLimitTest/stackLimitTest.cc:211`
        - `app/cplat/test/src/libcplatTest/sync/syncTest/syncSleepMsTest.cc:83`
        - `app/cplat/test/src/libcplatTest/trace/traceFileTest/traceFileTest.cc:331`
        - `app/cplat/test/src/libcplatTest/trace/traceFileTest/traceFileTest.cc:365`
        - `app/cplat/test/src/libcplatTest/trace/traceFileTest/traceFileTest.cc:402`
        - `app/cplat/test/src/libcplatTest/trace/traceFileTest/traceFileTest.cc:469`
        - `app/cplat/test/src/libcplatTest/trace/traceFileTest/traceFileTest.cc:1217`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:371`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:553`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:811`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:895`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:912`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:1590`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:1811`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:1828`
        - `app/cplat/test/src/libcplatTest/trace/tracerTest/tracerTest.cc:1881`
        - `app/porter/test/src/integration/porterSendRecvTest/porterSendRecvTcpMultipathTest.cc:563`
        - `app/porter/test/src/libporter/packetEmissionTest/packetEmissionTest.cc:207`
        - `app/porter/test/src/libporter/packetSealTest/packetSealTest.cc:161`
        - `app/porter/test/src/libporter/potrServiceOpenTest/potrServiceOpenTest.cc:2944`
        - `app/porter/test/src/libporter/threadRecvReportTest/threadRecvReportTest.cc:161`
        - `app/struct-meta/test/src/patchTest/patchTest.cc:90`
    - `app/cplat/test/src/libcplatTest/trace/traceFileTest/traceFileRegistryTest.h:57` (`TearDown` の `EXPECT_FALSE(error)` に確認のタグがなく、後ろの行に `[手順]` だけがあります。移すには確認のタグの文言を新しく書く必要があります)。
    - 移行 3 の M3-01 から M3-03 (`app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/stringCatalogFilterPatternTest.cc`)。適用すると 2 テスト (`id_pattern_is_resolved_at_apply` と `pattern_on_non_string_argument_is_never_satisfiable`) の要約が変わったため、元に戻しました。
- **本来あるべき姿**: すべてのテストで、確認のタグが文の直前の行、文内、または文末と同じ行にあり、`check_test_comments.py` の指摘が 0 件であること。

### 経緯と見送り理由

- **摘出契機**: 2026-12-07 から 2026-12-08 の作業 4.3 から 4.6 (既存テストの移行、機械的な確認、受入条件の確認)。
- **今回の見送り理由**: 最終仕様では、移行の前後で `test_summary.py` の出力を変えないことを条件としています。これらの文を移すとエビデンスの要約が変わるか、確認のタグの文言を新しく書く必要があるため、今回は移さずに残しました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P06 に割り当てました (状態: 未着手)。

### 影響範囲とリスク

- **影響対象**: 上記の `.cc` ファイルと `traceFileRegistryTest.h`、および `app/general/bin/check_test_comments.py` の実行結果。
- **放置した場合のリスク**: `python3 app/general/bin/check_test_comments.py` の指摘が `.cc` で 52 件残り続け、案件の受入条件 AC-06 と AC-10 が未達のままになります。全件検査で毎回既存の指摘が出るため、新しく増えた不備を見落としやすくなります。

### 推奨される対応策

- **恒久対応案**: 文ごとにエビデンスの変化を確かめ、要約の変化を受け入れてタグを直前の行へ移すか、`framework/testfw/bin_internal/test_summary.py` の抽出処理を新しい置き場所に合わせます。`traceFileRegistryTest.h:57` は、確認の意図に合うタグの文言を補います。
- **参考情報**: `261205-test-tag-placement-overview.md` (作業 4.3、4.4、4.6)、`261205-test-tag-placement-lightadr.md` (LADR-003)。

## BL-002 新しく書いたテストで、行末のタグのために折り返された確認の文を検査が指摘しない

### 概要と問題点

- **現状の事象**: 2026-12-08 の受入条件の確認で、移行の後に書かれたか移行が取りこぼした 68 文が見つかりました (porter の `porterSendRecvTest` 22 文、process-orchestration-sample の 4 ファイル 44 文、sqlite の結合テスト 2 文)。これらは手直しで直前の行へ移しました (porter `bf75aa0`、sqlite `73bfdf2`、ルート `b55bbec2`)。しかし、現在の検査 (`text_style_jp.py` の `test-comment-*` と `check_test_comments.py`) は、タグを除けば 1 行に収まるのに、行末のタグのために折り返された確認の文を指摘しません。
- **本来あるべき姿**: タグを除けば 1 行に収まる確認の文が行末のタグで折り返されている場合に、検査が機械的に指摘し、新しく書いたテストでも同じ形が入らないこと。

### 経緯と見送り理由

- **摘出契機**: 2026-12-07 から 2026-12-08 の作業 4.3 から 4.6 (特に作業 4.6 の受入条件の確認)。
- **今回の見送り理由**: 今回の範囲は、直前のコメント行を認めて直後のコメント行を数えない検査への変更と、既存テストの移行まででした。折り返しの形を新しく指摘する規則の追加は、clang-format の桁数 (120 桁) や文字列リテラルなどの例外の扱いを別に設計する必要があるため、今回は見送りました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P06 に割り当てました (状態: 未着手)。

### 影響範囲とリスク

- **影響対象**: `framework/docsfw/bin_internal/text_style_jp_frontends.py` のテスト コメント検査、`app/general/bin/check_test_comments.py`、および今後追加・更新される第一者のテストのソース ファイル。
- **放置した場合のリスク**: 新しく書かれたテストや並行する変更で、行末のタグのために折り返された確認の文が再び混入しても、機械的な検査で検出できません。

### 推奨される対応策

- **恒久対応案**: `framework/docsfw/bin_internal/text_style_jp_frontends.py` の検査に、折り返された確認の文で行末のタグを除くと 1 行に収まるものを指摘する規則を加えます。判定では clang-format の桁数 (120 桁) との整合を取り、隣接する文字列リテラルのように連結しても 1 行にならない形を除外します。
- **参考情報**: コミット porter `bf75aa0`、sqlite `73bfdf2`、ルート `b55bbec2`、`261205-test-tag-placement-overview.md` (作業 4.6)。

## BL-003 check_test_comments.py がヘッダー (.h) を検査しない

### 概要と問題点

- **現状の事象**: `app/general/bin/check_test_comments.py` の既定の検査対象は、`app/*/test/` と `framework/testfw/test/` の Git 管理下の `.cc` だけです (`DEFAULT_PATHSPECS` および引数の説明)。今回の移行と検査も `.cc` だけを対象にしたため、テストのヘッダーに旧い置き場所のタグが残っていました。受入条件の確認などで全件を走査した結果、7 本のヘッダーが見つかり、うち 6 本は手直しで移しました (cplat `20344811`、`d636e2fa`、porter `d5b340b`。残り 1 本は BL-001 の `traceFileRegistryTest.h:57`)。
- **本来あるべき姿**: `check_test_comments.py` を引数なしで実行したときに、テストの `.cc` だけでなくテスト用のヘッダー (`.h`) も検査対象に含まれること。

### 経緯と見送り理由

- **摘出契機**: 2026-12-07 から 2026-12-08 の作業 4.3 から 4.6 (ヘッダーの手直しと受入条件の確認)。
- **今回の見送り理由**: `check_test_comments.py` の仕様変更は今回の最終仕様の対象外であり、テスト用のヘッダー全体で意図しない誤検知がないかの確認を別に行う必要があるため、今回は見送りました。
- **継続作業での経緯と対処**: 未着手。 2026-12-11: 推進計画 (261211-remaining-backlog-plan) の案件 P06 に割り当てました (状態: 未着手)。

### 影響範囲とリスク

- **影響対象**: `app/general/bin/check_test_comments.py`、`app/*/test/` および `framework/testfw/test/` 配下の `.h` ファイル。
- **放置した場合のリスク**: テストの共通処理やフィクスチャを定義するヘッダーに、確認のタグの不足や旧い置き場所のタグが入っても、`check_test_comments.py` の既定の実行では検出されません。

### 推奨される対応策

- **恒久対応案**: `app/general/bin/check_test_comments.py` の `DEFAULT_PATHSPECS` とディレクトリ走査 (`collect_targets`) の対象にテストのヘッダー (`.h`) を加え、ヘルプと単体テストを更新します。
- **参考情報**: `app/general/bin/check_test_comments.py`、コミット cplat `20344811`、`d636e2fa`、porter `d5b340b`。
