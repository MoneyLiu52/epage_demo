# 08 踩坑记录

> 每次修完 bug 追加一条。**关键词字段必填**——它是以后能不能搜到这条记录的关键。
> 只写已验证的事实；未验证的写进 `status.md`，不要在这里写"可能"。

## 模板

```markdown
### <一句话标题>
- 日期：YYYY-MM-DD
- 现象：
- 根因：
- 修复：<改了什么，文件:行>
- 影响面：<还会影响哪些功能，回归哪些点>
- 关键词：<中文/英文/函数名/报错原文，空格分隔>
```

---

## 已有记录

### 根工程按 Ctrl+Shift+B 没有编译任务
- 日期：2026-12-09
- 现象：在工程根目录按 Ctrl+Shift+B 无默认生成任务；`SDK/.vscode/tasks.json` 只在直接打开 SDK 时生效。
- 根因：VSCode 只加载工作区根目录的 `.vscode/tasks.json`，嵌套目录的 tasks 不会自动加载。
- 修复：新增根 `.vscode/tasks.json`，`options.cwd` 指向 `${workspaceFolder}/SDK`，调用 `.vscode/winmk.bat all`。
- 影响面：仅构建入口，不影响固件逻辑。
- 关键词：Ctrl+Shift+B tasks.json cwd winmk make 根目录

### 新增 .c 不加入 genFileList.c 就不会被编译
- 日期：2026-12-09
- 现象：新增源文件后功能不生效，或链接期报 `undefined reference`。
- 根因：`SDK/build/genFileList.c` 是**显式列举**源码清单（受 `app_config.h` 宏控制），不是 wildcard 扫描。
- 修复：在 `SDK/build/genFileList.c` 的 `c_SRC_FILES +=` 列表中加入该 `.c`；被 `#if` 包裹的同时打开对应宏。
- 影响面：所有新增/删除/改名源文件的场景。
- 关键词：genFileList c_SRC_FILES 新增文件 undefined reference 编译 collect

### 改了 UI 代码但设备界面无变化（待复现确认）
- 日期：2026-12-09
- 现象：在设计器工程改界面后，设备端仍显示旧画面。
- 根因：待确认。已发现两条可疑线索：`SDK/.vscode/winmk.bat:3` 的 `exchange_GuiBuilder_code.bat` 被注释；`SDK/build/include_dir.txt:163` 引用的 `apps/watch/ui/lvgl_ui_app/watch_320x386_v1/` 目录不存在。
- 修复：待确认同步方式后补全。
- 影响面：所有 UI 改动。
- 关键词：UI 不生效 generated custom lvgl_ui_app exchange_GuiBuilder JieLiGuiBuilder 同步

### 从工程根目录打开时宏分支不灰显
- 日期：2026-12-09
- 现象：`SDK/cpu/br35/tools/download.c` 里的 `#ifdef __SHELL__`、`#if TCFG_TONE_EN_ENABLE` 等分支全部是黑色，看不出哪支生效；直接打开 `SDK` 目录则灰显正常。
- 根因：C/C++ 扩展只读**工作区根目录**的 `.vscode/c_cpp_properties.json`，SDK 子目录里的配置会被忽略；且那份配置里的 `${workspaceFolder}/...` 假定工作区根就是 `SDK`。
- 修复：在根 `.vscode/c_cpp_properties.json` 生成一份，把所有 `${workspaceFolder}/` 替换为 `${workspaceFolder}/SDK/`；根 `.vscode/settings.json` 加 `"C_Cpp.dimInactiveRegions": true`。
- 影响面：仅编辑器 IntelliSense 与灰显，不影响编译结果。
- 关键词：灰显 宏 高亮 IntelliSense c_cpp_properties workspaceFolder download.c dimInactiveRegions
