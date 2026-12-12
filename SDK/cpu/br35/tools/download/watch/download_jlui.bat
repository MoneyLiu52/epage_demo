@echo off

@echo ********************************************************************************
@echo 			SDK BR35			
@echo ********************************************************************************
@echo %date%

cd %~dp0

mkdir ui_upgrade
mkdir sleepaid
mkdir fat2_dir
mkdir ui_res

copy ..\..\script.ver .
copy ..\..\uboot.boot .
copy ..\..\ota.bin .
copy ..\..\cfg_tool.bin .
copy ..\..\app.bin .
copy ..\..\br35loader.bin .
copy ..\..\isd_config.ini .
copy ..\..\p11_code.bin .
copy ..\..\stream.bin .
copy ..\..\user_api.bin .
copy ..\..\flash_params_v2.bin .
copy ..\..\flash_params_v3.bin .
copy ..\..\json.txt .

copy ..\..\ui_resource\*.*   .

copy ..\..\ui_upgrade\*.*   .\ui_upgrade\

copy ..\..\sleepaid\*.*   .\sleepaid\
copy ..\..\fat2_dir\*.*	.\fat2_dir\
..\..\json_to_res.exe json.txt

@REM 烧录密钥路径
set KEY_FILE_PATH=D:\lwx_project\baji\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\download\watch\use.key
set KEY_FILE=-key %KEY_FILE_PATH%

if %PROJ_DOWNLOAD_PATH%A==A set PROJ_DOWNLOAD_PATH=..\..\..\..\..\..\output
copy %PROJ_DOWNLOAD_PATH%\*.bin .
if exist %PROJ_DOWNLOAD_PATH%\tone_en.cfg copy %PROJ_DOWNLOAD_PATH%\tone_en.cfg .
if exist %PROJ_DOWNLOAD_PATH%\tone_zh.cfg copy %PROJ_DOWNLOAD_PATH%\tone_zh.cfg .

if %TONE_EN_ENABLE%A==1A (
    if not exist tone_en.cfg copy ..\..\tone_en.cfg tone_en.cfg
    set TONE_FILES=tone_en.cfg
)
if %TONE_ZH_ENABLE%A==1A (
    if not exist tone_zh.cfg copy ..\..\tone_zh.cfg tone_zh.cfg
    set TONE_FILES=%TONE_FILES% tone_zh.cfg
)
echo %TONE_FILES%

set FORMAT_ALL_ENABLE=1
if %FORMAT_VM_ENABLE%A==1A set FORMAT=-format vm
if %FORMAT_ALL_ENABLE%A==1A set FORMAT=-format all


..\..\md5sum.exe app.bin md5.bin

..\..\packres.exe -keep-suffix-case JL.sty JL.res JL.str JL.tab -n JL -o JL
::..\..\packres.exe -keep-suffix-case sidebar.sty sidebar.res sidebar.str sidebar.tab -n sidebar -o sidebar
..\..\packres.exe -keep-suffix-case F_UNIC.PIX F_ASCII.PIX -n font -o font
..\..\packres.exe -keep-suffix-case watch.sty watch.res watch.str watch.json watch.view -n res -o watch
..\..\packres.exe -keep-suffix-case watch1.sty watch1.res watch1.str watch1.json watch1.view -n res -o watch1
..\..\packres.exe -keep-suffix-case watch2.sty watch2.res watch2.str watch2.json watch2.view -n res -o watch2
..\..\packres.exe -keep-suffix-case watch3.sty watch3.res watch3.str watch3.json watch3.view -n res -o watch3
..\..\packres.exe -keep-suffix-case ui.res -n res -o res

:: copy /B res mode.bin

:: copy JieliGuiBuilder files ++++++
cd JieliGuiBuilder_output
for %%F in (*) do (
    set /a SRC_FILE_CNT+=1
    if defined SRC_FILES (
        set "SRC_FILES=!SRC_FILES! %%F"
    ) else (
        set "SRC_FILES=%%F"
    )
)
if !SRC_FILES! gtr 0 (
    echo found !SRC_FILES!
    echo !SRC_FILES!
)
for %%F in (%SRC_FILES%) do (
    copy "%%F" "..\%%F"
)

cd ..
..\..\packres.exe -keep-suffix-case !SRC_FILES! -n lv_res -o lv_res
:: copy JieliGuiBuilder files ------
::新增：mode.bin改为lv_res归档(GuiBuilder资源迁移MODE分区)，并下移至此(lv_res归档在上方刚生成，原位置在其生成之前)
::新增：LV_RES_IN_MODE_PARTITION由download.c按board_ac707n_demo_cfg.h:105宏烘焙为环境变量(call子bat继承)
::新增：1=lv_res归档MODE分区方案；0/未定义=回退原res归档(原L70语义迁入else分支)
if %LV_RES_IN_MODE_ENABLE%A==1A (
    copy /B lv_res mode.bin
)
@REM if "%LV_RES_IN_MODE_ENABLE%"=="1" (
@REM     copy /B lv_res mode.bin
@REM ) else (
@REM     copy /B res mode.bin
@REM )

:: GOTO BIN_PACK
@REM copy BIN_FILES ++++++
cd respack
call batch_process_images.bat
cd ..\
cd respack\all
for %%F in (*) do (
    set /a BIN_COUNT+=1
    if defined BIN_FILES (
        set "BIN_FILES=!BIN_FILES! %%F"
    ) else (
        set "BIN_FILES=%%F"
    )
)
if !BIN_COUNT! gtr 0 (
    echo find !BIN_COUNT! .bin...
    echo !BIN_FILES!
) 
for %%f in (%BIN_FILES%) do (
    copy "%%f" "..\..\%%f" >nul
)
cd ..\..\
@REM copy BIN_FILES -----


:BIN_PACK

::..\..\fat_comm.exe -pad-backup2 -force-align-fat -out watch.bin -image-size 8 -filelist lv_res !BIN_FILES!  -remove-empty -remove-bpb -mark-bad-after 0x7D8000  -address 0
::新增：watch.bin打包filelist按LV_RES_IN_MODE_PARTITION双态：1=lv_res已迁mode.bin(MODE分区)，watch.bin仅含BIN_FILES；0/未定义=回退原形态lv_res并入watch.bin(见上方注释行)
if %LV_RES_IN_MODE_ENABLE%A==1A (
    ..\..\fat_comm.exe -pad-backup2 -force-align-fat -out watch.bin -image-size 8 -filelist !BIN_FILES! -remove-empty -remove-bpb -mark-bad-after 0x614000  -address 0
) else (
    ..\..\fat_comm.exe -pad-backup2 -force-align-fat -out watch.bin -image-size 8 -filelist lv_res !BIN_FILES!  -remove-empty -remove-bpb -mark-bad-after 0x7D8000  -address 0
)


:: delete SRC_FILES ++++++
for %%F in (%SRC_FILES%) do (
    if exist "%%F" del "%%F"
)
:: delete SRC_FILES ------

@REM del BIN_FILES ++++++
for %%f in (%BIN_FILES%) do (
    if exist ".\%%f" del ".\%%f"
)
@REM del BIN_FILES -----

if %EXT_FLASH_ENABLE%A==1A (
    ..\..\fat_comm.exe -pad-backup2 -force-align-fat -out ex_res.bin -image-size 16 -filelist watch1 -remove-empty -remove-bpb -mark-bad-after 0x1000000  -address 0
    ..\..\packres.exe -n res -o res.bin ex_res.bin 0 mode.bin 0xa58000 -normal
    set EX_FLASH_CMD=-ex_flash res.bin
)
if %NAND_FLASH_ENABLE%A==1A (
	COPY JL .\ui_res\JL
	COPY font .\ui_res\font
	COPY watch .\ui_res\watch
	REM ..\..\fat_comm.exe -pad-backup2 -force-align-fat -out ex_res.bin -image-size 32 -filelist JL font watch watch1 -remove-empty -remove-bpb -mark-bad-after 0x1000000  -address 0
	..\..\fat_image_tool.exe --size 32M --sectors-per-cluster 0x40 --lfn true --n-root 512 --volume-name FAT2_IMG --output ex_res.bin --fat-dir ui_res
	..\..\fat_image_tool.exe --size 90M --sectors-per-cluster 0x40 --lfn true --n-root 512 --volume-name FAT2_IMG --output jl_fat2.bin --fat-dir fat2_dir
	set NANDFLASh_CFG= -gen2 -output-nandflash-fw jl_isd.fw -output-nandflash-ufw update.ufw
)

set CHIP_CMD=-tonorflash -dev br35 -boot 0x102600 -div8 -wait 300 -uboot uboot.boot -app app.bin
set RES_FILE_CMD=-res sleepaid ui_upgrade cfg_tool.bin p11_code.bin stream.bin config.dat
set OUTPUT_CMD=-output-fw jl_isd.fw -output-ufw update.ufw
set FLASH_CMD=-flash-params flash_params_v3.bin




..\..\isd_download.exe %CHIP_CMD% -tone %TONE_FILES% %RES_FILE_CMD% %KEY_FILE% -ex_api_bin user_api.bin %EX_FLASH_CMD% %FLASH_CMD% %OUTPUT_CMD% %NANDFLASh_CFG% %FORMAT%

..\..\isd_download.exe isd_config.ini -package-only -dev br35 %KEY_FILE% -output-fw jl_ini.fw



@REM del respack duplicates ++++++
:: cleanup respack\all (duplicates of BIN_FILES, already packed into watch.bin)
if exist respack\all\*.* del /Q respack\all\*.*
:: cleanup respack\output (intermediate source .bin/.avi, already merged into respack\all)
if exist respack\output rmdir /S /Q respack\output
@REM del respack duplicates -----

@rem 删锟斤拷锟斤拷时锟侥硷拷
if exist *.mp3 del *.mp3 
if exist *.PIX del *.PIX
if exist *.TAB del *.TAB
@REM if exist *.res del *.res
if exist *.sty del *.sty
if exist *.str del *.str
if exist *.anim del *.anim
if exist *.view del *.view
if exist *.json del *.json



copy update.ufw %PROJ_DOWNLOAD_PATH%\update.ufw
copy jl_isd.bin %PROJ_DOWNLOAD_PATH%\jl_isd.bin
copy jl_isd.fw %PROJ_DOWNLOAD_PATH%\jl_isd.fw


@rem 锟斤拷锟斤拷锟斤拷锟斤拷说锟斤拷
@rem -format vm        //锟斤拷锟斤拷VM 锟斤拷锟斤拷
@rem -format cfg       //锟斤拷锟斤拷BT CFG 锟斤拷锟斤拷
@rem -format 0x3f0-2   //锟斤拷示锟接碉拷 0x3f0 锟斤拷 sector 锟斤拷始锟斤拷锟斤拷锟斤拷锟斤拷 2 锟斤拷 sector(锟斤拷一锟斤拷锟斤拷锟斤拷为16锟斤拷锟狡伙拷10锟斤拷锟狡讹拷锟缴ｏ拷锟节讹拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷10锟斤拷锟斤拷)

ping /n 2 127.1>null
IF EXIST null del null
::pause
