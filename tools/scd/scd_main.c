/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_main.c
 */

/*
    Entry point of scd.exe. The first word of the command line that is not an option decides the mode:

        -d -c -x -i -t -g -v     the command line tool (scd_cli.c), unchanged behaviour and exit codes
        --gui-test <script>      the editor driven by a script (scd_test.c)
        nothing, or file names   the editor

    The program is linked for the console subsystem so that a shell waits for it and sees its exit code.
    The editor frees the console it was given when it started from Explorer, and starts a detached copy of
    itself when a shell owns the console, so a prompt is not blocked by an open window.
*/

#include <windows.h>
#include <stdio.h>
#include <string.h>

int scd_cli_main(int argc, char** argv);
int gui_main(int argc, char** argv);

static int is_verb(const char* s)
{
    static const char* const verbs[] = {"-d", "-c", "-x", "-i", "-t", "-g", "-v"};
    size_t i;
    for (i = 0; i < sizeof(verbs) / sizeof(verbs[0]); i++)
    {
        if (!strcmp(s, verbs[i]))
        {
            return 1;
        }
    }
    return 0;
}

static void gui_usage(void)
{
    fprintf(stderr,
            "usage: scd [-I <dir>]... [--ini <file>] [file.rdt|file.scd|file.c]...\n"
            "       scd [-I <dir>]... <-d|-c|-x|-i|-t|-g|-v> ...      (the command line tool, scd -h for details)\n"
            "       scd --gui-test <script> [--gui-log <file>] [--offscreen] [--size WxH] [--dpi N] [--ini <file>]\n");
}

static int start_detached(void)
{
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    wchar_t* cl = GetCommandLineW();
    size_t n = wcslen(cl);
    wchar_t* buf = (wchar_t*)malloc((n + 32) * sizeof(wchar_t));
    BOOL ok;
    if (!buf)
    {
        return 0;
    }
    swprintf(buf, n + 32, L"%ls --detached", cl);
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    memset(&pi, 0, sizeof(pi));
    ok = CreateProcessW(NULL, buf, NULL, NULL, FALSE, DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP, NULL, NULL, &si, &pi);
    free(buf);
    if (ok)
    {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    return ok ? 1 : 0;
}

int main(int argc, char** argv)
{
    int a;
    int stay = 0;
    int detached = 0;
    for (a = 1; a < argc; a++)
    {
        if (!strncmp(argv[a], "-I", 2))
        {
            if (!argv[a][2])
            {
                a++;
            }
            continue;
        }
        if (is_verb(argv[a]))
        {
            return scd_cli_main(argc, argv);
        }
        if (!strcmp(argv[a], "--ini"))
        {
            a++;
            continue;
        }
        if (!strcmp(argv[a], "--gui-test"))
        {
            stay = 1;
            continue;
        }
        if (!strcmp(argv[a], "--gui-log") || !strcmp(argv[a], "--size") || !strcmp(argv[a], "--dpi"))
        {
            a++;
            continue;
        }
        if (!strcmp(argv[a], "--offscreen") || !strcmp(argv[a], "--wait") || !strcmp(argv[a], "--gui"))
        {
            if (!strcmp(argv[a], "--wait"))
            {
                stay = 1;
            }
            continue;
        }
        if (!strcmp(argv[a], "--detached"))
        {
            detached = 1;
            continue;
        }
        if (!strcmp(argv[a], "-h") || !strcmp(argv[a], "--help") || !strcmp(argv[a], "/?"))
        {
            return scd_cli_main(1, argv);
        }
        if (argv[a][0] == '-' && argv[a][1])
        {
            fprintf(stderr, "scd: unknown option %s\n", argv[a]);
            gui_usage();
            return 2;
        }
    }
    if (!stay && !detached)
    {
        DWORD pids[4];
        DWORD n = GetConsoleProcessList(pids, 4);
        if (n > 1)
        {
            if (start_detached())
            {
                return 0;
            }
        }
        else
        {
            FreeConsole();
        }
    }
    else if (detached)
    {
        FreeConsole();
    }
    return gui_main(argc, argv);
}
