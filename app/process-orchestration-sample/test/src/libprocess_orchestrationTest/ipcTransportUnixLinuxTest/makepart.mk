# テスト対象のソース ファイル
TEST_SRCS := \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_transport_unix_linux.c

# 確保の関数 (cplat_malloc、cplat_calloc、cplat_free) の呼び出しを、呼び出し元の情報を受け取る
# mock_cplat_<関数>_caller へ置き換え、呼び出し元の関数名と回数を指定して確保の失敗を注入する。
DEFINES += MOCK_CPLAT_ENABLE_CALLER

# 実ライブラリ (process_orchestration、cplat) はリンクしない。
# cplat の実体は mock_cplat が既定で委譲して呼び出す。cplat を直接並べると、テスト対象の呼び出しが
# mock を通らずに実体へ解決されるため、並べない。
# mock_libc は、OS の API の失敗と遅延を注入するため、また testfw の置き換えのヘッダーがテスト対象の
# 標準関数と OS の API を mock へ置き換えるためにリンクする。
LIBS += mock_cplat mock_libc

# 対象のソースが使うほかの IPC 層のソースを、テスト実行体へ直接取り込む (理由は上の実ライブラリの指定を参照)。
# 置き換えのヘッダーは適用されないため、これらのソースの中の確保は、*_caller の注入の対象にならない。
# 生成される .gitignore を OS で揃えるため、OS を問わず指定する。
ADD_SRCS += \
	$(MYAPP_DIR)/prod/libsrc/process_orchestration/ipc/ipc_deadline.c

ifdef PLATFORM_WINDOWS
    # mock_cplat をテスト実行体へ直接定義する。
    # 製品ライブラリのリンク方式は変更しない。
    CFLAGS   += /DCPLAT_STATIC
    CXXFLAGS += /DCPLAT_STATIC

    # Windows では、このディレクトリのテストのソースは中身がなく、Mock_cplat を参照しない。
    # mock_cplat の関数は /ALTERNATENAME で cplat_<関数> へ結び付くが、その .obj は
    # _mock_impl_<関数> の参照がない限り静的ライブラリから取り込まれない。
    # ADD_SRCS の ipc_deadline.c が参照する関数の .obj を、/INCLUDE で取り込む。
    LDFLAGS += \
        /INCLUDE:_mock_impl_cplat_monotonic_time_now \
        /INCLUDE:_mock_impl_cplat_monotonic_time_add_timespan \
        /INCLUDE:_mock_impl_cplat_monotonic_time_difference \
        /INCLUDE:_mock_impl_cplat_timespan_zero \
        /INCLUDE:_mock_impl_cplat_timespan_infinity \
        /INCLUDE:_mock_impl_cplat_timespan_is_infinity
endif
