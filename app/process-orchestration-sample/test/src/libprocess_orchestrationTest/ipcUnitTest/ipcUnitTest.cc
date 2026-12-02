#include <cplat/base/platform.h>
#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/runtime/process.h>
#include <cplat/sync/sync.h>
#include <process_orchestration/ipc.h>

#if defined(PLATFORM_WINDOWS)
    #define _HAS_STD_BYTE 0
#endif
#include <testfw.h>

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#if defined(PLATFORM_LINUX)
    #include <sys/socket.h>
    #include <sys/un.h>
    #include <unistd.h>
#endif

namespace
{

constexpr uint32_t kMethodEcho = 0x1001U;
constexpr uint32_t kMethodSlow = 0x1002U;
constexpr uint32_t kMethodUnregistered = 0x1999U;
constexpr uint32_t kMethodHandlerTimeout = 0x1003U;
constexpr uint32_t kMethodBlock = 0x1004U;

std::atomic<uint32_t> g_seq{1U};

cplat_timespan span_ms(int64_t milliseconds)
{
    cplat_timespan value{};
    EXPECT_EQ(CPLAT_OK, cplat_timespan_from_milliseconds(milliseconds, &value));
    return value;
}

int echo_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                 size_t response_capacity, size_t *response_size_out, void *user_context)
{
    (void)method_id;
    (void)user_context;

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

int slow_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                 size_t response_capacity, size_t *response_size_out, void *user_context)
{
    (void)method_id;
    (void)request_data;
    (void)request_size;
    (void)response_buffer;
    (void)response_capacity;
    (void)user_context;
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    *response_size_out = 0U;

    return CPLAT_OK;
}

// 処理側の関数が、IPC 層と同じ値の結果コード (CPLAT_ERR_TIMEOUT) を返す。
int handler_timeout_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                            size_t response_capacity, size_t *response_size_out, void *user_context)
{
    (void)method_id;
    (void)request_data;
    (void)request_size;
    (void)response_buffer;
    (void)response_capacity;
    (void)user_context;
    *response_size_out = 0U;

    return CPLAT_ERR_TIMEOUT;
}

// 解除されるまで戻らない処理側の関数。user_context は std::atomic<bool> の解除フラグ。
int block_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                  size_t response_capacity, size_t *response_size_out, void *user_context)
{
    auto *released = static_cast<std::atomic<bool> *>(user_context);
    (void)method_id;
    (void)request_data;
    (void)request_size;
    (void)response_buffer;
    (void)response_capacity;

    while (!released->load())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    *response_size_out = 0U;

    return CPLAT_OK;
}

int64_t elapsed_ms_since(std::chrono::steady_clock::time_point start)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
}

class IpcBackendTest : public ::testing::TestWithParam<pos_ipc_backend>
{
  protected:
    void SetUp() override
    {
        const uint32_t id = g_seq.fetch_add(1U);
        const uint32_t pid = cplat_process_get_pid();
        std::filesystem::path base =
            std::filesystem::temp_directory_path() / ("pos_u_" + std::to_string(pid) + "_" + std::to_string(id));
        std::error_code ec;
        std::filesystem::create_directories(base, ec);
        base_dir_ = base.string();
        instance_ = "i" + std::to_string(id);
    }

    void TearDown() override
    {
        std::error_code ec;
        std::filesystem::remove_all(base_dir_, ec);
    }

    pos_ipc_endpoint make_endpoint(const char *target) const
    {
        pos_ipc_endpoint ep{};
        ep.scope = POS_IPC_SCOPE_CUSTOM;
        ep.backend = GetParam();
        ep.namespace_name = "pos";
        ep.instance_name = instance_.c_str();
        ep.target_name = target;
        ep.custom_dir = base_dir_.c_str();

        return ep;
    }

    std::string base_dir_;
    std::string instance_;
};

// 単発接続および持続接続での空・小・大ペイロード往復を確認する。
TEST_P(IpcBackendTest, OneshotAndPersistentCalls)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("svc");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK,
              pos_ipc_server_create(&ep, nullptr, &server, nullptr)); // [状態確認] - サーバー生成が成功すること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr)); // [状態確認] - サーバー起動が成功すること。

    // Act & Assert (単発接続: 空ペイロードとバイナリ ペイロード)
    size_t resp_len = 99U;
    EXPECT_EQ(CPLAT_OK,
              pos_ipc_call(&ep, kMethodEcho, nullptr, 0U, nullptr, 0U, &resp_len, nullptr, span_ms(2000), nullptr));
    // [確認_正常系] - 空ペイロードの単発要求が成功すること。
    EXPECT_EQ(0U, resp_len); // [確認_正常系] - 空ペイロード応答長が 0 であること。

    std::vector<uint8_t> big_req(16384U);

    for (size_t i = 0U; i < big_req.size(); ++i)
    {
        big_req[i] = static_cast<uint8_t>((i * 31U) & 0xFFU);
    }

    std::vector<uint8_t> big_resp(big_req.size(), 0U);
    EXPECT_EQ(CPLAT_OK, pos_ipc_call(&ep, kMethodEcho, big_req.data(), big_req.size(), big_resp.data(), big_resp.size(),
                                     &resp_len, nullptr, span_ms(2000), nullptr));
    // [確認_正常系] - 16 KiB バイナリ ペイロードの単発要求が成功すること。
    EXPECT_EQ(big_req.size(), resp_len); // [確認_正常系] - 応答サイズが一致すること。
    EXPECT_EQ(big_req, big_resp);        // [確認_正常系] - 応答ペイロードが完全一致すること。

    // Act & Assert (持続接続での反復呼び出し)
    pos_ipc_client *client = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &client, nullptr)); // [手順] - 持続接続を開く。
    // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。

    for (int i = 0; i < 10; ++i)
    {
        const std::string msg = "persistent-msg-" + std::to_string(i);
        char buf[64] = {};
        size_t out_len = 0U;
        EXPECT_EQ(CPLAT_OK, pos_ipc_client_call(client, kMethodEcho, msg.data(), msg.size(), buf, sizeof(buf), &out_len,
                                                nullptr, span_ms(2000), nullptr));
        // [確認_正常系] - 持続接続上の連続要求がすべて成功すること。
        EXPECT_EQ(msg, std::string(buf, out_len)); // [確認_正常系] - エコー応答が一致すること。
    }

    pos_ipc_client_close(client);
    pos_ipc_server_dispose(server);
}

// 同一持続ハンドルへの複数スレッド呼び出しと複数クライアント並行呼び出しを確認する。
TEST_P(IpcBackendTest, ConcurrentSharedPersistentAndMultiClients)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("conc");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    pos_ipc_client *shared_client = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &shared_client, nullptr));
    // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。

    // Act
    std::atomic<int> failures{0};
    std::vector<std::thread> threads;

    for (size_t t = 0U; t < 4U; ++t)
    {
        threads.emplace_back(
            [shared_client, &failures, t]()
            {
                for (int i = 0; i < 15; ++i)
                {
                    const std::string msg = "shared-" + std::to_string(t) + "-" + std::to_string(i);
                    char buf[64] = {};
                    size_t out_len = 0U;
                    int rc = pos_ipc_client_call(shared_client, kMethodEcho, msg.data(), msg.size(), buf, sizeof(buf),
                                                 &out_len, nullptr, span_ms(2000), nullptr);
                    if ((rc != CPLAT_OK) || (std::string(buf, out_len) != msg))
                    {
                        failures.fetch_add(1);
                    }
                }
            });
    }

    for (size_t t = 0U; t < 4U; ++t)
    {
        threads.emplace_back(
            [&ep, &failures, t]()
            {
                for (int i = 0; i < 10; ++i)
                {
                    const std::string msg = "oneshot-" + std::to_string(t) + "-" + std::to_string(i);
                    char buf[64] = {};
                    size_t out_len = 0U;
                    int rc = pos_ipc_call(&ep, kMethodEcho, msg.data(), msg.size(), buf, sizeof(buf), &out_len, nullptr,
                                          span_ms(2000), nullptr);
                    if ((rc != CPLAT_OK) || (std::string(buf, out_len) != msg))
                    {
                        failures.fetch_add(1);
                    }
                }
            });
    }

    for (auto &th : threads)
    {
        th.join();
    }

    // Assert
    EXPECT_EQ(0, failures.load()); // [確認_正常系] - 共有持続接続と並行単発接続で全要求が成功すること。

    pos_ipc_client_close(shared_client);
    pos_ipc_server_dispose(server);
}

// ワーカー数を超えるアイドル持続接続が保持されていても新規要求が飢餓しないことを確認する。
TEST_P(IpcBackendTest, ManyIdlePersistentConnectionsDoNotStarveWorkers)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("idle");
    pos_ipc_server_options opts{};
    opts.worker_count = 2U;
    opts.max_connections = 16U;
    opts.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE;
    opts.idle_timeout.value = span_ms(10000);
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &opts, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    std::vector<pos_ipc_client *> idle_clients;

    for (int i = 0; i < 8; ++i)
    {
        pos_ipc_client *c = nullptr;
        ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &c,
                                                nullptr)); // [手順] - ワーカー数 2 の 4 倍の持続接続を張る。
        // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。
        idle_clients.push_back(c);
    }

    // Act
    const char *msg = "not-starved";
    char buf[32] = {};
    size_t out_len = 0U;
    const int rc = pos_ipc_call(&ep, kMethodEcho, msg, std::strlen(msg), buf, sizeof(buf), &out_len, nullptr,
                                span_ms(2000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc); // [確認_正常系] - 8 本のアイドル持続接続が存在しても新規要求が応答すること。
    EXPECT_EQ(std::string(msg), std::string(buf, out_len)); // [確認_正常系] - 応答内容が一致すること。

    for (pos_ipc_client *c : idle_clients)
    {
        pos_ipc_client_close(c);
    }

    pos_ipc_server_dispose(server);
}

// アイドル タイムアウト超過で持続接続がサーバー側から切断された後も、次の呼び出しで接続し直して成功することを確認する。
// pos-req: id=POS-IPC-QUAL-005; uuid=b5fbe1ab-1317-4518-aeb9-40c101b1ba99
TEST_P(IpcBackendTest, IdleTimeoutDisconnectsAndClientReconnects)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("sweep");
    pos_ipc_server_options opts{};
    opts.worker_count = 2U;
    opts.max_connections = 8U;
    opts.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE;
    opts.idle_timeout.value = span_ms(200);
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &opts, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    pos_ipc_client *client = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &client, nullptr));
    // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。

    // Act
    std::this_thread::sleep_for(
        std::chrono::milliseconds(500)); // [手順] - アイドル期限 200 ms を超過するまで待機する。
    const char *msg = "after-idle";
    char buf[32] = {};
    size_t out_len = 0U;
    int status = -1;
    const int rc = pos_ipc_client_call(client, kMethodEcho, msg, std::strlen(msg), buf, sizeof(buf), &out_len, &status,
                                       span_ms(1000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);     // [確認_正常系] - アイドル切断後の呼び出しで、送信の前に接続し直して成功すること。
    EXPECT_EQ(CPLAT_OK, status); // [確認_正常系] - 処理側の結果が status_out へ格納されること。
    EXPECT_EQ(std::string(msg), std::string(buf, out_len)); // [確認_正常系] - 応答内容が一致すること。

    pos_ipc_client_close(client);
    pos_ipc_server_dispose(server);
}

// 異常系・境界条件 (不在、未登録メソッド、タイムアウト、バッファー不足と持続接続維持、二重起動拒否) を確認する。
TEST_P(IpcBackendTest, ErrorAndBoundaryCases)
{
    // Arrange
    const pos_ipc_endpoint missing_ep = make_endpoint("missing");
    char buf[32] = {};
    size_t out_len = 0U;

    // Act & Assert (接続先不在)
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND, pos_ipc_call(&missing_ep, kMethodEcho, "a", 1U, buf, sizeof(buf), &out_len, nullptr,
                                                span_ms(500), nullptr));
    // [確認_異常系] - 接続先不在時に CPLAT_ERR_NOT_FOUND を返すこと。

    const pos_ipc_endpoint ep = make_endpoint("err");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodSlow, slow_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    // 二重起動拒否
    pos_ipc_server *dup_server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &dup_server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_ERR_BUSY, pos_ipc_server_start(dup_server, nullptr));
    // [確認_異常系] - 稼働中エンドポイントへの二重起動が CPLAT_ERR_BUSY で拒否されること。
    pos_ipc_server_dispose(dup_server);

    // 未登録メソッド
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND, pos_ipc_call(&ep, kMethodUnregistered, nullptr, 0U, buf, sizeof(buf), &out_len,
                                                nullptr, span_ms(1000), nullptr));
    // [確認_異常系] - 未登録メソッド呼び出しが CPLAT_ERR_NOT_FOUND を返すこと。

    // タイムアウト
    EXPECT_EQ(CPLAT_ERR_TIMEOUT,
              pos_ipc_call(&ep, kMethodSlow, nullptr, 0U, buf, sizeof(buf), &out_len, nullptr, span_ms(50), nullptr));
    // [確認_異常系] - 応答遅延時に CPLAT_ERR_TIMEOUT を返すこと。

    // 応答バッファー不足と持続接続の維持
    pos_ipc_client *client = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &client, nullptr));
    // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。
    const char *long_msg = "0123456789ABCDEF";
    char small_buf[4] = {};
    EXPECT_EQ(CPLAT_ERR_BUFFER_TOO_SMALL,
              pos_ipc_client_call(client, kMethodEcho, long_msg, std::strlen(long_msg), small_buf, sizeof(small_buf),
                                  &out_len, nullptr, span_ms(2000), nullptr));
    // [確認_異常系] - 応答バッファー不足時に CPLAT_ERR_BUFFER_TOO_SMALL を返すこと。
    EXPECT_EQ(std::strlen(long_msg), out_len); // [確認_異常系] - 必要な応答バイト数が通知されること。

    EXPECT_EQ(CPLAT_OK, pos_ipc_client_call(client, kMethodEcho, "ok", 2U, buf, sizeof(buf), &out_len, nullptr,
                                            span_ms(2000), nullptr));
    // [確認_正常系] - バッファー不足後も持続接続が破損せず後続要求が成功すること。
    EXPECT_EQ(std::string("ok"), std::string(buf, out_len));
    // [確認_正常系] - std::string(buf, out_len) が "ok" であること。

    pos_ipc_client_close(client);
    pos_ipc_server_dispose(server);
}

// 持続接続で応答待ちが期限切れになった後、次の呼び出しが前の要求の応答を受け取らないことを確認する。
// pos-req: id=POS-IPC-FUNC-002; uuid=8d371e45-04b1-4607-9d59-c9bf0c053c7e
TEST_P(IpcBackendTest, PersistentCallAfterTimeoutGetsOwnResponse)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("desync");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodSlow, slow_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。
    pos_ipc_client *client = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &client, nullptr));
    // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。

    // Act
    char buf[32] = {};
    size_t out_len = 0U;
    int status = -1;
    const int timeout_rc = pos_ipc_client_call(client, kMethodSlow, nullptr, 0U, buf, sizeof(buf), &out_len, &status,
                                               span_ms(50), nullptr);
    std::this_thread::sleep_for(
        std::chrono::milliseconds(400)); // [手順] - 遅延した前の要求の応答が、サーバーから届くまで待機する。
    const int next_rc = pos_ipc_client_call(client, kMethodEcho, "next", 4U, buf, sizeof(buf), &out_len, &status,
                                            span_ms(2000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, timeout_rc); // [確認_異常系] - 応答待ちの期限切れで CPLAT_ERR_TIMEOUT を返すこと。
    EXPECT_EQ(CPLAT_OK, next_rc);             // [確認_正常系] - 期限切れの後の呼び出しが成功すること。
    EXPECT_EQ(std::string("next"),
              std::string(buf, out_len)); // [確認_正常系] - 前の要求ではなく、自身の要求の応答を受け取ること。

    pos_ipc_client_close(client);
    pos_ipc_server_dispose(server);
}

// timeout が、接続から応答の受信までの呼び出し全体の期限であることを確認する。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_P(IpcBackendTest, TimeoutCoversWholeCall)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("deadline");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodSlow, slow_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    // Act
    const auto start = std::chrono::steady_clock::now();
    const int rc = pos_ipc_call(&ep, kMethodSlow, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(100), nullptr);
    const int64_t elapsed = elapsed_ms_since(start);

    // Assert
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, rc); // [確認_異常系] - 応答の遅延で CPLAT_ERR_TIMEOUT を返すこと。
    EXPECT_LT(elapsed, 250);          // [確認_異常系] - 指定した 100 ms の期限から大きく遅れずに戻ること。

    pos_ipc_server_dispose(server);
}

// IPC の待機時間は、無期限または正規形の非負時間だけを受け付ける。
TEST_P(IpcBackendTest, RejectsInvalidTimeoutSpans)
{
    const pos_ipc_endpoint ep = make_endpoint("invalid-timeout");
    const cplat_timespan negative = span_ms(-1);
    const cplat_timespan infinite_span = cplat_timespan_infinity();
    const cplat_timespan zero_span = cplat_timespan_zero();
    const cplat_timespan non_normalized = {0, 1000000000};
    pos_ipc_server_options options{};
    pos_ipc_server *server = nullptr;
    pos_ipc_client *client = nullptr;

    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT,
              pos_ipc_call(&ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, negative, nullptr));
    // [確認_異常系] - 負の待機時間を指定した pos_ipc_call() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT,
              pos_ipc_call(&ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, non_normalized, nullptr));
    // [確認_異常系] - 正規形でない待機時間を指定した pos_ipc_call() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, pos_ipc_client_open(&ep, negative, &client, nullptr));
    // [確認_異常系] - 負の待機時間を指定した pos_ipc_client_open() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(nullptr, client);
    // [確認_異常系] - client が nullptr であること。

    options.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE; // [手順] - アイドルを「値」にする。
    options.idle_timeout.value = infinite_span;                  // [手順] - アイドルに無期限を指定する。
    EXPECT_EQ(
        CPLAT_ERR_INVALID_ARGUMENT,
        pos_ipc_server_create(&ep, &options, &server, nullptr)); // [確認_異常系] - 無期限のアイドルを拒否すること。
    EXPECT_EQ(nullptr, server);                                  // [確認_異常系] - server が生成されないこと。

    options = {};                                                // [手順] - options をゼロ初期化し直す。
    options.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE; // [手順] - アイドルを「値」にする。
    options.idle_timeout.value = span_ms(1);                     // [手順] - アイドルに 1 ms を指定する。
    options.io_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE;   // [手順] - 入出力を「値」にする。
    options.io_timeout.value = negative;                         // [手順] - 入出力に負値を指定する。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT,
              pos_ipc_server_create(&ep, &options, &server, nullptr)); // [確認_異常系] - 負値の入出力を拒否すること。
    EXPECT_EQ(nullptr, server);                                        // [確認_異常系] - server が生成されないこと。

    options = {};                                                // [手順] - options をゼロ初期化し直す。
    options.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE; // [手順] - アイドルを「値」にする。
    options.idle_timeout.value = zero_span;                      // [手順] - アイドルに時間幅 0 を指定する。
    EXPECT_EQ(
        CPLAT_ERR_INVALID_ARGUMENT,
        pos_ipc_server_create(&ep, &options, &server, nullptr)); // [確認_異常系] - 時間幅 0 のアイドルを拒否すること。
    EXPECT_EQ(nullptr, server);                                  // [確認_異常系] - server が生成されないこと。

    options = {};                                              // [手順] - options をゼロ初期化し直す。
    options.io_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE; // [手順] - 入出力を「値」にする。
    options.io_timeout.value = zero_span;                      // [手順] - 入出力に時間幅 0 を指定する。
    EXPECT_EQ(
        CPLAT_ERR_INVALID_ARGUMENT,
        pos_ipc_server_create(&ep, &options, &server, nullptr)); // [確認_異常系] - 時間幅 0 の入出力を拒否すること。
    EXPECT_EQ(nullptr, server);                                  // [確認_異常系] - server が生成されないこと。

    options = {};                                                   // [手順] - options をゼロ初期化し直す。
    options.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_DISABLED; // [手順] - アイドルを「無効」にする。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT,
              pos_ipc_server_create(&ep, &options, &server, nullptr)); // [確認_異常系] - 無効のアイドルを拒否すること。
    EXPECT_EQ(nullptr, server);                                        // [確認_異常系] - server が生成されないこと。

    options = {}; // [手順] - options をゼロ初期化し直す。
    options.idle_timeout.control =
        static_cast<cplat_timespan_control>(3); // [手順] - アイドルに未定義の制御種別を指定する。
    EXPECT_EQ(
        CPLAT_ERR_INVALID_ARGUMENT,
        pos_ipc_server_create(&ep, &options, &server, nullptr)); // [確認_異常系] - 未定義の制御種別を拒否すること。
    EXPECT_EQ(nullptr, server);                                  // [確認_異常系] - server が生成されないこと。

    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, pos_ipc_server_stop(server, negative, nullptr));
    // [確認_異常系] - 負の待機時間を指定した pos_ipc_server_stop() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    pos_ipc_server_dispose(server);
}

// 処理側の関数の結果が status_out へ格納され、IPC 層の結果と区別されることを確認する。
// pos-req: id=POS-IPC-FUNC-003; uuid=5b9a65d6-2f20-4039-b0e4-ab8e7ea2a96a
// pos-req: id=POS-IPC-FUNC-010; uuid=96fb3211-3a00-48a7-a2df-91bb3de10f95
TEST_P(IpcBackendTest, HandlerStatusIsSeparatedFromIpcResult)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("status");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK,
              pos_ipc_server_register_handler(server, kMethodHandlerTimeout, handler_timeout_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。
    pos_ipc_client *client = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_client_open(&ep, span_ms(2000), &client, nullptr));
    // [状態確認] - pos_ipc_client_open() の戻り値が CPLAT_OK であること。

    // Act
    int status = CPLAT_OK;
    const int rc = pos_ipc_client_call(client, kMethodHandlerTimeout, nullptr, 0U, nullptr, 0U, nullptr, &status,
                                       span_ms(2000), nullptr);
    int unregistered_status = 12345;
    const int unregistered_rc = pos_ipc_client_call(client, kMethodUnregistered, nullptr, 0U, nullptr, 0U, nullptr,
                                                    &unregistered_status, span_ms(2000), nullptr);
    int after_status = CPLAT_OK;
    const int after_rc = pos_ipc_client_call(client, kMethodHandlerTimeout, nullptr, 0U, nullptr, 0U, nullptr,
                                             &after_status, span_ms(2000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);              // [確認_正常系] - 正しい応答を受け取った場合は CPLAT_OK を返すこと。
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, status); // [確認_正常系] - 処理側の結果が status_out へ格納されること。
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND,
              unregistered_rc); // [確認_異常系] - 未登録のメソッドは、IPC 層の結果として戻り値で返ること。
    EXPECT_EQ(12345,
              unregistered_status); // [確認_異常系] - 戻り値が CPLAT_OK でない場合は status_out へ書き込まないこと。
    EXPECT_EQ(CPLAT_OK, after_rc);  // [確認_正常系] - IPC 層の判定の後も、持続接続が使い続けられること。
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, after_status); // [確認_正常系] - 処理側の結果が status_out へ格納されること。

    pos_ipc_client_close(client);
    pos_ipc_server_dispose(server);
}

// 処理側の関数が戻らない場合に、停止が期限で CPLAT_ERR_TIMEOUT を返し、再度の停止で完了することを確認する。
// pos-req: id=POS-IPC-FUNC-009; uuid=9ab901b0-3c94-49c2-bb92-16b182a46879
TEST_P(IpcBackendTest, ServerStopTimesOutWhileHandlerBlocks)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("stop");
    std::atomic<bool> released{false};
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodBlock, block_handler, &released));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。
    std::thread caller(
        [&ep]()
        { (void)pos_ipc_call(&ep, kMethodBlock, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(5000), nullptr); });
    std::this_thread::sleep_for(std::chrono::milliseconds(200)); // [手順] - 処理側の関数が呼ばれるまで待機する。

    // Act
    const int first_rc = pos_ipc_server_stop(server, span_ms(200), nullptr);
    released.store(true); // [手順] - 処理側の関数を戻す。
    const int second_rc = pos_ipc_server_stop(server, span_ms(5000), nullptr);
    caller.join();

    // Assert
    EXPECT_EQ(CPLAT_ERR_TIMEOUT,
              first_rc); // [確認_異常系] - 処理側の関数が戻らない間は、停止が期限で CPLAT_ERR_TIMEOUT を返すこと。
    EXPECT_EQ(CPLAT_OK, second_rc); // [確認_正常系] - 処理側の関数が戻った後の再度の停止が成功すること。

    pos_ipc_server_dispose(server);
}

// 同じ宛先のサーバーを同時に起動した場合に、1 つだけが成功することを確認する。
// pos-req: id=POS-IPC-FUNC-008; uuid=2eff997e-37d4-4f5c-9c4c-23848b3ca98e
TEST_P(IpcBackendTest, ConcurrentServerStartAllowsOnlyOne)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("race");
    constexpr int kServers = 4;
    pos_ipc_server *servers[kServers] = {};
    int results[kServers] = {};

    for (int i = 0; i < kServers; ++i)
    {
        ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &servers[i], nullptr));
        // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    }

    // Act
    std::vector<std::thread> threads;

    for (int i = 0; i < kServers; ++i)
    {
        pos_ipc_server *target = servers[i];
        int *result = &results[i];
        threads.emplace_back([target, result]() { *result = pos_ipc_server_start(target, nullptr); });
    }

    for (auto &th : threads)
    {
        th.join();
    }

    // Assert
    int ok_count = 0;
    int busy_count = 0;

    for (int i = 0; i < kServers; ++i)
    {
        ok_count += (results[i] == CPLAT_OK) ? 1 : 0;
        busy_count += (results[i] == CPLAT_ERR_BUSY) ? 1 : 0;
    }

    EXPECT_EQ(1, ok_count);              // [確認_正常系] - 同時に起動したサーバーのうち、1 つだけが成功すること。
    EXPECT_EQ(kServers - 1, busy_count); // [確認_異常系] - 他のサーバーは CPLAT_ERR_BUSY で失敗すること。

    for (int i = 0; i < kServers; ++i)
    {
        pos_ipc_server_dispose(servers[i]);
    }
}

// アイドル切断と接続し直しを繰り返しても、サーバーとクライアントが正しく動作することを確認する。
// pos-req: id=POS-IPC-QUAL-002; uuid=9abec05d-e7b4-4b26-8a11-e1aa4f830a51
TEST_P(IpcBackendTest, RepeatedIdleDisconnectsAreSafe)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("repeat");
    pos_ipc_server_options opts{};
    opts.worker_count = 2U;
    opts.max_connections = 16U;
    opts.idle_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE;
    opts.idle_timeout.value = span_ms(100);
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &opts, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    // Act
    int failures = 0;

    for (int round = 0; round < 10; ++round)
    {
        std::vector<pos_ipc_client *> clients;

        for (int i = 0; i < 4; ++i)
        {
            pos_ipc_client *c = nullptr;
            if (pos_ipc_client_open(&ep, span_ms(2000), &c, nullptr) == CPLAT_OK)
            {
                clients.push_back(c);
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(250)); // [手順] - 全接続がアイドル切断されるまで待機する。

        for (pos_ipc_client *c : clients)
        {
            char buf[8] = {};
            size_t out_len = 0U;
            if (pos_ipc_client_call(c, kMethodEcho, "x", 1U, buf, sizeof(buf), &out_len, nullptr, span_ms(2000),
                                    nullptr) != CPLAT_OK)
            {
                failures++;
            }

            pos_ipc_client_close(c);
        }
    }

    // Assert
    EXPECT_EQ(0, failures); // [確認_正常系] - アイドル切断の後の呼び出しが、接続し直してすべて成功すること。

    pos_ipc_server_dispose(server);
}

#if defined(PLATFORM_WINDOWS)
INSTANTIATE_TEST_SUITE_P(Backends, IpcBackendTest,
                         ::testing::Values(POS_IPC_BACKEND_AF_UNIX, POS_IPC_BACKEND_NAMED_PIPE));
#else
INSTANTIATE_TEST_SUITE_P(Backends, IpcBackendTest, ::testing::Values(POS_IPC_BACKEND_AF_UNIX));
#endif

// 空間スコープ、バックエンド非対応、およびアドレス長の上限を確認する。
// pos-req: id=POS-IPC-CONS-002; uuid=20f267ed-2fb6-48da-9dec-880b095654ae
TEST(ipcUnitTest, ScopeAndAddressLimit)
{
    // Arrange & Act & Assert (SYSTEM スコープは未サポート)
    pos_ipc_endpoint sys_ep{};
    sys_ep.scope = POS_IPC_SCOPE_SYSTEM;
    sys_ep.backend = POS_IPC_BACKEND_DEFAULT;
    sys_ep.target_name = "parent";
    EXPECT_EQ(CPLAT_ERR_UNSUPPORTED,
              pos_ipc_call(&sys_ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(100), nullptr));
    // [確認_異常系] - POS_IPC_SCOPE_SYSTEM が CPLAT_ERR_UNSUPPORTED を返すこと。

#if defined(PLATFORM_LINUX)
    // Linux での NAMED_PIPE は未サポート
    pos_ipc_endpoint pipe_ep{};
    pipe_ep.scope = POS_IPC_SCOPE_USER;
    pipe_ep.backend = POS_IPC_BACKEND_NAMED_PIPE;
    pipe_ep.target_name = "parent";
    EXPECT_EQ(CPLAT_ERR_UNSUPPORTED,
              pos_ipc_call(&pipe_ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(100), nullptr));
    // [確認_異常系] - Linux で POS_IPC_BACKEND_NAMED_PIPE が CPLAT_ERR_UNSUPPORTED を返すこと。

    // 抽象名前空間の名前 (pos-u<euid>-pos-<instance>-<target>) が 107 バイトを超える場合は INVALID_ARGUMENT
    const std::string long_instance(100U, 'a');
    pos_ipc_endpoint long_ep{};
    long_ep.scope = POS_IPC_SCOPE_USER;
    long_ep.backend = POS_IPC_BACKEND_AF_UNIX;
    long_ep.namespace_name = "pos";
    long_ep.instance_name = long_instance.c_str();
    long_ep.target_name = "target";
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT,
              pos_ipc_call(&long_ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(100), nullptr));
    // [確認_異常系] - 抽象名前空間の名前が 107 バイトを超える場合に CPLAT_ERR_INVALID_ARGUMENT を返すこと。

    // 上限ちょうどの長さの名前は受け付ける (サーバーが存在しないため CPLAT_ERR_NOT_FOUND になる)
    const std::string prefix = "pos-u" + std::to_string(geteuid()) + "-pos-";
    const size_t fixed_len = prefix.size() + std::string("-target").size();
    ASSERT_LT(fixed_len, 107U);
    // [状態確認] - fixed_len が 107 より小さいこと。
    const std::string exact_instance(107U - fixed_len, 'b');
    long_ep.instance_name = exact_instance.c_str();
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND,
              pos_ipc_call(&long_ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(100), nullptr));
    // [確認_異常系] - 107 バイトちょうどの名前が解決され、接続先不在で CPLAT_ERR_NOT_FOUND になること。
#else
    // Windows の AF_UNIX は、解決後のパスが UNIX_PATH_MAX (108 バイト) を超えると引数不正になる。
    std::string long_dir(100U, 'a');
    pos_ipc_endpoint long_ep{};
    long_ep.scope = POS_IPC_SCOPE_CUSTOM;
    long_ep.backend = POS_IPC_BACKEND_AF_UNIX;
    long_ep.namespace_name = "pos";
    long_ep.instance_name = "inst";
    long_ep.target_name = "target";
    long_ep.custom_dir = long_dir.c_str();
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT,
              pos_ipc_call(&long_ep, kMethodEcho, nullptr, 0U, nullptr, 0U, nullptr, nullptr, span_ms(100), nullptr));
    // [確認_異常系] - AF_UNIX のパス長上限超過時に、Linux と同じ CPLAT_ERR_INVALID_ARGUMENT を返すこと。
#endif
}

#if defined(PLATFORM_LINUX)

// CUSTOM スコープの抽象名前空間の名前 (pos-c-<custom_dir の FNV-1a 64 ビット>-<ns>-<target>) を計算する。
std::string custom_abstract_name(const std::string &custom_dir, const char *target)
{
    uint64_t hash = 14695981039346656037ULL;

    for (char ch : custom_dir)
    {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(ch));
        hash *= 1099511628211ULL;
    }

    char buf[128];
    std::snprintf(buf, sizeof(buf), "pos-c-%016llx-pos-%s", static_cast<unsigned long long>(hash), target);

    return std::string(buf);
}

// 抽象名前空間の名前へ、トランスポートを通さずに接続する。
int raw_connect_abstract(const std::string &name)
{
    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0)
    {
        return -1;
    }

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::memcpy(&addr.sun_path[1], name.data(), name.size());
    const socklen_t len = static_cast<socklen_t>(offsetof(struct sockaddr_un, sun_path) + 1U + name.size());
    if (connect(fd, reinterpret_cast<struct sockaddr *>(&addr), len) != 0)
    {
        close(fd);
        return -1;
    }

    return fd;
}

class IpcLinuxRawTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        const uint32_t id = g_seq.fetch_add(1U);
        base_dir_ = (std::filesystem::temp_directory_path() /
                     ("pos_raw_" + std::to_string(cplat_process_get_pid()) + "_" + std::to_string(id)))
                        .string();
    }

    pos_ipc_endpoint make_endpoint(const char *target) const
    {
        pos_ipc_endpoint ep{};
        ep.scope = POS_IPC_SCOPE_CUSTOM;
        ep.backend = POS_IPC_BACKEND_AF_UNIX;
        ep.namespace_name = "pos";
        ep.target_name = target;
        ep.custom_dir = base_dir_.c_str();

        return ep;
    }

    std::string base_dir_;
};

// 受信途中で止まった接続がワーカーの数だけあっても、他の要求を処理できることを確認する。
// pos-req: id=POS-IPC-QUAL-001; uuid=1763b1bf-aa68-409b-bb4a-1c403324c388
TEST_F(IpcLinuxRawTest, StalledPartialFramesDoNotStarveWorkers)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("stall");
    pos_ipc_server_options opts{};
    opts.worker_count = 2U;
    opts.max_connections = 16U;
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &opts, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。

    std::vector<int> stalled;
    const uint8_t partial[3] = {0x50U, 0x4FU, 0x53U};

    for (int i = 0; i < 4; ++i)
    {
        const int fd = raw_connect_abstract(custom_abstract_name(base_dir_, "stall"));
        ASSERT_GE(fd, 0); // [状態確認] - 生のソケットで接続できること。
        ASSERT_EQ(3, static_cast<int>(send(fd, partial, sizeof(partial), MSG_NOSIGNAL)));
        // [状態確認] - ヘッダーの先頭 3 バイトだけを送って止めること。
        stalled.push_back(fd);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // [手順] - サーバーが部分受信を処理するまで待機する。

    // Act
    char buf[16] = {};
    size_t out_len = 0U;
    const auto start = std::chrono::steady_clock::now();
    const int rc =
        pos_ipc_call(&ep, kMethodEcho, "alive", 5U, buf, sizeof(buf), &out_len, nullptr, span_ms(2000), nullptr);
    const int64_t elapsed = elapsed_ms_since(start);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc); // [確認_正常系] - 受信途中の接続があっても、要求が成功すること。
    EXPECT_EQ(std::string("alive"), std::string(buf, out_len)); // [確認_正常系] - 応答内容が一致すること。
    EXPECT_LT(elapsed, 1000); // [確認_正常系] - 受信途中の接続の既定 I/O タイムアウト (5 秒) を待たずに応答すること。

    for (int fd : stalled)
    {
        close(fd);
    }

    pos_ipc_server_dispose(server);
}

// 版だけが異なる要求に、サーバーが自身の版で版の不一致の応答を 1 つ返してから閉じることを確認する。
// pos-req: id=POS-IPC-CONS-001; uuid=b36537f7-de0c-43cc-a8a3-5183d7de0e35
TEST_F(IpcLinuxRawTest, VersionMismatchIsReportedThenClosed)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("ver");
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr));
    // [状態確認] - pos_ipc_server_start() の戻り値が CPLAT_OK であること。
    const int fd = raw_connect_abstract(custom_abstract_name(base_dir_, "ver"));
    ASSERT_GE(fd, 0); // [状態確認] - 生のソケットで接続できること。

    // 版 1 (24 バイト) の要求ヘッダー: magic "POSI"、version 1、flags 要求。
    const uint8_t v1_header[24] = {0x50U, 0x4FU, 0x53U, 0x49U, 0x00U, 0x01U, 0x00U, 0x01U};

    // Act
    ASSERT_EQ(24, static_cast<int>(send(fd, v1_header, sizeof(v1_header), MSG_NOSIGNAL)));
    // [手順] - 版 1 の要求ヘッダーを送る。
    // [状態確認] - send() の戻り値が 24 であること。
    uint8_t resp[32] = {};
    size_t got = 0U;
    while (got < sizeof(resp))
    {
        const ssize_t n = recv(fd, resp + got, sizeof(resp) - got, 0);
        if (n <= 0)
        {
            break;
        }

        got += static_cast<size_t>(n);
    }

    uint8_t extra = 0U;
    const ssize_t after = recv(fd, &extra, 1U, 0);

    // Assert
    ASSERT_EQ(32U, got);       // [確認_異常系] - 版 2 の応答ヘッダー (32 バイト) を 1 つ受け取ること。
    EXPECT_EQ(0x00U, resp[4]); // [確認_異常系] - 応答の版の上位バイトが 0 であること。
    EXPECT_EQ(0x02U, resp[5]); // [確認_異常系] - 応答の版が、サーバー自身の版 (2) であること。
    EXPECT_EQ(0x06U, resp[7]); // [確認_異常系] - 応答のフラグが、応答と IPC 層の判定であること。
    const int32_t status =
        static_cast<int32_t>((static_cast<uint32_t>(resp[20]) << 24U) | (static_cast<uint32_t>(resp[21]) << 16U) |
                             (static_cast<uint32_t>(resp[22]) << 8U) | static_cast<uint32_t>(resp[23]));
    EXPECT_EQ(CPLAT_ERR_VERSION_MISMATCH,
              status);                     // [確認_異常系] - 結果コードが CPLAT_ERR_VERSION_MISMATCH であること。
    EXPECT_EQ(0, static_cast<int>(after)); // [確認_異常系] - 応答の後に、サーバーが接続を閉じること。

    close(fd);
    pos_ipc_server_dispose(server);
}

// Linux では、サーバーを起動してもディレクトリとファイルを作らないことを確認する。
// pos-req: id=POS-IPC-FUNC-004; uuid=21dd1a57-0e06-4ec1-9d5f-ee91940e0706
TEST_F(IpcLinuxRawTest, ServerCreatesNoFilesOnLinux)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("nofile");
    std::error_code ec;
    std::filesystem::remove_all(base_dir_, ec);
    pos_ipc_server *server = nullptr;
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));
    // [状態確認] - pos_ipc_server_create() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。

    // Act
    const int start_rc = pos_ipc_server_start(server, nullptr);
    const int call_rc = pos_ipc_call(&ep, kMethodEcho, "x", 1U, nullptr, 0U, nullptr, nullptr, span_ms(2000), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, start_rc); // [確認_正常系] - 存在しない custom_dir でもサーバーが起動すること。
    EXPECT_EQ(CPLAT_ERR_BUFFER_TOO_SMALL,
              call_rc); // [確認_正常系] - 抽象名前空間のアドレスで接続し、応答を受け取ること。
    EXPECT_FALSE(std::filesystem::exists(base_dir_)); // [確認_正常系] - custom_dir のディレクトリを作らないこと。

    pos_ipc_server_dispose(server);
}

#endif // PLATFORM_LINUX

} // namespace
