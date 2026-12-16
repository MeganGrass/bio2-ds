/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *
 *  tools\msg\msg_main.c
 */

/*
    Entry point of msg.exe. The arguments decide the mode:

        -l -d -c -x -r -t -h --help /?   the command line tool (msg_cli.c), when any argument is one
        --gui-test <script>              the editor driven by a script (msg_test.c)
        nothing, or a file name          the editor

    The program is linked for the console subsystem so that a shell waits for it and sees its exit code.
    The editor frees the console it was given when it started from Explorer, and starts a detached copy of
    itself when a shell owns the console, so a prompt is not blocked by an open window.
*/

#include "msg_gui.h"
#include "msg_cli.h"

/*
    The test options are checked before anything else: one without its file name, or a log without a
    script, must not fall through to a window on the screen.
*/
static int test_options_ok(int argc, char** argv)
{
    const char* log = NULL;
    int test = 0;
    int a;
    for (a = 1; a < argc; a++)
    {
        int t = !strcmp(argv[a], "--gui-test");
        int l = !strcmp(argv[a], "--gui-log");
        if ((t || l) && (a + 1 >= argc || !strncmp(argv[a + 1], "--", 2)))
        {
            fprintf(stderr, "msg: %s needs a file name\n", argv[a]);
            return 0;
        }
        test |= t;
        log = l ? argv[a] : log;
    }
    if (log && !test)
    {
        fprintf(stderr, "msg: --gui-log is only used with --gui-test\n");
        return 0;
    }
    return 1;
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
    wcscpy(buf, cl);
    wcscat(buf, L" --detached");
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
    static const char* const verbs[] = {"-l", "-d", "-c", "-x", "-r", "-t", "-m", "-h", "--help", "/?"};
    int test = 0;
    int detached = 0;
    int a;
    size_t i;
    for (a = 1; a < argc; a++)
    {
        for (i = 0; i < sizeof(verbs) / sizeof(verbs[0]); i++)
        {
            if (!strcmp(argv[a], verbs[i]))
            {
                return msg_cli_main(argc, argv);
            }
        }
        if (!strcmp(argv[a], "--gui-test"))
        {
            test = 1;
        }
        if (!strcmp(argv[a], "--detached"))
        {
            detached = 1;
        }
    }
    if (!test_options_ok(argc, argv))
    {
        return 2;
    }
    if (!test && !detached)
    {
        DWORD pids[4];
        if (GetConsoleProcessList(pids, 4) > 1)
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
