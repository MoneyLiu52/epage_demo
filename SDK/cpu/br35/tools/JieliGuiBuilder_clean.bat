@echo off
chcp 65001 >nul 2>&1
setlocal enabledelayedexpansion

set "SOURCE_DIR=JieliGuiBuilder_resource"
set "TARGET_DIR=download\watch\JieliGuiBuilder_output"

echo ===================== 清理开始 =====================
echo 正在清空以下目录内的所有内容（保留目录本身）：
echo 1. 源目录：!SOURCE_DIR!
echo 2. 目标目录：!TARGET_DIR!
echo ====================================================
echo 开始执行清理操作...

if exist "!SOURCE_DIR!" (
    echo 正在清空目录内容：!SOURCE_DIR!
    del /q /f /s "!SOURCE_DIR!\*.*" >nul 2>&1
    for /d %%d in ("!SOURCE_DIR!\*") do rmdir /s /q "%%d" >nul 2>&1
    echo ✅ 已清空：!SOURCE_DIR!
) else (
    echo ℹ️ 目录不存在：!SOURCE_DIR!
)

if exist "!TARGET_DIR!" (
    echo 正在清空目录内容：!TARGET_DIR!
    del /q /f /s "!TARGET_DIR!\*.*" >nul 2>&1
    for /d %%d in ("!TARGET_DIR!\*") do rmdir /s /q "%%d" >nul 2>&1
    echo ✅ 已清空：!TARGET_DIR!
) else (
    echo ℹ️ 目录不存在：!TARGET_DIR!
)

echo.
echo ===================== 清理完成 =====================
endlocal