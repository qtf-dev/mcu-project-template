/**
 * @file    app_task.h
 * @brief   应用层任务统一管理模块模板
 */

#ifndef APP_TASK_H
#define APP_TASK_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "coro.h"

/** @brief 初始化调度器与全部应用任务/定时器 */
void app_task_init(void);

/** @brief 主循环任务统一驱动入口 */
void app_task_run(void);

/** @brief 获取应用主协程调度器句柄 */
co_sched_t *app_task_get_sched(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_TASK_H */
