SET SCRIPT_PATH=%~dp0
SET PATH=%SCRIPT_PATH%\..\tools\utils;%PATH%
::call "%SCRIPT_PATH%\exchange_GuiBuilder_code.bat"
make "%1" -j %NUMBER_OF_PROCESSORS%
