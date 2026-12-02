#include <cplat/base/platform.h>

#if defined(PLATFORM_LINUX)

    #include <testfw.h>
    #include <mock_stdlib.h>
    #include <sys/mock_socket.h>

    #include <cplat/base/result.h>
    #include <cplat/clock/timespan.h>
    #include <cplat/runtime/process.h>
    #include <process_orchestration/ipc_transport.h>

    #include <algorithm>
    #include <atomic>
    #include <cerrno>
    #include <cstddef>
    #include <cstdint>
    #include <cstdio>
    #include <cstring>
    #include <memory>
    #include <mutex>
    #include <string>
    #include <sys/socket.h>
    #include <sys/un.h>
    #include <unistd.h>
    #include <vector>

using testing::_;
using testing::AnyNumber;
using testing::AtLeast;
using testing::Invoke;
using testing::NiceMock;
using testing::Return;
using testing::StrEq;

namespace
{

std::atomic<uint32_t> g_name_seq{1U};

cplat_timespan span_ms(int64_t milliseconds)
{
    cplat_timespan value{};
    EXPECT_EQ(CPLAT_OK, cplat_timespan_from_milliseconds(milliseconds, &value));
    return value;
}

// 呼び出しの期限を、現在から 2 秒後にする。
pos_ipc_deadline deadline_after_2s()
{
    pos_ipc_deadline deadline{};
    EXPECT_EQ(CPLAT_OK, pos_ipc_deadline_from_timeout(span_ms(2000), &deadline));
    return deadline;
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

// 指定した関数の中の nth 回目 (1 始まり) の calloc だけを失敗させ、それ以外は実体へ委ねて結果を記録する。
// free は、実体へ委ねる前に渡されたポインターを記録する。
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

// 委譲した確保のすべてが free に渡されたかを返す。
// 同じポインターの 2 回目の free は、実体の free が異常として検出する。
bool all_allocations_freed_once(AllocationRecord &record)
{
    std::lock_guard<std::mutex> lock(record.mutex);

    return record.live.empty();
}

// テストごとに異なる抽象名前空間の名前を解決済みエンドポイントへ設定する。
pos_ipc_resolved_endpoint make_resolved()
{
    pos_ipc_resolved_endpoint resolved{};
    resolved.backend = POS_IPC_BACKEND_AF_UNIX;
    resolved.scope = POS_IPC_SCOPE_CUSTOM;
    std::snprintf(resolved.address, sizeof(resolved.address), "pos-transport-test-%u-%u",
                  static_cast<unsigned>(cplat_process_get_pid()), static_cast<unsigned>(g_name_seq.fetch_add(1U)));

    return resolved;
}

// 実際の getsockopt を呼んだ後に、SO_PEERCRED の uid だけを自身と異なる値に書き換える。
int getsockopt_with_other_uid(const char *file, const int line, const char *func, int sockfd, int level, int optname,
                              void *optval, socklen_t *optlen)
{
    const int rc = delegate_real_getsockopt(file, line, func, sockfd, level, optname, optval, optlen);
    if ((rc == 0) && (level == SOL_SOCKET) && (optname == SO_PEERCRED))
    {
        static_cast<struct ucred *>(optval)->uid = geteuid() + 1U;
    }

    return rc;
}

class ipcTransportUnixLinuxTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        ops_ = pos_ipc_transport_unix_linux_ops();
        resolved_ = make_resolved();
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
            ops_->reactor_destroy(reactor_);
        }

        if (listener_ != nullptr)
        {
            ops_->listener_close(listener_);
        }
    }

    // リスナーとリアクターを開く。
    // [サブ手順 名前=ipcTransportUnixLinuxTest.open_listener]
    void open_listener()
    {
        ASSERT_EQ(CPLAT_OK, ops_->listener_open(&resolved_, nullptr, &listener_, nullptr));
        // [状態確認] - リスナーを開けること。
        ASSERT_EQ(CPLAT_OK, ops_->reactor_create(listener_, 8U, &reactor_, nullptr));
        // [状態確認] - リアクターを作れること。
    }

    // [サブ手順終了]

    // クライアントを接続し、サーバー側で受け付けた接続を取り出す。
    // [サブ手順 名前=ipcTransportUnixLinuxTest.connect_pair]
    void connect_pair()
    {
        ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_2s(), &client_, nullptr));
        // [状態確認] - クライアントが接続できること。
        pos_ipc_reactor_event events[4];
        size_t count = 0U;
        ASSERT_EQ(CPLAT_OK, ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr));
        // [状態確認] - リアクターの待機が成功すること。
        ASSERT_EQ(1U, count);                                    // [状態確認] - イベントが 1 件届くこと。
        ASSERT_EQ(POS_IPC_REACTOR_EVENT_ACCEPT, events[0].kind); // [状態確認] - 受け付けのイベントであること。
        server_conn_ = events[0].accepted_conn;
    }

    // [サブ手順終了]

    const pos_ipc_transport_ops *ops_ = nullptr;
    pos_ipc_resolved_endpoint resolved_{};
    pos_ipc_transport_listener *listener_ = nullptr;
    pos_ipc_transport_reactor *reactor_ = nullptr;
    pos_ipc_transport_conn *client_ = nullptr;
    pos_ipc_transport_conn *server_conn_ = nullptr;
};

// クライアントは、接続先のサーバーの実効 uid が自身と異なる場合に CPLAT_ERR_PERMISSION_DENIED を返すことを確認する。
// pos-req: id=POS-IPC-FUNC-004; uuid=21dd1a57-0e06-4ec1-9d5f-ee91940e0706
TEST_F(ipcTransportUnixLinuxTest, ClientRejectsServerWithDifferentUid)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    NiceMock<Mock_sys_socket> mock_socket;

    // Pre-Assert
    EXPECT_CALL(mock_socket, getsockopt(_, _, _, _, SOL_SOCKET, SO_PEERCRED, _, _))
        .WillOnce(Invoke(getsockopt_with_other_uid));
    // [Pre-Assert確認_異常系] - SOL_SOCKET と SO_PEERCRED を指定した getsockopt() が 1 回呼び出されること。
    // [Pre-Assert手順] - 相手の uid を自身と異なる値にして返す。

    // Act
    const int rc = ops_->client_connect(&resolved_, deadline_after_2s(), &client_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_PERMISSION_DENIED, rc); // [確認_異常系] - 実効 uid が異なるサーバーへの接続が拒否されること。
    EXPECT_EQ(nullptr, client_);                // [確認_異常系] - 接続ハンドルを返さないこと。
}

// サーバーは、受け付けた接続の実効 uid が自身と異なる場合に、接続を閉じて受け付けのイベントを返さないことを確認する。
// pos-req: id=POS-IPC-FUNC-004; uuid=21dd1a57-0e06-4ec1-9d5f-ee91940e0706
TEST_F(ipcTransportUnixLinuxTest, ServerRejectsClientWithDifferentUid)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    const int raw_fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    ASSERT_GE(raw_fd, 0); // [状態確認] - 生のソケットを作れること。
    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    const size_t name_len = std::strlen(resolved_.address);
    std::memcpy(&addr.sun_path[1], resolved_.address, name_len);
    ASSERT_EQ(0, connect(raw_fd, reinterpret_cast<struct sockaddr *>(&addr),
                         static_cast<socklen_t>(offsetof(struct sockaddr_un, sun_path) + 1U + name_len)));
    // [状態確認] - 生のソケットで接続できること。
    NiceMock<Mock_sys_socket> mock_socket;

    // Pre-Assert
    EXPECT_CALL(mock_socket, getsockopt(_, _, _, _, SOL_SOCKET, SO_PEERCRED, _, _))
        .WillOnce(Invoke(getsockopt_with_other_uid));
    // [Pre-Assert確認_異常系] - SOL_SOCKET と SO_PEERCRED を指定した getsockopt() が 1 回呼び出されること。
    // [Pre-Assert手順] - 相手の uid を自身と異なる値にして返す。

    // Act
    pos_ipc_reactor_event events[4];
    size_t count = 99U;
    const int rc = ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr);
    char byte = 0;
    const ssize_t received = recv(raw_fd, &byte, 1U, 0);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);                  // [確認_異常系] - リアクターの待機は成功すること。
    EXPECT_EQ(0U, count);                     // [確認_異常系] - 実効 uid が異なる接続の受け付けイベントを返さないこと。
    EXPECT_EQ(0, static_cast<int>(received)); // [確認_異常系] - サーバーが接続を閉じ、クライアントが EOF を受けること。

    close(raw_fd);
}

// accept4 が失敗した場合に、受け付けのイベントを返さずに待機を終えることを確認する。
// pos-req: id=POS-IPC-QUAL-002; uuid=9abec05d-e7b4-4b26-8a11-e1aa4f830a51
TEST_F(ipcTransportUnixLinuxTest, AcceptFailureProducesNoEvent)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    const int raw_fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    ASSERT_GE(raw_fd, 0); // [状態確認] - 生のソケットを作れること。
    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    const size_t name_len = std::strlen(resolved_.address);
    std::memcpy(&addr.sun_path[1], resolved_.address, name_len);
    ASSERT_EQ(0, connect(raw_fd, reinterpret_cast<struct sockaddr *>(&addr),
                         static_cast<socklen_t>(offsetof(struct sockaddr_un, sun_path) + 1U + name_len)));
    // [状態確認] - 生のソケットで接続できること。
    NiceMock<Mock_sys_socket> mock_socket;

    // Pre-Assert
    EXPECT_CALL(mock_socket, accept4(_, _, _, _, _, _, SOCK_NONBLOCK | SOCK_CLOEXEC))
        .WillOnce(Invoke(
            [](const char *, const int, const char *, int, struct sockaddr *, socklen_t *, int)
            {
                errno = EMFILE;
                return -1;
            }));
    // [Pre-Assert確認_異常系] - SOCK_NONBLOCK と SOCK_CLOEXEC の論理和を指定した accept4() が 1 回呼び出されること。
    // [Pre-Assert手順] - EMFILE で失敗する。

    // Act
    pos_ipc_reactor_event events[4];
    size_t count = 99U;
    const int rc = ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc); // [確認_異常系] - accept4() が失敗しても、リアクターの待機は成功すること。
    EXPECT_EQ(0U, count);    // [確認_異常系] - 受け付けのイベントを返さないこと。

    close(raw_fd);
}

// 受信が EINTR と部分受信を繰り返しても、指定した長さを受信し終えることを確認する。
// pos-req: id=POS-IPC-FUNC-002; uuid=8d371e45-04b1-4607-9d59-c9bf0c053c7e
TEST_F(ipcTransportUnixLinuxTest, RecvAllHandlesEintrAndPartialReads)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    connect_pair();  // [サブ手順参照 名前=ipcTransportUnixLinuxTest.connect_pair]
    const char payload[8] = {'0', '1', '2', '3', '4', '5', '6', '7'};
    ASSERT_EQ(CPLAT_OK, ops_->conn_send_all(client_, payload, sizeof(payload), deadline_after_2s(), nullptr));
    // [状態確認] - クライアントから 8 バイトを送れること。
    NiceMock<Mock_sys_socket> mock_socket;

    // Pre-Assert
    EXPECT_CALL(mock_socket, recv(_, _, _, _, _, _, _))
        .WillOnce(Invoke(
            [](const char *, const int, const char *, int, void *, size_t, int)
            {
                errno = EINTR;
                return static_cast<ssize_t>(-1);
            }))
        .WillRepeatedly(
            Invoke([](const char *file, const int line, const char *func, int fd, void *buf, size_t len, int flags)
                   { return delegate_real_recv(file, line, func, fd, buf, (len > 3U) ? 3U : len, flags); }));
    // [Pre-Assert確認_正常系] - recv() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 最初の呼び出しは EINTR で失敗し、以後は 1 回に最大 3 バイトだけを受信する。

    // Act
    char received[8] = {};
    const int rc = ops_->conn_recv_all(server_conn_, received, sizeof(received), deadline_after_2s(), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);                                       // [確認_正常系] - 受信が成功すること。
    EXPECT_EQ(0, std::memcmp(payload, received, sizeof(payload))); // [確認_正常系] - 受信したデータが一致すること。
}

// 送信が部分送信を繰り返しても、指定した長さを送信し終えることを確認する。
// pos-req: id=POS-IPC-FUNC-002; uuid=8d371e45-04b1-4607-9d59-c9bf0c053c7e
TEST_F(ipcTransportUnixLinuxTest, SendAllHandlesPartialWrites)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    connect_pair();  // [サブ手順参照 名前=ipcTransportUnixLinuxTest.connect_pair]
    const char payload[8] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    NiceMock<Mock_sys_socket> mock_socket;

    // Pre-Assert
    EXPECT_CALL(mock_socket, send(_, _, _, _, _, _, _))
        .Times(4)
        .WillRepeatedly(Invoke(
            [](const char *file, const int line, const char *func, int fd, const void *buf, size_t len, int flags)
            { return delegate_real_send(file, line, func, fd, buf, (len > 2U) ? 2U : len, flags); }));
    // [Pre-Assert確認_正常系] - send() が 4 回呼び出されること。
    // [Pre-Assert手順] - 1 回に最大 2 バイトだけを送信する。

    // Act
    const int rc = ops_->conn_send_all(client_, payload, sizeof(payload), deadline_after_2s(), nullptr);
    char received[8] = {};
    const int recv_rc = ops_->conn_recv_all(server_conn_, received, sizeof(received), deadline_after_2s(), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_OK, rc);                                       // [確認_正常系] - 送信が成功すること。
    EXPECT_EQ(CPLAT_OK, recv_rc);                                  // [確認_正常系] - 受信側で全量を受信できること。
    EXPECT_EQ(0, std::memcmp(payload, received, sizeof(payload))); // [確認_正常系] - 受信したデータが一致すること。
}

// 相手が切断したことを、送信の前の確認で検出できることを確認する。
// pos-req: id=POS-IPC-QUAL-005; uuid=b5fbe1ab-1317-4518-aeb9-40c101b1ba99
TEST_F(ipcTransportUnixLinuxTest, PeerAliveDetectsClosedPeer)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    connect_pair();  // [サブ手順参照 名前=ipcTransportUnixLinuxTest.connect_pair]

    // Act
    const int alive_before = ops_->conn_peer_alive(client_);
    ops_->conn_close(server_conn_);
    server_conn_ = nullptr; // [手順] - サーバー側の接続を閉じる。
    const int alive_after = ops_->conn_peer_alive(client_);

    // Assert
    EXPECT_EQ(1, alive_before); // [確認_正常系] - 相手が接続中なら、再利用できると判断すること。
    EXPECT_EQ(0, alive_after);  // [確認_異常系] - 相手が切断した後は、再利用できないと判断すること。
}

// 同じ名前のリスナーを 2 つ開くと、2 つ目が CPLAT_ERR_BUSY になることを確認する。
// pos-req: id=POS-IPC-FUNC-008; uuid=2eff997e-37d4-4f5c-9c4c-23848b3ca98e
TEST_F(ipcTransportUnixLinuxTest, SecondListenerWithSameNameIsBusy)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    pos_ipc_transport_listener *second = nullptr;

    // Act
    const int rc = ops_->listener_open(&resolved_, nullptr, &second, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_BUSY, rc); // [確認_異常系] - 同じ名前の bind が CPLAT_ERR_BUSY で失敗すること。
    EXPECT_EQ(nullptr, second);    // [確認_異常系] - リスナーを返さないこと。
}

// 抽象名前空間の名前が 107 バイトを超える場合に CPLAT_ERR_INVALID_ARGUMENT を返すことを確認する。
// pos-req: id=POS-IPC-CONS-002; uuid=20f267ed-2fb6-48da-9dec-880b095654ae
TEST_F(ipcTransportUnixLinuxTest, TooLongAbstractNameIsRejected)
{
    // Arrange
    pos_ipc_resolved_endpoint long_resolved = make_resolved();
    std::memset(long_resolved.address, 'n', 108U);
    long_resolved.address[108] = '\0';

    // Act
    const int listen_rc = ops_->listener_open(&long_resolved, nullptr, &listener_, nullptr);
    const int connect_rc = ops_->client_connect(&long_resolved, deadline_after_2s(), &client_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, listen_rc);  // [確認_異常系] - リスナーが長すぎる名前を拒否すること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, connect_rc); // [確認_異常系] - クライアントが長すぎる名前を拒否すること。
}

// 接続の領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、ソケットを閉じることを確認する。
TEST_F(ipcTransportUnixLinuxTest, ClientConnectConnAllocationFailure)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "unix_linux_client_connect", 1, record);
    // [Pre-Assert確認_異常系] - unix_linux_client_connect() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    const int rc = ops_->client_connect(&resolved_, deadline_after_2s(), &client_, nullptr);
    pos_ipc_reactor_event events[4];
    size_t count = 0U;
    const int wait_rc = ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr);
    if ((wait_rc == CPLAT_OK) && (count == 1U) && (events[0].kind == POS_IPC_REACTOR_EVENT_ACCEPT))
    {
        server_conn_ = events[0].accepted_conn; // [手順] - サーバー側で受け付けた接続を取り出す。
    }

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, client_);            // [確認_異常系] - 接続ハンドルを返さないこと。
    ASSERT_NE(nullptr, server_conn_);       // [確認_異常系] - サーバー側では接続を受け付けていること。
    EXPECT_EQ(0,
              ops_->conn_peer_alive(
                  server_conn_)); // [確認_異常系] - クライアントのソケットが閉じられ、サーバー側が切断を観測すること。
}

// リスナーの領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、ソケットを閉じることを確認する。
TEST_F(ipcTransportUnixLinuxTest, ListenerOpenListenerAllocationFailure)
{
    // Arrange
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "unix_linux_listener_open", 1, record);
    // [Pre-Assert確認_異常系] - unix_linux_listener_open() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    const int rc = ops_->listener_open(&resolved_, nullptr, &listener_, nullptr);
    const int retry_rc = ops_->listener_open(&resolved_, nullptr, &listener_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(CPLAT_OK, retry_rc);          // [確認_異常系] - ソケットが閉じられ、同じ名前で次のリスナーを開けること。
}

// リアクターの領域の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返すことを確認する。
TEST_F(ipcTransportUnixLinuxTest, ReactorCreateReactorAllocationFailure)
{
    // Arrange
    ASSERT_EQ(CPLAT_OK,
              ops_->listener_open(&resolved_, nullptr, &listener_, nullptr)); // [状態確認] - リスナーを開けること。
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "unix_linux_reactor_create", 1, record);
    // [Pre-Assert確認_異常系] - unix_linux_reactor_create() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    const int rc = ops_->reactor_create(listener_, 8U, &reactor_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, reactor_);           // [確認_異常系] - リアクターを返さないこと。
}

// リアクターの entries の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcTransportUnixLinuxTest, ReactorCreateEntriesAllocationFailure)
{
    // Arrange
    ASSERT_EQ(CPLAT_OK,
              ops_->listener_open(&resolved_, nullptr, &listener_, nullptr)); // [状態確認] - リスナーを開けること。
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "unix_linux_reactor_create", 2, record);
    // [Pre-Assert確認_異常系] - unix_linux_reactor_create() の中の calloc() が 2 回以上呼び出されること。
    // [Pre-Assert手順] - 2 回目の calloc() (entries) は NULL を返す。

    // Act
    const int rc = ops_->reactor_create(listener_, 8U, &reactor_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, reactor_);           // [確認_異常系] - リアクターを返さないこと。
    EXPECT_EQ(3U, record.allocated.size()); // [確認_異常系] - 失敗の前後で、ほかの 3 つの calloc() が成功していること。
    EXPECT_TRUE(all_allocations_freed_once(
        record)); // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
}

// リアクターの poll_fds の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcTransportUnixLinuxTest, ReactorCreatePollFdsAllocationFailure)
{
    // Arrange
    ASSERT_EQ(CPLAT_OK,
              ops_->listener_open(&resolved_, nullptr, &listener_, nullptr)); // [状態確認] - リスナーを開けること。
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "unix_linux_reactor_create", 3, record);
    // [Pre-Assert確認_異常系] - unix_linux_reactor_create() の中の calloc() が 3 回以上呼び出されること。
    // [Pre-Assert手順] - 3 回目の calloc() (poll_fds) は NULL を返す。

    // Act
    const int rc = ops_->reactor_create(listener_, 8U, &reactor_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, reactor_);           // [確認_異常系] - リアクターを返さないこと。
    EXPECT_EQ(3U, record.allocated.size()); // [確認_異常系] - 失敗の前後で、ほかの 3 つの calloc() が成功していること。
    EXPECT_TRUE(all_allocations_freed_once(
        record)); // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
}

// リアクターの poll_map の確保に失敗した場合に、CPLAT_ERR_OUT_OF_MEMORY を返し、確保済みの領域を解放することを確認する。
TEST_F(ipcTransportUnixLinuxTest, ReactorCreatePollMapAllocationFailure)
{
    // Arrange
    ASSERT_EQ(CPLAT_OK,
              ops_->listener_open(&resolved_, nullptr, &listener_, nullptr)); // [状態確認] - リスナーを開けること。
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "unix_linux_reactor_create", 4, record);
    // [Pre-Assert確認_異常系] - unix_linux_reactor_create() の中の calloc() が 4 回以上呼び出されること。
    // [Pre-Assert手順] - 4 回目の calloc() (poll_map) は NULL を返す。

    // Act
    const int rc = ops_->reactor_create(listener_, 8U, &reactor_, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, reactor_);           // [確認_異常系] - リアクターを返さないこと。
    EXPECT_EQ(3U, record.allocated.size()); // [確認_異常系] - 失敗の前後で、ほかの 3 つの calloc() が成功していること。
    EXPECT_TRUE(all_allocations_freed_once(
        record)); // [確認_異常系] - 成功した calloc() の領域が、それぞれ 1 回ずつ解放されること。
}

// 受け付けた接続の領域の確保に失敗した場合に、受け付けのイベントを返さずに接続を閉じ、次の接続は受け付けることを確認する。
TEST_F(ipcTransportUnixLinuxTest, AcceptPeerConnAllocationFailure)
{
    // Arrange
    open_listener(); // [サブ手順参照 名前=ipcTransportUnixLinuxTest.open_listener]
    ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_2s(), &client_, nullptr));
    // [状態確認] - クライアントが接続できること。
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_calloc(mock_stdlib, "accept_peer", 1, record);
    // [Pre-Assert確認_異常系] - accept_peer() の中の calloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の calloc() は NULL を返す。

    // Act
    pos_ipc_reactor_event events[4];
    size_t count = 99U;
    const int rc = ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr);
    const int alive = ops_->conn_peer_alive(client_);
    pos_ipc_transport_conn *second_client = nullptr;
    ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_2s(), &second_client, nullptr));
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
    EXPECT_NE(nullptr, server_conn_); // [確認_正常系] - 次の接続は受け付けること。
}

} // namespace

#endif // PLATFORM_LINUX
