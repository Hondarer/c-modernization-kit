# 出力ディレクトリ
OUTPUT_DIR := $(MYAPP_DIR)/prod/cbin

# ライブラリの指定
# systemd / Windows SCM から起動できるように、実行時ライブラリは prod/cbin へ同梱する。
# see: app/cplat/docs/link-policy.md
LIBS += cplat_ipc cplat
ifdef PLATFORM_LINUX
    LDFLAGS += -Wl,-z,origin -Wl,-rpath,'$$ORIGIN'
endif
