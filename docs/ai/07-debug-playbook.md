# 07 调试手册

> 关键词：编译、make、genFileList、串口、日志、log_info、异常、烧录

## 1. 编译验证（改完必做）

```bat
:: 在 SDK 目录下
.vscode\winmk.bat all
:: 或根目录 VSCode：Ctrl+Shift+B
```

- 成功判据：退出码 0。
- 失败先读**第一条 error**，不要从末尾 warnings 猜。
- 只改了一个 `.c` 也建议完整编译一次，避免链接期才发现问题。

## 2. 常见编译问题

| 现象 | 处理 |
|---|---|
| `make` 不是内部或外部命令 | 用 `winmk.bat`，它会把 `SDK/tools/utils` 加入 PATH |
| 新增文件后 `undefined reference` | 检查 `SDK/build/genFileList.c` 是否已加入该 `.c`，以及包裹宏是否已打开 |
| 改了 UI 代码但设备无变化 | 生成代码可能没同步进 SDK，见 `03-ui-workflow.md` |
| `No such file or directory` 指向 `lvgl_ui_app/watch_320x386_v1/...` | 该目录当前不存在（见 `status.md` 待验证项） |

## 3. 日志

- 代码里使用 `log_info()` 等宏（示例见 `SDK/apps/watch/app_main.c`）。
- 各库日志级别在 `SDK/apps/watch/log_config/` 配置，例如 `lib_jlui_config.c`。
- 定位阶段优先加**少量、带唯一前缀**的日志，验证后删除或降级。

## 4. 排查顺序

1. 先确认复现路径（哪个界面 / 哪个按键 / 哪个模式）
2. 判断是应用层还是 SDK 层（日志里有没有 `apps/watch` 的输出）
3. 再定位到具体文件与函数

## 待补充

- TODO: 调试串口配置（引脚、波特率）与烧录工具位置
- TODO: 异常地址定位脚本与 map 文件用法

## 相关文件

- `SDK/.vscode/winmk.bat`
- `SDK/build/genFileList.c`
- `SDK/apps/watch/log_config/`
