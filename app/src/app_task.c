/**
 * @file    app_task.c
 * @brief   应用层任务统一管理模块模板实现 (ISO C99, Allman 风格)
 */

#include "app_task.h"
#include "app_log.h"
#include "sys_time.h"

typedef struct
{
    uint32_t count;
} app_heartbeat_ctx_t;

static co_sched_t          s_sched;
static co_timer_t          s_led_timer;
static co_task_t           s_heartbeat_coro;
static app_heartbeat_ctx_t s_heartbeat_ctx;

/** 示例软定时器：500ms 周期任务（如 LED 闪烁或状态轮询） */
static void app_led_timer_cb(co_timer_t *timer, void *ctx)
{
    (void)timer;
    (void)ctx;
    /* TODO: toggle board status LED */
}

/** 示例无栈协程：1000ms 无漂移周期心跳日志 */
static co_status_t app_heartbeat_coro(co_task_t *co, void *arg)
{
    app_heartbeat_ctx_t *ctx = (app_heartbeat_ctx_t *)arg;

    CO_BEGIN(co);
    for (;;)
    {
        CO_DELAY_PERIODIC_MS(co, 1000U);
        ctx->count++;
        LOG_I("APP", "heartbeat=%lu, uptime=%lu ms",
              (unsigned long)ctx->count,
              (unsigned long)tm_get_ms());
    }
    CO_END(co);
}

void app_task_init(void)
{
    app_log_init();
    LOG_I("APP", "System booted");

    const co_sched_cfg_t sched_cfg =
    {
        .time_ms_fn = tm_get_ms,
        .time_us_fn = tm_get_us,
        .idle_fn    = NULL
    };
    (void)co_sched_init(&s_sched, &sched_cfg);

    (void)co_timer_init(&s_led_timer, app_led_timer_cb, NULL, 500U, CO_TIMER_PERIODIC, 2U);
    (void)co_timer_start(&s_sched, &s_led_timer, 500U);

    s_heartbeat_ctx.count = 0U;
    (void)co_task_init(&s_heartbeat_coro, app_heartbeat_coro, &s_heartbeat_ctx, 1U);
    (void)co_task_start(&s_sched, &s_heartbeat_coro, 0U);
}

void app_task_run(void)
{
    app_log_task();
    (void)co_sched_run(&s_sched);
}

co_sched_t *app_task_get_sched(void)
{
    return &s_sched;
}
