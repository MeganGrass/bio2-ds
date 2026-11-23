@echo off
cd /d "%~dp0"
make %*
if errorlevel 1 (
    echo.
    echo BUILD FAILED - see above for details.
    exit /b 1
)
echo.
echo built OBJ\PSX\DS\DISC1 (build.bat DISC=2: OBJ\PSX\DS\DISC2)
