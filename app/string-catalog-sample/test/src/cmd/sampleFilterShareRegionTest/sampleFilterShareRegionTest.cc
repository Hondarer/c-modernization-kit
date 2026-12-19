#include "../sampleFilterShareTest.h"

// 既存の領域が必要な大きさに満たない場合は、作り直さずに開くことを拒否することの確認
// [サブ手順参照 名前=sampleFilterShareTest.SetUp]
TEST_F(sampleFilterShareTest, open_rejects_existing_region_too_small)
{
    // Arrange
    sample_filter_share *other = nullptr;

    // Pre-Assert

    // Act
    int actual_ret = sample_filter_share_open(
        path_.c_str(), lock_, kLineCapacity, kLineSize + 8U,
        &other); // [手順] - 行幅を広げて、既存の領域より大きな大きさを指定して sample_filter_share_open() を呼び出す。

    // Assert
    // [確認_異常系] - sample_filter_share_open() の戻り値が CPLAT_ERR_CORRUPT_DESCRIPTOR であること。(大きさが足りない領域を拒否したことの確認)
    EXPECT_EQ(CPLAT_ERR_CORRUPT_DESCRIPTOR, actual_ret);
    EXPECT_EQ(nullptr, other); // [確認_異常系] - other が nullptr であること。(ハンドルを返さないことの確認)
}
// [サブ手順参照 名前=sampleFilterShareTest.TearDown]

// 既存の領域が必要な大きさより大きい場合は受け付け、先頭の必要な大きさだけを使うことの確認
// [サブ手順参照 名前=sampleFilterShareTest.SetUp]
TEST_F(sampleFilterShareTest, open_accepts_existing_region_larger_than_required)
{
    // Arrange
    sample_filter_share *other = nullptr;
    size_t actual_source_size = 0U;

    // Pre-Assert

    // Act
    int actual_ret = sample_filter_share_open(
        path_.c_str(), lock_, kLineCapacity, kLineSize - 8U,
        &other); // [手順] - 行幅を狭めて、既存の領域より小さな大きさを指定して sample_filter_share_open() を呼び出す。
    const void *actual_source = sample_filter_share_get_source(other, &actual_source_size);

    // Assert
    // [確認_正常系] - sample_filter_share_open() の戻り値が CPLAT_OK であること。(大きい領域を受け付けたことの確認)
    EXPECT_EQ(CPLAT_OK, actual_ret);
    // [確認_正常系] - sample_filter_share_get_source() の戻り値が nullptr 以外であること。
    EXPECT_NE(nullptr, actual_source);
    // [確認_正常系] - actual_source_size が CPLAT_STRING_CATALOG_FILTER_SOURCE_SIZE(kLineCapacity, kLineSize - 8U) と一致すること。(必要な大きさだけをソース領域として使ったことの確認)
    EXPECT_EQ((size_t)CPLAT_STRING_CATALOG_FILTER_SOURCE_SIZE(kLineCapacity, kLineSize - 8U), actual_source_size);

    sample_filter_share_close(&other);
}
// [サブ手順参照 名前=sampleFilterShareTest.TearDown]

// 別に作成した排他 (別プロセスに見立てる) が保持している間は、待ち時間のうちに取得できないことの確認
// [サブ手順参照 名前=sampleFilterShareTest.SetUp]
TEST_F(sampleFilterShareTest, lock_held_by_another_handle_times_out)
{
    // Arrange
    sample_filter_share_lock *another = nullptr;
    // [状態] - 同じパスで別の排他を作成する。
    // [状態確認] - sample_filter_share_lock_create() の戻り値が SAMPLE_FILTER_SHARE_REGION_OK であること。
    ASSERT_EQ(SAMPLE_FILTER_SHARE_REGION_OK, sample_filter_share_lock_create(path_.c_str(), &another));
    // [状態] - 別の排他を保持する。
    // [状態確認] - sample_filter_share_lock_acquire() の戻り値が SAMPLE_FILTER_SHARE_REGION_OK であること。
    ASSERT_EQ(SAMPLE_FILTER_SHARE_REGION_OK,
              sample_filter_share_lock_acquire(another, SAMPLE_FILTER_SHARE_WAIT_FOREVER));

    // Pre-Assert

    // Act
    const sample_filter_share_region_result actual_while_held = sample_filter_share_lock_acquire(
        lock_, 0); // [手順] - 排他が保持されている間に、待たない指定で sample_filter_share_lock_acquire() を呼び出す。
    const sample_filter_share_region_result actual_another_release = sample_filter_share_lock_release(
        another); // [手順] - 別の排他を指定して sample_filter_share_lock_release() を呼び出す。
    const sample_filter_share_region_result actual_after_release = sample_filter_share_lock_acquire(
        lock_, 0); // [手順] - 排他が解放された後に、待たない指定で sample_filter_share_lock_acquire() を呼び出す。

    // Assert
    // [確認_異常系] - 保持されている間の sample_filter_share_lock_acquire() の戻り値が SAMPLE_FILTER_SHARE_REGION_TIMEOUT であること。(保持されている間は取得できないことの確認)
    EXPECT_EQ(SAMPLE_FILTER_SHARE_REGION_TIMEOUT, actual_while_held);
    // [確認_正常系] - 解放後の sample_filter_share_lock_acquire() の戻り値が SAMPLE_FILTER_SHARE_REGION_OK であること。
    EXPECT_EQ(SAMPLE_FILTER_SHARE_REGION_OK, actual_after_release);
    // [確認_正常系] - 別の排他を解放した sample_filter_share_lock_release() の戻り値が SAMPLE_FILTER_SHARE_REGION_OK であること。
    EXPECT_EQ(SAMPLE_FILTER_SHARE_REGION_OK, actual_another_release);

    // [確認_正常系] - 自身の排他を解放できること。
    EXPECT_EQ(SAMPLE_FILTER_SHARE_REGION_OK, sample_filter_share_lock_release(lock_));
    sample_filter_share_lock_dispose(&another);
}
// [サブ手順参照 名前=sampleFilterShareTest.TearDown]

// プロセス間ロック解放失敗を共有領域のオープン結果へ返すことの確認
// [サブ手順参照 名前=sampleFilterShareTest.SetUp]
TEST_F(sampleFilterShareTest, open_reports_interprocess_unlock_failure)
{
    // Arrange
    sample_filter_share *share = nullptr;

    // Pre-Assert
    NiceMock<Mock_cplat> mock;
    // [Pre-Assert確認_異常系] - cplat_interprocess_lock_unlock() が 1 回呼び出されること。
    // [Pre-Assert手順] - 実ロックを解放した後に CPLAT_ERR_UNKNOWN を返す。
    EXPECT_CALL(mock, cplat_interprocess_lock_unlock(_))
        .WillOnce(DoAll(Invoke(delegate_real_cplat_interprocess_lock_unlock), Return(CPLAT_ERR_UNKNOWN)));
    // [Pre-Assert確認_正常系] - プロセス間ロック解放失敗後にローカル ロックを 1 回解放すること。
    // [Pre-Assert手順] - cplat_local_lock_unlock() を通常の実装へ委譲する。
    EXPECT_CALL(mock, cplat_local_lock_unlock(_)).WillOnce(Invoke(delegate_real_cplat_local_lock_unlock));

    // Act
    const int actual_ret = sample_filter_share_open(
        path_.c_str(), lock_, kLineCapacity, kLineSize,
        &share); // [手順] - プロセス間ロック解放を失敗させて sample_filter_share_open() を呼び出す。

    // Assert
    // [確認_異常系] - sample_filter_share_open() がロック解放失敗を CPLAT_ERR_UNKNOWN として返すこと。
    EXPECT_EQ(CPLAT_ERR_UNKNOWN, actual_ret);
    EXPECT_EQ(nullptr, share); // [確認_異常系] - オープン失敗時に共有領域のハンドルを返さないこと。
}
// [サブ手順参照 名前=sampleFilterShareTest.TearDown]
