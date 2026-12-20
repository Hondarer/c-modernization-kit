TEST_SRCS := $(MYAPP_DIR)/prod/src/cmd/string-catalog-filter-sample/sample_filter_file.c

INCDIR += \
	$(MYAPP_DIR)/prod/src/cmd/string-catalog-filter-sample \
	$(MYAPP_DIR)/prod/src/cmd/string-catalog-filter-sample/gen \
	$(MYAPP_DIR)/test/src/cmd

LIBS += mock_libc cplat
