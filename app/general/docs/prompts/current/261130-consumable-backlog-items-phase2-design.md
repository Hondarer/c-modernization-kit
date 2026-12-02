<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-02 06:12:00 JST
最終更新エージェント: claude code (Opus 5.5。統括 c-modernization-kit-c6 (session_01KJc53RXB6vnzTceeSeQ6NU) から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-consumable-backlog-items-phase2-overview.md` (全体管理文書)、`261130-consumable-backlog-items-phase2-discussion.md` (検討用 Markdown)、`261130-consumable-backlog-items-phase2-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 消化可能な残課題 第 2 期 最終仕様

ファイル名: `261130-consumable-backlog-items-phase2-design.md`

## 目的と対象範囲

この文書は、過去の案件の残課題 11 件と、その調査で範囲を広げた作業の最終仕様です。11 件のうち、8 件をこの案件で対策し、1 件 (makefw の BL-002) を makefw の別の案件へ移管し、2 件 (対策済み) は記録だけを更新します。作業は、複数の作業者 (サブエージェント) へ単位ごとに分けて委ねられるように、単位ごとに対象、手順、完了の判定、検証、コミットの単位を定めます。

件数、行番号、コミットは、2026-12-01 の作業ツリー (親リポジトリ d9201f97、cplat 8a6caad2、porter 672da04、cjson 02d5fab、docsfw 953f961、makefw 432f29a、testfw 5778b41、doxyfw d42b7d3) で確かめた値です。

Table: 対象の課題と対策

| 対策元 | 課題 ID | 対策 | 作業の単位 |
| --- | --- | --- | --- |
| `app/general/docs/prompts/past/261125-consumable-backlog-items-backlog.md` | BL-006 | `socketTest.cc` の全テストのタグと TearDown の参照の補完、clang-format の適用 | U20 |
| 同上 | BL-008 | `certificateTest.cc` のスイートごとのファイルへの分割、タグの補完、clang-format の適用 | U31 |
| 同上 | BL-009 | `nonblockingStopIntegrationTest.cc` と `porterCancelFailureTest.cc` のタグの補完、clang-format の適用 | U31 |
| `framework/docsfw/docs/prompts/past/261125-docsfw-table-caption-backlog-backlog.md` | BL-001 | 辞書の重複の削除と、重複を検出するテスト | U01 |
| 同上 | BL-002 | 引用の中の `CodeBlock:` と `Figure:` の MkDocs の変換と、双方の対称性のテスト | U02 |
| `framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md` | BL-001 | 第一者の Python の `errors=` の指定の解消 (リポジトリ全体) | U11 から U16 |
| 同上 | BL-002 | この案件では対策しない。makefw の案件 `261201-makefw-test-src-copy-regeneration` へ移管し、記録だけを更新 | U40 |
| `app/cjson/docs/prompts/past/261128-cjson-patch-marker-backlog.md` | BL-001 | assert の検証コマンドの 2 本化 | U03 |
| `app/porter/docs/prompts/past/261123-porter-remaining-backlog-phase2-backlog.md` | BL-014 | ビルド時の入力の署名の記録と比較、実行ファイルの署名への追加 | U18 |
| `app/general/docs/prompts/past/261022-test-assert-comment-followup3-backlog.md` | BL-003 | 対策済み (makefw 5cc57da)。記録だけを更新 | U40 |
| `app/general/docs/prompts/past/261024-test-assert-comment-followup4-backlog.md` | BL-002 | 対策済み (makefw 5a72b0c)。記録だけを更新 | U40 |
| (範囲の拡大) | なし | 第一者のテスト ファイル 117 本のタグの補完と clang-format の適用 | U19、U21 から U28、U31 から U36 |
| (範囲の拡大) | なし | テストのタグの不足を検出する任意実行の検査 | U04 |

対象外:

- `app/porter/test/src/integration/porterSendRecvTest/tcp_allocation_failure_test.cc` のファイル名とスイート名の lowerCamelCase 化 (この案件の残課題一覧の BL-002)。
- 第一者のテストの `.cc` 以外 (製品のソース、`.c` のテスト補助、`.h`) への clang-format の適用。
- `framework/makefw/bin_internal/emit_utf8_console.py` の `errors="strict"`。厳密なデコードの明示であり、デコード エラーを隠しません。
- makefw の BL-002 (Windows で inject ファイルやフィルター ファイルを削除した後に、古いコピーが使われる問題) の再現の確認、対策、Windows での確認。移管先の makefw の案件で行います。

> [!IMPORTANT]
> makefw の BL-002 の移管先は、makefw の案件 `framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md` です。移管先の案件は、複製の規則 (`makesrc_c_cpp.mk` と `makelibsrc_c_cpp.mk` の `generate_cp_src_rule`、`_collect_srcs.mk` の `_MAKEFW_FORCED_COPY_TARGETS`) を作り直します。同じ規則を 2 つの案件で別の方式に作り直さないため、この案件はこれらの規則を変更しません。inject ファイルとフィルター ファイルの削除の後に複製が置き換わることの対策と確認は、移管先の案件が行います。この案件は、移管の記録 (U40) だけを行います。

## 共通の規則

### Git の書き込み操作と作業の分担

- 作業者は、割り当てられた単位の対象ファイルだけを編集します。ステージ、コミット、スタッシュ、push は行いません。
- コミットと統合は、主エージェントが行います。Git の書き込み操作の許可の範囲は、この最終仕様の承認の時点でユーザーに確認します。
- 削除は `rm` で行い、`git rm` と `git mv` は使いません。ファイルの移動は、新しいファイルの作成と古いファイルの `rm` で行います。差分の取得のために `git add -N` を使いません。新規のファイルの差分は `git diff --no-index /dev/null <ファイル>` で出します。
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

2026-12-01 15:25 の時点で、単位の対象ファイルに未コミットの変更はありません。未コミットの変更と未追跡のファイルは、別の案件の検討文書 (親リポジトリ、`app/cplat`、`framework/makefw`、`framework/testfw` の `docs/prompts/current/`) だけです。これらは単位の対象ではありません。

単位の対象を変更する計画を持つ、別の案件は次のとおりです。該当する単位は、表の条件を満たすまで着手しません。

Table: 対象が重なる別の案件

| 別の案件 (全体管理文書) | 重なる対象 | 影響する単位 | 着手の条件 |
| --- | --- | --- | --- |
| `framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md` (makefw の BL-002 の移管先) | `makesrc_c_cpp.mk` (U18 はテストの実行ファイルのリンクの規則を変更し、別の案件は複製の規則を変更する) | U18 | 別の案件が makefw を未コミットで変更していないこと (着手前の確認で判定) |
| `app/process-orchestration-sample/docs/prompts/current/261130-process-orchestration-sample-remaining-backlog-overview.md` | `app/process-orchestration-sample/test/` の 3 本 (`ipcTransportTest` のディレクトリの分割と、行番号を指定したコメントの変更を計画している) | U36 | 別の案件の状態が「完了」であること。この案件のほかの単位をすべて終えた時点で完了していない場合は、主エージェントがユーザーに扱いを確認する |

### clang-format の適用

- 使う版は clang-format 23.1.1 です。CI のワークフロー (`.github/workflows/ci.yml`) は clang-format を実行しません。開発用のコンテナーは LLVM 23.1.1 をソースから構築して導入しており、手元の `clang-format --version` も 23.1.1 です。
- 整形は Linux (WSL のコンテナー) だけで行います。Windows では整形しません。Windows で整形が必要になった場合は、`clang-format --version` が 23.1.1 であることを確かめてから行い、異なる場合は整形せずに主エージェントへ報告します。
- 整形は、各ファイルのディレクトリで実行し、リポジトリ ルートの `.clang-format` を使います (サブモジュールは独自の `.clang-format` を持ちません)。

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

作業者はコミットしないため、2 つのコミットに分けられるように、次の順で作業して主エージェントへ引き渡します。

1. 対象のファイルすべてに `clang-format -i` を適用し、この時点で主エージェントへ「整形だけの状態」を報告します。主エージェントが整形のコミットを作ります。
2. 主エージェントのコミットの後に、タグの補完と再整形を行い、検証を終えてから報告します。

clang-format の差分が 0 行の単位 (U19、U36) は、手順 1 を省きます。

### タグの補完の規則

- タグの種類と書き方は、`framework/testfw/docs/about-test-phase.md` と `framework/testfw/docs/test-subprocedures.md` に従います。ループ、条件分岐、パラメーター テストの確認の回数は、アルゴリズムとテスト データから決めて記載します。
- テストの閉じ括弧の直後に、fixture の TearDown を参照する `// [サブ手順参照 名前=<fixture>.TearDown]` を置きます (fixture が TearDown のサブ手順を定義している場合)。
- テストのコードは変えません。変えてよいのはコメントだけです。ただし、U31 のファイルの分割に伴う移動と、共通の補助の切り出しは除きます。
- 例外として、`DoDefault()` だけを渡す `EXPECT_CALL` は、[テスト フェーズ](../../../../../framework/testfw/docs/about-test-phase.md) の「動作を注入しない呼び出しの期待」に従い、`.WillOnce(DoDefault())` を `.Times(1)` へ、`.WillRepeatedly(DoDefault())` を `.Times(AnyNumber())` へ置き換えます (LADR-014)。
- 時刻型の移行で導入された API (`cplat_timespan`、`porter_test_time_setting_ms()`、`porter_test_init_service_time_settings()`、`porter_test_init_global_time_settings()` など) を使う行は、現在の形のまま残します。タグの確認コメントに書く関数名と値は、現在のコードの名前に合わせます。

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

- `text_style_jp.py` は、1 回の実行で 1 つのファイルだけを受け取ります。複数のファイルは、ファイルごとに実行します。
- 内容のある `.warn` の確認は、次のコマンドの出力が空であることで行います。

```bash
find <テスト ディレクトリ> -name '*.warn' -size +0 -print
```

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
| U15 | 親: `app/general` の `errors=` の解消 (13) | 小 | Linux、CI | U04 (同じディレクトリ) | 2 |
| U16 | cjson と porter: `errors=` の解消 (各 1) | 小 | Linux | なし | 2 |
| U18 | testfw と makefw: 省略の判定 (BL-014) | 中 | Linux、Windows 側のセッション | U11、U12 | 3 |
| U19 | testfw: `mockSystemdTest` のタグ (1 本) | 小 | Linux | U04、U12、U18 (同じサブモジュール) | 4 |
| U20 | cplat: `socketTest.cc` (BL-006) | 中 | Linux、Windows 側のセッション (このディレクトリだけ)、CI | U04 | 4 |
| U21 | cplat: prompt、string_catalog、argparser、hashtable、crypto、compress (18 本) | 中 | Linux、CI | U04 | 4 |
| U22 | cplat: runtime、service、sync (13 本) | 中 | Linux、CI | U04 | 4 |
| U23 | cplat: trace、crt、console (15 本) | 中 | Linux、CI | U04 | 4 |
| U24 | cplat: bench 系 3 本と `compress-cliTest.cc` | 小 | Linux、CI | U04 | 4 |
| U25 | cplat: clock (3 本) | 小 | Linux、CI | U04 | 4 |
| U26 | cplat: `etw-viewerTest.cc` | 小 | Linux、CI | U04 | 4 |
| U27 | 外部由来のライブラリを包む app のテスト: cjson 2 本、openssl、sqlite、lua、zlib 各 1 本 | 小 | Linux、CI | U04、U16 (cjson) | 4 |
| U28 | 親: service-sample 1 本、string-catalog-sample 2 本、struct-meta 3 本 | 小 | Linux、CI | U04 | 4 |
| U31 | porter: integration (5 本。BL-008、BL-009 を含む) | 中 | Linux、CI | U04、U16 (porter) | 5 |
| U32 | porter: libporter の名前が a から o のディレクトリ (12 本) | 中 | Linux、CI | U04 | 5 |
| U33 | porter: libporter の `potr*` のディレクトリ (20 本) | 中から大 | Linux、CI | U04 | 5 |
| U34 | porter: libporter の名前が p から z で `potr*` 以外のディレクトリ (10 本) | 中 | Linux、CI | U04 | 5 |
| U35 | porter: cmd (3 本) | 小 | Linux、CI | U04 | 5 |
| U36 | 親: process-orchestration-sample (3 本) | 小 | Linux、CI | U04、別の案件の完了 | 6 (後回し) |
| U40 | 対策元の 7 つの残課題一覧の記録 | 小 | なし | 各単位の完了 | 7 |

> [!NOTE]
> 単位の番号は、0 番台を文書と検査、10 番台を framework の Python と make、20 番台を testfw、cplat、小さな app のテスト、30 番台を porter と process-orchestration-sample のテスト、40 番台を記録に割り当てています。

### 単位ごとのテスト ファイルの対象

テスト ファイルの単位の対象は、単位の着手時に次のコマンドで列挙します。2026-12-01 の作業ツリーでの件数を併記します。

```bash
# 指定したディレクトリの配下で、タグの指摘があるテスト ファイルと件数 (リポジトリ ルートで実行)
for f in $(git -C <サブモジュール> ls-files '<ディレクトリ>/*.cc'); do
  c=$(python3 framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run "<サブモジュール>/$f" | grep -c 'test-comment-' || true)
  if [ "$c" -gt 0 ]; then echo "$c <サブモジュール>/$f"; fi
done

# clang-format の差分の行数 (ファイルごと)
(cd <ファイルのディレクトリ> && clang-format <ファイル名> | diff - <ファイル名> | grep -c '^[<>]' || true)
```

Table: テスト ファイルの単位の対象と件数

| 単位 | 対象のディレクトリ | ファイル | タグの指摘 | clang-format の差分の行数 |
| --- | --- | --- | --- | --- |
| U19 | `framework/testfw/test/src/mockSystemdTest` | 1 | 7 | 0 |
| U20 | `app/cplat/test/src/libcplatTest/net/socketTest` | 1 | 449 | 709 |
| U21 | `app/cplat/test/src/libcplatTest/{prompt,string_catalog,argparser,hashtable,crypto,compress}` | 18 | 520 | 258 |
| U22 | `app/cplat/test/src/libcplatTest/{runtime,service,sync}` | 13 | 386 | 921 |
| U23 | `app/cplat/test/src/libcplatTest/{trace,crt,console}` | 15 | 258 | 1,089 |
| U24 | `app/cplat/test/src/{benchIoFailureTest,benchReportTest,benchTimerTest}` と `app/cplat/test/src/cmd/compress-cliTest` | 4 | 37 | 29 |
| U25 | `app/cplat/test/src/libcplatTest/clock` (`localTimeTest`、`monotonicTimeTest`、`utcTimeTest`) | 3 | 33 | 449 |
| U26 | `app/cplat/test/src/cmd/etw-viewerTest` | 1 | 8 | 65 |
| U27 | `app/cjson/test`、`app/openssl/test`、`app/sqlite/test`、`app/lua/test`、`app/zlib/test` | 6 | 60 | 621 |
| U28 | `app/service-sample/test`、`app/string-catalog-sample/test`、`app/struct-meta/test` | 6 | 46 | 113 |
| U31 | `app/porter/test/src/integration` | 5 | 108 | 419 |
| U32 | `app/porter/test/src/libporter/[a-o]*` | 12 | 610 | 1,605 |
| U33 | `app/porter/test/src/libporter/potr*` | 20 | 820 | 4,089 |
| U34 | `app/porter/test/src/libporter/[p-z]*` (`potr*` 以外) | 10 | 302 | 2,280 |
| U35 | `app/porter/test/src/cmd` | 3 | 93 | 343 |
| U36 | `app/process-orchestration-sample/test` | 3 | 89 | 0 |

合計は 121 本、3,826 件です (`app/*/test/` と `framework/testfw/test/` の Git 管理下の `.cc` は 1,181 本)。件数は、着手の時点で再び列挙して確かめます。別のセッションの変更で件数が変わっていても、完了の判定 (指摘が 0 件) は変わりません。

### U01 docsfw の辞書の重複

- 対象: `framework/docsfw/.text_style_jp/90_local-katakana.json`、新規の `framework/docsfw/bin_test/test_text_style_jp_dictionaries.py`。
- 手順:
    1. `no_space` の 2 回目の `サブフォルダー` (26 行目) と 2 回目の `マッチング` (33 行目) を削除します。1 回目 (11 行目と 29 行目) と、34 行目の `パターン マッチング` は残します。
    2. テストを加えます。`framework/docsfw/.text_style_jp/` のすべての `.json` (`10_microsoft.json`、`20_adverb-kana.json`、`30_testfw-keywords.json`、`90_local-katakana.json`) を `text_style_jp_engine._loads_jsonc()` で読み、`no_space` と `add_space` の語、`replace` の `from` に、同じ分類の中の重複がないことを確かめます。同じ辞書の中で、`no_space` と `add_space` の両方に同じ語 (空白を除いた形) がないことも確かめます。分類のキーがない辞書は、その分類を空として扱います。
    3. テストに、重複を含む一時的な辞書 (`tempfile.TemporaryDirectory()` に書いた `.json`) で、重複を検出する関数が重複した語を返すことを確かめるケースを加えます。
    4. テストは、`bin_internal/` を `sys.path` に加えてから `text_style_jp_engine` を import します。同じディレクトリのモジュールは import しません。ファイルの読み書きは `encoding="utf-8"` を指定します。
- 完了の判定:
    - `python3 -X warn_default_encoding -W error::EncodingWarning -m unittest framework/docsfw/bin_test/test_text_style_jp_dictionaries.py` が成功すること。
    - 手順 1 の削除を一時的に戻すと、同じテストが失敗すること (確認の後に削除した状態へ戻す)。
    - `python3 app/general/bin/check-python-import-path.py framework/docsfw/bin_test/test_text_style_jp_dictionaries.py` が成功すること。
- コミット: docsfw に 1 つ。

### U02 docsfw の引用の中のキャプション

- 対象: `framework/docsfw/livedocs/bin/stage_livedocs.py` の `convert_captions()` (868 行目から)、新規の MkDocs のフック (`framework/docsfw/livedocs/bin/livedocs_quote_figure_hook.py`)、`framework/docsfw/livedocs/mkdocs.yml.in` の `hooks:` (137 行目から)、テスト (`framework/docsfw/livedocs/bin_test/test_stage_livedocs.py`、新規の `framework/docsfw/livedocs/bin_test/test_livedocs_quote_figure.py`、`framework/docsfw/bin_test/test_figure_caption_line.py`)、文書 (`framework/docsfw/docs/codeblock-caption.md`)。
- 仕様:
    - ブロック引用の中で、通常のコード ブロックの直後の `CodeBlock:` 段落は、引用の外と同じく `.docsfw-caption` の段落にします。引用の接頭辞 (`>` の並び) は保ちます。
    - ブロック引用の中で、図のフェンス (PlantUML、Mermaid) または画像 1 個だけの段落の直後の `Figure:` 段落は、`.docsfw-caption` と印のクラス `docsfw-quote-figure-caption` を付けた段落にします。ラベル (`{#fig:xxx}`) は段落の属性に残します。
    - フックは `on_page_content` で HTML を処理します。印のクラスの段落と、その直前の兄弟要素 (図の `div` または画像の段落) を、引用の外と同じ構造 (`<figure class="docsfw-figure ...">` と `<figcaption class="docsfw-caption">`) に組み替え、ラベルを `figure` の `id` にします。印のクラスは出力から取り除きます。
    - 直前の要素が図でも画像でもない場合は、引用の外の規則と同じく警告を出し、段落のまま残します。
    - 引用の外の `md_in_html` による変換は変えません。
- 手順:
    1. `convert_captions()` の「ブロック引用の中は Table: だけを対象にする」の条件 (`caption_match.group(2) in ("CodeBlock", "Figure")` かつ `quote_depth > 0` のときに `caption_match = None` にする部分) を、引用の中の `CodeBlock:` と `Figure:` を通す形へ変えます。字下げした `CodeBlock:` と `Figure:` をキャプションにしない条件 (`caption_match.group(1)` が空でない場合) は、引用の外と中の両方で残します。
    2. 引用の中のフェンスの追跡 (`quote_fence`) に、閉じたフェンスの種類 (図か図以外か)、引用の深さ、`out` 上の終了位置の記録を加えます。引用の中の画像 1 個だけの段落も、同じ深さの空行に挟まれている場合に記録します。図の言語の判定は、引用の外と同じ `_DIAGRAM_FENCE_RE` を、接頭辞を除いた内容に適用します。
    3. 引用の中の `CodeBlock:` と `Figure:` は、段落、空行、直前のブロックの引用の深さが同じ場合だけ組にします (`Table:` と同じ考え方)。組にならない場合と、種類が合わない場合 (図に `CodeBlock:`、通常のコード ブロックに `Figure:`) は、引用の外と同じ警告を出して、段落のまま残します。
    4. 引用の中では、図を `figure` の生の HTML で包みません。段落に属性の行 (`{: #<ラベル> .docsfw-caption .docsfw-quote-figure-caption }`。`CodeBlock:` は `.docsfw-caption` だけ) を付け、各行に元の接頭辞を付けます (既存の `Table:` の出力と同じ組み立て)。
    5. `convert_captions()` の docstring の「引用の中の `CodeBlock:` / `Figure:` は変換しません」を、新しい仕様の記載へ改めます。
    6. フック `livedocs_quote_figure_hook.py` を、同じディレクトリの既存のフック `livedocs_abstract_hook.py` と同じ構成 (モジュールの docstring、`on_page_content(html, page, config, files, **kwargs)` が変換後の HTML を返す) で加えます。HTML の処理は、既存のフックが使う方法 (標準ライブラリの範囲) に合わせ、新しい依存を加えません。
    7. `mkdocs.yml.in` の `hooks:` に、`livedocs_heading_indent_hook.py` の行の直後へ `- @LIVEDOCS_HOOKS_DIR@/livedocs_quote_figure_hook.py` を加えます。
    8. `codeblock-caption.md` の「記法」の箇条書き (48 行目の「対象は直前のコード ブロックまたは画像 1 個だけの段落だけです」の直後) に、ブロック引用 (アラート記法を含む) の中でも同じ記法を使えることと、段落、空行、直前のブロックの引用の深さをそろえる条件を加えます。
- テスト:
    - `test_stage_livedocs.py`: 引用の中の `CodeBlock:` (通常のコード ブロックの直後)、`Figure:` (Mermaid の直後、PlantUML の直後、画像の直後)、ラベル付き、深さ 2 の引用、`> [!NOTE]` の中、深さが合わない場合 (変換しない)、種類が合わない場合 (警告して残す) の各ケース。既存の「引用の中の `CodeBlock:` / `Figure:` は変換しない」ことを確かめるテストがある場合は、新しい仕様の期待へ改めます。
    - `test_livedocs_quote_figure.py`: フックの入力の HTML から、`figure` と `figcaption` への組み替え、`id` の移動、印のクラスの除去、直前が図でも画像でもない場合の警告と段落の維持。
    - `test_figure_caption_line.py`: Pandoc のフィルター (`bin_internal/pandoc-filters/codeblock-caption-line.lua`) が、引用の中の 3 種 (`CodeBlock:`、図の `Figure:`、画像の `Figure:`) を変換すること。Pandoc のフィルターは変えません。
- 完了の判定:
    - 次のコマンドがすべて成功すること。

```bash
cd framework/docsfw
python3 -X warn_default_encoding -W error::EncodingWarning -m unittest livedocs/bin_test/test_stage_livedocs.py
python3 -X warn_default_encoding -W error::EncodingWarning -m unittest livedocs/bin_test/test_livedocs_quote_figure.py
python3 -X warn_default_encoding -W error::EncodingWarning -m unittest bin_test/test_figure_caption_line.py
```

- 同じ入力に対する Pandoc の HTML と MkDocs の HTML で、引用の中の図とコードのキャプションの要素の構造 (`figure`、`figcaption`、`.docsfw-caption`) が一致すること。この比較は、上記のテストの期待値として固定します。
- 変更した Markdown (`codeblock-caption.md`) に `text_style_jp.py --dry-run` の指摘がないこと。
- コミット: docsfw に 1 つ。

### U03 assert の検証コマンド

- 対象: `app/general/docs/coding-guideline.md` の「異常状態の検出とプロセス終了」の「検証」(3038 行目) のコード ブロックの 1 つ目のコマンド (3041 行目から 3045 行目)。
- 仕様: 1 つ目のコマンドを次の 2 つに置き換えます。どちらも 0 件で合格です。`abort()` のコマンド (3047 行目から) は変えません。

```bash
# assert の使用 (0 件であること)
# static_assert / _Static_assert は語境界の条件により検出されない
grep -rnE '(^|[^A-Za-z0-9_])assert[[:space:]]*\(' \
  app --include=*.c --include=*.h \
  | grep -vE 'app/(lua|sqlite)/prod/|app/cjson/prod/(include|libsrc/cjson)/cJSON(\.|_Utils\.)|/obj/|doxybook2_'

# assert.h を取り込むのに static_assert を使わないファイル (0 件であること)
grep -rlE '#[[:space:]]*include[[:space:]]*<assert\.h>' \
  app --include=*.c --include=*.h \
  | grep -vE 'app/(lua|sqlite)/prod/|app/cjson/prod/(include|libsrc/cjson)/cJSON(\.|_Utils\.)|/obj/|doxybook2_' \
  | while IFS= read -r file; do
      grep -qE '(^|[^A-Za-z0-9_])static_assert[[:space:]]*\(' "$file" || echo "$file"
    done
```

- 現状の値: 置き換える前のコマンドは 83 件を出力し、すべて `#include <assert.h>` の行です。83 ファイルはすべて `static_assert` を使っており、置き換えた後の 2 つのコマンドはどちらも 0 件です。
- 完了の判定: 2 つのコマンドをリポジトリ ルートで実行して、どちらも出力が空であること。`python3 framework/docsfw/bin/text_style_jp.py --dry-run app/general/docs/coding-guideline.md` の指摘が 0 件であること (指摘がある場合は `--in-place` で整形する)。
- 着手前の確認: `git status --short -- app/general/docs/coding-guideline.md` が空であること。
- コミット: 親リポジトリに 1 つ。

### U04 テストのタグの検査

- 対象: 新規の `app/general/bin/check_test_comments.py`、新規の `app/general/bin_test/test_check_test_comments.py`、`framework/testfw/docs/about-test-phase.md` (ファイルの末尾、「全体サマリーの確認件数」の章の後に、章「タグの機械的な確認」を追加)。
- 仕様:
    - 引数にファイルまたはディレクトリを受け取ります。ディレクトリは、配下の `.cc` を再帰的に対象にします。省略した場合は、`app/*/test/` と `framework/testfw/test/` の Git 管理下の `.cc` を対象にします (ワークスペース ルートで `git ls-files --recurse-submodules -- 'app/*/test/*.cc' 'framework/testfw/test/*.cc'`)。ワークスペース ルートは、スクリプトの位置から `.workspaceRoot` を上方向へ探して決めます (`check-python-import-path.py` と同じ方法)。
    - 各ファイルに `framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run <ファイル>` を、スクリプトを実行している Python (`sys.executable`) で実行し、規則名が `test-comment-` で始まる指摘を数えます。`text_style_jp.py` は 1 回に 1 ファイルだけを受け取るため、ファイルごとに子プロセスを起動します。
    - 子プロセスは並列に実行します。並列数は `--jobs N` で指定し、既定は `os.cpu_count()` です。全件 (1,181 本) の実行は、直列では約 30 分、12 並列では約 2 分 30 秒かかります。出力の順序は、並列数にかかわらずファイルのパスの順にします。
    - 指摘は `<ファイル>:<行>:<桁>: <規則名>` の形で標準出力へ 1 行ずつ出力し、最後に指摘のあるファイルの数と指摘の件数を出力します。
    - 指摘が 1 件でもあれば終了コード 1、なければ 0 を返します。子プロセスの起動の失敗、または `text_style_jp.py` の終了コードが 0 以外の場合は、標準エラー出力へ理由を出して終了コード 2 を返します。
    - CI と make には組み込みません。テストを作成または変更したときと、任意の時点の全件の確認に使います。
    - 子プロセスの出力は UTF-8 で厳密にデコードします (`encoding="utf-8"` を指定し、`errors=` を指定しません)。
- 置き場所の根拠: 既存の点検 (`check_c_topdown.py`、`check_functional_spec.py`、`check_c_doxygen_marker.py`) と同じく `app/general/bin/` に置き、テストを `app/general/bin_test/` に置きます。
- テスト (`test_check_test_comments.py`): 一時的なディレクトリに、タグのない `EXPECT_EQ` を持つ `.cc` と、指摘のない `.cc` を作り、終了コード (1 と 0)、出力の形、ディレクトリの再帰、`--jobs 1` と `--jobs 2` で出力が同じことを確かめます。
- 文書 (`about-test-phase.md`): `check_test_comments.py` の目的、使い方 (ファイル、ディレクトリ、全件)、終了コード、CI と make に組み込まず、テストの作成と変更の時に実行することを記載します。記載の形は、`app/general/docs/coding-guideline.md` の `check_c_topdown.py` の節 (626 行目から 652 行目) に合わせます。
- 完了の判定:
    - `python3 -X warn_default_encoding -W error::EncodingWarning -m unittest app/general/bin_test/test_check_test_comments.py` が成功すること。
    - `python3 app/general/bin/check_test_comments.py app/porter/test/src/integration/certificateTest/certificateTest.cc` が終了コード 1 を返すこと (U31 の着手前に限る)。
    - `python3 app/general/bin/check_test_comments.py app/porter/test/src/integration/tcpServerPreforkTest/tcpServerPreforkTest.cc` が終了コード 0 を返すこと。
    - `python3 app/general/bin/check-python-import-path.py app/general/bin/check_test_comments.py app/general/bin_test/test_check_test_comments.py` が成功すること。
    - `about-test-phase.md` に `text_style_jp.py --dry-run` の指摘がないこと。
- コミット: 親リポジトリに 1 つと、testfw に 1 つ (文書)。

### U11 から U16 の errors= の解消

#### 分類の基準

各箇所を次のいずれかに分類して直します。分類と理由は、単位の作業の記録に箇所ごとに残します。

Table: errors= の分類

| 分類 | 条件 | 直し方 |
| --- | --- | --- |
| 1. 指定を外す | 第一者のテキスト ファイル (UTF-8) を読む。make や makefw の出力 (`$(ICONV)` で UTF-8 へ変換済み) を受け取る。Python の子プロセスの出力を受け取る | `errors=` を削除し、`encoding="utf-8"` を残す |
| 2. 個別にデコード | 出力の文字コードが仕様で決まる外部のツール (Windows のテストの実行ファイルの出力で `FILES_LANG` の文字コードを使うものなど) を受け取る | バイト列で受け取り、仕様に合う文字コード (既存の `--encoding` 引数など) で、`errors=` なしでデコードする |
| 3. 理由を記載して残す | 任意のバイト列を検査または素通しすることが目的で、デコードの失敗を検査の結果として扱う (NBSP の検査、テスト対象のプログラムの出力の表示、診断のためのパスの表示など) | 指定を残し、その行の直前に「何のために、なぜデコードの失敗を許すか」をコメントで記載する |

分類 3 は、デコード エラーを隠すことが目的でない場合に限ります。

#### 箇所ごとの既定の分類

作業者は、次の表の既定の分類で直します。行番号は 2026-12-01 の値です。直した結果、既存のテストが失敗する場合、または表の根拠が実際のコードと合わない場合は、その箇所を変更前へ戻し、箇所と事象を主エージェントへ報告します。作業者は、既定と異なる分類を自分で選びません。

Table: errors= の箇所と既定の分類

| 単位 | ファイル (`errors=` の行) | 既定の分類 | 根拠 |
| --- | --- | --- | --- |
| U11 | `framework/makefw/bin_test/` の `app_compile_budget_selftest.py` (286)、`app_paths_selftest.py` (29)、`gcc_pch_selftest.py` (509、511)、`test_app_compile_budget.py` (112、282、367)、`test_build_signature.py` (67)、`test_nested_parallel.py` (77)、`test_path_spaces.py` (64、128、150、161、179、228、273)、`test_stage_elapsed.py` (70) | 1 | make、makefw のスクリプト、`.warn` の出力はすべて UTF-8 |
| U11 | `framework/makefw/bin_internal/apply_patches.py` (96) | 1 | パッチの `+++` 見出しのパスは UTF-8。`UnicodeDecodeError` は、周囲の検査と同じ `PatchError` に変えて報告する |
| U11 | `framework/makefw/bin_internal/doxy_signature.py` (124)、`gen_ident_manifest.py` (42) | 1 | 第一者の設定ファイルと、ビルドが生成する依存関係のファイルを読む |
| U11 | `framework/makefw/bin_internal/gcc_pch.py` (633) | 3 | コンパイラが警告に引用するソース行は、外部由来のヘッダーを含み UTF-8 とは限らない。目的は警告の行の抽出 |
| U12 | `framework/testfw/bin_test/` の `test_dotnet_path_spaces.py` (164、193、203、216、236)、`test_path_spaces.py` (171、190、370、378、385、596、607)、`test_results_markdown.py` (401) | 1 | make と testfw のスクリプトの出力は UTF-8 |
| U12 | `framework/testfw/bin_internal/add_gtest_color.py` (128、130)、`quicktest_batch.py` (275)、`cobertura2gcov.py` (114、154) | 3 | テスト対象のプログラムの出力とソースのバイト列を、変えずに素通しする (`surrogateescape`) |
| U12 | `framework/testfw/bin_internal/extract_dotnet_output.py` (31)、`quicktest_batch.py` (213、322、328)、`results_markdown.py` (82、320) | 3 | テスト対象のプログラムの出力は任意のバイト列を含みうる。目的は結果の文書への表示 |
| U12 | `framework/testfw/bin_internal/gtest_summary_groups.py` (109、110)、`quicktest_batch.py` (64、211)、`results_markdown.py` (308)、`test_subprocedures.py` (465) | 2 | テストの一覧、gtest の JSON、ソースのコメントは、`--encoding` 引数 (`FILES_LANG` の文字コード) で決まる。`errors=` を外して、その文字コードで厳密にデコードする |
| U13 | `framework/docsfw/bin_test/test_livedocs_path_spaces.py` (77、109、112、118)、`test_path_spaces.py` (69、103、141) | 1 | make と docsfw のスクリプトの出力は UTF-8 |
| U13 | `framework/docsfw/bin_internal/generate-nav-tree.py` (137、179)、`livedocs/bin/stage_livedocs.py` (1389、1428) | 1 | 第一者の Markdown と `publocal.yaml` を読む |
| U13 | `framework/docsfw/livedocs/bin/git_link.py` (45)、`livedocs/bin/resolve_python_components.py` (94) | 1 | `core.quotePath=false` の git の出力と、Python の子プロセスの JSON は UTF-8 |
| U13 | `framework/docsfw/livedocs/bin/resolve_python_components.py` (193) | 2 | `pip cache dir` はパスを OS の既定の文字コードで出力する。バイト列で受け取り、`locale.getpreferredencoding(False)` で厳密にデコードする |
| U14 | `framework/doxyfw/bin_test/test_path_spaces.py` (41、74) | 1 | make と doxyfw のスクリプトの出力は UTF-8 |
| U15 | `app/general/bin/check-nbsp.py` (57、73、93、104、125、153、154、196) | 3 | 任意のバイト列のパスと内容を検査して報告することが目的 |
| U15 | `app/general/bin/check_c_doxygen_marker.py` (381、408、482、502) | 1 | 第一者の C のソースとヘッダー、Git 管理下のパスの一覧を読む (498 行目付近の同じ形の呼び出しは、すでに厳密にデコードしている) |
| U15 | `app/general/bin_internal/run-bin-tests.py` (160) | 1 | 第一者の Python のソースを読む |
| U16 | `app/cjson/bin_test/test_patch_marker_check.py` (28) | 1 | GCC が 8 進で出力した第一者の UTF-8 の文字列を戻す |
| U16 | `app/porter/bin/interop_matrix.py` (489) | 3 | Windows と WSL の双方の子プロセスの出力を表示とログに流す。文字コードが一定でない |

箇所の数は、U11 が 21、U12 が 30、U13 が 14、U14 が 2、U15 が 13、U16 が 2 で、合計 82 です。

- 完了の判定: 次のコマンドの出力が、分類 3 として理由のコメントを直前の行に付けた行だけであること。各単位の `bin_test` が、`-X warn_default_encoding -W error::EncodingWarning` 付きで成功すること。

```bash
git grep -n --recurse-submodules -E "errors\s*=\s*['\"](replace|ignore|backslashreplace|surrogateescape)" -- '*.py' \
  | grep -v node_modules || true
```

- 単位ごとの検証のコマンド (Linux。リポジトリ ルートで実行):

```bash
# 変更したテストを個別に実行する (test_*.py)
python3 -X warn_default_encoding -W error::EncodingWarning -m unittest <変更した test_*.py>
# 変更した *_selftest.py は直接実行する
python3 -X warn_default_encoding -W error::EncodingWarning <変更した *_selftest.py>
# サブモジュールの bin_test の全体 (make を呼ぶテストを含むため、ロックを取る)
flock "${TMPDIR:-/tmp}/c-modernization-kit-make.lock" make bin-test BIN_TEST_ARGS=<サブモジュールのパス>
```

- U15 は、`app/general/bin_test/test_check_c_doxygen_marker.py` と `test_run_bin_tests_python.py` が成功することと、`python3 app/general/bin/check-nbsp.py` と `python3 app/general/bin/check_c_doxygen_marker.py` の結果が変更の前後で同じであることを確かめます。
- Windows の検証: U11 と U12 は、Windows で動くスクリプト (テストの実行と結果の生成) を含むため、Windows 側のセッションで `make bin-test` の該当部分と、テスト ディレクトリ 1 つ (日本語のテスト名を含む `socketTest` 以外の小さなディレクトリ) の `make test` を実行し、結果の Markdown が文字化けしないことを確かめます。U13 から U16 は CI の Windows の `bin-test` で確かめます。
- コミット: サブモジュールごとに 1 つ。

### U18 テストの実行の省略の判定

- 対象: `framework/testfw/bin_internal/exec_test_c_cpp.sh` (`compute_test_signature` は 162 行目から、`test.stamp` との比較は 729 行目から 745 行目、成功時の書き込みは 916 行目から 924 行目)、署名の計算を共有する新しいスクリプト (`framework/testfw/bin_internal/compute_test_signature.sh`)、makefw のテストの実行ファイルのリンクの規則 (`framework/makefw/makefiles/makesrc_c_cpp.mk` の `$(OUTPUT_DIR)/$(TARGET)` の規則。GCC は 388 行目から、MSVC は 412 行目から)、testfw の `bin_test` (新規の `test_build_input_signature.py`)、`framework/makefw/docs/build-configurations.md`。
- 仕様:
    - 入力の署名の計算 (現在の `compute_test_signature` の内容) を、単独で呼び出せるスクリプト `compute_test_signature.sh` へ切り出し、ビルドとテストの両方から使います。`exec_test_c_cpp.sh` の `compute_test_signature` は、このスクリプトを呼ぶだけにします。切り出しの前後で、同じテスト ディレクトリの署名の内容が変わらないこと (実行ファイルのハッシュを加える前の時点) を確かめます。
    - テスト ディレクトリのビルドは、コンパイルを始める前に入力の署名を計算します。テストの実行ファイルのリンクに成功した後、その署名を `obj/` の記録ファイル `build_input.signature` (ビルド時の入力の署名) に書きます。リンクに失敗した場合は、記録を削除します。
    - makefw は testfw のスクリプトの位置を、既存の変数 `TESTFW_HOME` (`__each_app_template.mk` の 21 行目で定義) で参照します。記録は、テストのディレクトリ (`makesrc_c_cpp.mk` の 23 行目の既存の判定と同じく、`CURDIR` に `/test/` を含むディレクトリ) の実行ファイルのリンクだけで作ります。`prod/` のビルドでは作りません。
    - 新しいスクリプトは `bin_internal/` の直下の `.sh` のため、`list_signature_scripts.sh` の列挙 (直下の `*.py` と `*.sh` のすべて) に自動で含まれます。`list_signature_scripts.sh` は変えません。
    - `make test` は、テストの実行の前に、現在の入力の署名とビルド時の入力の署名を比べます。異なる場合、または記録がない場合は、そのテスト ディレクトリのオブジェクトと実行ファイルを削除して作り直してから、テストを実行します。作り直したことを `INFO:` の行で出力します。
    - `test.stamp` の署名に、テストの実行ファイルの内容のハッシュを加えます。
    - `make -n` では、記録ファイルの作成と削除を行いません。
- 完了の判定:
    - testfw の `bin_test` の `test_build_input_signature.py` で、次の 2 つの場面を一時的なワークスペースで再現し、成功すること。一時的なワークスペースの作り方は、既存の `framework/testfw/bin_test/test_path_spaces.py` にならいます。
        1. ソースの内容を変えて更新時刻を実行ファイルより古くした場合に、`make test` が作り直して新しいテストを実行すること。
        2. 実行ファイルを作り直した後の `make test` が、実行を省略しないこと。
    - 既存の makefw と testfw の `bin_test` が成功すること (`flock ... make bin-test BIN_TEST_ARGS=framework/makefw` と `BIN_TEST_ARGS=framework/testfw`)。
    - Linux で、`framework/testfw/test/src/mockSystemdTest` で `make test` を 2 回実行し、2 回目が `INFO: Skipping test (dependencies are unchanged and clean)` を出力して省略されること (省略の判定が壊れていないこと)。
    - Windows 側のセッションで、同じ 2 回の実行と、上記の場面 2 を確かめること。
- 文書: `framework/makefw/docs/build-configurations.md` の `test.stamp` の説明 (72 行目から) に、ビルド時の入力の署名と、実行ファイルを署名に含めることを記載します。
- コミット: testfw と makefw に各 1 つ。

> [!NOTE]
> testfw と makefw のスクリプトと make ファイルは、すべての app の `build` と `test` の署名の入力です。U18 を統合した後の最初の `make` と `make test` は、すべての app で省略されずに実行されます。

### U19 から U36 のテスト ファイルの単位

各単位は、共通の規則の「着手前の確認」「clang-format の適用」「整形とタグの補完のコミットの順序」「タグの補完の規則」「テストのソースを変更した後の検証」に従います。各単位の手順は次のとおりです。

1. 着手前の確認を行い、「単位ごとのテスト ファイルの対象」のコマンドで対象のファイルと件数を列挙して記録します。
2. clang-format の差分があるファイルに `clang-format -i` を適用し、整形だけの状態を主エージェントへ報告します。
3. 主エージェントの整形のコミットの後に、ファイルごとに `text_style_jp.py --mode cpp --dry-run` の指摘を読み、指摘の行にタグを補完します。指摘が 0 件になるまで繰り返します。
4. fixture が TearDown のサブ手順を定義しているファイルでは、各テストの閉じ括弧の直後に TearDown の参照があることを確かめ、ないテストへ加えます。
5. `clang-format -i` を再び適用し、「テストのソースを変更した後の検証」の表の検証を行います。
6. 変更したファイル、補完した件数、検証の結果を主エージェントへ報告します。

単位ごとの追加の事項は次のとおりです。

- U19: testfw のコミットは、U12 と U18 のコミットの後に作ります (同じサブモジュールのため)。編集は先に進めて構いません。
- U20 (`socketTest.cc`。6,937 行、86 件のテスト):
    - タグの指摘は 26 件のテストに 449 件あります (`test-comment-assertion-check` 271 件、`test-comment-expect-call-check` 81 件、`test-comment-expect-call-step` 84 件、`test-comment-pre-assert-phase` 12 件、`test-comment-function-paren` 1 件)。TearDown の参照 (`// [サブ手順参照 名前=socketTest.TearDown]`。サブ手順の定義は 246 行目) があるテストは 63 件で、23 件にありません。不足のあるテストをすべて補完します。
    - Windows 専用の節 (`#if defined(PLATFORM_WINDOWS)` の 2086 行目から 4349 行目) のテストは Linux ではコンパイルされないため、Windows 側のセッションで `app/cplat/test/src/libcplatTest/net/socketTest` の `make` と `make test` を実行し、Windows のエビデンスで確認件数を確かめます。Linux 専用の節 (6286 行目から 6756 行目) は Linux のエビデンスで確かめます。
    - `watch_attach_cleans_up_each_event_creation_failure` (2160 行目) のループの確認は、3 段階の回数を記載します。
- U25 (clock): 時刻型の移行後のテスト (`localTimeTest.cc` 22 件、`monotonicTimeTest.cc` 6 件、`utcTimeTest.cc` 5 件) が対象です。
- U27: サブモジュールごと (cjson、openssl、sqlite、lua、zlib) にコミットを分けます。外部由来の配布物 (`prod/` の外部のソース) は変更しません。対象はテストの `.cc` だけです (`app/cjson/test/src/cmd/cjsonTest/cjsonJsoncTest.cc`、`app/cjson/test/src/libcjsonTest/mockCjsonTest/mockCjsonTest.cc`、`app/openssl/test/src/mockOpensslTest/mockOpensslTest.cc`、`app/sqlite/test/src/libsqlite3Test/mockSqlite3Test/mockSqlite3Test.cc`、`app/lua/test/src/libluaTest/mockLuaTest/mockLuaTest.cc`、`app/zlib/test/src/libzlibTest/mockZlibTest/mockZlibTest.cc`)。
- U28: 親リポジトリの app です。対象は `app/service-sample/test/src/cmd/service-sampleTest/service-sampleTest.cc`、`app/string-catalog-sample/test/src/cmd/sampleFilterShareClockTest/sampleFilterShareClockTest.cc`、`app/string-catalog-sample/test/src/cmd/string-catalog-filter-sampleTest/string-catalog-filter-sampleTest.cc`、`app/struct-meta/test/src/` の `structMetaIndexFailureTest`、`structMetaPrintTest`、`structMetaSampleIoTest` の各 `.cc` です。
- U31 (porter の integration): 次の「U31 の詳細」に従います。
- U32 から U35: 同じ porter のサブモジュールのため、コミットは単位ごとに分けますが、統合 (push) はまとめて行えます。
- U36: 「対象が重なる別の案件」の条件を満たしてから着手します。対象は `app/process-orchestration-sample/test/src/integration/orchestrationE2ETest/orchestrationE2ETest.cc` (28 件)、`test/src/libprocess_orchestrationTest/ipcTransportTest/ipcTransportLinuxTest.cc` (1 件)、`test/src/libprocess_orchestrationTest/ipcUnitTest/ipcUnitTest.cc` (60 件) です。別の案件がファイルを移動または分割している場合は、着手時の列挙の結果を対象にします。

### U31 の詳細

対象は `app/porter/test/src/integration` の 5 本です。

Table: U31 の対象のファイル

| ファイル | タグの指摘 | clang-format の差分の行数 | 作業 |
| --- | --- | --- | --- |
| `certificateTest/certificateTest.cc` (733 行) | 5 | 186 | スイートごとのファイルへの分割、タグの補完 |
| `configFileLoadTest/configFileLoadTest.cc` | 8 | 84 | タグの補完 |
| `porterCancelFailureTest/porterCancelFailureTest.cc` | 46 | 134 | フェーズのコメントとタグの補完 |
| `porterSendRecvTest/handleConcurrencyTest.cc` | 21 | 6 | タグの補完 |
| `porterSendRecvTest/nonblockingStopIntegrationTest.cc` | 28 | 9 | フェーズのコメントとタグの補完 |

`certificateTest.cc` の分割は、整形のコミットの後に、次のとおり行います。行番号は整形の前 (2026-12-01) の値です。

Table: certificateTest.cc の分割

| 新しいファイル (`certificateTest/` の中) | スイート名 | 移す内容 (現在の行) |
| --- | --- | --- |
| `certificateTest.cc` | `certificateTest` (`TEST_P`。変更なし) | fixture の `class certificateTest` (171 行目)、`TEST_P(certificateTest, sends_data_after_mutual_authentication)` (174 行目)、`INSTANTIATE_TEST_SUITE_P(transports_and_trust, certificateTest, ...)` (214 行目) |
| `certificateRejectionTest.cc` | `certificateRejectionTest` (現在は `certificate_rejection_test`) | `rejects_untrusted_authority` (217 行目) |
| `certificateOpenTest.cc` | `certificateOpenTest` (現在は `certificate_open_test`) | `validates_credentials_and_oneway_source_port` (246 行目)、`retains_credentials_without_configuration_pointers` (316 行目) |
| `certificateGroupTest.cc` | `certificateGroupTest` (現在は `certificate_group_test`) | `isolates_receiver_authentication_failure` (351 行目)、`retries_handshake_until_group_key_is_available` (479 行目) |
| `certificatePacketTest.cc` | `certificatePacketTest` (現在は `certificate_packet_test`) | `extern "C"` で囲んだ `thread_recv_validate.h` のインクルード (394 行目から 397 行目)、`preserves_state_before_authentication` (400 行目)、`pre_shared_key_rejects_certificate_control_packets` (455 行目)、`monitor_list_sealed_with_group_key_is_verified_and_wrong_key_is_rejected` (518 行目) |
| `certificateStopTest.cc` | `certificateStopTest` (現在は `TEST(certificateTest, ...)`) | `tcp_stop_during_certificate_exchange_completes_quickly` (702 行目) |
| `certificate_test_support.h`、`certificate_test_support.cc` | なし (テスト補助) | 無名の名前空間 (31 行目から 169 行目) の型、変数、関数 |

- 共通の補助の切り出し:
    - `certificate_test_support.h` に、型 (`certificate_case`、`service_handle`、`certificate_configuration`) の定義と、関数 (`PrintTo`、`certificate_cases`、`receive_data`、`global_configuration`、`send_until_delivered`) と変数 (`delivered`、`connected_peer`) の宣言を置きます。変数は `extern` で宣言します。名前空間は付けず、現在の名前のまま使えるようにします。
    - `certificate_test_support.cc` に、関数と変数の定義を置きます。構造体のメンバー関数 (`certificate_configuration` のコンストラクター、`service_handle` のデストラクター) は、ヘッダーに `inline` で残します。
    - 補助の内容 (処理、値、時刻の設定に使う `porter_test_init_service_time_settings()`、`porter_test_time_setting_ms()`、`porter_test_init_global_time_settings()` の呼び出し) は変えません。
    - ヘッダーは、現在のファイルの先頭のインクルード (1 行目から 29 行目) のうち、補助が必要とするものを取り込みます。各テスト ファイルは、現在と同じ順でインクルードを並べ、`certificate_test_support.h` をその後に取り込みます。`certificate_configuration` は `__FILE__` から証明書のディレクトリを求めるため、ヘッダーとテスト ファイルは同じディレクトリ (`certificateTest/`) に置きます。
    - 同じディレクトリに複数の `.cc` を置く構成と、テスト補助の `.h` と `.cc` を置く構成は、既存の `porterSendRecvTest/` と `tcpServerPreforkTest/` (`prefork_probe.h`、`prefork_probe.cc`) と同じです。`makefile` と `makepart.mk` は変えません。
- 分割の検証:
    - 分割の前に、`certificateTest/bin/` のテストの実行ファイルで `--gtest_list_tests` を実行し、出力を保存します (実行ファイルがない場合は、先に `flock ... make -C app/porter/test/src/integration/certificateTest` を実行します)。
    - 分割の後に同じ出力を取り、テストの総数が同じであること、テスト名 (スイート名を除く) の集合が同じであること、スイート名が上の表のとおりであることを確かめます。
    - 古いスイート名 (`certificate_rejection_test`、`certificate_open_test`、`certificate_group_test`、`certificate_packet_test`) を参照する箇所は、`certificateTest.cc` のほかにありません (2026-12-01 に `git grep` で確認)。着手時に同じ確認をやり直します。

```bash
git grep -n --recurse-submodules -E 'certificate_(rejection|open|group|packet)_test' -- . ':!app/general/docs/prompts'
```

- `nonblockingStopIntegrationTest.cc` と `porterCancelFailureTest.cc` は、フェーズのコメント (`// Arrange` から `// Assert`) とタグを補完します。
- 検証する テスト ディレクトリは `certificateTest`、`configFileLoadTest`、`porterCancelFailureTest`、`porterSendRecvTest` の 4 つです。

### U40 対策元の残課題一覧の記録

- 対象: 対策元の 7 つの残課題一覧。2026-12-01 の時点で、対象の 11 件のうち makefw の BL-002 は移管を記録済み (「次フェーズへ転記」) で、ほかの 10 件の状態は「未着手」です。
- 内容: 各課題の状態と「継続作業での経緯と対処」を、対策の結果 (コミット、検証の結果) で更新します。followup3 の BL-003 と followup4 の BL-002 は「対策済み」にし、対策したコミット (makefw 5cc57da、5a72b0c) と設計の文書を記録します。consumable の BL-006 の経緯に、作成の時点の前提 (Linux と共通の部分はタグ済み) が成り立たなかったことと、ファイル全体を補完したことを記録します。makefw の BL-002 は、状態を「次フェーズへ転記」とし、移管先 (makefw の案件 `261201-makefw-test-src-copy-regeneration`。全体管理文書は `framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md`) と、この案件で再現の確認と対策を行っていないことを記録します。対策の内容と結果は、移管先の案件が記録します。
- 時期: 対策元の残課題一覧の「検討中」と「対応中」の記録は、この最終仕様の承認の後、作業の着手の前に行います。makefw の BL-002 の移管の記録は実施済みのため、最終の確認 (移管先のパスと状態の記載) だけを行います。
- 検証: 変更した残課題一覧ごとに `text_style_jp.py --dry-run` を実行し、指摘があれば `--in-place` で整形します。

## 統合の順序

1. 段階 1 と段階 2 の単位を、サブモジュールごとに統合します。U04 は、段階 4 以降の完了の判定に使うため、最初に統合します。
2. 段階 3 の U18 は、Windows 側のセッションの検証の後に統合します。
3. 段階 4 と段階 5 のテスト ファイルの単位を、サブモジュールごとに統合します。
4. 段階 6 (U36) は、着手の条件を満たした時点で着手します。ほかの単位をすべて終えた時点で条件を満たさない場合は、主エージェントがユーザーに扱い (残課題への記録など) を確認します。
5. 統合ごとに、親リポジトリのサブモジュールの参照を更新し、CI (`build-and-test-linux`、`build-and-test-windows`、`warnings-summary`) の成功と、警告のまとめ (`linux-*-warns` と `windows-warns` の成果物、注釈) を確かめます。`warnings-summary` は警告があっても成功するため、成果物の内容を毎回確かめます。

## 受入条件

1. 第一者のテスト ファイルで、`python3 app/general/bin/check_test_comments.py` の結果が 0 件であること (後回しの単位がある場合は、そのファイルを除く)。
2. 変更したテスト ファイルが、clang-format 23.1.1 で整形済みであること (`clang-format --dry-run --Werror` が成功)。
3. 変更したテスト ディレクトリの Linux の `make` と `make test` が成功し、内容のある `.warn` がないこと。
4. `certificateTest.cc` の分割の前後で、テストの総数とテスト名が変わらないこと。
5. `90_local-katakana.json` の重複がなく、辞書の重複を検出するテストが成功すること。
6. 引用の中の `CodeBlock:` と `Figure:` が、Pandoc と MkDocs で同じ構造のキャプションになり、双方のテストが成功すること。
7. 第一者の Python の `errors=` の指定 (`replace`、`ignore`、`backslashreplace`、`surrogateescape`) が、理由のコメントを付けた分類 3 の箇所だけであること。
8. makefw の BL-002 が、対策元の残課題一覧とこの案件の残課題一覧に、移管先 (makefw の案件 `261201-makefw-test-src-copy-regeneration`) とともに記録されていること。この案件が、複製の規則 (`generate_cp_src_rule`、`_MAKEFW_FORCED_COPY_TARGETS`) を変更していないこと。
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
| `framework/docsfw/docs/codeblock-caption.md` | 引用の中でも `CodeBlock:` と `Figure:` を使えること |
| `framework/makefw/docs/build-configurations.md` | テスト ディレクトリの省略の判定が、ビルド時の入力の署名と実行ファイルの内容を使うこと (U18) |
| `errors=` の分類 3 の箇所のコメント | デコードの失敗を許す理由 |
