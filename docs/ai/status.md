# 当前进度（会话交接）

> 每次会话结束更新：做到哪、卡在哪、下一步。只保留最近的有效项，过期的删掉。

## 进行中

- 2026-12-12 | ST77916 已点亮：初始化表对齐屏厂参考、分辨率 360x360、RESET 飞线 PA2、LCDPG 背光极性反转；屏回读 `power_mode 0x9c / pixel_format 0x5`，画面正常 | 下一步：恢复 ADKEY 并查 PB07 误触发、删推屏探针、UI 按 360x360 重排、触摸换脚恢复
- 2026-12-12 | ST77916 屏驱：初始化表按屏厂参考（1.5 寸 truly ST77916）对齐，分辨率改为 360x360；8M 分区 VIRFAT 由 0x654000 缩到 0x5C0000（原值顶满 0x800000，下载工具误判需要 16M） | 下一步：用户重新 make 后跑 download_jlui.bat，确认能烧进去，再看 LCD 日志
- 2026-12-09 | 建立 AI 知识循环：`AGENTS.md` + `.trae/rules` + `docs/ai/` + 根 `.vscode/tasks.json` | 下一步：确认 UI 设计器代码进 SDK 的同步链路

## 待验证

- 设备日志里屏驱是 `gc9309`、触摸是 `AXS5106`，本仓库源码与 188 个静态库均无这两个字符串 —— 烧进设备的固件不是本仓库产物，需确认下载/升级链路
- UI 设计器与资源仍是 320x386（`JieliGuiBuilder_project/ebadge/jlui/project.jlui`、`setup_scr_wallpaper.c`），LCD 改为 360x360 后需按新分辨率重排
- **JieliGuiBuilder 生成代码如何进入 SDK**：`SDK/build/include_dir.txt:163` 与 `SDK/.vscode/c_cpp_properties.json:240` 都引用了 `apps/watch/ui/lvgl_ui_app/watch_320x386_v1/{custom,generated}`，但该目录当前不存在（Glob 验证）
- `SDK/.vscode/winmk.bat:3` 的 `exchange_GuiBuilder_code.bat` 被注释，且仓库内找不到该脚本
- 编译工具链具体路径：`SDK/Makefile` / `SDK/build/Makefile.mk` 中待补充

## 下一步

- 补 01 / 02 / 04 / 05 / 06 域文档（从骨架到事实）
- 补 `tools/precheck.ps1`：genFileList 同步检查 + 构建
