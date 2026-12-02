# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/orchestrator/orchestrator_client.c

# メモリ確保の失敗を注入し、解放を確かめるため、testfw の mock をリンクする
DEFINES += TESTFW_MOCK_STDLIB_FREE
LIBS += mock_libc
