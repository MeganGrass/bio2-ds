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
    in the one App record. The dialogs are modeless windows over a disabled main window, so no function
    waits for the user.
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

#define MAXP MSG_PATH

/* ----------------------------------------------------------------------------- commands */

#define CMD_LIST(X)                                                                                              \
    X(OPEN) X(ROOT) X(SAVE) X(SAVEAS) X(EXPORT_TEXT) X(IMPORT_TEXT) X(EXPORT_RAW) X(EXPORT_PNG) X(REVERT)        \
    X(EXIT) X(UNDO) X(REDO) X(CUT) X(COPY) X(PASTE) X(SELALL) X(FIND) X(FINDNEXT) X(FINDPREV) X(REVERT_MSG)      \
    X(NEXTMSG) X(PREVMSG) X(NEXTPAGE) X(PREVPAGE) X(NEXTPROB) X(THEME_AUTO) X(THEME_LIGHT) X(THEME_DARK)         \
    X(STAGE_AUTO) X(STAGE_1) X(STAGE_2) X(STAGE_3) X(STAGE_4) X(STAGE_5) X(STAGE_6) X(STAGE_7)                   \
    X(TAB_PROBLEMS) X(TAB_CODES) X(TAB_BYTES) X(TAB_OUTPUT) X(TAB_RESULTS) X(SHORTCUTS) X(ABOUT)

enum
{
    ID_NONE = 1000,
#define X(n) ID_##n,
    CMD_LIST(X)
#undef X
    ID_CMD_LAST,
    ID_CTL_TB = 2000,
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
    int leftw, rightw, bottomh, edith;      /* device independent pixels */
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

/* what a tree item opens */
typedef struct
{
    char path[MAXP];
    char table[24];
    HTREEITEM item;
} Node;

typedef struct
{
    HINSTANCE hinst;
    HWND hwnd, tb, status, tree, table_label, table, list, edit_label, edit;
    HWND stage_label, stage, prev, next, page_label, item_label, item, preview, info;
    HWND tabb, problems, codes, bytes, output, results;
    HWND dlg;                   /* the open dialog, or NULL */
    HACCEL accel;
    HFONT ui_font, mono_font, text_font;
    HBRUSH br_panel, br_back;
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

/* converts between UTF-8 and UTF-16; the result is always terminated */
void u8w(const char* s, wchar_t* w, int cap);
void wu8(const wchar_t* w, char* s, int cap);

/* pixels of a size given at 96 dpi */
int dp(int v);

const char* path_name(const char* p);

/* appends a line to the Output pane */
void out_printf(const char* fmt, ...);

/* the message part of the status bar */
void status_msg(const char* fmt, ...);

/*
    The folder the write guard compares outputs with: the root, or "" when the root no longer exists, as
    nothing can then lie inside it. The disc folder rule of msg_write_file applies either way.
*/
const char* ui_guard_root(void);

/* title, status bar and menu state after any change of the document */
void ui_refresh(void);

/* writes the ini file, unless it lies inside a disc folder */
void settings_save(void);

/* 1 when dir has the executable, the rooms and the fonts of a disc */
int root_valid(const char* dir, char* err);

/* takes a valid folder as the root: settings, tree, exe tables, fonts */
void ui_set_root(const char* dir);

/* applies S.theme to every window */
void ui_apply_theme(void);

/* places the controls from the window size and the splitter settings */
void ui_layout(void);

/* the command called name (as in CMD_LIST, any case), or 0 */
int ui_command_by_name(const char* name);

/* runs the command of a menu, button or key */
void ui_command(int id);

/* the editor; the result is the exit code */
int gui_main(int argc, char** argv);

/* ------------------------------------------------------------------------------ msg_doc.c */

/* frees the document */
void doc_close(void);

/* replaces the document without asking */
int doc_load(const char* path, const char* table);

/* opens path (table may be empty), asking first when there are unsaved changes */
void doc_open(const char* path, const char* table);

/* doc_open, then selects entry (-1: none) once the file is open */
void doc_open_at(const char* path, const char* table, int entry);

/* the current text of a segment, LF line breaks; free() it */
char* doc_text(int table, int seg);

/*
    Sets the text of a segment. record: 0 no undo step; 1 typing, which joins the step of the same
    segment made within the last second; 2 a step of its own that nothing joins.
*/
void doc_set_text(int table, int seg, const char* text, int record);

/* 1 when the string differs from the opened file */
int doc_seg_changed(int table, int seg);

/* 1 when there are changes that are not saved */
int doc_dirty(void);

/* the next edit starts a new undo step */
void doc_undo_break(void);

/* the errors of the problem list */
int doc_errors(void);

/* takes back one edit, or puts it back, and shows its message */
void doc_undo(int redo);

/* returns every string to the opened file, as undoable edits */
void doc_revert_all(void);

/* rebuilds the problem list */
void doc_check(void);

/* writes the file; path NULL: the last save path, asking when there is none. 1 when written */
int doc_save(const char* path);

/* asks for a path and saves there */
int doc_save_as(void);

/* ID_EXPORT_TEXT, _RAW or _PNG; path NULL asks */
int doc_export(int id, const char* path);

/*
    Applies a text file written by Export text: every message it names gets the text it holds. A file
    written from another file name asks first. 1 when applied or asked.
*/
int doc_import(const char* path);

/* selects the next entry, from the current one, whose text holds find_text; dir is 1 or -1 */
int doc_find(int dir);

/* lists every message of the root that holds text in the Results pane */
int doc_find_all(const char* text, int match_case);

/* ----------------------------------------------------------------------------- msg_view.c */

/* creates the controls */
void view_create(HWND parent);

/* creates the fonts for the current DPI and gives them to the controls */
void view_fonts(void);

/* the tree of the root folder */
void view_fill_tree(void);

/* selects the tree item of the open document without opening anything */
void view_sync_tree(void);

/* a file opened by name, listed under "Opened files" */
void view_add_opened(const char* path);

/* table combo, list and editor of a newly loaded document */
void view_doc_loaded(void);

/* shows entry of the current table; the editor takes its text */
void view_select(int table, int entry);

/* the list rows, preview, bytes and problems after an edit */
void view_changed(void);

/* editor text, list row and preview from the document, after undo or revert */
void view_reload(void);

/* takes the editor text into the document */
void view_edit_changed(void);

/* stage font of the preview */
int view_stage(void);

/* draws the current message and the line under the preview */
void view_preview_update(void);

/* shows page of the message in the preview, if it has one */
void view_set_page(int page);

/* shows one of the TAB_ panes */
void view_show_tab(int tab);

/* types the tag of a Control codes row into the editor */
void view_insert_code(int row);

/* the Problems list from A.prob */
void view_fill_problems(void);

/* the Search results list from A.res */
void view_fill_results(void);

/* opens the file and message of a search result */
void view_open_result(int row);

/* selects the message of a problem */
void view_open_problem(int row);

/* WM_NOTIFY of the controls; 1 when handled, with the result in res */
int view_notify(NMHDR* h, LRESULT* res);

/* ------------------------------------------------------------------------------ msg_dlg.c */

typedef void (*DlgDone)(void);

/* closes the open dialog without an answer */
void dlg_close(void);

/* asks for the root folder */
void dlg_root(void);

/* asks what to do with unsaved changes, then calls done unless cancelled */
void dlg_unsaved(DlgDone done);

/* asks whether to import; done runs only for Import */
void dlg_confirm(const char* text, DlgDone done);

/* the find dialog; the main window stays usable */
void dlg_find(void);

/* a read-only block of text with an OK button */
void dlg_text(const wchar_t* title, const wchar_t* body);

/* presses a button of the open dialog: ok, cancel, discard, next, prev, all, browse */
int dlg_press(const char* button);

/* fills the edit box of the open dialog */
int dlg_set(const char* text);

/* a file dialog; in test mode it returns pick_path and shows nothing */
int dlg_pick(int save, const wchar_t* filter, const char* name, char* out);

/* ----------------------------------------------------------------------------- msg_dark.c */

/* dark menu bar and background of the main window; 1 when handled */
int dark_main_message(HWND h, UINT m, WPARAM wp, LPARAM lp, LRESULT* res);

/* custom draw of the toolbar */
LRESULT dark_toolbar_draw(NMTBCUSTOMDRAW* cd);

/* themes the parts of the main window Windows draws light */
void dark_apply(void);

/* themes a dialog and its controls */
void dark_dialog(HWND h);

/* ----------------------------------------------------------------------------- msg_test.c */

/* runs one script line on the window thread */
LRESULT test_dispatch(LPARAM lp);

/* opens the log and starts the script and watchdog threads; 0 when the log may not be written */
int test_start_driver(const char* script);

#endif      /* MSG_GUI_H */
