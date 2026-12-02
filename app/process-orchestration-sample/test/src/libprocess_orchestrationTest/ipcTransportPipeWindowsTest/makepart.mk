# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c

# OS API の失敗と遅延を注入するため、testfw と cplat の mock をリンクする
LIBS += mock_cplat mock_libc

# 接続の領域の解放を確かめるため、free も mock にする
DEFINES += TESTFW_MOCK_STDLIB_FREE

# 対象のソースが使う IPC 層のソースを、テスト実行体へ直接取り込む (理由は下の Windows の設定を参照)。
# 生成される .gitignore を OS で揃えるため、OS を問わず指定する。
ADD_SRCS += \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_deadline.c \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_win_security.c

ifdef PLATFORM_WINDOWS
    # mock_cplat をテスト実行体へ直接定義する。
    # 製品ライブラリのリンク方式は変更しない。
    CFLAGS   += /DCPLAT_STATIC
    CXXFLAGS += /DCPLAT_STATIC

    # mock_cplat の実装は弱リンクのため、cplat のインポート ライブラリをリンクすると、cplat の関数がすべて
    # 実体の DLL へ解決され、mock を経由しなくなる。このため、cplat と、cplat をインポートで参照する
    # process_orchestration の静的ライブラリをリンクしない。
    LIBS := $(filter-out process_orchestration cplat,$(LIBS))
endif
