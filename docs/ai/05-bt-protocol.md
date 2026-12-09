# 05 蓝牙与通信协议

> 关键词：BLE、蓝牙、广播、RCSP、App、通话、短信、通讯录、天气

## 已确认事实

| 路径 | 作用 |
|---|---|
| `SDK/apps/watch/ble/bt_ble.c` | BLE 主逻辑 |
| `SDK/apps/watch/ble/ble_adv.c` | BLE 广播 |
| `SDK/apps/watch/mode/bt/` | 蓝牙模式业务 |
| `SDK/apps/watch/call/call_common.c` | 通话公共逻辑 |
| `SDK/apps/watch/data_storage/data_rcsp_interface.c` | RCSP 协议适配（与 App 的数据通道） |
| `SDK/apps/watch/data_storage/data_message_storage.c` | 消息/短信存储 |
| `SDK/apps/watch/data_storage/data_phonebook_storage.c` | 通讯录存储 |
| `SDK/apps/watch/data_storage/data_call_log_storage.c` | 通话记录存储 |
| `SDK/apps/watch/data_storage/data_weather_storage.c` | 天气数据存储 |

## 待补充

- TODO: App 端通信协议文档位置（`doc/` 下未确认）
- TODO: 配对/绑定流程与密钥存储
- TODO: RCSP 命令号与业务对应关系

## 相关文件

- `SDK/apps/watch/ble/`
- `SDK/apps/watch/call/`
- `SDK/apps/watch/data_storage/`
