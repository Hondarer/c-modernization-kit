# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c

# OS API の失敗と遅延を注入するため、testfw の mock をリンクする
LIBS += mock_libc

# メモリ確保の失敗を注入し、解放を確かめるため、free も mock にする
DEFINES += TESTFW_MOCK_STDLIB_FREE
