# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c

ifndef PLATFORM_WINDOWS
    # 実ライブラリをリンクする。
    # 親の makepart.mk が先に評価されるため、先頭へ加え、実ライブラリ、mock の順を保つ。
    # Windows では、実ライブラリをリンクしない。mock_cplat の実装は弱リンクのため、cplat のインポート
    # ライブラリをリンクすると、cplat の関数がすべて実体の DLL へ解決され、mock を経由しなくなる。
    # process_orchestration の静的ライブラリも、cplat をインポートで参照するため、リンクしない。
    LIBS := process_orchestration cplat $(LIBS)
endif

# OS API の失敗と遅延を注入するため、testfw と cplat の mock をリンクする
LIBS += mock_cplat mock_libc

# 接続の領域の解放を確かめるため、free も mock にする
DEFINES += TESTFW_MOCK_STDLIB_FREE

# 対象のソースが使う IPC 層のソースを、テスト実行体へ直接取り込む (理由は上の実ライブラリの指定を参照)。
# 生成される .gitignore を OS で揃えるため、OS を問わず指定する。
ADD_SRCS += \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_deadline.c \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_win_security.c

ifdef PLATFORM_WINDOWS
    # mock_cplat をテスト実行体へ直接定義する。
    # 製品ライブラリのリンク方式は変更しない。
    CFLAGS   += /DCPLAT_STATIC
    CXXFLAGS += /DCPLAT_STATIC
endif
