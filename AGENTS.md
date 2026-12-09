# AGENTS.md — AC707 e-badge 工程 AI 协作须知

> 本文件是 AI 在本仓库工作的唯一入口。**每次会话先读完本文件，再改代码。**
> 细节按 [docs/ai/README.md](docs/ai/README.md) 索引查对应域，不要在这里堆实现细节。
> 最后更新：2026-12-09

## 1. 项目定位

| 项 | 值 |
|---|---|
| 芯片 / 平台 | 杰理 AC707N（`SDK/cpu/br35`） |
| 产品形态 | 智能手表 / e-badge 电子工牌，LVGL v8 + jlui UI 框架 |
| 主线应用 | `SDK/apps/watch/` ← 业务改动默认落这里 |
| UI 设计器工程 | `JieliGuiBuilder_project/ebadge/` |
| 构建系统 | `SDK/Makefile` → `SDK/build/genFileList.c` 生成源码清单 |
| 语言 | C（杰理 pi32 RTOS） |

## 2. 编译与产物

**所有 make 必须在 `SDK/` 目录下执行。**

```bat
:: 方式一：脚本（自动把 SDK/tools/utils 加入 PATH）
SDK\.vscode\winmk.bat all

:: 方式二：VSCode 根目录 Ctrl+Shift+B（已绑定默认生成任务）
```

| 项 | 值 |
|---|---|
| 编译目标 | `make all`（见 `SDK/Makefile:207`） |
| 源码清单 | `SDK/build/genFileList.c`（**显式列举**，受 `app_config.h` 宏控制） |
| include 路径 | `SDK/build/include_dir.txt` |
| 中间产物 | `SDK/objs/`（已 gitignore） |
| 清理 | `make clean` 或任务 `clean SDK` |
| 成功判据 | 退出码 0；失败先读**第一条** error |

## 3. 关键目录

| 路径 | 作用 |
|---|---|
| `SDK/apps/watch/app_main.c` | 启动入口；`task_info_table[]` 在 :67 |
| `SDK/apps/watch/include/app_config.h` | 功能总开关（`TCFG_*` / `CONFIG_*`） |
| `SDK/apps/watch/board/br35/board_ac707n_demo/` | 板级配置：引脚、屏、外设、时钟 |
| `SDK/apps/watch/mode/` | 业务模式：bt / music / record / pc / linein… |
| `SDK/apps/watch/ui/jlui_app/` | 产品 UI（jlui 框架，`STYLE_WATCH_PUBLIC_MOLDS`） |
| `SDK/apps/watch/audio/` | 提示音、音量同步、音效场景 |
| `SDK/apps/watch/health_manager/` | 心率/血氧/睡眠/运动等健康业务 |
| `SDK/apps/watch/data_storage/` | 通话记录、短信、通讯录、天气存储 |
| `SDK/cpu/br35/liba/` | 预编译库（**只读**） |
| `SDK/include_lib/` | 对外头文件（**只读**） |
| `SDK/lv_port_pc_vscode/` | PC 模拟器（LVGL + SDL），不开板调 UI |
| `JieliGuiBuilder_project/ebadge/generated/` | UI 设计器生成代码（**禁止手改**） |
| `JieliGuiBuilder_project/ebadge/custom/` | UI 手写逻辑（可改） |

## 4. 铁律（禁区）

1. `JieliGuiBuilder_project/ebadge/generated/` 禁止手改 —— 重新生成会覆盖；逻辑写 `custom/`。
2. 禁止修改 `SDK/cpu/br35/liba/*.a`、`SDK/include_lib/` 下的预编译库与已发布头文件。
3. **新增/删除 `.c` 必须同步 `SDK/build/genFileList.c`**（显式列举，不是 wildcard）；被宏包裹的还要确认宏已开。
4. 中断、音频 DMA 回调、蓝牙回调内只置 flag/post 消息，禁止 printf、延时、阻塞、malloc、LVGL 调用。
5. 栈紧张：禁止在栈上放大数组，音频 buffer 用静态全局。
6. 跨上下文共享变量加 `volatile`。
7. 平台是杰理 RTOS，禁止引入 POSIX / 标准 Linux 写法。
8. 不编造 API / 寄存器 / 宏；不确定先 grep `SDK/include_lib/` 与 `SDK/apps/`，仍不确定就明说。

## 5. 改动后自检

- [ ] 编译通过（`make all` 退出码 0）；无法编译要明确说明未验证
- [ ] 新增源文件已加入 `SDK/build/genFileList.c`
- [ ] 没改 `generated/` 与预编译库
- [ ] 回调里没有重活
- [ ] 修了非显而易见的 bug → 已追加到 `docs/ai/08-pitfalls.md`

## 6. 收尾要求（强制沉淀）

每次完成一个修改：

1. 编译通过，或说明未验证原因
2. 在 [08-pitfalls.md](docs/ai/08-pitfalls.md) 追加一条：现象 / 根因 / 修复 / 文件锚点 / 关键词
3. 结构性变化 → 更新 `docs/ai/01`~`07` 对应篇，并在 [README](docs/ai/README.md) 登记
4. 更新 [status.md](docs/ai/status.md)：本次做了什么、下次从哪继续

## 7. 文档索引

→ [docs/ai/README.md](docs/ai/README.md)

## 8. Git 提交

- commit message 用中文，格式 `<类型>: <说明>`，如 `fix: 修复充电界面电量不刷新`
- 只 add 明确文件，禁止 `git add -A` / `git add .`
