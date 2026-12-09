# 01 架构与运行流程

> 关键词：启动、app_main、task_info_table、app_mode、模式切换、消息、RTOS

## 已确认事实

### 启动入口

- `app_main()` 位于 `SDK/apps/watch/app_main.c`，是应用主入口，负责系统初始化与消息处理。
- 任务表：`task_info_table[]`（`SDK/apps/watch/app_main.c:67`）。
- 模式常量（`app_main.c` 的 `switch` 分支可直接看到）：
  `APP_MODE_IDLE`、`APP_MODE_POWERON`、`APP_MODE_BT`、`APP_MODE_MUSIC`、
  `APP_MODE_FM`、`APP_MODE_RECORD`、`APP_MODE_LINEIN`、`APP_MODE_RTC`、
  `APP_MODE_PC`、`APP_MODE_UPDATE`。
- 模式/消息定义：`SDK/apps/watch/include/app_mode.h`、`app_msg.h`。

### 目录与职责

| 目录 | 职责 |
|---|---|
| `SDK/apps/watch/mode/` | 各业务模式实现（bt / music / record / pc / linein …） |
| `SDK/apps/watch/ui/` | UI：`jlui_app`（产品 UI）+ `jlgpu_demo`（GPU 示例） |
| `SDK/apps/watch/audio/` | 提示音、音量同步、场景切换、jlstream 事件 |
| `SDK/apps/watch/battery/` | 电量、充电、充电仓 |
| `SDK/apps/watch/ble/` | BLE 广播与连接 |
| `SDK/apps/watch/data_storage/` | 通话、短信、通讯录、天气存储 |
| `SDK/apps/watch/health_manager/` | 心率/血氧/睡眠/运动/久坐等 |
| `SDK/apps/watch/board/br35/` | 板级配置与按键配置 |
| `SDK/apps/watch/log_config/` | 各库日志级别配置（含 `lib_jlui_config.c`） |

## 待补充

- TODO: 跨线程消息投递 API 与队列名（`app_main.c` 内检索 `os_taskq_post` / `MSG_FROM_APP`）
- TODO: 模式切换 API 与 enter/exit 回调语义
- TODO: 各 task 的优先级、栈大小（`task_info_table[]`）

## 相关文件

- `SDK/apps/watch/app_main.c`
- `SDK/apps/watch/include/app_mode.h`
- `SDK/apps/watch/include/app_msg.h`
