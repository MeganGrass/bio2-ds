@echo off
rem setup.bat - builds the custom PSY-Q SDK library this project needs, once, into
rem tools\custom-sdk. Run this before compiling for the first time, and again whenever
rem tools\sdkroot.ini changes. Ctrl+B / `make` alone never rebuilds this library -- it only
rem reads whatever setup.bat already put in tools\custom-sdk.
rem
rem Before running this, edit tools\sdkroot.ini to point at your own PSY-Q SDK installs.
cd /d "%~dp0"
if not exist build\PlayStation mkdir build\PlayStation
make sdklib
if errorlevel 1 (
    echo.
    echo SETUP FAILED - see above for details.
    exit /b 1
)
echo.
echo built PSY-Q SDK library, located in tools\custom-sdk
