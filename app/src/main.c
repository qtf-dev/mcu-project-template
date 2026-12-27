/**
 * @file    main.c
 * @brief   MCU 标准工程启动入口模板 (ISO C99, Allman 风格)
 */

#include "sys_port.h"
#include "app_task.h"

int main(void)
{
    /* 1. TODO: 系统时钟、NVIC 中断优先级与外设时钟初始化 */

    /* 2. 高精度系统时间基准初始化（对接 embedded-time） */
    sys_port_time_init();

    /* 3. TODO: HAL 外设与板级硬件驱动初始化 */

    /* 4. 启动统一应用任务调度层 */
    app_task_init();

    while (1)
    {
        app_task_run();
    }
}
