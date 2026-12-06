@echo off
cd /d "%~dp0"
make %*
if errorlevel 1 (
    echo.
    echo BUILD FAILED - see above for details.
    exit /b 1
)
echo.
echo built build\PlayStation\disc-1-en-us (build.bat DISC=2: disc-2-en-us, LOCALE=JA_JP: disc-1-ja-jp, with both: disc-2-ja-jp)
