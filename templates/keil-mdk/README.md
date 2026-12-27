# Keil MDK 裸机标准工程模板 (`templates/keil-mdk`)

基于 ISO C99、Allman 风格与单向分层架构设计的通用 MCU Keil MDK 裸机工程模板，采用**磁盘按模块细拆、Keil 按架构层 6 组聚合**结构，开箱即集成四大核心组件：

- **[embedded-time](https://github.com/qtf-dev/embedded-time)**：`libs/time`
- **[embedded-ring-buffer](https://github.com/qtf-dev/embedded-ring-buffer)**：`libs/ring_buffer`
- **[embedded-logger](https://github.com/qtf-dev/embedded-logger)**：`libs/logger`
- **[embedded-coro](https://github.com/qtf-dev/embedded-coro)**：`middlewares/coro`

---

## 目录结构

```text
keil-mdk/
├── app/                         # 应用业务层（main.c / app_task.c / app_log.c）
├── components/                  # 硬件与板级层
│   ├── bsp/                     # 板级支持包（inc/ src/）
│   ├── hardware/                # 外挂芯片驱动（inc/ src/）
│   ├── hal/                     # MCU 外设统一抽象层（inc/ src/）
│   └── drivers/                 # 芯片原厂标准外设库与 CMSIS
├── libs/                        # 硬件无关通用基础 C 库（Submodule 引入）
│   ├── time/                    # embedded-time
│   ├── ring_buffer/             # embedded-ring-buffer
│   └── logger/                  # embedded-logger
├── middlewares/                 # 框架与协议栈中间件（Submodule 引入）
│   └── coro/                    # embedded-coro
├── system/                      # 系统时基与临界区移植（sys_port.c/.h）
├── project/
│   └── mdk/
│       └── mcu_template.uvprojx # Keil MDK 工程（C99 + 6 组精简分组）
├── scripts/
│   └── init_submodules.ps1      # 一键拉取四大组件子模块脚本
├── .clang-format
├── .gitattributes
├── .gitignore
├── LICENSE
└── README.md
```

### Keil MDK 6 组精简分组
1. `App`：`app/src/*.c`
2. `Components`：`components/{bsp,hardware,hal}/src/*.c`（文件按 `bsp_`/`hal_` 前缀归类）
3. `Libs`：`libs/*/src/*.c`（`sys_time.c`、`ring_buffer.c`、`log*.c` 等）
4. `Middlewares`：`middlewares/*/src/*.c`（`coro.c`、`co_*.c` 等）
5. `System`：`system/src/*.c` + 启动文件 `.s` + 时钟/中断
6. `Drivers`：`components/drivers/**/*.c`（原厂外设库独立隔离，平时折叠）

---

## 快速使用

1. **拉取四大基础组件**：
   ```powershell
   .\scripts\init_submodules.ps1
   ```
   （如未配置 SSH 密钥，可附加 `-UseHttps` 参数。）
2. **放入目标芯片原厂库与启动文件**：
   - 将原厂 CMSIS、启动文件与标准外设库放入 `components/drivers/`；
   - 打开 `project/mdk/mcu_template.uvprojx`，在 **Options for Target → Device** 切换目标芯片型号，补入原厂库头文件与源码。
3. **完成 3 处板级对接**：
   - `system/src/sys_port.c`：在 1ms 定时器中断调用 `tm_tick_isr()`；
   - `app/src/app_log.c`：将 `app_log_hw_write_async()` 对接串口 / USB / RTT；
   - `app/src/app_task.c`：添加业务协程与周期定时器。
