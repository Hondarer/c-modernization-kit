# 261211 公開ヘッダーの Doxygen 総棚卸し 不備の一覧 (override-sample)

## 対象のファイル

Table: 対象のファイルと突き合わせの結果

| ファイル | 突き合わせの結果 |
| --- | --- |
| `prod/include/base.h` | 不備なし |
| `prod/include/base/base_const.h` | 不備なし |
| `prod/include/base/base_export.h` | 不備なし |
| `prod/include/base/base_spec.h` | 不備 4 件 (内容の食い違い 4 件。うち要確認 4 件) |
| `prod/include/override.h` | 不備なし |
| `prod/include/override/override_export.h` | 不備なし |
| `prod/include/override/override_spec.h` | 不備 1 件 (内容の食い違い 1 件。うち要確認 1 件) |

`make doxy` を実行しました。`doxy_public.warn` と `doxy_internal.warn` は作られず、警告は 0 件でした。

実装が `base_console_output` を呼び、標準出力へ文字列を出す関数が複数あります。宣言のスレッド セーフの記述は、この app 共通の言い回し「同じ共有状態へアクセスする API」を使っています。共有状態が何かを宣言から読み取れないため、下の表で関数ごとに具体化する案を示します。

## 不備

Table: override-sample の不備

| ファイルと行 | 要素 | 種別 | 内容 | 修正案 |
| --- | --- | --- | --- | --- |
| `prod/include/base/base_spec.h:51-68` | 関数 `base_calc` | 内容の食い違い (要確認) | (1) 実装は、既定の加算でも差し替え実装への移譲でも、標準出力へ 1 行出力します (`prod/libsrc/base/base_calc.c:40`、`50`)。宣言に出力の記述がありません。(2) 移譲先が複数ある場合は先頭の 1 件だけを呼びます (`base_calc.c:33-52`)。(3) スレッド セーフの「同じ共有状態」が何を指すか読み取れません。共有状態は、libbase が保持する差し替え実装の表 (`pfo_base_calc`) です。 | 詳細説明の末尾に次を追加します。<br>`既定の実装と差し替え実装への移譲のどちらでも、処理の内容を標準出力へ 1 行出力します。\n` <br>`差し替え実装が複数定義されている場合は、先頭の 1 件だけを呼びます。` <br>`@par スレッド セーフ` の 2 行目を次に変更します。<br>`本関数と base_sym_loader_info()、base_sym_loader_shutdown() の呼び出しを、呼び出し側で直列化してください。` |
| `prod/include/base/base_spec.h:70-88` | 関数 `base_console_output` | 内容の食い違い (要確認) | (1) `format` に NULL を渡した場合の契約がありません。実装は `vprintf` へそのまま渡すため、NULL は渡せません (`prod/libsrc/base/console_output.c:24`)。(2) 実装は共有状態を持たず、標準出力への書き込みだけを行います。「スレッド セーフではありません」と、「同じ共有状態へアクセスする API」の記述は実装より厳しく、共有状態も特定できません。 | `@param[in]      format printf 互換の書式文字列。NULL を渡してはなりません。` に変更します。<br>`@par スレッド セーフ` を次に変更します。<br>`本関数は条件付きスレッド セーフです。\n` <br>`ほかのスレッドも標準出力へ書き込む場合、出力の順序は呼び出しごとに前後します。\n` <br>`書式文字列が参照する引数は、呼び出し側で保護してください。` |
| `prod/include/base/base_spec.h:90-99` | 関数 `base_sym_loader_info` | 内容の食い違い (要確認) | `@brief` が述べる配列の内容の前に、`- configpath: <パス>` の 1 行を標準出力へ出します (`prod/libsrc/base/sym_loader_libbase.c:64`)。宣言に記載がありません。また、「同じ共有状態」を特定できません。 | `@brief` の後に次を追加します。<br>`配列の内容の前に、設定ファイルのパスを `- configpath: <パス>` の形式で出力します。` <br>`@par スレッド セーフ` の 2 行目を `本関数と base_calc()、base_sym_loader_shutdown() の呼び出しを、呼び出し側で直列化してください。` に変更します。 |
| `prod/include/base/base_spec.h:101-113` | 関数 `base_sym_loader_shutdown` | 内容の食い違い (要確認) | 「同一エントリを使用する処理と並行して呼び出さないでください」の「同一エントリ」は、`base_calc` が参照する差し替え実装の表のエントリを指します (`prod/libsrc/base/libbase_lifecycle.c:115-125`)。宣言からは読み取れません。 | `@par スレッド セーフ` の 2 行目を次に変更します。<br>`base_calc() と base_sym_loader_info() が参照する差し替え実装の表を解放するため、これらと並行して呼び出さないでください。` |
| `prod/include/override/override_spec.h:40-65` | 関数 `override_calc` | 内容の食い違い (要確認) | 実装は共有状態を持たず、標準出力へ 1 行出力して積を計算します (`prod/libsrc/override/override_calc.c:22-33`)。宣言に出力の記述がなく、「同じ共有状態」も特定できません。呼び出し元は `base_calc` が呼ぶため、スレッド セーフの条件は `base_calc` に従います。 | 詳細説明の末尾に `処理の内容を標準出力へ 1 行出力します。` を追加します。<br>`@par スレッド セーフ` を次に変更します。<br>`本関数は共有状態を持ちません。\n` <br>`base_calc() から呼ばれる場合は、base_calc() のスレッド セーフの条件に従ってください。` |
