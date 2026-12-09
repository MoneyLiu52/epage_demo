@echo off
setlocal enabledelayedexpansion

set "INPUT_DIR=input"
set "OUTPUT_DIR=output"
set "TOOLS_DIR=tools"

:: 检查输入目录是否存在
if not exist "%INPUT_DIR%" (
    echo 错误: 输入目录不存在: %INPUT_DIR%
    exit /b 1
)

del /Q "output\*.*"
del /Q "all\*.*"

rd /s /q "%OUTPUT_DIR%"

:: 创建输出目录
if not exist "%OUTPUT_DIR%" (
    mkdir "%OUTPUT_DIR%" 2>nul
    echo ? 创建输出目录: %OUTPUT_DIR%
)

:: 检查处理脚本是否存在
if not exist "%TOOLS_DIR%\process_image.bat" (
    echo 错误: 处理脚本未找到: %TOOLS_DIR%\process_image.bat
    exit /b 1
)

echo 搜索 %INPUT_DIR% 目录及其子目录中的PNG和BMP图片文件...
echo.

set "TOTAL_SUCCESS_COUNT=0"
set "TOTAL_ERROR_COUNT=0"
set "TOTAL_FILE_COUNT=0"

echo Processing video files...
if exist "ffmpeg.exe" (
    for %%F in ("input\*.gif" "input\*.mp4" "input\*.avi" "input\*.mov" "input\*.mkv") do (
        if exist "%%F" (
            set /a TOTAL_FILE_COUNT+=1
            echo Processing video: %%~nxF
            
            .\ffmpeg.exe -i "%%F" -c:v mjpeg -q:v 6 -pix_fmt yuv420p -c:a pcm_s16le -ar 16000 -ac 1 -f avi "output\%%~nF.avi" >nul 2>&1
            if !errorlevel! equ 0 (
                echo Video success: %%~nF.avi
                set /a TOTAL_SUCCESS_COUNT+=1
            ) else (
                echo Video failed: %%~nxF
            )
            echo.
        )
    )
) 

:: 切换到tools目录
pushd "%TOOLS_DIR%"

:: 处理根目录中的图片
echo 处理根目录中的图片文件...
for %%F in ("..\%INPUT_DIR%\*.png" "..\%INPUT_DIR%\*.bmp") do (
    if exist "%%F" (
        set /a TOTAL_FILE_COUNT+=1
        echo 处理图片: %%~nxF
        
        for %%N in ("%%~nF") do (
            set "OUTPUT_NAME=%%N.bin"
        )
        set "OUTPUT_PATH=..\%OUTPUT_DIR%\!OUTPUT_NAME!"
        
        call "process_image.bat" "%%F" "!OUTPUT_PATH!"
        
        if !errorlevel! equ 0 (
            echo ? 处理成功: !OUTPUT_NAME!
            set /a TOTAL_SUCCESS_COUNT+=1
        ) else (
            echo ? 处理失败: %%~nxF (退出码: !errorlevel!)
            set /a TOTAL_ERROR_COUNT+=1
        )
        echo.
    )
)

:: 处理子目录中的图片
for /d %%D in ("..\%INPUT_DIR%\*") do (
    if exist "%%D" (
        set "SUBDIR_NAME=%%~nxD"
        echo 处理子目录: !SUBDIR_NAME!
        
        :: 创建对应的输出子目录
        if not exist "..\%OUTPUT_DIR%\!SUBDIR_NAME!" (
            mkdir "..\%OUTPUT_DIR%\!SUBDIR_NAME!" 2>nul
            echo ? 创建输出子目录: !SUBDIR_NAME!
        )

        echo Processing video files...

        for %%F in ("%%D\*.gif" "%%D\*.mp4" "%%D\*.avi" "%%D\*.mov" "%%D\*.mkv") do (
            if exist "%%F" (
                set /a TOTAL_FILE_COUNT+=1
                echo 处理图片: !SUBDIR_NAME!\%%~nxF
                
                set "OUTPUT_PATH=..\%OUTPUT_DIR%\!SUBDIR_NAME!\%%~nF.avi"

                echo "%%F"
                echo "!OUTPUT_PATH!"
                
                ..\ffmpeg.exe -i "%%F" -c:v mjpeg -q:v 1 -pix_fmt yuv420p -c:a pcm_s16le -ar 16000 -ac 1 -f avi "!OUTPUT_PATH!" >nul 2>&1
                if !errorlevel! equ 0 (
                    echo Video success: %%~nF.avi
                    set /a TOTAL_SUCCESS_COUNT+=1
                ) else (
                    echo Video failed: %%~nxF
                )
                echo.
            )
        )
        
        for %%F in ("%%D\*.png" "%%D\*.bmp") do (
            if exist "%%F" (
                set /a TOTAL_FILE_COUNT+=1
                echo 处理图片: !SUBDIR_NAME!\%%~nxF
                
                for %%N in ("%%~nF") do (
                    set "OUTPUT_NAME=%%N.bin"
                )
                set "OUTPUT_PATH=..\%OUTPUT_DIR%\!SUBDIR_NAME!\!OUTPUT_NAME!"
                
                call "process_image.bat" "%%F" "!OUTPUT_PATH!"
                
                if !errorlevel! equ 0 (
                    echo ? 处理成功: !SUBDIR_NAME!\!OUTPUT_NAME!
                    set /a TOTAL_SUCCESS_COUNT+=1
                ) else (
                    echo ? 处理失败: !SUBDIR_NAME!\%%~nxF (退出码: !errorlevel!)
                    set /a TOTAL_ERROR_COUNT+=1
                )
                echo.
            )
        )
    )
)

:: 返回原始目录
popd

echo 批量处理完成！
echo 总成功: !TOTAL_SUCCESS_COUNT!
echo 总文件数: !TOTAL_FILE_COUNT!

echo 拷贝源文件...
xcopy input_keep_ori output /E /I /H


echo.
echo 开始合并和移动文件到all_virfat_res文件夹...

:: 创建all_virfat_res目录
if not exist "all" (
    mkdir "all" 2>nul
    echo ? 创建目录: all
)

:: 1. 遍历output文件夹下的子目录，合并.bin文件
for /d %%D in ("%OUTPUT_DIR%\*") do (
    if exist "%%D" (
        set "SUBDIR_NAME=%%~nxD"
        echo 处理子目录: !SUBDIR_NAME!
        
        :: 切换到子目录
        pushd "%%D"
        
        :: 检查是否存在.bin文件
        set "BIN_FILES="
        set "BIN_COUNT=0"
        
        for %%F in (*) do (
            set /a BIN_COUNT+=1
            if defined BIN_FILES (
                set "BIN_FILES=!BIN_FILES! %%F"
            ) else (
                set "BIN_FILES=%%F"
            )
        )
        
        if !BIN_COUNT! gtr 0 (
            echo 找到 !BIN_COUNT! 个.bin文件，开始合并...
            ..\..\..\..\..\packres.exe -keep-suffix-case !BIN_FILES! -n res -o !SUBDIR_NAME!
            
            if exist "!SUBDIR_NAME!" (
                copy "!SUBDIR_NAME!" "..\..\all\" >nul
                echo ? 合并文件已复制到all_virfat_res: !SUBDIR_NAME!
            ) else (
                echo ? 合并失败: !SUBDIR_NAME!
            )
        ) else (
            echo ? 子目录中没有.bin文件: !SUBDIR_NAME!
        )
        
        :: 返回上级目录
        popd
        echo.
    )
)

:: 2. 遍历output文件夹下的文件，拷贝到all_virfat_res文件夹
echo 拷贝output根目录文件到all_virfat_res...
for %%F in ("%OUTPUT_DIR%\*") do (
    if exist "%%F" (
        copy "%%F" "all\" >nul
        echo ? 已复制: %%~nxF
    )
)

echo.
echo 所有操作完成！

endlocal