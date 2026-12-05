<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-05 12:42:12 JST
最終更新エージェント: claude code (Fable 5.2) / セッション ID: session_01KJc53R2XfgT46ezF35ydEq
稼働 OS: Linux (WSL)
上流文書: `261205-test-tag-placement-overview.md` (全体管理文書)、`261205-test-tag-placement-discussion.md` (検討用 Markdown)、`261205-test-tag-placement-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261205 確認タグの置き場所の拡張 最終仕様

ファイル名: `261205-test-tag-placement-design.md`

## 目的

`EXPECT_*` と `ASSERT_*` の確認のタグ (`[確認_*]`、`[Pre-Assert確認_*]`、`[状態確認]`) を、文の直前のコメント行にも置けるようにします。行末のタグのために clang-format が引数の途中で折り返した確認の文を、読みやすい形へ戻します。

あわせて、関数名の `()` の診断 (`test-comment-function-paren`) が保証する範囲を正本に明記します。

利用者は、テストを書く開発者と、テストを読むレビュー担当です。

## 対象と範囲

### 対象

- docsfw のタグの検査 (`text_style_jp.py --mode cpp --dry-run` の `test-comment-assertion-check`) と、その単体テスト
- タグの置き場所の規則の正本 (docsfw の `text_style_jp.md`、testfw の `about-test-phase.md`)
- Git 管理下の第一者のテストの `.cc` (ルートのリポジトリの app、cplat、porter、cjson、lua、sqlite、zlib、openssl、testfw)
- `test-comment-function-paren` の説明 (docsfw の `text_style_jp.md`)

### 対象外

- `EXPECT_CALL` と `ON_CALL` のタグの置き方。文内、文末と同じ行、直後のコメント行を数える現在の扱いを維持します。
- エビデンスの抽出 (`framework/testfw/bin_internal/test_summary.py`)。コメントを行ごとに読み、タグを出現順に並べるため、タグの位置を変えても出力は変わりません。
- `test-comment-function-paren` の実装。診断の対象は広げません。
- `text_style_jp.py --mode cpp` のそのほかの診断と整形の規則
- Markdown の発行 (Pandoc と MkDocs)。この検査は C++ のテスト ソースだけを対象とし、発行の経路を通りません。

### 現状の件数

2026-12-05 に、Git 管理下のテストの `.cc` 1,221 本 (`.cpp` は 0 本) を、検査と同じ関数で走査した結果です (ルート 5b6312c5、cplat 55a19892、porter 024d068、docsfw 336659e、testfw ccd54c1)。

Table: 確認の文の現状の件数

| 区分 | 件数 |
| --- | --- |
| 検査の対象になる `EXPECT_*` と `ASSERT_*` の文 | 18,419 文 |
| 折り返され、最後の行の `;` の後ろに確認のタグがある文 (移行 1 の対象) | 7,946 文 |
| 上のうち、タグを除けば 120 桁以内の 1 行に収まる文 (概算) | 7,822 文 |
| 確認のタグが直後のコメント行だけにある文 (移行 2 の対象) | 2,592 文 |
| 行末のタグを伴って 1 行に収まっている文 (変更なし) | 7,881 文 |
| 移行 1 または移行 2 の対象の文を含むファイル | 340 本 |

Table: リポジトリごとの移行の対象

| リポジトリ | app | 移行 1 の文 | 移行 2 の文 | 対象のファイル |
| --- | --- | --- | --- | --- |
| ルート | calc | 7 | 1 | 6 |
| ルート | override-sample | 19 | 11 | 3 |
| ルート | process-orchestration-sample | 54 | 140 | 8 |
| ルート | service-sample | 14 | 0 | 1 |
| ルート | string-catalog-sample | 172 | 72 | 13 |
| ルート | struct-meta | 274 | 51 | 18 |
| ルート | tutorial | 3 | 0 | 3 |
| cplat | cplat | 6,313 | 1,197 | 203 |
| porter | porter | 950 | 1,094 | 70 |
| cjson | cjson | 73 | 16 | 5 |
| lua | lua | 5 | 0 | 1 |
| sqlite | sqlite | 15 | 0 | 2 |
| zlib | zlib | 13 | 4 | 2 |
| openssl | openssl | 11 | 0 | 1 |
| testfw | testfw | 23 | 6 | 4 |

> [!NOTE]
> 件数は、着手の時点の作業ツリーで数え直します。並行する案件がテストを追加または改名すると、件数とファイル名が変わります。

## 仕様

### タグの置き場所の規則

`EXPECT_*` と `ASSERT_*` (`EXPECT_CALL` を除く) の確認のタグは、次のどちらかに置きます。

1. 文末と同じ行 (行末のコメント)、または文内のコメント
2. 文の直前のコメント行

使い分けは次のとおりです。

- 行末に置いても 120 桁以内に収まる場合は、行末に置きます。
- 行末に置くと 120 桁を超える場合は、文の直前のコメント行に置きます。
- 文の直後のコメント行には置きません。

```cpp
    // 行末に置いても 120 桁以内に収まる場合
    EXPECT_EQ(2, b); // [確認_正常系] - b が 2 であること。

    // 行末に置くと 120 桁を超える場合
    // [状態確認] - ワーカーの同期オブジェクトを用意できること。
    ASSERT_EQ(CPLAT_OK, test_filter_sample_prepare_worker_sync());
```

この置き方は、確認のマクロを含まない文の `[状態]` と `[手順]` のタグの置き方 (行末、または文の直前の行) と同じ向きです。

`EXPECT_CALL` と `ON_CALL` は、文内、文末と同じ行、または空行やコードを挟まない直後のコメント行に置きます (変更なし)。

### 検査の仕様

`framework/docsfw/bin_internal/text_style_jp_frontends.py` の `_find_cpp_test_comment_findings` (1480 行目から) を変更します。`EXPECT_*` と `ASSERT_*` の文について、タグを数える範囲を次のとおりにします。

Table: 確認の文のタグを数える範囲

| 範囲 | 変更前 | 変更後 |
| --- | --- | --- |
| 文内のコメント | 数える | 数える |
| 文末と同じ行のコメント | 数える | 数える |
| 文の直前のコメントの塊 | 数えない | 数える |
| 文の直後のコメント行 | 数える | 数えない |

「文の直前のコメントの塊」は、次の条件で定めます。

- 文の先頭のマクロが、その行の最初のトークンである場合だけ数えます。
- 文の先頭の行の直前から上へ、コメントと空白だけの行が続く範囲です。
- 空行、コードを含む行、フェーズのコメント (`// Arrange`、`// Pre-Assert`、`// Act`、`// Assert`、`// Cleanup`。`_N` 付きを含む)、検査の範囲 (テスト本体またはサブ手順の範囲) の先頭で終わります。
- 直前の `EXPECT_CALL` または `ON_CALL` が、直後のコメント行として取り込んだ行は含めません。

> [!IMPORTANT]
> 最後の条件は、1 つのコメント行を 2 つの文で共有させないためのものです。`EXPECT_CALL` の `[Pre-Assert確認_*]` は、確認の文のタグの形にも合います。この条件がないと、`EXPECT_CALL` の直後のコメント行に続く、タグのない `EXPECT_*` が合格します。この並びは、現在のテストに 17 か所あります。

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

`EXPECT_CALL` は合格とし、`ASSERT_EQ` はタグがないため指摘します。

そのほかの仕様は変更しません。

- 診断の規則名 (`test-comment-assertion-check`)、メッセージ、報告する位置 (マクロの位置)
- 確認のタグの形 (`_TEST_ASSERTION_CHECK_TAG_RE`)
- 入れ子のマクロを外側の文のコメントで代表する扱い
- `EXPECT_CALL` と `ON_CALL` の診断 (`_find_associated_test_comment_end` による直後のコメント行の取り込みを含む)
- 検査は桁数を見ません。行末と直前の行の使い分けは、規則の正本で定め、clang-format の結果で確かめます。

### 検査の単体テスト

- `framework/docsfw/bin_test/test_test_comment_tag_placement.py` を新設し、次の場合を確かめます。
    - 直前のコメント行のタグだけを持つ文が合格すること
    - 直前のコメントの塊が複数行でも合格すること
    - 直後のコメント行のタグだけを持つ文を指摘すること
    - 連続する 2 つの文がコメント行 1 行を挟む場合に、前の文だけを指摘すること
    - 空行、コードの行、フェーズのコメントを挟んだ上のコメントを数えないこと
    - `EXPECT_CALL` の直後のコメント行に続く、タグのない確認の文を指摘すること
    - `EXPECT_CALL` と `ON_CALL` の直後のコメント行のタグが、従来どおり合格すること
    - サブ手順の範囲の中の文にも同じ規則が働くこと
- `framework/docsfw/bin/text_style_jp.py` の組み込みのテスト (`--test`) のうち、「前置、空行後、フェーズ境界後、旧タグを関連コメントとみなさない」の場合 (1655 行目から 1683 行目) を、新しい規則に合わせて書き換えます。この場合は、直前のコメント行のタグを数えないことを期待値にしています。

### 既存のテストの移行

すべての第一者のテストを、この案件で移行します。移行は次の 2 つです。

Table: 移行の内容

| 移行 | 対象 | 操作 |
| --- | --- | --- |
| 移行 1 | 折り返され、最後の行の `;` の後ろに確認のタグがある文 | 行末のコメントを、文の直前のコメント行へ移す |
| 移行 2 | 確認のタグが直後のコメント行だけにある文 | 文末と同じ行のコメント (ある場合) と、確認のタグを含む直後のコメント行を、順序を保ったまま文の直前へ移す |

進め方は次のとおりです。

1. 一時スクリプトでタグを移します。スクリプトはセッション用の一時ディレクトリに置き、リポジトリには追加しません。
2. 変更したファイルへ clang-format を適用します。移行 1 の文のうち、タグを除いても 1 行に収まらず、最後の行の行末にタグを置いて 120 桁以内に収まる文は、タグを行末に残します。
3. 「機械的な確認」をすべて実施します。
4. スクリプトで移せない箇所と、機械的な確認が一致しない箇所は、手作業で直し、同じ確認をやり直します。文内にタグ付きのコメントを持つ文 (7 文) は、この対象になる見込みです。

移行は、コメントの位置と空白だけを変えます。コードのトークン、タグの文面、タグの出現順は変えません。

> [!NOTE]
> 文末と同じ行に確認のタグを持ち、直後のコメント行にも別のタグが続く文が 63 文あります。行末のタグで検査に合格するため、直後のコメント行は移しません。

### 機械的な確認

変更したすべてのファイルに、次の 4 つを行います。

1. コメントを取り除き、空白を無視した変更前後の差分が空であること
2. clang-format の違反が 0 件であること (`clang-format --dry-run --Werror`)
3. `app/general/bin/check_test_comments.py` (各ファイルへの `text_style_jp.py --mode cpp --dry-run`) の `test-comment-` の指摘が 0 件であること
4. `framework/testfw/bin_internal/test_summary.py` を変更前後のソースへ実行し、テストごとのエビデンスの出力が一致すること

3 は、変更していないファイルを含む全 1,221 本にも行います。検査の変更によって、移行の対象から漏れた文が指摘されないことを確かめるためです。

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

| ファイル | 変更 |
| --- | --- |
| `bin_internal/text_style_jp_frontends.py` | `_find_cpp_test_comment_findings` と関連の関数の変更 |
| `bin/text_style_jp.py` | 組み込みのテスト (`--test`) の 1 つの場合の書き換え |
| `bin_test/test_test_comment_tag_placement.py` | 新設 |
| `docs/text_style_jp.md` | タグの置き場所の段落 (462 行目) の書き換えと、`test-comment-function-paren` の保証範囲の追記 |

### testfw (サブモジュール framework/testfw)

| ファイル | 変更 |
| --- | --- |
| `docs/about-test-phase.md` | タグの置き場所の規則の追加 (「Assert フェーズ」の「確認コメントの書き方」の配下) |
| `test/src/exportCheckTest/exportCheckTest.cc`、`test/src/mockInstanceTest/mockInstanceTest.cc`、`test/src/mockSystemdTest/mockSystemdTest.cc`、`test/src/testPortTest/testPortTest.cc` | 移行 |

`bin_internal/` と `bin_test/` は変更しません。

### ルートのリポジトリ

| ファイル | 変更 |
| --- | --- |
| `app/calc/test/`、`app/override-sample/test/`、`app/process-orchestration-sample/test/`、`app/service-sample/test/`、`app/string-catalog-sample/test/`、`app/struct-meta/test/`、`app/tutorial/test/` の配下の `.cc` (52 本) | 移行 |
| サブモジュールの参照 (docsfw、testfw、cplat、porter、cjson、lua、sqlite、zlib、openssl) | 各サブモジュールのコミットの後に更新 |

`app/general/bin/check_test_comments.py` と `app/general/bin_test/test_check_test_comments.py` は変更しません。テストの入力は行末のタグだけを使っており、規則の変更の影響を受けません。

### そのほかのサブモジュール

| サブモジュール | ファイル | 変更 |
| --- | --- | --- |
| cplat | `test/` の配下の `.cc` (203 本) | 移行 |
| porter | `test/` の配下の `.cc` (70 本) | 移行 |
| cjson | `test/` の配下の `.cc` (5 本) | 移行 |
| lua | `test/` の配下の `.cc` (1 本) | 移行 |
| sqlite | `test/` の配下の `.cc` (2 本) | 移行 |
| zlib | `test/` の配下の `.cc` (2 本) | 移行 |
| openssl | `test/` の配下の `.cc` (1 本) | 移行 |

`TEST_SRCS` と `ADD_SRCS` でテスト ディレクトリへ引き込んだソースは、ビルドが生成する成果物です。移行の対象は Git 管理下のファイルだけとします。

## 並行する案件との関係とコミットの順序

### この案件の中の順序

1. docsfw の検査、単体テスト、`text_style_jp.md` を変更します。
2. 各リポジトリのテストを移行します。
3. testfw の `about-test-phase.md` を更新します。
4. ルートのリポジトリで、サブモジュールの参照を更新します。

検査の変更と全リポジトリの移行は、ルートのリポジトリの 1 つの参照の更新にまとめます。検査だけが先に入ると、直後のコメント行にタグを持つ 2,592 文が指摘されるためです。`check_test_comments.py` は CI と make に組み込まれていないため、途中の状態で CI は失敗しません。

### ほかの案件との順序

着手は、いまのイテレーション (案件 `261205-makefw-windows-long-path` と `261205-blank-line-migration`) の完了とコミットの後です。

Table: 並行する案件と重なる書き込み先

| 書き込み先 | 相手の案件 | 順序 |
| --- | --- | --- |
| cplat の `test/` | `261204-managed-system` | 相手のコミットの後に、この案件の移行を適用する |
| cplat、porter、ルートの app の `test/` | `261205-porter-test-diagnostics` (テストのファイル名の変更) | 相手の改名のコミットの後に、この案件の移行を適用する |
| cplat の `test/` | `261205-service-dispatcher-testfw-mock`、`261205-process-orchestration-sample-backlog-phase3` (`cplat_ipc` の新設) | この案件の移行の後。相手が追加または変更するテストは、新しい置き場所の規則で書く |
| testfw | `261204-managed-system`、`261205-porter-test-diagnostics` | 相手のコミットの後 |
| testfw | `261205-test-hang-and-bin-test-skip`、`261205-service-dispatcher-testfw-mock` | この案件のコミットの後。相手の書き込み先は実行スクリプトと `bin_test/` で、この案件の `docs/about-test-phase.md` と `test/` の 4 本とは重ならない |
| `app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc` | `261205-test-hang-and-bin-test-skip` | どちらが先でも成り立つ。相手が後の場合、相手の変更は新しい規則で書く。相手が先の場合、この案件の移行を相手のコミットの後の内容へ適用する |
| `app/process-orchestration-sample/test/` | `261205-process-orchestration-sample-backlog-phase3` | この案件の移行の後。相手のテストは新しい規則で書く |

cplat への書き込みの全体の順序は、(1) `261204-managed-system`、(2) `261205-porter-test-diagnostics` の cplat のテストの改名、(3) この案件の移行、(4) `261205-service-dispatcher-testfw-mock`、(5) `261205-process-orchestration-sample-backlog-phase3`、(6) `261205-systemd-live-verification` の手順書です。

testfw への書き込みの全体の順序は、(1) `261204-managed-system`、(2) `261205-porter-test-diagnostics`、(3) この案件、(4) `261205-test-hang-and-bin-test-skip`、(5) `261205-service-dispatcher-testfw-mock` です。

> [!IMPORTANT]
> 移行は 340 本に及び、行の単位の差分が大きくなります。移行の適用からコミットまでの間は、対象のリポジトリの `test/` を、ほかの案件が編集しない状態にします。移行より後にテストを追加または変更する案件は、新しい規則で書き、`check_test_comments.py` で確かめます。

docsfw は、この案件だけが `text_style_jp_frontends.py` の C++ のテスト コメントの診断を変更します。ほかの案件が docsfw を変更する場合は、同じファイルへの書き込みを直列にします。

## 知見の反映計画

Table: 正本とコードへの反映

| 反映先 | 反映する内容 |
| --- | --- |
| `framework/docsfw/docs/text_style_jp.md` (462 行目の段落) | マクロの種類ごとの、タグを数える範囲。確認の文は文内、文末と同じ行、直前のコメントの塊。`EXPECT_CALL` と `ON_CALL` は文内、文末と同じ行、直後のコメント行。直前のコメントの塊が終わる条件 |
| `framework/docsfw/docs/text_style_jp.md` (`test-comment-function-paren` の説明) | 診断が保証する範囲と、対象外の条件 |
| `framework/testfw/docs/about-test-phase.md` (「確認コメントの書き方」の配下) | 確認のタグの置き場所の規則 (行末、または 120 桁を超える場合は直前の行。直後の行には置かない) と例。検査の詳細は `text_style_jp.md` を参照する |
| `text_style_jp_frontends.py` のコード コメント | 確認の文で直後のコメント行を数えない理由 (1 つのコメント行を 2 つの文で共有させない) と、`EXPECT_CALL` と `ON_CALL` が取り込んだ行を除く理由 |

`app/general/docs/` の規範と、スキル (`.agents/skills/create-unit-test/`) には、タグの置き場所の記載がないため、変更しません。置き場所の正本は testfw の `about-test-phase.md` とします。

## 受入条件

Table: 受入条件と検証の手段

| ID | 受入条件 | 検証の手段 |
| --- | --- | --- |
| AC-01 | 直前のコメント行に確認のタグを持つ `EXPECT_*` と `ASSERT_*` の文が、検査に合格する | Linux の局所テスト (docsfw の `bin_test/test_test_comment_tag_placement.py`)。Windows は CI (`make bin-test`) |
| AC-02 | 直後のコメント行だけに確認のタグを持つ `EXPECT_*` と `ASSERT_*` の文を、検査が指摘する。連続する 2 つの文がタグ 1 つを共有する形では、前の文を指摘する | 同上 |
| AC-03 | `EXPECT_CALL` と `ON_CALL` の診断の結果が、変更の前後で変わらない。`EXPECT_CALL` の直後のコメント行に続く、タグのない確認の文は指摘する | 同上。加えて、Linux で全 1,221 本の `EXPECT_CALL` と `ON_CALL` の指摘が、検査の変更の前後で一致することを確かめる |
| AC-04 | docsfw の既存の単体テスト (`bin_test/`) と、`text_style_jp.py --test` がすべて成功する | Linux の局所テスト。Windows は CI |
| AC-05 | 全 1,221 本 (着手の時点の全件) で、`check_test_comments.py` の指摘が 0 件である | Linux の局所テスト (機械的な確認の 3) |
| AC-06 | 変更したすべてのファイルで、コメントを取り除き空白を無視した変更前後の差分が空である | Linux の局所テスト (機械的な確認の 1) |
| AC-07 | 変更したすべてのファイルで、clang-format の違反が 0 件である | Linux の局所テスト (機械的な確認の 2)。CI |
| AC-08 | 変更したすべてのファイルで、`test_summary.py` の出力が変更の前後で一致する | Linux の局所テスト (機械的な確認の 4) |
| AC-09 | 移行の後、直後のコメント行だけに確認のタグがある文が 0 文である。折り返されて最後の行に確認のタグが残る文は、タグを除いても 1 行に収まらない文だけである | Linux の局所テスト (この文書の件数と同じ走査) |
| AC-10 | 移行したリポジトリの app ごとの `make test` が成功し、対象範囲の `.warn` に新しい警告がない | Linux の局所テスト。cplat は実施の前に所要時間を報告する |
| AC-11 | Linux と Windows のビルドとテストが成功し、警告のまとめに新しい警告がない | CI (`build-and-test-linux`、`build-and-test-windows`、`warnings-summary`) の 1 回 |
| AC-12 | `text_style_jp.md` のタグの置き場所の段落と、`about-test-phase.md` の置き場所の規則が、検査の実装と一致する | 文書と実装の照合。Markdown は `text_style_jp.py --dry-run` の指摘が 0 件 |
| AC-13 | `text_style_jp.md` の `test-comment-function-paren` の説明が、保証する範囲と対象外の条件 (呼び出しが現れない関数を含む) を記載し、実装と一致する | 文書と実装の照合 |

Windows 側のセッションへの依頼はありません。移行はコードのトークンを変えないため、Windows のビルドとテストは CI の 1 回で確かめます。

## 未確認の事項

- 「タグを除けば 120 桁以内の 1 行に収まる文」の 7,822 文は、文字数による概算です。clang-format の桁の数え方 (全角の文字の幅) とは一致しない可能性があります。実際の件数は clang-format の適用の結果で確定します。
- 検査の範囲 (テスト本体とサブ手順の範囲) の外にある `EXPECT_*` と `ASSERT_*` の文 (範囲を示していない補助関数の中の文) の件数は数えていません。一時スクリプトは、これらの文も同じ規則で移します。件数は着手の時点で数えます。
- CI が使う clang-format の版と、作業環境の版 (23.1.1) が一致するかは確かめていません。着手の時点で確かめ、異なる場合は CI と同じ版で整形します。
- 並行する案件 (`261204-managed-system`、`261205-porter-test-diagnostics`) のコミットの後の件数とファイル名は、着手の時点で数え直します。
- cplat の Linux の局所テスト (`make test`) の所要時間は測っていません。実施の前に見積もって報告します。
