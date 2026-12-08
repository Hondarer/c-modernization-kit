LIB_TYPE = static

# ライブラリの指定
LIBS += cplat_ipc cplat
ifdef PLATFORM_WINDOWS
    LIBS += ws2_32
endif
