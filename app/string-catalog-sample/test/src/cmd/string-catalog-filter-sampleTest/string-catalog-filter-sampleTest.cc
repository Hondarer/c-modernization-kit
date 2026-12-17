#include <cplat/base/platform.h>
#if defined(PLATFORM_WINDOWS)
    #define _HAS_STD_BYTE 0
#endif
#include <testfw.h>
#include <mock_stdio.h>
#include <mock_stdlib.h>
#include <mock_string.h>
#include <mock_cplat.h>

#include "gen/sample_worker_trace.h"
#include "string-catalog-filter-sample.inject.h"

#include <cplat/base/result.h>
#include <cplat/string_catalog/filter.h>
#include <cplat/trace/tracer.h>

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace
{

/** トレース フックが受け取った 1 件分の内容です。 */
struct captured_trace
{
    std::string message;
    cplat_trace_level level;
    unsigned char pad[4] = {}; // 明示的アラインメントのためのパディング。
};

void capture_hook(cplat_tracer_hook_entry *prev, cplat_tracer *handle, cplat_trace_level level,
                  const cplat_utc_time *timestamp, const char *message, void *context)
{
    std::vector<captured_trace> *traces = static_cast<std::vector<captured_trace> *>(context);

    (void)prev;
    (void)handle;
    (void)timestamp;
    traces->push_back({message, level});
}

/** 表示の関数へ渡された文面を 1 件分記録します。 */
struct captured_print
{
    std::string text;
    cplat_pinned_prompt_channel channel;
    unsigned char pad[4] = {}; // 明示的アラインメントのためのパディング。
};

/** 条件式 1 行だけのフィルター オブジェクトの 1 行の容量 [byte] (終端 NUL を含む) です。 */
constexpr std::size_t kLineSize = 160U;

/** 条件式 1 行だけのフィルター オブジェクトの行数の上限です。 */
constexpr std::size_t kLineCapacity = 4U;

/** フィルター オブジェクトのバイト数です。 */
constexpr std::size_t kImageSize = CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(kLineCapacity, kLineSize);

/** 見張りがワーカーの本体の終了の通知を待つ上限時間です。 */
constexpr std::chrono::seconds kWorkerWatchdogTimeout(10);

} // namespace

// ワーカーの待機に失敗した場合に、ERROR のトレースで結果コードを出して周期の処理を止めることの確認
TEST(string_catalog_filter_sampleTest, worker_stops_when_wait_fails)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    std::vector<captured_trace> traces;
    cplat_tracer *tracer = cplat_tracer_create(CPLAT_TRACER_CONCURRENCY_TRACER_MANAGED);
    ASSERT_NE(nullptr, tracer); // [状態確認] - トレーサーを生成できること。
    cplat_tracer_hook_entry *hook_entry = cplat_tracer_set_hook(tracer, capture_hook, &traces);
    ASSERT_NE(nullptr, hook_entry);                  // [状態確認] - フックを登録できること。
    ASSERT_EQ(CPLAT_OK, cplat_tracer_start(tracer)); // [状態確認] - トレーサーを開始できること。
    sample_worker_trace_set_tracer(tracer);          // [状態] - ワーカーのトレースの出力先を設定する。
    // [状態確認] - ワーカーの同期オブジェクトを用意できること。
    ASSERT_EQ(CPLAT_OK, test_filter_sample_prepare_worker_sync());

    // 見張りの待ち合わせには、C++ の標準ライブラリを使う。
    // cplat の同期の関数は Mock_cplat の差し替えの対象であり、mock の状態に左右されない手段が必要なため。
    std::mutex watchdog_mutex;
    std::condition_variable watchdog_condvar;
    bool worker_finished = false;
    bool watchdog_fired = false;

    // [状態] - 上限時間までにワーカーの本体が終わらなければ、ワーカーへ停止を要求する見張りのスレッドを開始する。
    std::thread watchdog(
        [&watchdog_mutex, &watchdog_condvar, &worker_finished, &watchdog_fired]()
        {
            std::unique_lock<std::mutex> lock(watchdog_mutex);
            if (watchdog_condvar.wait_for(lock, kWorkerWatchdogTimeout,
                                          [&worker_finished]() { return worker_finished; }))
            {
                return;
            }
            watchdog_fired = true;
            lock.unlock();
            test_filter_sample_request_worker_stop();
        });

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_condvar_wait() が間隔 500 ms を指定して 1 回だけ呼び出されること。(失敗の後に待機を繰り返さないことの確認)
    // [Pre-Assert手順] - cplat_condvar_wait() から CPLAT_ERR_UNKNOWN を返す。
    EXPECT_CALL(mock_cplat,
                cplat_condvar_wait(
                    _, _, Truly([](cplat_timespan value) { return value.tv_sec == 0 && value.tv_nsec == 500000000; })))
        .WillOnce(Return(CPLAT_ERR_UNKNOWN));

    // Act
    test_filter_sample_run_worker(3U, 500U); // [手順] - ワーカー 3 の本体を実行する。

    {
        std::lock_guard<std::mutex> lock(watchdog_mutex);
        worker_finished = true;
    }

    watchdog_condvar.notify_one();
    watchdog.join(); // [手順] - 見張りへワーカーの本体の終了を通知し、見張りのスレッドの終了を待つ。

    // Assert
    // [確認_異常系] - watchdog_fired が false であること。(上限時間までにワーカーの本体が終わり、見張りが停止を要求していないことの確認)
    EXPECT_FALSE(watchdog_fired);
    std::size_t error_count = 0U;
    std::string error_message;
    for (const captured_trace &trace : traces)
    {
        if (trace.level == CPLAT_TRACE_LEVEL_ERROR)
        {
            error_count++;
            error_message = trace.message;
        }
    }
    EXPECT_EQ(1U, error_count); // [確認_異常系] - ERROR のトレースが 1 件であること。
    // [確認_異常系] - "3" を探した error_message.find() の戻り値が std::string::npos 以外であること。(ERROR のトレースにワーカーの番号が含まれることの確認)
    EXPECT_NE(std::string::npos, error_message.find("3"));
    // [確認_異常系] - "=" と CPLAT_ERR_UNKNOWN の数値を連結した文字列を探した error_message.find() の戻り値が std::string::npos 以外であること。(ERROR のトレースに結果コードが含まれることの確認)
    EXPECT_NE(std::string::npos, error_message.find("=" + std::to_string(CPLAT_ERR_UNKNOWN)));
    ASSERT_FALSE(traces.empty()); // [確認_異常系] - traces.empty() の戻り値が false であること。
    // [確認_異常系] - traces.back().level が CPLAT_TRACE_LEVEL_INFO であること。(待機の失敗の後もワーカーの停止のトレースを出すことの確認)
    EXPECT_EQ(CPLAT_TRACE_LEVEL_INFO, traces.back().level);

    // Cleanup
    test_filter_sample_dispose_worker_sync();
    sample_worker_trace_set_tracer(nullptr);
    (void)cplat_tracer_stop(tracer);
    cplat_tracer_remove_hook(tracer, hook_entry);
    cplat_tracer_dispose(&tracer);
}

// start コマンドで INT_MAX を超える間隔を指定した場合に、STDERR のチャネルへ出してワーカーを起動しないことの確認
TEST(string_catalog_filter_sampleTest, start_rejects_interval_over_int_max)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    std::vector<captured_print> prints;
    char arg[] = "1 3000000000"; // [状態] - ワーカー 1 個、間隔 3000000000 ミリ秒を指定する。
    ON_CALL(mock_cplat, cplat_pinned_prompt_printf(_, _, _))
        .WillByDefault(Invoke(
            [&prints](cplat_pinned_prompt *, cplat_pinned_prompt_channel channel, const char *text) -> int
            {
                prints.push_back({text, channel});
                return 0;
            })); // [状態] - 表示の関数へ渡された文面を記録する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_thread_create() が呼び出されないこと。
    EXPECT_CALL(mock_cplat, cplat_thread_create(_, _, _)).Times(0);

    // Act
    test_filter_sample_command_start(nullptr, arg); // [手順] - start コマンドの処理を呼び出す。

    // Assert
    ASSERT_EQ(1U, prints.size());                                     // [確認_異常系] - 表示が 1 件であること。
    EXPECT_EQ(CPLAT_PINNED_PROMPT_CHANNEL_STDERR, prints[0].channel); // [確認_異常系] - STDERR のチャネルへ出すこと。
    // [確認_異常系] - 間隔の範囲を示す文面であること。
    EXPECT_NE(std::string::npos, prints[0].text.find("間隔ミリ秒は 1 以上"));
}

// 行の状態を取得できない場合に、代替の表示を STDOUT のチャネルへ出して説明の表示を飛ばすことの確認
TEST(string_catalog_filter_sampleTest, print_filter_lines_reports_line_error_failure)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    std::vector<captured_print> prints;
    static unsigned char image[kImageSize];
    char rows[1][kLineSize] = {};
    const char expression[] = "key == SAMPLE_WORKER_TRACE_KEY_JOB_FAILED";
    std::size_t invalid_count = 0U;
    std::memcpy(rows[0], expression, sizeof(expression));
    // [状態確認] - 条件式 1 行のフィルター オブジェクトをコンパイルできること。
    ASSERT_EQ(CPLAT_OK, cplat_string_catalog_filter_compile(&rows[0][0], 1U, kLineSize, kLineCapacity, image,
                                                            kImageSize, nullptr, 0U, &invalid_count));
    cplat_string_catalog_filter_slot *slot = nullptr;
    // [状態確認] - 説明の取得に使うスロットを作成できること。
    ASSERT_EQ(CPLAT_OK, sample_worker_trace_create_filter(nullptr, kLineCapacity, kLineSize, &slot));
    ON_CALL(mock_cplat, cplat_pinned_prompt_printf(_, _, _))
        .WillByDefault(Invoke(
            [&prints](cplat_pinned_prompt *, cplat_pinned_prompt_channel channel, const char *text) -> int
            {
                prints.push_back({text, channel});
                return 0;
            })); // [状態] - 表示の関数へ渡された文面を記録する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_string_catalog_filter_slot_get_line_error() が 1 行目を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_string_catalog_filter_slot_get_line_error() から CPLAT_ERR_INVALID_ARGUMENT を返す。
    EXPECT_CALL(mock_cplat, cplat_string_catalog_filter_slot_get_line_error(slot, 0U, _))
        .WillOnce(Return(CPLAT_ERR_INVALID_ARGUMENT));
    // [Pre-Assert確認_異常系] - 説明の取得を呼び出さないこと。
    EXPECT_CALL(mock_cplat, cplat_string_catalog_filter_slot_describe_line(_, _, _, _)).Times(0);

    // Act
    test_filter_sample_print_filter_lines(nullptr, image, kImageSize, slot); // [手順] - 条件式の表示を呼び出す。

    // Assert
    ASSERT_EQ(1U, prints.size());                                     // [確認_異常系] - 表示が 1 件であること。
    EXPECT_EQ(CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, prints[0].channel); // [確認_異常系] - STDOUT のチャネルへ出すこと。
    // [確認_異常系] - "<状態を取得できません (結果コード=" と CPLAT_ERR_INVALID_ARGUMENT の数値と ")>" を連結した文字列を探した prints[0].text.find() の戻り値が std::string::npos 以外であること。(代替の表示に結果コードが含まれることの確認)
    EXPECT_NE(std::string::npos, prints[0].text.find("<状態を取得できません (結果コード=" +
                                                     std::to_string(CPLAT_ERR_INVALID_ARGUMENT) + ")>"));
    // [確認_異常系] - expression を探した prints[0].text.find() の戻り値が std::string::npos 以外であること。(代替の表示に条件式が含まれることの確認)
    EXPECT_NE(std::string::npos, prints[0].text.find(expression));

    // Cleanup
    cplat_string_catalog_filter_slot_dispose(&slot);
}

// insert、edit、delete の行番号に、数値の後に文字が続く値、負の数、0 を指定した場合に、行番号のエラーを出すことの確認
TEST(string_catalog_filter_sampleTest, line_number_rejects_trailing_characters_negative_and_zero)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    std::vector<captured_print> prints;
    // [状態] - 行番号に 12abc、-1、0、uint32_t の範囲を超える値を指定したコマンドを用意する。
    const std::vector<std::string> lines = {"insert 12abc a == b", "insert -1 a == b", "insert 0 a == b",
                                            "edit 12abc",          "edit -1 a == b",   "delete 12abc",
                                            "delete -1",           "delete 4294967296"};
    ON_CALL(mock_cplat, cplat_pinned_prompt_printf(_, _, _))
        .WillByDefault(Invoke(
            [&prints](cplat_pinned_prompt *, cplat_pinned_prompt_channel channel, const char *text) -> int
            {
                prints.push_back({text, channel});
                return 0;
            })); // [状態] - 表示の関数へ渡された文面を記録する。

    // Pre-Assert

    // Act
    for (const std::string &line : lines)
    {
        std::vector<char> buffer(line.begin(), line.end());
        buffer.push_back('\0');
        // [手順] - 各コマンドの行を指定して process_line() を呼び出す。
        (void)test_filter_sample_process_line(nullptr, buffer.data());
    }

    // Assert
    ASSERT_EQ(lines.size(), prints.size()); // [確認_異常系] - 表示がコマンドごとに 1 件であること。
    for (std::size_t index = 0U; index < prints.size(); index++)
    {
        SCOPED_TRACE(lines[index]);
        // [確認_異常系 回数=8] - STDERR のチャネルへ出すこと。
        EXPECT_EQ(CPLAT_PINNED_PROMPT_CHANNEL_STDERR, prints[index].channel);
        // [確認_異常系 回数=8] - 文面が "行番号は 1 以上を指定してください。\n" であること。
        EXPECT_EQ("行番号は 1 以上を指定してください。\n", prints[index].text);
    }
}

// start コマンドのワーカー数と間隔に、範囲の外の値と数値として解釈できない値を指定した場合に、使用方法を出してワーカーを起動しないことの確認
TEST(string_catalog_filter_sampleTest, start_rejects_invalid_worker_count_and_interval)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    std::vector<captured_print> prints;
    // [状態] - ワーカー数に 0、上限より 1 大きい 9、数値ではない値、負の数、間隔に数値の後に文字が続く値、負の数を指定する。
    const std::vector<std::string> args = {"0", "9", "abc", "-1", "1 12x", "1 -5"};
    ON_CALL(mock_cplat, cplat_pinned_prompt_printf(_, _, _))
        .WillByDefault(Invoke(
            [&prints](cplat_pinned_prompt *, cplat_pinned_prompt_channel channel, const char *text) -> int
            {
                prints.push_back({text, channel});
                return 0;
            })); // [状態] - 表示の関数へ渡された文面を記録する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_thread_create() が呼び出されないこと。
    EXPECT_CALL(mock_cplat, cplat_thread_create(_, _, _)).Times(0);

    // Act
    for (const std::string &arg : args)
    {
        std::vector<char> buffer(arg.begin(), arg.end());
        buffer.push_back('\0');
        // [手順] - 各引数を指定して start コマンドの処理を呼び出す。
        test_filter_sample_command_start(nullptr, buffer.data());
    }

    // Assert
    ASSERT_EQ(args.size(), prints.size()); // [確認_異常系] - 表示が引数ごとに 1 件であること。
    for (std::size_t index = 0U; index < prints.size(); index++)
    {
        SCOPED_TRACE(args[index]);
        // [確認_異常系 回数=6] - STDERR のチャネルへ出すこと。
        EXPECT_EQ(CPLAT_PINNED_PROMPT_CHANNEL_STDERR, prints[index].channel);
        // [確認_異常系 回数=6] - 文面が "使用方法: start [ワーカー数 (1-8)] [間隔ミリ秒]\n" であること。
        EXPECT_EQ("使用方法: start [ワーカー数 (1-8)] [間隔ミリ秒]\n", prints[index].text);
    }
}

// コマンド名の区切りに \v、\f、\r も使えること、項目のない行を無視すること、LF を含む行をエラーにすることの確認
TEST(string_catalog_filter_sampleTest, process_line_splits_command_at_every_field_space)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    std::vector<captured_print> prints;
    char quit_line[] = "\v\fquit\r";        // [状態] - コマンド名の前に \v と \f、後ろに \r を置いた行を用意する。
    char delete_line[] = "delete\v-1";      // [状態] - コマンド名と引数の間に \v を置いた行を用意する。
    char blank_line[] = " \t\v\f\r";        // [状態] - 空白だけの行を用意する。
    char multiple_lines[] = "quit\ndelete"; // [状態] - LF を含む行を用意する。
    ON_CALL(mock_cplat, cplat_pinned_prompt_printf(_, _, _))
        .WillByDefault(Invoke(
            [&prints](cplat_pinned_prompt *, cplat_pinned_prompt_channel channel, const char *text) -> int
            {
                prints.push_back({text, channel});
                return 0;
            })); // [状態] - 表示の関数へ渡された文面を記録する。

    // Pre-Assert

    // Act
    // [手順] - "\v\fquit\r" を指定して process_line() を呼び出す。
    int quit_exit = test_filter_sample_process_line(nullptr, quit_line);
    std::size_t quit_prints = prints.size();
    // [手順] - 空白だけの行を指定して process_line() を呼び出す。
    int blank_exit = test_filter_sample_process_line(nullptr, blank_line);
    std::size_t blank_prints = prints.size();
    // [手順] - "delete\v-1" を指定して process_line() を呼び出す。
    int delete_exit = test_filter_sample_process_line(nullptr, delete_line);
    std::size_t delete_prints = prints.size();
    // [手順] - "quit\ndelete" を指定して process_line() を呼び出す。
    int multiple_lines_exit = test_filter_sample_process_line(nullptr, multiple_lines);

    // Assert
    EXPECT_EQ(1, quit_exit);      // [確認_正常系] - "\v\fquit\r" で終了の要求が 1 になること。
    EXPECT_EQ(0U, quit_prints);   // [確認_正常系] - quit では表示がないこと。
    EXPECT_EQ(0, blank_exit);     // [確認_正常系] - 空白だけの行で終了の要求が 0 のままであること。
    EXPECT_EQ(0U, blank_prints);  // [確認_正常系] - 空白だけの行では表示がないこと。
    EXPECT_EQ(0, delete_exit);    // [確認_異常系] - "delete\v-1" で終了の要求が 0 のままであること。
    ASSERT_EQ(1U, delete_prints); // [確認_異常系] - "delete\v-1" の表示が 1 件であること。
    // [確認_異常系] - "delete\v-1" の文面が行番号のエラーであること。(\v でコマンド名と引数を区切ることの確認)
    EXPECT_EQ("行番号は 1 以上を指定してください。\n", prints[0].text);
    EXPECT_EQ(
        0,
        multiple_lines_exit); // [確認_異常系] - LF を含む行で終了の要求が 0 のままであること。(quit を実行しないことの確認)
    ASSERT_EQ(2U, prints.size()); // [確認_異常系] - LF を含む行の表示が 1 件であること。
    EXPECT_EQ(CPLAT_PINNED_PROMPT_CHANNEL_STDERR, prints[1].channel); // [確認_異常系] - STDERR のチャネルへ出すこと。
    // [確認_異常系] - 文面が "入力行に改行を含めることはできません。\n" であること。
    EXPECT_EQ("入力行に改行を含めることはできません。\n", prints[1].text);
}
