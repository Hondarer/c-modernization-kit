<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-02 06:12:00 JST
最終更新エージェント: claude code (Opus 5.5。統括 c-modernization-kit-c6 (session_01KJc53RXB6vnzTceeSeQ6NU) から起動したサブエージェント)
稼働 OS: Linux (WSL)
上流文書: `261130-consumable-backlog-items-phase2-overview.md` (全体管理文書)、`261130-consumable-backlog-items-phase2-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261130 消化可能な残課題 第 2 期 簡易 ADR

ファイル名: `261130-consumable-backlog-items-phase2-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-案件の開始と対象の-11-件) | 案件の開始と対象の 11 件 | 2026-11-30 | 初期依頼 (2026-11-30 対話) |
| [LADR-002](#ladr-002-推奨案の選定の方針) | 推奨案の選定の方針 | 2026-11-30 | 初期依頼 (2026-11-30 対話) |
| [LADR-003](#ladr-003-対策済みの課題の扱い) | 対策済みの課題の扱い | 2026-12-01 | 初期依頼 (2026-11-30 対話)、[Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) |
| [LADR-004](#ladr-004-テストのタグの補完範囲) | テストのタグの補完範囲 | 2026-11-30 | [Q-001](261130-consumable-backlog-items-phase2-discussion.md#q-001-sockettest-のタグの補完範囲)、[Q-002](261130-consumable-backlog-items-phase2-discussion.md#q-002-対象の-4-ファイル以外のテストの指摘の扱い) |
| [LADR-005](#ladr-005-テスト-ファイルへの-clang-format-の適用) | テスト ファイルへの clang-format の適用 | 2026-11-30 | [Q-003](261130-consumable-backlog-items-phase2-discussion.md#q-003-変更するテスト-ファイルへの-clang-format-の適用)、[Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) |
| [LADR-006](#ladr-006-カタカナ辞書の重複の削除と検出) | カタカナ辞書の重複の削除と検出 | 2026-11-30 | [Q-004](261130-consumable-backlog-items-phase2-discussion.md#q-004-カタカナ辞書の重複の検出方法) |
| [LADR-007](#ladr-007-引用の中のキャプションの-mkdocs-の変換) | 引用の中のキャプションの MkDocs の変換 | 2026-11-30 | [Q-005](261130-consumable-backlog-items-phase2-discussion.md#q-005-mkdocs-の引用の中の-figure-の変換方式) |
| [LADR-008](#ladr-008-errors-によるデコード-エラーの隠蔽の解消) | errors= によるデコード エラーの隠蔽の解消 | 2026-11-30 | [Q-006](261130-consumable-backlog-items-phase2-discussion.md#q-006-errorsreplace-の解消の範囲) |
| [LADR-009](#ladr-009-windows-の引き込みのコピーの作り直し) | Windows の引き込みのコピーの作り直し | 2026-12-01 | [Q-007](261130-consumable-backlog-items-phase2-discussion.md#q-007-windows-の引き込みのコピーの作り直しの方式)、[Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) |
| [LADR-010](#ladr-010-テストの実行の省略の判定) | テストの実行の省略の判定 | 2026-11-30 | [Q-008](261130-consumable-backlog-items-phase2-discussion.md#q-008-テストの実行の省略の判定の直し方) |
| [LADR-011](#ladr-011-assert-の検証コマンド) | assert の検証コマンド | 2026-11-30 | [Q-009](261130-consumable-backlog-items-phase2-discussion.md#q-009-assert-の検証コマンドの直し方) |
| [LADR-012](#ladr-012-windows-での検証の方法) | Windows での検証の方法 | 2026-11-30 | [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法) |
| [LADR-013](#ladr-013-テストのタグの不足を検出する任意実行の検査) | テストのタグの不足を検出する任意実行の検査 | 2026-11-30 | [Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) |
| [LADR-014](#ladr-014-dodefault-だけを渡す-expect_call-の書き換え) | DoDefault() だけを渡す EXPECT_CALL の書き換え | 2026-12-02 | [Q-015](261130-consumable-backlog-items-phase2-discussion.md#q-015-dodefault-だけを渡す-expect_call-の書き換え) |
| [LADR-015](#ladr-015-ci-外のチェックで見つかった-clang-format-の違反の解消) | CI 外のチェックで見つかった clang-format の違反の解消 | 2026-12-03 | 統括の指示 (2026-12-03 対話) |

## LADR-001 案件の開始と対象の 11 件

決定者: Tetsuo Honda (主エージェントを経由した指示)  
最終更新日: 2026-11-30

### 背景と課題

過去の案件の残課題一覧に残る、規模の小さい残課題を消化する継続案件を始めます。前回の同種の案件 `261125-consumable-backlog-items` に続く 2 回目です。対象と、この段階で行う作業の範囲を決める必要がありました。

### 得られた事実

- 対象の 11 件は、7 つの残課題一覧に分かれています。いずれも `docs/prompts/past/` にあり、状態は「未着手」です (2026-11-30 の作業ツリー)。
- 作業ツリーでは、別のセッションが cplat、porter、process-orchestration-sample、service-sample などを変更していることがあります。

### 決定

- 案件名を `261130-consumable-backlog-items-phase2` とし、文書を `app/general/docs/prompts/current/` に置きます。
- 対象は次の 3 群 11 件です。
    - 群 1 (テストのエビデンスのタグの補完): `261125-consumable-backlog-items-backlog.md` の BL-006、BL-008、BL-009
    - 群 2 (framework などの小さな残課題): `261125-docsfw-table-caption-backlog-backlog.md` の BL-001、BL-002、`261125-makefw-backlog-backlog.md` の BL-001、BL-002、`261128-cjson-patch-marker-backlog.md` の BL-001
    - 群 3 (make test の省略の判定の誤り): `261022-test-assert-comment-followup3-backlog.md` の BL-003、`261024-test-assert-comment-followup4-backlog.md` の BL-002、`261123-porter-remaining-backlog-phase2-backlog.md` の BL-014
- この段階では、全体管理文書、検討用 Markdown、簡易 ADR、残課題一覧の新規作成だけを行います。ソース、テスト、make ファイル、past の文書 (対策元の残課題一覧への「着手」の記録を含む)、ほかの案件の文書は変更しません。必要な対策元への記録は、全体管理文書に列挙して報告します。
- この段階では、Git の書き込み操作と make の実行を行いません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 18:15 | 初期依頼 (対話。主エージェントを経由) | 3 群 11 件を対象に、検討段階の文書だけを作成 | Git の書き込み操作、make の実行、past の文書の変更をしない。サブエージェントを起動しない | 新規に決定 |

## LADR-002 推奨案の選定の方針

決定者: Tetsuo Honda (主エージェントを経由した指示)  
最終更新日: 2026-11-30

### 背景と課題

質問ごとの推奨案を選ぶときに、互換性の維持と正しい最終形のどちらを優先するかなど、判断の基準を決める必要がありました。

### 得られた事実

- このリポジトリは、製造の初期の段階にあります (初期依頼の記載)。

### 決定

- 推奨案は、互換性の維持よりも正しい最終形を優先して選びます。保守的な先送りを推奨しません。
- 回避策より根本原因の対策を推奨します。
- docsfw の対策は、Pandoc の発行と MkDocs の発行を対称に扱います。
- 自明な事項 (すでに対策済みの課題を閉じる、など) は質問にせず、前提として記載します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 18:15 | 初期依頼 (対話。主エージェントを経由) | 推奨の方針を指定 | 質問はユーザーの判断が本当に要るものに絞る | 新規に決定 |

## LADR-003 対策済みの課題の扱い

決定者: Tetsuo Honda (主エージェントを経由した指示)  
最終更新日: 2026-12-01

### 背景と課題

古い残課題一覧の「未着手」の課題は、後の案件で対策済みのまま、記載が更新されていないことがあります。対象の 11 件について、現在のコードで残っているかを確かめ、対策済みの課題の扱いを決める必要がありました。

### 得られた事実

- `261022-test-assert-comment-followup3-backlog.md` の BL-003 は、makefw 5cc57da (2026-10-24) の `collect_testfw_signature_files` (`framework/makefw/bin_internal/resolve_app_deps.sh` の 944 行目から 976 行目) で対策されています。
- `261024-test-assert-comment-followup4-backlog.md` の BL-002 は、makefw 5a72b0c (2026-10-24) の `collect_makefw_signature_files` (同じファイルの 924 行目から 942 行目) と、`framework/testfw/bin_internal/exec_test_c_cpp.sh` の 206 行目から 216 行目で対策されています。
- 2 件とも、対策元の残課題一覧の状態は「未着手」のままです。

### 決定

- 対策済みの 2 件は、質問にせず閉じます。作業の段階で、対策元の残課題一覧の状態を「対策済み」にし、対策したコミットと設計の文書を経緯に記録します。
- 残る 9 件のうち、makefw の BL-002 を除く 8 件 (一部が対策済みの docsfw の BL-002 を含む) を、この案件で対策します。
- makefw の BL-002 は、makefw の案件へ移管します ([LADR-009](#ladr-009-windows-の引き込みのコピーの作り直し))。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 18:15 | 初期依頼 (対話。主エージェントを経由) | 対策済みの課題は質問にせず前提として記載 | 古い一覧の「未着手」は、後の案件で対策済みのまま更新されていないことがある | 新規に決定 |
| 2026-12-01 19:01 | [Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) | A: BL-002 の対策を makefw の案件へ移し、U17 を取りやめる | なし | この案件で対策する件数を「残る 9 件」から「makefw の BL-002 を除く 8 件」へ変更 |

## LADR-004 テストのタグの補完範囲

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

群 1 の 3 件 (BL-006、BL-008、BL-009) は、個別の案件で触ったファイルで見つかったタグの不足です。補完を残課題一覧の記載の範囲に限るか、同じ種類の不足があるファイル全体に広げるかを決める必要がありました。

### 得られた事実

- `text_style_jp.py --mode cpp --dry-run` は、`socketTest.cc` の 26 件のテストに 449 件の指摘を出し、TearDown の参照のないテストは 23 件ある (重複を除き 28 件。2026-11-30)。
- `app/*/test/` と `framework/testfw/test/` の Git 管理下の `.cc` 1,181 本のうち、121 本に `test-comment-*` の指摘が 3,817 件ある。群 1 の 4 ファイル (546 件) を除くと 117 本、3,271 件。

### 決定

- `socketTest.cc` はファイル全体 (28 件のテスト) を補完し、指摘を 0 件にします。
- 群 1 の 4 ファイルに加え、指摘のあるすべての第一者のテスト ファイル (合計 121 本) を補完し、`text_style_jp.py --mode cpp --dry-run` の `test-comment-*` の指摘を 0 件にします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-001](261130-consumable-backlog-items-phase2-discussion.md#q-001-sockettest-のタグの補完範囲) | A: ファイル全体を対象にする | なし | 新規に決定 |
| 2026-11-30 19:42 | [Q-002](261130-consumable-backlog-items-phase2-discussion.md#q-002-対象の-4-ファイル以外のテストの指摘の扱い) | A: 指摘のあるすべての第一者のテスト ファイルを補完する (推奨は B) | なし | 決定を補足 (範囲を 121 本へ拡大) |

## LADR-005 テスト ファイルへの clang-format の適用

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

C/C++ の書式は `.clang-format` の出力を正とする規範があり、タグを補完するテスト ファイルは clang-format の出力と差分があります。補完の機会に整形するかを決める必要がありました。

### 得られた事実

- clang-format 23.1.1 の出力との差分は、`socketTest.cc` 709 行、`certificateTest.cc` 186 行、`porterCancelFailureTest.cc` 134 行、`nonblockingStopIntegrationTest.cc` 9 行 (2026-11-30)。
- 広げた 117 本のうち 92 本に差分があり、合計 11,996 行 (2026-11-30)。

### 決定

タグを補完する 121 本のテスト ファイル (群 1 の 4 本と、広げた 117 本) のすべてに clang-format を適用します。整形はタグの補完と別のコミットにします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-003](261130-consumable-backlog-items-phase2-discussion.md#q-003-変更するテスト-ファイルへの-clang-format-の適用) | A: 4 本すべてに適用し、整形は別のコミット | なし | 新規に決定 |
| 2026-11-30 19:56 | [Q-011](261130-consumable-backlog-items-phase2-discussion.md#q-011-広げたテスト-ファイルへの-clang-format-の適用) | A: 117 本にも適用し、整形は別のコミット | なし | 決定を変更 (適用の対象を 4 本から 121 本へ拡大) |

## LADR-006 カタカナ辞書の重複の削除と検出

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

`90_local-katakana.json` の `no_space` に同じ語が 2 回ずつ登録されています (docsfw の BL-001)。削除に加え、再発を防ぐ検出を加えるかを決める必要がありました。

### 得られた事実

- 重複は `90_local-katakana.json` の `no_space` の `サブフォルダー` と `マッチング` だけで、`load_dictionaries()` は語を集合に入れるため動作に影響しない (docsfw 953f961)。
- Microsoft の原本 (JAPANESE.tbx) から `tbx_to_dict.py` が生成する `10_microsoft.json` には、`no_space` と `add_space` の両方にある語が 69 語ある。単独語と複合語を別に集める生成の方法から生じ、読み込みでは同じ辞書の中で `add_space` が勝つ。手作業の辞書 (`20_adverb-kana.json`、`30_testfw-keywords.json`、`90_local-katakana.json`) にはない (2026-12-02、docsfw b18ad8d)。

### 決定

重複を削除し、リポジトリの辞書の各分類に重複がないことを確かめるテストを `framework/docsfw/bin_test/` に加えます。  
同じ辞書の中で `no_space` と `add_space` の両方に同じ語があることを禁じる検査は、手作業で管理する辞書だけを対象にします。Microsoft の原本から生成される辞書 (`10_microsoft.json` など) は修正しません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-004](261130-consumable-backlog-items-phase2-discussion.md#q-004-カタカナ辞書の重複の検出方法) | A: 削除し、bin_test でテストする | なし | 新規に決定 |
| 2026-12-02 06:05 | [Q-014](261130-consumable-backlog-items-phase2-discussion.md#q-014-生成された辞書の-no_space-と-add_space-の両方にある語) | A: 分類をまたぐ重複の検査は手作業の辞書だけに求める | 「Q-014 について、microsoft の原本から生成される辞書は修正してはならず、「両方への重複を禁じる検査は、手作業で管理する辞書だけを対象にする。」とします。」 | 分類をまたぐ検査の対象を手作業の辞書に限定し、生成された辞書を修正しないことを追加 |

## LADR-007 引用の中のキャプションの MkDocs の変換

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

ブロック引用の中の `CodeBlock:` と `Figure:` は、Pandoc ではキャプションになり、MkDocs では生の記法のまま表示されます (docsfw の BL-002)。MkDocs で対称にする方式を決める必要がありました。

### 得られた事実

- Pandoc の `codeblock-caption-line.lua` は引用の中でも 3 種のキャプションを変換する (pandoc 3.11 で確認)。
- `stage_livedocs.py` の `convert_captions()` は引用の中の `CodeBlock:` と `Figure:` を変換しない (docstring に明記)。
- Python-Markdown 3.11.3 の `md_in_html` は、引用の中の `<figure markdown="1">` を処理しない (scratchpad で確認)。

### 決定

- 引用の中の `CodeBlock:` は、引用の外と同じ `.docsfw-caption` の段落にします。
- 引用の中の `Figure:` は、`convert_captions()` で印のクラスを付けた段落にし、MkDocs の HTML の後処理で直前の図の要素と合わせて `<figure>` と `<figcaption>` に組み替えます。
- 引用の外の `md_in_html` の方式は変えません。
- Pandoc と MkDocs の双方に、引用の中のキャプションの対称性を確かめるテストを加えます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-005](261130-consumable-backlog-items-phase2-discussion.md#q-005-mkdocs-の引用の中の-figure-の変換方式) | B: 引用の中だけ HTML の後処理で包む | なし | 新規に決定 |

## LADR-008 errors= によるデコード エラーの隠蔽の解消

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

`errors="replace"` などでデコード エラーを隠す指定は、Python の文字コード指定規範に反します (makefw の BL-001)。解消の範囲を決める必要がありました。

### 得られた事実

- 第一者の Python の 34 ファイル 78 か所に `errors=` の指定がある。内訳は makefw の bin_test 17、bin_internal 4、testfw 30、docsfw 14、doxyfw 2、app/general 9、app/cjson と app/porter 2 (2026-11-30)。
- makefw はコンパイラの出力を `$(ICONV)` で UTF-8 へ変換してから出力する。
- 2026-12-01 の時点では 82 か所である。`app/general/bin/check_c_doxygen_marker.py` (Doxygen マーカーの案件で追加) の 4 か所が増え、app/general は 13 か所になった (親リポジトリ d9201f97)。

### 決定

リポジトリ全体の第一者の Python の `errors=` の指定を、指定を外すもの、バイト列で受けて仕様に合う文字コードで個別にデコードするもの、検査上の理由で残すもの (理由をコメントに記載) に分類して直します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-006](261130-consumable-backlog-items-phase2-discussion.md#q-006-errorsreplace-の解消の範囲) | A: リポジトリ全体 | なし | 新規に決定 |

## LADR-009 Windows の引き込みのコピーの作り直し

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

Windows で inject ファイルやフィルター ファイルを削除しても、古いコピーが使われ続ける可能性があります (makefw の BL-002)。確認と対策の方式を決める必要がありました。その後、makefw の別の案件が同じ規則を作り直すことが分かり、どの案件で対策するかを決める必要が生じました。

### 得られた事実

- `generate_cp_src_rule` の前提条件は、存在する inject とフィルターのファイルを `$(wildcard ...)` で列挙するだけで、`_MAKEFW_FORCED_COPY_TARGETS` は Linux だけで計算する (makefw 432f29a)。
- 2026-12-01 に始まった makefw の案件 `261201-makefw-test-src-copy-regeneration` の簡易 ADR の LADR-001 は、同じ `generate_cp_src_rule` を「一時ファイルに生成してから既存の複製と比較し、異なる場合に置き換える」形へ作り直すと決めている。
- makefw の案件の対象 (`makesrc_c_cpp.mk` と `makelibsrc_c_cpp.mk` の `generate_cp_src_rule`、`_collect_srcs.mk` の `_MAKEFW_FORCED_COPY_TARGETS`) は、この案件の最終仕様で U17 としていた単位の対象と同じである (`framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md` の作業 WBS 1.1)。
- makefw の案件の検討用 Markdown (2026-12-01 18:52:56 に保存。回答の記録と検証は未了) には、Q-001 (複製を作り直すかの判定方式) に C (その他) と補足「日付とサイズの不一致を判定する。」(判定の完全さより速度を優先する旨の記載を含む) が、Q-004 に A (`_MAKEFW_FORCED_COPY_TARGETS` とその検出処理を削除する) が記入されている。判定方式は makefw の案件で確定する。
- この案件は、Windows での再現の確認を行っていない。makefw のサブモジュールは 432f29a のままである。

### 決定

makefw の BL-002 の対策を、makefw の案件 `261201-makefw-test-src-copy-regeneration` へ移します。この案件では、Windows での再現の確認と、コピー時の構成を記録する方式の対策 (最終仕様で U17 としていた単位) を行いません。

BL-002 の対策と Windows での確認 (inject ファイルとフィルター ファイルの削除の後に複製が置き換わること) は、makefw の案件の受入条件と局所テストで扱います。この案件は、対策元の残課題一覧 (`framework/makefw/docs/prompts/past/261125-makefw-backlog-backlog.md`) の BL-002 と、この案件の残課題一覧に、移管を記録します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-007](261130-consumable-backlog-items-phase2-discussion.md#q-007-windows-の引き込みのコピーの作り直しの方式) | A: 再現の確認後、構成を記録する方式 | なし | 新規に決定 |
| 2026-12-01 19:01 | [Q-013](261130-consumable-backlog-items-phase2-discussion.md#q-013-makefw-の-bl-002-を対策する案件) | A: BL-002 の対策を makefw の案件 (`261201-makefw-test-src-copy-regeneration`) へ移し、この案件の U17 を取りやめる | なし | 「再現の確認後、構成を記録する方式で直す」から「makefw の案件へ移管し、この案件では対策しない」へ変更 |

## LADR-010 テストの実行の省略の判定

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

テストの実行ファイルが古いまま `make test` が実行を省略し、古い結果のまま成功と報告することがあります (porter の BL-014)。直し方を決める必要がありました。

### 得られた事実

- `exec_test_c_cpp.sh` の `compute_test_signature` は入力の内容だけを署名にし、テストの実行ファイルを含めない。署名はテストの実行の直前に計算し、成功時に `test.stamp` へ書く (testfw 5778b41)。

### 決定

テストの実行ファイルのビルド時に、コンパイルの前に計算した入力の署名を記録します。`make test` は、現在の入力の署名と記録を比べ、異なれば作り直してから実行します。あわせて、実行ファイルの内容を `test.stamp` の署名に加えます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-008](261130-consumable-backlog-items-phase2-discussion.md#q-008-テストの実行の省略の判定の直し方) | A: ビルド時の入力の署名を記録して比べ、実行ファイルも署名に加える | なし | 新規に決定 |

## LADR-011 assert の検証コマンド

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

コーディング規範の assert の検証コマンドが、`static_assert` のための `<assert.h>` も検出します (cjson の BL-001)。直し方を決める必要がありました。

### 得られた事実

- 規範のコマンドの結果は 83 件で、すべて `#include <assert.h>` の行。`assert(` の使用は 0 件で、83 ファイルはすべて `static_assert` を使う (2026-11-30)。

### 決定

検証を 2 つのコマンドにします。1 つは `assert(` の使用を検出し、もう 1 つは `<assert.h>` を取り込むのに `static_assert` を使わないファイルを一覧します。どちらも 0 件で合格とします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-009](261130-consumable-backlog-items-phase2-discussion.md#q-009-assert-の検証コマンドの直し方) | B: 2 つのコマンド | なし | 新規に決定 |

## LADR-012 Windows での検証の方法

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

Windows でしか確かめられない変更 (Windows 専用のテストのエビデンス、makefw の Windows の引き込み、Windows の Python のテスト、省略の判定) の検証方法を決める必要がありました。

### 得られた事実

- CI の `build-and-test-windows` は毎回スタンプのない状態からビルドするため、差分ビルドと省略の判定を確かめられない。

### 決定

Windows 側のセッションへ、読み取りと作業ツリーの中のビルドとテストに限った検証を依頼します。CI の `build-and-test-windows` の成功もあわせて確かめます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:42 | [Q-010](261130-consumable-backlog-items-phase2-discussion.md#q-010-windows-での検証の方法) | A: Windows 側のセッションへ依頼し、CI も確かめる | なし | 新規に決定 |

## LADR-013 テストのタグの不足を検出する任意実行の検査

決定者: Tetsuo Honda  
最終更新日: 2026-11-30

### 背景と課題

第一者のテストのタグの不足 (3,817 件) は、検査がないまま個別の案件の追加で積み重なりました。補完して 0 件にした後に、再び不足が入ることを防ぐ検査を加えるか、加える場合にどう実行するかを決める必要がありました。

### 得られた事実

- `.github/workflows/ci.yml` は、テストのソースに `text_style_jp.py` を実行していない。
- `text_style_jp.py --mode cpp --check` は、`test-comment-*` の指摘があっても終了コード 0 を返す (`certificateTest.cc` で確認)。
- 既存の点検の `app/general/bin/check_c_topdown.py` は、`make` と CI に組み込まず、任意の時点で実行する (`app/general/docs/coding-guideline.md` の 617 行目と 618 行目)。

### 決定

`test-comment-*` の指摘があれば失敗する検査を加えます。検査は CI と make には組み込まず、任意の時点で手動で実行します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-11-30 19:56 | [Q-012](261130-consumable-backlog-items-phase2-discussion.md#q-012-テストのタグの不足の再発を防ぐ検査) | C: その他 | 指摘があれば失敗する検査を加えますが、CI で毎回実施すると時間がかかるため任意実行とします。 | 新規に決定 |

## LADR-014 DoDefault() だけを渡す EXPECT_CALL の書き換え

決定者: Tetsuo Honda  
最終更新日: 2026-12-02

### 背景と課題

タグの補完は、最終仕様の規則によりコメントだけを変えます。`DoDefault()` だけを渡す `EXPECT_CALL` の指摘 (`test-comment-expect-call-default-action`) は、コメントの追加では解消しません。

### 得られた事実

- [テスト フェーズ](../../../../../framework/testfw/docs/about-test-phase.md) の「動作を注入しない呼び出しの期待」は、`DoDefault()` だけを渡す `EXPECT_CALL` を `.Times(n)` で書くと定め、回数の期待と同じ意味であると記載している。
- 段階 4 で、cplat の `symLoaderInitTest.cc`、`syncAdditionalFailureTest.cc`、`consoleWriteDiagTest.cc`、`trace_etw_sessionTest.cc`、`traceFileCoverageTest.cc` に該当がある (2026-12-02)。

### 決定

`.WillOnce(DoDefault())` を `.Times(1)` へ、`.WillRepeatedly(DoDefault())` を `.Times(AnyNumber())` へ置き換えます。この置き換えだけを、タグの補完でのコメント以外の変更として認めます。`DoDefault()` と別の動作を組み合わせる `EXPECT_CALL` は書き換えません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-02 06:10 | [Q-015](261130-consumable-backlog-items-phase2-discussion.md#q-015-dodefault-だけを渡す-expect_call-の書き換え) | A: 規範どおり書き換える | 「consumable-phase2 の q-015 は A でよい」 | 新規に決定 |

## LADR-015 CI 外のチェックで見つかった clang-format の違反の解消

決定者: Tetsuo Honda (統括の主セッションを経由した指示)。細部の扱いは、この案件の作業者が判断した  
最終更新日: 2026-12-03

### 背景と課題

統括が Windows 側に CI 外のチェックを origin/main で実行させたところ、第一者の C/C++ 2,195 本のうち 184 本が `clang-format --dry-run --Werror` に合格しませんでした (2026-12-03)。多くは、段階 4 と段階 5 で整形の後にタグを補完した際に、行末のタグのコメントの揃えが崩れたものです。

### 得られた事実

- 対象 (`app/*/(prod|test)/` と `framework/testfw/` の C/C++。`framework/testfw/gtest/` を除く) のうち、`*_overrides.h` (cjson、lua、sqlite、zlib の 4 本) は、各 mock の `makelocal.mk` から testfw の `generate_shared_lib_mock_overrides.py` が生成する。
- `*_api_table.h` は生成物ではなく、手で保守する X マクロの表で、1 行に 1 つの API を並べている。生成器は、表の行をマクロ名の正規表現で読み、コメントを無視する。
- cplat の `mock_cplat.h`、`mock_cplat.cc`、`exportTest.cc` と、testfw の `mock_windows.h`、`mock_windows.cc` には、別の案件 (account-session) の未コミットの変更がある。
- タグの検査は、`EXPECT_*`、`ASSERT_*`、`ON_CALL` のタグを同じ文の中か行末に置くことを求める。それ以外の文のタグは、文の直前の独立した行に置いてもよい。
- 行末のタグのために 120 桁を超えると、clang-format は文の側を引数の途中で折り返す。

### 決定

- origin/main の一時 worktree で、違反のあるファイルに clang-format を適用します。テスト ファイルだけを対象とする最終仕様の範囲を超え、mock、テストの補助、製品のソース (porter の 2 本、zlib のサンプル) も含めます。
- 確認のマクロを含まない文は、120 桁を超えるものと、複数行に折り返された文の行末のタグを、文の直前の行へ移します。確認のマクロを含む文のタグは移さず、折り返しの改善は残課題 BL-004 とします。
- `*_api_table.h` は、`/* clang-format off */` と `/* clang-format on */` で表の部分を囲み、表の形を保ちます。
- 生成物の `*_overrides.h` は対象外とします。API 表を変えた後に作り直しても内容が変わらないことを確かめます。
- 別の案件の未コミットの変更と重なる 5 本は対象外とし、持ち主のコミットで整形します。
- 整形の前後で、コメント、空白、マクロの行継続、隣り合う文字列リテラルの連結を除いたコードが同じであること、タグの検査の指摘が増えないことを確かめます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-03 02:00 頃 | 統括の指示 | 対処の依頼 | 段階 4 の「整形」の受入条件に関わるため、この案件で対処する。生成物は除外して根拠を記録する。折り返しの読みやすさを目視し、タグの検査が 0 件のままかを確かめる | 新規に決定 |
