@echo off
setlocal
pushd "%~dp0"
if not exist bin mkdir bin
for %%F in (??_*.c) do (
    echo Compiling %%F
    gcc -std=c11 -O2 -Wall -Wextra -Wpedantic "%%F" -o "bin\%%~nF.exe" -mwindows -lgdi32 -luser32 -lm
    if errorlevel 1 goto failed
)
echo All programs built in bin.
popd
exit /b 0

:failed
echo Build failed. Check the compiler output above.
popd
exit /b 1
