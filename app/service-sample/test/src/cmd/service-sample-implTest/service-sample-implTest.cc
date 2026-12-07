#include <testfw.h>
#include <mock_cplat.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

#include <cplat/clock/timespan.h>
#include <cplat/service/service.h>
#include "service-sample.h"

using testing::_;
using testing::HasSubstr;
using testing::Invoke;
using testing::NiceMock;
using testing::Not;
using testing::NotNull;
using testing::Return;
using testing::Truly;

// サンプル コールバック (on_start / on_run / on_stop / on_event / on_reload) の動作確認
TEST(service_sample_implTest, sample_callbacks_execute_cleanly)
{
    // Arrange
    NiceMock<Mock_cplat> mock_cplat;
    cplat_service_event_info ev = {};
    ev.type = CPLAT_SERVICE_EVENT_SESSION_LOGON;
    (void)std::snprintf(ev.session_id.text, sizeof(ev.session_id.text), "%s", "100");

    // Pre-Assert
    EXPECT_CALL(mock_cplat, cplat_service_wait_for_stop(Truly([](cplat_timespan timeout)
                                                              { return timeout.tv_sec == 1 && timeout.tv_nsec == 0; })))
        .WillOnce(Return(CPLAT_ERR_TIMEOUT))
        .WillOnce(Return(
            CPLAT_OK)); // [Pre-Assert確認_正常系] - cplat_service_wait_for_stop() が 1 秒を指定して 2 回呼び出されること。
    // [Pre-Assert手順] - cplat_service_wait_for_stop() から 1 回目は CPLAT_ERR_TIMEOUT、2 回目は CPLAT_OK を返す。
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
    EXPECT_EQ(
        static_cast<uint32_t>(CPLAT_ACCOUNT_KIND_USER),
        with_user.user
            .kind); // [確認_正常系] - イベントのユーザーの kind が呼び出しの前後で CPLAT_ACCOUNT_KIND_USER のままであること。
}
