@echo off
rem tools\msg\build_msg.bat - builds tools\msg\msg.exe, the message (MSG) tool: editor with no arguments, command line tool otherwise.
rem For the USA discs (SLUS-00748, SLUS-00756) and the Japanese discs (SLPS-01510, SLPS-01511).
rem
rem     tools\msg\msg_main.c    entry point
rem     tools\msg\msg_cli.c     command line tool and the text file (msg_cli.h)
rem     tools\msg\msg_core.c    files, tables, room splice, write guard (msg_core.h)
rem     tools\msg\msg_tables.c  the tables of the executable and the overlays
rem     tools\msg\msg_text.c    tagged text codec (msg_text.h)
rem     tools\msg\msg_chars.c   glyph code to character table, from the message header comments in Bio2\def
rem     tools\msg\msg_font.c    fonts, layout, rendering (msg_font.h)
rem     tools\msg\msg_ui.c      editor: main window, menus, layout, settings (msg_gui.h is the shared header)
rem     tools\msg\msg_doc.c     editor: document, undo, problems, save, export, search
rem     tools\msg\msg_view.c    editor: tree, list, text editor, preview, bottom panes
rem     tools\msg\msg_dlg.c     editor: dialogs
rem     tools\msg\msg_dark.c    editor: dark theme drawing
rem     tools\msg\msg_test.c    automation mode (msg --gui-test)
rem     tools\msg\msg.manifest  UTF-8 code page, per-monitor DPI, long paths (embedded)
rem
rem Usage
rem
rem     tools\msg\build_msg.bat                writes tools\msg\msg.exe
rem     tools\msg\build_msg.bat <out.exe>      writes <out.exe> instead
rem
rem The compiler is found on PATH, else through the environment variable MSG_VCVARS (the full path of
rem vcvars64.bat), else through vswhere, else at the default Visual Studio 2022 Community path. The build
rem must be warning free at /W4.
setlocal
set "HERE=%~dp0"
set "OBJ=%HERE%..\..\tmp\msgtool\obj"
set "OUT=%HERE%msg.exe"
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
    echo msg: cl.exe not found. Run this from a Visual Studio x64 developer prompt, or set MSG_VCVARS to vcvars64.bat.
    exit /b 1
)
if not exist "%OBJ%" mkdir "%OBJ%"
cl /nologo /O2 /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS /Fo"%OBJ%/" /Fe"%OUT%" "%HERE%msg_main.c" "%HERE%msg_cli.c" "%HERE%msg_core.c" "%HERE%msg_tables.c" "%HERE%msg_text.c" "%HERE%msg_chars.c" "%HERE%msg_font.c" "%HERE%msg_ui.c" "%HERE%msg_doc.c" "%HERE%msg_view.c" "%HERE%msg_dlg.c" "%HERE%msg_dark.c" "%HERE%msg_test.c" /link /SUBSYSTEM:CONSOLE /MANIFEST:EMBED /MANIFESTINPUT:"%HERE%msg.manifest" user32.lib gdi32.lib comctl32.lib comdlg32.lib shell32.lib ole32.lib uxtheme.lib dwmapi.lib advapi32.lib
if errorlevel 1 (
    echo msg: build failed
    exit /b 1
)
echo msg: built %OUT%
