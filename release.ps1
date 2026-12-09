$currentTime = Get-Date -Format "yyyy.MM.dd-HH.mm"

git checkout project

cd SDK
Remove-Item -Path "objs" -Recurse -Force
.\.vscode\winmk.bat "-j" 16
cd ..

git tag -a $currentTime -m "$currentTime"
git push jlstream --tags

cd SDK
(Get-Content ".\mylvgl.mk") -replace 'CONFIG_BUILD_GPU_LIB \?= 1', 'CONFIG_BUILD_GPU_LIB ?= 0' | Set-Content ".\mylvgl.mk"
Remove-Item -Path "objs" -Recurse -Force
.\.vscode\winmk.bat "-j" 16
cd ..

git reset lvgl-release
git checkout lvgl-release
git add .
git commit -m "$currentTime"
git checkout project
git reset jlstream/project
git reset --hard HEAD