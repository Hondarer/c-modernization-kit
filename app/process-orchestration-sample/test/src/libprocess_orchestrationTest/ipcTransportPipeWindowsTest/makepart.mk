# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c

# OS API の失敗と遅延を注入するため、testfw の mock をリンクする
LIBS += mock_libc
