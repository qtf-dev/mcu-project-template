/**
 * @file    sys_port.c
 * @brief   MCU 平台底层移植适配模板实现 (ISO C99, Allman 风格)
 *
 * @note
 * 新建工程时，请包含目标 MCU 对应的 CMSIS 芯片头文件（如 #include "stm32f4xx.h"
 * 或 #include "at32f403a_407.h"），并取消下方硬件寄存器访问注释。
 */

#include "sys_port.h"

/* TODO: 替换为目标芯片 CMSIS 头文件 */
/* #include "at32f403a_407.h" */

/* ========================================================================= *
 * 1. 嵌套安全临界区锁适配（Cortex-M PRIMASK 保存/恢复）
 * ========================================================================= */

static uintptr_t sys_port_irq_lock(void *ctx)
{
    (void)ctx;
    /* TODO: 接入 CMSIS 后启用以下实现 */
    /* uintptr_t primask = (uintptr_t)__get_PRIMASK(); __disable_irq(); return primask; */
    return 0U;
}

static void sys_port_irq_unlock(void *ctx, uintptr_t key)
{
    (void)ctx;
    (void)key;
    /* TODO: 接入 CMSIS 后启用以下实现 */
    /* __set_PRIMASK((uint32_t)key); */
}

static const rb_lock_ops_t s_rb_irq_lock =
{
    .lock   = sys_port_irq_lock,
    .unlock = sys_port_irq_unlock,
    .ctx    = NULL
};

static const co_lock_ops_t s_co_irq_lock =
{
    .lock   = sys_port_irq_lock,
    .unlock = sys_port_irq_unlock,
    .ctx    = NULL
};

/* ========================================================================= *
 * 2. SysTick 亚毫秒计数器与挂起检测适配（对接 embedded-time）
 * ========================================================================= */

static uint32_t sys_port_read_systick_val(void *ctx)
{
    (void)ctx;
    /* TODO: return SysTick->VAL; */
    return 0U;
}

static bool sys_port_is_systick_pending(void *ctx)
{
    (void)ctx;
    /* TODO: return ((SCB->ICSR & SCB_ICSR_PENDSTSET_Msk) != 0U); */
    return false;
}

void sys_port_time_init(void)
{
    /* TODO: 配置硬件 SysTick 为 1ms 周期中断，并将 sub_reload 设为 SysTick->LOAD */
    const tm_port_t port =
    {
        .tick_us         = 1000U,
        .read_sub_cnt    = sys_port_read_systick_val,
        .is_tick_pending = sys_port_is_systick_pending,
        .sub_reload      = 999U,
        .sub_count_down  = true,
        .delay_idle      = NULL,
        .ctx             = NULL
    };
    (void)tm_init(&port);
}

const rb_lock_ops_t *sys_port_get_rb_lock(void)
{
    return &s_rb_irq_lock;
}

const co_lock_ops_t *sys_port_get_co_lock(void)
{
    return &s_co_irq_lock;
}

/*
 * TODO: 在芯片的 1ms SysTick_Handler（或硬件定时中断）中调用：
 * void SysTick_Handler(void)
 * {
 *     tm_tick_isr();
 * }
 */
