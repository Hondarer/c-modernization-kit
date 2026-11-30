<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-11-30 20:05:00 JST
最終更新エージェント: claude code (Opus。主セッション session_01KJc53R3sHho3mKmprBhJmz から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-consumable-backlog-items-phase2-overview.md` (全体管理文書)、`261130-consumable-backlog-items-phase2-discussion.md` (検討用 Markdown)、`261130-consumable-backlog-items-phase2-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 消化可能な残課題 第 2 期 最終仕様

ファイル名: `261130-consumable-backlog-items-phase2-design.md`

## 目的と対象範囲

この文書は、過去の案件の残課題 11 件のうち、対策が残る 9 件と、その調査で範囲を広げた作業の最終仕様です。作業は、複数の作業者 (サブエージェント) へ単位ごとに分けて委ねられるように、単位ごとに対象、手順、完了の判定、検証、コミットの単位を定めます。

Table: 対象の課題と対策

| 対策元 | 課題 ID | 対策 | 作業の単位 |
| --- | --- | --- | --- |
| `app/general/docs/prompts/past/261125-consumable-backlog-items-backlog.md` | BL-006 | `socketTest.cc` の全テストのタグと TearDown の参照の補完、clang-format の適用 | U20 |
| 同上 | BL-008 | `certificateTest.cc` のスイートごとのファイルへの分割、タグの補完、clang-format の適用 | U31 |
| 同上 | BL-009 | `nonblockingStopIntegrationTest.cc` と `porterCancelFailureTest.cc` のタグの補完、clang-format の適用 | U31 |
| `framework/docsfw/docs/prompts/past/261125-docsfw-table-caption-backlog-backlog.md` | BL-001 | 辞書の重複の削除と、重複を検出するテスト | U01 |
| 同上 | BL-002 | 引用の中の `CodeBlock:` と `Figure:` の MkDocs の変換と、双方の対称性のテスト | U02 |
| `framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md` | BL-001 | 第一者の Python の `errors=` の指定の解消 (リポジトリ全体) | U11 から U16 |
| 同上 | BL-002 | Windows の引き込みのコピーの作り直し | U17 |
| `app/cjson/docs/prompts/past/261128-cjson-patch-marker-backlog.md` | BL-001 | assert の検証コマンドの 2 本化 | U03 |
| `app/porter/docs/prompts/past/261123-porter-remaining-backlog-phase2-backlog.md` | BL-014 | ビルド時の入力の署名の記録と比較、実行ファイルの署名への追加 | U18 |
| `app/general/docs/prompts/past/261022-test-assert-comment-followup3-backlog.md` | BL-003 | 対策済み (makefw 5cc57da)。記録だけを更新 | U40 |
| `app/general/docs/prompts/past/261024-test-assert-comment-followup4-backlog.md` | BL-002 | 対策済み (makefw 5a72b0c)。記録だけを更新 | U40 |
| (範囲の拡大) | なし | 第一者のテスト ファイル 117 本のタグの補完と clang-format の適用 | U21 から U36 |
| (範囲の拡大) | なし | テストのタグの不足を検出する任意実行の検査 | U04 |

対象外:

- `app/porter/test/src/integration/porterSendRecvTest/tcp_allocation_failure_test.cc` のファイル名とスイート名の lowerCamelCase 化 (この案件の残課題一覧の BL-002)。
- 第一者のテストの `.cc` 以外 (製品のソース、`.c` のテスト補助、`.h`) への clang-format の適用。

## 共通の規則

### Git の書き込み操作と作業の分担

- 作業者は、割り当てられた単位の対象ファイルだけを編集します。ステージ、コミット、スタッシュ、push は行いません。
- コミットと統合は、主エージェントが行います。Git の書き込み操作の許可の範囲は、この最終仕様の承認の時点でユーザーに確認します。
- 削除は `rm` で行い、`git rm` と `git mv` は使いません。ファイルの移動は、新しいファイルの作成と古いファイルの `rm` で行います。
- 作業者は、`make clean` と、ほかの app やサブモジュールの make を実行しません。

### make の同時実行の禁止

make は、リポジトリ全体で同時に 1 本だけ実行します。作業者が make を実行するときは、必ず次の形でロックを取ります。ロックが取れるまで待つため、複数の作業者が並行していても make は 1 本ずつ実行されます。

```bash
flock "${TMPDIR:-/tmp}/c-modernization-kit-make.lock" make -C <テスト ディレクトリ>
flock "${TMPDIR:-/tmp}/c-modernization-kit-make.lock" make -C <テスト ディレクトリ> test
```

編集だけの作業 (タグの補完、clang-format の適用、文書の変更) は、ロックなしで並行して行えます。並行する作業者の数は、5 本程度までとします。

### 着手前の確認

別のセッションが、作業ツリーのファイルを未コミットで変更していることがあります。各単位は、着手の直前に次の確認を行い、対象のファイルに未コミットの変更がある場合は、その単位 (またはそのファイル) を後回しにして、次の単位へ進みます。

```bash
# 対象のサブモジュール (または親リポジトリ) の対象パスに未コミットの変更がないこと (出力が空であること)
git -C <サブモジュールのパス> status --short -- <対象のパス>...

# 未追跡のファイルを含め、対象のディレクトリに別のセッションの作業がないこと
git -C <サブモジュールのパス> status --short --untracked-files=all -- <対象のディレクトリ>

# 着手時点の基準のコミットを記録する
git -C <サブモジュールのパス> log -1 --format='%H %s'
```

- 出力が空でない場合は、その単位の状態を全体管理文書の作業 WBS でブロック中 (🚫) にし、理由 (未コミットの変更があるファイル) を併記します。
- 後回しにした単位は、ほかの単位をすべて終えた後に同じ確認をやり直します。変更が残っている場合は、主エージェントがユーザーに扱いを確認します。
- 単位の作業中にも、対象のファイルの更新時刻や内容が作業者の編集以外で変わった場合は、作業を止めて主エージェントに報告します。

2026-11-30 20:00 の時点で、次のファイルに別のセッションの未コミットの変更があります。

Table: 着手前の時点で衝突するファイル

| サブモジュール | ファイル | 影響する単位 |
| --- | --- | --- |
| `app/cplat` | `test/src/cmd/etw-viewerTest/etw-viewerTest.cc` | U26 |
| `app/cplat` | `test/src/libcplatTest/clock/localTimeTest/localTimeTest.cc` | U25 |
| `app/porter` | `test/include/porter_test_helper.h` | U31 (porter のテストのビルドすべてに影響) |
| `app/porter` | `test/src/integration/` の 7 本の `.cc` と、未追跡の `certificateTest/config_time.c` | U31 |
| 親リポジトリ | `app/process-orchestration-sample/prod/` の 3 ファイル | U36 (ビルドの検証に影響) |

> [!IMPORTANT]
> `app/porter/test/include/porter_test_helper.h` は porter のすべてのテストがインクルードします。この変更が未コミットで残っている間に porter のテストをビルドすると、別のセッションの変更を含んだ状態で検証することになります。porter の単位 (U31 から U35) の make による検証は、このヘッダーの変更がコミットされるか、取り消された後に行います。編集だけは先に進めて構いません。

### clang-format の適用

- 使う版は clang-format 23.1.1 です。CI のワークフロー (`.github/workflows/ci.yml`) は clang-format を実行しません。開発用のコンテナー (`/home/user/oracle-linux-container/src/Dockerfile` の 570 行目から 587 行目) は LLVM 23.1.1 をソースから構築して導入しており、手元の `clang-format --version` も 23.1.1 です。
- 整形は Linux (WSL のコンテナー) だけで行います。Windows では整形しません。Windows で整形が必要になった場合は、`clang-format --version` が 23.1.1 であることを確かめてから行い、異なる場合は整形せずに主エージェントへ報告します。
- 整形は、各ファイルのディレクトリで実行し、リポジトリ ルートの `.clang-format` を使います。

```bash
cd <ファイルのディレクトリ> && clang-format -i <ファイル名>
# 整形済みの確認 (差分がなければ終了コード 0)
cd <ファイルのディレクトリ> && clang-format --dry-run --Werror <ファイル名>
```

- 整形の結果を手作業で直しません。読みにくい箇所があれば、作業者は箇所を記録して主エージェントへ報告し、`.clang-format` の設定の変更として別に扱います。

### 整形とタグの補完のコミットの順序

テスト ファイルの変更は、単位ごと、サブモジュールごとに、次の 2 つのコミットに分けます。

1. 整形のコミット: 対象のファイルに clang-format を適用しただけの変更です。手作業の変更を含めません。
2. タグの補完のコミット: タグ、フェーズのコメント、TearDown の参照の追加と、追加した後に clang-format を再び適用した結果です。

整形を先にするのは、整形のコミットを機械的な変更だけにして、レビューでタグの変更と区別するためです。タグの補完の後にも clang-format を再び適用し、最終の状態が整形済みであることを保ちます。ファイルの分割 (U31 の `certificateTest.cc`) は、整形のコミットの後、タグの補完のコミットに含めます。

### タグの補完の規則

- タグの種類と書き方は、`framework/testfw/docs/about-test-phase.md` と `framework/testfw/docs/test-subprocedures.md` に従います。ループ、条件分岐、パラメーター テストの確認の回数は、アルゴリズムとテスト データから決めて記載します。
- テストの閉じ括弧の直後に、fixture の TearDown を参照する `// [サブ手順参照 名前=<fixture>.TearDown]` を置きます (fixture が TearDown のサブ手順を定義している場合)。
- テストのコードは変えません。変えてよいのはコメントだけです。ただし、U31 のファイルの分割に伴う移動と、共通の補助の切り出しは除きます。

### テストのソースを変更した後の検証

テストのソースの変更 (整形とコメント) は、テストの動作を変えません。ただし、整形は改行と空白を変えるため、コンパイルの成否を確かめる必要があります。また、テスト エビデンス (`results/` の Markdown) の確認件数は、テストの実行時にソースのタグから集計されるため、テストを実行しないと更新されません。このため、検証は次のとおりとします。

Table: テストのソースの変更の検証

| 検証 | 方法 | 必要な範囲 |
| --- | --- | --- |
| タグの指摘が 0 件 | `python3 app/general/bin/check_test_comments.py <対象のファイルまたはディレクトリ>` (U04 の検査。U04 の完了前は `python3 framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run <ファイル>` の出力に `test-comment-` がないこと) | 変更したすべてのファイル |
| 整形済み | `clang-format --dry-run --Werror` の終了コードが 0 | 変更したすべてのファイル |
| Linux のビルドとテスト | `flock ... make -C <テスト ディレクトリ>` と `flock ... make -C <テスト ディレクトリ> test` がともに成功し、内容のある `.warn` がない | 変更したファイルを含むテスト ディレクトリごとに 1 回 (2 つのコミットの両方を終えた後) |
| Linux のエビデンス | `results/` の Markdown で、変更したテストの確認件数が補完したタグの数に合うこと | 変更したテスト ディレクトリ |
| Windows のコンパイル | CI の `build-and-test-windows` (`make` と `make quicktest`) の成功 | 統合した後の CI で 1 回 |
| Windows のエビデンス | CI の `windows-test-results` の成果物で、Windows 専用のテストの確認件数を確かめる | `#if defined(PLATFORM_WINDOWS)` の中のテストにタグを補完したテスト ディレクトリ |

- Windows 側のセッションでのテストの実行は、`socketTest` のディレクトリ (`app/cplat/test/src/libcplatTest/net/socketTest`) だけに限ります。cplat の Windows の全テストは約 2 時間かかるため、全体の実行は依頼しません。それ以外の Windows の確認は CI で行います。
- テスト ディレクトリの make は、テストの実行ファイルを作り直します。テスト ディレクトリの外 (製品のライブラリやモック) は作り直しません。製品のライブラリが古い場合は、主エージェントがその app の `make` を 1 回だけ先に実行します。

## 作業の単位

### 単位の一覧と順序

単位は、依存と衝突の少ないものから順に並べます。同じ段階の単位は、異なるサブモジュールであれば並行して編集できます (make はロックで直列になります)。

Table: 作業の単位

| 単位 | 対象 | 規模 | 検証する OS | 依存 | 段階 |
| --- | --- | --- | --- | --- | --- |
| U01 | docsfw: 辞書の重複 (BL-001) | 小 | Linux、CI の Windows の `bin-test` | なし | 1 |
| U02 | docsfw: 引用の中のキャプション (BL-002) | 中 | Linux、CI | なし | 1 |
| U03 | 親: `coding-guideline.md` の assert の検証コマンド | 小 | Linux | なし | 1 |
| U04 | 親: テストのタグの検査 `check_test_comments.py` | 小から中 | Linux、CI の Windows の `bin-test` | なし | 1 |
| U11 | makefw: `errors=` の解消 (bin_test 17、bin_internal 4) | 小から中 | Linux、Windows 側のセッション | なし | 2 |
| U12 | testfw: `errors=` の解消 (30) | 中 | Linux、Windows 側のセッション | なし | 2 |
| U13 | docsfw: `errors=` の解消 (14) | 小 | Linux、CI | U01、U02 (同じサブモジュール) | 2 |
| U14 | doxyfw: `errors=` の解消 (2) | 小 | Linux、CI | なし | 2 |
| U15 | 親: `app/general` の `errors=` の解消 (9) | 小 | Linux、CI | U04 (同じディレクトリ) | 2 |
| U16 | cjson と porter: `errors=` の解消 (各 1) | 小 | Linux | なし | 2 |
| U17 | makefw: Windows の引き込みのコピー (BL-002) | 中 | Windows 側のセッション、Linux | U11 | 3 |
| U18 | testfw と makefw: 省略の判定 (BL-014) | 中 | Linux、Windows 側のセッション | U11、U12 | 3 |
| U19 | testfw: `mockSystemdTest` のタグ (1 本) | 小 | Linux | U04 | 4 |
| U20 | cplat: `socketTest.cc` (BL-006) | 中 | Linux、Windows 側のセッション (このディレクトリだけ)、CI | U04 | 4 |
| U21 | cplat: prompt、string_catalog、argparser、hashtable、crypto、compress (18 本) | 中 | Linux、CI | U04 | 4 |
| U22 | cplat: runtime、service、sync (13 本) | 中 | Linux、CI | U04 | 4 |
| U23 | cplat: trace、crt、console (15 本) | 中 | Linux、CI | U04 | 4 |
| U24 | cplat: bench 系 3 本と cmd のうち衝突しない 1 本 | 小 | Linux、CI | U04 | 4 |
| U25 | cplat: clock (3 本。`localTimeTest.cc` を含む) | 小 | Linux、CI | U04、衝突の解消 | 6 (後回し) |
| U26 | cplat: `etw-viewerTest.cc` | 小 | Linux、CI | U04、衝突の解消 | 6 (後回し) |
| U27 | 外部由来のライブラリを包む app のテスト: cjson 2 本、openssl、sqlite、lua、zlib 各 1 本 | 小 | Linux、CI | U04 | 4 |
| U28 | 親: service-sample 1 本、string-catalog-sample 2 本、struct-meta 3 本 | 小 | Linux、CI | U04 | 4 |
| U32 | porter: libporter の名前が a から o のディレクトリ (12 本) | 中 | Linux、CI | U04、porter のヘッダーの衝突の解消 (検証のみ) | 5 |
| U33 | porter: libporter の `potr*` のディレクトリ (20 本) | 中から大 | Linux、CI | 同上 | 5 |
| U34 | porter: libporter の名前が p から z で `potr*` 以外のディレクトリ (10 本) | 中 | Linux、CI | 同上 | 5 |
| U35 | porter: cmd (3 本) | 小 | Linux、CI | 同上 | 5 |
| U31 | porter: integration (5 本。BL-008、BL-009 を含む) | 中 | Linux、CI | U04、衝突の解消 | 6 (後回し) |
| U36 | 親: process-orchestration-sample (3 本) | 小 | Linux、CI | U04、衝突の解消 (ビルドのみ) | 6 (後回し) |
| U40 | 対策元の 7 つの残課題一覧の記録 | 小 | なし | 各単位の完了 | 7 |

> [!NOTE]
> 単位の番号は、0 番台を文書と検査、10 番台を framework の Python と make、20 番台を testfw、cplat、小さな app のテスト、30 番台を porter と process-orchestration-sample のテスト、40 番台を記録に割り当てています。U31 (porter の integration) は、衝突のため段階 6 へ後回しにしています。

### 単位ごとのテスト ファイルの対象

テスト ファイルの単位の対象は、単位の着手時に次のコマンドで列挙します。2026-11-30 の作業ツリーでの件数を併記します。

```bash
# 指定したディレクトリの配下で、タグの指摘があるテスト ファイルと件数
for f in $(git -C <サブモジュール> ls-files '<ディレクトリ>/*.cc'); do
  c=$(python3 framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run "<サブモジュール>/$f" | grep -c 'test-comment-')
  [ "$c" -gt 0 ] && echo "$c <サブモジュール>/$f"
done
```

Table: テスト ファイルの単位の対象と件数

| 単位 | 対象のディレクトリ | ファイル | タグの指摘 | clang-format の差分の行数 |
| --- | --- | --- | --- | --- |
| U19 | `framework/testfw/test/src/mockSystemdTest` | 1 | 7 | 0 |
| U20 | `app/cplat/test/src/libcplatTest/net/socketTest` | 1 | 449 | 709 |
| U21 | `app/cplat/test/src/libcplatTest/{prompt,string_catalog,argparser,hashtable,crypto,compress}` | 18 | 520 | 258 |
| U22 | `app/cplat/test/src/libcplatTest/{runtime,service,sync}` | 13 | 386 | 921 |
| U23 | `app/cplat/test/src/libcplatTest/{trace,crt,console}` | 15 | 258 | 1,102 |
| U24 | `app/cplat/test/src/{benchIoFailureTest,benchReportTest,benchTimerTest}` と `app/cplat/test/src/cmd` の `etw-viewerTest` 以外 | 4 | 37 | 29 |
| U25 | `app/cplat/test/src/libcplatTest/clock` | 3 | 33 | 449 |
| U26 | `app/cplat/test/src/cmd/etw-viewerTest` | 1 | 8 | 65 |
| U27 | `app/cjson/test`、`app/openssl/test`、`app/sqlite/test`、`app/lua/test`、`app/zlib/test` | 6 | 60 | 621 |
| U28 | `app/service-sample/test`、`app/string-catalog-sample/test`、`app/struct-meta/test` | 6 | 46 | 115 |
| U31 | `app/porter/test/src/integration` | 5 | 108 | 431 |
| U32 | `app/porter/test/src/libporter/[a-o]*` | 12 | 610 | 1,605 |
| U33 | `app/porter/test/src/libporter/potr*` | 20 | 814 | 4,106 |
| U34 | `app/porter/test/src/libporter/[p-z]*` (`potr*` 以外) | 10 | 299 | 2,280 |
| U35 | `app/porter/test/src/cmd` | 3 | 93 | 343 |
| U36 | `app/process-orchestration-sample/test` | 3 | 89 | 0 |

件数は、着手の時点で再び列挙して確かめます。別のセッションの変更で件数が変わっていても、完了の判定 (指摘が 0 件) は変わりません。

### U01 docsfw の辞書の重複

- 対象: `framework/docsfw/.text_style_jp/90_local-katakana.json`、新規の `framework/docsfw/bin_test/test_text_style_jp_dictionaries.py`。
- 手順:
    1. `no_space` の 2 回目の `サブフォルダー` (26 行目) と `マッチング` (33 行目) を削除します。
    2. テストを加えます。`framework/docsfw/.text_style_jp/` のすべての `.json` を `text_style_jp_engine._loads_jsonc()` で読み、`no_space` と `add_space` の語、`replace` の `from` に、同じ分類の中の重複がないことを確かめます。同じ辞書の中で、`no_space` と `add_space` の両方に同じ語 (空白を除いた形) がないことも確かめます。
    3. テストに、重複を含む一時的な辞書で失敗することを確かめるケースを加えます。
- 完了の判定: `python3 -X warn_default_encoding -W error::EncodingWarning -m unittest framework/docsfw/bin_test/test_text_style_jp_dictionaries.py` が成功すること。
- コミット: docsfw に 1 つ。

### U02 docsfw の引用の中のキャプション

- 対象: `framework/docsfw/livedocs/bin/stage_livedocs.py` の `convert_captions()`、新規の MkDocs のフック (`framework/docsfw/livedocs/bin/livedocs_quote_figure_hook.py`)、`framework/docsfw/livedocs/mkdocs.yml.in` の `hooks:`、テスト (`framework/docsfw/livedocs/bin_test/test_stage_livedocs.py`、新規のフックのテスト、`framework/docsfw/bin_test/test_figure_caption_line.py`)。
- 仕様:
    - ブロック引用の中で、通常のコード ブロックの直後の `CodeBlock:` 段落は、引用の外と同じく `.docsfw-caption` の段落にします。引用の接頭辞 (`>` の並び) は保ちます。
    - ブロック引用の中で、図のフェンス (PlantUML、Mermaid) または画像 1 個だけの段落の直後の `Figure:` 段落は、`.docsfw-caption` と印のクラス `docsfw-quote-figure-caption` を付けた段落にします。ラベル (`{#fig:xxx}`) は段落の属性に残します。
    - フックは `on_page_content` で HTML を処理します。印のクラスの段落と、その直前の兄弟要素 (図の `div` または画像の段落) を、引用の外と同じ構造 (`<figure class="docsfw-figure ...">` と `<figcaption class="docsfw-caption">`) に組み替え、ラベルを `figure` の `id` にします。印のクラスは出力から取り除きます。
    - 直前の要素が図でも画像でもない場合は、引用の外の規則と同じく警告を出し、段落のまま残します。
    - 引用の外の `md_in_html` による変換は変えません。
- Pandoc の扱い: `codeblock-caption-line.lua` は引用の中でも変換します。Pandoc のフィルターは変えず、引用の中の 3 種 (`CodeBlock:`、図の `Figure:`、画像の `Figure:`) を変換するテストを `test_figure_caption_line.py` などに加えます。
- 完了の判定: livedocs と docsfw の `bin_test` の該当テストが成功し、同じ入力に対する Pandoc の HTML と MkDocs の HTML で、引用の中の図とコードのキャプションの要素の構造 (`figure`、`figcaption`、`.docsfw-caption`) が一致すること。
- 文書: docsfw のキャプションの記法の文書 (`framework/docsfw/docs/` のキャプションの節) に、引用の中でも同じ記法を使えることを記載します。
- コミット: docsfw に 1 つ。

### U03 assert の検証コマンド

- 対象: `app/general/docs/coding-guideline.md` の「異常状態の検出とプロセス終了」の「検証」(3030 行目付近)。
- 仕様: 検証を次の 2 つのコマンドにします。どちらも 0 件で合格です。除外のパターンは現行のコマンドと同じです。
    1. `assert(` の使用の検出 (`static_assert` と `_Static_assert` は語の境界の条件で検出されないこと)。
    2. `<assert.h>` を取り込むのに `static_assert` を使わないファイルの一覧。
- 完了の判定: 2 つのコマンドを実行して、どちらも 0 件であること。`text_style_jp.py --dry-run` の指摘が 0 件であること。
- 着手前の確認: `git status --short -- app/general/docs/coding-guideline.md` が空であること。
- コミット: 親リポジトリに 1 つ。

### U04 テストのタグの検査

- 対象: 新規の `app/general/bin/check_test_comments.py`、新規の `app/general/bin_test/test_check_test_comments.py`、`framework/testfw/docs/about-test-phase.md` (機械的な確認の節を追加)。
- 仕様:
    - 引数にファイルまたはディレクトリを受け取ります。省略した場合は、`app/*/test/` と `framework/testfw/test/` の Git 管理下の `.cc` を対象にします (`git ls-files --recurse-submodules`)。
    - 各ファイルに `framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run` を実行し、規則名が `test-comment-` で始まる指摘を数えます。指摘をファイル、行、桁、規則名で出力します。
    - 指摘が 1 件でもあれば終了コード 1、なければ 0 を返します。
    - CI と make には組み込みません。テストを作成または変更したときと、任意の時点の全件の確認に使います。
    - 子プロセスの出力は UTF-8 で厳密にデコードします (`errors=` を指定しません)。
- 置き場所の根拠: 既存の点検 (`check_c_topdown.py`、`check_functional_spec.py`) と同じく `app/general/bin/` に置き、テストを `app/general/bin_test/` に置きます。
- 完了の判定: `app/general/bin_test/test_check_test_comments.py` が成功し、群 1 の `certificateTest.cc` で終了コード 1、指摘のないテスト ファイル (たとえば `app/porter/test/src/integration/configFileLoadTest/configFileLoadTest.cc`) で終了コード 0 を返すこと。`check-python-import-path.py` の確認を通ること。
- コミット: 親リポジトリに 1 つと、testfw に 1 つ (文書)。

### U11 から U16 の errors= の解消

#### 分類の基準

各箇所を次のいずれかに分類して直します。分類と理由は、単位の作業の記録に箇所ごとに残します。

Table: errors= の分類

| 分類 | 条件 | 直し方 |
| --- | --- | --- |
| 1. 指定を外す | 第一者のテキスト ファイル (UTF-8) を読む。make や makefw の出力 (`$(ICONV)` で UTF-8 へ変換済み) を受け取る。Python の子プロセスの出力を受け取る | `errors=` を削除し、`encoding="utf-8"` を残す |
| 2. 個別にデコード | 出力の文字コードが仕様で決まる外部のツール (Windows のテストの実行ファイルの出力で `FILES_LANG` の文字コードを使うものなど) を受け取る | バイト列で受け取り、仕様に合う文字コード (既存の `--encoding` 引数など) で、`errors=` なしでデコードする |
| 3. 理由を記載して残す | 任意のバイト列を検査することが目的で、デコードの失敗を検査の結果として扱う (NBSP の検査、診断の表示のためのパスの表示など) | 指定を残し、同じ行の直前に「何のために、なぜデコードの失敗を許すか」をコメントで記載する |

分類 3 は、デコード エラーを隠すことが目的でない場合に限ります。判断がつかない箇所は、主エージェントへ報告します。

#### 単位と対象

Table: errors= の対象

| 単位 | ファイル (箇所数) |
| --- | --- |
| U11 makefw | `bin_test/`: `app_compile_budget_selftest.py` (1)、`app_paths_selftest.py` (1)、`gcc_pch_selftest.py` (2)、`test_app_compile_budget.py` (3)、`test_build_signature.py` (1)、`test_nested_parallel.py` (1)、`test_path_spaces.py` (7)、`test_stage_elapsed.py` (1)。`bin_internal/`: `apply_patches.py` (1)、`doxy_signature.py` (1)、`gcc_pch.py` (1)、`gen_ident_manifest.py` (1) |
| U12 testfw | `bin_internal/`: `add_gtest_color.py` (2)、`cobertura2gcov.py` (2)、`extract_dotnet_output.py` (1)、`gtest_summary_groups.py` (2)、`quicktest_batch.py` (6)、`results_markdown.py` (3)、`test_subprocedures.py` (1)。`bin_test/`: `test_dotnet_path_spaces.py` (5)、`test_path_spaces.py` (7)、`test_results_markdown.py` (1) |
| U13 docsfw | `bin_internal/generate-nav-tree.py` (2)、`bin_test/test_livedocs_path_spaces.py` (4)、`bin_test/test_path_spaces.py` (3)、`livedocs/bin/git_link.py` (1)、`livedocs/bin/resolve_python_components.py` (2)、`livedocs/bin/stage_livedocs.py` (2) |
| U14 doxyfw | `bin_test/test_path_spaces.py` (2) |
| U15 親 | `app/general/bin/check-nbsp.py` (8)、`app/general/bin_internal/run-bin-tests.py` (1) |
| U16 cjson と porter | `app/cjson/bin_test/test_patch_marker_check.py` (1)、`app/porter/bin/interop_matrix.py` (1) |

- 完了の判定: 次のコマンドの出力が、分類 3 として理由のコメントを付けた行だけであること。各単位の `bin_test` が、`-X warn_default_encoding -W error::EncodingWarning` 付きで成功すること。

```bash
git grep -n --recurse-submodules -E "errors\s*=\s*['\"](replace|ignore|backslashreplace|surrogateescape)" -- '*.py' \
  | grep -v node_modules
```

- Windows の検証: U11 と U12 は、Windows で動くスクリプト (テストの実行と結果の生成) を含むため、Windows 側のセッションで `make bin-test` の該当部分と、テスト ディレクトリ 1 つ (日本語のテスト名を含む `socketTest` 以外の小さなディレクトリ) の `make test` を実行し、結果の Markdown が文字化けしないことを確かめます。U13 から U16 は CI の Windows の `bin-test` で確かめます。
- コミット: サブモジュールごとに 1 つ。

### U17 Windows の引き込みのコピーの作り直し

- 対象: `framework/makefw/makefiles/_collect_srcs.mk`、`makesrc_c_cpp.mk` と `makelibsrc_c_cpp.mk` の `generate_cp_src_rule`、`framework/makefw/bin_test/` のテスト、`framework/makefw/docs/` の該当の節。
- 手順:
    1. 再現の確認 (Windows 側のセッション): 一時的なテスト ディレクトリ (作業ツリーの外、またはコミットしない一時的なディレクトリ) で、`TEST_SRCS` のソースに inject ファイルを追加してビルドし、inject ファイルを削除して再びビルドします。フィルター ファイルでも同じことを行います。次のビルドでコピーが作り直されるか、コンパイルが失敗するか、古い内容のままかを記録します。
    2. 再現しない場合: 理由 (どの規則がコピーを作り直したか) を調べて記録し、対策を行わずに完了します。
    3. 再現した場合の仕様:
        - コピーの規則は、コピーを作った時点の構成 (inject ファイルとフィルター ファイルの有無) を `$(OBJDIR)` の記録ファイル (コピー先のファイルごと) に書きます。
        - 解析時に、記録と現在の構成を比べます。異なる場合は、そのコピー先を `_MAKEFW_FORCED_COPY_TARGETS` に加え、コピーの規則を必ず実行させます。記録がない場合 (初回、または記録の導入前のコピー) も、必ず実行させます。
        - 解析時は記録を読むだけで、ファイルを変えません (`make -n` で副作用がないこと)。
        - Linux の既存の判定 (シンボリック リンクの有無) はそのまま残し、記録による判定を Windows に加えます。
- 完了の判定: Windows 側のセッションで、手順 1 の操作の後のビルドが成功し、コピーの内容が現在の構成と一致すること。makefw の `bin_test` の追加のテスト (記録の比較の判定) が Linux で成功すること。`make -n` で記録ファイルが作られないこと。
- コミット: makefw に 1 つ。

### U18 テストの実行の省略の判定

- 対象: `framework/testfw/bin_internal/exec_test_c_cpp.sh`、署名の計算を共有する新しいスクリプト (`framework/testfw/bin_internal/` に置く)、makefw のテストのビルドの規則 (`makesrc_c_cpp.mk` などのテストの実行ファイルの規則)、testfw と makefw の `bin_test`、`framework/makefw/docs/build-configurations.md`。
- 仕様:
    - 入力の署名の計算 (現在の `compute_test_signature` の内容) を、単独で呼び出せるスクリプトへ切り出し、ビルドとテストの両方から使います。
    - テスト ディレクトリのビルドは、コンパイルを始める前に入力の署名を計算します。テストの実行ファイルのリンクに成功した後、その署名を `obj/` の記録ファイル (ビルド時の入力の署名) に書きます。リンクに失敗した場合は、記録を削除します。
    - `make test` は、テストの実行の前に、現在の入力の署名とビルド時の入力の署名を比べます。異なる場合、または記録がない場合は、そのテスト ディレクトリのオブジェクトと実行ファイルを削除して作り直してから、テストを実行します。作り直したことを `INFO:` の行で出力します。
    - `test.stamp` の署名に、テストの実行ファイルの内容のハッシュを加えます。
- 完了の判定:
    - testfw の `bin_test` に、次の 2 つの場面を一時的なワークスペースで再現するテストを加え、成功すること。
        1. ソースの内容を変えて更新時刻を実行ファイルより古くした場合に、`make test` が作り直して新しいテストを実行すること。
        2. 実行ファイルを作り直した後の `make test` が、実行を省略しないこと。
    - 既存の makefw と testfw の `bin_test` が成功すること。
    - Linux で、任意の 1 つのテスト ディレクトリで `make test` を 2 回実行し、2 回目が省略されること (省略の判定が壊れていないこと)。
    - Windows 側のセッションで、同じ 2 回の実行と、上記の場面 2 を確かめること。
- 文書: `framework/makefw/docs/build-configurations.md` (または testfw の省略の判定の記載) に、ビルド時の入力の署名と、実行ファイルを署名に含めることを記載します。
- コミット: testfw と makefw に各 1 つ。

### U19 から U36 のテスト ファイルの単位

各単位は、共通の規則の「着手前の確認」「clang-format の適用」「整形とタグの補完のコミットの順序」「タグの補完の規則」「テストのソースを変更した後の検証」に従います。単位ごとの追加の事項は次のとおりです。

- U20 (`socketTest.cc`): 不足のある 28 件のテストをすべて補完します。Windows 専用の節 (`#if defined(PLATFORM_WINDOWS)` の 2086 行目から 4349 行目付近) のテストは Linux ではコンパイルされないため、Windows 側のセッションで `app/cplat/test/src/libcplatTest/net/socketTest` の `make` と `make test` を実行し、Windows のエビデンスで確認件数を確かめます。`watch_attach_cleans_up_each_event_creation_failure` のループの確認は、3 段階の回数を記載します。
- U25 と U26: 衝突の解消を待ちます。別のセッションの変更がコミットされた後に、着手前の確認からやり直します。
- U27: サブモジュールごと (cjson、openssl、sqlite、lua、zlib) にコミットを分けます。外部由来の配布物 (`prod/` の外部のソース) は変更しません。対象はテストの `.cc` だけです。
- U28 と U36: 親リポジトリの app です。U36 は、`app/process-orchestration-sample/prod/` の別のセッションの変更がコミットされるまで、make による検証を行いません。
- U31 (porter の integration):
    - `certificateTest.cc` を、スイートごとのファイルへ分けます。ファイル名とスイート名は lowerCamelCase で一致させます (`certificateTest.cc` (`TEST_P`)、`certificateRejectionTest.cc`、`certificateOpenTest.cc`、`certificateGroupTest.cc`、`certificatePacketTest.cc`)。`TEST(certificateTest, tcp_stop_during_certificate_exchange_completes_quickly)` は、`TEST_P` のスイートと名前が重なるため、`certificateStopTest.cc` のスイート `certificateStopTest` へ移します。
    - ファイルの先頭の共通の補助 (無名の名前空間の型と関数) は、同じディレクトリのテスト補助のヘッダーとソース (`certificate_test_support.h`、`certificate_test_support.cc`) へ移し、各ファイルからインクルードします。補助の内容は変えません。
    - 分けた後も、テストの総数とテスト名 (スイート名を除く) は変わらないことを、分ける前後の `--gtest_list_tests` の出力で確かめます。
    - `nonblockingStopIntegrationTest.cc` と `porterCancelFailureTest.cc` は、フェーズのコメント (`// Arrange` から `// Assert`) とタグを補完します。
- U32 から U35: 同じ porter のサブモジュールのため、コミットは単位ごとに分けますが、統合 (push) はまとめて行えます。make による検証は、`porter_test_helper.h` の衝突の解消を待ちます。

### U40 対策元の残課題一覧の記録

- 対象: 対策元の 7 つの残課題一覧。
- 内容: 各課題の状態と「継続作業での経緯と対処」を、対策の結果 (コミット、検証の結果) で更新します。followup3 の BL-003 と followup4 の BL-002 は「対策済み」にし、対策したコミット (makefw 5cc57da、5a72b0c) と設計の文書を記録します。consumable の BL-006 の経緯に、作成の時点の前提 (Linux と共通の部分はタグ済み) が成り立たなかったことと、ファイル全体を補完したことを記録します。
- 時期: 対策元の残課題一覧の「検討中」と「対応中」の記録は、この最終仕様の承認の後、作業の着手の前に行います。

## 統合の順序

1. 段階 1 と段階 2 の単位を、サブモジュールごとに統合します。U04 は、段階 4 以降の完了の判定に使うため、最初に統合します。
2. 段階 3 (U17、U18) は、Windows 側のセッションの検証の後に統合します。
3. 段階 4 と段階 5 のテスト ファイルの単位を、サブモジュールごとに統合します。porter の単位は、衝突の解消を待って検証してから統合します。
4. 段階 6 (後回しの単位) は、衝突が解消した時点で着手します。案件の完了までに解消しない場合は、主エージェントがユーザーに扱い (残課題への記録など) を確認します。
5. 統合ごとに、親リポジトリのサブモジュールの参照を更新し、CI (`build-and-test-linux`、`build-and-test-windows`、`warnings-summary`) の成功と、警告のまとめ (`*-warns` の成果物) を確かめます。

## 受入条件

1. 第一者のテスト ファイルで、`python3 app/general/bin/check_test_comments.py` の結果が 0 件であること (後回しの単位がある場合は、そのファイルを除く)。
2. 変更したテスト ファイルが、clang-format 23.1.1 で整形済みであること (`clang-format --dry-run --Werror` が成功)。
3. 変更したテスト ディレクトリの Linux の `make` と `make test` が成功し、内容のある `.warn` がないこと。
4. `certificateTest.cc` の分割の前後で、テストの総数とテスト名が変わらないこと。
5. `90_local-katakana.json` の重複がなく、辞書の重複を検出するテストが成功すること。
6. 引用の中の `CodeBlock:` と `Figure:` が、Pandoc と MkDocs で同じ構造のキャプションになり、双方のテストが成功すること。
7. 第一者の Python の `errors=` の指定が、理由のコメントを付けた分類 3 の箇所だけであること。
8. makefw の BL-002 の Windows での再現の確認の結果が記録され、再現した場合は対策後に Windows で作り直されること。
9. BL-014 の 2 つの場面を再現するテストが成功し、Linux と Windows で省略の判定が働くこと。
10. コーディング規範の assert の検証の 2 つのコマンドが、どちらも 0 件であること。
11. CI の `build-and-test-linux`、`build-and-test-windows`、`warnings-summary` が成功し、警告のまとめに新しい警告がないこと。
12. 対策元の 7 つの残課題一覧の対象項目に、最終の状態と対処が記録されていること。

## 知見の反映計画

Table: 正本とコードへの反映

| 反映先 | 内容 |
| --- | --- |
| `framework/testfw/docs/about-test-phase.md` | タグの不足を検出する `check_test_comments.py` の使い方と、CI と make に組み込まず、テストの作成と変更の時に実行すること |
| `app/general/docs/coding-guideline.md` | assert の検証の 2 つのコマンド (U03) |
| docsfw のキャプションの記法の文書 | 引用の中でも `CodeBlock:` と `Figure:` を使えること |
| `framework/makefw/docs/build-configurations.md` | テスト ディレクトリの省略の判定が、ビルド時の入力の署名と実行ファイルの内容を使うこと (U18) |
| makefw の引き込みの文書 (U17 で対策した場合) | Windows で、コピー時の構成を記録して作り直しを判定すること |
| `errors=` の分類 3 の箇所のコメント | デコードの失敗を許す理由 |
