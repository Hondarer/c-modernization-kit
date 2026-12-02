#include <cplat/base/platform.h>
#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/runtime/process.h>
#include <process_orchestration/ipc.h>

#if defined(PLATFORM_WINDOWS)
    #define _HAS_STD_BYTE 0
#endif
#include <testfw.h>
#include <mock_stdlib.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>

using testing::_;
using testing::AtLeast;
using testing::Invoke;
using testing::NiceMock;
using testing::StrEq;

namespace
{

std::atomic<uint32_t> g_seq{1U};

// 処理側の関数の呼び出し回数。
std::atomic<int> g_handler_calls{0};

cplat_timespan span_ms(int64_t milliseconds)
{
    cplat_timespan value{};
    EXPECT_EQ(CPLAT_OK, cplat_timespan_from_milliseconds(milliseconds, &value));
    return value;
}

constexpr uint32_t kMethodEcho = 0x1001U;

// 呼び出し回数を数え、要求をそのまま返す処理側の関数。
int counting_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                     size_t response_capacity, size_t *response_size_out, void *user_context)
{
    (void)method_id;
    (void)user_context;
    g_handler_calls.fetch_add(1);

    if (request_size > response_capacity)
    {
        *response_size_out = 0U;
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    if ((request_size > 0U) && (request_data != nullptr))
    {
        std::memcpy(response_buffer, request_data, request_size);
    }

    *response_size_out = request_size;

    return CPLAT_OK;
}

class ipcClientTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        const uint32_t id = g_seq.fetch_add(1U);
        const uint32_t pid = cplat_process_get_pid();
        std::filesystem::path base =
            std::filesystem::temp_directory_path() / ("pos_c_" + std::to_string(pid) + "_" + std::to_string(id));
        std::error_code ec;
        std::filesystem::create_directories(base, ec);
        base_dir_ = base.string();
        instance_ = "c" + std::to_string(id);
        g_handler_calls.store(0);
        endpoint_.scope = POS_IPC_SCOPE_CUSTOM;
        endpoint_.backend = POS_IPC_BACKEND_AF_UNIX;
        endpoint_.namespace_name = "pos";
        endpoint_.instance_name = instance_.c_str();
        endpoint_.target_name = "svc";
        endpoint_.custom_dir = base_dir_.c_str();
        ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&endpoint_, nullptr, &server_, nullptr));
        ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server_, kMethodEcho, counting_handler, nullptr));
        ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server_, nullptr));
    }

    void TearDown() override
    {
        pos_ipc_server_dispose(server_);
        std::error_code ec;
        std::filesystem::remove_all(base_dir_, ec);
    }

    std::string base_dir_;
    std::string instance_;
    pos_ipc_endpoint endpoint_{};
    pos_ipc_server *server_ = nullptr;
};

} // namespace

// クライアントの領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、サーバーへ接続しないことを確認する。
TEST_F(ipcClientTest, ClientOpenClientAllocationFailure)
{
    // Arrange
    pos_ipc_client *client = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;

    // Pre-Assert
    EXPECT_CALL(mock_stdlib, calloc(_, _, StrEq("pos_ipc_client_open"), _, _))
        .WillOnce(Invoke([](const char *, const int, const char *, size_t, size_t) -> void * { return nullptr; }));
    // [Pre-Assert確認_異常系] - pos_ipc_client_open() の中の calloc() が 1 回呼び出されること。
    // [Pre-Assert手順] - NULL を返す。

    // Act
    const int rc = pos_ipc_client_open(&endpoint_, span_ms(2000), &client, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, client);             // [確認_異常系] - クライアントを返さないこと。
    EXPECT_EQ(0, g_handler_calls.load());   // [確認_異常系] - サーバーの処理側の関数が呼ばれないこと。
}
