<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-11-30 06:45:00 JST
最終更新エージェント: kiro (セッション ID: sess_f6684beb-1254-416c-aa91-acf5155b501e)
稼働 OS: Windows
上流文書: `261130-doxygen-marker-followup-overview.md`、`261130-doxygen-marker-followup-discussion.md`、`261130-doxygen-marker-followup-lightadr.md`、対策元の `261129-doxygen-marker-audit-backlog.md`。いずれも削除されている場合があります。
下流文書: `261130-doxygen-marker-followup-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。全体管理文書の再開手順に従い、作業 WBS の `← **CURRENT**` の項目から再開します。
-->

# 261130 Doxygen マーカー残課題対処 最終仕様

ファイル名: `261130-doxygen-marker-followup-design.md`

## 目的と範囲

前案件 (`261129-doxygen-marker-audit`) の残課題 BL-001〜BL-005 を対処します。

| 課題 | 対処の概要 |
| --- | --- |
| BL-005 | `test/` 配下を規範と検出の対象外にし、`test/` 配下のマーカー 80 件を除去する |
| BL-002 | 定義側のタグなしコメント 44 件を前方宣言へ移し、検出を広げる |
| BL-001、BL-004 | 前方宣言のコメントを実装と突き合わせ、説明を実装に合わせる |
| BL-003 | 原因 (Defender の誤検知) と対処を、ワークスペース作業ガイドへ記載する |

対象 app は、前案件と同じ 12 app です。変更の範囲は、コメント、誘導マーカー、空行、前方宣言のコメントに限ります。関数の本体、シグネチャ、並び順は変更しません。ただし、「実装を直す例外」に挙げる 1 関数だけは、関数の本体を直します。

## BL-005 テスト コードの扱い

### 規範

- `app/<name>/test/` 配下の C/C++ (`.c`、`.cc`、`.cpp`) は、誘導マーカーと static 関数の前方宣言の Doxygen コメントの規則の対象外とします。
- `doxygen-comment-guideline.md` の「定義側の誘導マーカー」節に、この対象外を明記します。

> [!NOTE]
> トップ ダウン配置の規範 (`coding-guideline.md` の「関数の記載順と前方宣言」) が、`test/` 配下を適用範囲に含めないことと同じ扱いです。テストが prod の関数を置き換える fake、stub、mock の定義は、prod のヘッダーの宣言を参照するため、マーカーを置きません。

### 検出スクリプト

- `check_c_doxygen_marker.py` は、`app/<name>/` からの相対パスの先頭が `test` のファイルを、検査しません。ディレクトリ指定でも、ファイルの直接指定でも同じです。
- 単体テストに、`test/` 配下のファイルを検査しないことを加えます。

### 除去

- 対象は、前案件のコミットで変更された `test/` 配下の 29 ファイル (マーカー 80 件。内訳は、前案件で付与した 61 件と、前案件より前からあった 19 件) です。
- 各ファイルを、前案件のコミットの 1 つ前 (`HEAD~1`) の内容へ戻したうえで、旧文言のマーカー (19 件) とその後の空行を、スクリプトで削除します。前案件の変更 (新しい文言への置き換え、マーカーの追加、周辺の空行) は、すべて元に戻ります。
- 確認: 削除後の内容は、`HEAD~1` の内容から、旧文言のマーカーと直後の空行だけを除いたものと一致すること。コード (コメントと空白を除くトークン) が `HEAD~1` と一致すること。

## BL-002 定義側のタグなしコメント

### 規範

- 前方宣言を持つ関数の定義側には、マーカーと空行の後に、`@details` で始まる Doxygen コメントだけを置けます。
- `@details` で始まらない Doxygen コメント (タグなしの 1 行コメント、`@copydoc` など) は、前方宣言へ移します。文言は変えず、`@param` などを足しません。

### 検出スクリプト

- `static-doc-on-definition` (static 関数) と `doc-duplicate` (公開関数と内部共有関数) の判定を、「定義側の Doxygen コメントが、`@brief`、`@param`、`@return` を持つ」から、「宣言側が存在し、定義側の Doxygen コメントが `@details` で始まらない」へ広げます。
- 単体テストに、タグなしの 1 行コメントと `@copydoc` を加えます。

### 移動

- 対象は、44 件 (13 ファイル、うち `@copydoc` 2 件) です。前方宣言に Doxygen コメントがなければ、そのコメントを前方宣言に置きます。前方宣言にすでに Doxygen コメントがある場合は、`@details` として、その詳細に併記します。定義側にはマーカーと空行を置きます。
- 実行は、grok-4.7 (effort high) です。判断が難しい箇所は、エージェントが直接実施します。

## BL-001 と BL-004 の突き合わせ

### 対象

前案件のコミット (root `f98cda40`、`app/porter` `7dba478`、`app/cplat` `20efdee1`、`app/cjson` `9fe4f05`) の差分で、前方宣言の Doxygen コメントに `@param`、`@return`、`@retval`、単位が純増した関数と、BL-004 の例 (`poll_with_cancel`、`process_shared_event`、`send_once`) です。純増は約 480 行です。

### 手順

1. 差分から、純増のあるコメント `fn` の一覧を、スクリプトで抽出する (ファイル、関数名、追加行)。
2. エージェントが、ファイルごとに、前方宣言のコメント全体と実装を読み、次を確認する。
    - `@param` の方向 (`[in]`、`[out]`、`[in,out]`)、NULL の可否、単位
    - `@return` と `@retval` の値と条件
    - 概要と詳細が、実装の動作と一致すること (BL-004 の観点)
3. 結果を、作業用の文書 (`261130-doxygen-marker-followup-review.md`) に、1 関数 1 行で記録する (一致、修正、報告のいずれか)。
4. 「修正」は、コメントだけを実装に合わせる。簡単な修正は grok-4.7 (effort high)、難しい修正はエージェントが直接実施する。
5. 実装が誤りに見える箇所は、直さず、「報告」として残課題へ記録する。

### 実装を直す例外

`app/cplat/prod/libsrc/cplat/net/socket_watch_windows.c` の static 関数 `process_shared_event` だけは、コメントではなく実装を直します。引数 `wait_error` への 2 か所の書き込みの前に `if (wait_error != NULL)` を足し、コメントの「NULL 可」を残します。

> [!NOTE]
> 同じファイルの出力の引数 (`terminal_out`、`connect_error_out`、`interrupted_out`) は、書く前に NULL を確かめます。この関数もその扱いにそろえます。確認は、Windows の cplat の再ビルドと socket_watch のテストで行います。

## clang-format による整形

- この案件で変更した C/C++ のうち、ルートの `.clang-format` に合わない 8 ファイル (`prod/` 配下 3、`test/` 配下 5) を、ファイル全体で `clang-format -i` により整形します。
- 確認: 整形の後に、コメントと空白を除いたコードのトークンが整形の前と一致すること。ただし、`.clang-format` の `InsertBraces` が制御文に足す波かっこは除いて比べます。`clang-format --dry-run --Werror` が、この案件で変更したすべての C/C++ で指摘 0 件になること。
- `test/` 配下の除去の確認 (`HEAD~1` からマーカーだけを除いた内容との一致) は、整形の前に行います。

## BL-003 原因の記録

- 原因は、Microsoft Defender が、`make` が起動する `sh.exe` のコマンド行 (`hashtable_create.c` を含むもの) をトロイの木馬として誤検知し、プロセスをブロックしたことです。
- `workspace-agent-workflow.md` の「ビルドとテスト」に、Windows でビルドが `CreateProcess` のアクセス拒否 (`e=5`) で失敗し、Defender の通知がある場合の対処 (通知の内容を確認し、`make` が実行するコマンドであることを確認したうえで許可する) を記載します。
- 対策元の残課題一覧の BL-003 を、クローズ (対応済み) にします。

## 検証

変更した app で、前案件と同じ検証を行います。

| 項目 | 基準 |
| --- | --- |
| `check_c_doxygen_marker.py` (対象 app、`test/` を除く) | 0 件 |
| `check_c_blank_lines.py` のマーカー関連 2 種別 (追跡対象) | 0 件 |
| `check_c_topdown.py` (変更したファイル) | 変更前から増えない |
| コードの同一性 (コメントと空白を除くトークンの一致、変更したファイル) | すべて一致 |
| HEAD とステージング | 変化なし |
| `make` と `make doxy` (変更した app) | 成功、`.warn` は空、Doxygen の警告 0 件 |
| `bin_test` (`check_c_doxygen_marker`、`check_c_blank_lines`) | 合格 |
| Markdown の機械整形 | 指摘 0 件 |

## 受入条件

1. `test/` 配下の C/C++ に、誘導マーカーが 0 件である。
2. `check_c_doxygen_marker.py` が、`test/` 配下を検査せず、対象 app で 0 件を返す。
3. 前方宣言を持つ関数の定義側に、`@details` で始まらない Doxygen コメントが 0 件である。
4. 純増のある前方宣言のコメントのすべてが、実装と突き合わせ済みで、結果が記録されている。
5. 食い違いは、コメントだけが修正され、実装が誤りに見える箇所は、残課題に記録されている。
6. 検証の表の基準を、すべて満たす。
7. `doxygen-comment-guideline.md` と `workspace-agent-workflow.md` が更新されている。

## 知見の反映計画

| 反映先 | 内容 |
| --- | --- |
| `app/general/docs/doxygen-comment-guideline.md` | `test/` 配下の対象外、定義側の Doxygen コメントは `@details` で始めること |
| `app/general/docs/workspace-agent-workflow.md` | Windows で Defender の誤検知がビルドを止めた場合の対処 |
| `app/general/bin/check_c_doxygen_marker.py` | docstring へ、`test/` 配下の対象外と、検出の拡張を記載する |

## 前提と制約

> [!WARNING]
> Git の書き込み操作 (ステージング、コミット、アンステージ、スタッシュ) は、ユーザーの個別の指示があるまで行いません。前案件の変更は、コミット済みです (プッシュはしていません)。今回の変更は、新しい差分として、未ステージのまま残ります。
