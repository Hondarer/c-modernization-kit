#include <testfw.h>

#include "sampleFilterTestSupport.h"

#include "gen/sample_worker_trace.h"

#include <cplat/base/result.h>
#include <cplat/trace/tracer.h>

#include <cstdint>
#include <cstring>

using namespace sample_filter_test;

namespace
{
/** トレース フックが受け取った内容を保存します。 */
struct hook_capture
{
    cplat_trace_level level;
    char message[CPLAT_STRING_CATALOG_TEXT_SIZE];
    int call_count;
};

void capture_hook(cplat_tracer_hook_entry *prev, cplat_tracer *handle, cplat_trace_level level,
                  const cplat_utc_time *timestamp, const char *message, void *context)
{
    hook_capture *capture = static_cast<hook_capture *>(context);

    (void)prev;
    (void)handle;
    (void)timestamp;
    capture->level = level;
    const std::size_t message_length = std::strlen(message);
    const std::size_t copy_length =
        (message_length < (sizeof(capture->message) - 1U)) ? message_length : (sizeof(capture->message) - 1U);

    std::memcpy(capture->message, message, copy_length);
    capture->message[copy_length] = '\0';
    capture->call_count++;
}
} // namespace

class sampleFilterOutputTest : public Test
{
  protected:
    // [サブ手順 名前=sampleFilterOutputTest.SetUp]
    void SetUp() override
    {
        // [状態確認] - sample_worker_trace_create_filter() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, sample_worker_trace_create_filter(nullptr, kLineCapacity, kLineSize, &slot_));

        std::memset(&capture_, 0, sizeof(capture_));

        tracer_ = cplat_tracer_create(CPLAT_TRACER_CONCURRENCY_TRACER_MANAGED);
        ASSERT_NE(nullptr, tracer_); // [状態確認] - cplat_tracer_create() の戻り値が nullptr 以外であること。
        hook_entry_ = cplat_tracer_set_hook(tracer_, capture_hook, &capture_); /* stopped 状態で登録する */
        ASSERT_NE(nullptr, hook_entry_); // [状態確認] - cplat_tracer_set_hook() の戻り値が nullptr 以外であること。
        // [状態確認] - cplat_tracer_start() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_tracer_start(tracer_));

        sample_worker_trace_set_tracer(tracer_);
        // [状態確認] - sample_worker_trace_set_filter() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, sample_worker_trace_set_filter(slot_));
    }
    // [サブ手順終了]

    // [サブ手順 名前=sampleFilterOutputTest.TearDown]
    void TearDown() override
    {
        (void)sample_worker_trace_set_filter(nullptr);
        sample_worker_trace_set_tracer(nullptr);
        (void)cplat_tracer_stop(tracer_);
        cplat_tracer_remove_hook(tracer_, hook_entry_);
        cplat_tracer_dispose(&tracer_);
        cplat_string_catalog_filter_slot_dispose(&slot_);
    }
    // [サブ手順終了]

    cplat_string_catalog_filter_slot *slot_ = nullptr;
    cplat_tracer *tracer_ = nullptr;
    cplat_tracer_hook_entry *hook_entry_ = nullptr;
    hook_capture capture_{};
};

// 条件式に一致しない場合に項目の分類値をそのままトレース レベルとして使うことの確認
// [サブ手順参照 名前=sampleFilterOutputTest.SetUp]
TEST_F(sampleFilterOutputTest, unmatched_trace_uses_category_level_directly)
{
    // Arrange
    int actual_ret;

    // Pre-Assert

    // Act
    // [手順] - 作成直後 (何も一致しない) のスロットの状態で、1 と 2 を指定して sample_worker_trace_key_job_failed() を呼び出す。
    actual_ret = sample_worker_trace_key_job_failed((uint64_t)1, 2);

    // Assert
    // [確認_正常系] - sample_worker_trace_key_job_failed() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, actual_ret);
    // [確認_正常系] - capture_.call_count が 1 であること。(フックが 1 回呼び出されたことの確認)
    ASSERT_EQ(1, capture_.call_count);
    // [確認_正常系] - capture_.level が CPLAT_TRACE_LEVEL_WARNING であること。(JOB_FAILED の分類値がそのままトレース レベルに使われたことの確認)
    EXPECT_EQ(CPLAT_TRACE_LEVEL_WARNING, capture_.level);
    // [確認_正常系] - capture_.message[0] が '#' であること。(組み立てた文字列の先頭がラウンド トリップ ID の接頭辞であることの確認)
    EXPECT_EQ('#', capture_.message[0]);
}
// [サブ手順参照 名前=sampleFilterOutputTest.TearDown]

// 条件式に一致する場合、強制出力のレベルへ引き上げることの確認
// [サブ手順参照 名前=sampleFilterOutputTest.SetUp]
TEST_F(sampleFilterOutputTest, matched_trace_uses_forced_level)
{
    // Arrange
    static unsigned char image[kImageSize];
    int actual_ret;

    // [状態] - JOB_FAILED に一致する条件式をコンパイルする。
    // [状態確認] - compile_single_line() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, compile_single_line("key == SAMPLE_WORKER_TRACE_KEY_JOB_FAILED", image));
    // [状態] - スロットへ適用する。
    // [状態確認] - cplat_string_catalog_filter_slot_apply() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_string_catalog_filter_slot_apply(slot_, image, kImageSize, nullptr, 0U, nullptr));

    // Pre-Assert

    // Act
    // [手順] - 一致する状態で、1 と 2 を指定して sample_worker_trace_key_job_failed() を呼び出す。
    actual_ret = sample_worker_trace_key_job_failed((uint64_t)1, 2);

    // Assert
    // [確認_正常系] - sample_worker_trace_key_job_failed() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, actual_ret);
    // [確認_正常系] - capture_.call_count が 1 であること。(フックが 1 回呼び出されたことの確認)
    ASSERT_EQ(1, capture_.call_count);
    // [確認_正常系] - capture_.level が CPLAT_TRACE_LEVEL_TO_FORCE(CPLAT_TRACE_LEVEL_WARNING) と一致すること。(分類値を強制出力のレベルへ変換した値が使われたことの確認)
    EXPECT_EQ(CPLAT_TRACE_LEVEL_TO_FORCE(CPLAT_TRACE_LEVEL_WARNING), capture_.level);
    // [確認_正常系] - capture_.message[0] が '#' であること。(組み立てた文字列の先頭がラウンド トリップ ID の接頭辞であることの確認)
    EXPECT_EQ('#', capture_.message[0]);
}
// [サブ手順参照 名前=sampleFilterOutputTest.TearDown]

// 出力先を設定していない場合に CPLAT_ERR_INVALID_ARGUMENT を返し、組み立ても出力も行わないことの確認
// [サブ手順参照 名前=sampleFilterOutputTest.SetUp]
TEST_F(sampleFilterOutputTest, write_without_configuration_returns_invalid_argument)
{
    // Arrange
    int actual_ret;

    sample_worker_trace_set_tracer(nullptr); // [状態] - 出力先の設定を解除する。

    // Pre-Assert

    // Act
    // [手順] - 未設定の状態で、1 と 2 を指定して sample_worker_trace_key_job_failed() を呼び出す。
    actual_ret = sample_worker_trace_key_job_failed((uint64_t)1, 2);

    // Assert
    // [確認_異常系] - sample_worker_trace_key_job_failed() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, actual_ret);
    // [確認_異常系] - capture_.call_count が 0 であること。(フックが呼び出されない、つまり組み立ても出力も行わないことの確認)
    EXPECT_EQ(0, capture_.call_count);
}
// [サブ手順参照 名前=sampleFilterOutputTest.TearDown]

// ワーカーの待機の失敗のトレースを、ERROR のレベルと結果コードを含む文面で出力することの確認
// [サブ手順参照 名前=sampleFilterOutputTest.SetUp]
TEST_F(sampleFilterOutputTest, worker_wait_failed_trace_uses_error_level_with_result_code)
{
    // Arrange
    int actual_ret;

    // Pre-Assert

    // Act
    // [手順] - 3 と -7 を指定して sample_worker_trace_key_worker_wait_failed() を呼び出す。
    actual_ret = sample_worker_trace_key_worker_wait_failed((uint32_t)3, (int32_t)-7);

    // Assert
    // [確認_異常系] - sample_worker_trace_key_worker_wait_failed() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, actual_ret);
    // [確認_異常系] - capture_.call_count が 1 であること。(フックが 1 回呼び出されたことの確認)
    ASSERT_EQ(1, capture_.call_count);
    // [確認_異常系] - capture_.level が CPLAT_TRACE_LEVEL_ERROR であること。(WORKER_WAIT_FAILED の分類値がトレース レベルに使われたことの確認)
    EXPECT_EQ(CPLAT_TRACE_LEVEL_ERROR, capture_.level);
    // [確認_異常系] - capture_.message に "=-7" が含まれること。(結果コードが文面に含まれることの確認)
    EXPECT_NE(nullptr, std::strstr(capture_.message, "=-7"));
}
// [サブ手順参照 名前=sampleFilterOutputTest.TearDown]

// トレース カタログの書式が引数スキーマと整合していることの確認
TEST(sampleWorkerTraceTest, catalog_is_consistent)
{
    // Arrange
    int string_key = 0;
    cplat_string_catalog_language language = CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL;

    // Pre-Assert

    // Act
    // [手順] - sample_worker_trace_catalog() から取得したカタログを指定して cplat_string_catalog_verify() を呼び出す。
    const int actual_ret = cplat_string_catalog_verify(sample_worker_trace_catalog(), &string_key, &language);

    // Assert
    // [確認_正常系] - cplat_string_catalog_verify() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, actual_ret);
}
