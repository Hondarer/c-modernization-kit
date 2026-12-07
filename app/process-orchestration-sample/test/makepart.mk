# ライブラリの指定
# 実ライブラリ (process_orchestration、cplat) は、テスト共通では指定しない。
# 実ライブラリが要るテストは、各テストの makepart.mk で指定する。
ifdef PLATFORM_WINDOWS
    LIBS += ws2_32
endif
