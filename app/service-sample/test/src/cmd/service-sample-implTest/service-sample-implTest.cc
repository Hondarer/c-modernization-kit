#include <testfw.h>
#include <mock_cplat.h>
#include <mock_cplat_ipc.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

#include <cplat/clock/timespan.h>
#include <cplat/service/service.h>
#include "service-sample.h"

using testing::_;
using testing::DoAll;
using testing::HasSubstr;
using testing::Invoke;
using testing::NiceMock;
using testing::Not;
using testing::NotNull;
using testing::Return;
using testing::SaveArg;
using testing::SetArgPointee;
using testing::Truly;

namespace
{

// 待ち受けのハンドルの代わりに使う値。内容は参照しない。
cplat_ipc_server *const kIpcServer = reinterpret_cast<cplat_ipc_server *>(static_cast<uintptr_t>(0x5678));

// 待ち受けの開始に成功し、登録したハンドラーを handler_out へ格納するように既定動作を設定する。
void setup_status_server_defaults(NiceMock<Mock_cplat> &mock_cplat, NiceMock<Mock_cplat_ipc> &mock_cplat_ipc,
                                  cplat_ipc_handler_fn *handler_out)
{
    const cplat_monotonic_time started_at = {1000, 0};

    ON_CALL(mock_cplat, cplat_monotonic_time_now(_))
        .WillByDefault(DoAll(SetArgPointee<0>(started_at), Return(CPLAT_OK)));
    ON_CALL(mock_cplat_ipc, cplat_ipc_server_create(_, _, _, _))
        .WillByDefault(DoAll(SetArgPointee<2>(kIpcServer), Return(CPLAT_OK)));
    ON_CALL(mock_cplat_ipc, cplat_ipc_server_register_handler(_, _, _, _))
        .WillByDefault(DoAll(SaveArg<2>(handler_out), Return(CPLAT_OK)));
    ON_CALL(mock_cplat_ipc, cplat_ipc_server_start(_, _)).WillByDefault(Return(CPLAT_OK));
    ON_CALL(mock_cplat_ipc, cplat_ipc_server_stop(_, _, _)).WillByDefault(Return(CPLAT_OK));
    ON_CALL(mock_cplat_ipc, cplat_ipc_server_dispose(_)).WillByDefault(Return());
}

} // namespace

// サンプル コールバック (on_start / on_run / on_stop / on_event / on_reload) の動作確認
TEST(service_sample_implTest, sample_callbacks_execute_cleanly)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    cplat_service_event_info ev = {};
    ev.type = CPLAT_SERVICE_EVENT_SESSION_LOGON;
    (void)std::snprintf(ev.session_id.text, sizeof(ev.session_id.text), "%s", "100");

    // Pre-Assert
    // [Pre-Assert確認_正常系] - cplat_service_wait_for_stop() が 1 秒を指定して 2 回呼び出されること。
    // [Pre-Assert手順] - cplat_service_wait_for_stop() から 1 回目は CPLAT_ERR_TIMEOUT、2 回目は CPLAT_OK を返す。
    EXPECT_CALL(mock_cplat, cplat_service_wait_for_stop(Truly([](cplat_timespan timeout)
                                                              { return timeout.tv_sec == 1 && timeout.tv_nsec == 0; })))
        .WillOnce(Return(CPLAT_ERR_TIMEOUT))
        .WillOnce(Return(CPLAT_OK));
    EXPECT_CALL(mock_cplat, cplat_service_set_status_text(NotNull()))
        .Times(
            1); // [Pre-Assert確認_正常系] - cplat_service_set_status_text() が nullptr 以外を指定して 1 回呼び出されること。

    // Act
    int actual_start = g_service_def.on_start(nullptr); // [手順] - g_service_def.on_start() を呼び出す。
    int actual_run = g_service_def.on_run(nullptr);     // [手順] - g_service_def.on_run() を呼び出す。
    int actual_stop = g_service_def.on_stop(nullptr);   // [手順] - g_service_def.on_stop() を呼び出す。
    g_service_def.on_event(&ev, nullptr);               // [手順] - g_service_def.on_event() を呼び出す。
    g_service_def.on_reload(nullptr);                   // [手順] - g_service_def.on_reload() を呼び出す。

    // Assert
    EXPECT_EQ(0, actual_start); // [確認_正常系] - g_service_def.on_start() の戻り値が 0 であること。
    EXPECT_EQ(0, actual_run);   // [確認_正常系] - g_service_def.on_run() の戻り値が 0 であること。
    EXPECT_EQ(0, actual_stop);  // [確認_正常系] - g_service_def.on_stop() の戻り値が 0 であること。
}

// セッションのイベントの 6 種別を、ユーザーの有無に応じたログの書式で出力することの確認
TEST(service_sample_implTest, on_event_traces_session_events_with_and_without_user)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    const cplat_service_event_type types[] = {
        CPLAT_SERVICE_EVENT_SESSION_LOGON,      CPLAT_SERVICE_EVENT_SESSION_LOGOFF, CPLAT_SERVICE_EVENT_SESSION_CONNECT,
        CPLAT_SERVICE_EVENT_SESSION_DISCONNECT, CPLAT_SERVICE_EVENT_SESSION_LOCK,   CPLAT_SERVICE_EVENT_SESSION_UNLOCK};
    cplat_service_event_info without_user = {};
    cplat_service_event_info with_user = {};
    uint32_t uid = 1000U;
    (void)std::snprintf(without_user.session_id.text, sizeof(without_user.session_id.text), "%s",
                        "100"); // [状態] - ユーザーのないセッション識別子 "100" のイベントを用意する。
    (void)std::snprintf(with_user.session_id.text, sizeof(with_user.session_id.text), "%s",
                        "200"); // [状態] - ユーザーのあるセッション識別子 "200" のイベントを用意する。
    with_user.user.kind = CPLAT_ACCOUNT_KIND_USER;
    with_user.user.size = 4U;
    std::memcpy(with_user.user.value, &uid, sizeof(uid)); // [状態] - uid 1000 のユーザーを設定する。
    ON_CALL(mock_cplat, cplat_account_id_to_string(_, _, _))
        .WillByDefault(Invoke(
            [](char *text_out, size_t text_size, const cplat_account_id *)
            {
                (void)std::snprintf(text_out, text_size, "%s", "1000");
                return CPLAT_OK;
            })); // [状態] - cplat_account_id_to_string() から、"1000" と CPLAT_OK を返すように既定動作を設定する。

    // Pre-Assert
    EXPECT_CALL(mock_cplat, cplat_tracer_writef_at(_, CPLAT_TRACE_LEVEL_INFO, _, Not(HasSubstr("ユーザー"))))
        .Times(6); // [Pre-Assert確認_正常系] - ユーザーを含まない書式の INFO のトレースが 6 回出力されること。
    EXPECT_CALL(mock_cplat, cplat_tracer_writef_at(_, CPLAT_TRACE_LEVEL_INFO, _, HasSubstr("ユーザー")))
        .Times(6); // [Pre-Assert確認_正常系] - ユーザーを含む書式の INFO のトレースが 6 回出力されること。

    // Act
    for (const cplat_service_event_type type : types)
    {
        without_user.type = type;
        with_user.type = type;
        g_service_def.on_event(
            &without_user, nullptr); // [手順 回数=6] - ユーザーのないイベントで g_service_def.on_event() を呼び出す。
        g_service_def.on_event(
            &with_user, nullptr); // [手順 回数=6] - ユーザーのあるイベントで g_service_def.on_event() を呼び出す。
    }

    // Assert
    // [確認_正常系] - イベントのユーザーの kind が呼び出しの前後で CPLAT_ACCOUNT_KIND_USER のままであること。
    EXPECT_EQ(CPLAT_ACCOUNT_KIND_USER, with_user.user.kind);
}

// user_data に待ち受けを渡した場合に、共通サービス空間の宛先を PC の全ユーザーへ許可して待ち受け、停止時に破棄することの確認
TEST(service_sample_implTest, status_server_starts_and_stops_with_service)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - cplat_ipc_server_create() が、CPLAT_IPC_SCOPE_SYSTEM、"service-sample"、"status" の宛先と、
    //                       CPLAT_IPC_ACCESS_AUTHENTICATED_USERS を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_create() から kIpcServer を設定して CPLAT_OK を返す。
    EXPECT_CALL(
        mock_cplat_ipc,
        cplat_ipc_server_create(Truly(
                                    [](const cplat_ipc_endpoint *endpoint)
                                    {
                                        return endpoint->scope == CPLAT_IPC_SCOPE_SYSTEM &&
                                               endpoint->server_user.kind == CPLAT_ACCOUNT_KIND_NONE &&
                                               std::strcmp(endpoint->namespace_name, "service-sample") == 0 &&
                                               std::strcmp(endpoint->target_name, "status") == 0;
                                    }),
                                Truly([](const cplat_ipc_server_options *options)
                                      { return options->access_policy.mode == CPLAT_IPC_ACCESS_AUTHENTICATED_USERS; }),
                                NotNull(), _))
        .WillOnce(DoAll(SetArgPointee<2>(kIpcServer), Return(CPLAT_OK)));
    // [Pre-Assert確認_正常系] - cplat_ipc_server_start() が kIpcServer を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_start() から CPLAT_OK を返す。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_start(kIpcServer, _)).WillOnce(Return(CPLAT_OK));
    // [Pre-Assert確認_正常系] - cplat_ipc_server_stop() が kIpcServer と 10 秒を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_stop() から CPLAT_OK を返す。
    EXPECT_CALL(
        mock_cplat_ipc,
        cplat_ipc_server_stop(
            kIpcServer, Truly([](cplat_timespan timeout) { return timeout.tv_sec == 10 && timeout.tv_nsec == 0; }), _))
        .WillOnce(Return(CPLAT_OK));
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_dispose(kIpcServer))
        .Times(
            1); // [Pre-Assert確認_正常系] - cplat_ipc_server_dispose() が kIpcServer を指定して 1 回呼び出されること。

    // Act
    int actual_start =
        g_service_def.on_start(&status_server); // [手順] - 待ち受けを指定して g_service_def.on_start() を呼び出す。
    cplat_ipc_server *started_server = status_server.ipc_server;
    int actual_stop =
        g_service_def.on_stop(&status_server); // [手順] - 待ち受けを指定して g_service_def.on_stop() を呼び出す。

    // Assert
    EXPECT_EQ(0, actual_start); // [確認_正常系] - g_service_def.on_start() の戻り値が 0 であること。
    // [確認_正常系] - 開始の後の ipc_server が kIpcServer であること。
    EXPECT_EQ(kIpcServer, started_server);
    EXPECT_EQ(0, actual_stop); // [確認_正常系] - g_service_def.on_stop() の戻り値が 0 であること。
    // [確認_正常系] - 停止の後の ipc_server が nullptr であること。
    EXPECT_EQ(nullptr, status_server.ipc_server);
}

// user_data が NULL の場合 (console) に、待ち受けないことの確認
TEST(service_sample_implTest, status_server_is_not_started_without_user_data)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;

    // Pre-Assert
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_create(_, _, _, _))
        .Times(0); // [Pre-Assert確認_正常系] - cplat_ipc_server_create() が呼び出されないこと。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_stop(_, _, _))
        .Times(0); // [Pre-Assert確認_正常系] - cplat_ipc_server_stop() が呼び出されないこと。

    // Act
    int actual_start =
        g_service_def.on_start(nullptr); // [手順] - nullptr を指定して g_service_def.on_start() を呼び出す。
    int actual_stop =
        g_service_def.on_stop(nullptr); // [手順] - nullptr を指定して g_service_def.on_stop() を呼び出す。

    // Assert
    EXPECT_EQ(0, actual_start); // [確認_正常系] - g_service_def.on_start() の戻り値が 0 であること。
    EXPECT_EQ(0, actual_stop);  // [確認_正常系] - g_service_def.on_stop() の戻り値が 0 であること。
}

// サーバーの生成に失敗した場合に、起動に失敗することの確認
TEST(service_sample_implTest, on_start_fails_when_status_server_create_fails)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_ipc_server_create() が 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_create() から nullptr を設定して CPLAT_ERR_BUSY を返す。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_create(_, _, _, _))
        .WillOnce(DoAll(SetArgPointee<2>(nullptr), Return(CPLAT_ERR_BUSY)));
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_start(_, _))
        .Times(0); // [Pre-Assert確認_異常系] - cplat_ipc_server_start() が呼び出されないこと。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_dispose(nullptr))
        .Times(1); // [Pre-Assert確認_異常系] - cplat_ipc_server_dispose() が nullptr を指定して 1 回呼び出されること。

    // Act
    int actual_start =
        g_service_def.on_start(&status_server); // [手順] - 待ち受けを指定して g_service_def.on_start() を呼び出す。

    // Assert
    // [確認_異常系] - g_service_def.on_start() の戻り値が CPLAT_ERR_BUSY であること。
    EXPECT_EQ(CPLAT_ERR_BUSY, actual_start);
    // [確認_異常系] - ipc_server が nullptr のままであること。
    EXPECT_EQ(nullptr, status_server.ipc_server);
}

// ハンドラーの登録に失敗した場合に、起動に失敗し、サーバーを破棄することの確認
TEST(service_sample_implTest, on_start_fails_when_status_handler_registration_fails)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_ipc_server_register_handler() が kIpcServer を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_register_handler() から CPLAT_ERR_BUSY を返す。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_register_handler(kIpcServer, _, _, _))
        .WillOnce(Return(CPLAT_ERR_BUSY));
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_start(_, _))
        .Times(0); // [Pre-Assert確認_異常系] - cplat_ipc_server_start() が呼び出されないこと。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_dispose(kIpcServer))
        .Times(
            1); // [Pre-Assert確認_異常系] - cplat_ipc_server_dispose() が kIpcServer を指定して 1 回呼び出されること。

    // Act
    int actual_start =
        g_service_def.on_start(&status_server); // [手順] - 待ち受けを指定して g_service_def.on_start() を呼び出す。

    // Assert
    // [確認_異常系] - g_service_def.on_start() の戻り値が CPLAT_ERR_BUSY であること。
    EXPECT_EQ(CPLAT_ERR_BUSY, actual_start);
    // [確認_異常系] - ipc_server が nullptr のままであること。
    EXPECT_EQ(nullptr, status_server.ipc_server);
}

// 待ち受けを始められない場合に、起動に失敗し、サーバーを破棄することの確認
TEST(service_sample_implTest, on_start_fails_when_status_server_start_fails)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_ipc_server_start() が kIpcServer を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_start() から CPLAT_ERR_BUSY を返す。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_start(kIpcServer, _)).WillOnce(Return(CPLAT_ERR_BUSY));
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_dispose(kIpcServer))
        .Times(
            1); // [Pre-Assert確認_異常系] - cplat_ipc_server_dispose() が kIpcServer を指定して 1 回呼び出されること。

    // Act
    int actual_start =
        g_service_def.on_start(&status_server); // [手順] - 待ち受けを指定して g_service_def.on_start() を呼び出す。

    // Assert
    // [確認_異常系] - g_service_def.on_start() の戻り値が CPLAT_ERR_BUSY であること。
    EXPECT_EQ(CPLAT_ERR_BUSY, actual_start);
    // [確認_異常系] - ipc_server が nullptr のままであること。
    EXPECT_EQ(nullptr, status_server.ipc_server);
}

// 待ち受けの停止が期限切れになった場合に、サーバーを破棄せずに失敗を返すことの確認
TEST(service_sample_implTest, on_stop_keeps_status_server_when_stop_times_out)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    service_sample_status_server status_server = {};
    status_server.ipc_server = kIpcServer; // [状態] - 待ち受け中のサーバーとして kIpcServer を設定する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - cplat_ipc_server_stop() が kIpcServer を指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_ipc_server_stop() から CPLAT_ERR_TIMEOUT を返す。
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_stop(kIpcServer, _, _)).WillOnce(Return(CPLAT_ERR_TIMEOUT));
    EXPECT_CALL(mock_cplat_ipc, cplat_ipc_server_dispose(_))
        .Times(0); // [Pre-Assert確認_異常系] - cplat_ipc_server_dispose() が呼び出されないこと。

    // Act
    int actual_stop =
        g_service_def.on_stop(&status_server); // [手順] - 待ち受けを指定して g_service_def.on_stop() を呼び出す。

    // Assert
    // [確認_異常系] - g_service_def.on_stop() の戻り値が CPLAT_ERR_TIMEOUT であること。
    EXPECT_EQ(CPLAT_ERR_TIMEOUT, actual_stop);
}

// 状態の問い合わせに、起動からの秒数と要求したユーザーの名前を答えることの確認
TEST(service_sample_implTest, status_handler_returns_elapsed_seconds_and_peer_user_name)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。
    cplat_account_id peer_user = {};
    peer_user.kind = CPLAT_ACCOUNT_KIND_USER; // [状態] - 要求したユーザーの識別子を用意する。
    const cplat_monotonic_time now = {1120, 500000000};
    service_sample_status status = {};
    std::memset(&status, 0xFF, sizeof(status)); // [状態] - 応答の格納先を 0xFF で埋める。
    size_t response_size = 0U;
    ASSERT_EQ(0, g_service_def.on_start(&status_server)); // [状態確認] - 時刻 1000 秒に待ち受けを始められること。
    ASSERT_NE(nullptr, handler);                          // [状態確認] - ハンドラーが登録されていること。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - cplat_monotonic_time_now() が 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_monotonic_time_now() から 1120.5 秒を設定して CPLAT_OK を返す。
    EXPECT_CALL(mock_cplat, cplat_monotonic_time_now(_)).WillOnce(DoAll(SetArgPointee<0>(now), Return(CPLAT_OK)));
    // [Pre-Assert確認_正常系] - cplat_account_get_name() が、要求したユーザーを指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_account_get_name() から "alice" を設定して CPLAT_OK を返す。
    EXPECT_CALL(mock_cplat, cplat_account_get_name(_, _, _, &peer_user))
        .WillOnce(Invoke(
            [](char *name_out, size_t name_size, cplat_error *, const cplat_account_id *)
            {
                (void)std::snprintf(name_out, name_size, "%s", "alice");
                return CPLAT_OK;
            }));

    // Act
    // [手順] - 登録されたハンドラーを呼び出す。
    int actual_rc = handler(SERVICE_SAMPLE_METHOD_GET_STATUS, &peer_user, nullptr, 0U, &status, sizeof(status),
                            &response_size, &status_server);

    // Assert
    EXPECT_EQ(CPLAT_OK, actual_rc);           // [確認_正常系] - ハンドラーの戻り値が CPLAT_OK であること。
    EXPECT_EQ(sizeof(status), response_size); // [確認_正常系] - 応答の長さが sizeof(status) であること。
    EXPECT_EQ(120, status.elapsed_seconds);   // [確認_正常系] - 起動からの時間が 120 秒であること。
    EXPECT_STREQ("alice", status.user_name);  // [確認_正常系] - 要求したユーザーが "alice" であること。
    // [確認_正常系] - 名前の後の領域が 0 であり、サービスのメモリの内容を含まないこと。
    EXPECT_EQ('\0', status.user_name[sizeof(status.user_name) - 1U]);
}

// 名前を取得できない場合に、識別子の文字列を答えることの確認
TEST(service_sample_implTest, status_handler_falls_back_to_account_id_text)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。
    cplat_account_id peer_user = {};
    peer_user.kind = CPLAT_ACCOUNT_KIND_USER; // [状態] - 要求したユーザーの識別子を用意する。
    service_sample_status status = {};
    size_t response_size = 0U;
    ASSERT_EQ(0, g_service_def.on_start(&status_server)); // [状態確認] - 待ち受けを始められること。
    ASSERT_NE(nullptr, handler);                          // [状態確認] - ハンドラーが登録されていること。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - cplat_account_get_name() が 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_account_get_name() から CPLAT_ERR_NOT_FOUND を返す。
    EXPECT_CALL(mock_cplat, cplat_account_get_name(_, _, _, _)).WillOnce(Return(CPLAT_ERR_NOT_FOUND));
    // [Pre-Assert確認_正常系] - cplat_account_id_to_string() が、要求したユーザーを指定して 1 回呼び出されること。
    // [Pre-Assert手順] - cplat_account_id_to_string() から "1000" を設定して CPLAT_OK を返す。
    EXPECT_CALL(mock_cplat, cplat_account_id_to_string(_, _, &peer_user))
        .WillOnce(Invoke(
            [](char *text_out, size_t text_size, const cplat_account_id *)
            {
                (void)std::snprintf(text_out, text_size, "%s", "1000");
                return CPLAT_OK;
            }));

    // Act
    // [手順] - 登録されたハンドラーを呼び出す。
    int actual_rc = handler(SERVICE_SAMPLE_METHOD_GET_STATUS, &peer_user, nullptr, 0U, &status, sizeof(status),
                            &response_size, &status_server);

    // Assert
    EXPECT_EQ(CPLAT_OK, actual_rc);         // [確認_正常系] - ハンドラーの戻り値が CPLAT_OK であること。
    EXPECT_STREQ("1000", status.user_name); // [確認_正常系] - 要求したユーザーが "1000" であること。
}

// 応答の領域が足りない場合に、書き込まずに失敗を返すことの確認
TEST(service_sample_implTest, status_handler_rejects_small_response_buffer)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    NiceMock<Mock_cplat_ipc> mock_cplat_ipc;
    cplat_ipc_handler_fn handler = nullptr;
    service_sample_status_server status_server = {};
    setup_status_server_defaults(mock_cplat, mock_cplat_ipc,
                                 &handler); // [状態] - 待ち受けの操作がすべて成功するように既定動作を設定する。
    cplat_account_id peer_user = {};
    peer_user.kind = CPLAT_ACCOUNT_KIND_USER; // [状態] - 要求したユーザーの識別子を用意する。
    service_sample_status status = {};
    size_t response_size = 0U;
    ASSERT_EQ(0, g_service_def.on_start(&status_server)); // [状態確認] - 待ち受けを始められること。
    ASSERT_NE(nullptr, handler);                          // [状態確認] - ハンドラーが登録されていること。

    // Pre-Assert

    // Act
    // [手順] - 応答の領域を 1 バイト小さくして、登録されたハンドラーを呼び出す。
    int actual_rc = handler(SERVICE_SAMPLE_METHOD_GET_STATUS, &peer_user, nullptr, 0U, &status, sizeof(status) - 1U,
                            &response_size, &status_server);

    // Assert
    // [確認_異常系] - ハンドラーの戻り値が CPLAT_ERR_BUFFER_TOO_SMALL であること。
    EXPECT_EQ(CPLAT_ERR_BUFFER_TOO_SMALL, actual_rc);
    EXPECT_EQ(0U, response_size); // [確認_異常系] - 応答の長さが 0 のままであること。
}
