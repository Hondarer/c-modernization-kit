ifdef PLATFORM_WINDOWS
    # mock_cplat と mock_cplat_ipc をテスト実行体へ直接定義する。
    # 製品ライブラリのリンク方式は変更しない。
    CFLAGS   += /DCPLAT_STATIC /DCPLAT_IPC_STATIC
    CXXFLAGS += /DCPLAT_STATIC /DCPLAT_IPC_STATIC
endif
