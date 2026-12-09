# AC707 build environment check
# Usage (from project root): powershell -ExecutionPolicy Bypass -File tools/check_env.ps1

$root = Split-Path -Parent $PSScriptRoot
$sdk = Join-Path $root 'SDK'
$fail = 0

function Check-File($label, $path) {
    if (Test-Path $path) {
        Write-Host "[OK]   $label"
    } else {
        Write-Host "[FAIL] $label -> $path"
        $script:fail++
    }
}

Check-File 'SDK/Makefile'            (Join-Path $sdk 'Makefile')
Check-File 'source list genFileList' (Join-Path $sdk 'build/genFileList.c')
Check-File 'build script winmk.bat'  (Join-Path $sdk '.vscode/winmk.bat')
Check-File 'root tasks.json'         (Join-Path $root '.vscode/tasks.json')

$make = Join-Path $sdk 'tools/utils/make.exe'
Check-File 'make.exe' $make
if (Test-Path $make) {
    $ver = & $make --version 2>&1 | Select-Object -First 1
    Write-Host "       $ver"
}

Write-Host ""
if ($fail -eq 0) {
    Write-Host "Environment OK. Press Ctrl+Shift+B at project root to build."
    exit 0
} else {
    Write-Host "$fail check(s) failed."
    exit 1
}
