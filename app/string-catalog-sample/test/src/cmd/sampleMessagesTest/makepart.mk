TEST_SRCS := $(MYAPP_DIR)/prod/src/cmd/string-catalog-command-sample/gen/sample_messages.c

INCDIR += \
	$(MYAPP_DIR)/prod/src/cmd/string-catalog-command-sample \
	$(MYAPP_DIR)/prod/src/cmd/string-catalog-command-sample/gen

LIBS += cplat
