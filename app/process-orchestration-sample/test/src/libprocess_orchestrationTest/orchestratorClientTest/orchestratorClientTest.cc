#include <cplat/base/platform.h>
#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/runtime/process.h>
#include <cplat/ipc/ipc.h>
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
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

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

// 台本どおりに応答する処理側の関数の動作。
enum class handler_mode : int
{
    normal = 0,         // 正しい応答を返す。
    error_status = 1,   // 応答を空にして CPLAT_ERR_BUSY を返す。
    short_response = 2, // 正しい長さに満たない応答を返す。
    oversized = 3,      // 要求より 1 バイト長い応答を返す (エコー バックだけ)。
    old_status = 4,     // 異常終了の値を持たない 24 バイトの子の状態を返す (子の状態だけ)。
    unknown_kind = 5,   // 終わり方の種別が範囲外の 3 である子の状態を返す (子の状態だけ)。
};

// 台本どおりに応答する処理側の関数の動作の指定。
std::atomic<int> g_mode{static_cast<int>(handler_mode::normal)};

// 台本どおりに応答する処理側の関数が最後に受けたメソッド ID。
std::atomic<uint32_t> g_last_method{0U};

// 台本どおりに応答する処理側の関数が最後に受けた子 ID (子 ID を含まない要求は 0)。
std::atomic<uint32_t> g_last_child_id{0U};

// 台本どおりに応答する処理側の関数が返す子の PID。
constexpr uint32_t kScriptedPid = 4321U;

// 台本どおりに応答する処理側の関数が返す、子の異常終了の値。
constexpr uint32_t kScriptedAbnormalCode = 0xE0435054U;

cplat_timespan span_ms(int64_t milliseconds)
{
    cplat_timespan value{};
    EXPECT_EQ(CPLAT_OK, cplat_timespan_from_milliseconds(milliseconds, &value));

    return value;
}

handler_mode current_mode()
{
    return static_cast<handler_mode>(g_mode.load());
}

// 呼び出し回数を数え、子の識別情報に続けて要求をそのまま返す処理側の関数。
int counting_handler(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                     size_t request_size, void *response_buffer, size_t response_size, size_t *response_size_out,
                     void *user_context)
{
    (void)method_id;
    (void)peer_user;
    (void)user_context;
    g_handler_calls.fetch_add(1);

    if ((request_size + POS_ORCH_IDENTITY_PAYLOAD_SIZE) > response_size)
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

// g_mode に従い、子 1 として子の識別情報と要求を返す、エコー バックの処理側の関数。
int scripted_echo_handler(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                          size_t request_size, void *response_buffer, size_t response_size, size_t *response_size_out,
                          void *user_context)
{
    uint8_t *out = static_cast<uint8_t *>(response_buffer);
    const size_t extra = (current_mode() == handler_mode::oversized) ? 1U : 0U;
    const size_t need = request_size + POS_ORCH_IDENTITY_PAYLOAD_SIZE + extra;

    (void)peer_user;
    (void)user_context;
    g_handler_calls.fetch_add(1);
    g_last_method.store(method_id);
    *response_size_out = 0U;

    if (current_mode() == handler_mode::error_status)
    {
        return CPLAT_ERR_BUSY;
    }

    if (current_mode() == handler_mode::short_response)
    {
        pos_orch_encode_u32(1U, out);
        *response_size_out = 4U;
        return CPLAT_OK;
    }

    if (need > response_size)
    {
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    pos_orch_encode_identity(1U, kScriptedPid, out);

    if ((request_size > 0U) && (request_data != nullptr))
    {
        std::memcpy(out + POS_ORCH_IDENTITY_PAYLOAD_SIZE, request_data, request_size);
    }

    if (extra > 0U)
    {
        out[need - 1U] = 0U;
    }

    *response_size_out = need;

    return CPLAT_OK;
}

// g_mode に従い、要求の子 ID を記録して、子の状態を返す、親の処理側の関数。
int scripted_parent_handler(uint32_t method_id, const cplat_account_id *peer_user, const void *request_data,
                            size_t request_size, void *response_buffer, size_t response_size, size_t *response_size_out,
                            void *user_context)
{
    uint8_t *out = static_cast<uint8_t *>(response_buffer);
    uint32_t child_id = 0U;

    (void)peer_user;
    (void)user_context;
    g_handler_calls.fetch_add(1);
    g_last_method.store(method_id);

    if ((request_size == POS_ORCH_CHILD_ID_PAYLOAD_SIZE) && (request_data != nullptr))
    {
        child_id = pos_orch_decode_u32(static_cast<const uint8_t *>(request_data));
    }

    g_last_child_id.store(child_id);
    *response_size_out = 0U;

    if (current_mode() == handler_mode::error_status)
    {
        return CPLAT_ERR_BUSY;
    }

    if (method_id == POS_ORCH_METHOD_PARENT_STOP)
    {
        return CPLAT_OK;
    }

    if (current_mode() == handler_mode::short_response)
    {
        pos_orch_encode_u32(child_id, out);
        *response_size_out = 4U;
        return CPLAT_OK;
    }

    if (response_size < POS_ORCH_STATUS_PAYLOAD_SIZE)
    {
        return CPLAT_ERR_BUFFER_TOO_SMALL;
    }

    pos_child_status status{};
    status.child_id = child_id;
    status.state = POS_CHILD_STATE_RUNNING;
    status.pid = kScriptedPid;
    status.start_count = 2U;
    status.last_exit.kind = CPLAT_PROCESS_EXIT_KIND_ABNORMAL;
    status.last_exit.exit_code = EXIT_FAILURE;
    status.last_exit.abnormal_code = kScriptedAbnormalCode;
    pos_orch_encode_status(&status, out);
    *response_size_out = POS_ORCH_STATUS_PAYLOAD_SIZE;

    if (current_mode() == handler_mode::old_status)
    {
        *response_size_out = 24U;
    }
    else if (current_mode() == handler_mode::unknown_kind)
    {
        pos_orch_encode_u32(3U, out + 16U);
    }
    else
    {
        // 組み立てた子の状態をそのまま返す。
    }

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
        g_mode.store(static_cast<int>(handler_mode::normal));
        g_last_method.store(0U);
        g_last_child_id.store(0U);
        endpoint_.scope = CPLAT_IPC_SCOPE_CUSTOM;
        endpoint_.namespace_name = "pos";
        endpoint_.instance_name = instance_.c_str();
        endpoint_.target_name = "svc";
        endpoint_.custom_dir = base_dir_.c_str();
        config_.scope = CPLAT_IPC_SCOPE_CUSTOM;
        config_.namespace_name = "pos";
        config_.instance_name = instance_.c_str();
        config_.custom_dir = base_dir_.c_str();
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_create(&endpoint_, nullptr, &server_, nullptr));
        ASSERT_EQ(CPLAT_OK,
                  cplat_ipc_server_register_handler(server_, POS_ORCH_METHOD_CHILD_ECHO, counting_handler, nullptr));
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_start(server_, nullptr));
    }

    void TearDown() override
    {
        cplat_ipc_client_close(child_client_);

        for (cplat_ipc_server *server : extra_servers_)
        {
            cplat_ipc_server_dispose(server);
        }

        cplat_ipc_server_dispose(server_);
        std::error_code ec;
        std::filesystem::remove_all(base_dir_, ec);
    }

    // config_ の親のエンドポイントで、親の 4 つのメソッドを台本どおりに処理するサーバーを開始する。
    // [サブ手順 名前=orchestratorClientTest.StartParentServer]
    void StartParentServer()
    {
        static const uint32_t k_methods[] = {POS_ORCH_METHOD_PARENT_STOP, POS_ORCH_METHOD_CHILD_START,
                                             POS_ORCH_METHOD_CHILD_STOP, POS_ORCH_METHOD_CHILD_STATUS};
        cplat_ipc_endpoint ep{};
        cplat_ipc_server *server = nullptr;

        // [状態確認] - pos_orch_make_parent_endpoint() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, pos_orch_make_parent_endpoint(&config_, &ep));

        // [状態確認] - 親のエンドポイントを指定した cplat_ipc_server_create() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_create(&ep, nullptr, &server, nullptr));
        extra_servers_.push_back(server);

        for (const uint32_t method : k_methods)
        {
            // [状態確認] - scripted_parent_handler() を指定した cplat_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
            ASSERT_EQ(CPLAT_OK, cplat_ipc_server_register_handler(server, method, scripted_parent_handler, nullptr));
        }

        // [状態確認] - cplat_ipc_server_start() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_start(server, nullptr));
    }

    // [サブ手順終了]

    // config_ の子 1 のエンドポイントで、エコー バックを台本どおりに処理するサーバーを開始する。
    // [サブ手順 名前=orchestratorClientTest.StartChildServer]
    void StartChildServer()
    {
        cplat_ipc_endpoint ep{};
        cplat_ipc_server *server = nullptr;

        // [状態確認] - 子 ID 1 を指定した pos_orch_make_child_endpoint() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, pos_orch_make_child_endpoint(&config_, 1U, &ep));

        // [状態確認] - 子 1 のエンドポイントを指定した cplat_ipc_server_create() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_create(&ep, nullptr, &server, nullptr));
        extra_servers_.push_back(server);

        // [状態確認] - scripted_echo_handler() を指定した cplat_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_register_handler(server, POS_ORCH_METHOD_CHILD_ECHO, scripted_echo_handler,
                                                              nullptr));
        // [状態確認] - cplat_ipc_server_start() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_ipc_server_start(server, nullptr));
    }

    // [サブ手順終了]

    // 子 1 のサーバーを開始し、子 1 への持続接続を child_client_ に開く。
    // [サブ手順 名前=orchestratorClientTest.OpenChildClient]
    void OpenChildClient()
    {
        cplat_ipc_endpoint ep{};
        StartChildServer(); // [サブ手順参照 名前=orchestratorClientTest.StartChildServer]

        // [状態確認] - 子 ID 1 を指定した pos_orch_make_child_endpoint() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, pos_orch_make_child_endpoint(&config_, 1U, &ep));

        // [状態確認] - 子 1 のエンドポイントを指定した cplat_ipc_client_open() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_ipc_client_open(&ep, span_ms(10000), &child_client_, nullptr));
    }

    // [サブ手順終了]

    std::string base_dir_;
    std::string instance_;
    cplat_ipc_endpoint endpoint_{};
    cplat_ipc_server *server_ = nullptr;
    pos_orch_config config_{};
    std::vector<cplat_ipc_server *> extra_servers_;
    cplat_ipc_client *child_client_ = nullptr;
};

} // namespace

// 応答の受信バッファーの確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返して要求を送らず、次の呼び出しは成功することを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientHeapBufferAllocationFailure)
{
    // Arrange
    cplat_ipc_client *client = nullptr;

    // [状態確認] - 持続接続を開けること。
    ASSERT_EQ(CPLAT_OK, cplat_ipc_client_open(&endpoint_, span_ms(10000), &client, nullptr));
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
                                                   span_ms(10000), nullptr);
    const int calls_after_failure = g_handler_calls.load();
    const int retry_rc = pos_orch_child_echo_with_client(client, message.c_str(), &echo[0], echo.size(), nullptr,
                                                         span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(0, calls_after_failure);      // [確認_異常系] - 要求を送らず、サーバーの処理側の関数が呼ばれないこと。
    EXPECT_EQ(CPLAT_OK, retry_rc);          // [確認_正常系] - 同じクライアントで、次の呼び出しが成功すること。
    EXPECT_EQ(message, std::string(echo.c_str())); // [確認_正常系] - 次の呼び出しの応答が一致すること。

    cplat_ipc_client_close(client);
}

// 親のエンドポイントの構築で、設定と格納先の一方が nullptr の場合に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, MakeParentEndpointRejectsNullArguments)
{
    // Arrange
    cplat_ipc_endpoint ep{};

    // Act
    // [手順] - config に nullptr を指定して pos_orch_make_parent_endpoint() を呼び出す。
    const int rc_null_config = pos_orch_make_parent_endpoint(nullptr, &ep);

    // [手順] - endpoint_out に nullptr を指定して pos_orch_make_parent_endpoint() を呼び出す。
    const int rc_null_out = pos_orch_make_parent_endpoint(&config_, nullptr);

    // Assert
    // [確認_異常系] - config が nullptr の pos_orch_make_parent_endpoint() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_config);

    // [確認_異常系] - endpoint_out が nullptr の pos_orch_make_parent_endpoint() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_out);
}

// 親のエンドポイントの構築で、設定の各項目と親の名前 "parent" を格納することを確認する。
TEST_F(orchestratorClientTest, MakeParentEndpointCopiesConfigAndParentName)
{
    // Arrange
    cplat_ipc_endpoint ep{};

    // Act
    const int rc =
        pos_orch_make_parent_endpoint(&config_, &ep); // [手順] - pos_orch_make_parent_endpoint() を呼び出す。

    // Assert
    EXPECT_EQ(CPLAT_OK, rc); // [確認_正常系] - pos_orch_make_parent_endpoint() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_IPC_SCOPE_CUSTOM, ep.scope); // [確認_正常系] - ep.scope が CPLAT_IPC_SCOPE_CUSTOM であること。
    // [確認_正常系] - ep.namespace_name が config_.namespace_name と一致すること。
    EXPECT_EQ(config_.namespace_name, ep.namespace_name);
    // [確認_正常系] - ep.instance_name が config_.instance_name と一致すること。
    EXPECT_EQ(config_.instance_name, ep.instance_name);
    EXPECT_STREQ("parent", ep.target_name); // [確認_正常系] - ep.target_name が "parent" であること。
    // [確認_正常系] - ep.custom_dir が config_.custom_dir と一致すること。
    EXPECT_EQ(config_.custom_dir, ep.custom_dir);
}

// 子のエンドポイントの構築で、設定と格納先の一方が nullptr の場合に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, MakeChildEndpointRejectsNullArguments)
{
    // Arrange
    cplat_ipc_endpoint ep{};

    // Act
    // [手順] - config に nullptr を指定して pos_orch_make_child_endpoint() を呼び出す。
    const int rc_null_config = pos_orch_make_child_endpoint(nullptr, 1U, &ep);

    // [手順] - endpoint_out に nullptr を指定して pos_orch_make_child_endpoint() を呼び出す。
    const int rc_null_out = pos_orch_make_child_endpoint(&config_, 1U, nullptr);

    // Assert
    // [確認_異常系] - config が nullptr の pos_orch_make_child_endpoint() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_config);

    // [確認_異常系] - endpoint_out が nullptr の pos_orch_make_child_endpoint() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_out);
}

// 子のエンドポイントの構築で、範囲外の子 ID (0 と 4) に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
// pos-req: id=POS-ORCHESTRATION-CONS-001; uuid=3cd78def-4397-446a-ad6d-f7a60a50d122
TEST_F(orchestratorClientTest, MakeChildEndpointRejectsOutOfRangeChildId)
{
    // Arrange
    cplat_ipc_endpoint ep{};

    // Act
    const int rc_below = pos_orch_make_child_endpoint(
        &config_, 0U, &ep); // [手順] - 子 ID 0 を指定して pos_orch_make_child_endpoint() を呼び出す。
    const int rc_above = pos_orch_make_child_endpoint(
        &config_, 4U, &ep); // [手順] - 子 ID 4 を指定して pos_orch_make_child_endpoint() を呼び出す。

    // Assert
    // [確認_異常系] - 子 ID 0 の pos_orch_make_child_endpoint() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_below);

    // [確認_異常系] - 子 ID 4 の pos_orch_make_child_endpoint() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_above);
}

// 子のエンドポイントの構築で、子 ID 1 と 3 に、設定の各項目と子の名前を格納することを確認する。
TEST_F(orchestratorClientTest, MakeChildEndpointCopiesConfigAndChildName)
{
    // Arrange
    cplat_ipc_endpoint ep_first{};
    cplat_ipc_endpoint ep_last{};

    // Act
    const int rc_first = pos_orch_make_child_endpoint(
        &config_, 1U, &ep_first); // [手順] - 子 ID 1 を指定して pos_orch_make_child_endpoint() を呼び出す。
    const int rc_last = pos_orch_make_child_endpoint(
        &config_, 3U, &ep_last); // [手順] - 子 ID 3 を指定して pos_orch_make_child_endpoint() を呼び出す。

    // Assert
    // [確認_正常系] - 子 ID 1 の pos_orch_make_child_endpoint() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, rc_first);

    // [確認_正常系] - 子 ID 3 の pos_orch_make_child_endpoint() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, rc_last);
    EXPECT_STREQ("child-1", ep_first.target_name); // [確認_正常系] - ep_first.target_name が "child-1" であること。
    EXPECT_STREQ("child-3", ep_last.target_name);  // [確認_正常系] - ep_last.target_name が "child-3" であること。
    // [確認_正常系] - ep_last.scope が CPLAT_IPC_SCOPE_CUSTOM であること。
    EXPECT_EQ(CPLAT_IPC_SCOPE_CUSTOM, ep_last.scope);

    // [確認_正常系] - ep_last.namespace_name が config_.namespace_name と一致すること。
    EXPECT_EQ(config_.namespace_name, ep_last.namespace_name);

    // [確認_正常系] - ep_last.instance_name が config_.instance_name と一致すること。
    EXPECT_EQ(config_.instance_name, ep_last.instance_name);
    // [確認_正常系] - ep_last.custom_dir が config_.custom_dir と一致すること。
    EXPECT_EQ(config_.custom_dir, ep_last.custom_dir);
}

// 親の終了の指示で、設定が nullptr の場合に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, ParentStopRejectsNullConfig)
{
    // Arrange

    // Act
    // [手順] - config に nullptr を指定して pos_orch_parent_stop() を呼び出す。
    const int rc = pos_orch_parent_stop(nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_parent_stop() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc);
}

// 親の終了の指示で、親が待ち受けていない場合に、IPC 層の失敗を返すことを確認する。
TEST_F(orchestratorClientTest, ParentStopReturnsIpcFailureWithoutParent)
{
    // Arrange

    // Act
    // [手順] - 親が待ち受けていない状態で pos_orch_parent_stop() を呼び出す。
    const int rc = pos_orch_parent_stop(&config_, span_ms(10000), nullptr);

    // Assert
    EXPECT_NE(CPLAT_OK, rc);              // [確認_異常系] - pos_orch_parent_stop() の戻り値が CPLAT_OK 以外であること。
    EXPECT_EQ(0, g_handler_calls.load()); // [確認_異常系] - g_handler_calls.load() の戻り値が 0 であること。
}

// 親の終了の指示で、処理側の結果 (CPLAT_OK と CPLAT_ERR_BUSY) をそのまま返すことを確認する。
TEST_F(orchestratorClientTest, ParentStopReturnsHandlerStatus)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]

    // Act
    const int rc_ok =
        pos_orch_parent_stop(&config_, span_ms(10000), nullptr); // [手順] - pos_orch_parent_stop() を呼び出す。
    const uint32_t method_ok = g_last_method.load();
    g_mode.store(
        static_cast<int>(handler_mode::error_status)); // [手順] - 親の処理側の関数が CPLAT_ERR_BUSY を返すようにする。

    // [手順] - 親の処理側の関数が CPLAT_ERR_BUSY を返す状態で pos_orch_parent_stop() を呼び出す。
    const int rc_busy = pos_orch_parent_stop(&config_, span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc_ok); // [確認_正常系] - 1 回目の pos_orch_parent_stop() の戻り値が CPLAT_OK であること。
    // [確認_正常系] - method_ok が POS_ORCH_METHOD_PARENT_STOP であること。
    EXPECT_EQ(POS_ORCH_METHOD_PARENT_STOP, method_ok);
    // [確認_異常系] - 2 回目の pos_orch_parent_stop() の戻り値が CPLAT_ERR_BUSY であること。
    EXPECT_EQ(CPLAT_ERR_BUSY, rc_busy);
}

// 子の起動と終了の指示で、範囲外の子 ID (0 と 4) に、要求を送らずに CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
// pos-req: id=POS-ORCHESTRATION-CONS-001; uuid=3cd78def-4397-446a-ad6d-f7a60a50d122
TEST_F(orchestratorClientTest, ChildOperationsRejectOutOfRangeChildId)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]
    pos_child_status status{};

    // Act
    // [手順] - 子 ID 0 を指定して pos_orch_child_start() を呼び出す。
    const int rc_below = pos_orch_child_start(&config_, 0U, &status, span_ms(10000), nullptr);

    // [手順] - 子 ID 4 を指定して pos_orch_child_stop() を呼び出す。
    const int rc_above = pos_orch_child_stop(&config_, 4U, &status, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - 子 ID 0 の pos_orch_child_start() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_below);

    // [確認_異常系] - 子 ID 4 の pos_orch_child_stop() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_above);
    EXPECT_EQ(0, g_handler_calls.load()); // [確認_異常系] - g_handler_calls.load() の戻り値が 0 であること。
}

// 子の起動の指示で、設定が nullptr の場合に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, ChildStartRejectsNullConfig)
{
    // Arrange
    pos_child_status status{};

    // Act
    // [手順] - config に nullptr を指定して pos_orch_child_start() を呼び出す。
    const int rc = pos_orch_child_start(nullptr, 1U, &status, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_start() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc);
}

// 子の起動の指示で、親が待ち受けていない場合に、IPC 層の失敗を返すことを確認する。
TEST_F(orchestratorClientTest, ChildStartReturnsIpcFailureWithoutParent)
{
    // Arrange
    pos_child_status status{};

    // Act
    // [手順] - 親が待ち受けていない状態で pos_orch_child_start() を呼び出す。
    const int rc = pos_orch_child_start(&config_, 1U, &status, span_ms(10000), nullptr);

    // Assert
    EXPECT_NE(CPLAT_OK, rc); // [確認_異常系] - pos_orch_child_start() の戻り値が CPLAT_OK 以外であること。
}

// 子の終了の指示で、処理側の結果 CPLAT_ERR_BUSY をそのまま返すことを確認する。
TEST_F(orchestratorClientTest, ChildStopReturnsHandlerErrorStatus)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]
    g_mode.store(
        static_cast<int>(handler_mode::error_status)); // [状態] - 親の処理側の関数が CPLAT_ERR_BUSY を返すようにする。
    pos_child_status status{};

    // Act
    // [手順] - 子 ID 2 を指定して pos_orch_child_stop() を呼び出す。
    const int rc = pos_orch_child_stop(&config_, 2U, &status, span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_BUSY, rc); // [確認_異常系] - pos_orch_child_stop() の戻り値が CPLAT_ERR_BUSY であること。
    // [確認_異常系] - g_last_method.load() の戻り値が POS_ORCH_METHOD_CHILD_STOP であること。
    EXPECT_EQ(POS_ORCH_METHOD_CHILD_STOP, g_last_method.load());
    EXPECT_EQ(2U, g_last_child_id.load()); // [確認_異常系] - g_last_child_id.load() の戻り値が 2 であること。
}

// 子の状態取得の指示で、子 ID を送り、応答の子の状態を復号して返すことを確認する。
TEST_F(orchestratorClientTest, ChildStatusDecodesStatus)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]
    pos_child_status status{};

    // Act
    // [手順] - 子 ID 3 を指定して pos_orch_child_status() を呼び出す。
    const int rc = pos_orch_child_status(&config_, 3U, &status, span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc); // [確認_正常系] - pos_orch_child_status() の戻り値が CPLAT_OK であること。
    // [確認_正常系] - g_last_method.load() の戻り値が POS_ORCH_METHOD_CHILD_STATUS であること。
    EXPECT_EQ(POS_ORCH_METHOD_CHILD_STATUS, g_last_method.load());
    EXPECT_EQ(3U, g_last_child_id.load()); // [確認_正常系] - g_last_child_id.load() の戻り値が 3 であること。
    EXPECT_EQ(3U, status.child_id);        // [確認_正常系] - status.child_id が 3 であること。
    // [確認_正常系] - status.state が POS_CHILD_STATE_RUNNING であること。
    EXPECT_EQ(POS_CHILD_STATE_RUNNING, status.state);
    EXPECT_EQ(kScriptedPid, status.pid);      // [確認_正常系] - status.pid が kScriptedPid であること。
    EXPECT_EQ(2U, status.start_count);        // [確認_正常系] - status.start_count が 2 であること。

    // [確認_正常系] - status.last_exit.kind が CPLAT_PROCESS_EXIT_KIND_ABNORMAL であること。
    EXPECT_EQ(CPLAT_PROCESS_EXIT_KIND_ABNORMAL, status.last_exit.kind);

    // [確認_正常系] - status.last_exit.exit_code が EXIT_FAILURE であること。
    EXPECT_EQ(EXIT_FAILURE, status.last_exit.exit_code);

    // [確認_正常系] - status.last_exit.abnormal_code が kScriptedAbnormalCode であること。
    EXPECT_EQ(kScriptedAbnormalCode, status.last_exit.abnormal_code);
}

// 子の起動の指示で、状態の格納先が nullptr の場合に、復号を省いて CPLAT_OK を返すことを確認する。
TEST_F(orchestratorClientTest, ChildStartWithoutStatusOutSucceeds)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]

    // Act
    // [手順] - status_out に nullptr を指定して pos_orch_child_start() を呼び出す。
    const int rc = pos_orch_child_start(&config_, 1U, nullptr, span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc); // [確認_正常系] - pos_orch_child_start() の戻り値が CPLAT_OK であること。
    // [確認_正常系] - g_last_method.load() の戻り値が POS_ORCH_METHOD_CHILD_START であること。
    EXPECT_EQ(POS_ORCH_METHOD_CHILD_START, g_last_method.load());
    EXPECT_EQ(1U, g_last_child_id.load()); // [確認_正常系] - g_last_child_id.load() の戻り値が 1 であること。
}

// 直近の終了の値の 3 つの種別を、28 バイトの電文へ符号化し、同じ値へ復号することを確認する。
// pos-req: id=POS-ORCHESTRATION-FUNC-005; uuid=5bf8f456-00c9-48d4-9ddb-a2eab924cf12
TEST_F(orchestratorClientTest, StatusPayloadRoundTripsLastExit)
{
    // Arrange
    const cplat_process_exit_status last_exits[3] = {
        {CPLAT_PROCESS_EXIT_KIND_NONE, EXIT_FAILURE, 0U},
        {CPLAT_PROCESS_EXIT_KIND_EXITED, -2, 0U}, // [状態] - 終了コードに負の値を使い、符号が保たれることを確かめる。
        {CPLAT_PROCESS_EXIT_KIND_ABNORMAL, EXIT_FAILURE, kScriptedAbnormalCode},
    };

    for (const cplat_process_exit_status &last_exit : last_exits)
    {
        uint8_t payload[POS_ORCH_STATUS_PAYLOAD_SIZE] = {};
        pos_child_status source{};
        source.child_id = 2U;
        source.state = POS_CHILD_STATE_CRASHED;
        source.start_count = 1U;
        source.last_exit = last_exit;
        pos_child_status decoded{};

        // Act
        pos_orch_encode_status(&source, payload); // [手順] - 子の状態を符号化する。

        // [手順] - 符号化した電文を復号する。
        const int rc = pos_orch_decode_status(payload, sizeof(payload), &decoded);

        // Assert
        EXPECT_EQ(28U, sizeof(payload)); // [確認_正常系 回数=3] - 電文の長さが 28 バイトであること。
        EXPECT_EQ(CPLAT_OK, rc); // [確認_正常系 回数=3] - pos_orch_decode_status() の戻り値が CPLAT_OK であること。

        // [確認_正常系 回数=3] - 位置 16 に、終わり方の種別があること。
        EXPECT_EQ(static_cast<uint32_t>(last_exit.kind), pos_orch_decode_u32(payload + 16U));

        // [確認_正常系 回数=3] - 位置 20 に、終了コードがあること。
        EXPECT_EQ(static_cast<uint32_t>(last_exit.exit_code), pos_orch_decode_u32(payload + 20U));

        // [確認_正常系 回数=3] - 位置 24 に、異常終了の値があること。
        EXPECT_EQ(last_exit.abnormal_code, pos_orch_decode_u32(payload + 24U));
        EXPECT_EQ(last_exit.kind, decoded.last_exit.kind); // [確認_正常系 回数=3] - 種別が元の値と一致すること。

        // [確認_正常系 回数=3] - 終了コードが元の値と一致すること。
        EXPECT_EQ(last_exit.exit_code, decoded.last_exit.exit_code);

        // [確認_正常系 回数=3] - 異常終了の値が元の値と一致すること。
        EXPECT_EQ(last_exit.abnormal_code, decoded.last_exit.abnormal_code);
    }
}

// 子の状態取得の指示で、応答が 24 バイトの場合と、終わり方の種別が範囲外の 3 の場合に、CPLAT_ERR_CORRUPT_DATA を
// 返すことを確認する。
// pos-req: id=POS-ORCHESTRATION-FUNC-005; uuid=5bf8f456-00c9-48d4-9ddb-a2eab924cf12
TEST_F(orchestratorClientTest, ChildStatusRejectsMalformedLastExit)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]
    pos_child_status status{};

    // Act
    g_mode.store(static_cast<int>(handler_mode::old_status));

    // [手順] - 親の処理側の関数が 24 バイトの電文を返す状態で、pos_orch_child_status() を呼び出す。
    const int old_rc = pos_orch_child_status(&config_, 1U, &status, span_ms(10000), nullptr);
    g_mode.store(static_cast<int>(handler_mode::unknown_kind));

    // [手順] - 親の処理側の関数が種別 3 の電文を返す状態で、pos_orch_child_status() を呼び出す。
    const int kind_rc = pos_orch_child_status(&config_, 1U, &status, span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_CORRUPT_DATA, old_rc);  // [確認_異常系] - 24 バイトの電文を拒否すること。
    EXPECT_EQ(CPLAT_ERR_CORRUPT_DATA, kind_rc); // [確認_異常系] - 種別 3 の電文を拒否すること。
}

// 子の状態取得の指示で、応答の長さが子の状態に満たない場合に CPLAT_ERR_CORRUPT_DATA を返すことを確認する。
TEST_F(orchestratorClientTest, ChildStatusRejectsShortStatusResponse)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]
    g_mode.store(
        static_cast<int>(handler_mode::short_response)); // [状態] - 親の処理側の関数が 4 バイトの応答を返すようにする。
    pos_child_status status{};

    // Act
    // [手順] - 子 ID 1 を指定して pos_orch_child_status() を呼び出す。
    const int rc = pos_orch_child_status(&config_, 1U, &status, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_status() の戻り値が CPLAT_ERR_CORRUPT_DATA であること。
    EXPECT_EQ(CPLAT_ERR_CORRUPT_DATA, rc);
}

// 子の状態取得の指示で、状態の格納先が nullptr の場合に、要求を送らずに CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, ChildStatusRejectsNullStatusOut)
{
    // Arrange
    StartParentServer(); // [サブ手順参照 名前=orchestratorClientTest.StartParentServer]

    // Act
    // [手順] - status_out に nullptr を指定して pos_orch_child_status() を呼び出す。
    const int rc = pos_orch_child_status(&config_, 1U, nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_status() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc);
    EXPECT_EQ(0, g_handler_calls.load()); // [確認_異常系] - g_handler_calls.load() の戻り値が 0 であること。
}

// 単発接続のエコー バックで、範囲外の子 ID に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
// pos-req: id=POS-ORCHESTRATION-CONS-001; uuid=3cd78def-4397-446a-ad6d-f7a60a50d122
TEST_F(orchestratorClientTest, ChildEchoRejectsOutOfRangeChildId)
{
    // Arrange
    char echo[16] = {};

    // Act
    // [手順] - 子 ID 4 を指定して pos_orch_child_echo() を呼び出す。
    const int rc = pos_orch_child_echo(&config_, 4U, "abc", echo, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_echo() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc);
}

// 単発接続のエコー バックで、子が待ち受けていない場合に、接続の失敗を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoReturnsOpenFailureWithoutChild)
{
    // Arrange
    char echo[16] = {};

    // Act
    // [手順] - 子 1 が待ち受けていない状態で pos_orch_child_echo() を呼び出す。
    const int rc = pos_orch_child_echo(&config_, 1U, "abc", echo, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // Assert
    EXPECT_NE(CPLAT_OK, rc); // [確認_異常系] - pos_orch_child_echo() の戻り値が CPLAT_OK 以外であること。
}

// 単発接続のエコー バックで、子 1 へ接続し、返却文字列と応答元の子 ID、PID、長さを返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoReturnsEchoFromChild)
{
    // Arrange
    StartChildServer(); // [サブ手順参照 名前=orchestratorClientTest.StartChildServer]
    char echo[16] = {};
    pos_child_echo_result result{};

    // Act
    // [手順] - 子 ID 1 と "hello" を指定して pos_orch_child_echo() を呼び出す。
    const int rc = pos_orch_child_echo(&config_, 1U, "hello", echo, sizeof(echo), &result, span_ms(10000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);                   // [確認_正常系] - pos_orch_child_echo() の戻り値が CPLAT_OK であること。
    EXPECT_STREQ("hello", echo);               // [確認_正常系] - echo が "hello" であること。
    EXPECT_EQ(1U, result.child_id);            // [確認_正常系] - result.child_id が 1 であること。
    EXPECT_EQ(kScriptedPid, result.child_pid); // [確認_正常系] - result.child_pid が kScriptedPid であること。
    EXPECT_EQ(5U, result.message_len);         // [確認_正常系] - result.message_len が 5 であること。
}

// 持続接続のエコー バックで、クライアント、文字列、返却先の不正に、要求を送らずに CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientRejectsInvalidArguments)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]
    char echo[16] = {};
    pos_child_echo_result result{};
    result.child_id = 9U; // [状態] - result の child_id に 9 を書き込んでおく。

    // Act
    // [手順] - client に nullptr を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc_null_client =
        pos_orch_child_echo_with_client(nullptr, "abc", echo, sizeof(echo), &result, span_ms(10000), nullptr);

    // [手順] - message に nullptr を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc_null_message =
        pos_orch_child_echo_with_client(child_client_, nullptr, echo, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // [手順] - echo_buffer に nullptr、echo_buffer_size に 16 を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc_null_buffer =
        pos_orch_child_echo_with_client(child_client_, "abc", nullptr, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - client が nullptr の pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_client);
    // [確認_異常系] - result.child_id が 0 であること。(失敗時も result_out を初期化したことの確認)
    EXPECT_EQ(0U, result.child_id);

    // [確認_異常系] - message が nullptr の pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_message);

    // [確認_異常系] - echo_buffer が nullptr の pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_buffer);
    EXPECT_EQ(0, g_handler_calls.load()); // [確認_異常系] - g_handler_calls.load() の戻り値が 0 であること。
}

// 持続接続のエコー バックで、上限 (最大ペイロード長から識別情報の長さを引いた値) を超える文字列に、要求を送らずに CPLAT_ERR_LIMIT_EXCEEDED を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientRejectsTooLongMessage)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]

    // [状態] - 上限より 1 バイト長い文字列を用意する。
    const std::string message(CPLAT_IPC_DEFAULT_MAX_PAYLOAD_SIZE - POS_ORCH_IDENTITY_PAYLOAD_SIZE + 1U, 'x');

    // Act
    // [手順] - 上限より 1 バイト長い文字列を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc =
        pos_orch_child_echo_with_client(child_client_, message.c_str(), nullptr, 0U, nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_LIMIT_EXCEEDED であること。
    EXPECT_EQ(CPLAT_ERR_LIMIT_EXCEEDED, rc);
    EXPECT_EQ(0, g_handler_calls.load()); // [確認_異常系] - g_handler_calls.load() の戻り値が 0 であること。
}

// 持続接続のエコー バックで、空文字列を送り、返却先がない場合と 1 バイトの返却先の場合に、メタ情報と空文字列を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientEchoesEmptyMessage)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]
    char echo[1] = {'z'};
    pos_child_echo_result result_without_buffer{};
    pos_child_echo_result result_with_buffer{};

    // Act
    // [手順] - 空文字列と、echo_buffer に nullptr、echo_buffer_size に 0 を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc_without_buffer = pos_orch_child_echo_with_client(child_client_, "", nullptr, 0U,
                                                                  &result_without_buffer, span_ms(10000), nullptr);

    // [手順] - 空文字列と 1 バイトの echo を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc_with_buffer = pos_orch_child_echo_with_client(child_client_, "", echo, sizeof(echo),
                                                               &result_with_buffer, span_ms(10000), nullptr);

    // Assert
    // [確認_正常系] - 返却先がない pos_orch_child_echo_with_client() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, rc_without_buffer);
    EXPECT_EQ(1U, result_without_buffer.child_id); // [確認_正常系] - result_without_buffer.child_id が 1 であること。

    // [確認_正常系] - result_without_buffer.child_pid が kScriptedPid であること。
    EXPECT_EQ(kScriptedPid, result_without_buffer.child_pid);
    // [確認_正常系] - result_without_buffer.message_len が 0 であること。
    EXPECT_EQ(0U, result_without_buffer.message_len);

    // [確認_正常系] - 1 バイトの返却先の pos_orch_child_echo_with_client() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, rc_with_buffer);
    EXPECT_EQ('\0', echo[0]);                      // [確認_正常系] - echo[0] が '\0' であること。
    EXPECT_EQ(0U, result_with_buffer.message_len); // [確認_正常系] - result_with_buffer.message_len が 0 であること。
    EXPECT_EQ(2, g_handler_calls.load());          // [確認_正常系] - g_handler_calls.load() の戻り値が 2 であること。
}

// 持続接続のエコー バックで、処理側の結果 CPLAT_ERR_BUSY をそのまま返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientReturnsHandlerErrorStatus)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]
    g_mode.store(
        static_cast<int>(handler_mode::error_status)); // [状態] - 子の処理側の関数が CPLAT_ERR_BUSY を返すようにする。
    char echo[16] = {};

    // Act
    // [手順] - "abc" を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc =
        pos_orch_child_echo_with_client(child_client_, "abc", echo, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_BUSY であること。
    EXPECT_EQ(CPLAT_ERR_BUSY, rc);
    EXPECT_EQ(1, g_handler_calls.load()); // [確認_異常系] - g_handler_calls.load() の戻り値が 1 であること。
}

// 持続接続のエコー バックで、応答が受信バッファーより長い場合に、IPC 層の CPLAT_ERR_BUFFER_TOO_SMALL を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientReturnsIpcFailureForOversizedResponse)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]
    g_mode.store(static_cast<int>(
        handler_mode::oversized)); // [状態] - 子の処理側の関数が要求より 1 バイト長い応答を返すようにする。
    char echo[16] = {};

    // Act
    // [手順] - "abc" を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc =
        pos_orch_child_echo_with_client(child_client_, "abc", echo, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_BUFFER_TOO_SMALL であること。
    EXPECT_EQ(CPLAT_ERR_BUFFER_TOO_SMALL, rc);
}

// 持続接続のエコー バックで、応答が子の識別情報の長さに満たない場合に CPLAT_ERR_CORRUPT_DATA を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientRejectsShortResponse)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]
    g_mode.store(
        static_cast<int>(handler_mode::short_response)); // [状態] - 子の処理側の関数が 4 バイトの応答を返すようにする。
    char echo[16] = {};

    // Act
    // [手順] - "abc" を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc =
        pos_orch_child_echo_with_client(child_client_, "abc", echo, sizeof(echo), nullptr, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_CORRUPT_DATA であること。
    EXPECT_EQ(CPLAT_ERR_CORRUPT_DATA, rc);
}

// 持続接続のエコー バックで、返却先が終端を含めて足りない場合に、メタ情報を格納して CPLAT_ERR_BUFFER_TOO_SMALL を返すことを確認する。
TEST_F(orchestratorClientTest, ChildEchoWithClientRejectsSmallEchoBuffer)
{
    // Arrange
    OpenChildClient(); // [サブ手順参照 名前=orchestratorClientTest.OpenChildClient]
    char echo[3] = {};
    pos_child_echo_result result{};

    // Act
    // [手順] - "abc" と 3 バイトの echo を指定して pos_orch_child_echo_with_client() を呼び出す。
    const int rc =
        pos_orch_child_echo_with_client(child_client_, "abc", echo, sizeof(echo), &result, span_ms(10000), nullptr);

    // Assert
    // [確認_異常系] - pos_orch_child_echo_with_client() の戻り値が CPLAT_ERR_BUFFER_TOO_SMALL であること。
    EXPECT_EQ(CPLAT_ERR_BUFFER_TOO_SMALL, rc);
    // [確認_異常系] - result.message_len が 3 であること。(必要な長さを返したことの確認)
    EXPECT_EQ(3U, result.message_len);
}

// 子の状態の名前の変換で、6 つの状態の名前と、範囲外の値の "UNKNOWN" を返すことを確認する。
TEST_F(orchestratorClientTest, ChildStateNameReturnsNames)
{
    // Arrange

    // Act
    // [手順] - 6 つの状態と範囲外の値 POS_CHILD_STATE_EXITED + 1 を順に指定して pos_orch_child_state_name() を呼び出す。
    const std::string stopped = pos_orch_child_state_name(POS_CHILD_STATE_STOPPED);
    const std::string starting = pos_orch_child_state_name(POS_CHILD_STATE_STARTING);
    const std::string running = pos_orch_child_state_name(POS_CHILD_STATE_RUNNING);
    const std::string stopping = pos_orch_child_state_name(POS_CHILD_STATE_STOPPING);
    const std::string crashed = pos_orch_child_state_name(POS_CHILD_STATE_CRASHED);
    const std::string exited = pos_orch_child_state_name(POS_CHILD_STATE_EXITED);
    const std::string unknown = pos_orch_child_state_name(static_cast<pos_child_state>(POS_CHILD_STATE_EXITED + 1));

    // Assert
    EXPECT_EQ("STOPPED", stopped);   // [確認_正常系] - stopped が "STOPPED" であること。
    EXPECT_EQ("STARTING", starting); // [確認_正常系] - starting が "STARTING" であること。
    EXPECT_EQ("RUNNING", running);   // [確認_正常系] - running が "RUNNING" であること。
    EXPECT_EQ("STOPPING", stopping); // [確認_正常系] - stopping が "STOPPING" であること。
    EXPECT_EQ("CRASHED", crashed);   // [確認_正常系] - crashed が "CRASHED" であること。
    EXPECT_EQ("EXITED", exited);     // [確認_正常系] - exited が "EXITED" であること。
    EXPECT_EQ("UNKNOWN", unknown);   // [確認_異常系] - unknown が "UNKNOWN" であること。
}

// 空間スコープの解析で、"user" と "custom" を変換し、nullptr と未知の文字列に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
TEST_F(orchestratorClientTest, ParseScopeAcceptsKnownNames)
{
    // Arrange
    cplat_ipc_scope user_scope = CPLAT_IPC_SCOPE_CUSTOM;
    cplat_ipc_scope custom_scope = CPLAT_IPC_SCOPE_USER;
    cplat_ipc_scope unused = CPLAT_IPC_SCOPE_USER;

    // Act
    const int rc_user =
        pos_orch_parse_scope("user", &user_scope); // [手順] - "user" を指定して pos_orch_parse_scope() を呼び出す。
    const int rc_custom = pos_orch_parse_scope(
        "custom", &custom_scope); // [手順] - "custom" を指定して pos_orch_parse_scope() を呼び出す。
    const int rc_unknown =
        pos_orch_parse_scope("system", &unused); // [手順] - "system" を指定して pos_orch_parse_scope() を呼び出す。
    const int rc_null_value = pos_orch_parse_scope(
        nullptr, &unused); // [手順] - value に nullptr を指定して pos_orch_parse_scope() を呼び出す。
    const int rc_null_out = pos_orch_parse_scope(
        "user", nullptr); // [手順] - scope_out に nullptr を指定して pos_orch_parse_scope() を呼び出す。

    // Assert
    EXPECT_EQ(CPLAT_OK, rc_user); // [確認_正常系] - "user" の pos_orch_parse_scope() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_IPC_SCOPE_USER, user_scope); // [確認_正常系] - user_scope が CPLAT_IPC_SCOPE_USER であること。
    // [確認_正常系] - "custom" の pos_orch_parse_scope() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, rc_custom);
    EXPECT_EQ(CPLAT_IPC_SCOPE_CUSTOM,
              custom_scope); // [確認_正常系] - custom_scope が CPLAT_IPC_SCOPE_CUSTOM であること。

    // [確認_異常系] - "system" の pos_orch_parse_scope() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_unknown);

    // [確認_異常系] - value が nullptr の pos_orch_parse_scope() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_value);

    // [確認_異常系] - scope_out が nullptr の pos_orch_parse_scope() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, rc_null_out);
}
