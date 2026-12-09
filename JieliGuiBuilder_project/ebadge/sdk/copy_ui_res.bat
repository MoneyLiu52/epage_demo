chcp 65001

@echo off

:: 定义源目录
set "sourceDir_flash=.\ui_res\flash"
set "sourceDir_sd=.\ui_res\sd"

:: 定义目标目录
set "targetDir=.\..\..\..\sdk\cpu\wl83\tools\dvr_ly_ui_res\"

:: 检查源目录是否存在
if not exist "%sourceDir_flash%\" (
    echo 源目录不存在：%sourceDir_flash%
    exit /b 1
)

:: 创建目标目录
if not exist "%targetDir%\" (
    mkdir "%targetDir%"
) else (
	del /q "%targetDir%\*.*"
)
if exist "%sourceDir_flash%\" (
:: 复制源目录中的所有文件到目标目录，并强制覆盖同名文件
	echo 正在将所有文件复制到目标目录...
	for /r "%sourceDir_flash%" %%F in (*) do (
		copy /y "%%F" "%targetDir%\"
		)
	)
)
if exist "%sourceDir_sd%\" (
	echo 检测到sd资源，请将 ui_prj\dvr_ly_800x480\sdk\ui_res\sd 文件夹下的ui资源复制到sd卡对应目录中
)
call add_pre_suffixes.bat ".\..\..\..\sdk\apps\wifi_camera\lvgl_v8_ui_app\style_LY"
exit /b 0
