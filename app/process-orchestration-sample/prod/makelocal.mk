# BEGIN makefw-subdirs
SUBDIRS := \
	libsrc \
	src
# END makefw-subdirs

# cplat の実行時ライブラリに加えて、libcplat_ipc を実行ファイルと同じディレクトリへ配置する。
CPLAT_RUNTIME_BUNDLE_IPC := 1
include $(call _makefw_escape_path,$(APP_DIR)/cplat/prod/runtime-bundle.mk)

ifeq ($(filter clean,$(MAKECMDGOALS)),)
src: cplat-runtime-bundle
endif

default build: cplat-runtime-bundle

clean: cplat-runtime-clean
