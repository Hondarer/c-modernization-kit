# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/src/cmd/service-sample/service-sample-impl.c

# リンクを成立させるコマンドの本体 (service-sampleTest の対象)
ADD_SRCS := \
	$(MYAPP_DIR)/prod/src/cmd/service-sample/service-sample.c

# エントリ ポイントの変更
# リンクする service-sample.c の main() を、テストのエントリ ポイントと衝突させない
USE_WRAP_MAIN := 1

# テスト対象ソースのローカル ヘッダーを参照する
INCDIR += \
	$(MYAPP_DIR)/prod/src/cmd/service-sample

# ライブラリの指定
LIBS += mock_cplat_ipc mock_cplat mock_libc
