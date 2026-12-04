#include <testfw.h>
#include <mock_cplat.h>
#include "sample_filter_share_region.h"

#include <cplat/crt/path.h>
#include <cplat/runtime/process.h>

#include <string>

using namespace testing;

// ローカル ロック取得後の時計失敗でロックを解放することの確認
TEST(sampleFilterShareClockTest, clock_failure_releases_local_lock)
{
    // Arrange
    char temp_dir[PLATFORM_PATH_MAX];
    ASSERT_EQ(CPLAT_OK, cplat_path_get_temp_dir(temp_dir, sizeof(temp_dir), nullptr));
    // [状態確認] - cplat_path_get_temp_dir() の戻り値が CPLAT_OK であること。
    const std::string path =
        std::string(temp_dir) + "/sampleFilterShareClockTest_" + std::to_string(cplat_process_get_pid()) + ".share";
    const std::string lock_path = path + ".lock";
    NiceMock<Mock_cplat> mock;
    sample_filter_share_lock *lock = nullptr;
    auto *local = reinterpret_cast<cplat_local_lock *>(uintptr_t{1});
    auto *process = reinterpret_cast<cplat_interprocess_lock *>(uintptr_t{2});

    // Pre-Assert
    EXPECT_CALL(mock, cplat_local_lock_create(_))
        .WillOnce(
            DoAll(SetArgPointee<0>(local),
                  Return(CPLAT_OK))); // [Pre-Assert確認_正常系] - cplat_local_lock_create() が 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_local_lock_create() から、1 番目の引数が指す先に local を設定して CPLAT_OK を返す。
    EXPECT_CALL(mock, cplat_interprocess_lock_open(StrEq(lock_path), _))
        .WillOnce(DoAll(
            SetArgPointee<1>(process),
            Return(
                CPLAT_OK))); // [Pre-Assert確認_正常系] - cplat_interprocess_lock_open() が、一時ディレクトリの下の排他ファイルのパスを指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_interprocess_lock_open() から、2 番目の引数が指す先に process を設定して CPLAT_OK を返す。

    // Act
    ASSERT_EQ(
        SAMPLE_FILTER_SHARE_REGION_OK,
        sample_filter_share_lock_create(
            path.c_str(),
            &lock)); // [手順] - 実 OS の資源を使用しない排他ハンドルを用意するため、一時ディレクトリの下のパスを指定して sample_filter_share_lock_create() を呼び出す。
    // [状態確認] - sample_filter_share_lock_create() の戻り値が SAMPLE_FILTER_SHARE_REGION_OK であること。

    // Pre-Assert_2
    EXPECT_CALL(mock, cplat_monotonic_time_now(_))
        .WillOnce(DoAll(SetArgPointee<0>(cplat_monotonic_time{1, 0}), Return(CPLAT_OK)))
        .WillOnce(Return(
            CPLAT_ERR_UNKNOWN)); // [Pre-Assert確認_異常系] - cplat_monotonic_time_now() が 2 回呼び出されること。(開始時とローカル ロック取得後の時刻を取得することの確認)
    // [Pre-Assert手順] - cplat_monotonic_time_now() から 1 回目は、1 番目の引数が指す先に {1, 0} を設定して CPLAT_OK を返し、2 回目は CPLAT_ERR_UNKNOWN を返す。
    EXPECT_CALL(mock, cplat_local_lock_lock(local, Truly([](cplat_timespan value)
                                                         { return value.tv_sec == 0 && value.tv_nsec == 100000000; })))
        .WillOnce(Return(
            CPLAT_OK)); // [Pre-Assert確認_異常系] - cplat_local_lock_lock() が local、tv_sec が 0 かつ tv_nsec が 100000000 のタイムアウトを指定して 1 回呼び出されること。
                        // [Pre-Assert手順] - cplat_local_lock_lock() から CPLAT_OK を返す。
    EXPECT_CALL(mock, cplat_local_lock_unlock(local))
        .WillOnce(
            Return()); // [Pre-Assert確認_異常系] - cplat_local_lock_unlock() が local を指定して 1 回呼び出されること。(取得したローカル ロックを解放することの確認)
                       // [Pre-Assert手順] - cplat_local_lock_unlock() から戻る。
    EXPECT_CALL(mock, cplat_interprocess_lock_lock(_, _))
        .Times(
            0); // [Pre-Assert確認_異常系] - cplat_interprocess_lock_lock() が呼び出されないこと。(時計失敗後にプロセス間ロックを取得しないことの確認)
    EXPECT_CALL(mock, cplat_local_lock_dispose(local))
        .WillOnce(
            Return()); // [Pre-Assert確認_正常系] - cplat_local_lock_dispose() が local を指定して 1 回呼び出されること。
                       // [Pre-Assert手順] - cplat_local_lock_dispose() から戻る。(センチネルの破棄を実 OS へ渡さない)
    EXPECT_CALL(mock, cplat_interprocess_lock_dispose(process))
        .WillOnce(
            Return()); // [Pre-Assert確認_正常系] - cplat_interprocess_lock_dispose() が process を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_interprocess_lock_dispose() から戻る。(センチネルの破棄を実 OS へ渡さない)

    // Act_2
    auto result = sample_filter_share_lock_acquire(
        lock,
        100); // [手順] - 100 を指定して sample_filter_share_lock_acquire() を呼び出す。(ロック取得後の時計を失敗させる)
    sample_filter_share_lock_dispose(
        &lock); // [手順] - テスト用の排他ハンドルを指定して sample_filter_share_lock_dispose() を呼び出す。

    // Assert_2
    EXPECT_EQ(SAMPLE_FILTER_SHARE_REGION_FAILED, result); // [確認_異常系] - 時計失敗を返すこと。
    EXPECT_EQ(nullptr, lock);                             // [確認_正常系] - 所有ハンドルを破棄すること。
}
