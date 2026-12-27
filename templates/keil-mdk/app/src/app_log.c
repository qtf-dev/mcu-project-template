/**
 * @file    app_log.c
 * @brief   应用层日志与波形子系统适配模板实现 (ISO C99, Allman 风格)
 */

#include "app_log.h"
#include "sys_port.h"
#include "sys_time.h"

#define APP_LOG_TEXT_BUF_SIZE       2048U
#define APP_LOG_PLOT_BUF_SIZE       4096U

static log_port_t    s_log_port;
static log_channel_t s_text_ch;
static log_channel_t s_plot_ch;

static uint8_t       s_text_buf[APP_LOG_TEXT_BUF_SIZE];
static uint8_t       s_plot_buf[APP_LOG_PLOT_BUF_SIZE];

/* ========================================================================= *
 * TODO: 替换为目标板级 UART / USB CDC / RTT 底层发送函数
 * ========================================================================= */

static size_t app_log_hw_write_async(void *ctx, const uint8_t *data, size_t len)
{
    (void)ctx;
    (void)data;
    /* TODO: 硬件空闲时发送并返回实际接收字节数，硬件忙时返回 0U */
    return len;
}

static size_t app_log_hw_write_blocking(void *ctx, const uint8_t *data, size_t len)
{
    (void)ctx;
    (void)data;
    /* TODO: 同步阻塞发送（用于启动早期日志与 HardFault 遗言） */
    return len;
}

/* ========================================================================= *
 * 对外接口实现
 * ========================================================================= */

void app_log_init(void)
{
    log_engine_init();
    log_set_timestamp_cb(tm_get_ms);
    log_set_master_level(LOG_LEVEL_DEBUG);
    log_set_default_level(LOG_LEVEL_INFO);

    const log_port_ops_t port_ops =
    {
        .write_async    = app_log_hw_write_async,
        .write_blocking = app_log_hw_write_blocking,
        .is_busy        = NULL,
        .ctx            = NULL
    };
    (void)log_port_init(&s_log_port, &port_ops);

    /* 文本日志通道（高优先级 0，FRAMED 整帧定界） */
    log_channel_cfg_t text_cfg =
    {
        .port        = &s_log_port,
        .buf         = s_text_buf,
        .buf_size    = sizeof(s_text_buf),
        .mode        = LOG_CH_MODE_FRAMED,
        .ovf_policy  = LOG_CH_OVF_DROP_NEW,
        .priority    = 0U,
        .burst_limit = 0U,
        .lock_ops    = sys_port_get_rb_lock()
    };
    (void)log_channel_init(&s_text_ch, &text_cfg);
    (void)log_register_channel(&s_text_ch);
    log_set_default_channel(&s_text_ch);

    /* VOFA+ JustFloat 波形通道（建议在实际板卡中绑定至独立物理 Port） */
    log_channel_cfg_t plot_cfg =
    {
        .port        = &s_log_port,
        .buf         = s_plot_buf,
        .buf_size    = sizeof(s_plot_buf),
        .mode        = LOG_CH_MODE_STREAM,
        .ovf_policy  = LOG_CH_OVF_DROP_NEW,
        .priority    = 1U,
        .burst_limit = 0U,
        .lock_ops    = sys_port_get_rb_lock()
    };
    (void)log_channel_init(&s_plot_ch, &plot_cfg);
    (void)log_register_channel(&s_plot_ch);
    log_set_default_plot_channel(&s_plot_ch);
    log_channel_set_enable(&s_plot_ch, false);
}

void app_log_task(void)
{
    (void)log_poll();
}
