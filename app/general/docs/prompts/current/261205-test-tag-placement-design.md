<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-06 12:20:00 JST
最終更新エージェント: claude code (Opus 5.5) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-test-tag-placement-overview.md` (全体管理文書)、`261205-test-tag-placement-discussion.md` (検討用 Markdown)、`261205-test-tag-placement-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 確認タグの置き場所の拡張 最終仕様

ファイル名: `261205-test-tag-placement-design.md`

## 目的

`EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` のエビデンスのタグを、文の直前のコメント行にも置けるようにし、置き場所を「文の直前のコメント行、または行末」の 1 つの規則にそろえます。行末のタグのために clang-format が引数の途中で折り返した確認の文を、読みやすい形へ戻します。

あわせて、関数名の `()` の診断 (`test-comment-function-paren`) が保証する範囲を正本に明記します。

利用者は、テストを書く開発者と、テストを読むレビュー担当です。

## 対象と範囲

### 対象

- docsfw のタグの検査 (`text_style_jp.py --mode cpp --dry-run` の `test-comment-assertion-check`、`test-comment-on-call-state`、`test-comment-expect-call-check`、`test-comment-expect-call-step`、`test-comment-expect-call-step-without-action`、`test-comment-pre-assert-phase`) と、その単体テスト
- タグの置き場所の規則の正本 (docsfw の `text_style_jp.md`、testfw の `about-test-phase.md`) と、直後のコメント行にタグを置く例を持つ文書 (`app/general/docs/testing-tutorial.md`)
- Git 管理下の第一者のテストの `.cc` (ルートのリポジトリの app、cplat、porter、cjson、lua、sqlite、zlib、openssl、testfw)
- `test-comment-function-paren` の説明 (docsfw の `text_style_jp.md`)

### 対象外

- エビデンスの抽出 (`framework/testfw/bin_internal/test_summary.py`)。コメントを行ごとに読み、タグを出現順に並べるため、タグの位置を変えても、出現順が同じであれば出力は変わりません。
- ラムダの本体の中のタグ (`EXPECT_CALL` の 57 文)。ラムダの中の文に付くタグで、数える扱いを維持し、移行もしません。
- 確認のマクロを含まない文の `[状態]` と `[手順]` のタグ。検査の対象ではなく、置き方 (行末、または文の直前の行) は変更しません。
- `test-comment-function-paren` の実装。診断の対象は広げません。
- `text_style_jp.py --mode cpp` のそのほかの診断と整形の規則
- Markdown の発行 (Pandoc と MkDocs)。この検査は C++ のテスト ソースだけを対象とし、発行の経路を通りません。

### 現状の件数

2026-12-05 に、Git 管理下のテストの `.cc` 1,221 本 (`.cpp` は 0 本) を、検査と同じ関数で走査した結果です (ルート 71e500cb、cplat 309b218b、porter 0ac3525、docsfw 336659e、testfw ccd54c1)。

Table: 検査の対象の文と移行の対象の件数

| 区分 | `EXPECT_*` と `ASSERT_*` | `EXPECT_CALL` | `ON_CALL` |
| --- | --- | --- | --- |
| 検査の対象の文 | 18,419 文 | 4,340 文 | 1,415 文 |
| 折り返され、最後の行の `;` の後ろに確認のタグがある文 (移行 1 の対象) | 7,946 文 | 対象外 | 対象外 |
| 必要なタグを直後のコメント行に頼っている文 (移行 2 の対象) | 2,592 文 | 3,691 文 | 447 文 |

「必要なタグを直後のコメント行に頼っている文」は、いまの検査には合格し、文内と文末の行のコメントだけでは合格しない文です。移行 2 の対象は、合わせて 6,730 文です。

- 移行 1 の 7,946 文のうち、タグを除けば 120 桁以内の 1 行に収まる文は、概算で 7,822 文です。
- `EXPECT_CALL` の 3,691 文のうち 1,914 文は、文末の行の行末にタグを置き、続くコメント行に別のタグを置く形です。残りは、文末の行にタグがなく、続くコメント行だけにタグを置く形です。
- `ON_CALL` の 447 文は、すべて、続くコメント行だけにタグを置く形です。
- 文内のコメントにタグを持つ `EXPECT_CALL` は 62 文です。57 文はラムダの本体の中のタグ (`[Pre-Assert手順]` など) で、5 文は連鎖の途中の行にタグを置く形です (移行 4 の対象。すべて cplat)。
- 文末と同じ行に必要なタグをすべて持ち、直後のコメント行にも別のタグが続く文は 67 文です (移行 3 の対象)。

Table: リポジトリごとの移行の対象

| リポジトリ | app | 移行 1 | 移行 2 (`EXPECT_*` と `ASSERT_*`) | 移行 2 (`EXPECT_CALL`) | 移行 2 (`ON_CALL`) | 対象のファイル |
| --- | --- | --- | --- | --- | --- | --- |
| ルート | calc | 7 | 1 | 13 | 0 | 8 |
| ルート | override-sample | 19 | 11 | 17 | 3 | 3 |
| ルート | process-orchestration-sample | 54 | 140 | 15 | 0 | 9 |
| ルート | service-sample | 14 | 0 | 53 | 0 | 1 |
| ルート | string-catalog-sample | 172 | 72 | 19 | 0 | 13 |
| ルート | struct-meta | 274 | 51 | 44 | 0 | 18 |
| ルート | tutorial | 3 | 0 | 0 | 0 | 3 |
| cplat | cplat | 6,313 | 1,197 | 2,688 | 132 | 208 |
| porter | porter | 950 | 1,094 | 788 | 312 | 74 |
| cjson | cjson | 73 | 16 | 9 | 0 | 5 |
| lua | lua | 5 | 0 | 10 | 0 | 2 |
| sqlite | sqlite | 15 | 0 | 9 | 0 | 2 |
| zlib | zlib | 13 | 4 | 15 | 0 | 3 |
| openssl | openssl | 11 | 0 | 9 | 0 | 1 |
| testfw | testfw | 23 | 6 | 2 | 0 | 4 |
| 合計 | | 7,946 | 2,592 | 3,691 | 447 | 354 |

ルートのリポジトリの対象のファイルは 55 本です。

> [!NOTE]
> 件数は、着手の時点の作業ツリーで数え直します。並行する案件がテストを追加または改名すると、件数とファイル名が変わります。

## 仕様

### タグの置き場所の規則

`EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` の文に必要なタグは、次のどちらかに置きます。

1. 文末と同じ行 (行末のコメント)
2. 文の直前のコメント行

文の直後のコメント行には置きません。行末のコメントの下に桁をそろえて続けるコメント行も、直後のコメント行です。

使い分けは次のとおりです。

- タグが 1 つで、行末に置いても 120 桁以内に収まる場合は、行末に置きます。
- 行末に置くと 120 桁を超える場合は、文の直前のコメント行に置きます。
- 1 つの文に複数のタグを付ける場合 (`EXPECT_CALL` の `[Pre-Assert確認_*]` と `[Pre-Assert手順]`、準備と確認を兼ねる `ASSERT_*` の `[状態]` と `[状態確認]`) は、すべてのタグを文の直前のコメント行に、エビデンスへ出力する順で並べます。
- 複数行にわたる文 (`EXPECT_CALL(...).WillOnce(...)` の連鎖など) の「行末」は、`;` のある最後の行の行末です。検査が、いまも「文末と同じ行」を、文を終える `;` のある行で判定しているためです。
- 連鎖の途中の行には、タグを置きません。連鎖の動作ごとにタグがある場合も、複数のタグとして、すべて文の直前のコメント行に並べます。この規則に例外は設けません。
- ラムダの本体の中のタグは、ラムダの中の文に付くタグです。この規則の対象の文のタグではなく、置き方は変えません。

> [!NOTE]
> 検査は、ラムダの本体の中のタグを数えるために、文内のコメントのタグを数える扱いを残します。このため、連鎖の途中の行に置いたタグは検査では指摘されず、規則の正本だけで定めます。タグが 1 つの場合も、置ける場所は上の使い分けの「行末」(最後の行) と「直前の行」だけで、連鎖の途中の行は含みません。

```cpp
    // タグが 1 つで、行末に置いても 120 桁以内に収まる場合
    EXPECT_EQ(2, b); // [確認_正常系] - b が 2 であること。
    EXPECT_CALL(mock, Stop()).Times(0); // [Pre-Assert確認_異常系] - Stop() が呼び出されないこと。

    // 行末に置くと 120 桁を超える場合
    // [状態確認] - ワーカーの同期オブジェクトを用意できること。
    ASSERT_EQ(CPLAT_OK, test_filter_sample_prepare_worker_sync());

    // 複数のタグを付ける場合
    // [Pre-Assert確認_正常系] - fsync() が kFakeFd を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - fsync() から 0 を返す。
    EXPECT_CALL(mock_unistd_, fsync(_, _, _, kFakeFd)).WillOnce(Return(0));

    // [状態] - cplat_strncpy() から 0 を返すように既定動作を設定する。
    ON_CALL(mock_cplat_, cplat_strncpy(_, _, _, _)).WillByDefault(Return(0));

    // 複数行にわたる連鎖で、タグが 1 つの場合 (最後の行の行末)
    EXPECT_CALL(mock_cplat, cplat_local_lock_try_lock(_))
        .Times(0); // [Pre-Assert確認_異常系] - cplat_local_lock_try_lock() が呼び出されないこと。
```

この置き方は、確認のマクロを含まない文の `[状態]` と `[手順]` のタグの置き方 (行末、または文の直前の行) と同じ向きです。

> [!IMPORTANT]
> 行末のコメントにタグを置き、次の行に桁をそろえた継続行で別のタグを続ける形は、これまでの `about-test-phase.md` の例の形です (`EXPECT_CALL` の行末の `[Pre-Assert確認_*]` と次の行の `[Pre-Assert手順]`、`ASSERT_*` の行末の `[状態]` と次の行の `[状態確認]`)。継続行は直後のコメント行にあたるため、この形は廃止します。桁をそろえた継続行を例外として認めることはしません。既存の `EXPECT_CALL` の 1,914 文を含め、該当する文は、すべてのタグを順序を保ったまま文の直前へ移します。

### 検査の仕様

`framework/docsfw/bin_internal/text_style_jp_frontends.py` (docsfw 336659e) を変更します。

#### タグを数える範囲

`_find_cpp_test_comment_findings` (1480 行目から) は、`EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` のすべてで、タグを数える範囲を次のとおりにします。

Table: 対象のマクロの文のタグを数える範囲

| 範囲 | 変更前 | 変更後 |
| --- | --- | --- |
| 文内のコメント | 数える | 数える |
| 文末と同じ行のコメント | 数える | 数える |
| 文の直前のコメントの塊 | 数えない | 数える |
| 文の直後のコメント行 | 数える | 数えない |

「文の直前のコメントの塊」は、次の条件で定めます。

- 文の先頭のマクロが、その行の最初のトークンである場合だけ数えます。同じ行に 2 つの文が並ぶ場合に、直前のコメントの塊を 2 つの文で共有させないためです。検査の範囲の中に、マクロが行の最初のトークンでない文は、現在ありません。
- 文の先頭の行の直前から上へ、コメントと空白だけの行が続く範囲です。
- 空行、コードを含む行、フェーズのコメント (`// Arrange`、`// Pre-Assert`、`// Act`、`// Assert`、`// Cleanup`。`_N` 付きを含む)、検査の範囲 (テスト本体またはサブ手順の範囲) の先頭で終わります。

どのマクロも直後のコメント行を取り込まないため、1 つのコメント行が 2 つの文に数えられることはありません。コメントだけの行は、次の文の直前の塊だけに属します。

直後のコメント行を取り込む `_find_associated_test_comment_end` (1199 行目から) は、呼び出し元がなくなるため削除し、直前のコメントの塊の先頭を返す関数に置き換えます。

#### 規則ごとの判定

判定の内容は変えず、判定に使うコメントの範囲だけを上の表のとおりに変えます。

Table: 診断の規則と変更の内容

| 規則 | 判定している箇所 (行) | 変更 |
| --- | --- | --- |
| `test-comment-assertion-check` | 1579 行目から | コメントの範囲だけを変更 |
| `test-comment-on-call-state` | 1526 行目から | 同上 |
| `test-comment-expect-call-check` | 1536 行目から | 同上 |
| `test-comment-expect-call-step` | 1561 行目から | 同上 (`[Pre-Assert手順]` の有無を、直前の塊、文内、文末の行から判定) |
| `test-comment-expect-call-step-without-action` | 1570 行目から | 同上 |
| `test-comment-expect-call-default-action` | 1550 行目から | 変更なし (コメントを見ない) |
| `test-comment-pre-assert-phase` | `_find_cpp_phase_comment_findings` (1301 行目から) の 1341 行目と 1382 行目から | Cleanup の `EXPECT_CALL` に付く `[Pre-Assert確認_*]` と `[Pre-Assert手順]` を指摘しない範囲を、「文の先頭から直後のコメント行まで」から「直前のコメントの塊の先頭から文末の行まで」へ変更。指摘しない扱いは変えず、タグを数える範囲の変更に合わせるだけである |

変更後の判定の例です。

```cpp
    EXPECT_EQ(1, first);
    // [確認_正常系] - second が 2 であること。
    EXPECT_EQ(2, second);
```

1 つ目の文はタグがないため指摘し、2 つ目の文は合格とします。

```cpp
    EXPECT_CALL(mock, Run()).WillOnce(Return(0));
    // [Pre-Assert確認_正常系] - Run() が 1 回呼び出されること。
    // [Pre-Assert手順] - Run() から 0 を返す。
    ASSERT_EQ(0, start());
```

`EXPECT_CALL` は、`test-comment-expect-call-check` と `test-comment-expect-call-step` で指摘します。2 行のコメントは `ASSERT_EQ` の直前の塊で、`[Pre-Assert確認_正常系]` は確認のタグの形に合うため、`ASSERT_EQ` は合格とします。

```cpp
    EXPECT_CALL(mock, Run())
        .WillOnce(Return(0)); // [Pre-Assert確認_正常系] - Run() が 1 回呼び出されること。
                              // [Pre-Assert手順] - Run() から 0 を返す。
```

`[Pre-Assert手順]` が直後のコメント行にあるため、`test-comment-expect-call-step` で指摘します。

そのほかの仕様は変更しません。

- 診断の規則名、メッセージ、報告する位置 (マクロの位置)
- タグの形 (`_TEST_ASSERTION_CHECK_TAG_RE`、`_TEST_ON_CALL_STATE_TAG_RE`、`_TEST_EXPECT_CALL_CHECK_TAG_RE`、`_TEST_EXPECT_CALL_STEP_TAG_RE`)
- 入れ子のマクロを外側の文のコメントで代表する扱い
- 検査は桁数とタグの個数による使い分けを見ません。使い分けは規則の正本で定め、桁数は clang-format の結果で確かめます。

### 検査の単体テスト

- `framework/docsfw/bin_test/test_test_comment_tag_placement.py` を新設し、次の場合を確かめます。
    - 直前のコメント行のタグだけを持つ `EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` の文が合格すること
    - 直前のコメントの塊が複数行でも合格すること (`[Pre-Assert確認_*]` と `[Pre-Assert手順]` の 2 行を含む)
    - 直後のコメント行のタグだけを持つ文を、マクロの種類ごとの規則で指摘すること
    - 行末に `[Pre-Assert確認_*]`、直後のコメント行に `[Pre-Assert手順]` を持つ、動作を指定した `EXPECT_CALL` を、`test-comment-expect-call-step` で指摘すること
    - 連続する 2 つの文がコメント行 1 行を挟む場合に、前の文だけを指摘すること
    - 空行、コードの行、フェーズのコメントを挟んだ上のコメントを数えないこと
    - 複数行にわたる連鎖の最後の行の行末のタグと、連鎖の途中の行のコメントのタグを数えること
    - 動作を指定しない `EXPECT_CALL` の直前の塊に `[Pre-Assert手順]` がある場合に、`test-comment-expect-call-step-without-action` で指摘すること
    - Cleanup の `EXPECT_CALL` の直前の塊にある `[Pre-Assert確認_*]` を、`test-comment-pre-assert-phase` で指摘しないこと
    - サブ手順の範囲の中の文にも同じ規則が働くこと
- `framework/docsfw/bin_test/test_test_comment_subprocedures.py` の `test_annotated_assert_and_expectation_pass` (27 行目から) は、`EXPECT_CALL` の直後のコメント行に `[Pre-Assert手順]` を置いています。新しい置き方へ書き換えます。
- `framework/docsfw/bin/text_style_jp.py` の組み込みのテスト (`--test`) のうち、次の 4 つの場合の入力と期待値を、新しい規則に合わせて書き換えます。

Table: 書き換える組み込みのテスト

| 行 | 場合 | 書き換えの理由 |
| --- | --- | --- |
| 1560 行目から | 同一行と直後のコメントにある正規タグを受理する | 直後のコメント行のタグを合格にしている |
| 1591 行目から | `WillRepeatedly` は手順コメントを必要とし、`Times` は必要としない | `[Pre-Assert確認_*]` を直後のコメント行に置いている |
| 1617 行目から | 動作を注入しない `EXPECT_CALL` の判定 | `[Pre-Assert手順]` を直後のコメント行に置いている |
| 1655 行目から | 前置、空行後、フェーズ境界後、旧タグを関連コメントとみなさない | 直前のコメント行のタグを数えないことを期待値にしている |

### 既存のテストの移行

すべての第一者のテストを、この案件で移行します。移行は次の 4 つです。

Table: 移行の内容

| 移行 | 対象 | 操作 |
| --- | --- | --- |
| 移行 1 | 折り返され、最後の行の `;` の後ろに確認のタグがある `EXPECT_*` と `ASSERT_*` の文 | 行末のコメントを、文の直前のコメント行へ移す |
| 移行 2 | 必要なタグを直後のコメント行に頼っている `EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` の文 | 文末と同じ行のコメント (ある場合) と、必要なタグを含む直後のコメント行を、順序を保ったまま文の直前へ移す |
| 移行 3 | 文末と同じ行に必要なタグをすべて持ち、直後のコメント行にもタグ付きのコメントが続く 67 文 | 67 か所をすべて読んで判断し、続くコメント行が前の文の説明である場合は、行末のタグと続くコメント行を、順序を保ったまま前の文の直前へ移す。次のコードの説明である場合は、変更しない |
| 移行 4 | 連鎖の途中の行にタグを置く `EXPECT_CALL` の 5 文 (cplat の `consoleWriteTest.cc`、`hashtableMoreTest.cc`、`hashtableTest.cc`、`stringCatalogFilterSourceTest.cc` の 2 文) | 文内と行末のすべてのタグを、順序を保ったまま文の直前のコメント行へ移す |

移行 2 で移す範囲は、文末と同じ行のコメントから、その文に必要なタグを含む最後のコメント行までです。それより後ろのコメント行 (次の文の `[状態]` や `[手順]` など) は移しません。

進め方は次のとおりです。

1. 一時スクリプトで、移行 1、移行 2、移行 4 のタグを移します。スクリプトはセッション用の一時ディレクトリに置き、リポジトリには追加しません。移行は 1 回だけで、移行の後は対象の文が残らず、結果はスクリプトに依存しない「機械的な確認」で確かめるためです。
2. 変更したファイルへ clang-format を適用します。直前の行へ移したタグが 1 つだけで、文の最後の行の行末に置いて 120 桁以内に収まる文は、タグを行末へ戻します。
3. 「機械的な確認」をすべて実施します。
4. スクリプトで移せない箇所と、機械的な確認が一致しない箇所は、手作業で直し、同じ確認をやり直します。文内にタグ付きのコメントを持つ文 (移行 4 の 5 文を含む) は、タグの出現順が変わる可能性があるため、この対象になる見込みです。
5. 移行 3 は、次の「移行 3 の判断と適用」の手順で行います。

移行は、コメントの位置と空白だけを変えます。コードのトークン、タグの文面、タグの出現順は変えません。

移行の前後の例です。

```cpp
    // 移行の前
    EXPECT_CALL(mock_unistd_, fsync(_, _, _, kFakeFd))
        .WillOnce(Return(0)); // [Pre-Assert確認_正常系] - fsync() が kFakeFd を指定して 1 回呼び出されること。
                              // [Pre-Assert手順] - fsync() から 0 を返す。
    ASSERT_EQ(CPLAT_OK, cplat_socket_watch_attach(kSocket, &send_watch, &detail));
    // [状態確認] - cplat_socket_watch_attach() の戻り値が CPLAT_OK であること。
```

```cpp
    // 移行の後
    // [Pre-Assert確認_正常系] - fsync() が kFakeFd を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - fsync() から 0 を返す。
    EXPECT_CALL(mock_unistd_, fsync(_, _, _, kFakeFd)).WillOnce(Return(0));
    // [状態確認] - cplat_socket_watch_attach() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_socket_watch_attach(kSocket, &send_watch, &detail));
```

#### 移行 3 の判断と適用

文末と同じ行に必要なタグをすべて持ち、直後のコメント行にも別のタグが続く文が 67 文あります (`EXPECT_*` と `ASSERT_*` が 63 文、`ON_CALL` が 4 文、`EXPECT_CALL` が 0 文)。行末のタグで検査に合格するため、移行 2 の対象にはなりません。直後のコメント行に確認のタグが続く文が 4 文、`[状態]` または `[手順]` だけが続く文が 63 文です。新しい規則では、直後のコメント行は次の文の直前のコメントとして読まれるため、続くコメント行がどちらの説明かを 1 か所ずつ判断します。

手順は次のとおりです。

1. 着手の時点の作業ツリーで、この文書の件数と同じ走査により 67 か所を列挙し直します。列挙は、ファイル、行番号、前の文、行末のタグ、続くコメント行、その次のコードを含めます。
2. 67 か所の判断を、外部の CLI の agy に委譲します。モデルは `gemini-4-hydrogen-high` とし、`agy --dangerously-skip-permissions` で起動します。委譲の前に、`select-delegation-agent` スキルの手順で agy の残量を確かめます (委譲先とモデルは決まっているため、割り当ての合意は改めて求めません)。
3. agy には、1 か所ごとに「前の文の説明」または「次のコードの説明」のどちらかと、その根拠を返させます。agy に委ねるのは判断だけで、ファイルの変更はさせません。
4. 統括は、67 か所の判断と根拠をすべて確かめます。統括の判断が agy と異なる箇所は、移行を適用せずに一覧にしてユーザーに確認します。
5. 「前の文の説明」と確定した箇所に、移行 3 の操作を適用します。複数のタグを持つことになる文は、すべてのタグを文の直前のコメント行に並べる規則に従います。
6. 機械的な確認を行います。移した結果、エビデンスの出力 (`test_summary.py` の出力) が変わる箇所は、変更を元に戻し、報告します。

67 か所の判断の一覧 (箇所、agy の判断と根拠、統括の確認の結果、適用の有無) は、全体管理文書の「反映と検証の記録」に残します。移す件数は、判断の結果で確定します。

> [!NOTE]
> agy に委ねる範囲を判断だけにするのは、委譲の対象が 67 か所の判断と定められているためです。適用は、ほかの移行と同じく統括が行い、機械的な確認で確かめます。統括の判断が agy と異なる箇所をユーザーに確認するのは、作業中に生じた新しい判断を独断で決めないためです。

### 機械的な確認

変更したすべてのファイルに、次の 4 つを行います。

1. コメントを取り除き、空白を無視した変更前後の差分が空であること
2. clang-format の違反が 0 件であること (`clang-format --dry-run --Werror`)
3. `app/general/bin/check_test_comments.py` (各ファイルへの `text_style_jp.py --mode cpp --dry-run`) の `test-comment-` の指摘が 0 件であること
4. `framework/testfw/bin_internal/test_summary.py` を変更前後のソースへ実行し、テストごとのエビデンスの出力が一致すること

3 は、変更していないファイルを含む全 1,221 本にも行います。検査の変更によって、移行の対象から漏れた文が指摘されないことを確かめるためです。

### 正本と文書の例の更新

- `framework/docsfw/docs/text_style_jp.md` の 462 行目の段落を、「タグを数える範囲」の内容へ書き換えます。
- `framework/testfw/docs/about-test-phase.md` に、「タグの置き場所の規則」を加えます。あわせて、直後のコメント行にタグを置く次の例を、新しい置き方へ書き換えます。

Table: 書き換える about-test-phase.md の例

| 行 | 節 | 現在の形 |
| --- | --- | --- |
| 70 行目、73 行目から 74 行目 | 資源確認 `[状態確認]` | `ASSERT_EQ` の行末に `[状態]`、次の行に `[状態確認]`。70 行目の説明文は、`EXPECT_CALL` にタグを「並べる」形を前提にしている |
| 140 行目から 142 行目 | Pre-Assert フェーズの「タグ」 | 行末に `[Pre-Assert確認_正常系]`、次の行に `[Pre-Assert手順]` |
| 149 行目から 151 行目 | Pre-Assert フェーズの「例」 | 同上 |
| 394 行目から 396 行目 | 状態と手順の説明文の表記 | 同上 |

- `app/general/docs/testing-tutorial.md` の 538 行目から 543 行目と、854 行目から 859 行目の `EXPECT_CALL` の例 (行末に `[Pre-Assert確認_正常系]`、次の行に `[Pre-Assert手順]`) を、新しい置き方へ書き換えます。規則の正本ではありませんが、検査が指摘する形の例を文書に残さないためです。

### 関数名の括弧の診断の保証範囲

`test-comment-function-paren` は、現在の診断の範囲を完了条件とします。実装は変更しません。`framework/docsfw/docs/text_style_jp.md` の診断の説明 (747 行目から 751 行目) に、次の内容を加えます。

- そのファイルのコード部分に呼び出しが現れない関数 (ほかのファイルの関数を説明文だけで言及する場合) は、関数名とみなさず、指摘しないこと
- この診断は、同じファイルのコードから関数名と判定できた識別子だけを対象とし、付け忘れがないことを保証するものではないこと

同じ箇所は、次の対象外をすでに記載しています。追記の際に、記載が実装 (`_find_cpp_function_paren_findings` の 1447 行目から 1450 行目) と一致していることを確かめます。

- 同じファイルで `(` が続かない位置にも現れる識別子
- キーワード
- すべて大文字の識別子
- 2 文字以下の識別子

## 書き込み先のファイル

### docsfw (サブモジュール framework/docsfw)

Table: docsfw の書き込み先

| ファイル | 変更 |
| --- | --- |
| `bin_internal/text_style_jp_frontends.py` | `_find_cpp_test_comment_findings`、`_find_cpp_phase_comment_findings` の変更と、`_find_associated_test_comment_end` の置き換え |
| `bin/text_style_jp.py` | 組み込みのテスト (`--test`) の 4 つの場合の書き換え |
| `bin_test/test_test_comment_tag_placement.py` | 新設 |
| `bin_test/test_test_comment_subprocedures.py` | 1 つの場合の入力の書き換え |
| `docs/text_style_jp.md` | タグの置き場所の段落 (462 行目) の書き換えと、`test-comment-function-paren` の保証範囲の追記 |

### testfw (サブモジュール framework/testfw)

Table: testfw の書き込み先

| ファイル | 変更 |
| --- | --- |
| `docs/about-test-phase.md` | タグの置き場所の規則の追加と、4 か所の例の書き換え |
| `test/src/exportCheckTest/exportCheckTest.cc`、`test/src/mockInstanceTest/mockInstanceTest.cc`、`test/src/mockSystemdTest/mockSystemdTest.cc`、`test/src/testPortTest/testPortTest.cc` | 移行 |

`bin_internal/` と `bin_test/` は変更しません。

### ルートのリポジトリ

Table: ルートのリポジトリの書き込み先

| ファイル | 変更 |
| --- | --- |
| `app/calc/test/`、`app/override-sample/test/`、`app/process-orchestration-sample/test/`、`app/service-sample/test/`、`app/string-catalog-sample/test/`、`app/struct-meta/test/`、`app/tutorial/test/` の配下の `.cc` (55 本) | 移行 |
| `app/general/docs/testing-tutorial.md` | 2 か所の例の書き換え |
| サブモジュールの参照 (docsfw、testfw、cplat、porter、cjson、lua、sqlite、zlib、openssl) | 各サブモジュールのコミットの後に更新 |

`app/general/bin/check_test_comments.py` と `app/general/bin_test/test_check_test_comments.py` は変更しません。テストの入力は行末のタグだけを使っており、規則の変更の影響を受けません。

### そのほかのサブモジュール

Table: そのほかのサブモジュールの書き込み先

| サブモジュール | ファイル | 変更 |
| --- | --- | --- |
| cplat | `test/` の配下の `.cc` (208 本) | 移行 |
| porter | `test/` の配下の `.cc` (74 本) | 移行 |
| cjson | `test/` の配下の `.cc` (5 本) | 移行 |
| lua | `test/` の配下の `.cc` (2 本) | 移行 |
| sqlite | `test/` の配下の `.cc` (2 本) | 移行 |
| zlib | `test/` の配下の `.cc` (3 本) | 移行 |
| openssl | `test/` の配下の `.cc` (1 本) | 移行 |

`TEST_SRCS` と `ADD_SRCS` でテスト ディレクトリへ引き込んだソースは、ビルドが生成する成果物です。移行の対象は Git 管理下のファイルだけとします。

## 並行する案件との関係とコミットの順序

### この案件の中の順序

1. docsfw の検査、単体テスト、`text_style_jp.md` を変更します。
2. 各リポジトリのテストを移行します。
3. testfw の `about-test-phase.md` を更新します。
4. ルートのリポジトリで、サブモジュールの参照を更新します。

検査の変更と全リポジトリの移行は、ルートのリポジトリの 1 つの参照の更新にまとめます。規範の変更と既存の移行を同じ変更で行う、これまでの方針に従います。検査だけが先に入ると、直後のコメント行のタグに頼っている 6,730 文が指摘されるためです。`check_test_comments.py` は CI と make に組み込まれていないため、途中の状態で CI は失敗しません。

### ほかの案件との順序

着手は、いまのイテレーション (案件 `261205-makefw-windows-long-path` と `261205-blank-line-migration`) の完了とコミットの後です。

Table: 並行する案件と重なる書き込み先

| 書き込み先 | 相手の案件 | 順序 |
| --- | --- | --- |
| cplat の `test/` | `261204-managed-system` | 相手のコミットの後に、この案件の移行を適用する |
| cplat、porter、ルートの app の `test/` | `261205-porter-test-diagnostics` (テストのファイルの改名と、複数のスイートを持つファイルの分割) | 相手の改名と分割のコミットの後に、この案件の移行を適用する |
| cplat の `test/` | `261205-service-dispatcher-testfw-mock`、`261205-process-orchestration-sample-backlog-phase3` (`cplat_ipc` の新設) | この案件の移行の後。相手が追加または変更するテストは、`EXPECT_CALL` と `ON_CALL` を含め、新しい置き場所の規則で書く |
| testfw | `261204-managed-system`、`261205-porter-test-diagnostics` | 相手のコミットの後 |
| testfw | `261205-test-hang-and-bin-test-skip`、`261205-service-dispatcher-testfw-mock` | この案件のコミットの後。相手の書き込み先は実行スクリプトと `bin_test/` で、この案件の `docs/about-test-phase.md` と `test/` の 4 本とは重ならない |
| `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc` | `261205-test-hang-and-bin-test-skip` | どちらが先でも成り立つ。相手が後の場合、相手の変更は、`EXPECT_CALL` と `ON_CALL` を含め、新しい規則で書く。相手が先の場合、この案件の移行を相手のコミットの後の内容へ適用する |
| `app/process-orchestration-sample/test/` | `261205-process-orchestration-sample-backlog-phase3` | この案件の移行の後。相手のテストは、`EXPECT_CALL` と `ON_CALL` を含め、新しい規則で書く |

cplat への書き込みの全体の順序は、(1) `261204-managed-system`、(2) `261205-porter-test-diagnostics` の cplat のテストの改名と分割、(3) この案件の移行、(4) `261205-service-dispatcher-testfw-mock`、(5) `261205-process-orchestration-sample-backlog-phase3`、(6) `261205-systemd-live-verification` の手順書です。

testfw への書き込みの全体の順序は、(1) `261204-managed-system`、(2) `261205-porter-test-diagnostics`、(3) この案件、(4) `261205-test-hang-and-bin-test-skip`、(5) `261205-service-dispatcher-testfw-mock` です。

> [!IMPORTANT]
> 移行は 354 本に及び、行の単位の差分が大きくなります。移行の適用からコミットまでの間は、対象のリポジトリの `test/` を、ほかの案件が編集しない状態にします。移行より後にテストを追加または変更する案件は、`EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` のすべてのタグを新しい規則で書き、`check_test_comments.py` で確かめます。

docsfw は、この案件だけが `text_style_jp_frontends.py` の C++ のテスト コメントの診断を変更します。ほかの案件が docsfw を変更する場合は、同じファイルへの書き込みを直列にします。

## 知見の反映計画

Table: 正本とコードへの反映

| 反映先 | 反映する内容 |
| --- | --- |
| `framework/docsfw/docs/text_style_jp.md` (462 行目の段落) | 対象のマクロの文のタグを数える範囲 (文内、文末と同じ行、直前のコメントの塊) と、直前のコメントの塊が終わる条件。直後のコメント行を数えないこと |
| `framework/docsfw/docs/text_style_jp.md` (`test-comment-function-paren` の説明) | 診断が保証する範囲と、対象外の条件 |
| `framework/testfw/docs/about-test-phase.md` | タグの置き場所の規則 (行末、または直前の行。行末に収まる 1 つのタグは行末、収まらない場合は直前の行。複数のタグは直前の行に並べる。直後の行と連鎖の途中の行には置かない。連鎖の「行末」は最後の行) と例。検査の詳細は `text_style_jp.md` を参照する |
| `app/general/docs/testing-tutorial.md` | 例を新しい置き方にそろえる (規則の説明は加えない) |
| `text_style_jp_frontends.py` のコード コメント | 直後のコメント行を数えない理由 (1 つのコメント行を 2 つの文で共有させない) |

`app/general/docs/` のそのほかの規範と、スキル (`.agents/skills/create-unit-test/`) には、タグの置き場所の記載と、直後のコメント行にタグを置く例がないため、変更しません。置き場所の正本は testfw の `about-test-phase.md` とします。

## 受入条件

Table: 受入条件と検証の手段

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | 直前のコメント行に必要なタグを持つ `EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` の文が、検査に合格する | Linux の局所テスト (docsfw の `bin_test/test_test_comment_tag_placement.py`)。Windows は CI (`make bin-test`) |
| AC-02 | 直後のコメント行だけに確認のタグを持つ `EXPECT_*` と `ASSERT_*` の文を、検査が指摘する。連続する 2 つの文がタグ 1 つを共有する形では、前の文を指摘する | 同上 |
| AC-03 | 必要なタグを直後のコメント行に頼る `EXPECT_CALL` と `ON_CALL` の文を、検査が指摘する (`[状態]`、`[Pre-Assert確認_*]`、`[Pre-Assert手順]` のそれぞれ)。文内と、連鎖の最後の行の行末のタグは、従来どおり数える | 同上 |
| AC-04 | Cleanup の `EXPECT_CALL` の直前のコメントの塊と行末にある `[Pre-Assert確認_*]` と `[Pre-Assert手順]` を、`test-comment-pre-assert-phase` が指摘しない | 同上 |
| AC-05 | docsfw の既存の単体テスト (`bin_test/`) と、`text_style_jp.py --test` がすべて成功する | Linux の局所テスト。Windows は CI |
| AC-06 | 全 1,221 本 (着手の時点の全件) で、`check_test_comments.py` の指摘が 0 件である | Linux の局所テスト (機械的な確認の 3) |
| AC-07 | 変更したすべてのファイルで、コメントを取り除き空白を無視した変更前後の差分が空である | Linux の局所テスト (機械的な確認の 1) |
| AC-08 | 変更したすべてのファイルで、clang-format の違反が 0 件である | Linux の局所テスト (機械的な確認の 2)。CI |
| AC-09 | 変更したすべてのファイルで、`test_summary.py` の出力が変更の前後で一致する | Linux の局所テスト (機械的な確認の 4) |
| AC-10 | 移行の後、必要なタグを直後のコメント行に頼る `EXPECT_*`、`ASSERT_*`、`EXPECT_CALL`、`ON_CALL` の文が 0 文である。折り返されて最後の行に確認のタグが残る `EXPECT_*` と `ASSERT_*` の文は、タグを除いても 1 行に収まらない文だけである | Linux の局所テスト (この文書の件数と同じ走査) |
| AC-11 | 移行したリポジトリの app ごとの `make test` が成功し、対象範囲の `.warn` に新しい警告がない | Linux の局所テスト。cplat は実施の前に所要時間を報告する |
| AC-12 | Linux と Windows のビルドとテストが成功し、警告のまとめに新しい警告がない | CI (`build-and-test-linux`、`build-and-test-windows`、`warnings-summary`) の 1 回 |
| AC-13 | `text_style_jp.md` のタグの置き場所の段落と、`about-test-phase.md` の置き場所の規則が、検査の実装と一致する | 文書と実装の照合。Markdown は `text_style_jp.py --dry-run` の指摘が 0 件 |
| AC-14 | `about-test-phase.md` と `testing-tutorial.md` の C++ の例に、対象のマクロの文の直後のコメント行にタグを置く形が残っていない | 文書の走査 (コード ブロックの中の、コメントだけの行のタグと直前の行の照合)。Markdown は `text_style_jp.py --dry-run` の指摘が 0 件 |
| AC-15 | `text_style_jp.md` の `test-comment-function-paren` の説明が、保証する範囲と対象外の条件 (呼び出しが現れない関数を含む) を記載し、実装と一致する | 文書と実装の照合 |
| AC-16 | 移行 3 の 67 か所 (着手の時点で列挙し直した全件) について、agy の判断と根拠、統括の確認の結果、適用の有無が記録され、「前の文の説明」と確定した箇所が前の文の直前へ移っている。統括の判断が agy と異なった箇所は、ユーザーの確認の結果に従っている | 判断の一覧と差分の照合。エビデンスの出力は AC-09 |
| AC-17 | 移行の後、連鎖の途中の行にタグを置く `EXPECT_CALL` の文が 0 文である (ラムダの本体の中のタグを除く) | Linux の局所テスト (この文書の件数と同じ走査) |

Windows 側のセッションへの依頼はありません。移行はコードのトークンを変えないため、Windows のビルドとテストは CI の 1 回で確かめます。

## 未確認の事項

- 「タグを除けば 120 桁以内の 1 行に収まる文」の 7,822 文は、文字数による概算です。clang-format の桁の数え方 (全角の文字の幅) とは一致しない可能性があります。実際の件数は clang-format の適用の結果で確定します。
- 移行 2 の後に、タグが 1 つで行末へ戻せる文 (`EXPECT_CALL` と `ON_CALL` を含む) の件数は数えていません。clang-format の適用の結果で確定します。
- タグを直前へ移した `EXPECT_CALL` と `ON_CALL` の連鎖は、行末のコメントがなくなるため、clang-format が 1 行へまとめ直す場合があります。まとめ直される文の件数は数えていません。コードのトークンは変わらず、機械的な確認の 1 で確かめます。
- 検査の範囲 (テスト本体とサブ手順の範囲) の外にある対象のマクロの文 (範囲を示していない補助関数の中の文) は、`EXPECT_*` と `ASSERT_*` が 34 文、`EXPECT_CALL` が 19 文、`ON_CALL` が 962 文です (2026-12-05 の走査)。このうち、折り返されて行末に確認のタグがある文と、必要なタグを直後のコメント行に頼っている文は 0 文で、移行の対象はありません。着手の時点で数え直し、該当の文が現れた場合は、検査の範囲の中の文と同じ規則で移します。
- CI が使う clang-format の版と、作業環境の版 (23.1.1) が一致するかは確かめていません。着手の時点で確かめ、異なる場合は CI と同じ版で整形します。
- 並行する案件 (`261204-managed-system`、`261205-porter-test-diagnostics`) のコミットの後の件数とファイル名は、着手の時点で数え直します。
- cplat の Linux の局所テスト (`make test`) の所要時間は測っていません。実施の前に見積もって報告します。
