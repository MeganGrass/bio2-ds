@echo off
cd /d "%~dp0"
make %*
if errorlevel 1 (
    echo.
    echo BUILD FAILED - see above for details.
    exit /b 1
)
echo.
echo built build\PlayStation\disc-1-en-us (build.bat DISC=2: disc-2-en-us, LOCALE=JA_JP: disc-1-ja-jp, with both: disc-2-ja-jp, LOCALE=IT_IT: disc-1-it-it, with both: disc-2-it-it, LOCALE=DE_DE: disc-1-de-de, with both: disc-2-de-de, LOCALE=FR_FR: disc-1-fr-fr, with both: disc-2-fr-fr, LOCALE=ES_ES: disc-1-es-es, with both: disc-2-es-es, LOCALE=EN_GB: disc-1-en-gb, with both: disc-2-en-gb)
