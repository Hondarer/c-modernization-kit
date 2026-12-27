# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/src/cmd/service-sample/service-sample.c

# リンクを成立させるサービス定義 (service-sample-implTest の対象)
ADD_SRCS := \
	$(MYAPP_DIR)/prod/src/cmd/service-sample/service-sample-impl.c

# エントリ ポイントの変更
# テスト対象のソース ファイルにある main() は直接実行されず、
# テスト コード内から __real_main() 経由で実行される
USE_WRAP_MAIN := 1

# テスト対象ソースのローカル ヘッダーを参照する
INCDIR += \
	$(MYAPP_DIR)/prod/src/cmd/service-sample

# ライブラリの指定
LIBS += mock_cplat_ipc mock_cplat mock_libc
