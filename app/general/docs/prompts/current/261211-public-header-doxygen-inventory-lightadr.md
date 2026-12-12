<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-12 15:28:16 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261211-public-header-doxygen-inventory-overview.md` (全体管理文書)、`261211-public-header-doxygen-inventory-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261211 公開ヘッダーの Doxygen 総棚卸し 簡易 ADR

ファイル名: `261211-public-header-doxygen-inventory-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-コメントの作業の実施主体) | コメントの作業の実施主体 | 2026-12-12 | 対話での指示 (2026-12-11)、Q-004、Q-005、Q-009 から Q-012、Q-024 |
| [LADR-002](#ladr-002-棚卸しと修正の範囲) | 棚卸しと修正の範囲 | 2026-12-11 | Q-001 |
| [LADR-003](#ladr-003-cjson-の対象のヘッダー) | cjson の対象のヘッダー | 2026-12-11 | Q-002 |
| [LADR-004](#ladr-004-必須とする記述) | 必須とする記述 | 2026-12-11 | Q-003 |
| [LADR-005](#ladr-005-スレッド-セーフの記述と内容の正しさの確認) | スレッド セーフの記述と内容の正しさの確認 | 2026-12-11 | Q-004、Q-005 |
| [LADR-006](#ladr-006-機械的な検出の恒久化) | 機械的な検出の恒久化 | 2026-12-11 | Q-006 |
| [LADR-007](#ladr-007-規範への明文化) | 規範への明文化 | 2026-12-11 | Q-007 |
| [LADR-008](#ladr-008-生成されるヘッダーの扱い) | 生成されるヘッダーの扱い | 2026-12-11 | Q-008 |
| [LADR-009](#ladr-009-利用の枠が尽きた場合の扱いと進捗の管理) | 利用の枠が尽きた場合の扱いと進捗の管理 | 2026-12-11 | Q-013 |
| [LADR-010](#ladr-010-doxygen-の設定がない-app-の扱い) | Doxygen の設定がない app の扱い | 2026-12-11 | Q-014 |
| [LADR-011](#ladr-011-突き合わせの要確認の点の扱い) | 突き合わせの要確認の点の扱い | 2026-12-12 | Q-015 から Q-023、Q-025 から Q-042 |
| [LADR-012](#ladr-012-結果コードの判定の統一の扱い) | 結果コードの判定の統一の扱い | 2026-12-12 | Q-044 から Q-059 |

## LADR-001 コメントの作業の実施主体

決定者: Tetsuo Honda (対話での指示と、検討用 Markdown での回答)  
最終更新日: 2026-12-12

### 背景と課題

推進計画 (261211-remaining-backlog-plan) では、各案件の調査と実装を kiro-cli に委ねる体制としています。この案件は、ソースのコメント (Doxygen コメント) が対象です。

### 得られた事実

- ユーザーは、2026-12-11 の対話で「コメントなので実施主体は agy がいいと思っている」と指示しました。
- agy の CLI は `/home/user/.local/bin/agy` にあり、`--print` による非対話の実行と、`--model`、`--effort` の指定ができます。

### 決定

この案件で、Doxygen コメントの点検と作成・修正の実施主体は agy とします。まとめ役 (WSL の Claude Code) は記録の管理、委譲の指示の作成、結果の確認を担います。着手前の調査 (読み取りのみ) は、指示の前に依頼済みの kiro-cli の結果を使います。agy は `--dangerously-skip-permissions` で起動し、制約は指示の文面で守らせます。モデルは `gemini-4-neon-medium` とし、内容の判断を伴わない形式だけの作業 (既存の説明からの `@param` の方向の補完、書式の統一、警告に従った修正など) には `gemini-4-hydrogen-high` を使います。2026-12-12 以降の残りの作業 (段階 1 の残り、段階 2 の読み込みと突き合わせ、段階 4 の規範の文書、実装の修正とテストの追加) も agy (`gemini-4-neon-medium`) が担い、判断できない箇所は Claude Code の Fable が確かめます (それまでの段階 2 は kiro-cli が実施済み)。 cplat の実装の修正とテストの追加は、kiro-cli (`claude-opus-5.5`) が担います。段階 3 のコメントの書き込みは agy が担います。読み込みと突き合わせでは、対象の宣言、食い違いの内容、直すべき記述の案の一覧を出すだけでファイルは変えず、コメントの書き込みはすべて agy が行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 08:51 | 対話での指示 | 選択肢なし (依頼に含まれる指示) | コメントなので実施主体は agy がいいと思っている | 新規に決定 |
| 2026-12-11 10:23 | [Q-009](261211-public-header-doxygen-inventory-discussion.md#q-009-agy-の権限の指定) | A: `--dangerously-skip-permissions` で動かし、制約は指示の文面で守らせる | なし | 権限の扱いを追記 |
| 2026-12-11 10:23 | [Q-010](261211-public-header-doxygen-inventory-discussion.md#q-010-agy-のモデル) | B: Gemini 4 のモデルを使う | gemini-4-neon-medium (軽微な作業は gemini-4-hydrogen-high) を利用してください。 | モデルを追記 (軽微な作業の範囲は Q-012 で確認) |
| 2026-12-11 10:23 | [Q-004](261211-public-header-doxygen-inventory-discussion.md#q-004-スレッド-セーフの記述の扱い)、[Q-005](261211-public-header-doxygen-inventory-discussion.md#q-005-内容の正しさの確かめ方) | A (両方) | 読み込みは kiro-cli の Opus、または Claude の Fable にて行うこと。/ kiro-cli の sonnet を中心に、不明であれば kiro-cli の opus、Claude の Fable で突き合わせる。 | 読み込みと突き合わせの担当を追記 (書き込みとの分担は Q-011 で確認) |
| 2026-12-11 10:46 | [Q-011](261211-public-header-doxygen-inventory-discussion.md#q-011-実装の読み込みとコメントの書き込みの分担) | A: 読み込みと突き合わせの担当は一覧と修正案を出すだけにし、コメントの書き込みはすべて agy が行う | なし | 分担を確定 |
| 2026-12-11 10:46 | [Q-012](261211-public-header-doxygen-inventory-discussion.md#q-012-軽微な作業の範囲) | A: 内容の判断を伴わない形式だけの作業を軽微とし、`gemini-4-hydrogen-high` を使う | なし | モデルの使い分けを確定 |
| 2026-12-12 07:47 | [Q-024](261211-public-header-doxygen-inventory-discussion.md#q-024-コメントの書き込みの担当) と対話での指示 (2026-12-12) | B: 段階 3 の書き込みは agy のまま。対話で「こちらは agy を利用して進めて」 | なし | codex を優先する全体の指示の例外として、残りの委譲の作業をすべて agy に |
| 2026-12-12 10:16 | 対話での指示 | 最終仕様の再承認と担当の指定 | 2 件とも承認。作業は kiro-cli に | cplat の実装の修正の担当を kiro-cli に変更 |
| 2026-12-12 10:20 | [Q-060](261211-public-header-doxygen-inventory-discussion.md#q-060-段階-3-の書き込みの担当) | A: 段階 3 の書き込みは agy のままにする | agy の残量が若干少ないが、文章系は agy が向いている。 | 段階 3 の担当を確定 |

## LADR-002 棚卸しと修正の範囲

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

ご依頼は公開ヘッダーの Doxygen コメントの総棚卸しです。一覧の作成で終えるか、修正まで行うかを決める必要がありました。

### 得られた事実

- 一時ディレクトリで `EXTRACT_ALL = NO` などに変えて Doxygen を実行した試行で、第一者管理の 10 個の app の公開ヘッダー 128 件から警告が 117 件出ました。うち 60 件は、マクロで修飾した `void` の関数の戻り値の誤検出とみられます。

### 決定

棚卸しの後、見つかった不備の修正まで、この案件で行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-001](261211-public-header-doxygen-inventory-discussion.md#q-001-修正まで含めるか) | A: 棚卸しの後、見つかった不備の修正まで、この案件で行う | なし | 新規に決定 |

## LADR-003 cjson の対象のヘッダー

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

cjson の公開ヘッダーには、外部由来の展開物と、自分たちで書いたヘッダーが混在しています。

### 得られた事実

- `cJSON.h` と `cJSON_Utils.h` は cJSON 1.7.19 を展開してパッチを当てた生成物で、Git で管理していません。`cJSON_Integer.h`、`cJSON_JSONC.h`、`cJSON_PatchCheck.h` は Git で管理する第一者のヘッダーです。

### 決定

cjson は `cJSON_Integer.h`、`cJSON_JSONC.h`、`cJSON_PatchCheck.h` の 3 件だけを対象にします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-002](261211-public-header-doxygen-inventory-discussion.md#q-002-cjson-の対象のヘッダー) | A: 自分たちで書いた 3 件だけを対象にする | なし | 新規に決定 |

## LADR-004 必須とする記述

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

要素ごとに何を必須とするかが、規範に明記されていません。

### 得られた事実

- `doxygen-comment-guideline.md` 90 行の `@param` の規則は、Doxygen を付ける場合の条件付きです。構造体のメンバーと列挙子の後置コメントは `cheatsheet.md` に例があるだけです。

### 決定

ファイル (`@file` と `@brief`)、関数、マクロ、型、typedef、構造体のメンバー、列挙子のすべてに説明を必須とします。関数は、`@brief`、全引数の `@param` と方向、`void` 以外の戻り値の説明 (`@return` または `@retval`) を必須とします。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-003](261211-public-header-doxygen-inventory-discussion.md#q-003-必須とする記述の範囲) | A: すべての要素に説明を必須とし、関数は全引数の `@param` と方向、`void` 以外の戻り値の説明を必須とする | なし | 新規に決定 |

## LADR-005 スレッド セーフの記述と内容の正しさの確認

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

規範は新規または変更する公開関数に `@par スレッド セーフ` を求め、既存 API への一括の適用は機能の変更と別の変更で行うとしています。また、説明の内容が実装と合っているかの確認の範囲を決める必要がありました。

### 得られた事実

- 公開関数は約 800 (cplat 約 720) あります。過去の案件 261130-doxygen-marker-followup では、173 関数の突き合わせで 4 件の食い違いが見つかりました。

### 決定

全公開関数の `@par スレッド セーフ` を点検し、欠落は実装を読んで補います。この修正は、ほかの修正とは別のコミットにします。全公開関数について、宣言の説明と実装を突き合わせます。読み込みと突き合わせの担当は LADR-001 に記載します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-004](261211-public-header-doxygen-inventory-discussion.md#q-004-スレッド-セーフの記述の扱い) | A: 点検の対象に含め、欠落は実装を読んで補う (別のコミット) | 読み込みは kiro-cli の Opus、または Claude の Fable にて行うこと。 | 新規に決定 |
| 2026-12-11 10:23 | [Q-005](261211-public-header-doxygen-inventory-discussion.md#q-005-内容の正しさの確かめ方) | A: 全公開関数について、宣言の説明と実装を突き合わせる | kiro-cli の sonnet を中心に、不明であれば kiro-cli の opus、Claude の Fable で突き合わせる。 | 突き合わせの範囲を追記 |

## LADR-006 機械的な検出の恒久化

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

`framework/doxyfw/Doxyfile` が `EXTRACT_ALL = YES` のため、説明のないメンバーがあっても `make doxy` は警告を出しません。

### 得られた事実

- `Doxyfile` の 540 行が `EXTRACT_ALL = YES` で、893 から 896 行と 917 から 920 行のコメントは、このとき `WARN_IF_UNDOCUMENTED` と `WARN_NO_PARAMDOC` が働かないとしています。

### 決定

公開ヘッダーの説明の欠落を検出する仕組みを恒久的に作り、`make doxy` の警告と CI に組み込みます。doxyfw の変更を含みます。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-006](261211-public-header-doxygen-inventory-discussion.md#q-006-機械的な検出の恒久化) | A: 検出の仕組みを恒久的に作り、`make doxy` の警告と CI に組み込む | なし | 新規に決定 |

## LADR-007 規範への明文化

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

必須の記述を規範に書かないと、今後のコメントに同じ基準が伝わりません。

### 得られた事実

- 要素ごとの必須の記述は、`app/general/docs/doxygen-comment-guideline.md` にも `coding-guideline.md` にも明記されていません。

### 決定

LADR-004 の必須の記述を、`app/general/docs/doxygen-comment-guideline.md` に明記します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-007](261211-public-header-doxygen-inventory-discussion.md#q-007-必須の記述の規範への明文化) | A: `doxygen-comment-guideline.md` に要素ごとの必須の記述を明記する | なし | 新規に決定 |

## LADR-008 生成されるヘッダーの扱い

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

生成されるヘッダーは直接直せず、生成元を直す必要があります。

### 得られた事実

- string-catalog-sample の `samplecatalog_messages.h` と `samplecatalog_trace.h` は、ビルドが生成し、Git で管理していません。cplat の `trace_file.h` は生成物ではありません。

### 決定

生成器が出力するコメントを同じ基準で点検し、不備は生成元を直します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:23 | [Q-008](261211-public-header-doxygen-inventory-discussion.md#q-008-生成されるヘッダーの扱い) | A: 生成器が出力するコメントを同じ基準で点検し、不備は生成元を直す | なし | 新規に決定 |

## LADR-009 利用の枠が尽きた場合の扱いと進捗の管理

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

agy の Gemini の利用の枠には週と 5 時間ごとの上限があり、全公開ヘッダーの書き込みの途中で尽きるおそれがあります。

### 得られた事実

- `agy usage` の表示 (2026-12-11 10 時台) では、Gemini の週の枠の残りは 28% で、回復は 2026-12-12T23:32:36Z です。
- ユーザーは、agy の週の枠の回復を 3 日後と述べています。

### 決定

枠が尽きた場合は、agy による書き込みを止めて枠の回復を待ち、その間も kiro-cli と Fable による読み込みと突き合わせを進めます。日程を改めて再開できるよう、進捗をヘッダーのファイル単位で管理します。枠が尽きた時点で `agy usage` を確認し、再開の日時を記録します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 10:46 | [Q-013](261211-public-header-doxygen-inventory-discussion.md#q-013-gemini-の枠が尽きた場合の扱い) | A: 書き込みを止めて枠の回復を待ち、その間は読み込みと突き合わせを進める | 枠が尽きた場合は、日程を改めて推進する可能性があるので、ファイル単位で進捗管理してください。(agy の週間リセットは 3 日後です。) | 新規に決定 |

## LADR-010 Doxygen の設定がない app の扱い

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-11

### 背景と課題

検出の仕組みは、各 app の `prod/Doxyfile.part.public` (または `prod/Doxyfile.part`) がある場合に動きます。cjson と subfolder-sample にはこのファイルがありません。

### 得られた事実

- makefw は `prod/Doxyfile.part` と `prod/Doxyfile.part.*` を走査して Doxygen を実行します (`framework/makefw/makefiles/__each_app_template.mk` 343 から 378 行)。
- cjson の第一者の 3 件は `@ref cjson_app_cJSON_Delete` を使っており、`cJSON.h` を対象から外すと参照を解決できません。

### 決定

cjson と subfolder-sample に `prod/Doxyfile.part.public` を新設し、ほかの app と同じく公開用の文書も生成します。cjson は `cJSON.h` と `cJSON_Utils.h` を除外し、`@ref cjson_app_cJSON_Delete` はバッククォートの表記に直します。`Doxyfile.part.public` の新設は kiro-cli が、コメントの表記の修正は agy が行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 11:32 | [Q-014](261211-public-header-doxygen-inventory-discussion.md#q-014-doxygen-の設定がない-app-の検出の扱い) | A: 両 app に `prod/Doxyfile.part.public` を新設し、公開用の文書も生成する | なし | 新規に決定 |

## LADR-011 突き合わせの要確認の点の扱い

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-12

### 背景と課題

段階 2 の突き合わせで、判定の基準だけでは決まらない点が見つかりました。

### 得られた事実

- doxyfw の共通の設定は `JAVADOC_AUTOBRIEF = YES` で、前置コメントの最初の文が自動で概要になり、`@brief` がなくても警告されません (`framework/doxyfw/Doxyfile` 218 行)。
- コーディング規範は、`[in]` を「関数は値を読むだけで、関数復帰後の中身は呼び出し元視点で変わらない」と定めています (`app/general/docs/coding-guideline.md` 4480 から 4518 行)。
- doxygen-sample の `README.md` は、`SAMPLE_STRUCT_NO_BRIEF` と `direction.h` の方向のタグを、比較のために意図して残すと明記しています。

### 決定

- 前置コメントには `@brief` を明示します。後置コメント (`/**< ... */`) は `@brief` なしでよいとします。この規則を `doxygen-comment-guideline.md` に加えます。
- process-orchestration-sample の `POS_EXPORT` と `POS_API` の各定義に、ほかの app の `*_export.h` と同じ書き方で説明を付けます。
- 実装の側の誤りもこの案件の中で直し、最終仕様を改版します。calc の `calcbase_add` と `calcbase_multiply` は、`calcbase_subtract` と同じく結果が `int` の範囲外になる場合を検出して `CALC_ERR_INVALID_ARGUMENT` を返します。`calcbase_divide` は、`INT_MIN / -1` を検出して `CALC_ERR_INVALID_ARGUMENT` を返します。struct-meta の `struct_meta_json_file_save` と `struct_meta_json_file_load` は、ファイルを開けない場合に `cplat_fopen` の詳細の結果コードをそのまま返します。porter の先読みの期限のリテラルは、既存のマクロに置き換えます (動作は変わりません)。
- 引数の指す内容を読み書きせず、アドレスを計算して返すだけの関数の引数は `[in]` とし、返したアドレスを通して書き換えてよいことを説明に書きます。
- doxygen-sample は、意図が書かれていない省略 (`direction_func` と `table.h` の関数の `@brief`、`merge.h` の `@file`) を書き足し、意図して残す省略は README に明記されたものだけとします。説明のない構造体のサンプル `SAMPLE_STRUCT_NO_BRIEF` は、ほかの app と同じく検出の警告を 0 件にそろえるため削除し、説明のない構造体でも Doxygen が概要の節を出すことは doxygen-sample の `README.md` に記載します。関数の `@par スレッド セーフ` は、実装のある 2 関数は実装に合わせ、宣言だけの関数は最小の文面で書き足します。
- `cplat_path_join_n` は、断片の境界で区切りとみなす文字を OS に合わせます (Linux は `/` だけ、Windows は `/` と `\`)。補う区切りは両 OS で `/` のままです。
- cplat の公開ヘッダーの突き合わせで見つかった実装の側の誤り 18 件のうち 17 件は、宣言 (と規範) に合わせて実装を直します。account_token の NULL の格納の時期、`cplat_result_to_string` の 4 個の結果コード、Linux の GAI の切り詰め、汎用の errno の変換、`cplat_local_time_get_nanosecond` の `const`、`add_days` の範囲の検査、`add_years` の検査の順序、Linux の `cplat_path_get_full` の `\` の扱い、`cplat_fopen_temp` の接頭辞の UTF-8 の扱いと空文字列、自動拡張のハッシュ テーブルの大きいキー (容量が固定のテーブルの振る舞いは変えない)、読み取り専用のマップのフラッシュ (何もせず `CPLAT_SKIPPED` を返し、宣言に注意を書く)、ソケットの不正な引数での出力の初期化と Winsock の初期化の戻り値、Linux の `cplat_session_token_from_id` の種別の検査、文字列カタログの `dest` の初期化、`GetVolumePathNameU` の不正な出力のバッファーです。
- IPC クライアントのペイロードの上限は、変えられるよう拡張します。拡張は新しい案件として推進計画に加え、この案件では今の 1 MiB の制約を `ipc.h` の宣言に正しく書きます。
- cplat の結果コードの判定の統一は、この案件では行わず新しい案件にします ([LADR-012](#ladr-012-結果コードの判定の統一の扱い))。この案件では、`CPLAT_SKIPPED` を返す関数の宣言に今の約束を正しく書きます。
- `cplat_fopen_temp` の `prefix` は、Linux でも UTF-8 の妥当性を検査し、不正な場合は Windows と同じく `CPLAT_ERR_INVALID_ENCODING` を返します。 検査は `crt/utf8.h` と `utf8.c` に加える両 OS 共通の C の関数で行い、Unicode の Table 3-7 に沿って実装します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-11 12:02 | [Q-015](261211-public-header-doxygen-inventory-discussion.md#q-015-前置コメントの-brief-の要否) | A: `@brief` を明示して書き足す | 後置は `/**< */` でよいが、前置は `@brief` と規範化する。 | 新規に決定 |
| 2026-12-11 12:02 | [Q-016](261211-public-header-doxygen-inventory-discussion.md#q-016-process-orchestration-sample-の公開マクロの説明) | A: ほかの app の `*_export.h` と同じ書き方で説明を付ける | なし | 新規に決定 |
| 2026-12-11 12:02 | [Q-017](261211-public-header-doxygen-inventory-discussion.md#q-017-実装側の誤りの可能性の扱い) | B: この案件の中で実装も直す (最終仕様を改版する) | なし | 新規に決定 (直し方は Q-021 から Q-023) |
| 2026-12-11 12:02 | [Q-018](261211-public-header-doxygen-inventory-discussion.md#q-018-アドレスを返すだけの引数の方向) | A: `[in]` にし、書き換えてよいことを説明に書く | 規範に従うと A であれば、A でよい。 | 規範を確かめ、新規に決定 |
| 2026-12-11 12:02 | [Q-019](261211-public-header-doxygen-inventory-discussion.md#q-019-doxygen-sample-の意図の不明な省略) | A: 3 点は書き足す | なし | 新規に決定 |
| 2026-12-11 12:02 | [Q-020](261211-public-header-doxygen-inventory-discussion.md#q-020-doxygen-sample-のスレッド-セーフの記述) | A: 実装のある 2 関数は実装に合わせ、ほかは最小の文面 | なし | 新規に決定 |
| 2026-12-12 07:28 | [Q-021](261211-public-header-doxygen-inventory-discussion.md#q-021-calc-の加算と乗算の範囲外の扱い) | A: 減算と同じく範囲外を検出して `CALC_ERR_INVALID_ARGUMENT` を返す | なし | calc の加算と乗算の直し方を追記 |
| 2026-12-12 07:28 | [Q-022](261211-public-header-doxygen-inventory-discussion.md#q-022-calc-の除算の範囲外の扱い) | A: `INT_MIN / -1` を検出して `CALC_ERR_INVALID_ARGUMENT` を返す | なし | calc の除算の直し方を追記 |
| 2026-12-12 07:28 | [Q-023](261211-public-header-doxygen-inventory-discussion.md#q-023-struct-meta-のファイルを開けない場合の結果コード) | A: `cplat_fopen` の詳細の結果コードをそのまま返す | なし | struct-meta の直し方を追記 |
| 2026-12-12 09:28 | [Q-025](261211-public-header-doxygen-inventory-discussion.md#q-025-account_token-の-token_out-の-null-初期化の時期) | A: Windows の NULL の格納を検証の後へ | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-026](261211-public-header-doxygen-inventory-discussion.md#q-026-cplat_result_to_string-の未登録の結果コード) | A: 4 個の結果コードを変換表に加える | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-027](261211-public-header-doxygen-inventory-discussion.md#q-027-cplat_error_message-の-linux-gai-ドメインの切り詰め) | A: Linux の GAI も切り詰めて成功を返す | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-028](261211-public-header-doxygen-inventory-discussion.md#q-028-汎用-errno-報告の-eagain-の変換先) | A: 汎用の errno の報告の変換をそろえる | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-029](261211-public-header-doxygen-inventory-discussion.md#q-029-cplat_local_time_get_nanosecond-の引数の-const-修飾) | A: 引数を `const cplat_local_time *` に変える | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-030](261211-public-header-doxygen-inventory-discussion.md#q-030-cplat_local_time_add_days-の乗算オーバーフロー検査) | A: 乗算の前に日数の範囲を検査する | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-031](261211-public-header-doxygen-inventory-discussion.md#q-031-cplat_local_time_add_years-の引数検証の順序) | A: NULL と妥当性の検査を範囲の検査より先にする | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-032](261211-public-header-doxygen-inventory-discussion.md#q-032-cplat_path_get_full-の-linux-におけるバックスラッシュの扱い) | A: Linux では `\` を通常の文字として扱う | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-033](261211-public-header-doxygen-inventory-discussion.md#q-033-cplat_fopen_temp-の-prefix-の文字コードと切り詰め) | A: Windows は UTF-8 の変換、Linux は文字の境界で 3 文字に切り詰める | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-034](261211-public-header-doxygen-inventory-discussion.md#q-034-cplat_fopen_temp-の-prefix-が空文字列のときの扱い) | A: 空文字列も既定の接頭辞を使う | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-035](261211-public-header-doxygen-inventory-discussion.md#q-035-自動拡張ハッシュ-テーブルの現在容量を超える可変長キーの扱い) | A: 自動拡張のテーブルでは大きいキーでも拡張する | 容量が固定されているハッシュ テーブルの機能に影響ないように慎重に拡張を行うこと。 | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-036](261211-public-header-doxygen-inventory-discussion.md#q-036-ipc-クライアントのペイロード上限の扱い) | A: クライアントの上限を変えられるよう拡張する (API の設計は追加で検討) | 現状は 1 MiB を超えるデータをプロセス間で受け渡せないという理解をした。それでは困るので拡張したい。 | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-037](261211-public-header-doxygen-inventory-discussion.md#q-037-読み取り専用マップに対する-cplat_mmap_flush-の扱い) | A: 読み取り専用のマップは何もせず成功を返す | CPLAT_OK よりも、正の値で何もしなかったという定数を返したほうがいいのでは? | 戻り値は Q-044 で確認 |
| 2026-12-12 09:28 | [Q-038](261211-public-header-doxygen-inventory-discussion.md#q-038-ソケット引数不正時の出力ポインターの初期化) | A: `sock` が不正でも出力を初期化する | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-039](261211-public-header-doxygen-inventory-discussion.md#q-039-windows-の-winsock-初期化失敗時の戻り値の扱い) | A: Winsock の初期化の戻り値をそのまま返す | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-040](261211-public-header-doxygen-inventory-discussion.md#q-040-cplat_session_token_from_id-の-linux-での-id-種別検査) | A: Linux にも `id->kind` の検査を加える | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-041](261211-public-header-doxygen-inventory-discussion.md#q-041-cplat_string_catalog_filter_slot_vformat-の引数不正時の-dest-初期化) | A: 引数が不正でも `dest` に空文字列を格納する | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:28 | [Q-042](261211-public-header-doxygen-inventory-discussion.md#q-042-getvolumepathnameu-の出力バッファー-null-またはサイズ-0-の扱い) | A: 出力のバッファーが NULL かサイズ 0 で失敗を返す | なし | cplat の実装の修正を追記 |
| 2026-12-12 09:49 | [Q-043](261211-public-header-doxygen-inventory-discussion.md#q-043-ipc-クライアントのペイロードの上限の拡張を行う場所) | A: 新しい案件にし、この案件では今の制約を宣言に書く | なし | IPC クライアントの上限の拡張の扱いを確定 |
| 2026-12-12 09:49 | [Q-044](261211-public-header-doxygen-inventory-discussion.md#q-044-読み取り専用のマップのフラッシュの戻り値) | A: `CPLAT_SKIPPED` を返し、宣言に注意を書く | cplat は 0 以上であれば異常ではない。`戻り変数 >= CPLAT_OK` とすれば問題ない。これを規範に盛り込み、利用箇所を統一すると良いと思う。詳細検討して追加 Q をください。 | フラッシュの戻り値を確定、判定の統一は追加の Q へ |
| 2026-12-12 14:42 | [Q-061](261211-public-header-doxygen-inventory-discussion.md#q-061-linux-で不正な-utf-8-の-prefix-を渡したときの扱い) (対話) | B: Linux でも検査し、不正なら `CPLAT_ERR_INVALID_ENCODING` を返す | なし | Linux の不正な UTF-8 の扱いを追記 |
| 2026-12-12 15:28 | [Q-062](261211-public-header-doxygen-inventory-discussion.md#q-062-linux-の-utf-8-の検査の置き場所) (対話) | A: `crt/utf8.h` と `utf8.c` に共通の検査の関数を加える | 最近の UTF-8 の検査のアルゴリズムの新発見を、活用できるなら活用してほしい | 検査の置き場所を追記。新しい手法はライセンスと MSVC の制約、入力の短さから今回は採用せず、残課題一覧の BL-004 に記録 |
| 2026-12-12 18:59 | [Q-063](261211-public-header-doxygen-inventory-discussion.md#q-063-cplat_path_join_n-が断片の境界で区切りとみなす文字) (対話) | A: 境界の判定を OS に合わせる | なし | `cplat_path_join_n` の境界の区切りの判定を追記 |
| 2026-12-12 18:53 | [Q-064](261211-public-header-doxygen-inventory-discussion.md#q-064-doxygen-sample-の意図した説明の省略に出る警告の扱い) (対話) | Y: その他 | 統一してのため、当該サンプルを削除してドキュメント言及のみにする | `SAMPLE_STRUCT_NO_BRIEF` を削除し、説明のない構造体の出力は README に記載することを追記 |

## LADR-012 結果コードの判定の統一の扱い

決定者: Tetsuo Honda (検討用 Markdown での回答)  
最終更新日: 2026-12-12

### 背景と課題

Q-044 の補足で、cplat の結果コードは 0 以上なら異常ではないとし、判定を `>= CPLAT_OK` (失敗は `< CPLAT_OK`) にそろえる規範と利用箇所の統一が求められました。

### 得られた事実

- `app/general/docs/coding-guideline.md` の 3370 行、`app/cplat/prod/include/cplat/base/result.h` の 10 から 20 行は、「成功は 0 のみ、非 0 はすべて未完遂」「判定は `!= *_OK` を正」「`< 0` も等価」と書いています。
- 製品コードの判定は、`!= CPLAT_OK` が全 app で 1521 件、`== CPLAT_OK` が 363 件で、`< CPLAT_OK` と `>= CPLAT_OK` は 0 件です (Fable の調査、2026-12-12)。
- `CPLAT_SKIPPED` を返す cplat の公開関数は 6 個です。struct-meta の `access.c` の 66 から 77 行などは、`== CPLAT_OK` のときだけ出力引数を使います。
- `sym_loader_resolve.c` の 174 行は、再読み込みで設定ファイルがない場合 (`CPLAT_SKIPPED`) を失敗と扱います。

### 決定

- 判定の統一は、この案件では行わず、新しい案件として推進計画に加えます。この案件では、`CPLAT_SKIPPED` を返す関数の宣言に、今の約束 (省略は正の値) を正しく書きます。
- 新しい案件の前提は次のとおりです。
    - 規範は、完遂 (0)、異常ではない省略 (正の値)、エラー (負の値) の 3 区分を明記し、失敗は `ret < *_OK` (名前との比較) だけで判定します。`!= *_OK` は禁止します。
    - `== *_OK` は、出力引数を使う場合と完遂を確かめる場合に限り、それ以外は `>= *_OK` にします。
    - 上位の規範は、判定の書き方と、各コンポーネントが戻り値の意味を正しく使うこと、正の範囲を成功の細分化として扱うコンポーネントがありうることを、cplat を名指しせずに書きます。正の値の定義は cplat の特化事項に置きます。
    - porter と calc を含む独自の結果コードも、負、0、正の意味を同じにする前提で、判定を `< *_OK` にそろえます。
    - 第一者管理のすべての app の製品コードとテストの補助コードを書き換えます。テストのアサーションは厳密な一致を正とし、`EXPECT_NE(CPLAT_OK, ...)` の 55 件はエラー コードとの一致か `EXPECT_LT` に直します。
    - `sym_loader` の再読み込みで設定ファイルがない場合の扱いは、呼び出し元が選べるようにします。選ぶ手段は新しい案件で設計します。
    - 数値リテラルの 0 との比較も同じ案件で直します。検査スクリプトを `app/general/bin/` に加え、編集の際に実行します。
    - 1 つの案件でまとめて行い、局所の `make` と `make test` に加えて、cplat の全体テストを Linux と Windows で行います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-12 09:49 | [Q-044](261211-public-header-doxygen-inventory-discussion.md#q-044-読み取り専用のマップのフラッシュの戻り値) | A: `CPLAT_SKIPPED` を返す | cplat は 0 以上であれば異常ではない。`戻り変数 >= CPLAT_OK` とすれば問題ない。これを規範に盛り込み、利用箇所を統一すると良いと思う。詳細検討して追加 Q をください。 | 追加の Q (Q-045 から Q-059) |
| 2026-12-12 10:07 | [Q-045](261211-public-header-doxygen-inventory-discussion.md#q-045-結果コードの判定の統一を行う場所) | A: 新しい案件にし、この案件では宣言に今の約束を正しく書く | なし | 新規に決定 |
| 2026-12-12 10:07 | [Q-046](261211-public-header-doxygen-inventory-discussion.md#q-046-規範の成功の定義の書き方) | A: 完遂、異常ではない省略、エラーの 3 区分を明記する | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-047](261211-public-header-doxygen-inventory-discussion.md#q-047-失敗の判定の書き方) | A: `ret < CPLAT_OK` だけを正とする | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-048](261211-public-header-doxygen-inventory-discussion.md#q-048-完遂の確認--cplat_ok-の扱い) | A: 出力引数を使う場合と完遂を確かめる場合に限って `== CPLAT_OK` | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-049](261211-public-header-doxygen-inventory-discussion.md#q-049-ret--cplat_ok-の禁止) | A: `!= CPLAT_OK` を禁止する | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-050](261211-public-header-doxygen-inventory-discussion.md#q-050-判定の規範を置く場所) | B: 上位の規範は判定の書き方、正の値の定義は cplat の特化事項 | 上位の規範には、関数戻り値の意味をそれぞれのコンポーネントで正しく利用すること、0 より小さい場合に失敗で、正の範囲を成功の細分化として扱うコンポーネントの存在を明示はするが、cplat を名指ししない。 | 決定に追加 |
| 2026-12-12 10:07 | [Q-051](261211-public-header-doxygen-inventory-discussion.md#q-051-独自の結果コードを持つ-app-の判定) | A: 独自の結果コードの判定もそろえる | porter, calc ともに戻り値範囲の規則を負、0、正で意味的に同じにする前提で、統一すべき。 | 決定に追加 |
| 2026-12-12 10:07 | [Q-052](261211-public-header-doxygen-inventory-discussion.md#q-052-判定を書き換える製品コードの範囲) | A: 全 app を書き換える | 次作業にはなるが、第一者管理のソース コードは完全に統一すべき。 | 決定に追加 |
| 2026-12-12 10:07 | [Q-053](261211-public-header-doxygen-inventory-discussion.md#q-053-テストのアサーションの扱い) | B: 厳密な一致を正とし、`EXPECT_NE(CPLAT_OK, ...)` の 55 件を直す | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-054](261211-public-header-doxygen-inventory-discussion.md#q-054-テストの補助コードの判定) | A: テストの補助コードも同じ規範 | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-055](261211-public-header-doxygen-inventory-discussion.md#q-055-シンボルの再読み込みで設定ファイルがない場合の扱い) | Y: その他 | 呼び出し元で挙動を選択できるようにすべき。 | 決定に追加 |
| 2026-12-12 10:07 | [Q-056](261211-public-header-doxygen-inventory-discussion.md#q-056-数値リテラルの-0-との比較の修正) | A: 同じ案件で直す | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-057](261211-public-header-doxygen-inventory-discussion.md#q-057-判定の書き方の機械的な検査) | A: 検査スクリプトを加え、編集の際に実行する | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-058](261211-public-header-doxygen-inventory-discussion.md#q-058-判定の統一の作業の分け方) | A: 1 つの案件でまとめて行う | なし | 決定に追加 |
| 2026-12-12 10:07 | [Q-059](261211-public-header-doxygen-inventory-discussion.md#q-059-判定の統一の検証の範囲) | B: 局所の確認に加え、cplat の全体テストを Linux と Windows で行う | なし | 決定に追加 |
