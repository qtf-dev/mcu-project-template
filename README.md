# MCU 嵌入式标准工程模板仓库 (`mcu-project-template`)

统一的 MCU 嵌入式工程模板集合仓库，按不同工具链与构建系统分别维护独立、自包含的标准工程模板，全部遵循 ISO C99、Allman 风格、单向分层目录与四大基础组件（`embedded-time`、`embedded-ring-buffer`、`embedded-logger`、`embedded-coro`）集成规范。

---

## 可用模板清单

| 模板目录 | 工具链 / 构建系统 | 状态 | 说明 |
| :--- | :--- | :---: | :--- |
| [`templates/keil-mdk/`](templates/keil-mdk/README.md) | Keil MDK (ARMCC v5 / AC6) | **已就绪** | 裸机标准分层 + Keil 6 组精简分组 + 一键 Submodule 脚本 |
| `templates/cmake-gcc/` | CMake + `arm-none-eabi-gcc` | 规划中 | 跨平台命令行/VS Code 构建模板 |
| `templates/freertos-mdk/` | Keil MDK + FreeRTOS | 规划中 | RTOS 并发锁与多任务接入模板 |

---

## 仓库目录结构

```text
mcu-project-template/
├── templates/
│   └── keil-mdk/                # Keil MDK 裸机标准工程模板（完整自包含）
│       ├── app/                 # 应用业务层（main / app_task / app_log）
│       ├── components/          # 硬件相关层（bsp / hardware / hal / drivers）
│       ├── libs/                # 通用基础 C 库（time / ring_buffer / logger）
│       ├── middlewares/         # 框架与协议栈（coro）
│       ├── system/              # 系统时基与中断移植（sys_port）
│       ├── project/mdk/         # Keil MDK 工程（C99 + 6 组精简分组）
│       └── scripts/             # PC 端工程辅助脚本（init_submodules.ps1）
├── scripts/
│   └── new_project.ps1          # 一键从指定模板派生新工程（支持自动改名与拉取子模块）
├── .clang-format
├── .gitattributes
├── .gitignore
├── LICENSE
└── README.md
```

---

## 快速创建新工程

### 方式一：使用一键派生脚本（推荐）
```powershell
git clone git@github.com:qtf-dev/mcu-project-template.git
cd mcu-project-template

# 从 keil-mdk 模板创建名为 my_board 的新工程并自动挂载四大组件
.\scripts\new_project.ps1 -Template keil-mdk -Name my_board -Dest D:\My_Projects -InitSubmodules
```

### 方式二：手动复制单个模板目录
直接复制 `templates/keil-mdk/` 到新目录，进入后运行 `.\scripts\init_submodules.ps1` 即可。各模板的详细配置步骤请查看对应子目录下的 `README.md`。
