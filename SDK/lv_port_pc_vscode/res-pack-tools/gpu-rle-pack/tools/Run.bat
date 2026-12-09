@echo off
pushd "%~dp0"
ResBuilder.exe
if not exist output md output
copy result.bin  	..\output\ui.res
copy result.str	 ..\output\ui.str
copy result_pic_index.h	 ..\output\usr_pic_index.h
copy result_str_index.h 	..\output\usr_str_index.h

echo run bat end !!!


popd