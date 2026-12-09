@echo off
setlocal enabledelayedexpansion

:: 检查参数
if "%~1"=="" (
    echo 用法: process_image.bat ^<输入图片路径^> ^<输出路径^>
    echo 示例: process_image.bat "C:\path\to\image.jpg" "C:\output\result.bin"
    exit /b 1
)

if "%~2"=="" (
    echo 用法: process_image.bat ^<输入图片路径^> ^<输出路径^>
    echo 示例: process_image.bat "C:\path\to\image.jpg" "C:\output\result.bin"
    exit /b 1
)

set "INPUT_IMAGE=%~1"
set "OUTPUT_PATH=%~2"

:: 检查输入文件是否存在
if not exist "%INPUT_IMAGE%" (
    echo 错误: 输入图片路径不存在: %INPUT_IMAGE%
    exit /b 1
)

:: 切换到脚本所在目录
cd /d "%~dp0"

 


:: 步骤1: 清空images目录
if exist "images" (
    rmdir /s /q "images"
)
mkdir "images" 2>nul


:: 步骤2: 复制输入图片到images目录
for %%F in ("%INPUT_IMAGE%") do set "IMAGE_NAME=%%~nxF"
copy "%INPUT_IMAGE%" "images\!IMAGE_NAME!" >nul
if errorlevel 1 (
    echo 错误: 复制图片失败
    exit /b 1
)


:: 步骤3: 运行ResBuilder.exe
if not exist "ResBuilder.exe" (
    echo 错误: ResBuilder.exe未找到在当前目录
    exit /b 1
)

ResBuilder.exe
if errorlevel 1 (
    echo 错误: ResBuilder.exe执行失败
    exit /b 1
)


:: 步骤4: 复制result.bin到输出路径
if not exist "result.bin" (
    echo 错误: result.bin文件未生成
    exit /b 1
)

copy "result.bin" "%OUTPUT_PATH%" >nul
if errorlevel 1 (
    echo 错误: 复制result.bin失败
    exit /b 1
)


echo.

endlocal