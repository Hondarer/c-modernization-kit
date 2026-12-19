#ifndef SAMPLE_FILTER_SHARE_TEST_H
#define SAMPLE_FILTER_SHARE_TEST_H

#include <testfw.h>
#include <mock_cplat.h>

#include "sampleFilterTestSupport.h"

#include "gen/sample_worker_trace.h"
#include "sample_filter_share.h"
#include "sample_filter_share_region.h"

#include <cplat/base/result.h>
#include <cplat/crt/path.h>
#include <cplat/crt/stdio.h>
#include <cplat/runtime/process.h>
#include <cplat/sync/sync.h>
#include <cplat/trace/tracer.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

using namespace sample_filter_test;
using testing::DoAll;
using testing::Invoke;
using testing::NiceMock;
using testing::Return;

class sampleFilterShareTest : public Test
{
  protected:
    // [サブ手順 名前=sampleFilterShareTest.SetUp]
    void SetUp() override
    {
        char temp_dir[PLATFORM_PATH_SIZE];
        const TestInfo *info = UnitTest::GetInstance()->current_test_info();

        // [状態確認] - cplat_path_get_temp_dir() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_path_get_temp_dir(temp_dir, sizeof(temp_dir), nullptr));
        path_ = std::string(temp_dir) + "/sampleFilterShareTest_" + std::to_string(cplat_process_get_pid()) + "_" +
                info->name() + ".share";
        lock_path_ = path_ + ".lock";
        (void)std::remove(path_.c_str());
        (void)std::remove(lock_path_.c_str());

        // [状態確認] - sample_filter_share_lock_create() の戻り値が SAMPLE_FILTER_SHARE_REGION_OK であること。
        ASSERT_EQ(SAMPLE_FILTER_SHARE_REGION_OK, sample_filter_share_lock_create(path_.c_str(), &lock_));
        // [状態確認] - cplat_string_catalog_filter_get_catalog_id() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, cplat_string_catalog_filter_get_catalog_id(sample_worker_trace_catalog(), &catalog_id_));
        // [サブ手順参照 名前=sampleFilterShareTest.open_handles]
        open_handles();
    }
    // [サブ手順終了]

    // [サブ手順 名前=sampleFilterShareTest.TearDown]
    void TearDown() override
    {
        close_handles();
        sample_filter_share_lock_dispose(&lock_);
        (void)std::remove(path_.c_str());
        (void)std::remove(lock_path_.c_str());
    }
    // [サブ手順終了]

    /** 書き込み側と読み取り側のハンドルで共有ファイルを開き、読み取り側の共有メモリをスロットへ結び付けます。 */
    // [サブ手順 名前=sampleFilterShareTest.open_handles]
    void open_handles()
    {
        // [状態確認] - 書き込み側の sample_filter_share_open() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, sample_filter_share_open(path_.c_str(), lock_, kLineCapacity, kLineSize, &writer_));
        // [状態確認] - 読み取り側の sample_filter_share_open() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, sample_filter_share_open(path_.c_str(), lock_, kLineCapacity, kLineSize, &reader_));
        // [状態確認] - sample_worker_trace_create_filter() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, sample_worker_trace_create_filter(nullptr, kLineCapacity, kLineSize, &slot_));

        /* 読み取り側の共有メモリを、書き込み側の排他とともにスロットへ結び付け、別プロセスの読み取り側に見立てる */
        source_ = sample_filter_share_get_source(reader_, &source_size_);
        // [状態確認] - sample_filter_share_get_source() の戻り値が nullptr 以外であること。
        ASSERT_NE(nullptr, source_);
        // [状態確認] - sample_filter_share_get_source_lock() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK, sample_filter_share_get_source_lock(reader_, &source_lock_));
        // [状態確認] - cplat_string_catalog_filter_slot_attach_source() の戻り値が CPLAT_OK であること。
        ASSERT_EQ(CPLAT_OK,
                  cplat_string_catalog_filter_slot_attach_source(slot_, source_, source_size_, &source_lock_));
    }
    // [サブ手順終了]

    /** スロットと、書き込み側と読み取り側のハンドルを閉じます。排他は閉じません。 */
    void close_handles()
    {
        (void)cplat_string_catalog_filter_slot_attach_source(slot_, nullptr, 0U, nullptr);
        cplat_string_catalog_filter_slot_dispose(&slot_);
        sample_filter_share_close(&reader_);
        sample_filter_share_close(&writer_);
        source_ = nullptr;
        source_size_ = 0U;
    }

    /**
     *  @brief          共有ファイルの一部を、メモリ マップを経由せずに直接書き換えます。
     *
     *  close_handles() でハンドルを閉じてから呼び出します。
     *  異常終了などで壊れた内容がファイルに残った状態を作り、open_handles() で再起動したプロセスに見立てて開き直します。
     */
    // [サブ手順 名前=sampleFilterShareTest.rewrite_file]
    void rewrite_file(const std::size_t offset, const void *data, const std::size_t size)
    {
        FILE *file = cplat_fopen(path_.c_str(), "r+b", nullptr);
        ASSERT_NE(nullptr, file); // [状態確認] - cplat_fopen() の戻り値が nullptr 以外であること。
        const bool written =
            (std::fseek(file, static_cast<long>(offset), SEEK_SET) == 0) && (std::fwrite(data, 1U, size, file) == size);
        (void)std::fclose(file);
        ASSERT_TRUE(written); // [状態確認] - written が true であること。
    }
    // [サブ手順終了]

    cplat_string_catalog_filter_state state_of(const int string_key)
    {
        cplat_string_catalog_filter_state state = CPLAT_STRING_CATALOG_FILTER_STATE_NEVER_MATCH;

        (void)cplat_string_catalog_filter_slot_test(slot_, string_key, &state);
        return state;
    }

    /** 判定付きで JOB_FAILED を組み立てます。トレース出力と同じく、組み立ての前に公開内容を取り込みます。 */
    int format_job_failed(int *matched_out)
    {
        char dest[CPLAT_STRING_CATALOG_TEXT_SIZE];

        return cplat_string_catalog_filter_slot_format(slot_, dest, sizeof(dest), matched_out,
                                                       SAMPLE_WORKER_TRACE_KEY_JOB_FAILED, (uint64_t)1, (int)5,
                                                       SAMPLE_FILTER_TEST_CONTEXT_ARGS(1));
    }

    uint64_t published_revision()
    {
        cplat_string_catalog_filter_source_info info;

        if (cplat_string_catalog_filter_source_get_info(source_, source_size_, &info) != CPLAT_OK)
        {
            return UINT64_MAX;
        }
        return info.published_revision;
    }

    uint64_t taken_revision()
    {
        cplat_string_catalog_filter_source_status status;

        if (cplat_string_catalog_filter_slot_get_source_status(slot_, &status) != CPLAT_OK)
        {
            return UINT64_MAX;
        }
        return status.taken_revision;
    }

    std::string path_;
    std::string lock_path_;
    uint64_t catalog_id_ = 0U;
    sample_filter_share_lock *lock_ = nullptr;
    sample_filter_share *writer_ = nullptr;
    sample_filter_share *reader_ = nullptr;
    cplat_string_catalog_filter_slot *slot_ = nullptr;
    const void *source_ = nullptr;
    size_t source_size_ = 0U;
    cplat_string_catalog_filter_source_lock source_lock_ = {nullptr, nullptr, nullptr};
};

#endif
