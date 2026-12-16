/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_gui.h
 */

/*
    shared declarations of the scd.exe editor: scd_ui.c (main window), scd_doc.c (document, check, save),
    scd_edit.c and scd_assist.c (editor control and its help), scd_panes.c (docked panes), scd_dlg.c (dialogs,
    folder verification), scd_floc.c (FILE_LOC.H), scd_dark.c (dark theme drawing) and scd_test.c (automation).
    single document application; all state is in the one App record.
*/

#ifndef SCD_GUI_H
#define SCD_GUI_H

#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#define _WIN32_WINNT 0x0A00

#pragma warning(push)
#pragma warning(disable : 4201 4204 4214)
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <richedit.h>
#include <richole.h>
#include <tom.h>
#include <shlobj.h>
#include <shellapi.h>
#include <dwmapi.h>
#pragma warning(pop)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "scd_core.h"
#include "../ui/ui_modern.h"

#define APP_NAME L"scd"
#define MAXP 1040

#define CURSOR_ARROW MAKEINTRESOURCEW(32512) // stock cursor and icon ids as wide names: the build does not define UNICODE
#define CURSOR_SIZEWE MAKEINTRESOURCEW(32644)
#define CURSOR_SIZENS MAKEINTRESOURCEW(32645)
#define ICON_APP MAKEINTRESOURCEW(32512)

/* ----------------------------------------------------------------------------- commands */

#define CMD_LIST(X)                                                                                                    \
    X(ID_FILE_NEW) X(ID_FILE_OPEN) X(ID_FILE_SAVE) X(ID_FILE_SAVEAS) X(ID_FILE_SAVEAS_RDT) X(ID_FILE_SAVEAS_SCD)       \
    X(ID_FILE_SAVEAS_C) X(ID_EXPORT_SCD) X(ID_EXPORT_C) X(ID_EXPORT_HEX) X(ID_EXPORT_FLOC) X(ID_FILE_REVERT)          \
    X(ID_FILE_EXIT) X(ID_RECENT_0) X(ID_RECENT_1) X(ID_RECENT_2) X(ID_RECENT_3) X(ID_RECENT_4) X(ID_RECENT_5)          \
    X(ID_RECENT_6) X(ID_RECENT_7) X(ID_RECENT_8) X(ID_RECENT_9) X(ID_EDIT_UNDO) X(ID_EDIT_REDO) X(ID_EDIT_CUT)         \
    X(ID_EDIT_COPY) X(ID_EDIT_PASTE) X(ID_EDIT_SELALL) X(ID_EDIT_FIND) X(ID_EDIT_FINDNEXT) X(ID_EDIT_FINDPREV)         \
    X(ID_EDIT_REPLACE) X(ID_EDIT_GOTO) X(ID_EDIT_GOTOSCRIPT) X(ID_EDIT_COMMENT) X(ID_EDIT_INDENT) X(ID_EDIT_OUTDENT)  \
    X(ID_EDIT_DUPLINE) X(ID_EDIT_BRACKET) X(ID_VIEW_OUTLINE) X(ID_VIEW_OPCODES) X(ID_VIEW_CONSTS)                      \
    X(ID_VIEW_PROBLEMS) X(ID_VIEW_OUTPUT) X(ID_VIEW_BYTES) X(ID_VIEW_LINENUMS) X(ID_VIEW_WORDWRAP)                     \
    X(ID_VIEW_STATUSBAR) X(ID_VIEW_THEME_AUTO) X(ID_VIEW_THEME_LIGHT) X(ID_VIEW_THEME_DARK) X(ID_VIEW_ZOOMIN)         \
    X(ID_VIEW_ZOOMOUT) X(ID_VIEW_ZOOMRESET) X(ID_VIEW_RELOAD) X(ID_VIEW_SHOWLEFT) X(ID_VIEW_SHOWBOTTOM)               \
    X(ID_VIEW_RAIL) X(ID_RAIL_OUTLINE) X(ID_RAIL_OPCODES) X(ID_RAIL_CONSTS)                                            \
    X(ID_SCRIPT_CHECK) X(ID_SCRIPT_NEXTPROB) X(ID_SCRIPT_PREVPROB) X(ID_SCRIPT_NEW_INIT) X(ID_SCRIPT_NEW_EVENT)        \
    X(ID_SCRIPT_INSERTOP) X(ID_INS_IF) X(ID_INS_IFELSE) X(ID_INS_WHILE) X(ID_INS_DO) X(ID_INS_FOR) X(ID_INS_SWITCH)   \
    X(ID_INS_GOTO) X(ID_SCRIPT_COMPLETE) X(ID_SCRIPT_SIGHELP) X(ID_SCRIPT_BUILDRDT) X(ID_SCRIPT_REDECOMP)             \
    X(ID_SCRIPT_COMPARE) X(ID_TOOLS_VERIFY) X(ID_TOOLS_VERIFYFILE) X(ID_TOOLS_OPTIONS) X(ID_HELP_OPREF)               \
    X(ID_HELP_SHORTCUTS) X(ID_HELP_ABOUT) X(ID_OUTPUT_CLEAR) X(ID_OUTPUT_COPY) X(ID_OUTPUT_SAVE) X(ID_PROB_COPY) X(ID_PROB_COPYALL) X(ID_OUTLINE_GOTO)       \
    X(ID_OUTLINE_DUP) X(ID_OUTLINE_DELETE) X(ID_OUTLINE_COPY)

enum
{
    ID_CMD_BASE = 1000,
#define X(n) n,
    CMD_LIST(X)
#undef X
    ID_CMD_LAST,
    ID_CTL_RAIL = 2000,
    ID_CTL_TOOL,
    ID_CTL_TABL,
    ID_CTL_TABB,
    ID_CTL_STATUS,
    ID_CTL_TREE,
    ID_CTL_OPFILTER,
    ID_CTL_OPLIST,
    ID_CTL_OPDOC,
    ID_CTL_CFILTER,
    ID_CTL_CGROUP,
    ID_CTL_CLIST,
    ID_CTL_PROBLEMS,
    ID_CTL_OUTPUT,
    ID_CTL_BYTES_LIST,
    ID_CTL_BYTES_HEX,
    ID_CTL_EDIT,
    ID_CTL_GUTTER
};

#define WM_APP_TEST (WM_APP + 1)
#define WM_APP_VERIFY (WM_APP + 2)
#define WM_APP_HL (WM_APP + 4)

#define TM_CHECK 1
#define TM_HL 2
#define TM_OUTLINE 3
#define TM_BYTES 4
#define TM_HOVER 5

/* ------------------------------------------------------------------------------ settings */

typedef struct
{
    char defdir[MAXP];
    char inc[SCD_MAX_INC][MAXP];
    int n_inc;
    int disc;                   // 0 auto, 1 Leon, 2 Claire
    int region;                 // 0 auto, FLOC_USA, FLOC_JAPAN, FLOC_ITALY, FLOC_GERMANY, FLOC_FRANCE, FLOC_SPAIN, FLOC_UK
    wchar_t font[40];
    int font_size;              // points
    int theme;                  // 0 auto, 1 light, 2 dark
    int linenums;
    int wordwrap;
    int autoindent;             // a new line keeps the indent of the previous one
    int livecheck;              // compile while typing
    int debounce;               // ms between an edit and the live check
    int zoom;                   // percent
    int backup;                 // keep a .bak of a file before the first save over it
    int sidecar;                // a saved RDT also writes its decompiled text to <path>.c
    int recent_max;             // entries kept in the Recent Files menu, 1 to 10
    int win_x, win_y, win_w, win_h, maximized;
    int leftw, bottomh;         // device independent pixels
    int lefttab, bottomtab;
    int showleft, showbottom, showstatus;
    int railopen;               // the activity bar shows labels
    char recent[10][MAXP];
    char last_open_dir[MAXP];
    char last_save_dir[MAXP];
    char last_base[MAXP];
    char last_verify_dir[MAXP];
} Settings;

// ---------------------------------------------------------------------------------- document

typedef enum
{
    DOC_NEW,
    DOC_RDT,
    DOC_SCD,
    DOC_C
} DocKind;

typedef struct
{
    DocKind kind;
    char path[MAXP];            // UTF-8; empty for a new document
    char base_path[MAXP];       // RDT a non-RDT document is grafted into by Save As RDT
    unsigned char* orig;        // RDT: bytes as opened or last saved (the splice base); SCD: the bare bytes
    long orig_n;
    unsigned long long orig_mtime;  // modification time at open or last save
    ScdContainer cont;
    int rt_ok;                  // decompile -> compile reproduces orig exactly
    int rt_confirmed;           // the user accepted saving a document that does not round-trip
    int eol_crlf;               // the opened text used CRLF
    int plain;                  // a .h or other text file: no compile
    char origin[MAXP];          // RDT: the room opened or used as the splice base; tells its disc after Save As
    int floc_match;             // floc_match_region of that room
} Doc;

typedef struct
{
    int valid;
    int identical;              // the compiled blocks reproduce the opened file byte for byte
    ScdSpliceInfo info;
    int floc_found;
    unsigned floc_size, floc_sector, floc_high, floc_sum;
    char floc_name[96];
    char floc_disc[16];
    int floc_assumed;           // the region of the room is unknown; the USA table was used
} LiveRdt;

typedef struct
{
    char name[48];
    int kind;                   // 0 init, 1 event, -1 other
    int idx;
    int line;                   // line of the definition (1 based)
    int line_end;
    int bytes;                  // from the last good compile, -1 unknown
    int has_err;
    int missing;                // index gap before it
} OutFn;

typedef struct
{
    HINSTANCE hinst;
    HWND hwnd, rail, tool, tabl, tabb, status, caption, gutter, edit, split_l, split_b;
    HWND tree, opfilter, oplist, opdoc, cfilter, cgroup, clist;
    HWND problems, output, bytes_list, bytes_hex, bytes_hdr;
    HACCEL accel;
    HFONT ui_font, ui_bold;
    HBRUSH bk_brush;
    int dpi;
    int test_mode;
    int offscreen;              // the window is created off screen
    int detached;
    char exe_dir[MAXP];
    char ini_path[MAXP];
    char default_def[MAXP];
    Settings S;

    Doc doc;
    unsigned gen_edit, gen_checked;
    int checking;               // a check is running
    ScdCompiled* cur;           // latest compile
    ScdCompiled* good;          // latest compile without errors
    LiveRdt live;
    int cur_ok;                 // cur compiled without errors

    wchar_t* wtext;             // editor text as UTF-16 with LF
    int wlen;
    unsigned wtext_gen;
    unsigned char* cls;         // class of every character
    unsigned short* applied;    // style last applied to every character
    int applied_n;
    int* line_start;            // start index of each line
    int n_lines;

    int dark;
    int in_set;
    int closing;                // the main window is being closed
    int cmd_result;
    wchar_t findbuf[256];
    wchar_t replbuf[256];
    FINDREPLACEW fr;
    HWND find_dlg;
    UINT find_msg;
    ScdDiagList diags;          // shown in Problems
    int answer;                 // test mode: 1 yes, 0 no, 2 cancel
    int force_close;            // test mode: the driver's final WM_CLOSE does not ask about unsaved changes
    char test_log_path[MAXP];
    long hl_ms_max;             // slowest highlight pass in ms
    int n_fn;
    OutFn* fn;
} App;

extern App A;

/* colours */
enum
{
    C_TEXT,
    C_KEYWORD,
    C_OPCODE,
    C_PRED,
    C_CONST,
    C_SCRIPT,
    C_LABEL,
    C_NUMBER,
    C_COMMENT,
    C_PREPROC,
    C_UNKNOWN,
    C_STRING,
    C_NCLASS
};

#define ST_ERR 0x100
#define ST_WARN 0x200
#define ST_BRACKET 0x400
#define ST_BAD_BRACKET 0x800
#define ST_UNKNOWN 0xFFFF

/* ------------------------------------------------------------------------------- scd_ui.c */

/*
    shows a message box, the dark one when the dark theme is on; in the automation mode it logs the box
    and answers from App.answer

    text     message
    caption  title
    flags    MessageBox flags
    returns  the button id pressed
 */
int ui_msg(const char* text, const char* caption, UINT flags);
void out_printf(const char* fmt, ...);
void out_clear(void);
void status_set(int part, const char* text);

/*
    shows the position of the caret (the end of a selection) in the line and column part
 */
void status_caret(void);
void status_refresh(void);
const wchar_t* status_check_text(void);

/*
    empties the document and drops the compile of the previous one, whose sizes and bytes belong to another script
 */
void doc_clear(void);
int doc_compare(void);
unsigned long long file_mtime(const char* path);
int gui_main(int argc, char** argv);
const char* ui_ext(const char* path);
int ui_stricmp_ext(const char* path, const char* ext);
extern HWND g_modeless;

/*
    finds the command a key press runs, for the automation mode

    vk       virtual key
    ctrl     nonzero when Ctrl is down
    shift    nonzero when Shift is down
    returns  the command id, 0 when none
 */
int accel_lookup(int vk, int ctrl, int shift);
LRESULT test_dispatch(WPARAM wp, LPARAM lp);
void dlg_verify_message(WPARAM wp, LPARAM lp);
const char* ed_mark_message(int pos);
int ed_shift(void);
COLORREF ed_color(int what);
COLORREF ed_class_color(int cls);
void dlg_close_modeless(void);
int dpi_of(void);

/*
    sets the default header directory to ..\..\Bio2\locale next to the executable
 */
void make_default_def(void);
void tb_state_update(void);

/*
    marks the activity bar items whose panel is open
 */
void rail_update(void);

/*
    hides every control of the left pane, or of the bottom panel, when it is closed
 */
void pn_hide_left(void);
void pn_hide_bottom(void);
extern volatile LONG g_verify_running;
extern int g_verify_total, g_verify_fail;
void status_msg(const char* fmt, ...);

/*
    tests whether a UTF-8 string fits a wide buffer; u8w and wu8 never cut a string short, one that does
    not fit becomes empty, so a path is either whole or refused

    s        UTF-8 string
    cap      capacity of the wide buffer in characters, terminator included
    returns  nonzero when it fits
 */
int u8w_fits(const char* s, int cap);
void u8w(const char* s, wchar_t* w, int cap);
void wu8(const wchar_t* w, char* s, int cap);
char* w_to_u8(const wchar_t* w, int wlen, int* outlen);
wchar_t* u8_to_w(const char* s, int len, int* outlen);
int dp(int v);
void layout(void);
void check_schedule(void);
void check_now(void);
void doc_update_title(void);
int doc_new(void);

/*
    opens an .rdt, .scd, .c, .h or .txt file after asking about unsaved changes

    path     file to open
    returns  nonzero when it was opened
 */
int doc_open(const char* path);
int doc_save(void);
int doc_save_as(const char* path, const char* kind, const char* base);
int doc_export(const char* kind, const char* path);

/*
    offers to save unsaved changes before they are replaced

    returns  1 when the caller may go on, 0 when the user cancelled or the save failed
 */
int doc_confirm_discard(void);
void doc_revert(void);
void settings_load(void);
void settings_save(void);
void apply_settings(void);
void apply_theme(void);
void cmd_dispatch(int id);
int cmd_by_name(const char* name);
void goto_line_col(int line, int col, int len);
void show_floc_report(int modal);
void format_floc_report(char* out, size_t cap);
const char* path_name(const char* p);
void path_dir(const char* p, char* out, size_t cap);
int file_read(const char* path, unsigned char** data, long* n);
int file_write_atomic(const char* path, const void* data, long n);

/*
    runs the round trip of every .RDT of a folder on a worker thread and reports in a modeless dialog

    dir  folder holding the rooms
 */
void verify_folder(const char* dir);

int get_dirty(void);
int reload_headers(void);
void recent_add(const char* path);
void menu_refresh(void);
int pump_messages_once(void);
void options_dialog(void);

/*
    moves an include directory one place up or down

    s        settings holding the list
    idx      index of the directory
    dir      -1 up, 1 down
    returns  the new index, idx when it cannot move
 */
int settings_move_include(Settings* s, int idx, int dir);

/*
    at start, when the headers are not found, says where scd looked; for the game headers it offers to
    choose their folder, the script headers belong beside scd.exe or in an include directory
 */
void headers_prompt(void);
void goto_dialog(void);
void goto_script_dialog(void);
void about_dialog(void);
void shortcuts_dialog(void);

/*
    shows the dark-theme message box: buttons, icon, sound, default button and Esc behaviour of MessageBoxW
    for the flags scd uses; in the automation mode it stays open modeless until close-dialog

    text     message
    caption  title
    flags    MessageBoxW flags
    returns  the button id pressed
 */
int message_dialog(const wchar_t* text, const wchar_t* caption, UINT flags);

/* ----------------------------------------------------------------------------- scd_dark.c */

int dark_main_message(HWND h, UINT m, WPARAM wp, LPARAM lp, LRESULT* res);
void dark_popup_theme(HWND list);
void dark_apply(void);
void dark_dialog(HWND h);

/* ------------------------------------------------------------------------------ scd_edit.c */

int ed_create(HWND parent);
void ed_destroy(void);
void ed_layout(int x, int y, int w, int h);
char* ed_get_utf8(int* len);
void ed_set_utf8(const char* text, int len);
void ed_set_font(void);
void ed_apply_theme(void);
void ed_highlight(int full);
void ed_set_marks(void);
void ed_select(int a, int b);
void ed_goto(int line, int col, int len);
int ed_caret_line(int* col);
int ed_line_count(void);
int ed_get_modify(void);
void ed_set_modify(int m);
void ed_zoom(int delta);
void ed_word_wrap(int on);
void ed_focus(void);
void ed_find_command(int id);
void ed_handle_findmsg(LPARAM lp);
void ed_cmd(int id);
void ed_insert_snippet(int id);
void ed_insert_call(const char* op);
void ed_insert_text_at_caret(const char* text);
void ed_new_script(int event);
void ed_paint_gutter(HDC dc, RECT* rc);
int ed_gutter_width(void);
int ed_line_changed(int line);
void ed_click_gutter(int y, int drag);
int ed_screen_pos(int line, POINT* pt);
void ed_popup_capture_list(HWND* out, int max, int* n);
void ed_show_complete(int manual);
void ed_show_sighelp(void);
void ed_hover_at(int x, int y);
int ed_word_at(int pos, int* a, int* b);
void ed_caret_changed(void);
void ed_text_changed(void);
void ed_scrolled(void);
int ed_status_help(char* out, size_t cap);
int ed_op_at_caret(char* name, size_t cap);
void ed_type_text(const wchar_t* w);
void ed_key_spec(const char* spec);
int ed_complete_visible(void);
void ed_complete_items(char* out, size_t cap);
void ed_clear_squiggles(void);
void ed_tom_check(char* out, size_t cap);

/* editor internals shared with scd_assist.c */
const wchar_t* ed_text(int* len);
int ed_sel(int* a, int* b);
int ed_line_of(int pos);
int ed_line_start(int line);
int ed_line_len(int line);
int ed_cls_at(int pos);
void ed_replace_range(int a, int b, const wchar_t* w, int wl);
void ed_set_sel(int a, int b);
int ed_indent_width(int line);
void ed_headers_changed(void);
int ed_is_const_name(const char* name);
int ed_assist_key(WPARAM wp);
void ed_assist_char(wchar_t c);
void ed_assist_hide(void);
void ed_assist_hover_hide(void);
void ed_assist_create(HWND parent);
void ed_assist_theme(void);
int ed_find(const char* what, int match_case, int down);
int ed_replace(const char* what, const char* with, int all);
void ed_assist_selchange(void);
void ed_assist_mouse(int x, int y);
int ed_assist_state(const char* what, char* out, size_t cap);

/* ----------------------------------------------------------------------------- scd_panes.c */

void pn_create(HWND parent);
void pn_layout_left(RECT* rc);
void pn_layout_bottom(RECT* rc);
void pn_show_left(int tab);
void pn_show_bottom(int tab);
void pn_apply_font(void);
void pn_apply_theme(void);
void pn_headers_loaded(void);
void pn_check_done(void);
void pn_update_outline(void);
void pn_follow_caret(void);
void pn_select_problem(int row);
void pn_next_problem(int dir);
void pn_bytes_update(void);

/*
    fills the Bytes pane again only when what it shows is out of date
 */
void pn_bytes_flush(void);
void pn_bytes_follow_caret(void);
void pn_fill_problems(void);
void pn_output_append(const char* text);
void pn_output_clear(void);
char* pn_output_text(void);
int pn_notify(NMHDR* h, LRESULT* res);
int pn_command(WPARAM wp, LPARAM lp);
void pn_context_menu(HWND from, int x, int y);
void pn_op_select(const char* name);
void pn_opcodes_insert_selected(void);
void pn_outline_scan(void);
int pn_problem_count(int sev);
void pn_dump(const char* what, const char* path);
char* pn_hex_dump_text(void);
int pn_outline_find(const char* name, int* bytes);
int pn_fn_at_line(int line);
int pn_outline_count(void);
void pn_tab_labels(void);
int pn_problem_row_count(void);
void pn_problem_row(int row, int* line, int* col, char* msg, size_t cap);
int pn_probe_state(const char* what, char* out, size_t cap);
void pn_filter_ops(const char* text);

/* ------------------------------------------------------------------------------ scd_floc.c */

typedef struct
{
    unsigned size, sector, high, sum;
    char name[96];
} FlocEnt;

#define FLOC_USA    1
#define FLOC_JAPAN  2
#define FLOC_ITALY  3
#define FLOC_GERMANY 4
#define FLOC_FRANCE 5
#define FLOC_SPAIN  6
#define FLOC_UK     7

typedef struct
{
    const char* path;           // the room file
    const char* origin;         // the room it was opened or spliced from, or ""
    int region;                 // region setting: 0 auto, FLOC_USA, FLOC_JAPAN, FLOC_ITALY, FLOC_GERMANY, FLOC_FRANCE, FLOC_SPAIN, FLOC_UK
    int disc;                   // disc setting: 0 auto, 1 Leon, 2 Claire
    int match;                  // floc_match_region of the room as opened
} FlocWhere;

/*
    finds the floc entry of a room

    defdir     header directory
    where      what is known about the room
    out        receives the entry
    disc_name  receives "LEON" or "CLAIRE", prefixed with "ja-jp ", "it-it ", "de-de ", "fr-fr ", "es-es " or
               "en-gb " for those tables
    cap        size of disc_name
    assumed    receives 1 when nothing told the region and USA was taken
    returns    nonzero when the entry was found
 */
int floc_lookup(const char* defdir, const FlocWhere* where, FlocEnt* out, char* disc_name, size_t cap, int* assumed);

/*
    finds the region whose table alone lists this room with this size and sum

    defdir    header directory
    rdt_path  the room file
    size      size of the room
    sum       checksum of the room
    returns   the region, 0 when none or several do
 */
int floc_match_region(const char* defdir, const char* rdt_path, unsigned size, unsigned sum);
void floc_reset(void);

/* ------------------------------------------------------------------------------ scd_test.c */

int test_command(const char* line, char* msg, size_t cap);
int png_write(const char* path, const unsigned char* bgra, int w, int h);
int screenshot(const char* path, const char* which);
void test_start_driver(const char* script);

#endif      // SCD_GUI_H
