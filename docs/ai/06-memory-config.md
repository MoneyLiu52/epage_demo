# 06 内存与配置

> 关键词：内存、分区、section、overlay、RAM、PSRAM、OOM、资源包、ResImageInfo

## 已确认事实

| 路径 | 作用 |
|---|---|
| `SDK/apps/watch/movable/section.txt` | 可搬移段描述（内存布局相关） |
| `SDK/apps/watch/board/br35/app.ld` | 主链接脚本 |
| `SDK/apps/watch/board/br35/app_overlay.ld` | overlay 链接脚本 |
| `SDK/cpu/br35/liba/*.a` | 预编译库（占用代码/数据空间） |
| `SDK/objs/` | 编译中间产物（已 gitignore） |
| `SDK/ResImageInfo.json` | UI 资源清单 |
| `JieliGuiBuilder_project/ebadge/sdk/ResImageInfo.json` | 设计器侧资源清单 |

## 待补充

- TODO: Flash 分区表位置与各分区用途
- TODO: PSRAM 使能与堆配置位置
- TODO: OOM/内存碎片排查方法（`mem_leak_test`、`malloc` 调试开关）
- TODO: 资源包打包脚本与产物路径

## 相关文件

- `SDK/apps/watch/movable/section.txt`
- `SDK/apps/watch/board/br35/app.ld`
