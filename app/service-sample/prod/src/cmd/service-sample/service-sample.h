/**
 *******************************************************************************
 *  @file           service-sample.h
 *  @brief          service-sample 固有の内部共有宣言を行います。
 *  @author         Tetsuo Honda
 *  @date           2026/11/28
 *  @version        2.0.0
 *
 *  `cplat/service/service.h` を利用するサンプル アプリケーションの
 *  CLI 層 (`service-sample.c`) とコールバック実装 (`service-sample-impl.c`) 間の
 *  最小インターフェイスです。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *
 *******************************************************************************
 */

#ifndef SERVICE_SAMPLE_PRIVATE_H
#define SERVICE_SAMPLE_PRIVATE_H

#include <stdint.h>

#include <cplat/account/account.h>
#include <cplat/clock/monotonic_time.h>
#include <cplat/ipc/ipc.h>
#include <cplat/service/service.h>
#include <cplat/trace/tracer.h>

/** 状態の問い合わせのメソッド ID。 */
#define SERVICE_SAMPLE_METHOD_GET_STATUS 1U

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    /**
     *  @brief          状態の問い合わせの待ち受け。
     *
     *  サービスとして動かす場合に、ゼロ初期化した実体のアドレスを `cplat_service_definition` の `user_data` へ設定します。\n
     *  `user_data` が NULL の場合は、待ち受けません。
     */
    typedef struct service_sample_status_server
    {
        cplat_ipc_server *ipc_server;    /**< 待ち受け中のサーバー。待ち受けていない場合は NULL。 */
        cplat_monotonic_time started_at; /**< 起動した時刻。 */
    } service_sample_status_server;

    /** @brief 状態の問い合わせへの応答。 */
    typedef struct service_sample_status
    {
        int64_t elapsed_seconds; /**< 起動からの時間 [秒]。 */
        char user_name
            [CPLAT_ACCOUNT_NAME_SIZE]; /**< 要求したユーザーの名前 (UTF-8)。取得できない場合は識別子の文字列。 */
        uint32_t _pad_end_align8;      /**< 構造体末尾を 8 [byte] 境界に揃える明示パディングです。値は参照しません。 */
    } service_sample_status;

    /** サンプル サービス定義 (`service-sample-impl.c` が定義)。 */
    extern const cplat_service_definition g_service_def;

    /** 状態の問い合わせの宛先 (`service-sample-impl.c` が定義)。サービスと `status` コマンドが使います。 */
    extern const cplat_ipc_endpoint g_service_sample_status_endpoint;

    /**
     *  @brief          サンプル アプリケーションのトレーサーを取得します。
     *  @return         開始済みの `cplat_tracer *`。未初期化時は NULL。
     */
    cplat_tracer *service_sample_get_tracer(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SERVICE_SAMPLE_PRIVATE_H */
