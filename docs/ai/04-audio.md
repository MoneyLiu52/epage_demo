# 04 音频链路

> 关键词：提示音、tone、音量、jlstream、音效、麦克风、CVP、KWS

## 已确认事实

| 路径 | 作用 |
|---|---|
| `SDK/apps/watch/audio/tone_table.c` | 提示音表（新增提示音的入口） |
| `SDK/apps/watch/audio/vol_sync.c` | 音量同步 |
| `SDK/apps/watch/audio/scene_switch.c` | 音效场景切换 |
| `SDK/apps/watch/audio/jlstream_event_handler.c` | jlstream 音频流事件处理 |
| `SDK/apps/watch/audio/mix_record_api.c` | 混音/录音接口 |
| `SDK/audio/` | SDK 通用音频：`CVP/`、`effect/`、`common/`、`jl_kws/`、`smart_voice/` |

## 待补充

- TODO: 新增一条提示音的完整步骤（资源放哪、tone_table 怎么登记、触发 API）
- TODO: 音量等级与蓝牙绝对音量同步的实现位置
- TODO: 麦克风/降噪默认参数在哪配置

## 相关文件

- `SDK/apps/watch/audio/`
- `SDK/audio/`
