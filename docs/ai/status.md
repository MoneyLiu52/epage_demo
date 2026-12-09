# 当前进度（会话交接）

> 每次会话结束更新：做到哪、卡在哪、下一步。只保留最近的有效项，过期的删掉。

## 进行中

- 2026-12-09 | 建立 AI 知识循环：`AGENTS.md` + `.trae/rules` + `docs/ai/` + 根 `.vscode/tasks.json` | 下一步：确认 UI 设计器代码进 SDK 的同步链路

## 待验证

- **JieliGuiBuilder 生成代码如何进入 SDK**：`SDK/build/include_dir.txt:163` 与 `SDK/.vscode/c_cpp_properties.json:240` 都引用了 `apps/watch/ui/lvgl_ui_app/watch_320x386_v1/{custom,generated}`，但该目录当前不存在（Glob 验证）
- `SDK/.vscode/winmk.bat:3` 的 `exchange_GuiBuilder_code.bat` 被注释，且仓库内找不到该脚本
- 编译工具链具体路径：`SDK/Makefile` / `SDK/build/Makefile.mk` 中待补充

## 下一步

- 补 01 / 02 / 04 / 05 / 06 域文档（从骨架到事实）
- 补 `tools/precheck.ps1`：genFileList 同步检查 + 构建
