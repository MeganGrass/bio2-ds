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
 *  tools\msg\msg_gui.h
 */

/*
    Shared declarations of the msg.exe editor: msg_ui.c (main window), msg_doc.c (document, undo, save),
    msg_view.c (tree, message list, editor, preview, bottom panes), msg_dlg.c (dialogs), msg_dark.c (dark
    theme drawing) and msg_test.c (automation). The editor holds one message file at a time; all state is
    in the one App record. The dialogs are modeless windows over a disabled main window, so they return
    at once and report through a DlgDone callback; only dlg_pick and the folder browser wait for the user.
*/

#ifndef MSG_GUI_H
#define MSG_GUI_H

#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A00

#pragma warning(push)
#pragma warning(disable : 4201 4204 4214)
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <dwmapi.h>
#include <uxtheme.h>
#pragma warning(pop)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "msg_core.h"
#include "msg_text.h"
#include "msg_font.h"
#include "../ui/ui_modern.h"

#define MAXP MSG_PATH

/* ----------------------------------------------------------------------------- commands */

#define CMD_LIST(X)                                                                                              \
    X(OPEN) X(ROOT) X(SAVE) X(SAVEAS) X(EXPORT_TEXT) X(IMPORT_TEXT) X(EXPORT_RAW) X(EXPORT_PNG) X(REVERT)        \
    X(EXIT) X(UNDO) X(REDO) X(CUT) X(COPY) X(PASTE) X(SELALL) X(FIND) X(FINDNEXT) X(FINDPREV) X(REVERT_MSG)      \
    X(NEXTMSG) X(PREVMSG) X(NEXTPAGE) X(PREVPAGE) X(NEXTPROB) X(THEME_AUTO) X(THEME_LIGHT) X(THEME_DARK)         \
    X(STAGE_AUTO) X(STAGE_1) X(STAGE_2) X(STAGE_3) X(STAGE_4) X(STAGE_5) X(STAGE_6) X(STAGE_7)                   \
    X(TAB_PROBLEMS) X(TAB_CODES) X(TAB_BYTES) X(TAB_OUTPUT) X(TAB_RESULTS) X(SHORTCUTS) X(ABOUT)         \
    X(VIEW_EXPLORER) X(VIEW_PANEL) X(VIEW_CODES) X(VIEW_RAIL) X(NEW_MEMO)

enum
{
    ID_NONE = 1000,
#define X(n) ID_##n,
    CMD_LIST(X)
#undef X
    ID_CMD_LAST,
    ID_CTL_RAIL = 2000,
    ID_CTL_STATUS,
    ID_CTL_TREE,
    ID_CTL_TABLE,
    ID_CTL_LIST,
    ID_CTL_EDIT,
    ID_CTL_STAGE,
    ID_CTL_PREVPAGE,
    ID_CTL_NEXTPAGE,
    ID_CTL_ITEM,
    ID_CTL_TABB,
    ID_CTL_PROBLEMS,
    ID_CTL_CODES,
    ID_CTL_BYTES,
    ID_CTL_OUTPUT,
    ID_CTL_RESULTS
};

enum
{
    TAB_PROBLEMS,
    TAB_CODES,
    TAB_BYTES,
    TAB_OUTPUT,
    TAB_RESULTS,
    TAB_COUNT
};

#define WM_APP_TEST (WM_APP + 1)

/* ------------------------------------------------------------------------------ records */

typedef struct
{
    char root[MAXP];
    char last_dir[MAXP];
    int theme;                  /* 0 auto, 1 light, 2 dark */
    int stage;                  /* font of files that name no stage, 1..7 */
    int win_x, win_y, win_w, win_h, maximized;
    int leftw, rightw, bottomh, edith;  /* device independent pixels */
    int showleft, showbottom;   /* explorer and bottom panel open */
    int railopen;               /* the activity bar shows labels */
} Settings;

typedef struct
{
    char* draft;                /* edited text with LF line breaks, NULL when it is the original */
    char* saved;                /* draft as last saved */
    char err[200];              /* why the draft does not make bytes */
} DocSeg;

typedef struct
{
    int table;
    int seg;
    char* before;
    char* after;
    ULONGLONG tick;
} Undo;

typedef struct
{
    int loaded;
    MsgFile file;               /* with the edits that encode */
    MsgFile orig;               /* as opened */
    DocSeg* seg[MSG_MAX_TABLES];
    Undo* undo;
    int nundo, undo_cap, undo_pos;
    char save_path[MAXP];       /* where Save writes; empty until Save As */
} Doc;

typedef struct
{
    int error;                  /* else a warning */
    int table;
    int entry;
    char text[240];
} Problem;

typedef struct
{
    char path[MAXP];
    char table[24];
    int entry;
} Result;

typedef struct
{
    char path[MAXP];
    char table[24];
    HTREEITEM item;
} Node;

typedef struct
{
    HINSTANCE hinst;
    HWND hwnd, rail, status, tree, table_label, table, list, edit_label, edit;
    HWND stage_label, stage, prev, next, page_label, item_label, item, preview, info;
    HWND tabb, problems, codes, bytes, output, results;
    HWND dlg;                   /* the open dialog, or NULL */
    HACCEL accel;
    HFONT ui_font, mono_font, text_font;
    HBRUSH br_panel, br_back, br_widget;  /* window, card and toolbar widget colours */
    int dpi;
    int dark;
    int test_mode;
    int offscreen;
    int force_close;
    int cmd_result;
    char exe_dir[MAXP];
    char ini_path[MAXP];
    char pick_path[MAXP];       /* test mode: what the next file dialog returns */
    char test_log_path[MAXP];
    Settings S;

    Doc doc;
    int cur_table;
    int cur_entry;
    int stage_choice;           /* 0: the file's stage */
    int page;
    int item_no;
    int in_set;                 /* controls are being filled, ignore their notifications */

    MsgFont font;
    int font_stage;             /* stage font holds, 0 none */
    MsgFile exe;                /* item names and branch options of the root */
    int exe_loaded;
    unsigned char rgb[MSG_SCREEN_W * MSG_SCREEN_H * 3];
    MsgLayout layout_info;

    Problem* prob;
    int nprob, prob_cap;
    Result* res;
    int nres, res_cap;
    Node* node;
    int nnode, node_cap;
    char find_text[256];
    int find_case;
} App;

extern App A;

/* ------------------------------------------------------------------------------- msg_ui.c */

/*
    converts UTF-8 to UTF-16; the result is always terminated

    s         UTF-8 string
    w         UTF-16 buffer
    cap       size of the buffer in characters
 */
void u8w(const char* s, wchar_t* w, int cap);

/*
    converts UTF-16 to UTF-8; the result is always terminated

    w         UTF-16 string
    s         UTF-8 buffer
    cap       size of the buffer in bytes
 */
void wu8(const wchar_t* w, char* s, int cap);

/*
    scales a size given at 96 dpi to the pixels of the window

    v         size at 96 dpi
    returns   size in pixels
 */
int dp(int v);

/*
    finds the file name part of a path

    p         path with \ or / separators
    returns   pointer into p after the last separator
 */
const char* path_name(const char* p);

/*
    appends a line to the Output pane

    fmt       printf format
 */
void out_printf(const char* fmt, ...);

/*
    sets the message part of the status bar

    fmt       printf format
 */
void status_msg(const char* fmt, ...);

/*
    gives the folder the write guard compares outputs with: the root, or "" when the root no longer
    exists, as nothing can then lie inside it. The disc folder rule of msg_write_file applies either way.

    returns   root folder or ""
 */
const char* ui_guard_root(void);

/*
    marks the activity bar items whose panel is open
 */
void ui_refresh_rail(void);

/*
    updates title, status bar and menu state after any change of the document
 */
void ui_refresh(void);

/*
    writes the ini file, unless it lies inside a disc folder
 */
void settings_save(void);

/*
    checks that a folder has the executable, the rooms and the fonts of a disc

    dir       folder to check
    err       receives the reason when not valid
    returns   1 when valid
 */
int root_valid(const char* dir, char* err);

/*
    takes a valid folder as the root: settings, tree, exe tables, fonts

    dir       new root folder
 */
void ui_set_root(const char* dir);

/*
    applies S.theme to every window
 */
void ui_apply_theme(void);

/*
    places the controls from the window size and the splitter settings
 */
void ui_layout(void);

/*
    finds a command of CMD_LIST by name

    name      command name, any case
    returns   command id, or 0
 */
int ui_command_by_name(const char* name);

/*
    runs the command of a menu, button or key

    id        ID_ command
 */
void ui_command(int id);

/*
    runs the editor

    argc      argument count of main
    argv      arguments of main
    returns   exit code
 */
int gui_main(int argc, char** argv);

/* ------------------------------------------------------------------------------ msg_doc.c */

/*
    frees the document
 */
void doc_close(void);

/*
    replaces the document without asking

    path      message file
    table     table to select; may be empty
    returns   1 when loaded
 */
int doc_load(const char* path, const char* table);

/*
    opens a file, asking first when there are unsaved changes

    path      message file
    table     table to select; may be empty
 */
void doc_open(const char* path, const char* table);

/*
    opens a file, then selects an entry once the file is open

    path      message file
    table     table to select; may be empty
    entry     entry to select, -1 for none
 */
void doc_open_at(const char* path, const char* table, int entry);

/*
    gets the current text of a segment, LF line breaks

    table     table number
    seg       segment number
    returns   text; free() it
 */
char* doc_text(int table, int seg);

/*
    sets the text of a segment

    table     table number
    seg       segment number
    text      new text
    record    0 no undo step; 1 typing, which joins the step of the same segment made within the last
              second; 2 a step of its own that nothing joins
 */
void doc_set_text(int table, int seg, const char* text, int record);

/*
    tells whether a segment differs from the opened file

    table     table number
    seg       segment number
    returns   1 when it differs
 */
int doc_seg_changed(int table, int seg);

/*
    tells whether there are changes that are not saved

    returns   1 when there are
 */
int doc_dirty(void);

/*
    makes the next edit start a new undo step
 */
void doc_undo_break(void);

/*
    counts the errors of the problem list

    returns   number of errors
 */
int doc_errors(void);

/*
    takes back one edit, or puts it back, and shows its message

    redo      0 undo, 1 redo
 */
void doc_undo(int redo);

/*
    returns every string to the opened file, as undoable edits
 */
void doc_revert_all(void);

/*
    rebuilds the problem list
 */
void doc_check(void);

/*
    writes the file

    path      file to write; NULL for the last save path, asking when there is none
    returns   1 when written
 */
int doc_save(const char* path);

/*
    asks for a path and saves there

    returns   1 when written
 */
int doc_save_as(void);

/*
    exports the document

    id        ID_EXPORT_TEXT, ID_EXPORT_RAW or ID_EXPORT_PNG
    path      output file; NULL asks
    returns   1 when written
 */
int doc_export(int id, const char* path);

/*
    applies a text file written by Export text: every message it names gets the text it holds. A file
    written from another file name asks first.

    path      text file
    returns   1 when applied or asked
 */
int doc_import(const char* path);

/*
    selects the next entry, from the current one, whose text holds find_text

    dir       1 forward, -1 backward
    returns   1 when found
 */
int doc_find(int dir);

/*
    lists every message of the root that holds a text in the Results pane

    text         text to find
    match_case   1 to match the case
    returns      number of results
 */
int doc_find_all(const char* text, int match_case);

/* ----------------------------------------------------------------------------- msg_view.c */

/*
    creates the controls

    parent    main window
 */
void view_create(HWND parent);

/*
    creates the fonts for the current DPI and gives them to the controls
 */
void view_fonts(void);

/*
    fills the tree with the root folder
 */
void view_fill_tree(void);

/*
    selects the tree item of the open document without opening anything
 */
void view_sync_tree(void);

/*
    lists a file opened by name under "Opened files"

    path      file path
 */
void view_add_opened(const char* path);

/*
    fills table combo, list and editor for a newly loaded document
 */
void view_doc_loaded(void);

/*
    shows an entry of a table; the editor takes its text

    table     table number
    entry     entry number
 */
void view_select(int table, int entry);

/*
    updates the list rows, preview, bytes and problems after an edit
 */
void view_changed(void);

/*
    updates editor text, list row and preview from the document, after undo or revert
 */
void view_reload(void);

/*
    takes the editor text into the document
 */
void view_edit_changed(void);

/*
    gets the stage font of the preview

    returns   stage 1..7
 */
int view_stage(void);

/*
    draws the current message and the line under the preview
 */
void view_preview_update(void);

/*
    shows a page of the message in the preview, if it has one

    page      page number
 */
void view_set_page(int page);

/*
    shows one of the panes under the message list

    tab       TAB_ pane
 */
void view_show_tab(int tab);

/*
    types the tag of a Control codes row into the editor

    row       row of the Control codes list
 */
void view_insert_code(int row);

/*
    fills the Problems list from A.prob
 */
void view_fill_problems(void);

/*
    fills the Search results list from A.res
 */
void view_fill_results(void);

/*
    opens the file and message of a search result

    row       row of the Search results list
 */
void view_open_result(int row);

/*
    selects the message of a problem

    row       row of the Problems list
 */
void view_open_problem(int row);

/*
    handles WM_NOTIFY of the controls

    h         notification header
    res       receives the result of the message
    returns   1 when handled
 */
int view_notify(NMHDR* h, LRESULT* res);

/* ------------------------------------------------------------------------------ msg_dlg.c */

typedef void (*DlgDone)(void);

/*
    closes the open dialog without an answer
 */
void dlg_close(void);

/*
    asks for the root folder
 */
void dlg_root(void);

/*
    asks what to do with unsaved changes

    done      called unless cancelled
 */
void dlg_unsaved(DlgDone done);

/*
    asks whether to import

    text      question shown
    done      called only for Import
 */
void dlg_confirm(const char* text, DlgDone done);

/*
    opens the find dialog; the main window stays usable
 */
void dlg_find(void);

/*
    shows a read-only block of text with an OK button

    title     window title
    body      text
 */
void dlg_text(const wchar_t* title, const wchar_t* body);

/*
    opens the window that makes a new memo (file menu document) from the disc of the root folder
 */
void dlg_memo(void);

/*
    fills a field of the memo window, for automation

    field     slot, picture or height (value is the row of the list), image, title or text
    value     new value
    returns   1 when the memo window is open and has the field
 */
int dlg_memo_set(const char* field, const char* value);

/*
    presses a button of the open dialog

    button    ok, cancel, discard, next, prev, all or browse
    returns   1 when pressed
 */
int dlg_press(const char* button);

/*
    fills the edit box of the open dialog

    text      new text
    returns   1 when the dialog has an edit box
 */
int dlg_set(const char* text);

/*
    shows a file dialog; in test mode it returns pick_path and shows nothing

    save      1 to save, 0 to open
    filter    filter string of OPENFILENAME
    name      initial file name
    out       receives the chosen path
    returns   1 when a file was chosen
 */
int dlg_pick(int save, const wchar_t* filter, const char* name, char* out);

/* ----------------------------------------------------------------------------- msg_dark.c */

/*
    draws the menu bar of the main window

    h         main window
    m         message
    wp        message parameter
    lp        message parameter
    res       receives the result of the message
    returns   1 when handled
 */
int dark_main_message(HWND h, UINT m, WPARAM wp, LPARAM lp, LRESULT* res);

/*
    paints the parts of the main window Windows would draw itself in the current theme
 */
void dark_apply(void);

/*
    gives a dialog and its controls the current theme

    h         dialog window
 */
void dark_dialog(HWND h);

/* ----------------------------------------------------------------------------- msg_test.c */

/*
    runs one script line on the window thread

    lp        pointer to the call record of the driver thread
    returns   0
 */
LRESULT test_dispatch(LPARAM lp);

/*
    opens the log and starts the script and watchdog threads

    script    script file
    returns   0 when the log may not be written
 */
int test_start_driver(const char* script);

#endif      /* MSG_GUI_H */
