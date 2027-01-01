#include <cplat/base/platform.h>
#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/crt/path.h>
#include <cplat/runtime/process.h>
#include <cplat/runtime/process_windows.h>
#include <cplat/ipc/ipc.h>
#include <process_orchestration/orchestrator.h>
#include <process_orchestration/orchestrator_protocol.h>

#if defined(PLATFORM_WINDOWS)
    #define _HAS_STD_BYTE 0
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
#else
    #include <csignal>
#endif
#include <testfw.h>

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

namespace
{

cplat_timespan timeout_from_ms(int milliseconds)
{
    cplat_timespan timeout{};
    (void)cplat_timespan_from_milliseconds(milliseconds, &timeout);

    return timeout;
}

std::string resolve_cbin_path(const char *exe_name)
{
    char self_path[PLATFORM_PATH_UTF8_SIZE] = {};

    if (cplat_process_get_executable_path(self_path, sizeof(self_path)) != CPLAT_OK)
    {
        return {};
    }

    std::filesystem::path p(self_path);
    std::string filename(exe_name);
#if defined(PLATFORM_WINDOWS)
    filename += ".exe";
#endif
    for (std::filesystem::path dir = p.parent_path(); !dir.empty() && (dir != dir.parent_path());
         dir = dir.parent_path())
    {
        std::filesystem::path candidate = dir / "prod" / "cbin" / filename;
        if (std::filesystem::exists(candidate))
        {
            return candidate.string();
        }
    }

    return {};
}

// 強制終了した子の異常終了の値と、orchestrator-ctl が表示する文字列。
#if defined(PLATFORM_WINDOWS)
constexpr uint32_t kKilledAbnormalCode = CPLAT_PROCESS_WINDOWS_TERMINATE_EXIT_CODE;
const char *const kKilledAbnormalText = "0xE0435054";
const char *const kZeroAbnormalText = "0x00000000";
#else
constexpr uint32_t kKilledAbnormalCode = static_cast<uint32_t>(SIGKILL);
const char *const kKilledAbnormalText = "9";
const char *const kZeroAbnormalText = "0";
#endif

void force_kill_pid(uint32_t pid)
{
#if defined(PLATFORM_WINDOWS)
    HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(pid));
    if (h != nullptr)
    {
        TerminateProcess(h, CPLAT_PROCESS_WINDOWS_TERMINATE_EXIT_CODE);
        CloseHandle(h);
    }
#else
    (void)kill(static_cast<pid_t>(pid), SIGKILL);
#endif
}

bool wait_child_state(const pos_orch_config *config, uint32_t child_id, pos_child_state expected,
                      pos_child_status *out_status, int max_wait_ms)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(max_wait_ms);
    while (std::chrono::steady_clock::now() < deadline)
    {
        pos_child_status st{};

        if (pos_orch_child_status(config, child_id, &st, timeout_from_ms(500), nullptr) == CPLAT_OK)
        {
            if (st.state == expected)
            {
                if (out_status != nullptr)
                {
                    *out_status = st;
                }

                return true;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }

    return false;
}

int run_cli_sync(const std::vector<std::string> &args)
{
    std::vector<char *> argv;
    argv.reserve(args.size() + 1U);

    for (const std::string &s : args)
    {
        argv.push_back(const_cast<char *>(s.c_str()));
    }

    argv.push_back(nullptr);

    cplat_process_options opts{};
    opts.argv = argv.data();
    opts.stdin_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stdout_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stderr_spec.mode = CPLAT_PROCESS_STDIO_INHERIT;

    cplat_process *proc = nullptr;
    if (cplat_process_start(&opts, &proc, nullptr, nullptr) != CPLAT_OK)
    {
        return -1;
    }

    if (cplat_process_wait(proc, timeout_from_ms(10000)) != CPLAT_OK)
    {
        (void)cplat_process_terminate(proc);
        (void)cplat_process_wait(proc, timeout_from_ms(CPLAT_PROCESS_TERMINATE_WAIT_MS));
        cplat_process_dispose(proc);
        return -2;
    }

    cplat_process_exit_status exit_status{};
    const int get_rc = cplat_process_get_exit_status(proc, &exit_status);
    cplat_process_dispose(proc);

    if ((get_rc != CPLAT_OK) || (exit_status.kind != CPLAT_PROCESS_EXIT_KIND_EXITED))
    {
        return -3;
    }

    return exit_status.exit_code;
}

// context が指す std::string へ、子の出力を追加する。
void append_output(cplat_process_output_stream stream, const char *data, size_t size, void *context)
{
    (void)stream;
    static_cast<std::string *>(context)->append(data, size);
}

// コマンドを実行し、標準出力を返す。終了コード 0 で終わらなかった場合は、空の文字列を返す。
std::string run_cli_output(const std::vector<std::string> &args)
{
    std::string output;
    std::vector<char *> argv;
    argv.reserve(args.size() + 1U);

    for (const std::string &arg : args)
    {
        argv.push_back(const_cast<char *>(arg.c_str()));
    }

    argv.push_back(nullptr);

    cplat_process_options opts{};
    opts.argv = argv.data();
    opts.stdin_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stdout_spec.mode = CPLAT_PROCESS_STDIO_CALLBACK;
    opts.stderr_spec.mode = CPLAT_PROCESS_STDIO_INHERIT;
    opts.output_fn = append_output;
    opts.output_context = &output;
    cplat_process_exit_status exit_status{};
    const int rc = cplat_process_run_sync(&opts, timeout_from_ms(10000), &exit_status, nullptr, nullptr);

    if ((rc != CPLAT_OK) || (exit_status.kind != CPLAT_PROCESS_EXIT_KIND_EXITED) || (exit_status.exit_code != 0))
    {
        return {};
    }

    return output;
}

// 親起動、子 1-3 稼働、直接エコー バック、子強制終了の非自動再起動と CRASHED 検知、再起動・停止・親終了を一貫検証する。
TEST(orchestrationE2ETest, FullLifecycleAndCrashRecovery)
{
    // Arrange
    const uint32_t self_pid = cplat_process_get_pid();
    const std::string temp_dir =
        (std::filesystem::temp_directory_path() / ("pos_e2e_" + std::to_string(self_pid))).string();
    std::error_code ec;
    std::filesystem::remove_all(temp_dir, ec);
    std::filesystem::create_directories(temp_dir, ec);

    const std::string parent_exe = resolve_cbin_path("orchestrator-parent");
    const std::string ctl_exe = resolve_cbin_path("orchestrator-ctl");
    ASSERT_FALSE(parent_exe.empty());                 // [状態確認] - parent_exe.empty() の戻り値が false であること。
    ASSERT_TRUE(std::filesystem::exists(parent_exe)); // [状態確認] - orchestrator-parent 実行ファイルが存在すること。
    ASSERT_TRUE(std::filesystem::exists(ctl_exe));    // [状態確認] - orchestrator-ctl 実行ファイルが存在すること。

    std::vector<std::string> parent_args = {parent_exe, "--scope",    "custom", "--instance",
                                            "e2e",      "--base-dir", temp_dir};
    std::vector<char *> parent_argv;

    for (std::string &s : parent_args)
    {
        parent_argv.push_back(s.data());
    }

    parent_argv.push_back(nullptr);

    cplat_process_options opts{};
    opts.argv = parent_argv.data();
    opts.stdin_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stdout_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stderr_spec.mode = CPLAT_PROCESS_STDIO_INHERIT;

    cplat_process *parent_proc = nullptr;

    // [手順] - 親プロセスを起動する。
    // [状態確認] - cplat_process_start() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_process_start(&opts, &parent_proc, nullptr, nullptr));

    pos_orch_config cfg{};
    cfg.scope = CPLAT_IPC_SCOPE_CUSTOM;
    cfg.namespace_name = "pos";
    cfg.instance_name = "e2e";
    cfg.custom_dir = temp_dir.c_str();

    // Act & Assert 1: 子 1-3 の初期起動完了を確認
    pos_child_status st[POS_ORCH_CHILD_COUNT] = {};

    for (uint32_t id = POS_ORCH_CHILD_ID_MIN; id <= POS_ORCH_CHILD_ID_MAX; ++id)
    {
        // [確認_正常系] - 親起動後に子 1-3 がすべて RUNNING になること。
        ASSERT_TRUE(wait_child_state(&cfg, id, POS_CHILD_STATE_RUNNING, &st[id - 1U], 10000));
        EXPECT_GT(st[id - 1U].pid, 0U);         // [確認_正常系] - 各子の PID が有効であること。
        EXPECT_EQ(1U, st[id - 1U].start_count); // [確認_正常系] - 初期起動回数が 1 であること。
    }

    EXPECT_NE(st[0].pid, st[1].pid); // [確認_正常系] - st[1].pid が st[0].pid 以外であること。
    EXPECT_NE(st[1].pid, st[2].pid); // [確認_正常系] - st[2].pid が st[1].pid 以外であること。
    EXPECT_NE(st[0].pid, st[2].pid); // [確認_正常系] - st[2].pid が st[0].pid 以外であること。

    // Act & Assert 2: 子 1-3 への直接エコー バック (ASCII・UTF-8 日本語・空文字列・持続接続・CLI)
    const char *messages[3] = {"hello-child-1", "こんにちは子2", ""};

    for (uint32_t id = POS_ORCH_CHILD_ID_MIN; id <= POS_ORCH_CHILD_ID_MAX; ++id)
    {
        char echo_buf[128] = {};
        pos_child_echo_result res{};

        // [確認_正常系] - 各子への直接エコー バックが成功すること。
        ASSERT_EQ(CPLAT_OK, pos_orch_child_echo(&cfg, id, messages[id - 1U], echo_buf, sizeof(echo_buf), &res,
                                                timeout_from_ms(10000), nullptr));
        EXPECT_STREQ(messages[id - 1U], echo_buf); // [確認_正常系] - 入力 UTF-8 文字列がそのまま返ること。
        EXPECT_EQ(id, res.child_id);               // [確認_正常系] - 応答元の子 ID が一致すること。
        EXPECT_EQ(st[id - 1U].pid, res.child_pid); // [確認_正常系] - 応答元の子 PID が一致すること。
    }

    // 持続接続クライアント経由での直接エコー バック
    cplat_ipc_endpoint child1_ep{};

    // [状態確認] - pos_orch_make_child_endpoint() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_make_child_endpoint(&cfg, 1U, &child1_ep));
    cplat_ipc_client *child1_client = nullptr;

    // [状態確認] - cplat_ipc_client_open() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_ipc_client_open(&child1_ep, timeout_from_ms(10000), &child1_client, nullptr));

    for (int i = 0; i < 5; ++i)
    {
        const std::string m = "keepalive-" + std::to_string(i);
        char echo_buf[64] = {};
        pos_child_echo_result res{};

        // [確認_正常系] - 持続接続経由の連続エコー バックが成功すること。
        EXPECT_EQ(CPLAT_OK, pos_orch_child_echo_with_client(child1_client, m.c_str(), echo_buf, sizeof(echo_buf), &res,
                                                            timeout_from_ms(10000), nullptr));
        EXPECT_EQ(m, std::string(echo_buf)); // [確認_正常系 回数=5] - std::string(echo_buf) が m と一致すること。
    }

    cplat_ipc_client_close(child1_client);

    // CLI 経由の child-echo
    // [確認_正常系] - orchestrator-ctl child-echo が正常終了すること。
    EXPECT_EQ(0, run_cli_sync({ctl_exe, "--scope", "custom", "--instance", "e2e", "--base-dir", temp_dir,
                               "--persistent-count", "3", "child-echo", "1", "from-cli"}));

    // Act & Assert 3: 子 2 を強制終了 → 自動再起動せず CRASHED を保持することを確認
    const uint32_t old_child2_pid = st[1].pid;
    force_kill_pid(old_child2_pid); // [手順] - 子 2 を外部から強制終了する。
    pos_child_status crashed_st{};

    // [確認_異常系] - 子 2 の予期せぬ終了を検知して CRASHED 状態になること。
    ASSERT_TRUE(wait_child_state(&cfg, 2U, POS_CHILD_STATE_CRASHED, &crashed_st, 10000));
    std::this_thread::sleep_for(std::chrono::milliseconds(250));

    // [状態確認] - pos_orch_child_status() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_child_status(&cfg, 2U, &crashed_st, timeout_from_ms(10000), nullptr));
    EXPECT_EQ(POS_CHILD_STATE_CRASHED, crashed_st.state); // [確認_異常系] - 時間が経過しても自動再起動されないこと。
    EXPECT_EQ(0U, crashed_st.pid);                        // [確認_異常系] - CRASHED 時の PID が 0 であること。

    // [確認_異常系] - 直近の終了の種別が CPLAT_PROCESS_EXIT_KIND_ABNORMAL であること。
    EXPECT_EQ(CPLAT_PROCESS_EXIT_KIND_ABNORMAL, crashed_st.last_exit.kind);

    // [確認_異常系] - 直近の終了コードが EXIT_FAILURE であること。
    EXPECT_EQ(EXIT_FAILURE, crashed_st.last_exit.exit_code);

    // [確認_異常系] - 異常終了の値が、Linux では SIGKILL の 9、Windows では 0xE0435054 であること。
    EXPECT_EQ(kKilledAbnormalCode, crashed_st.last_exit.abnormal_code);
    EXPECT_EQ(1U, crashed_st.start_count); // [確認_異常系] - 起動回数が増えていないこと。

    const std::vector<std::string> ctl_status_args = {ctl_exe, "--scope",    "custom", "--instance",
                                                      "e2e",   "--base-dir", temp_dir, "child-status"};
    std::vector<std::string> child2_args = ctl_status_args;
    child2_args.push_back("2");
    std::vector<std::string> child1_args = ctl_status_args;
    child1_args.push_back("1");

    // [手順] - 強制終了した子 2 を指定して orchestrator-ctl child-status を実行する。
    const std::string child2_text = run_cli_output(child2_args);

    // [手順] - 一度も終了していない子 1 を指定して orchestrator-ctl child-status を実行する。
    const std::string child1_text = run_cli_output(child1_args);

    // [確認_異常系] - 子 2 の表示に、直近の終了の種別、終了コード、異常終了の値があること。
    EXPECT_NE(std::string::npos,
              child2_text.find("child_id=2 state=CRASHED pid=0 start_count=1 last_exit=abnormal last_exit_code=1 "
                               "last_abnormal_code=" +
                               std::string(kKilledAbnormalText)))
        << child2_text;

    // [確認_正常系] - 子 1 の表示で、直近の終了の種別が none、終了コードが 1、異常終了の値が 0 であること。
    EXPECT_NE(std::string::npos, child1_text.find("start_count=1 last_exit=none last_exit_code=1 last_abnormal_code=" +
                                                  std::string(kZeroAbnormalText)))
        << child1_text;

    char dummy_buf[32] = {};

    // [確認_異常系] - CRASHED 状態の子 2 への直接エコー バックが失敗すること。
    EXPECT_NE(CPLAT_OK, pos_orch_child_echo(&cfg, 2U, "dead", dummy_buf, sizeof(dummy_buf), nullptr,
                                            timeout_from_ms(500), nullptr));

    // Act & Assert 4: 外部からの child-start 2 で復帰することを確認
    pos_child_status restarted_st{};

    // [確認_正常系] - child-start 2 により子 2 が再起動すること。
    ASSERT_EQ(CPLAT_OK, pos_orch_child_start(&cfg, 2U, &restarted_st, timeout_from_ms(10000), nullptr));

    // [確認_正常系] - restarted_st.state が POS_CHILD_STATE_RUNNING であること。
    EXPECT_EQ(POS_CHILD_STATE_RUNNING, restarted_st.state);
    EXPECT_GT(restarted_st.pid, 0U);             // [確認_正常系] - restarted_st.pid が 0 より大きいこと。
    EXPECT_NE(old_child2_pid, restarted_st.pid); // [確認_正常系] - 新しい PID が割り当てられていること。
    EXPECT_EQ(2U, restarted_st.start_count);     // [確認_正常系] - start_count が 2 になっていること。

    // [確認_正常系] - 再起動の後も、前回の終了の種別を保つこと。
    EXPECT_EQ(CPLAT_PROCESS_EXIT_KIND_ABNORMAL, restarted_st.last_exit.kind);

    pos_child_echo_result recovered_res{};

    // [確認_正常系] - 復帰後の子 2 への pos_orch_child_echo() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_child_echo(&cfg, 2U, "recovered", dummy_buf, sizeof(dummy_buf), &recovered_res,
                                            timeout_from_ms(10000), nullptr));
    EXPECT_STREQ("recovered", dummy_buf); // [確認_正常系] - dummy_buf が "recovered" であること。

    // [確認_正常系] - recovered_res.child_pid が restarted_st.pid と一致すること。
    EXPECT_EQ(restarted_st.pid, recovered_res.child_pid);

    // Act & Assert 5: child-stop 3 (IPC グレースフル停止) → STOPPED → child-start 3 で復帰
    pos_child_status stopped_st{};

    // [確認_正常系] - pos_orch_child_stop() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_child_stop(&cfg, 3U, &stopped_st, timeout_from_ms(10000), nullptr));
    EXPECT_EQ(POS_CHILD_STATE_STOPPED, stopped_st.state); // [確認_正常系] - child-stop 3 で STOPPED になること。
    EXPECT_EQ(0U, stopped_st.pid);                        // [確認_正常系] - stopped_st.pid が 0 であること。

    // [確認_異常系] - STOPPED 状態の子 3 への pos_orch_child_echo() の戻り値が CPLAT_OK 以外であること。
    EXPECT_NE(CPLAT_OK, pos_orch_child_echo(&cfg, 3U, "stopped", dummy_buf, sizeof(dummy_buf), nullptr,
                                            timeout_from_ms(500), nullptr));

    // [確認_正常系] - pos_orch_child_start() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_child_start(&cfg, 3U, &restarted_st, timeout_from_ms(10000), nullptr));

    // [確認_正常系] - restarted_st.state が POS_CHILD_STATE_RUNNING であること。
    EXPECT_EQ(POS_CHILD_STATE_RUNNING, restarted_st.state);
    EXPECT_EQ(2U, restarted_st.start_count); // [確認_正常系] - restarted_st.start_count が 2 であること。

    // Act & Assert 6: parent-stop → 全子プロセスと親プロセスが正常終了しソケットが残らないことを確認
    // [確認_正常系] - pos_orch_parent_stop() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_parent_stop(&cfg, timeout_from_ms(10000), nullptr));

    // [確認_正常系] - 親プロセスが終了すること。
    ASSERT_EQ(CPLAT_OK, cplat_process_wait(parent_proc, timeout_from_ms(10000)));
    cplat_process_exit_status parent_exit{};

    // [状態確認] - cplat_process_get_exit_status() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_process_get_exit_status(parent_proc, &parent_exit));

    // [確認_正常系] - 親プロセスの終了の種別が CPLAT_PROCESS_EXIT_KIND_EXITED であること。
    EXPECT_EQ(CPLAT_PROCESS_EXIT_KIND_EXITED, parent_exit.kind);
    EXPECT_EQ(0, parent_exit.exit_code); // [確認_正常系] - 親プロセスの終了コードが 0 であること。
    cplat_process_dispose(parent_proc);

    // [確認_正常系] - 親ソケット ファイルがクリーンアップされていること。
    EXPECT_FALSE(std::filesystem::exists(std::filesystem::path(temp_dir) / "parent.sock"));

    std::filesystem::remove_all(temp_dir, ec);
}

// 子のプログラムがない場合に、親が子の応答を待たずに起動の失敗を返し、終了コードのない CRASHED を記録することを確認する。
TEST(orchestrationE2ETest, MissingChildProgramIsReportedAsStartFailure)
{
    // Arrange
    const uint32_t self_pid = cplat_process_get_pid();
    const std::string temp_dir =
        (std::filesystem::temp_directory_path() / ("pos_e2e_mc_" + std::to_string(self_pid))).string();
    std::error_code ec;
    std::filesystem::remove_all(temp_dir, ec);
    std::filesystem::create_directories(std::filesystem::path(temp_dir) / "bin", ec);

    const std::string parent_exe = resolve_cbin_path("orchestrator-parent");
    ASSERT_TRUE(std::filesystem::exists(parent_exe)); // [状態確認] - orchestrator-parent 実行ファイルが存在すること。

    // [状態] - 親は自分と同じディレクトリの子を起動するため、親の実行ファイルだけを別のディレクトリへ複製する。
    const std::filesystem::path copied_parent =
        std::filesystem::path(temp_dir) / "bin" / std::filesystem::path(parent_exe).filename();

    // [状態確認] - 親の実行ファイルを複製できること。
    ASSERT_TRUE(std::filesystem::copy_file(parent_exe, copied_parent, ec));

    std::vector<std::string> parent_args = {copied_parent.string(), "--scope", "custom", "--instance", "e2emc",
                                            "--base-dir",           temp_dir};
    std::vector<char *> parent_argv;

    for (std::string &s : parent_args)
    {
        parent_argv.push_back(s.data());
    }

    parent_argv.push_back(nullptr);

    cplat_process_options opts{};
    opts.argv = parent_argv.data();
    opts.stdin_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stdout_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stderr_spec.mode = CPLAT_PROCESS_STDIO_INHERIT;

    cplat_process *parent_proc = nullptr;

    // [状態確認] - cplat_process_start() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_process_start(&opts, &parent_proc, nullptr, nullptr));

    pos_orch_config cfg{};
    cfg.scope = CPLAT_IPC_SCOPE_CUSTOM;
    cfg.namespace_name = "pos";
    cfg.instance_name = "e2emc";
    cfg.custom_dir = temp_dir.c_str();

    // Act
    pos_child_status st[POS_ORCH_CHILD_COUNT] = {};
    bool crashed[POS_ORCH_CHILD_COUNT] = {};

    for (uint32_t id = POS_ORCH_CHILD_ID_MIN; id <= POS_ORCH_CHILD_ID_MAX; ++id)
    {
        // [手順] - 子 1-3 が CRASHED になるまで待つ。
        crashed[id - 1U] = wait_child_state(&cfg, id, POS_CHILD_STATE_CRASHED, &st[id - 1U], 10000);
    }

    // [手順] - 子 1 の起動を要求する。
    const int start_rc = pos_orch_child_start(&cfg, 1U, nullptr, timeout_from_ms(10000), nullptr);

    // Assert
    for (uint32_t id = POS_ORCH_CHILD_ID_MIN; id <= POS_ORCH_CHILD_ID_MAX; ++id)
    {
        EXPECT_TRUE(crashed[id - 1U]);          // [確認_異常系 回数=3] - 子が CRASHED になること。
        EXPECT_EQ(0U, st[id - 1U].pid);         // [確認_異常系 回数=3] - PID が 0 であること。
        EXPECT_EQ(1U, st[id - 1U].start_count); // [確認_異常系 回数=3] - 起動回数が 1 であること。

        // [確認_異常系 回数=3] - 子を起動していないため、直近の終了の値がないこと。
        EXPECT_EQ(CPLAT_PROCESS_EXIT_KIND_NONE, st[id - 1U].last_exit.kind);
    }

    // [確認_異常系] - 起動の要求に、プログラムがないことを示す CPLAT_ERR_NOT_FOUND が返ること。
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND, start_rc);

    // Cleanup
    // [状態確認] - pos_orch_parent_stop() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_parent_stop(&cfg, timeout_from_ms(10000), nullptr));

    // [状態確認] - cplat_process_wait() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_process_wait(parent_proc, timeout_from_ms(10000)));
    cplat_process_dispose(parent_proc);
    std::filesystem::remove_all(temp_dir, ec);
}

// 親が要求していない終了コード 0 の終了が EXITED と記録され、起動中の子への停止が CPLAT_ERR_BUSY になることを確認する。
// pos-req: id=POS-ORCHESTRATION-FUNC-004; uuid=6b107b30-64d8-451d-a8fb-8940ab037081
TEST(orchestrationE2ETest, ExitedStateAndTransitionRules)
{
    // Arrange
    const uint32_t self_pid = cplat_process_get_pid();
    const std::string temp_dir =
        (std::filesystem::temp_directory_path() / ("pos_e2e_tr_" + std::to_string(self_pid))).string();
    std::error_code ec;
    std::filesystem::remove_all(temp_dir, ec);
    std::filesystem::create_directories(temp_dir, ec);

    const std::string parent_exe = resolve_cbin_path("orchestrator-parent");
    ASSERT_TRUE(std::filesystem::exists(parent_exe)); // [状態確認] - orchestrator-parent 実行ファイルが存在すること。

    std::vector<std::string> parent_args = {parent_exe, "--scope",    "custom", "--instance",
                                            "e2etr",    "--base-dir", temp_dir};
    std::vector<char *> parent_argv;

    for (std::string &arg : parent_args)
    {
        parent_argv.push_back(arg.data());
    }

    parent_argv.push_back(nullptr);

    cplat_process_options opts{};
    opts.argv = parent_argv.data();
    opts.stdin_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stdout_spec.mode = CPLAT_PROCESS_STDIO_NULL_DEVICE;
    opts.stderr_spec.mode = CPLAT_PROCESS_STDIO_INHERIT;
    cplat_process *parent_proc = nullptr;

    // [手順] - 親プロセスを起動する。
    // [状態確認] - cplat_process_start() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_process_start(&opts, &parent_proc, nullptr, nullptr));

    pos_orch_config cfg{};
    cfg.scope = CPLAT_IPC_SCOPE_CUSTOM;
    cfg.namespace_name = "pos";
    cfg.instance_name = "e2etr";
    cfg.custom_dir = temp_dir.c_str();

    // [状態確認] - 子 3 が RUNNING になること。
    ASSERT_TRUE(wait_child_state(&cfg, 3U, POS_CHILD_STATE_RUNNING, nullptr, 10000));

    // Act 1: 親を経由せず、子 3 へ直接停止を要求する
    cplat_ipc_endpoint child3_ep{};

    // [状態確認] - pos_orch_make_child_endpoint() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_make_child_endpoint(&cfg, 3U, &child3_ep));
    (void)cplat_ipc_call(&child3_ep, POS_ORCH_METHOD_CHILD_SELF_STOP, nullptr, 0U, nullptr, 0U, nullptr, nullptr,
                         timeout_from_ms(10000),
                         nullptr); // [手順] - 子 3 へ直接停止を要求する。
    pos_child_status exited_st{};
    const bool exited = wait_child_state(&cfg, 3U, POS_CHILD_STATE_EXITED, &exited_st, 10000);

    // Assert 1
    EXPECT_TRUE(exited); // [確認_正常系] - 親が要求していない正常終了が EXITED と記録されること。

    // [確認_正常系] - 直近の終了の種別が CPLAT_PROCESS_EXIT_KIND_EXITED であること。
    EXPECT_EQ(CPLAT_PROCESS_EXIT_KIND_EXITED, exited_st.last_exit.kind);
    EXPECT_EQ(0, exited_st.last_exit.exit_code); // [確認_正常系] - 直近の終了コードが 0 であること。

    // [確認_正常系] - 表示名が EXITED であること。
    EXPECT_STREQ("EXITED", pos_orch_child_state_name(POS_CHILD_STATE_EXITED));

    // Act 2: 子 3 の起動中に、停止を繰り返し要求する
    const int max_attempts = 20;
    int start_rc = CPLAT_ERR_UNKNOWN;
    int busy_count = 0;
    int unexpected_count = 0;

    // 起動が短いか、停止の要求が遅れると、要求が起動と重ならないことがある。重なるまで、起動からやり直す。
    for (int attempt = 0; (attempt < max_attempts) && (busy_count == 0); ++attempt)
    {
        std::atomic<bool> start_done{false};
        pos_child_status start_st{};

        if (attempt > 0)
        {
            pos_child_status stopped_st{};

            // [状態確認] - やり直す前に、pos_orch_child_stop() の戻り値が CPLAT_OK であること。
            ASSERT_EQ(CPLAT_OK, pos_orch_child_stop(&cfg, 3U, &stopped_st, timeout_from_ms(10000), nullptr));
        }

        std::thread starter(
            [&cfg, &start_done, &start_rc, &start_st]()
            {
                start_rc = pos_orch_child_start(&cfg, 3U, &start_st, timeout_from_ms(10000), nullptr);
                start_done.store(true);
            });

        // 最初の CPLAT_ERR_BUSY を確認したら、停止の要求をやめる (起動完了後の正当な停止で子を止めないため)。
        // 起動と重なるよう、要求の間を空けない。
        while (!start_done.load() && (busy_count == 0))
        {
            pos_child_status st{};
            const int rc = pos_orch_child_stop(&cfg, 3U, &st, timeout_from_ms(10000), nullptr);
            if (rc == CPLAT_ERR_BUSY)
            {
                busy_count++;
            }
            else if (rc == CPLAT_OK)
            {
                // 起動の要求が届く前の停止 (子が停止済み) と、起動の完了後の停止は成功してよい。
                // 起動中の子を STOPPED と偽ってはならない。
                if (st.state != POS_CHILD_STATE_STOPPED)
                {
                    unexpected_count++;
                }
            }
            else
            {
                unexpected_count++;
            }
        }

        starter.join();
    }

    pos_child_status final_st{};

    // [状態確認] - pos_orch_child_status() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_child_status(&cfg, 3U, &final_st, timeout_from_ms(10000), nullptr));
    char echo_buf[32] = {};
    pos_child_echo_result echo_res{};
    const int echo_rc =
        pos_orch_child_echo(&cfg, 3U, "after", echo_buf, sizeof(echo_buf), &echo_res, timeout_from_ms(10000), nullptr);

    // Assert 2
    EXPECT_EQ(CPLAT_OK, start_rc);  // [確認_正常系] - 起動の要求が成功すること。
    EXPECT_GE(busy_count, 1);       // [確認_異常系] - 起動中の子への停止が CPLAT_ERR_BUSY になること。
    EXPECT_EQ(0, unexpected_count); // [確認_異常系] - 起動中の子を停止済みと偽る応答がないこと。
    EXPECT_EQ(POS_CHILD_STATE_RUNNING, final_st.state); // [確認_正常系] - 起動の後、子 3 が RUNNING であること。
    EXPECT_EQ(CPLAT_OK, echo_rc);                       // [確認_正常系] - 子 3 が応答すること。
    EXPECT_EQ(final_st.pid, echo_res.child_pid);        // [確認_正常系] - 親が管理する PID の子が応答すること。

    // Cleanup
    // [状態確認] - pos_orch_parent_stop() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, pos_orch_parent_stop(&cfg, timeout_from_ms(10000), nullptr));

    // [状態確認] - cplat_process_wait() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, cplat_process_wait(parent_proc, timeout_from_ms(10000)));
    cplat_process_dispose(parent_proc);
    std::filesystem::remove_all(temp_dir, ec);
}

// 子へ渡す引数が長すぎる場合に、切り詰めずに終了コード 2 で終了することを確認する。
// pos-req: id=POS-ORCHESTRATION-FUNC-001; uuid=a0ccd2c6-f57a-471d-b16f-94013c818a9c
TEST(orchestrationE2ETest, ParentRejectsTooLongArguments)
{
    // Arrange
    const std::string parent_exe = resolve_cbin_path("orchestrator-parent");
    ASSERT_TRUE(std::filesystem::exists(parent_exe)); // [状態確認] - orchestrator-parent 実行ファイルが存在すること。
    const std::string long_instance(200U, 'i');

    // Act
    const int exit_code = run_cli_sync({parent_exe, "--scope", "user", "--instance", long_instance});

    // Assert
    EXPECT_EQ(2, exit_code); // [確認_異常系] - 長すぎる --instance で、終了コード 2 で終了すること。
}

// ベンチマーク CLI が小回数設定で正常終了することを確認する。
TEST(orchestrationE2ETest, BenchmarkCliSmokeTest)
{
    // Arrange
    const uint32_t self_pid = cplat_process_get_pid();
    const std::string temp_dir =
        (std::filesystem::temp_directory_path() / ("pos_bm_" + std::to_string(self_pid))).string();
    std::error_code ec;
    std::filesystem::create_directories(temp_dir, ec);

    const std::string bench_exe = resolve_cbin_path("orchestrator-bench");
    ASSERT_TRUE(std::filesystem::exists(bench_exe)); // [状態確認] - orchestrator-bench 実行ファイルが存在すること。

    // Act
    const int exit_code = run_cli_sync({bench_exe, "--mode", "both", "--iterations", "20", "--payload-size", "64",
                                        "--connections", "2", "--base-dir", temp_dir});

    // Assert
    EXPECT_EQ(0, exit_code); // [確認_正常系] - orchestrator-bench が正常終了すること。

    std::filesystem::remove_all(temp_dir, ec);
}

// orchestrator-ctl が、範囲の外の子 ID、負の数、数値の後に文字が続く子 ID を拒否し、終了コード 2 で終了することを確認する。
TEST(orchestrationE2ETest, CtlRejectsInvalidChildId)
{
    // Arrange
    const std::string ctl_exe = resolve_cbin_path("orchestrator-ctl");
    ASSERT_TRUE(std::filesystem::exists(ctl_exe)); // [状態確認] - orchestrator-ctl 実行ファイルが存在すること。

    // [状態] - 符号を付けると折り返して 1 になる値、下限より小さい値、上限より大きい値、数値の後に文字が続く値を用意する。
    const std::vector<std::string> child_ids = {"-4294967295", "0", "4", "2x"};
    std::vector<int> status_exit_codes;
    std::vector<int> echo_exit_codes;

    // Act
    for (const std::string &child_id : child_ids)
    {
        // [手順] - 各値を子 ID に指定して orchestrator-ctl child-status を実行する。
        status_exit_codes.push_back(run_cli_sync({ctl_exe, "child-status", child_id}));

        // [手順] - 各値を子 ID に指定して orchestrator-ctl child-echo を実行する。
        echo_exit_codes.push_back(run_cli_sync({ctl_exe, "child-echo", child_id, "message"}));
    }

    // Assert
    for (size_t index = 0U; index < child_ids.size(); index++)
    {
        SCOPED_TRACE(child_ids[index]);
        EXPECT_EQ(2, status_exit_codes[index]); // [確認_異常系 回数=4] - child-status の終了コードが 2 であること。
        EXPECT_EQ(2, echo_exit_codes[index]);   // [確認_異常系 回数=4] - child-echo の終了コードが 2 であること。
    }
}

// orchestrator の 4 コマンドが、範囲の外の値を引数解析の誤りとして扱い、これまでと同じ終了コード 2 で終了することを確認する。
TEST(orchestrationE2ETest, CommandsRejectOutOfRangeOptionValues)
{
    // Arrange
    const std::string parent_exe = resolve_cbin_path("orchestrator-parent");
    const std::string child_exe = resolve_cbin_path("orchestrator-child");
    const std::string ctl_exe = resolve_cbin_path("orchestrator-ctl");
    const std::string bench_exe = resolve_cbin_path("orchestrator-bench");
    ASSERT_TRUE(std::filesystem::exists(parent_exe)); // [状態確認] - orchestrator-parent 実行ファイルが存在すること。
    ASSERT_TRUE(std::filesystem::exists(child_exe));  // [状態確認] - orchestrator-child 実行ファイルが存在すること。
    ASSERT_TRUE(std::filesystem::exists(ctl_exe));    // [状態確認] - orchestrator-ctl 実行ファイルが存在すること。
    ASSERT_TRUE(std::filesystem::exists(bench_exe));  // [状態確認] - orchestrator-bench 実行ファイルが存在すること。

    // [状態] - 各コマンドの整数のオプションに、下限より 1 小さい値と上限より 1 大きい値を指定する引数を用意する。
    const std::vector<std::vector<std::string>> commands = {
        {child_exe, "--child-id", "0"},
        {child_exe, "--child-id", "4"},
        {parent_exe, "--child-stop-timeout-ms", "0"},
        {ctl_exe, "--timeout-ms", "-1", "parent-stop"},
        {ctl_exe, "--persistent-count", "-1", "parent-stop"},
        {bench_exe, "--iterations", "0"},
        {bench_exe, "--payload-size", "-1"},
        {bench_exe, "--payload-size", "1048577"},
        {bench_exe, "--connections", "0"},
    };
    std::vector<int> exit_codes;

    // Act
    for (const std::vector<std::string> &command : commands)
    {
        // [手順] - 範囲の外の値を指定して各コマンドを実行する。
        exit_codes.push_back(run_cli_sync(command));
    }

    // Assert
    for (size_t index = 0U; index < commands.size(); index++)
    {
        SCOPED_TRACE(commands[index][1] + " " + commands[index][2]);
        EXPECT_EQ(2, exit_codes[index]); // [確認_異常系 回数=9] - 終了コードが 2 であること。
    }
}

// orchestrator-child が、--child-id の範囲の外の値に対して、オプションの名前と範囲を含む文を表示することを確認する。
TEST(orchestrationE2ETest, ChildReportsChildIdRangeInErrorMessage)
{
    // Arrange
    const std::string child_exe = resolve_cbin_path("orchestrator-child");
    ASSERT_TRUE(std::filesystem::exists(child_exe)); // [状態確認] - orchestrator-child 実行ファイルが存在すること。

    // Act
    // 子プロセスは標準エラー出力を継承するため、テストのプロセスの標準エラー出力を取り込んで、子プロセスの表示を得る。
    testing::internal::CaptureStderr();

    // [手順] - --child-id に下限より 1 小さい 0 を指定して orchestrator-child を実行する。
    const int below_exit_code = run_cli_sync({child_exe, "--child-id", "0"});
    const std::string below_errors = testing::internal::GetCapturedStderr();
    testing::internal::CaptureStderr();

    // [手順] - --child-id に上限より 1 大きい 4 を指定して orchestrator-child を実行する。
    const int above_exit_code = run_cli_sync({child_exe, "--child-id", "4"});
    const std::string above_errors = testing::internal::GetCapturedStderr();

    // Assert
    EXPECT_EQ(2, below_exit_code); // [確認_異常系] - --child-id 0 の終了コードが 2 であること。

    // [確認_異常系] - --child-id 0 の標準エラー出力が "value of '--child-id' must be between 1 and 3" を含むこと。
    EXPECT_THAT(below_errors, testing::HasSubstr("value of '--child-id' must be between 1 and 3"));
    EXPECT_EQ(2, above_exit_code); // [確認_異常系] - --child-id 4 の終了コードが 2 であること。

    // [確認_異常系] - --child-id 4 の標準エラー出力が "value of '--child-id' must be between 1 and 3" を含むこと。
    EXPECT_THAT(above_errors, testing::HasSubstr("value of '--child-id' must be between 1 and 3"));
}

} // namespace
