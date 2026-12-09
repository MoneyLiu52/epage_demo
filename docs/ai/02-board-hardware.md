# 02 板级与硬件配置

> 关键词：引脚、板级、board_ac707n_demo、ADKEY、IOKEY、RDC、充电、电池、LCD、触摸

## 已确认事实

### 板级配置位置

| 路径 | 作用 |
|---|---|
| `SDK/apps/watch/board/br35/board_ac707n_demo/board_ac707n_demo_cfg.h` | AC707N 板级配置（引脚/外设/时钟） |
| `SDK/apps/watch/board/br35/board_ac707n_demo/board_ac707n_demo.c` | 板级初始化实现 |
| `SDK/apps/watch/board/br35/board_ac707n_demo/board_ac707n_demo_global_build_cfg.h` | 全局编译配置 |
| `SDK/apps/watch/board/br35/board_config.h` | 板级选择与公共宏 |
| `SDK/apps/watch/board/br35/sdk_config.c/.h` | SDK 级配置 |
| `SDK/apps/watch/board/br35/app.ld` / `app_overlay.ld` | 链接脚本（内存段/overlay） |

同一目录下还有 `board_ac7074_demo/`、`board_ac707n_csc_demo/`，属其他板型，改动前先确认当前工程实际选中的板级。

### 按键

- `SDK/apps/watch/board/adkey_config.c`（AD 按键）
- `SDK/apps/watch/board/iokey_config.c`（IO 按键）
- `SDK/apps/watch/board/rdeckey_config.c`（旋钮编码器）

### 电池与充电

- `SDK/apps/watch/battery/charge.c`、`charge_device_handle.c`、`charge_store.c`
- `SDK/apps/watch/battery/battery_level.c`、`battery_offset.c`

## 待补充

- TODO: 屏幕型号与 LCD 驱动配置项位置
- TODO: 触摸 IC 与坐标映射配置
- TODO: 充电 IC 型号与电流配置
- TODO: 低功耗/休眠相关配置与唤醒源

## 相关文件

- `SDK/apps/watch/board/br35/`
- `SDK/apps/watch/battery/`
