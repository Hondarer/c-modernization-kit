# 取り込んだ外部の部品の管理

リポジトリに取り込んだ外部の部品は、[external-components.toml](../external-components.toml) に一覧があります。  
一覧とファイルが合っていることを CI で照合し、新しい版と脆弱性を週 1 回調べて Issue で知らせます。

Table: 部品の種類ごとの管理方法

| 部品 | 管理方法 |
| --- | --- |
| 取り込んだライブラリ、文書の生成に同梱したスクリプト、GoogleTest、NuGet の部品 | この文書の一覧と、週 1 回の確認 |
| GitHub Actions の部品 | Dependabot が更新の PR を作る。[GitHub Actions](github-actions.md) を参照 |
| コンテナーと Windows の開発環境のツール、npm と PyPI の部品 | 開発環境の部品として別に管理する |

## 一覧の項目

1 つの部品を、1 つの `[[component]]` に書きます。

Table: 部品の項目

| 項目 | 内容 |
| --- | --- |
| `name`、`version` | 部品の名前と、取り込んでいる版 |
| `source` | 配布元のページ。Issue のリンクにも使う |
| `modified` | 独自の変更の記録がある場所。なければ空の文字列 |
| `used_by` | 使う app または framework。なければ空の配列 |
| `latest` | 最新版の調べ方 |
| `advisories` | 脆弱性の調べ方。`osv`、`openssl` の 1 つ以上 |
| `files` | 取り込んだファイル |
| `known` | 判断済みの脆弱性。なければ省略する |

Table: `latest` の書き方

| `kind` | 一緒に書く項目 | 調べる先 |
| --- | --- | --- |
| `git-tag` | `repository` (URL)、`pattern` (タグの正規表現。版をグループ 1 つで囲む) | Git のタグ |
| `npm` | `package` | npm のレジストリ |
| `nuget` | `package` | NuGet の版の一覧。プレリリースを除く |

`files` には、`path` と、次のどちらか 1 つを書きます。

- `sha256`: ファイルの SHA-256。独自の変更を加えたファイルは、変更後の値を書きます。
- `contains`: 版を書いた行。前後の空白を除いた行の全体と比べます。書庫を持たない GoogleTest と NuGet の部品に使います。

### 判断済みの脆弱性

`known` には、影響を判断した脆弱性を書きます。

Table: `known` の項目

| 項目 | 内容 |
| --- | --- |
| `ids` | 脆弱性の番号。理由が同じものは、まとめて書ける |
| `version` | 判断したときの部品の版 |
| `status` | `not-affected` (影響しない) または `waiting` (影響があり、修正版を待つ) |
| `reason` | 判断の理由 |
| `checked` | 判断した日 |

判断は、`version` に書いた版だけに有効です。部品の版を上げたときに `known` を直し忘れると、照合が失敗します。新しい版に古い判断が残ることを防ぐためです。

## 一覧とファイルの照合

```bash
python3 app/c-modernization-kit/bin/check_external_components.py
```

通信をせずに、次の内容を調べます。CI と Jenkins でも実行します。

Table: 照合の内容

| 内容 | 合わないときの文言 |
| --- | --- |
| ファイルがある | `<部品>: <パス> does not exist.` |
| SHA-256 が同じ | `<部品>: <パス> has SHA-256 <実際の値>, expected <一覧の値>.` |
| 版を書いた行がある | `<部品>: <パス> does not contain "<行>".` |
| `app/*/packages/` の書庫が、すべて一覧にある | `<部品>: <パス> is not listed. Update external-components.toml.` |
| `known` の版が、部品の版と同じ | `<部品>: known advisories were checked for <版>, not <いまの版>. Review them again.` |

一覧にない書庫は、同じディレクトリの部品の名前で示します。その部品もなければ、app の名前で示します。

Table: 照合の終了コード

| 終了コード | 意味 |
| ---: | --- |
| 0 | すべて合っている |
| 1 | 合わないものがある |
| 2 | 一覧の書き方、または引数が誤っている |

## 週 1 回の確認

`.github/workflows/external-components.yml` が、毎週月曜の 7 時 17 分 (日本時間) に、新しい版と脆弱性を調べます。手動でも実行できます。

脆弱性は、すべての部品を [OSV](https://osv.dev/) で調べます。OpenSSL は、OSV にない脆弱性があるため、[配布元の一覧](https://github.com/openssl/release-metadata) も調べます。  
照会で送るのは、部品の公開の名前、版、コミットだけです。照会に失敗すると、2 回までやり直します。

手元で同じ確認をするには、次を実行します。Issue は変わりません。

```bash
python3 app/c-modernization-kit/bin/check_external_components.py --online
```

### Issue の読み方

結果は、「外部ライブラリの確認結果」という 1 つの Issue にまとめます。

Table: Issue の節と、行うこと

| 節 | 行うこと |
| --- | --- |
| 新しい版 | 公開から 7 日たったら取り込む。脆弱性の修正版は待たない |
| 判断が必要な脆弱性 | 影響を調べ、`known` に判断を書く |
| 修正版を待っている脆弱性 | 修正版が「新しい版」に出たら取り込む |
| 確かめられなかった部品 | 次の回も続くようなら、ジョブのログで原因を調べる |

- 結果が前回から変わったときだけ、本文を直し、変わった点をコメントします。
- `not-affected` と判断した脆弱性は載せません。
- 知らせる項目がなくなると、Issue を閉じます。
- 人が Issue を閉じると、結果が変わるまで開き直しません。
- 照会に失敗した部品は、前回の結果を残します。

前回の結果は、本文の末尾の、画面に表示されないコメントに残しています。このコメントは消さないでください。消すと、次の回に新しい Issue ができます。

Issue には、部品の名前、版、脆弱性の番号、公開のリンクだけを書きます。使う app、判断の理由、エラーの詳細は書きません。

### 確認が失敗したとき

次の場合は、ジョブが失敗します。GitHub の通知の設定に従い、定期実行を最後に変えた人へ通知が届きます。

- すべての部品を照会できない。
- 一覧の書き方が誤っている。
- Issue を読み書きできない。

一部の部品だけを照会できない場合、ジョブは成功し、Issue の「確かめられなかった部品」に載ります。

### 定期実行が止まったとき

公開リポジトリの定期実行は、60 日間活動がないと [自動で無効になります](https://docs.github.com/en/actions/how-tos/manage-workflow-runs/disable-and-enable-workflows)。止まったことは、この仕組みでは知らせられません。  
次のコマンドで、有効に戻して 1 回実行します。

```bash
gh workflow enable external-components.yml
gh workflow run external-components.yml
```

## 部品を更新する手順

1. 配布元から新しい版を取得し、下の表の方法で確かめます。
2. ファイルを差し替えます。`modified` に記録がある部品は、独自の変更も新しい版に合わせます。
3. 一覧の `version` と `files` を直します。
4. `known` を、新しい版で判断し直します。直った脆弱性は消し、残るものは `version` と `checked` を直します。
5. 一覧とファイルの照合と、部品を使う app のテストを実行します。

次の週 1 回の確認で、Issue は自動で更新されます。

Table: 取得したファイルの確かめ方

| 部品 | 確かめ方 |
| --- | --- |
| OpenSSL、zlib、Lua | 書庫の SHA-256 を、配布元が公開する値と比べる |
| SQLite | 書庫の SHA3-256 を、配布元が公開する値と比べる。一覧には SHA-256 を書く |
| cJSON | 配布元はハッシュを公開していない。GitHub から取得し直した書庫と SHA-256 を比べる |
| cytoscape、webcola、cytoscape-cola | npm の書庫を、npm が公開する `integrity` の値と比べ、中のファイルを使う |
| LibDeflate | ファイルの内容を、配布元のコミットのファイルと比べる |
| GoogleTest | タグが指すコミットを `git ls-remote` で確かめる |
| NuGet の部品 | 版だけを指定する。ハッシュは記録しない |
