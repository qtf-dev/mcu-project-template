/**
 * @file    app_log.h
 * @brief   应用层日志与波形子系统初始化模板接口
 */

#ifndef APP_LOG_H
#define APP_LOG_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "log.h"

/** @brief 初始化物理日志端口与通道 */
void app_log_init(void);

/** @brief 驱动异步日志与波形数据泵送（在主循环中调用） */
void app_log_task(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_LOG_H */
