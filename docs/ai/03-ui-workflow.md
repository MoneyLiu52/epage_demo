# 03 UI 工作流

> 关键词：LVGL、jlui、JieLiGuiBuilder、generated、custom、lvgl_ui_app、lv_port_pc_vscode、模拟器

## 结论先行

本工程有**两套 UI 资产**，改之前必须先确认目标页面属于哪一套，否则改了不生效：

| 资产 | 位置 | 说明 |
|---|---|---|
| A. 产品 UI（jlui 框架） | `SDK/apps/watch/ui/jlui_app/` | 实际参与产品运行；`STYLE_WATCH_PUBLIC_MOLDS/` 下是 `ui_action_*.c` 页面逻辑 |
| B. LVGL 设计器工程 | `JieliGuiBuilder_project/ebadge/` | 图形化设计的源工程：`generated/`（生成物）+ `custom/`（手写逻辑） |

- `SDK/apps/watch/ui/jlui_app/` 下还有：`ui_dial_manage.c`（表盘）、`ui_screen_saver.c`（息屏）、`ui_sys_param_api.c`、`watch_syscfg_manage.c`、`ui_app_msg_watch_style.c`。
- 另一套 `STYLE_CSC_PUBLIC_MOLDS/` 是 CSC 风格的页面集合，与本产品的 WATCH 风格并存。

## 设计器代码的落位（重要，当前链路未打通）

配置里已经为新生成的 LVGL UI 预留了目录：

- `SDK/build/include_dir.txt:163-171`：`-Iapps/watch/ui/lvgl_ui_app/watch_320x386_v1/{custom,generated,generated/gui_fonts,...}`
- `SDK/.vscode/c_cpp_properties.json:240-248`：同样的 include 列表
- `SDK/AC707N.cbp:264-272`：Code::Blocks 工程也引用了同样的目录

**但 `SDK/apps/watch/ui/lvgl_ui_app/` 目录当前不存在**（已用 Glob 验证）。也就是说：

1. 设计器生成代码 → 需要复制到 `SDK/apps/watch/ui/lvgl_ui_app/watch_320x386_v1/{custom,generated}/` 才能参与编译；
2. 复制后还必须确认 `SDK/build/genFileList.c` 里有对应的 `c_SRC_FILES` 条目（该文件是显式列举，不是 wildcard）；
3. `SDK/.vscode/winmk.bat:3` 的 `exchange_GuiBuilder_code.bat` 被注释，且仓库内找不到该脚本；
4. `JieliGuiBuilder_project/ebadge/sdk/copy_ui_res.bat` 里写死了 `sdk/cpu/wl83/...` 路径，与本工程 `cpu/br35` 不符，**疑似从其他方案复制而来，不要直接双击使用**。

以上 2/3/4 待与设计器实际使用流程核对后补全，见 `status.md`。

## 模拟器

`JieliGuiBuilder_project/ebadge/lvgl-simulator/` 提供 PC 端模拟器（`buildExe.bat`、`runExe.bat`、`CMakeLists*.txt`），以及 `SDK/lv_port_pc_vscode/`（LVGL + SDL）。不开板调界面优先用模拟器。

## 规则

1. `JieliGuiBuilder_project/ebadge/generated/` **禁止手改**，重新生成会覆盖；业务逻辑写 `custom/`。
2. 新增页面：先在设计器里加控件并生成 → 再在 `custom/` 绑定事件与数据。
3. 改了 UI 后必须确认生成代码已同步进 SDK，且 `genFileList.c` 收录。
4. 不确定页面属于 A 还是 B 时，先在 `SDK/apps/watch/ui/jlui_app/` 搜索页面名。

## 相关文件

- `SDK/apps/watch/ui/jlui_app/`
- `JieliGuiBuilder_project/ebadge/generated/`、`custom/`
- `SDK/build/include_dir.txt`
- `SDK/build/genFileList.c`
