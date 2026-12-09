@echo off
chcp 65001 >nul 2>&1
setlocal enabledelayedexpansion

:: 纯相对路径（以脚本所在目录为基准，无拼接坑）
set "SOURCE_DIR=JieliGuiBuilder_resource"
set "TARGET_DIR=download\watch\JieliGuiBuilder_output"

:: 创建目标目录（不存在则创建）
if not exist "%TARGET_DIR%" (
    mkdir "%TARGET_DIR%"
    echo 已创建目标目录：%TARGET_DIR%
) else (
    echo 检测到目标目录已存在，开始清空内容：%TARGET_DIR%
    del /q /f "%TARGET_DIR%\*.*" >nul 2>&1
    rmdir /q /s "%TARGET_DIR%\*" >nul 2>&1
    echo 目标目录内容已清空
)

:: 遍历源目录下所有层级的文件（/s），仅取文件（/a-d），扁平化复制
set "COPY_COUNT=0"
for /f "delims=" %%f in ('dir /b /s /a-d "%SOURCE_DIR%\*.*" 2^>nul') do (
    :: 复制文件到目标目录（/y 覆盖，不保留原目录结构）
    copy /y "%%f" "%TARGET_DIR%\" >nul 2>&1
    if !errorlevel! equ 0 (
        set /a COPY_COUNT+=1
        echo 已复制：%%f
    ) else (
        echo 复制失败：%%f
    )
)

:: 输出最终结果
if !COPY_COUNT! equ 0 (
    echo 提示：源目录 "%SOURCE_DIR%" 及所有子目录下未找到任何文件！
) else (
    echo 复制完成！共成功复制 !COPY_COUNT! 个文件到：%TARGET_DIR%
)

endlocal