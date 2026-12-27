---
short-title: service-sample
---

# service-sample

`cplat/service/service.h` を利用して、Windows サービス (SCM) と Linux systemd の両方に対応するクロスプラットフォーム サービス (デーモン) の C 言語サンプルです。

## 概要

サービス登録・解除・常駐実行・停止抽象・OS イベント監視・設定再読込・watchdog 応答といった共通基盤は `app/cplat` (`cplat/service/service.h`) が提供します。  
本サンプルは、CLI エントリ ポイント (`service-sample.c`) とライフサイクル コールバックの雛形 (`service-sample-impl.c`) だけを持つ薄いアプリケーション構成を示します。

詳細なイベント仕様・watchdog 契約・自動再起動・OOM killer 対策については、`app/cplat` の正本ドキュメントを参照してください。

- [サービス イベントのタイミング](https://github.com/Hondarer/c-modernization-kit/blob/main/app/cplat/docs/service-events.md)
- [Linux systemd OOM killer 対策アドバイザリ](https://github.com/Hondarer/c-modernization-kit/blob/main/app/cplat/docs/systemd-oomkiller-advisory.md)
- [cplat サービス機能仕様](https://github.com/Hondarer/c-modernization-kit/blob/main/app/cplat/docs/functional-spec/service.md)

### コマンド ライン

```bash
service-sample install    # OS にサービスを登録する (Windows は UAC 昇格対応)
service-sample uninstall  # OS からサービスを解除する (Windows は UAC 昇格対応)
service-sample run        # サービスとして起動する (SCM/systemd から呼ばれる)
service-sample console    # フォアグラウンドで実行する (デバッグ用)
service-sample status     # 動作中のサービスへ状態を問い合わせる
```

### 状態の問い合わせ

`status` は、動作中のサービスへ問い合わせて、結果を表示します。管理者の権限は不要です。

```text
状態: 実行中
起動からの時間: 120 秒
要求したユーザー: alice
```

「要求したユーザー」は、サービスが OS から受け取った、要求元のユーザーの名前です。Windows では、ローカルのユーザーではコンピューター名、ドメインのユーザーではドメイン名を前に付けて表示します。

```text
要求したユーザー: DESKTOP-01\alice
```

名前を取得できない場合は、識別子の文字列 (Linux は uid、Windows は SID) を表示します。

サービスと、異なるユーザーのコマンドの間の通信には、`cplat/ipc/ipc.h` の `CPLAT_IPC_SCOPE_SYSTEM` の宛先を使用します。コマンドは、要求を送る前に、相手が root または LocalSystem のサービスであることを確かめます。

Table: status が失敗したときの表示

| 原因 | 標準エラー出力 |
|---|---|
| サービスが動いていない | `サービスは動いていません。` |
| 相手がサービスのユーザーではない、または接続が許可されていない | `サービスに接続できませんでした。相手がサービスのユーザーではないか、接続が許可されていません。` |
| 5 秒以内に応答がない | `サービスから応答がありません。` |
| その他 | `サービスへの問い合わせに失敗しました (結果コード: <値>)。` |

終了コードは、成功が 0、失敗が 1 です。

問い合わせを待ち受けるのは、サービスとして起動する `run` だけです。`console` では待ち受けません。  
`run` は、待ち受けを始められない場合、起動に失敗します。

### ライフサイクル コールバック

Table: service-sample のライフサイクル コールバック一覧

| コールバック | 呼ばれるタイミング | 実装すること | 必須 |
|---|---|---|---|
| `on_start` | サービス起動時に 1 回 | 初期化処理と、`status` の待ち受けの開始。0 を返すと `on_run` が呼ばれ、0 以外を返すと起動を中断します。 | 任意 |
| `on_run` | `on_start` 成功後に 1 回 | 1 秒の `cplat_timespan` を渡した `cplat_service_wait_for_stop()` が `CPLAT_ERR_TIMEOUT` を返す間、周期処理を繰り返します。 | 必須 |
| `on_stop` | `on_run` が戻った後に必ず 1 回 | `status` の待ち受けの終了と、停止処理。 | 任意 |
| `on_event` | 電源・セッション・シャットダウン前イベント発生時 | OS イベント応答処理 (別スレッド呼び出し)。 | 任意 |
| `on_reload` | 設定再読込要求時 | 設定再読込処理 (別スレッド呼び出し)。 | 任意 |

## ファイル構成

```text
prod/src/cmd/service-sample/
+-- makefile               # ビルドの入口 (makefw のテンプレート)
+-- README.md              # この文書
+-- service-sample.h       # サンプル固有の内部共有宣言
+-- service-sample.c       # CLI エントリ ポイント (引数解析、run_piped 権限昇格、cplat_service_* 呼び出し、status の問い合わせ)
+-- service-sample-impl.c  # サービス定義 (g_service_def) とライフサイクル コールバックのサンプル実装
```

## ビルド

```bash
make -C app/service-sample
```

## 実行

### Linux: コンソール モード (デバッグ用)

```bash
./app/service-sample/prod/cbin/service-sample console
```

### Linux: systemd サービスとして登録・実行

```bash
sudo ./app/service-sample/prod/cbin/service-sample install
sudo systemctl start service-sample
sudo systemctl stop service-sample
sudo ./app/service-sample/prod/cbin/service-sample uninstall
```

### Windows: サービスとして登録・実行

```powershell
.\app\service-sample\prod\cbin\service-sample.exe install
sc.exe start service-sample
sc.exe stop service-sample
.\app\service-sample\prod\cbin\service-sample.exe uninstall
```
