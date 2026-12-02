# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_windows.c

# メモリ確保の失敗と OS API の失敗を注入し、解放を確かめるため、testfw の mock をリンクする
DEFINES += TESTFW_MOCK_STDLIB_FREE
LIBS += mock_libc
