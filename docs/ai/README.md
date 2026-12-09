# AI 沉淀文档索引

本目录只记录**本项目专属**的知识：与上游 SDK 的差异、改动原因、验证方法、踩坑记录。

## 怎么用

1. 动手前先读根目录 [AGENTS.md](../../AGENTS.md)
2. 按下表找到对应主题，只看需要的那一篇
3. 改完代码按 AGENTS.md 第 6 节回填 `08-pitfalls.md` 与 `status.md`

## 目录

| 文档 | 回答什么问题 | 状态 |
|---|---|---|
| [01-architecture.md](01-architecture.md) | 程序怎么跑起来？任务/模式/消息怎么流转？ | 骨架 |
| [02-board-hardware.md](02-board-hardware.md) | 引脚在哪配？屏/触摸/按键/充电怎么接？ | 骨架 |
| [03-ui-workflow.md](03-ui-workflow.md) | UI 代码哪些能改？设计器代码怎么进 SDK？ | 已写实 |
| [04-audio.md](04-audio.md) | 提示音怎么加？音量怎么同步？ | 骨架 |
| [05-bt-protocol.md](05-bt-protocol.md) | 蓝牙连接与 App 通信协议怎么走？ | 骨架 |
| [06-memory-config.md](06-memory-config.md) | 内存段怎么分？为什么会 OOM？ | 骨架 |
| [07-debug-playbook.md](07-debug-playbook.md) | 编译/烧录/日志/异常怎么查？ | 已写实 |
| [08-pitfalls.md](08-pitfalls.md) | 以前踩过什么坑？怎么修的？ | 持续追加 |
| [status.md](status.md) | 上次做到哪？下一步干什么？ | 持续更新 |

## 维护约定

- **一篇只讲一个域**，单篇不超过 ~200 行；超了就拆
- 每条结论尽量带**文件路径 + 函数/行号 + grep 关键词**
- 不确定的内容标 `TODO:`，不要写"可能/大概"
- 新增文档必须在上表登记
- 只写**已验证**的事实；未验证的写进 `status.md` 的「待验证」
