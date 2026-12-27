# MCU 嵌入式标准工程模板 (`mcu-project-template`)

基于 ISO C99、Allman 风格与单向分层架构设计的通用 MCU 裸机工程模板（内置 Keil MDK 工程模板与自动化组件拉取脚本），开箱即集成四大基础组件：

- **[embedded-time](https://github.com/qtf-dev/embedded-time)**：无撕裂 64 位高精度单调时间基准
- **[embedded-ring-buffer](https://github.com/qtf-dev/embedded-ring-buffer)**：无锁 SPSC / 可注入锁 MPMC 通用环形缓冲区
- **[embedded-logger](https://github.com/qtf-dev/embedded-logger)**：多端口多通道日志与 VOFA+ JustFloat 波形引擎
- **[embedded-coro](https://github.com/qtf-dev/embedded-coro)**：无栈协程 + 硬/软双定时域裸机调度框架

---

## 标准目录结构

```text
mcu-project-template/
├── app/                         # 应用业务层（入口、统一任务调度、日志配置）
│   ├── inc/                     # app_task.h / app_log.h
│   └── src/                     # main.c / app_task.c / app_log.c
├── components/
│   ├── bsp/                     # 板级支持包（inc/ src/）
│   ├── hardware/                # 外挂芯片驱动（inc/ src/）
│   ├── hal/                     # MCU 外设统一抽象层（inc/ src/）
│   ├── drivers/                 # 芯片原厂标准外设库与 CMSIS
│   └── utilities/               # 基础组件（Submodule 引入）
│       ├── time/                # embedded-time
│       ├── ring_buffer/         # embedded-ring-buffer
│       └── logger/              # embedded-logger
├── middlewares/
│   └── coro/                    # embedded-coro（Submodule 引入）
├── system/                      # 系统时基与中断临界区适配（sys_port.c/.h）
├── project/
│   └── mdk/
│       └── mcu_template.uvprojx # Keil MDK 预分层工程模板（C99 + 10 标准分组）
├── scripts/
│   └── init_submodules.ps1      # 一键拉取四大基础组件子模块脚本
├── .clang-format                # Allman 代码风格配置
├── .gitattributes               # 跨平台 LF 换行符配置
├── .gitignore                   # Keil MDK 产物 + _notes/ 完整忽略规则
├── LICENSE                      # MIT 开源协议
└── README.md                    # 本说明文档
```

---

## 新建 MCU 工程 5 步快速启动

### 第 1 步：复制或基于模板创建新工程
```powershell
git clone git@github.com:qtf-dev/mcu-project-template.git my-new-mcu-project
cd my-new-mcu-project
```

### 第 2 步：一键拉取四大基础组件（Git Submodule）
```powershell
.\scripts\init_submodules.ps1
```
脚本会自动将 `embedded-time`、`embedded-ring-buffer`、`embedded-logger`、`embedded-coro` 拉取至 `components/utilities/` 与 `middlewares/` 对应目录。

### 第 3 步：放入目标芯片原厂库与启动文件
1. 将芯片厂商的 CMSIS、启动文件（`startup_*.s`）及标准外设库放入 `components/drivers/`；
2. 打开 `project/mdk/mcu_template.uvprojx`，在 **Options for Target → Device** 中切换为目标芯片型号（如 AT32F403 / STM32F407 / GD32F303）；
3. 将原厂库 `.c` 与启动文件加入 `Drivers/MCU_StdPeriph` 与 `System` 分组，并在 `C/C++ → Include Paths` 补入原厂库头文件路径。

### 第 4 步：完成 3 处板级硬件对接
1. **`system/src/sys_port.c`**：在目标芯片的 1ms `SysTick_Handler()`（或硬件定时器中断）中调用 `tm_tick_isr()`，并在系统时钟初始化后调用 `sys_port_time_init()`；
2. **`app/src/app_log.c`**：将 `app_log_hw_write_async()` 对接至板级串口 / USB CDC / RTT 发送接口；
3. **`app/src/app_task.c`**：在此集中添加新的业务协程、周期软定时器或高精度硬定时回调。

### 第 5 步：编译、验证与本地笔记隔离
- 保持 Keil 编码设为 **UTF-8 without signature**，编译确认 **0 Error / 0 Warning**；
- 个人调试草稿、实测波形与复盘笔记统一放在工程根目录 `_notes/`（已被 `.gitignore` 屏蔽，永不误传）。
