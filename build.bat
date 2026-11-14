@echo off
cd /d "%~dp0"
make
if errorlevel 1 (
    echo.
    echo BUILD FAILED - see above for details.
    exit /b 1
)
echo.
echo built OBJ\PSX\BUILD\SLUS_007.48
