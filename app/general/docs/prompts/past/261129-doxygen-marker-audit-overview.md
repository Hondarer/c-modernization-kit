<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-11-29 23:00:00 JST
最終更新エージェント: kiro (セッション ID: sess_f6684beb-1254-416c-aa91-acf5155b501e)
稼働 OS: Windows
上流文書: `../past/261125-topdown-function-order-backlog.md` (対策元の残課題一覧。BL-005 を対策する継続作業)
下流文書: `261129-doxygen-marker-audit-design.md` (最終仕様)、`261129-doxygen-marker-audit-discussion.md` (検討用 Markdown)、`261129-doxygen-marker-audit-lightadr.md` (簡易 ADR)。最終仕様 (design)、残課題一覧 (backlog) は未作成です。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。全体管理文書 (overview) の作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキスト把握に利用し、見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があるため、対象成果物の内容を確認して実施済みの範囲を特定してから再開してください。
-->

# 261129 Doxygen マーカー精査 全体管理

ファイル名: `261129-doxygen-marker-audit-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown に、決定事項は簡易 ADR に記載します。

## 案件の識別

検討 ID: `261129-doxygen-marker-audit`

検討用 Markdown の版: 3

状態: 完了

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。  
ファイルごとの進捗は、この文書の末尾の「ファイル単位の状況確認」で管理します。WBS は app 単位の小項目とします。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対策元 `../past/261125-topdown-function-order-backlog.md` の BL-005 を「検討中」へ更新済み)
    - ✅ 1.2. 課題・論点の抽出と確認項目 (Q-001 〜 Q-012) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定
- ✅ 3. 最終仕様の作成と承認の受付
    - ✅ 3.1. `261129-doxygen-marker-audit-design.md` の作成
    - ✅ 3.2. 受入条件と整合性の確認
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. `app/general/docs/doxygen-comment-guideline.md` (および必要なら `coding-guideline.md`) への規範の追記 (併せて `check_c_blank_lines.py` が新旧両方のマーカーを受理するよう変更し、テストを追加。`maintain-doxygen-comment` スキルと `coding-guideline.md` の例を新しい文言へ更新)
    - ✅ 4.2. 検出スクリプト `app/general/bin/check_c_doxygen_marker.py` と `bin_test/` のテストの作成
    - ✅ 4.3. 検出スクリプトの実行結果による「ファイル単位の状況確認」の確定
    - ✅ 4.4. grok 起動手順の確立と少数ファイルでの試行、ユーザー レビュー
        - ✅ 4.4.1. 依頼書の雛形の作成
        - ✅ 4.4.2. 少数ファイル (`porter` の `api_open_paths_tcp.c` を含む) での試行と受け入れ確認
        - ✅ 4.4.3. ユーザー レビュー (試行結果の提示。OK の場合は 4.5 以降を完了まで自走)
    - ✅ 4.5. app ごとの移行と受け入れ確認 (grok が修正し、エージェントが差分・HEAD・検出・ビルドを確認)
        - ✅ 4.5.1. `app/porter`
        - ✅ 4.5.2. `app/cplat`
        - ✅ 4.5.3. `app/cjson` (外部由来ファイルの判別を含む)
        - ✅ 4.5.4. `app/struct-meta`
        - ✅ 4.5.5. `app/process-orchestration-sample`
        - ✅ 4.5.6. `app/string-catalog-sample`
        - ✅ 4.5.7. `app/override-sample`、`app/subfolder-sample`
        - ✅ 4.5.8. `app/calc`、`app/service-sample`、`app/doxygen-sample`、`app/tutorial`
    - ✅ 4.6. 全 app の局所検証の総括 (検出 0 件、`.warn`、Doxygen 生成の警告)
    - ✅ 4.7. Markdown の機械整形 (`text_style_jp.py`)
    - ✅ 4.8. 簡易 ADR の最終確認
    - ✅ 4.9. 残課題一覧の再構築と整理、および対策元 BL-005 の最終状態の確定
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 成果物の承認の受付
## 対象と参照資料

対象成果物 (案): `app/*/` 配下の第一者管理の C/C++ ソースとヘッダー、`app/general/docs/doxygen-comment-guideline.md`、`app/general/bin/check_c_blank_lines.py`。範囲は [Q-001](261129-doxygen-marker-audit-discussion.md#q-001-精査と移行の対象-app-の範囲) で確定しました。

今回の対象範囲: BL-005 の全体 (誘導マーカーと定義側コメントの全件精査、static 関数の前方宣言への Doxygen コメントの付与)

書き込み可能な検討文書: この文書、検討用 Markdown、簡易 ADR、対策元の残課題一覧 (`../past/261125-topdown-function-order-backlog.md`)

参照資料と版:

- `../past/261125-topdown-function-order-backlog.md` BL-005 (整理済み、最終更新 2026-11-28 08:38 JST)
- `app/general/docs/doxygen-comment-guideline.md` 「定義側の誘導マーカー」「静的関数とファイル内シンボル」
- `app/general/bin/check_c_blank_lines.py` (検出種別 `doxygen-marker-blank`、`comment-before-marker`)

調査で得た事実 (2026-11-29、書き込みなしの読み取りのみ):

- 誘導マーカーを含む追跡対象ソースは、`app/porter` 55 ファイル、`app/cplat` 115 ファイル、`app/cjson` 1 ファイルです。
- `check_c_blank_lines.py` で `doxygen-marker-blank` を検出するファイルは、追跡対象のソースでは `app/cjson` の `cJSON_JSONC.c`、`app/cplat` の `trace_syslog.c`、`app/porter` の `api_open_paths_common.c` など 9 ファイル前後です。`comment-before-marker` は `api_open_paths_tcp.c`、`api_open_paths_udp.c`、`thread_recv_health.c` の 3 ファイルです。残りの検出は、makefw が `test/` 配下へ作るシンボリック リンクで、実体と重複しています。
- static 関数の前方プロトタイプ宣言 (行頭 `static` で `;` 終わり) を含むファイルは、`cplat` 84、`porter` 40、`struct-meta` 16、`process-orchestration-sample` 13、`string-catalog-sample` 7、`cjson` 2、`service-sample` 2 です。概算で、実測の一覧は最終仕様の前に作成します。
- 現行規範は、先行宣言のない static 関数には定義直前の Doxygen コメントを置くとし、前方宣言がある static 関数の置き場所を定めていません。
- `check_c_blank_lines.py` は検出結果が大量 (全体で 6 万行超) で、うち Doxygen に関する種別は `doxygen-marker-blank` と `comment-before-marker` だけです。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | BL-005 の本来あるべき姿。置き場所の規範は [Q-002](261129-doxygen-marker-audit-discussion.md#q-002-前方宣言のある-static-関数の-doxygen-コメントの置き場所) |
| 範囲・境界 | 確認済み | [Q-001](261129-doxygen-marker-audit-discussion.md#q-001-精査と移行の対象-app-の範囲)、[Q-005](261129-doxygen-marker-audit-discussion.md#q-005-追加で精査する逸脱の型) |
| 入力・根拠 | 確認済み | BL-005 と現行規範、実測件数 (上記) |
| 整合性・依存関係 | 確認済み | [Q-002](261129-doxygen-marker-audit-discussion.md#q-002-前方宣言のある-static-関数の-doxygen-コメントの置き場所)、[Q-003](261129-doxygen-marker-audit-discussion.md#q-003-前方宣言のない-static-関数の扱い)、[Q-004](261129-doxygen-marker-audit-discussion.md#q-004-マーカーの前の通常コメントの移し先の判断基準) |
| 実現性・例外 | 確認済み | [Q-006](261129-doxygen-marker-audit-discussion.md#q-006-追加の検出手段)、[Q-007](261129-doxygen-marker-audit-discussion.md#q-007-修正作業の移譲方式) |
| 受入条件・検証 | 確認済み | [Q-009](261129-doxygen-marker-audit-discussion.md#q-009-局所検証の範囲) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261129-doxygen-marker-audit-discussion.md#q-001-精査と移行の対象-app-の範囲) | 精査と移行の対象 app の範囲 | 解決済み | なし | LADR-002 |
| [Q-002](261129-doxygen-marker-audit-discussion.md#q-002-前方宣言のある-static-関数の-doxygen-コメントの置き場所) | 前方宣言のある static 関数の Doxygen コメントの置き場所 | 解決済み | Q-003 | LADR-002 |
| [Q-003](261129-doxygen-marker-audit-discussion.md#q-003-前方宣言のない-static-関数の扱い) | 前方宣言のない static 関数の扱い | 解決済み | Q-002 | LADR-002 |
| [Q-004](261129-doxygen-marker-audit-discussion.md#q-004-マーカーの前の通常コメントの移し先の判断基準) | マーカーの前の通常コメントの移し先の判断基準 | 解決済み | Q-010 | LADR-004 |
| [Q-005](261129-doxygen-marker-audit-discussion.md#q-005-追加で精査する逸脱の型) | 追加で精査する逸脱の型 | 解決済み | Q-006 | LADR-003 |
| [Q-006](261129-doxygen-marker-audit-discussion.md#q-006-追加の検出手段) | 追加の検出手段 | 解決済み | Q-005 | LADR-003 |
| [Q-007](261129-doxygen-marker-audit-discussion.md#q-007-修正作業の移譲方式) | 修正作業の移譲方式 | 解決済み | なし | LADR-001 |
| [Q-008](261129-doxygen-marker-audit-discussion.md#q-008-対象ファイル一覧と進捗の管理方法) | 対象ファイル一覧と進捗の管理方法 | 解決済み | Q-011 | LADR-001 |
| [Q-009](261129-doxygen-marker-audit-discussion.md#q-009-局所検証の範囲) | 局所検証の範囲 | 解決済み | なし | LADR-003 |
| [Q-010](261129-doxygen-marker-audit-discussion.md#q-010-公開関数の宣言側へ移す通常コメントの確認の要否) | 公開関数の宣言側へ移す通常コメントの確認の要否 | 解決済み | Q-004 | LADR-004 |
| [Q-011](261129-doxygen-marker-audit-discussion.md#q-011-ファイル単位の状況確認の置き場所) | ファイル単位の状況確認の置き場所 | 解決済み | Q-008 | LADR-001 |
| [Q-012](261129-doxygen-marker-audit-discussion.md#q-012-grok-の権限モード) | grok の権限モード | 解決済み | Q-007 | LADR-001 |

## 対象成果物と合意版

最終仕様の設計書: `261129-doxygen-marker-audit-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 3 (2026-11-29 22:50)

最終仕様の合意版 (第 2 ゲート): 承認済み (2026-11-29)。成果物の承認 (第 3 ゲート): 承認済み

更新予定の成果物: 未確定

受入条件: 最終仕様の「受入条件」の 8 項目

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-11-29 21:40 | 案件の開始 | 対策元 BL-005 の継続案件として、全体管理文書、検討用 Markdown (版 1)、簡易 ADR を作成。対策元 backlog を「検討中」へ更新 |
| 2026-11-29 22:15 | Q-001 〜 Q-009 の回答を受領 | 7 件を解決済み。Q-004 と Q-008 は選択肢と補足が食い違うため、Q-010、Q-011 を追加。grok の権限モードを Q-012 で確認。版 2 |
| 2026-11-29 22:40 | Q-010 〜 Q-012 の回答を受領 | 全質問が解決済み。第 1 ゲートを通過 (版 3)。Q-011 の選択肢の識別子の重複を修正 |
| 2026-11-29 22:50 | 最終仕様の作成に着手 | 作業 WBS の第 4 項を app 単位へ展開し、ファイル単位の状況確認の節を追加 (暫定 301 ファイル) |
| 2026-11-29 23:00 | 最終仕様を作成 | `261129-doxygen-marker-audit-design.md`。第 2 ゲートの承認待ち |
| 2026-11-29 23:30 | 第 2 ゲート通過 | 最終仕様を承認。追加の指示: 少数ファイルの試行後にユーザー レビューを設け、OK なら完了まで自走する (WBS 4.4.3) |
| 2026-11-29 23:50 | 作業 WBS 4.1 を完了 | 規範の更新。check_c_blank_lines.py は移行中のため、新旧両方の文言を受理する (移行完了後に旧文言の受理を外すかは 4.8 で判断) |
| 2026-11-30 00:20 | 作業 WBS 4.2、4.3 を完了 | `check_c_doxygen_marker.py` とテスト (18 件) を作成。全 app の実行結果 (269 ファイル、2139 件) から「ファイル単位の状況確認」を確定。前方宣言なしの static は 0 件 |

| 2026-11-29 22:15 | 作業 WBS 4.4.1 を完了 | 依頼書の雛形 `261129-doxygen-marker-audit-grok-request.md` と実行用スクリプトを作成。試行の対象は `calcbase_add.c`、`api_open_paths_tcp.c`、`struct-meta` の `arena.c` |
| 2026-11-29 22:50 | 作業 WBS 4.4.2 を完了 | 3 ファイルを grok で修正 (371 秒)。検出 0 件、`check_c_topdown.py` 0 件、`make -C app/struct-meta` 成功、HEAD とステージングに変化なし。ユーザー レビューの待ち |
| 2026-11-29 23:10 | 作業 WBS 4.4 を完了 (ユーザー レビュー OK) | 修正内容は期待どおり。以後、完了まで自走する。grok は 2 並列、1 回 12 ファイル以下 (29 バッチ、266 ファイル) |
| 2026-11-29 23:59 | 作業 WBS 4.5 を完了 | 29 バッチ (266 ファイル) を grok で修正。全 app で検出 0 件。変更 269 ファイルのコードの同一性 (コメントを除く) を確認。ヘッダーの変更なし、HEAD とステージングに変化なし。ビルドと Doxygen 生成の確認を開始 |
| 2026-11-29 23:59 | 作業 WBS 4.6 を完了 | 全 app の検証 (検出 0 件、make、doxy) が成功。補正 2 件 (検出スクリプトの `}` 直後の解析、同じディレクトリのヘッダー) を反映
| 2026-11-30 00:10 | 第 3 ゲート通過 | 成果物を承認。スキルの一連の動作を完了 ||
## 反映と検証の記録

作業の実施結果です (2026-11-29)。

### 変更した成果物

- 規範: `app/general/docs/doxygen-comment-guideline.md` (マーカーの文言、static 関数の前方宣言、機械的な確認)、`app/general/docs/coding-guideline.md` (例の文言、検証コマンド)、`app/general/.agents/skills/maintain-doxygen-comment/SKILL.md`
- ツール: `app/general/bin/check_c_doxygen_marker.py` (新規)、`app/general/bin_test/test_check_c_doxygen_marker.py` (新規、20 件)、`app/general/bin/check_c_blank_lines.py` (新しい文言のマーカーを検出対象にした)、`app/cplat/bin_internal/string_catalog_gen.py` (生成するコードのマーカーの文言)
- ソース: 12 app の 269 ファイル (`porter` 60、`cplat` 139、`struct-meta` 25、`process-orchestration-sample` 15、`string-catalog-sample` 10、`calc` 5、`override-sample` 5、`subfolder-sample` 5、`cjson` 2、`service-sample`、`doxygen-sample`、`tutorial` 各 1)。修正は grok-4.7 (effort high) が 29 バッチと補正 1 バッチで実施した。

### 検証の結果

| 項目 | 結果 |
| --- | --- |
| `check_c_doxygen_marker.py` (全 12 app) | 0 件 |
| `check_c_blank_lines.py` の `doxygen-marker-blank`、`comment-before-marker` (追跡対象のソース) | 0 件 |
| `check_c_topdown.py` (各バッチの対象) | エラー 0 件 (`console.c` の BL-004 は対象外のため増減なし) |
| コードの同一性 (コメントと空白を除いたトークンの一致、変更 269 ファイル) | すべて一致 |
| ヘッダーの変更 | なし |
| HEAD とステージング (ルート、`porter`、`cplat`、`cjson`) | 変化なし |
| `make` (12 app) | 成功。`.warn` は空 |
| `make doxy` (12 app) | 成功。警告 0 件 |
| Doxygen の出力 (`api_open_paths_tcp.c` の補足) | `doxybook2_internal` の出力に、定義側の `@details` が載ることを確認 |
| `bin_test` (`check_c_blank_lines` 29 件、`check_c_doxygen_marker` 20 件、`string_catalog_gen` 170 件) | 合格 |
| Markdown の機械整形 (`text_style_jp.py`) | 対象の文書で指摘 0 件 |

> [!NOTE]
> `make -C app/cplat` は、Windows で `hashtable_create.c` のコピーの `CreateProcess` が失敗した (コメントだけの変更とは無関係に見える環境要因の疑い)。コピーを手作業で作ってから `make` を再実行し、成功した。残課題として記録した。

### 作業中の補正

- 検出スクリプトは、`}` (`namespace` や `extern "C"` の閉じ括弧) の直後の関数を解析できず、マーカーが閉じ括弧の直前に置かれた (4 関数)。解析を修正し、grok で補正した。
- 同じディレクトリのヘッダーにも宣言側の説明がある場合に、マーカーが不要と判定され、grok が 17 関数のマーカーを削除した。ヘッダーの探索を同じディレクトリへ広げ、補正した。

### ヘッダーへ移した説明

なし。マーカー前の通常コメントは、すべて定義側の `@details` (公開関数) または前方宣言 (static 関数) へ移った。宣言が `prod/include*` の外 (`libsrc/` など) にあり、依頼書がヘッダーの変更を許す範囲を `prod/include*` に限っていたため。

### 未完了項目

なし。残課題は `261129-doxygen-marker-audit-backlog.md` に記録した。
## ファイル単位の状況確認

対象ファイルの一覧です。2026-11-29 に、新しい検出スクリプト check_c_doxygen_marker.py の実行結果 (269 ファイル、2139 件) から作成しました。パスは、リポジトリのルートからの相対です。検出の欄は、種別と件数です。状態の凡例は作業 WBS と同じです。

> [!NOTE]
> 前方宣言のない static 関数 (static-no-forward-decl) は、pp/<name>/prod/ 配下の .c では 0 件でした。トップ ダウン配置の規範により、すべて前方宣言を持つためです。

### app/calc (5 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/calc/prod/libsrc/calc/calc_handler.c` | 旧文言 1 | ✅ |
| `app/calc/prod/libsrc/calcbase/calcbase_add.c` | 旧文言 1 | ✅ |
| `app/calc/prod/libsrc/calcbase/calcbase_divide.c` | 旧文言 1 | ✅ |
| `app/calc/prod/libsrc/calcbase/calcbase_multiply.c` | 旧文言 1 | ✅ |
| `app/calc/prod/libsrc/calcbase/calcbase_subtract.c` | 旧文言 1 | ✅ |

### app/cjson (2 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/cjson/prod/libsrc/cjson/integer/cJSON_Integer.c` | マーカー欠落 20、static 定義側の説明 5 | ✅ |
| `app/cjson/prod/libsrc/cjson/jsonc/cJSON_JSONC.c` | 旧文言 2 | ✅ |

### app/cplat (139 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/cplat/docs/proposals/file_copy_sample.c` | マーカー欠落 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/argparser/argparser.c` | 旧文言 51、static 定義側の説明 32 | ✅ |
| `app/cplat/prod/libsrc/cplat/base/error.c` | 旧文言 25、static 定義側の説明 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/base/error_message.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/base/result.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/clock/clock.c` | 旧文言 7 | ✅ |
| `app/cplat/prod/libsrc/cplat/clock/timespec.c` | 旧文言 8 | ✅ |
| `app/cplat/prod/libsrc/cplat/compress/compress.c` | 旧文言 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/console/console.c` | 旧文言 10、static 定義側の説明 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/fcntl.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/fcntl_format.c` | 旧文言 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/file.c` | 旧文言 10 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/file_timestamp.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/path.c` | 旧文言 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/path_format.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/path_identity.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/path_name.c` | 旧文言 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/stdio.c` | 旧文言 19 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/stdio_format.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/stdio_temp.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/stdlib.c` | 旧文言 27、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/string.c` | 旧文言 11、static 定義側の説明 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/sys_stat.c` | 旧文言 5、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/sys_stat_format.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/temp_dir_windows.c` | 旧文言 1、マーカー欠落 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/temp_file_windows.c` | 旧文言 1、static 定義側の説明 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/time.c` | 旧文言 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/unistd.c` | 旧文言 8 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/unistd_format.c` | 旧文言 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/utf8.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crt/wchar_conv.c` | 旧文言 7、static 定義側の説明 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/crypto/crypto_linux.c` | 旧文言 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/crypto/crypto_windows.c` | 旧文言 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/crypto/random_linux.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/crypto/random_windows.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_arena.c` | 旧文言 12、static 定義側の説明 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_create.c` | 旧文言 10 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_grow.c` | 旧文言 7、static 定義側の説明 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_key.c` | 旧文言 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_layout.c` | 旧文言 6、static 定義側の説明 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_modify.c` | 旧文言 21、static 定義側の説明 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_query.c` | 旧文言 28、static 定義側の説明 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/hashtable/hashtable_validate.c` | 旧文言 1、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/locale/ui_language.c` | 旧文言 1、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/locale/ui_language_tag.c` | 旧文言 1、static 定義側の説明 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/mmap/mmap_linux.c` | 旧文言 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/mmap/mmap_windows.c` | 旧文言 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/byteorder.c` | 旧文言 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/endpoint.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/endpoint_linux.c` | 旧文言 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/endpoint_windows.c` | 旧文言 3 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/socket_linux.c` | 旧文言 30、static 定義側の説明 11 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_linux.c` | 旧文言 14、static 定義側の説明 7 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` | 旧文言 14、static 定義側の説明 18 | ✅ |
| `app/cplat/prod/libsrc/cplat/net/socket_windows.c` | 旧文言 32、static 定義側の説明 7 | ✅ |
| `app/cplat/prod/libsrc/cplat/prompt/pinned_prompt.c` | 旧文言 11、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/prompt/prompt.c` | 旧文言 6、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/prompt/prompt_edit.c` | 旧文言 20 | ✅ |
| `app/cplat/prod/libsrc/cplat/prompt/prompt_linux.c` | 旧文言 10 | ✅ |
| `app/cplat/prod/libsrc/cplat/prompt/prompt_platform.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/prompt/prompt_windows.c` | 旧文言 10 | ✅ |
| `app/cplat/prod/libsrc/cplat/regex/regex.cc` | 旧文言 8、マーカー欠落 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/regex/regex_utf8.cc` | マーカー欠落 1、旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/abort.c` | マーカー欠落 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/elevated_process.c` | 旧文言 7、static 定義側の説明 15 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/host.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/memory_lock.c` | 旧文言 5、static 定義側の説明 22 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/module.c` | 旧文言 2、static 定義側の説明 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/process.c` | 旧文言 13、マーカー欠落 39、static 定義側の説明 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/process_priority_linux.c` | 旧文言 10 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/process_priority_windows.c` | 旧文言 12 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/shutdown.c` | 旧文言 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/stack_limit_linux.c` | 旧文言 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_dispose.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_info.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_init.c` | マーカー欠落 1、旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_is_default.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_is_failed.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/runtime/sym_loader_resolve.c` | マーカー欠落 1、旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/service/service.c` | 旧文言 19、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/service/service_linux.c` | 旧文言 9、static 定義側の説明 7 | ✅ |
| `app/cplat/prod/libsrc/cplat/service/service_linux_events.c` | 旧文言 9 | ✅ |
| `app/cplat/prod/libsrc/cplat/service/service_windows.c` | 旧文言 8 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_compile.c` | 旧文言 5、static 定義側の説明 7 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_describe.c` | 旧文言 2、static 定義側の説明 8 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_image.c` | マーカー欠落 13、旧文言 6、static 定義側の説明 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_slot.c` | 旧文言 13、static 定義側の説明 16 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/filter/filter_source.c` | 旧文言 7、static 定義側の説明 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_argument.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_catalog.c` | 旧文言 5 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_format.c` | 旧文言 7、static 定義側の説明 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_language.c` | 旧文言 4 | ✅ |
| `app/cplat/prod/libsrc/cplat/string_catalog/string_catalog_render.c` | 旧文言 2、static 定義側の説明 7 | ✅ |
| `app/cplat/prod/libsrc/cplat/sync/sync_descriptor.c` | 旧文言 2 | ✅ |
| `app/cplat/prod/libsrc/cplat/sync/sync_linux.c` | 旧文言 49、不要マーカー 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/sync/sync_windows.c` | 旧文言 49、不要マーカー 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/test/syslog_test.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw.c` | 旧文言 4、static 定義側の説明 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/backends/etw/trace_etw_session.c` | 旧文言 3、static 定義側の説明 12 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/backends/eventlog/trace_eventlog.c` | 旧文言 6、static 定義側の説明 9 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/backends/file/trace_file.c` | 旧文言 5、static 定義側の説明 18 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/backends/syslog/trace_syslog.c` | 旧文言 6、static 定義側の説明 5、不要マーカー 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/trace_common.c` | 旧文言 3、static 定義側の説明 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/trace/tracer.c` | 旧文言 35、static 定義側の説明 36 | ✅ |
| `app/cplat/prod/libsrc/cplat/win32/file_api.c` | 旧文言 6 | ✅ |
| `app/cplat/prod/libsrc/cplat/win32/library_api.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/win32/process_api.c` | 旧文言 1 | ✅ |
| `app/cplat/prod/libsrc/cplat/win32/service_api.c` | 旧文言 6 | ✅ |
| `app/cplat/prod/src/cmd/argparser-sample/argparser-sample.c` | static 定義側の説明 2 | ✅ |
| `app/cplat/prod/src/cmd/bench-hashtable/bench-hashtable.c` | static 定義側の説明 11 | ✅ |
| `app/cplat/prod/src/cmd/bench-io/bench_mmap.c` | 旧文言 3、static 定義側の説明 3 | ✅ |
| `app/cplat/prod/src/cmd/bench-io/bench_report.c` | 旧文言 4、static 定義側の説明 5 | ✅ |
| `app/cplat/prod/src/cmd/bench-io/bench_stdio.c` | 旧文言 3、static 定義側の説明 9 | ✅ |
| `app/cplat/prod/src/cmd/bench-io/bench_timer.c` | 旧文言 2、static 定義側の説明 3 | ✅ |
| `app/cplat/prod/src/cmd/bench-io/bench-io.c` | 旧文言 3、static 定義側の説明 12 | ✅ |
| `app/cplat/prod/src/cmd/bench-tracer/bench-tracer.c` | static 定義側の説明 4 | ✅ |
| `app/cplat/prod/src/cmd/compress-cli/compress-cli.c` | static 定義側の説明 1 | ✅ |
| `app/cplat/prod/src/cmd/eventlog-register/eventlog-register.c` | 旧文言 2、static 定義側の説明 4 | ✅ |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_etw_provider_dispose_on_unload.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_eventlog_sink_dispose_on_unload.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_syslog_sink_dispose_on_unload.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/libsrc/mock_cplat/trace/mock_cplat_trace_file_sink_dispose_on_unload.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/libsrc/stub_cplat/stub_path_format.c` | マーカー欠落 1 | ✅ |
| `app/cplat/test/libsrc/stub_cplat/stub_prompt_edit.c` | マーカー欠落 6 | ✅ |
| `app/cplat/test/libsrc/stub_cplat/stub_sync_descriptor.c` | マーカー欠落 2 | ✅ |
| `app/cplat/test/libsrc/stub_cplat/stub_trace_common.c` | マーカー欠落 3 | ✅ |
| `app/cplat/test/src/benchIoFailureTest/benchIoFailureTest.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/src/benchReportTest/benchReportTest.cc` | マーカー欠落 2 | ✅ |
| `app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/src/libcplatTest/prompt/pinnedPromptTest/promptPlatformFake.c` | マーカー欠落 4 | ✅ |
| `app/cplat/test/src/libcplatTest/prompt/promptPlatformTest/promptPlatformTest.cc` | マーカー欠落 3 | ✅ |
| `app/cplat/test/src/libcplatTest/prompt/promptTest/promptPlatformFake.cc` | マーカー欠落 7 | ✅ |
| `app/cplat/test/src/libcplatTest/regex/regexTest/regexUtf8Fake.cc` | マーカー欠落 2 | ✅ |
| `app/cplat/test/src/libcplatTest/runtime/elevatedProcessTest/elevatedProcessTest.cc` | マーカー欠落 1 | ✅ |
| `app/cplat/test/src/libcplatTest/service/serviceCommonTest/serviceCommonTest.cc` | マーカー欠落 8 | ✅ |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/filter_test_catalog.c` | 不要マーカー 2、旧文言 2 | ✅ |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFilterSlotTest/filter_test_context.c` | 不要マーカー 1、旧文言 1 | ✅ |
| `app/cplat/test/src/libcplatTest/string_catalog/stringCatalogFormatTest/fake_catalog.c` | 不要マーカー 14、旧文言 14 | ✅ |
| `app/cplat/test/src/libcplatTest/trace/traceTest/trace_file_internal_stub.c` | マーカー欠落 1 | ✅ |

### app/doxygen-sample (1 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/doxygen-sample/prod/src/merge.c` | 旧文言 2 | ✅ |

### app/override-sample (5 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/override-sample/prod/libsrc/base/base_calc.c` | 旧文言 1 | ✅ |
| `app/override-sample/prod/libsrc/base/console_output.c` | 旧文言 1 | ✅ |
| `app/override-sample/prod/libsrc/base/libbase_lifecycle.c` | 旧文言 1 | ✅ |
| `app/override-sample/prod/libsrc/base/sym_loader_libbase.c` | 旧文言 1 | ✅ |
| `app/override-sample/prod/libsrc/override/override_calc.c` | 旧文言 1 | ✅ |

### app/porter (60 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/porter/prod/libsrc/porter/api/api_context_cleanup.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/api/api_open_paths.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/api/api_open_paths_common.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/api/api_open_paths_tcp.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/api/api_open_paths_udp.c` | 旧文言 5 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_config_list_service_ids.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_config_validate_file.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_peer_disconnect.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_service_close.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_service_get_type.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_service_open.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_service_open_from_config.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/api/potr_service_send.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/infra/potr_result.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/infra/potr_send_queue.c` | 旧文言 22 | ✅ |
| `app/porter/prod/libsrc/porter/infra/potr_send_queue_abort.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/infra/potr_socket_io.c` | 旧文言 12 | ✅ |
| `app/porter/prod/libsrc/porter/infra/potr_tcp_control.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/infra/potr_trace.c` | 旧文言 3、static 定義側の説明 2 | ✅ |
| `app/porter/prod/libsrc/porter/potr_flow_control.c` | 旧文言 23 | ✅ |
| `app/porter/prod/libsrc/porter/potr_handle.c` | 旧文言 7 | ✅ |
| `app/porter/prod/libsrc/porter/potr_notify.c` | 旧文言 3 | ✅ |
| `app/porter/prod/libsrc/porter/potr_path_event.c` | 旧文言 14、static 定義側の説明 2 | ✅ |
| `app/porter/prod/libsrc/porter/potr_peer_table.c` | 旧文言 9 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/config_check.c` | 旧文言 5 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/config_decode.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/config_document.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/config_report.c` | 旧文言 5 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/config_schema.c` | 旧文言 10 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/packet.c` | 旧文言 11、static 定義側の説明 3 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/packet_seal.c` | 旧文言 6 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/path_group.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/path_group_context.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/receiver_report.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/seqnum.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/protocol/window.c` | 旧文言 10、static 定義側の説明 1 | ✅ |
| `app/porter/prod/libsrc/porter/security/certificate.c` | 旧文言 7 | ✅ |
| `app/porter/prod/libsrc/porter/security/potr_auth.c` | 旧文言 10 | ✅ |
| `app/porter/prod/libsrc/porter/thread/potr_connect_thread.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/thread/potr_connected_threads.c` | 旧文言 1 | ✅ |
| `app/porter/prod/libsrc/porter/thread/potr_health_thread.c` | 旧文言 9 | ✅ |
| `app/porter/prod/libsrc/porter/thread/potr_recv_thread.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/thread/potr_send_thread.c` | 旧文言 2 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_connect_prepare.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_dispatch.c` | 旧文言 3 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_fin.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_health.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_report.c` | 旧文言 4 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_session.c` | 旧文言 8 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_slot.c` | 旧文言 3 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_validate.c` | 旧文言 3 | ✅ |
| `app/porter/prod/libsrc/porter/thread/thread_recv_window.c` | 旧文言 5 | ✅ |
| `app/porter/prod/src/cmd/porter-config-check/porter-config-check.c` | static 定義側の説明 11 | ✅ |
| `app/porter/prod/src/cmd/porter-test/porter-test.c` | static 定義側の説明 29 | ✅ |
| `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer.c` | 旧文言 1 | ✅ |
| `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_linux.c` | 旧文言 5、static 定義側の説明 3 | ✅ |
| `app/porter/prod/src/cmd/tech-sample/tcpServer/tcpServer_windows.c` | 旧文言 5、static 定義側の説明 11 | ✅ |
| `app/porter/test/src/cmd/porterTestOutputTracerTest/porter-test.inject.c` | マーカー欠落 3 | ✅ |
| `app/porter/test/src/cmd/tcpServerTest/tcpServerTest.cc` | マーカー欠落 5 | ✅ |
| `app/porter/test/src/libporter/potrConnectedThreadsTest/potrConnectedThreadsTest.cc` | マーカー欠落 1 | ✅ |

### app/process-orchestration-sample (15 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_client.c` | 旧文言 4、マーカー欠落 3 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_deadline.c` | 旧文言 2、マーカー欠落 1 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_endpoint.c` | 旧文言 2、マーカー欠落 5 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_protocol.c` | 旧文言 6、マーカー欠落 7 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_server.c` | 旧文言 5、マーカー欠落 18 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c` | 旧文言 1、マーカー欠落 19 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c` | 旧文言 1、マーカー欠落 19 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c` | 旧文言 1、マーカー欠落 27 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/ipc/ipc_win_security.c` | 旧文言 3、マーカー欠落 1 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c` | 旧文言 11、マーカー欠落 2 | ✅ |
| `app/process-orchestration-sample/prod/libsrc/process_orchestration/orchestrator/orchestrator_protocol.c` | 不要マーカー 6、旧文言 6 | ✅ |
| `app/process-orchestration-sample/prod/src/cmd/orchestrator-bench/main.c` | マーカー欠落 5 | ✅ |
| `app/process-orchestration-sample/prod/src/cmd/orchestrator-child/main.c` | マーカー欠落 4 | ✅ |
| `app/process-orchestration-sample/prod/src/cmd/orchestrator-ctl/main.c` | マーカー欠落 3 | ✅ |
| `app/process-orchestration-sample/prod/src/cmd/orchestrator-parent/main.c` | マーカー欠落 13 | ✅ |

### app/service-sample (1 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/service-sample/prod/src/cmd/service-sample/service-sample.c` | 旧文言 1 | ✅ |

### app/string-catalog-sample (10 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/string-catalog-sample/prod/libsrc/samplecatalog/samplecatalog.c` | 旧文言 2 | ✅ |
| `app/string-catalog-sample/prod/libsrc/samplecatalog/samplecatalog_context.c` | 旧文言 1 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-command-sample/string-catalog-command-sample.c` | static 定義側の説明 5 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_filter_file.c` | 旧文言 2、static 定義側の説明 1 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_filter_share.c` | 旧文言 6 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_filter_share_region.c` | 旧文言 7 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_filter_warning.c` | 旧文言 1 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/sample_worker_context.c` | 旧文言 1 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-filter-sample/string-catalog-filter-sample.c` | static 定義側の説明 16 | ✅ |
| `app/string-catalog-sample/prod/src/cmd/string-catalog-library-sample/string-catalog-library-sample.c` | static 定義側の説明 3 | ✅ |

### app/struct-meta (25 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/struct-meta/prod/libsrc/struct_meta/access/access.c` | 旧文言 6 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/access/path.c` | 旧文言 2 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/arena.c` | 旧文言 1、マーカー欠落 3、static 定義側の説明 2 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/build.c` | マーカー欠落 1、static 定義側の説明 10 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/catalog/catalog.c` | マーカー欠落 7、static 定義側の説明 4 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/json/decode.c` | 不要マーカー 1、旧文言 1、static 定義側の説明 4 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/json/encode.c` | 不要マーカー 1、旧文言 1、static 定義側の説明 4 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/json/file.c` | 不要マーカー 2、旧文言 2 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/layout/layout.c` | 旧文言 1、マーカー欠落 3、static 定義側の説明 1 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/meta/bytes.c` | マーカー欠落 5 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/meta/index.c` | 旧文言 4、static 定義側の説明 7 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/meta/integer.c` | 旧文言 5 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/meta/validate.c` | 旧文言 1 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/parse/ast.c` | 不要マーカー 1、旧文言 1、マーカー欠落 5 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/parse/diagnostic.c` | 旧文言 1、マーカー欠落 1 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/parse/doc.c` | 旧文言 6、不要マーカー 1 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/parse/parse.c` | マーカー欠落 2、static 定義側の説明 1 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/patch/patch.c` | 旧文言 2、static 定義側の説明 14 | ✅ |
| `app/struct-meta/prod/libsrc/struct_meta/print/print.c` | 旧文言 1 | ✅ |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit.c` | マーカー欠落 1、static 定義側の説明 17 | ✅ |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_emit_array.c` | 旧文言 1 | ✅ |
| `app/struct-meta/prod/src/cmd/struct-meta-gen/struct_meta_gen_main.c` | static 定義側の説明 1 | ✅ |
| `app/struct-meta/prod/src/cmd/struct-meta-sample/struct_meta_sample.c` | static 定義側の説明 13 | ✅ |
| `app/struct-meta/test/src/structMetaCatalogIndexFailureTest/catalog_unreferenced_stubs.c` | マーカー欠落 3 | ✅ |
| `app/struct-meta/test/src/structMetaSampleIoTest/structMetaSampleIoTest.cc` | マーカー欠落 1 | ✅ |

### app/subfolder-sample (5 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/subfolder-sample/prod/libsrc/libsubfolder-sample/func.c` | 旧文言 1 | ✅ |
| `app/subfolder-sample/prod/libsrc/libsubfolder-sample/subfolder_a/func_a.c` | 旧文言 1 | ✅ |
| `app/subfolder-sample/prod/libsrc/libsubfolder-sample/subfolder_b/func_b.c` | 旧文言 1 | ✅ |
| `app/subfolder-sample/prod/src/cmd/sample-app/subfolder_a/helper_a.c` | 旧文言 1 | ✅ |
| `app/subfolder-sample/prod/src/cmd/sample-app/subfolder_b/helper_b.c` | 旧文言 1 | ✅ |

### app/tutorial (1 ファイル)

| ファイル | 検出 | 状態 |
| --- | --- | --- |
| `app/tutorial/test/src/static-access/sample-static-lib/samplestatic.c` | 不要マーカー 1、旧文言 1 | ✅ |
