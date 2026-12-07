#include <cplat/base/platform.h>
#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/runtime/process.h>
#include <process_orchestration/ipc.h>
#include <process_orchestration/ipc_protocol.h>
#include <process_orchestration/ipc_transport.h>

#if defined(PLATFORM_WINDOWS)
    #define _HAS_STD_BYTE 0
#endif
#include <testfw.h>
#include <mock_stdlib.h>

#include "ipc_server.inject.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using testing::_;
using testing::AnyNumber;
using testing::AtLeast;
using testing::Invoke;
using testing::NiceMock;
using testing::StrEq;

namespace
{

constexpr uint32_t kMethodEcho = 0x1001U;

std::atomic<uint32_t> g_seq{1U};

// 差し替えた reactor_drain が委ねる、実際の操作テーブル。
const pos_ipc_transport_ops *g_real_ops = nullptr;

// 差し替えた reactor_drain の呼び出し回数。
std::atomic<int> g_drain_calls{0};

// 差し替えた conn_recv_some でサーバーが受け取ったバイト数の累計。
std::atomic<size_t> g_server_received{0U};

// サーバーが最初の接続を閉じた時点の g_server_received。閉じる前は SIZE_MAX。
std::atomic<size_t> g_received_at_first_close{SIZE_MAX};

// counting_echo_handler の呼び出し回数。
std::atomic<int> g_handler_calls{0};

// 版 1 の要求ヘッダー (24 バイト): magic "POSI"、version 1、flags 要求。
const uint8_t kV1RequestHeader[24] = {0x50U, 0x4FU, 0x53U, 0x49U, 0x00U, 0x01U, 0x00U, 0x01U};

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

// 呼び出し回数を数えてから、echo_handler へ委ねる。
int counting_echo_handler(uint32_t method_id, const void *request_data, size_t request_size, void *response_buffer,
                          size_t response_capacity, size_t *response_size_out, void *user_context)
{
    g_handler_calls.fetch_add(1);

    return echo_handler(method_id, request_data, request_size, response_buffer, response_capacity, response_size_out,
                        user_context);
}

// 経過時間 [ms] を返す。
int64_t elapsed_ms_since(std::chrono::steady_clock::time_point start)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
}

// 要求が成功するか、limit_ms [ms] が過ぎるまで、20 [ms] ごとに要求を繰り返し、最後の結果コードを返す。
int call_until_ok(const pos_ipc_endpoint &ep, int64_t limit_ms)
{
    const auto start = std::chrono::steady_clock::now();
    int rc = CPLAT_ERR_TIMEOUT;

    while (elapsed_ms_since(start) < limit_ms)
    {
        char response[16] = {};
        size_t response_len = 0U;
        rc = pos_ipc_call(&ep, kMethodEcho, "x", 1U, response, sizeof(response), &response_len, nullptr, span_ms(500),
                          nullptr);
        if (rc == CPLAT_OK)
        {
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    return rc;
}

// 委譲した確保が返したポインターと、まだ free に渡されていないポインターを記録する。
// free は、対象の外の確保 (別の関数や別のサーバー) の解放でも呼ばれ、解放の後に同じアドレスが再び確保される。
// このため、free の回数は数えず、記録した確保のうち未解放のものだけを live に残す。
struct AllocationRecord
{
    std::mutex mutex;
    std::vector<void *> allocated;
    std::vector<void *> live;
};

// free に渡されたポインターを記録してから、実体へ委ねる。
void record_free(NiceMock<Mock_stdlib> &mock, AllocationRecord &record)
{
    ON_CALL(mock, free(_, _, _, _))
        .WillByDefault(Invoke(
            [&record](const char *file, const int line, const char *caller, void *ptr)
            {
                {
                    std::lock_guard<std::mutex> lock(record.mutex);
                    const auto it = std::find(record.live.begin(), record.live.end(), ptr);
                    if (it != record.live.end())
                    {
                        record.live.erase(it);
                    }
                }

                delegate_real_free(file, line, caller, ptr);
            }));
}

// 指定した関数の中の nth 回目 (1 始まり) の calloc だけを失敗させ、それ以外は実体へ委ねて結果を記録する。
void fail_nth_calloc(NiceMock<Mock_stdlib> &mock, const char *func, int nth, AllocationRecord &record)
{
    auto count = std::make_shared<size_t>(0U);
    const size_t target = static_cast<size_t>(nth);

    // 対象の関数以外の calloc は、既定の動作 (実体への委譲) のまま何回でも許す。
    EXPECT_CALL(mock, calloc(_, _, _, _, _)).Times(AnyNumber());
    EXPECT_CALL(mock, calloc(_, _, StrEq(func), _, _))
        .Times(AtLeast(nth))
        .WillRepeatedly(Invoke(
            [count, &record, target](const char *file, const int line, const char *caller, size_t nmemb,
                                     size_t size) -> void *
            {
                *count += 1;
                if (*count == target)
                {
                    return nullptr;
                }

                void *ptr = delegate_real_calloc(file, line, caller, nmemb, size);
                std::lock_guard<std::mutex> lock(record.mutex);
                record.allocated.push_back(ptr);
                record.live.push_back(ptr);
                return ptr;
            }));
    record_free(mock, record);
}

// 指定した関数の中の nth 回目 (1 始まり) の malloc だけを失敗させ、それ以外は実体へ委ねて結果を記録する。
void fail_nth_malloc(NiceMock<Mock_stdlib> &mock, const char *func, int nth, AllocationRecord &record)
{
    auto count = std::make_shared<size_t>(0U);
    const size_t target = static_cast<size_t>(nth);

    // 対象の関数以外の malloc は、既定の動作 (実体への委譲) のまま何回でも許す。
    EXPECT_CALL(mock, malloc(_, _, _, _)).Times(AnyNumber());
    EXPECT_CALL(mock, malloc(_, _, StrEq(func), _))
        .Times(AtLeast(nth))
        .WillRepeatedly(Invoke(
            [count, &record, target](const char *file, const int line, const char *caller, size_t size) -> void *
            {
                *count += 1;
                if (*count == target)
                {
                    return nullptr;
                }

                void *ptr = delegate_real_malloc(file, line, caller, size);
                std::lock_guard<std::mutex> lock(record.mutex);
                record.allocated.push_back(ptr);
                record.live.push_back(ptr);
                return ptr;
            }));
    record_free(mock, record);
}

// 委譲した確保のすべてが free に渡されたかを返す。
// 同じポインターの 2 回目の free は、実体の free が異常として検出する。
bool all_allocations_freed_once(AllocationRecord &record)
{
    std::lock_guard<std::mutex> lock(record.mutex);

    return record.live.empty();
}

// 1 回目は期限切れを返し、2 回目以降は実際の reactor_drain へ委ねる。
int drain_timeout_once(pos_ipc_transport_reactor *reactor, pos_ipc_deadline deadline, cplat_error *detail_out)
{
    if (g_drain_calls.fetch_add(1) == 0)
    {
        return CPLAT_ERR_TIMEOUT;
    }

    return g_real_ops->reactor_drain(reactor, deadline, detail_out);
}

// 受け取ったバイト数を数えてから、実際の conn_recv_some の結果を返す。
int recv_some_counting(pos_ipc_transport_conn *conn, void *buf, size_t capacity, size_t *received_out,
                       cplat_error *detail_out)
{
    const int rc = g_real_ops->conn_recv_some(conn, buf, capacity, received_out, detail_out);
    if (rc == CPLAT_OK)
    {
        g_server_received.fetch_add(*received_out);
    }

    return rc;
}

// 最初に閉じた時点の受信バイト数を記録してから、実際の conn_close へ委ねる。
void close_recording(pos_ipc_transport_conn *conn)
{
    size_t expected = SIZE_MAX;
    (void)g_received_at_first_close.compare_exchange_strong(expected, g_server_received.load());
    g_real_ops->conn_close(conn);
}

class ipcServerTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        const uint32_t id = g_seq.fetch_add(1U);
        const uint32_t pid = cplat_process_get_pid();
        std::filesystem::path base =
            std::filesystem::temp_directory_path() / ("pos_s_" + std::to_string(pid) + "_" + std::to_string(id));
        std::error_code ec;
        std::filesystem::create_directories(base, ec);
        base_dir_ = base.string();
        instance_ = "s" + std::to_string(id);
        g_drain_calls.store(0);
        g_server_received.store(0U);
        g_received_at_first_close.store(SIZE_MAX);
        g_handler_calls.store(0);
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
        ep.backend = POS_IPC_BACKEND_AF_UNIX;
        ep.namespace_name = "pos";
        ep.instance_name = instance_.c_str();
        ep.target_name = target;
        ep.custom_dir = base_dir_.c_str();

        return ep;
    }

    std::string base_dir_;
    std::string instance_;
};

} // namespace

// 取り消した入出力の完了を期限までに確認できない場合に、停止が CPLAT_ERR_TIMEOUT を返し、再度の停止で完了することを確認する。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_F(ipcServerTest, StopReturnsTimeoutWhileDrainIsIncompleteThenCompletes)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("drain");
    pos_ipc_server *server = nullptr;

    // [状態確認] - サーバー生成が成功すること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &server, nullptr));

    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr)); // [状態確認] - サーバー起動が成功すること。

    // [状態確認] - pos_ipc_transport_get_ops() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_transport_get_ops(POS_IPC_BACKEND_AF_UNIX, &g_real_ops, nullptr));
    pos_ipc_transport_ops drain_ops = *g_real_ops;
    drain_ops.reactor_drain = drain_timeout_once;
    const pos_ipc_transport_ops *original_ops = ipc_server_inject_swap_ops(
        server, &drain_ops); // [手順] - reactor_drain が 1 回目に期限切れを返す操作テーブルへ差し替える。

    // Act
    const int first_rc = pos_ipc_server_stop(server, span_ms(2000), nullptr);
    const int second_rc = pos_ipc_server_stop(server, span_ms(2000), nullptr);

    // Assert
    // [確認_異常系] - 完了通知を受け取れない間は、停止が CPLAT_ERR_TIMEOUT を返すこと。
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, first_rc);
    EXPECT_EQ(CPLAT_OK, second_rc);     // [確認_正常系] - 再度の停止が、続きを受け取って成功すること。
    EXPECT_EQ(2, g_drain_calls.load()); // [確認_正常系] - 再度の停止が reactor_drain を呼び直すこと。

    // Act_2
    (void)ipc_server_inject_swap_ops(server, original_ops); // [手順] - 実際の操作テーブルへ戻す。

    // Assert_2
    EXPECT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr)); // [確認_正常系] - 停止の完了後に、再び起動できること。

    pos_ipc_server_dispose(server);
}

// サーバーの領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返すことを確認する。
TEST_F(ipcServerTest, ServerCreateServerAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server *server = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pos_ipc_server_create", 1, record);

    // [Pre-Assert確認_異常系] - pos_ipc_server_create() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() (サーバー) は NULL を返す。

    // Act
    const int rc = pos_ipc_server_create(&ep, nullptr, &server, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, server);             // [確認_異常系] - サーバーを返さないこと。
}

// サーバーの slots の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcServerTest, ServerCreateSlotsAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server *server = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pos_ipc_server_create", 2, record);

    // [Pre-Assert確認_異常系] - pos_ipc_server_create() の中の calloc() が 2 回以上呼び出されること。
    // [Pre-Assert手順] - 2 回目の calloc() (slots) は NULL を返す。

    // Act
    const int rc = pos_ipc_server_create(&ep, nullptr, &server, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, server);             // [確認_異常系] - サーバーを返さないこと。
    EXPECT_EQ(4U, record.allocated.size()); // [確認_異常系] - サーバーと、ほかの 3 つの calloc() が成功していること。

    // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
    EXPECT_TRUE(all_allocations_freed_once(record));
}

// サーバーの work_queue の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcServerTest, ServerCreateWorkQueueAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server *server = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pos_ipc_server_create", 3, record);

    // [Pre-Assert確認_異常系] - pos_ipc_server_create() の中の calloc() が 3 回以上呼び出されること。
    // [Pre-Assert手順] - 3 回目の calloc() (work_queue) は NULL を返す。

    // Act
    const int rc = pos_ipc_server_create(&ep, nullptr, &server, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, server);             // [確認_異常系] - サーバーを返さないこと。
    EXPECT_EQ(4U, record.allocated.size()); // [確認_異常系] - サーバーと、ほかの 3 つの calloc() が成功していること。

    // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
    EXPECT_TRUE(all_allocations_freed_once(record));
}

// サーバーの worker_threads の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcServerTest, ServerCreateWorkerThreadsAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server *server = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pos_ipc_server_create", 4, record);

    // [Pre-Assert確認_異常系] - pos_ipc_server_create() の中の calloc() が 4 回以上呼び出されること。
    // [Pre-Assert手順] - 4 回目の calloc() (worker_threads) は NULL を返す。

    // Act
    const int rc = pos_ipc_server_create(&ep, nullptr, &server, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, server);             // [確認_異常系] - サーバーを返さないこと。
    EXPECT_EQ(4U, record.allocated.size()); // [確認_異常系] - サーバーと、ほかの 3 つの calloc() が成功していること。

    // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
    EXPECT_TRUE(all_allocations_freed_once(record));
}

// サーバーの worker_ctxs の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcServerTest, ServerCreateWorkerCtxsAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server *server = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pos_ipc_server_create", 5, record);

    // [Pre-Assert確認_異常系] - pos_ipc_server_create() の中の calloc() が 5 回以上呼び出されること。
    // [Pre-Assert手順] - 5 回目の calloc() (worker_ctxs) は NULL を返す。

    // Act
    const int rc = pos_ipc_server_create(&ep, nullptr, &server, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, server);             // [確認_異常系] - サーバーを返さないこと。
    EXPECT_EQ(4U, record.allocated.size()); // [確認_異常系] - サーバーと、ほかの 3 つの calloc() が成功していること。

    // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
    EXPECT_TRUE(all_allocations_freed_once(record));
}

// ワーカーの応答バッファーの確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、リスナーを開かずに後始末することを確認する。
TEST_F(ipcServerTest, ServerStartResponseBufferAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server_options options{};
    options.worker_count = 2U;
    pos_ipc_server *server = nullptr;

    // [状態確認] - サーバー生成が成功すること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &options, &server, nullptr));

    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_malloc(mock_stdlib, "pos_ipc_server_start", 2, record);

    // [Pre-Assert確認_異常系] - pos_ipc_server_start() の中の malloc() が 2 回以上呼び出されること。
    // [Pre-Assert手順] - 2 回目の malloc() (2 つ目のワーカーの応答バッファー) は NULL を返す。

    // Act
    const int rc = pos_ipc_server_start(server, nullptr);
    size_t allocated_at_failure = 0U;

    {
        std::lock_guard<std::mutex> lock(record.mutex);
        allocated_at_failure = record.allocated.size();
    }

    pos_ipc_server *other = nullptr;

    // [状態確認] - 別のサーバーを生成できること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, nullptr, &other, nullptr));
    const int other_rc = pos_ipc_server_start(other, nullptr);
    pos_ipc_server_dispose(other); // [手順] - 別のサーバーを停止して破棄する。
    const int retry_rc = pos_ipc_server_start(server, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。

    // [確認_異常系] - 失敗の前に、1 つ目のワーカーの応答バッファーが確保されていること。
    EXPECT_EQ(1U, allocated_at_failure);

    // [確認_異常系] - リスナーを開いていないため、同じエンドポイントで別のサーバーを起動できること。
    EXPECT_EQ(CPLAT_OK, other_rc);
    EXPECT_EQ(CPLAT_OK, retry_rc); // [確認_正常系] - 次の起動が成功すること。

    pos_ipc_server_dispose(server);

    // [確認_異常系] - 確保した応答バッファーが、それぞれ 1 回ずつ解放されること。
    EXPECT_TRUE(all_allocations_freed_once(record));
}

// 要求のペイロードの確保に失敗した場合に、ペイロードを読み捨ててからクライアントへ CPLAT_ERR_OUT_OF_MEMORY を返し、接続の枠を解放することを確認する。
TEST_F(ipcServerTest, FinishHeaderPayloadAllocationFailure)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("oom");
    pos_ipc_server_options options{};
    options.max_connections = 1U;
    pos_ipc_server *server = nullptr;
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // [状態確認] - サーバー生成が成功すること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &options, &server, nullptr));

    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, echo_handler, nullptr));

    // [状態確認] - pos_ipc_transport_get_ops() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_transport_get_ops(POS_IPC_BACKEND_AF_UNIX, &g_real_ops, nullptr));
    pos_ipc_transport_ops counting_ops = *g_real_ops;
    counting_ops.conn_recv_some = recv_some_counting;
    counting_ops.conn_close = close_recording;
    (void)ipc_server_inject_swap_ops(
        server, &counting_ops); // [手順] - サーバーの受信バイト数と、最初に閉じた時点の受信バイト数を記録する。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr)); // [状態確認] - サーバー起動が成功すること。

    // Pre-Assert
    fail_nth_malloc(mock_stdlib, "finish_header", 1, record);

    // [Pre-Assert確認_異常系] - finish_header() の中の malloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の malloc() (要求のペイロード) は NULL を返す。

    // Act
    const std::vector<char> large_request(1000U, 'x'); // 読み捨ての 1 回の上限 (256 バイト) を超える長さ。
    const char request[] = "payload";
    char response[16] = {};
    size_t response_len = 0U;
    const int rc = pos_ipc_call(&ep, kMethodEcho, large_request.data(), large_request.size(), response,
                                sizeof(response), &response_len, nullptr, span_ms(2000), nullptr);
    const int retry_rc = pos_ipc_call(&ep, kMethodEcho, request, sizeof(request), response, sizeof(response),
                                      &response_len, nullptr, span_ms(2000), nullptr);

    // Assert
    // [確認_異常系] - サーバーの確保の失敗を、IPC 層の結果 CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc);

    // [確認_異常系] - サーバーが、要求を最後まで受け取ってから閉じること。
    EXPECT_EQ(POS_IPC_FRAME_HEADER_SIZE + large_request.size(), g_received_at_first_close.load());
    EXPECT_EQ(CPLAT_OK, retry_rc);            // [確認_正常系] - 接続の枠が解放され、次の要求が成功すること。
    EXPECT_EQ(sizeof(request), response_len); // [確認_正常系] - 次の要求の応答長が一致すること。

    pos_ipc_server_dispose(server);
}

// 版の不一致の応答の後、読み捨て中の接続が受信を処理側へ渡さずにスロットを占有し、相手が閉じた時点で解放することを確認する。
TEST_F(ipcServerTest, VersionMismatchDiscardReleasesSlotWhenPeerCloses)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("vdclose");
    pos_ipc_server_options options{};
    options.max_connections = 1U;
    pos_ipc_server *server = nullptr;
    const pos_ipc_transport_ops *ops = nullptr;
    pos_ipc_resolved_endpoint resolved{};
    pos_ipc_deadline deadline{};
    pos_ipc_transport_conn *conn = nullptr;

    // [状態確認] - サーバー生成が成功すること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &options, &server, nullptr));

    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, counting_echo_handler, nullptr));
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr)); // [状態確認] - サーバー起動が成功すること。

    // [状態確認] - pos_ipc_transport_get_ops() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_transport_get_ops(POS_IPC_BACKEND_AF_UNIX, &ops, nullptr));

    // [状態確認] - pos_ipc_endpoint_resolve() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_endpoint_resolve(&ep, &resolved, nullptr));

    // [状態確認] - pos_ipc_deadline_from_timeout() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_deadline_from_timeout(span_ms(2000), &deadline));

    // [状態] - トランスポートの操作で、サーバーへ接続する。
    // [状態確認] - client_connect() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, ops->client_connect(&resolved, deadline, &conn, nullptr));

    pos_ipc_frame_header request{};
    request.magic = POS_IPC_FRAME_MAGIC;
    request.version = POS_IPC_FRAME_VERSION;
    request.flags = POS_IPC_FRAME_FLAG_REQUEST;
    request.request_id = 7U;
    request.method_id = kMethodEcho;

    // Act
    // [手順] - 版 1 の要求ヘッダーを送る。
    const int send_rc = ops->conn_send_all(conn, kV1RequestHeader, sizeof(kV1RequestHeader), deadline, nullptr);
    uint8_t raw_response[POS_IPC_FRAME_HEADER_SIZE] = {};
    const int recv_rc = ops->conn_recv_all(conn, raw_response, sizeof(raw_response), deadline, nullptr);
    pos_ipc_frame_header response{};
    pos_ipc_frame_decode_header(raw_response, &response);

    // [手順] - 読み捨て中の接続へ、現在の版の正しい要求を送る。
    const int discard_send_rc = pos_ipc_frame_send(ops, conn, &request, nullptr, deadline, nullptr);
    std::this_thread::sleep_for(std::chrono::milliseconds(200)); // [手順] - サーバーが読み捨てるまで待機する。
    char response_buf[16] = {};
    size_t response_len = 0U;

    // [手順] - 読み捨て中の接続がスロットを占有している間に、別の接続で要求する。
    const int occupied_rc = pos_ipc_call(&ep, kMethodEcho, "x", 1U, response_buf, sizeof(response_buf), &response_len,
                                         nullptr, span_ms(500), nullptr);
    ops->conn_close(conn); // [手順] - クライアントが接続を閉じる。
    const int released_rc = call_until_ok(ep, 2000);

    // Assert
    EXPECT_EQ(CPLAT_OK, send_rc); // [確認_異常系] - 版 1 の要求ヘッダーを送れること。
    EXPECT_EQ(CPLAT_OK, recv_rc); // [確認_異常系] - 応答ヘッダーを 1 つ受け取れること。

    // [確認_異常系] - 応答の版が、サーバー自身の版であること。
    EXPECT_EQ(static_cast<uint16_t>(POS_IPC_FRAME_VERSION), response.version);

    // [確認_異常系] - 応答の結果コードが CPLAT_ERR_VERSION_MISMATCH であること。
    EXPECT_EQ(CPLAT_ERR_VERSION_MISMATCH, response.status_code);
    EXPECT_EQ(CPLAT_OK, discard_send_rc); // [確認_異常系] - 送信側を閉じた後も、サーバーが受信を続けること。

    // [確認_異常系] - 読み捨て中の接続が、最大接続数のスロットを占有すること。
    EXPECT_NE(CPLAT_OK, occupied_rc);

    // [確認_異常系] - 相手が閉じた後、io_timeout (既定 5 秒) を待たずにスロットが解放され、次の要求が成功すること。
    EXPECT_EQ(CPLAT_OK, released_rc);

    // [確認_異常系] - 読み捨てた要求を処理側へ渡さず、処理側の呼び出しが解放の後の要求の 1 回だけであること。
    EXPECT_EQ(1, g_handler_calls.load());

    pos_ipc_server_dispose(server);
}

// 版の不一致の応答の後、相手が閉じない接続を、受信の開始から io_timeout の経過で閉じ、スロットを解放することを確認する。
TEST_F(ipcServerTest, VersionMismatchDiscardReleasesSlotAfterIoTimeout)
{
    // Arrange
    const pos_ipc_endpoint ep = make_endpoint("vdtimeout");
    pos_ipc_server_options options{};
    options.max_connections = 1U;
    options.io_timeout.control = CPLAT_TIMESPAN_CONTROL_VALUE; // [状態] - io_timeout を「値」にする。
    options.io_timeout.value = span_ms(300);                   // [状態] - io_timeout を 300 ミリ秒にする。
    pos_ipc_server *server = nullptr;
    const pos_ipc_transport_ops *ops = nullptr;
    pos_ipc_resolved_endpoint resolved{};
    pos_ipc_deadline deadline{};
    pos_ipc_transport_conn *conn = nullptr;

    // [状態確認] - サーバー生成が成功すること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_create(&ep, &options, &server, nullptr));

    // [状態確認] - pos_ipc_server_register_handler() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_register_handler(server, kMethodEcho, counting_echo_handler, nullptr));
    ASSERT_EQ(CPLAT_OK, pos_ipc_server_start(server, nullptr)); // [状態確認] - サーバー起動が成功すること。

    // [状態確認] - pos_ipc_transport_get_ops() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_transport_get_ops(POS_IPC_BACKEND_AF_UNIX, &ops, nullptr));

    // [状態確認] - pos_ipc_endpoint_resolve() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_endpoint_resolve(&ep, &resolved, nullptr));

    // [状態確認] - pos_ipc_deadline_from_timeout() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_ipc_deadline_from_timeout(span_ms(2000), &deadline));

    // [状態] - トランスポートの操作で、サーバーへ接続する。
    // [状態確認] - client_connect() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, ops->client_connect(&resolved, deadline, &conn, nullptr));

    // Act
    const auto start = std::chrono::steady_clock::now();

    // [手順] - 版 1 の要求ヘッダーを送る。
    const int send_rc = ops->conn_send_all(conn, kV1RequestHeader, sizeof(kV1RequestHeader), deadline, nullptr);
    uint8_t raw_response[POS_IPC_FRAME_HEADER_SIZE] = {};
    const int recv_rc = ops->conn_recv_all(conn, raw_response, sizeof(raw_response), deadline, nullptr);
    pos_ipc_frame_header response{};
    pos_ipc_frame_decode_header(raw_response, &response);

    // [手順] - クライアントは接続を閉じずに、別の接続で要求が成功するまで繰り返す。
    const int released_rc = call_until_ok(ep, 3000);
    const int64_t elapsed = elapsed_ms_since(start);
    ops->conn_close(conn); // [手順] - クライアントが接続を閉じる。

    // Assert
    EXPECT_EQ(CPLAT_OK, send_rc); // [確認_異常系] - 版 1 の要求ヘッダーを送れること。
    EXPECT_EQ(CPLAT_OK, recv_rc); // [確認_異常系] - 応答ヘッダーを 1 つ受け取れること。

    // [確認_異常系] - 応答の結果コードが CPLAT_ERR_VERSION_MISMATCH であること。
    EXPECT_EQ(CPLAT_ERR_VERSION_MISMATCH, response.status_code);

    // [確認_異常系] - 相手が閉じなくても、io_timeout の経過でスロットが解放され、次の要求が成功すること。
    EXPECT_EQ(CPLAT_OK, released_rc);
    EXPECT_GE(elapsed, 300); // [確認_異常系] - 受信の開始から io_timeout (300 ミリ秒) が過ぎるまで解放されないこと。
    EXPECT_EQ(1, g_handler_calls.load()); // [確認_異常系] - 処理側の呼び出しが、解放の後の要求の 1 回だけであること。

    pos_ipc_server_dispose(server);
}
