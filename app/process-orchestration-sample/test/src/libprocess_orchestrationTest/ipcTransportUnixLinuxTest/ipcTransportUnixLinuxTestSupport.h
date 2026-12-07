#ifndef IPC_TRANSPORT_UNIX_LINUX_TEST_SUPPORT_H
#define IPC_TRANSPORT_UNIX_LINUX_TEST_SUPPORT_H

#include <cplat/base/platform.h>

#if defined(PLATFORM_LINUX)

    #include <testfw.h>
    #include <mock_poll.h>
    #include <mock_stdlib.h>
    #include <mock_unistd.h>
    #include <sys/mock_eventfd.h>
    #include <sys/mock_socket.h>

    #include <cplat/base/error.h>
    #include <cplat/base/result.h>
    #include <cplat/clock/timespan.h>
    #include <cplat/runtime/process.h>
    #include <cplat/sync/sync.h>
    #include <process_orchestration/ipc.h>
    #include <process_orchestration/ipc_transport.h>

    #include "ipc_transport_unix_linux.inject.h"

    #include <algorithm>
    #include <atomic>
    #include <cerrno>
    #include <cstddef>
    #include <cstdint>
    #include <cstdio>
    #include <cstring>
    #include <memory>
    #include <mutex>
    #include <ostream>
    #include <poll.h>
    #include <string>
    #include <sys/eventfd.h>
    #include <sys/socket.h>
    #include <sys/un.h>
    #include <unistd.h>
    #include <vector>

using testing::_;
using testing::AnyNumber;
using testing::Assign;
using testing::AtLeast;
using testing::DoAll;
using testing::Invoke;
using testing::NiceMock;
using testing::Return;
using testing::StrEq;
using testing::TestParamInfo;
using testing::Values;

// 複数のスイートが 1 つの実体を共有する通し番号。定義は ipcTransportUnixLinuxTest.cc に置く。
extern std::atomic<uint32_t> g_name_seq;

namespace
{

inline cplat_timespan span_ms(int64_t milliseconds)
{
    cplat_timespan value{};
    EXPECT_EQ(CPLAT_OK, cplat_timespan_from_milliseconds(milliseconds, &value));
    return value;
}

// 呼び出しの期限を、現在から 2 秒後にする。
inline pos_ipc_deadline deadline_after_2s()
{
    pos_ipc_deadline deadline{};
    EXPECT_EQ(CPLAT_OK, pos_ipc_deadline_from_timeout(span_ms(2000), &deadline));
    return deadline;
}

// 呼び出しの期限を、現在から 100 ミリ秒後にする。期限切れを確かめるテストで使う。
inline pos_ipc_deadline deadline_after_100ms()
{
    pos_ipc_deadline deadline{};
    EXPECT_EQ(CPLAT_OK, pos_ipc_deadline_from_timeout(span_ms(100), &deadline));

    return deadline;
}

// errno に err を設定し、-1 を返す mock の動作を作る。
inline auto fail_with_errno(int err) -> decltype(DoAll(Assign(&errno, err), Return(-1)))
{
    return DoAll(Assign(&errno, err), Return(-1));
}

// 実際の connect を呼んだ後に、接続が進行中であるかのように -1 と err を返す。
// 実際の接続は完了しているため、続く poll と getsockopt (SO_ERROR) は、接続済みのソケットの結果を返す。
inline int connect_then_report_in_progress(const char *file, const int line, const char *func, int sockfd,
                                           const struct sockaddr *addr, socklen_t addrlen, int err)
{
    const int rc = delegate_real_connect(file, line, func, sockfd, addr, addrlen);
    if (rc != 0)
    {
        return rc;
    }

    errno = err;

    return -1;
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
inline void fail_nth_calloc(NiceMock<Mock_stdlib> &mock, const char *func, int nth, AllocationRecord &record)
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
inline bool all_allocations_freed_once(AllocationRecord &record)
{
    std::lock_guard<std::mutex> lock(record.mutex);

    return record.live.empty();
}

// テストごとに異なる抽象名前空間の名前を解決済みエンドポイントへ設定する。
inline pos_ipc_resolved_endpoint make_resolved()
{
    pos_ipc_resolved_endpoint resolved{};
    resolved.backend = POS_IPC_BACKEND_AF_UNIX;
    resolved.scope = POS_IPC_SCOPE_CUSTOM;
    std::snprintf(resolved.address, sizeof(resolved.address), "pos-transport-test-%u-%u",
                  static_cast<unsigned>(cplat_process_get_pid()), static_cast<unsigned>(g_name_seq.fetch_add(1U)));

    return resolved;
}

// 実際の getsockopt を呼んだ後に、SO_PEERCRED の uid だけを自身と異なる値に書き換える。
inline int getsockopt_with_other_uid(const char *file, const int line, const char *func, int sockfd, int level,
                                     int optname, void *optval, socklen_t *optlen)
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
        // [状態確認] - リスナーを開けること。
        ASSERT_EQ(CPLAT_OK, ops_->listener_open(&resolved_, nullptr, &listener_, nullptr));
        // [状態確認] - リアクターを作れること。
        ASSERT_EQ(CPLAT_OK, ops_->reactor_create(listener_, 8U, &reactor_, nullptr));
    }

    // [サブ手順終了]

    // クライアントを接続し、サーバー側で受け付けた接続を取り出す。
    // [サブ手順 名前=ipcTransportUnixLinuxTest.connect_pair]
    void connect_pair()
    {
        // [状態確認] - クライアントが接続できること。
        ASSERT_EQ(CPLAT_OK, ops_->client_connect(&resolved_, deadline_after_2s(), &client_, nullptr));
        pos_ipc_reactor_event events[4];
        size_t count = 0U;
        // [状態確認] - リアクターの待機が成功すること。
        ASSERT_EQ(CPLAT_OK, ops_->reactor_wait(reactor_, span_ms(1000), events, 4U, &count, nullptr));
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

} // namespace

#endif // PLATFORM_LINUX

#endif // IPC_TRANSPORT_UNIX_LINUX_TEST_SUPPORT_H
