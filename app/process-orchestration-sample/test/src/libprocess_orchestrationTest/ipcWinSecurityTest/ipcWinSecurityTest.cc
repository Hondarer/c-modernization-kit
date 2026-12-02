#include <cplat/base/platform.h>

#if defined(PLATFORM_WINDOWS)

    #define _HAS_STD_BYTE 0
    #include <testfw.h>
    #include <mock_stdlib.h>

    #include <cplat/base/result.h>
    #include <process_orchestration/ipc_win_security.h>

    #include <algorithm>
    #include <memory>
    #include <mutex>
    #include <vector>

using testing::_;
using testing::AnyNumber;
using testing::AtLeast;
using testing::Invoke;
using testing::NiceMock;
using testing::StrEq;

namespace
{

// 委譲した確保が返したポインターと、まだ free に渡されていないポインターを記録する。
// free は、対象の外の確保の解放でも呼ばれ、解放の後に同じアドレスが再び確保される。
// このため、free の回数は数えず、記録した確保のうち未解放のものだけを live に残す。
struct AllocationRecord
{
    std::mutex mutex;
    std::vector<void *> allocated;
    std::vector<void *> live;
};

// 指定した関数の中の nth 回目 (1 始まり) の malloc だけを失敗させ、それ以外は実体へ委ねて結果を記録する。
// free は、実体へ委ねる前に渡されたポインターを記録する。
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

class ipcWinSecurityTest : public ::testing::Test
{
};

// 現在のユーザーの SID の文字列の取得で、トークンのユーザー情報の確保に失敗した場合に、
// CPLAT_ERR_OUT_OF_MEMORY を返すことを確認する。
TEST_F(ipcWinSecurityTest, GetCurrentUserSidStringTokenUserAllocationFailure)
{
    // Arrange
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;
    wchar_t sid_text[POS_IPC_WIN_SID_STRING_MAX] = {};

    // Pre-Assert
    fail_nth_malloc(mock_stdlib, "read_token_user", 1, record);
    // [Pre-Assert確認_異常系] - read_token_user() の中の malloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の malloc() は NULL を返す。

    // Act
    const int rc = pos_ipc_win_get_current_user_sid_string(sid_text, POS_IPC_WIN_SID_STRING_MAX, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
}

// 作成ユーザーだけを許可するセキュリティ記述子の作成で、トークンのユーザー情報の確保に失敗した場合に、
// CPLAT_ERR_OUT_OF_MEMORY を返し、セキュリティ記述子を返さないことを確認する。
TEST_F(ipcWinSecurityTest, MakeOwnerSecurityTokenUserAllocationFailure)
{
    // Arrange
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;
    SECURITY_ATTRIBUTES attributes{};
    PSECURITY_DESCRIPTOR descriptor = reinterpret_cast<PSECURITY_DESCRIPTOR>(&attributes);

    // Pre-Assert
    fail_nth_malloc(mock_stdlib, "read_token_user", 1, record);
    // [Pre-Assert確認_異常系] - read_token_user() の中の malloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の malloc() は NULL を返す。

    // Act
    const int rc = pos_ipc_win_make_owner_security(1, &attributes, &descriptor, nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(nullptr, descriptor);         // [確認_異常系] - セキュリティ記述子を返さないこと。
}

// プロセスのユーザーの確認で、自身のトークンのユーザー情報の確保に失敗した場合に、
// CPLAT_ERR_OUT_OF_MEMORY を返すことを確認する。
TEST_F(ipcWinSecurityTest, VerifyProcessUserSelfTokenUserAllocationFailure)
{
    // Arrange
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_malloc(mock_stdlib, "read_token_user", 1, record);
    // [Pre-Assert確認_異常系] - read_token_user() の中の malloc() が 1 回以上呼び出されること。
    // [Pre-Assert手順] - 1 回目の malloc() (自身のトークン) は NULL を返す。

    // Act
    const int rc = pos_ipc_win_verify_process_user(GetCurrentProcessId(), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
}

// プロセスのユーザーの確認で、相手のトークンのユーザー情報の確保に失敗した場合に、
// CPLAT_ERR_OUT_OF_MEMORY を返し、自身のトークンのユーザー情報を解放することを確認する。
TEST_F(ipcWinSecurityTest, VerifyProcessUserPeerTokenUserAllocationFailure)
{
    // Arrange
    NiceMock<Mock_stdlib> mock_stdlib;
    AllocationRecord record;

    // Pre-Assert
    fail_nth_malloc(mock_stdlib, "read_token_user", 2, record);
    // [Pre-Assert確認_異常系] - read_token_user() の中の malloc() が 2 回以上呼び出されること。
    // [Pre-Assert手順] - 2 回目の malloc() (相手のトークン) は NULL を返す。

    // Act
    const int rc = pos_ipc_win_verify_process_user(GetCurrentProcessId(), nullptr);

    // Assert
    EXPECT_EQ(CPLAT_ERR_OUT_OF_MEMORY, rc); // [確認_異常系] - 確保の失敗を CPLAT_ERR_OUT_OF_MEMORY で返すこと。
    EXPECT_EQ(1U, record.allocated.size()); // [確認_異常系] - 1 回目の malloc() (自身のトークン) が成功していること。
    EXPECT_TRUE(all_allocations_freed_once(record)); // [確認_異常系] - 1 回目のバッファーが 1 回だけ解放されること。
}

} // namespace

#endif // PLATFORM_WINDOWS
