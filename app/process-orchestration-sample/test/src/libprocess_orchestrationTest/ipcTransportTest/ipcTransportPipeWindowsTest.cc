#include <cplat/base/platform.h>

#if defined(PLATFORM_WINDOWS)

    #define _HAS_STD_BYTE 0
    #include <testfw.h>
    #include <mock_windows.h>

    #include <cplat/base/result.h>
    #include <cplat/clock/timespan.h>
    #include <cplat/runtime/process.h>
    #include <process_orchestration/ipc_transport.h>

    #include <atomic>
    #include <cstdio>

using testing::_;
using testing::InSequence;
using testing::Invoke;
using testing::NiceMock;
using testing::Return;

namespace
{

std::atomic<uint32_t> g_pipe_seq{1U};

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

class IpcTransportPipeWindowsTest : public ::testing::Test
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

        if (reactor_ != nullptr)
        {
            ops_->reactor_destroy(reactor_);
        }

        if (listener_ != nullptr)
        {
            ops_->listener_close(listener_);
        }
    }

    const pos_ipc_transport_ops *ops_ = nullptr;
    pos_ipc_resolved_endpoint resolved_{};
    pos_ipc_transport_listener *listener_ = nullptr;
    pos_ipc_transport_reactor *reactor_ = nullptr;
    pos_ipc_transport_conn *client_ = nullptr;
};

// 期限を過ぎた受信は、入出力を取り消し、完了を待ってから戻ることを確認する (BL-005)。
// pos-req: id=POS-IPC-FUNC-006; uuid=2da5bf82-b153-4fcf-b007-f3665891eb22
TEST_F(IpcTransportPipeWindowsTest, TimedOutReadWaitsForCancelledIoBeforeReturning)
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

} // namespace

#endif // PLATFORM_WINDOWS
