@echo off

call tools\Run.bat 

pushd "%~dp0"

copy output\usr_pic_index.h  ..\..\ui\usr_pic_index.h

copy output\usr_pic_index.c  ..\..\ui\usr_pic_index.c

copy output\ui.res   ..\..\..\cpu\br35\tools\download\watch\ui.res


pause