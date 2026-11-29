# テスト対象のソース ファイル
# プラットフォーム別実装のため 2 本を指定する。実際にコンパイルされるのは実行環境側だけ
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_pipe_windows.c

# OS API の失敗と遅延を注入するため、testfw の mock をリンクする
LIBS += mock_libc
