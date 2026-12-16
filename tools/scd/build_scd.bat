@echo off
rem tools\scd\build_scd.bat - builds tools\scd\scd.exe: the room script (SCD) editor, compiler and decompiler.
rem
rem The Makefile does not build anything under tools\ (the other tools are checked in as .exe next to
rem their .c); this file is the one command that rebuilds scd.exe from its sources:
rem
rem     tools\scd\scd_main.c    entry point: command line tool or editor, console handling
rem     tools\scd\scd_cli.c     the command line tool (-d -c -x -i -t -g -v)
rem     tools\scd\scd_core.c    compiler, decompiler, RDT splice (scd_core.h is the interface)
rem     tools\scd\scd_docs.c    header comments for the opcode and constant browsers
rem     tools\scd\scd_floc.c    FILE_LOC.H reader for the size / checksum report
rem     tools\scd\scd_ui.c      main window, menus, toolbar, layout, settings (scd_gui.h is the shared header)
rem     tools\scd\scd_doc.c     document model: open, live check, save, export
rem     tools\scd\scd_edit.c    editor control, colouring, gutter, find / replace
rem     tools\scd\scd_assist.c  autocomplete, signature help, hover, templates, snippets
rem     tools\scd\scd_panes.c   outline, opcode and constant browsers, problems, output, bytes
rem     tools\scd\scd_dlg.c     dialogs and the folder verification
rem     tools\scd\scd_dark.c    dark theme drawing of menus, toolbar, tabs, headers, status bar and dialogs
rem     tools\scd\scd_test.c    automation mode (scd --gui-test), screenshots
rem     tools\ui\ui_modern.c    rounded controls, activity bar and palette shared with msg (ui_modern.h)
rem     tools\scd\scd.manifest  common controls 6, per-monitor DPI, UTF-8 code page, long paths (embedded)
rem
rem The room-script headers SCD_DEF.H and SCD_OP.H are in tools\scd\ beside scd.exe, which reads them at run
rem time together with the game headers SCD_DEF.H includes (Bio2\sce, Bio2\flag, Bio2\input) and the FILE_LOC.H
rem tables of Bio2\locale\en-us, ja-jp, it-it, de-de, fr-fr, es-es and en-gb.
rem
rem It is the same as running, from a Visual Studio x64 developer prompt in tools\scd\:
rem
rem     cl /nologo /O2 /W4 /D_CRT_SECURE_NO_WARNINGS /Fo..\..\tmp\scd\obj/ /Fe:scd.exe scd_main.c scd_cli.c scd_core.c
rem        scd_docs.c scd_floc.c scd_ui.c scd_doc.c scd_edit.c scd_assist.c scd_panes.c scd_dlg.c scd_dark.c scd_test.c
rem        /link /SUBSYSTEM:CONSOLE /MANIFEST:EMBED /MANIFESTINPUT:scd.manifest
rem
rem Usage
rem
rem     tools\scd\build_scd.bat                    writes tools\scd\scd.exe
rem     tools\scd\build_scd.bat <out.exe>          writes <out.exe> instead
rem     tools\scd\build_scd.bat test [out.exe]     builds tools\scd\scd_apitest.c (library tests, no editor, no command line tool)
rem                                            into ..\..\tmp\scd\scd_apitest.exe or out.exe
rem
rem scd with no arguments, or with file names, opens the editor; scd -d, -c, -x, -i, -t, -g, -v is the command
rem line tool. The program is a console program so that a shell waits for it; the editor releases its console,
rem or starts a detached copy of itself from a shell.
rem
rem The compiler is found on PATH, else through the environment variable SCD_VCVARS (the full path of
rem vcvars64.bat), else through vswhere, else at the default Visual Studio 2022 Community path. The build
rem must be warning free at /W4.
setlocal
set "HERE=%~dp0"
set "OBJ=%HERE%..\..\tmp\scd\obj"
set "TEST=0"
set "OUT=%HERE%scd.exe"
if /i "%~1"=="test" (
    set "TEST=1"
    set "OUT=%HERE%..\..\tmp\scd\scd_apitest.exe"
    if not "%~2"=="" set "OUT=%~2"
) else (
    if not "%~1"=="" set "OUT=%~1"
)
where cl >nul 2>nul
if errorlevel 1 (
    if defined SCD_VCVARS call "%SCD_VCVARS%" >nul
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
    echo scd: cl.exe not found. Run this from a Visual Studio x64 developer prompt, or set SCD_VCVARS to vcvars64.bat.
    exit /b 1
)
if not exist "%OBJ%" mkdir "%OBJ%"
if "%TEST%"=="1" (
    cl /nologo /O2 /W4 /D_CRT_SECURE_NO_WARNINGS /Fo"%OBJ%/" /Fe"%OUT%" "%HERE%scd_apitest.c" "%HERE%scd_core.c" "%HERE%scd_docs.c" /link psapi.lib
) else (
    cl /nologo /O2 /W4 /D_CRT_SECURE_NO_WARNINGS /Fo"%OBJ%/" /Fe"%OUT%" "%HERE%scd_main.c" "%HERE%scd_cli.c" "%HERE%scd_core.c" "%HERE%scd_docs.c" "%HERE%scd_floc.c" "%HERE%scd_ui.c" "%HERE%scd_doc.c" "%HERE%scd_edit.c" "%HERE%scd_assist.c" "%HERE%scd_panes.c" "%HERE%scd_dlg.c" "%HERE%scd_dark.c" "%HERE%scd_test.c" "%HERE%..\ui\ui_modern.c" /link /SUBSYSTEM:CONSOLE /MANIFEST:EMBED /MANIFESTINPUT:"%HERE%scd.manifest"
)
if errorlevel 1 (
    echo scd: build failed
    exit /b 1
)
echo scd: built %OUT%
