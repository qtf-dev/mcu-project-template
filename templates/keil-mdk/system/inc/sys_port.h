/**
 * @file    sys_port.h
 * @brief   MCU 平台底层移植适配层（时间基准端口 + 嵌套安全临界区锁）
 */

#ifndef SYS_PORT_H
#define SYS_PORT_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>
#include "sys_time.h"
#include "ring_buffer.h"
#include "co_cfg.h"

/**
 * @brief 初始化系统时钟、SysTick（1ms）并绑定 embedded-time 亚毫秒时间基准
 */
void sys_port_time_init(void);

/**
 * @brief 获取适用于 embedded-ring-buffer / embedded-logger 的嵌套安全中断锁
 */
const rb_lock_ops_t *sys_port_get_rb_lock(void);

/**
 * @brief 获取适用于 embedded-coro 硬定时域与同步原语的嵌套安全中断锁
 */
const co_lock_ops_t *sys_port_get_co_lock(void);

#ifdef __cplusplus
}
#endif

#endif /* SYS_PORT_H */
