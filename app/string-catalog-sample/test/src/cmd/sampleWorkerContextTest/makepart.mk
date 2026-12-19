TEST_SRCS := $(MYAPP_DIR)/prod/src/cmd/string-catalog-filter-sample/sample_worker_context.c

INCDIR += \
	$(MYAPP_DIR)/prod/src/cmd/string-catalog-filter-sample \
	$(MYAPP_DIR)/prod/src/cmd/string-catalog-filter-sample/gen

LIBS += cplat
