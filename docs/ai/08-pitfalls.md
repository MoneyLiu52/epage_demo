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

### 屏只亮背光、无图像
- 日期：2026-12-12
- 现象：开机只有背光；串口打印 `Only one lcd device gc9309 is selected by default`，随后 `power_mode : 0x0`、`pixel_format : 0x0`，稍后 `ASSERT-FAILD: 0 play_tone_file err`（`res/stream.bin` 打不开）。
- 根因：设备固件里注册的屏驱是 `gc9309`（本仓库源码 + 188 个静态库中都不存在），与板级配置的 `st77916` 不符，屏收到错误初始化序列；另原初始化参数与屏厂参考（1.5 寸 truly ST77916，360x360）差异较大（缺 `0x73 F0`、`B3/B9/BE/BF/CC/CD/CE`，`B0~B8/C1/C2/C4/C5/D0~D2`、gamma、page2 `60~D9` 数值均不同）。
- 修复：SDK 与 loader 两份 ST77916 初始化表按屏厂参考对齐（`SDK/cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_st77916_320x385.c:64`、`loader/update_ui/cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_st77916_320x386.c:53`）；分辨率按实物改为 360x360（`SDK/apps/watch/include/ui/lcd/lcd_conf.h:18`、loader 屏驱 `SCR_W/SCR_H`）。
- 影响面：所有 ST77916 板型；UI 设计器与资源仍为 320x386，需按 360x360 重排；提示音资源缺失问题未修。
- 关键词：只亮背光 黑屏 屏驱不匹配 gc9309 st77916 lcd_conf 360x360 初始化序列 power_mode pixel_format play_tone_file


### 推送 GitHub/Gitee 被拒：单文件超 100MB
- 日期：2026-12-11
- 现象：`git push` 报 `remote: ... size: 161.580MB, exceeds quota 100MB` / `remote: error: File ... is 161.80 MB; this exceeds GitHub's file size limit of 100.00 MB`，推送前钩子拒绝。
- 根因：`SDK/cpu/br35/tools/tools.zip`（161.8MB，首次提交 `42accbb` 引入）超出两家平台 100MB 单文件硬限制；只删除工作区文件无效，对象仍留在历史里。
- 修复：`.gitignore` 增加 `SDK/cpu/br35/tools/tools.zip`；`git rm --cached` 后提交；`git filter-branch --index-filter "git rm -r --cached --ignore-unmatch SDK/cpu/br35/tools/tools.zip" -- --all` 重写全部历史；再 `git for-each-ref refs/original` 逐条删除 + `git reflog expire --expire=now --all` + `git gc --prune=now`（`.git` 1024MB → 318MB）。
- 影响面：重写后所有提交 hash 变化；仓库内仍有 3 个 83.6MB 的 `ffmpeg.exe`，未超限但会触发大文件警告，后续如需瘦身可转 LFS。
- 关键词：git push 100MB pre-receive hook declined exceeds quota filter-branch tools.zip ffmpeg.exe LFS 大文件

### LCD 只亮背光 / 背光一亮就灭：LCDPG 背光极性与 SDK 默认相反
- 日期：2026-12-12
- 现象：屏初始化已成功（日志 `power_mode : 0x9c`、`pixel_format : 0x5`），但只有背光没画面，或开机背光一亮就灭；用 `lcd_clear()` 直刷红色能显示。
- 根因：`IO_LCD_PG` 是开漏电源门控（只能拉低/高阻，不能主动输出高）。本板背光使能**高有效**（高阻+外部上拉=亮，拉低=灭），与 SDK 默认的低有效相反；亮度 PWM 又按“低电平占空比”算，越调越暗。
- 修复：`lcd_drive.c` 反转极性——`lcd_bl_ctrl` 开=1/关=0；`lcd_mcpwm_init` 初始 duty=0；亮度 `duty = 10000 - percent*100`，percent=0 时 duty=10000；`lcd_drv_init` 预放开 `power_gate_open_drain_output(IO_LCD_PG, 1)`。
- 影响面：所有走 LCDPG 背光的板型；息屏（percent=0→duty 10000）路径需一并确认。
- 关键词：背光 极性反 只亮背光 LCDPG IO_LCD_PG 开漏 power_gate_open_drain_output duty percent 高有效

### LCD RESET 接在 MT_PG 电源门控上时不能用 gpio_set_mode
- 日期：2026-12-12
- 现象：屏完全无响应（读回全 0xff），只亮背光；MT_PG 实测 0.7V（既非有效低也非有效高）。
- 根因：`IO_MT_PG` 是开漏电源门控伪 IO，`lcd_reset()` 用普通 GPIO 接口无效；开漏“释放”只是高阻，板上无上拉时 RESET 停在不确定电平，屏一直在复位/不定态。
- 修复：硬件把 LCD RESET 从 MT_PG 断开、飞线到普通 GPIO（本例 PA2），`TCFG_LCD_PIN_RESET = IO_PORTA_02`（`sdk_config.h:212`），走 `lcd_reset()` 推挽复位分支。
- 影响面：用 PG 伪 IO 做外设复位的板型；开漏输出必须确认外部上拉。
- 关键词：IO_MT_PG power_gate 复位 0.7v 开漏 lcd_reset gpio_set_mode PA2 RESET
