@echo off
rem tools\gen_msg\build_gen_msg.bat - builds tools\gen_msg.exe, the generator of the message headers Bio2\locale\<locale>\MSG_X.H
rem from the text files Bio2\data\message\<locale>\MSG_X.TXT. The makefile runs tools\gen_msg.exe next to gen_serial before any file is compiled.
rem
rem     tools\gen_msg\gen_msg.c       command line, text file reader, header frame and the helpers of the emitters (gen_msg.h)
rem     tools\gen_msg\emit_pool.c     emitters of the string pool and offset table headers
rem     tools\gen_msg\emit_special.c  emitters of TITLE, ENDING, EX_BATTLE and DOOR_EX
rem     tools\msg\msg_text.c          tagged text codec, tools\msg\msg_chars.c glyph code table (UTF-8 source, compiled with /utf-8)
rem     tools\msg\msg_core.c          buffers and code lengths, tools\msg\msg_tables.c the catalogue msg_core.c refers to
rem
rem Usage
rem
rem     tools\gen_msg\build_gen_msg.bat                writes tools\gen_msg.exe
rem     tools\gen_msg\build_gen_msg.bat <out.exe>      writes <out.exe> instead
rem
rem The compiler is found on PATH, else through the environment variable MSG_VCVARS (the full path of
rem vcvars64.bat), else through vswhere, else at the default Visual Studio 2022 Community path. The build
rem must be warning free at /W4.
setlocal
set "HERE=%~dp0"
set "MSGSRC=%HERE%..\msg"
set "OBJ=%HERE%..\..\tmp\gen_msg\obj"
set "OUT=%HERE%..\gen_msg.exe"
if not "%~1"=="" set "OUT=%~1"
where cl >nul 2>nul
if errorlevel 1 (
    if defined MSG_VCVARS call "%MSG_VCVARS%" >nul
)
where cl >nul 2>nul
if errorlevel 1 (
    rem vswhere runs by its bare name from PATH: cmd drops the quotes around a command whose path contains parentheses
    if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
        set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
        for /f "usebackq delims=" %%i in (`vswhere.exe -latest -products * -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
    )
)
where cl >nul 2>nul
if errorlevel 1 (
    if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
)
where cl >nul 2>nul
if errorlevel 1 (
    echo gen_msg: cl.exe not found. Run this from a Visual Studio x64 developer prompt, or set MSG_VCVARS to vcvars64.bat.
    exit /b 1
)
if not exist "%OBJ%" mkdir "%OBJ%"
cl /nologo /O2 /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS /I"%MSGSRC%" /Fo"%OBJ%/" /Fe"%OUT%" "%HERE%gen_msg.c" "%HERE%emit_pool.c" "%HERE%emit_special.c" "%MSGSRC%\msg_text.c" "%MSGSRC%\msg_chars.c" "%MSGSRC%\msg_core.c" "%MSGSRC%\msg_tables.c"
if errorlevel 1 (
    echo gen_msg: build failed
    exit /b 1
)
echo gen_msg: built %OUT%
