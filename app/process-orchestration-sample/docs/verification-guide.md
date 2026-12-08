# オーケストレーターの Windows 実機検証手順

本書は、Linux (WSL) 環境では直接実行できない Windows/MSVC での `process-orchestration-sample` のビルド、自動テスト、および `orchestrator-bench.exe` を用いたトランスポート性能比較 (`AF_UNIX` 対 名前付きパイプ) の計測手順をまとめます。

汎用 IPC (`libcplat_ipc`) 固有の自動テスト、Windows の `AF_UNIX` の接続相手の確認の調査記録、トランスポート性能比較結果、および将来の共通サービス空間の検証観点は、[プロセス間通信の実機検証手順](../../cplat/docs/ipc-manual-verification.md) を参照してください。

## Windows/MSVC でのビルドと自動テスト

### 前提環境

- Windows 10 (1803 以降) または Windows 11 (`afunix.h` によるネイティブ `AF_UNIX` ソケット対応)
- Visual Studio 2022 (MSVC ツールセット) および `nmake` / GNU `make` (ワークスペース標準のビルド環境)
- リポジトリ ルートの `.vscode/.env.windows` に定義された環境変数 (`MAKEFW_HOME`、`TESTFW_HOME`、`DOXYFW_HOME`、`DOCSFW_HOME`、`PATH` 等) が読み込まれていること

### ビルド手順

1. リポジトリ ルートでワークスペース環境変数の同期状態を確認します。

```powershell
bash framework/makefw/bin/sync_c_cpp_properties.sh --check
```

2. `app/process-orchestration-sample` へ移動してビルドします。

```powershell
cd app/process-orchestration-sample
make
```

3. ビルド後、内容のある `.warn` ファイルが存在しないことを確認します。

```powershell
Get-ChildItem -Recurse -Filter *.warn | Where-Object { $_.Length -gt 0 }
```

### 自動テスト実行

`app/process-orchestration-sample` 配下で `make test` を実行します。

```powershell
cd app/process-orchestration-sample
make test
```

- `orchestratorClientTest` は、親・子制御クライアントのメモリ確保失敗時のエラー処理と資源解放、および引数・応答解析の振る舞いを確かめます。
- `orchestrationE2ETest` は、実バイナリ (`orchestrator-parent.exe`、`orchestrator-child.exe`、`orchestrator-ctl.exe`、`orchestrator-bench.exe`) を起動し、親・子ライフサイクル、親が要求していない終了の記録 (`CRASHED` と `EXITED`)、起動中の子への停止の拒否、再起動復帰を検証します。

汎用 IPC 層の自動テストと、Windows でだけ確認できる IPC 固有の項目は、[プロセス間通信の実機検証手順の「Windows/MSVC でのビルドと自動テスト」](../../cplat/docs/ipc-manual-verification.md#windowsmsvc-でのビルドと自動テスト) を参照してください。

## Windows でのトランスポート性能比較ベンチマーク

`orchestrator-bench.exe` を用いて、同一マシン・同一条件で `AF_UNIX` と `NAMED_PIPE` の単発接続 (`oneshot`)・持続接続 (`persistent`) レイテンシとスループットを比較します。

### 計測コマンド例

```powershell
$bench = "app/process-orchestration-sample/prod/cbin/orchestrator-bench.exe"

# 1. 小ペイロード (256 バイト)・単一接続
& $bench --backend af_unix    --mode both --iterations 2000 --payload-size 256  --connections 1
& $bench --backend named_pipe --mode both --iterations 2000 --payload-size 256  --connections 1

# 2. 小ペイロード (256 バイト)・並列 4 接続
& $bench --backend af_unix    --mode both --iterations 4000 --payload-size 256  --connections 4
& $bench --backend named_pipe --mode both --iterations 4000 --payload-size 256  --connections 4

# 3. 中ペイロード (64 KiB)・単一接続
& $bench --backend af_unix    --mode both --iterations 1000 --payload-size 65536 --connections 1
& $bench --backend named_pipe --mode both --iterations 1000 --payload-size 65536 --connections 1
```

計測結果の表と、Windows の既定のトランスポートを決める根拠は、[プロセス間通信の実機検証手順の「Windows でのトランスポート性能比較結果」](../../cplat/docs/ipc-manual-verification.md#windows-でのトランスポート性能比較結果) を参照してください。

## 関連する IPC 検証記録と観点

- [Windows の AF_UNIX の接続相手の確認](../../cplat/docs/ipc-manual-verification.md#windows-の-af_unix-の接続相手の確認)
- [将来フェーズ向け: 共通サービス空間 (CPLAT_IPC_SCOPE_SYSTEM) の検証観点](../../cplat/docs/ipc-manual-verification.md#将来フェーズ向け-共通サービス空間-cplat_ipc_scope_system-の検証観点)
