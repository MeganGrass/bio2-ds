@echo off
rem setup.bat - builds the custom PSY-Q SDK library this project needs, once, into
rem tools\custom-sdk, and downloads the latest mkpsxiso release
rem (https://github.com/Lameguy64/mkpsxiso/releases) into tools\mkpsxiso. Run this before
rem compiling for the first time, and again whenever tools\sdkroot.ini changes. Ctrl+B / `make`
rem alone never rebuilds this library -- it only reads whatever setup.bat already put in
rem tools\custom-sdk.
rem
rem Before running this, edit tools\sdkroot.ini to point at your own PSY-Q SDK installs.
rem
rem mkpsxiso needs internet access and PowerShell. The win64 zip of the latest GitHub release is
rem downloaded into build\mkpsxiso-dl and deleted again: tools\mkpsxiso only holds mkpsxiso.exe,
rem dumpsxiso.exe and the license, and does not exist until this script has downloaded it. An
rem existing tools\mkpsxiso\mkpsxiso.exe is kept; delete the folder to download it again.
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

if exist tools\mkpsxiso\mkpsxiso.exe (
    echo mkpsxiso is already installed, located in tools\mkpsxiso
    exit /b 0
)
if exist build\mkpsxiso-dl rmdir /s /q build\mkpsxiso-dl
if exist build\mkpsxiso.zip del build\mkpsxiso.zip
echo.
echo downloading mkpsxiso
powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop'; [Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12; $r=Invoke-RestMethod -Uri https://api.github.com/repos/Lameguy64/mkpsxiso/releases/latest -Headers @{'User-Agent'='bio2-ds-setup'}; $a=$r.assets | Where-Object { $_.name -like '*win64.zip' } | Select-Object -First 1; if (-not $a) { throw 'no win64 zip in the latest mkpsxiso release' }; Invoke-WebRequest -Uri $a.browser_download_url -OutFile build\mkpsxiso.zip; Add-Type -AssemblyName System.IO.Compression.FileSystem; [IO.Compression.ZipFile]::ExtractToDirectory((Join-Path (Get-Location) 'build\mkpsxiso.zip'), (Join-Path (Get-Location) 'build\mkpsxiso-dl'))"
if errorlevel 1 (
    echo.
    echo SETUP FAILED - could not download mkpsxiso, see above for details.
    if exist build\mkpsxiso-dl rmdir /s /q build\mkpsxiso-dl
    if exist build\mkpsxiso.zip del build\mkpsxiso.zip
    exit /b 1
)
mkdir tools\mkpsxiso
for /r build\mkpsxiso-dl %%f in (mkpsxiso.exe dumpsxiso.exe LICENSE.md) do if exist "%%f" copy /y "%%f" tools\mkpsxiso >nul
rmdir /s /q build\mkpsxiso-dl
del build\mkpsxiso.zip
if not exist tools\mkpsxiso\mkpsxiso.exe (
    echo.
    echo SETUP FAILED - mkpsxiso.exe was not found in the downloaded release.
    rmdir /s /q tools\mkpsxiso
    exit /b 1
)
echo.
echo installed mkpsxiso, located in tools\mkpsxiso
exit /b 0
