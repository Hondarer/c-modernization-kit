#include <cplat/base/platform.h>

#if defined(PLATFORM_WINDOWS)

    #define _HAS_STD_BYTE 0
    #include <testfw.h>
    #include <mock_stdlib.h>
    #include <mock_windows.h>

    #include <cplat/base/result.h>
    #include <cplat/clock/timespan.h>
    #include <cplat/runtime/process.h>
    #include <process_orchestration/ipc_transport.h>

    #include <algorithm>
    #include <atomic>
    #include <cstdio>
    #include <memory>
    #include <mutex>
    #include <vector>

using testing::_;
using testing::AnyNumber;
using testing::AtLeast;
using testing::InSequence;
using testing::Invoke;
using testing::NiceMock;
using testing::Return;
using testing::StrEq;

namespace
{

std::atomic<uint32_t> g_pipe_seq{1U};

// free に渡されたポインターを記録する。
struct FreeRecord
{
    std::mutex mutex;
    std::vector<void *> freed;

    // 指定したポインターが free に渡された回数を返す。
    size_t count(const void *ptr)
    {
        std::lock_guard<std::mutex> lock(mutex);
        return static_cast<size_t>(std::count(freed.begin(), freed.end(), ptr));
    }
};

// free を、渡されたポインターを記録してから実体へ委ねる動作にする。
void record_free(NiceMock<Mock_stdlib> &mock, FreeRecord &record)
{
    ON_CALL(mock, free(_, _, _, _))
        .WillByDefault(Invoke(
            [&record](const char *file, const int line, const char *caller, void *ptr)
            {
                {
                    std::lock_guard<std::mutex> lock(record.mutex);
                    record.freed.push_back(ptr);
                }

                delegate_real_free(file, line, caller, ptr);
            }));
}

// 完了通知を取り出せずに期限が切れた場合の GetQueuedCompletionStatus の結果を返す。
BOOL gqcs_timed_out(const char *, const int, const char *, HANDLE, LPDWORD, PULONG_PTR, LPOVERLAPPED *overlapped, DWORD)
{
    *overlapped = NULL;
    SetLastError(WAIT_TIMEOUT);
    return FALSE;
}

// 指定した関数の中の nth 回目 (1 始まり) の calloc だけを失敗させ、それ以外は実体へ委ねる。
void fail_nth_calloc(NiceMock<Mock_stdlib> &mock, const char *func, int nth)
{
    auto count = std::make_shared<size_t>(0U);
    const size_t target = static_cast<size_t>(nth);

    // 対象の関数以外の calloc は、既定の動作 (実体への委譲) のまま何回でも許す。
    EXPECT_CALL(mock, calloc(_, _, _, _, _)).Times(AnyNumber());
    EXPECT_CALL(mock, calloc(_, _, StrEq(func), _, _))
        .Times(AtLeast(nth))
        .WillRepeatedly(Invoke(
            [count, target](const char *file, const int line, const char *caller, size_t nmemb, size_t size) -> void *
            {
                *count += 1;
                if (*count == target)
                {
                    return nullptr;
                }

                return delegate_real_calloc(file, line, caller, nmemb, size);
            }));
}

cplat_timespan span_ms(int64_t milliseconds)
{
    cplat_timespan value{};
    EXPECT_EQ(CPLAT_OK, cplat_timespan_from_milliseconds(milliseconds, &value));
    return value;
}

pos_ipc_deadline deadline_after_ms(int64_t milliseconds)
{
    pos_ipc_deadline deadline{};
    EXPECT_EQ(CPLAT_OK, pos_ipc_deadline_from_timeout(span_ms(milliseconds), &deadline));
    return deadline;
}

class ipcTransportPipeWindowsTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        ops_ = pos_ipc_transport_pipe_windows_ops();
        resolved_.backend = POS_IPC_BACKEND_NAMED_PIPE;
        resolved_.scope = POS_IPC_SCOPE_CUSTOM;
        std::snprintf(resolved_.address, sizeof(resolved_.address), "\\\\.\\pipe\\pos-transport-test-%u-%u",
                      static_cast<unsigned>(cplat_process_get_pid()), static_cast<unsigned>(g_pipe_seq.fetch_add(1U)));
    }

    void TearDown() override
    {
        if (client_ != nullptr)
        {
            ops_->conn_close(client_);
        }

        if (server_conn_ != nullptr)
        {
            ops_->conn_close(server_conn_);
        }

        if (reactor_ != nullptr)
        {
            // 取り消した入出力の完了通知を受け取ってから破棄する。
            EXPECT_EQ(CPLAT_OK, ops_->reactor_drain(reactor_, deadline_after_ms(2000), nullptr));
            ops_->reactor_destroy(reactor_);
        }

        if (listener_ != nullptr)
        {
            ops_->listener_close(listener_);
        }
    }

    // リスナーとリアクターを開く。
    // [サブ手順 名前=ipcTransportPipeWindowsTest.open_listener]
    void open_listener()
    {
        ASSERT_EQ(CPLAT_OK, ops_->listener_open(&resolved_, nullptr, &listener_, nullptr));
        // [状態確認] - 名前付きパイプのリスナーを開けること。
        ASSERT_EQ(CPLAT_OK, ops_->reactor_create(listener_, 8U, &reactor_, nullptr));
        // [状態確認] - リアクターを作れること (接続の受け付けを開始する)。
    }

    // [サブ手順終了]

    // クライアントを接続し、サーバー側で受け付けた接続をリアクターで監視する。
    // [サブ手順 名前=ipcTransportPipeWindowsTest.connect_and_watch]
    void connect_and_watch()
    {
        ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_ms(2000), &client_, nullptr));
        // [状態確認] - クライアントが接続できること。
        pos_ipc_reactor_event events[4];
        size_t count = 0U;
        ASSERT_EQ(CPLAT_OK, ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr));
        // [状態確認] - リアクターの待機が成功すること。
        ASSERT_EQ(1U, count);                                    // [状態確認] - イベントが 1 件届くこと。
        ASSERT_EQ(POS_IPC_REACTOR_EVENT_ACCEPT, events[0].kind); // [状態確認] - 受け付けのイベントであること。
        server_conn_ = events[0].accepted_conn;
        ASSERT_EQ(CPLAT_OK, ops_->reactor_add_conn(reactor_, server_conn_, nullptr, nullptr));
        // [状態確認] - 受け付けた接続をリアクターで監視できること (読み込みを投入する)。
    }

    // [サブ手順終了]

    const pos_ipc_transport_ops *ops_ = nullptr;
    pos_ipc_resolved_endpoint resolved_{};
    pos_ipc_transport_listener *listener_ = nullptr;
    pos_ipc_transport_reactor *reactor_ = nullptr;
    pos_ipc_transport_conn *client_ = nullptr;
    pos_ipc_transport_conn *server_conn_ = nullptr;
};

// 期限を過ぎた受信は、入出力を取り消し、完了を待ってから戻ることを確認する。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_F(ipcTransportPipeWindowsTest, TimedOutReadWaitsForCancelledIoBeforeReturning)
{
    // Arrange
    ASSERT_EQ(CPLAT_OK, ops_->listener_open(&resolved_, nullptr, &listener_, nullptr));
    // [状態確認] - 名前付きパイプのリスナーを開けること。
    ASSERT_EQ(CPLAT_OK, ops_->reactor_create(listener_, 8U, &reactor_, nullptr));
    // [状態確認] - リアクターを作れること (接続の受け付けを開始する)。
    ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_ms(2000), &client_, nullptr));
    // [状態確認] - クライアントが接続できること。
    NiceMock<Mock_windows> mock_windows;

    // Pre-Assert
    {
        InSequence seq;
        EXPECT_CALL(mock_windows, WaitForSingleObject(_, _, _, _, _)).WillOnce(Return(WAIT_TIMEOUT));
        // [Pre-Assert確認_異常系] - WaitForSingleObject() が 1 回呼び出されること。
        // [Pre-Assert手順] - 期限切れ (WAIT_TIMEOUT) を返す。
        EXPECT_CALL(mock_windows, CancelIoEx(_, _, _, _, _)).WillOnce(Invoke(delegate_real_CancelIoEx));
        // [Pre-Assert確認_異常系] - WaitForSingleObject() の後に CancelIoEx() が 1 回呼び出されること。
        // [Pre-Assert手順] - 実際に入出力を取り消す。
        EXPECT_CALL(mock_windows, GetOverlappedResult(_, _, _, _, _, _, TRUE))
            .WillOnce(Invoke(delegate_real_GetOverlappedResult));
        // [Pre-Assert確認_異常系] - CancelIoEx() の後に、完了を待つ指定 (TRUE) の GetOverlappedResult() が 1 回呼び出されること。
        // [Pre-Assert手順] - 実際に取り消した入出力の完了を待つ。
    }

    // Act
    char buf[4] = {};
    const int rc = ops_->conn_recv_all(client_, buf, sizeof(buf), deadline_after_ms(50), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_TIMEOUT,
              rc); // [確認_異常系] - 取り消した入出力の完了を待ってから CPLAT_ERR_TIMEOUT を返すこと。
}

// 読み込みの完了通知が届いていない接続を閉じても、その時点では解放せず、reactor_drain が完了通知を受け取って
// 1 回だけ解放することを確認する。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_F(ipcTransportPipeWindowsTest, DrainReleasesClosedConnectionAfterCancelledRead)
{
    // Arrange
    open_listener();     // [サブ手順参照 名前=ipcTransportPipeWindowsTest.open_listener]
    connect_and_watch(); // [サブ手順参照 名前=ipcTransportPipeWindowsTest.connect_and_watch]
    NiceMock<Mock_stdlib> mock_stdlib;
    FreeRecord record;
    record_free(mock_stdlib, record);
    void *const conn_ptr = server_conn_;

    // Act
    ops_->conn_close(server_conn_);
    server_conn_ = nullptr; // [手順] - 読み込みの完了通知が届いていない接続を閉じる。
    const size_t freed_after_close = record.count(conn_ptr);
    const int rc = ops_->reactor_drain(reactor_, deadline_after_ms(2000), nullptr);
    const size_t freed_after_drain = record.count(conn_ptr);

    // Assert
    EXPECT_EQ(0U, freed_after_close); // [確認_正常系] - 閉じた時点では、接続の領域を解放しないこと。
    EXPECT_EQ(CPLAT_OK, rc);          // [確認_正常系] - 取り消した入出力の完了通知をすべて受け取れること。
    EXPECT_EQ(1U, freed_after_drain); // [確認_正常系] - reactor_drain() の中で、接続の領域を 1 回だけ解放すること。
}

// 受け付けの待ちが残るリアクターで、reactor_drain が取り消した受け付けの完了を受け取り、2 回目も成功し、
// 破棄の後に同じ名前でリスナーを開けることを確認する。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_F(ipcTransportPipeWindowsTest, DrainWaitsForCancelledAccept)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportPipeWindowsTest.open_listener]

    // Act
    const int first_rc = ops_->reactor_drain(reactor_, deadline_after_ms(2000), nullptr);
    const int second_rc = ops_->reactor_drain(reactor_, deadline_after_ms(2000), nullptr);
    ops_->reactor_destroy(reactor_);
    reactor_ = nullptr; // [手順] - リアクターを破棄する。
    pos_ipc_transport_listener *reopened = nullptr;
    const int reopen_rc = ops_->listener_open(&resolved_, nullptr, &reopened, nullptr);
    if (reopened != nullptr)
    {
        ops_->listener_close(reopened); // [手順] - 開き直したリスナーを閉じる。
    }

    // Assert
    EXPECT_EQ(CPLAT_OK, first_rc);  // [確認_正常系] - 取り消した受け付けの完了通知を受け取れること。
    EXPECT_EQ(CPLAT_OK, second_rc); // [確認_正常系] - 2 回目の reactor_drain() も成功すること。
    EXPECT_EQ(CPLAT_OK, reopen_rc); // [確認_正常系] - 受け付けのパイプが閉じられ、同じ名前でリスナーを開けること。
}

// 完了通知の待ちが期限切れになると、reactor_drain が CPLAT_ERR_TIMEOUT を返して接続を解放せず、
// 2 回目の reactor_drain で続きを受け取って接続を解放することを確認する。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_F(ipcTransportPipeWindowsTest, DrainTimesOutThenResumes)
{
    // Arrange
    open_listener();     // [サブ手順参照 名前=ipcTransportPipeWindowsTest.open_listener]
    connect_and_watch(); // [サブ手順参照 名前=ipcTransportPipeWindowsTest.connect_and_watch]
    NiceMock<Mock_stdlib> mock_stdlib;
    FreeRecord record;
    record_free(mock_stdlib, record);
    NiceMock<Mock_windows> mock_windows;
    void *const conn_ptr = server_conn_;
    ops_->conn_close(server_conn_);
    server_conn_ = nullptr; // [手順] - 読み込みの完了通知が届いていない接続を閉じる。

    // Pre-Assert
    EXPECT_CALL(mock_windows, GetQueuedCompletionStatus(_, _, _, _, _, _, _, _))
        .WillOnce(Invoke(gqcs_timed_out))
        .WillRepeatedly(Invoke(delegate_real_GetQueuedCompletionStatus));
    // [Pre-Assert確認_異常系] - GetQueuedCompletionStatus() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目は完了通知を取り出せずに期限切れ (WAIT_TIMEOUT) を返し、以後は実体へ委ねる。

    // Act
    const int first_rc = ops_->reactor_drain(reactor_, deadline_after_ms(2000), nullptr);
    const size_t freed_after_first = record.count(conn_ptr);
    const int second_rc = ops_->reactor_drain(reactor_, deadline_after_ms(2000), nullptr);
    const size_t freed_after_second = record.count(conn_ptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, first_rc); // [確認_異常系] - 期限までに受け取れなければ CPLAT_ERR_TIMEOUT を返すこと。
    EXPECT_EQ(0U, freed_after_first);       // [確認_異常系] - 期限切れの時点では、接続の領域を解放しないこと。
    EXPECT_EQ(CPLAT_OK, second_rc);         // [確認_正常系] - 2 回目の reactor_drain() で続きを受け取れること。
    EXPECT_EQ(1U,
              freed_after_second); // [確認_正常系] - 2 回目の reactor_drain() で、接続の領域を 1 回だけ解放すること。
}

// 接続の領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、接続ハンドルを返さないことを確認する。
TEST_F(ipcTransportPipeWindowsTest, ClientConnectConnAllocationFailure)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportPipeWindowsTest.open_listener]
    NiceMock<Mock_stdlib> mock_stdlib;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pipe_win_client_connect", 1);
    // [Pre-Assert確認_異常系] - pipe_win_client_connect() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    const int rc = ops_->client_connect(&resolved_, deadline_after_ms(2000), &client_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, client_);            // [確認_異常系] - 接続ハンドルを返さないこと。
}

// リスナーの領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、最初のインスタンスを閉じることを確認する。
TEST_F(ipcTransportPipeWindowsTest, ListenerOpenListenerAllocationFailure)
{
    // Arrange
    NiceMock<Mock_stdlib> mock_stdlib;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pipe_win_listener_open", 1);
    // [Pre-Assert確認_異常系] - pipe_win_listener_open() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    const int rc = ops_->listener_open(&resolved_, nullptr, &listener_, nullptr);
    const int retry_rc = ops_->listener_open(&resolved_, nullptr, &listener_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(CPLAT_OK, retry_rc); // [確認_異常系] - 最初のインスタンスが閉じられ、同じ名前で次のリスナーを開けること。
}

// リアクターの領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返すことを確認する。
TEST_F(ipcTransportPipeWindowsTest, ReactorCreateReactorAllocationFailure)
{
    // Arrange
    ASSERT_EQ(CPLAT_OK, ops_->listener_open(&resolved_, nullptr, &listener_, nullptr));
    // [状態確認] - 名前付きパイプのリスナーを開けること。
    NiceMock<Mock_stdlib> mock_stdlib;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pipe_win_reactor_create", 1);
    // [Pre-Assert確認_異常系] - pipe_win_reactor_create() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    const int rc = ops_->reactor_create(listener_, 8U, &reactor_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, reactor_);           // [確認_異常系] - リアクターを返さないこと。
}

// 受け付けた接続の領域の確保に失敗した場合に、受け付けのイベントを返さずに接続を閉じ、
// 次の接続は受け付けることを確認する。
TEST_F(ipcTransportPipeWindowsTest, ReactorWaitConnAllocationFailure)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportPipeWindowsTest.open_listener]
    ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_ms(2000), &client_, nullptr));
    // [状態確認] - クライアントが接続できること。
    NiceMock<Mock_stdlib> mock_stdlib;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "pipe_win_reactor_wait", 1);
    // [Pre-Assert確認_異常系] - pipe_win_reactor_wait() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    pos_ipc_reactor_event events[4];
    size_t count = 99U;
    const int rc = ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr);
    const int alive = ops_->conn_peer_alive(client_);
    pos_ipc_transport_conn *second_client = nullptr;
    ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_ms(2000), &second_client, nullptr));
    // [状態確認] - 2 つ目のクライアントが接続できること。
    size_t second_count = 0U;
    const int second_rc = ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &second_count, nullptr);
    if ((second_rc == CPLAT_OK) && (second_count == 1U) && (events[0].kind == POS_IPC_REACTOR_EVENT_ACCEPT))
    {
        server_conn_ = events[0].accepted_conn; // [手順] - 2 つ目の接続を取り出す。
    }

    ops_->conn_close(second_client);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);          // [確認_異常系] - 確保に失敗しても、リアクターの待機は成功すること。
    EXPECT_EQ(0U, count);             // [確認_異常系] - 受け付けのイベントを返さないこと。
    EXPECT_EQ(0, alive);              // [確認_異常系] - サーバーが接続を閉じ、クライアントが切断を観測すること。
    EXPECT_EQ(CPLAT_OK, second_rc);   // [確認_正常系] - 次のリアクターの待機が成功すること。
    EXPECT_NE(nullptr, server_conn_); // [確認_正常系] - 次の接続を受け付けること。
}

} // namespace

#endif // PLATFORM_WINDOWS
