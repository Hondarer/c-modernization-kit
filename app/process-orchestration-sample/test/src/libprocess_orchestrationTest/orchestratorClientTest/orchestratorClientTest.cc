#include <cplat/base/platform.h>
#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/runtime/process.h>
#include <process_orchestration/ipc.h>
#include <process_orchestration/orchestrator.h>
#include <process_orchestration/orchestrator_protocol.h>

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

// 呼び出し回数を数え、子の識別情報に続けて要求をそのまま返す処理側の関数。
int counting_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                     size_t response_capacity, size_t *response_size_out, void *user_context)
{
    (void)method_id;
    (void)user_context;
    g_handler_calls.fetch_add(1);

    if ((request_size + POS_ORCH_IDENTITY_PAYLOAD_SIZE) > response_capacity)
    {
        *response_size_out = 0U;
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    pos_orch_encode_identity(1U, cplat_process_get_pid(), static_cast<uint8_t *>(response_buffer));

    if ((request_size > 0U) && (request_data != nullptr))
    {
        std::memcpy(static_cast<uint8_t *>(response_buffer) + POS_ORCH_IDENTITY_PAYLOAD_SIZE, request_data,
                    request_size);
    }

    *response_size_out = request_size + POS_ORCH_IDENTITY_PAYLOAD_SIZE;

    return CPLAT_OK;
}

class orchestratorClientTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        const uint32_t id = g_seq.fetch_add(1U);
        const uint32_t pid = cplat_process_get_pid();
        std::filesystem::path base =
            std::filesystem::temp_directory_path() / ("pos_o_" + std::to_string(pid) + "_" + std::to_string(id));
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
        ASSERT_EQ(CPLAT_OK,
                  pos_ipc_server_register_handler(server_, POS_ORCH_METHOD_CHILD_ECHO, counting_handler, nullptr));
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

// 応答の受信バッファーの確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返して要求を送らず、次の呼び出しは成功することを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientHeapBufferAllocationFailure)
{
    // Arrange
    pos_ipc_client *client = nullptr;
    // [状態確認] - 持続接続を開けること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&endpoint_, span_ms(2000), &client, nullptr));
    const std::string message(5000U, 'm'); // スタックのバッファー (4096 バイト) を超える長さ。
    std::string echo(message.size() + 1U, '\0');
    NiceMock<Mock_stdlib> mock_stdlib;

    // Pre-Assert
    // [Pre-Assert確認_異常系] - pos_orch_child_echo_with_client() の中の malloc() が 2 回呼び出されること。
    // [Pre-Assert手順] - 1 回目の malloc() は NULL を返し、2 回目は実体へ委ねる。
    EXPECT_CALL(mock_stdlib, malloc(_, _, StrEq("pos_orch_child_echo_with_client"), _))
        .WillOnce(Invoke([](const char *, const int, const char *, size_t) -> void * { return nullptr; }))
        .WillRepeatedly(Invoke(delegate_real_malloc));

    // Act
    const int rc = pos_orch_child_echo_with_client(client, message.c_str(), &echo[0], echo.size(), nullptr,
                                                   span_ms(2000), nullptr);
    const int calls_after_failure = g_handler_calls.load();
    const int retry_rc = pos_orch_child_echo_with_client(client, message.c_str(), &echo[0], echo.size(), nullptr,
                                                         span_ms(2000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(0, calls_after_failure);      // [確認_異常系] - 要求を送らず、サーバーの処理側の関数が呼ばれないこと。
    EXPECT_EQ(CPLAT_OK, retry_rc);          // [確認_正常系] - 同じクライアントで、次の呼び出しが成功すること。
    EXPECT_EQ(message, std::string(echo.c_str())); // [確認_正常系] - 次の呼び出しの応答が一致すること。

    pos_ipc_client_close(client);
}
