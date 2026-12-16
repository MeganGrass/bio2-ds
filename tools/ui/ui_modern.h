/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\ui\ui_modern.h
 */

/*
    The look shared by msg.exe and scd.exe: the colours of both themes, anti-aliased rounded rectangles,
    the activity bar on the left side, the rounded toolbar widget, and the rounded painting of tab controls,
    combo boxes and push buttons. Each program tells the module its theme and DPI with ui_set_look; all
    sizes below are given at 96 dpi and scaled there.
*/

#ifndef UI_MODERN_H
#define UI_MODERN_H

#include <windows.h>

#define UI_RADIUS 8             // corner radius of a panel card
#define UI_PAD 6                // space between the edge of a card and the control on it
#define UI_GAP 6                // space between two cards
#define UI_RAIL_W 56            // width of the collapsed activity bar
#define UI_RAIL_OPEN_W 196      // width of the activity bar with labels
#define UI_TOOLBAR_H 44         // height of the row that holds the toolbar widget

#define UI_WM_RELAYOUT (WM_APP + 40)    // to a window from ui_relayout: place the controls

typedef enum
{
    UI_C_WINDOW,                // behind the cards, the menu bar and the status bar
    UI_C_CARD,                  // panels, lists and editors
    UI_C_WIDGET,                // toolbar widget, combo boxes and buttons
    UI_C_HOT,                   // under the mouse, and the selected tab
    UI_C_DOWN,                  // pressed
    UI_C_BORDER,
    UI_C_TEXT,
    UI_C_DIM,                   // disabled or inactive
    UI_C_ACCENT,
    UI_C_COUNT
} UiColor;

typedef struct
{
    int id;                     // command sent with WM_COMMAND; 0 makes a separator
    wchar_t glyph;              // code in the Segoe icon font; 0 for none
    const wchar_t* label;       // shown in the toolbar widget and in the opened activity bar
    const wchar_t* tip;         // tooltip
    int bottom;                 // activity bar only: placed against the bottom edge
} UiItem;

/*
    sets the theme and scale every paint of the module uses

    dark      nonzero for the dark theme
    dpi       dots per inch of the window
 */
void ui_set_look(int dark, int dpi);

/*
    gets a colour of the current theme

    c         colour index
    returns   colour
 */
COLORREF ui_color(UiColor c);

/*
    scales a size given at 96 dpi

    v         size at 96 dpi
    returns   size in pixels
 */
int ui_px(int v);

/*
    fills an anti-aliased rounded rectangle and draws its one pixel outline

    dc        device context
    r         rectangle in pixels
    radius    corner radius in pixels
    fill      inside colour
    line      outline colour; equal to fill for none
 */
void ui_round(HDC dc, const RECT* r, int radius, COLORREF fill, COLORREF line);

/*
    draws the card a control sits on

    dc        device context
    r         rectangle of the card
 */
void ui_card(HDC dc, const RECT* r);

/*
    asks Windows 11 for rounded corners of a top-level or popup window; earlier versions ignore it

    h         window
    popup     nonzero for the smaller radius of menus and drop-down lists
 */
void ui_round_window(HWND h, int popup);

/*
    creates an activity bar (vertical) or a toolbar widget (horizontal); a click sends WM_COMMAND with the
    item id and the handle of the bar to the parent

    parent    parent window
    inst      module instance
    ctl_id    control id
    items     items; the array must live as long as the window
    count     number of items
    vertical  nonzero for the activity bar
    returns   window, or NULL
 */
HWND ui_bar_create(HWND parent, HINSTANCE inst, int ctl_id, const UiItem* items, int count, int vertical);

/*
    enables or disables an item

    h         bar
    id        item id
    on        nonzero to enable
 */
void ui_bar_enable(HWND h, int id, int on);

/*
    marks an item as active: the panel it stands for is open

    h         bar
    id        item id
    on        nonzero to mark
 */
void ui_bar_check(HWND h, int id, int on);

/*
    shows or hides the labels of a vertical activity bar; the parent places it again with ui_relayout

    h         bar
    expanded  nonzero for icons and labels
 */
void ui_bar_expand(HWND h, int expanded);

/*
    Sends window UI_WM_RELAYOUT and paints it whole while a copy of the old picture covers it, so that a change
    of the panes appears in one step, with no half painted state in sight.

    window    top level window
 */
void ui_relayout(HWND window);

/*
    Handles the editing keys Windows controls lack: Ctrl+A, C, X, V, Backspace and Delete (whole words) in
    edit controls, Ctrl+A and Ctrl+C in list views. Rich edit controls handle their own.

    focus     control with the keyboard
    vk        virtual key
    ctrl      nonzero when Ctrl is down
    shift     nonzero when Shift is down
    returns   1 when the key was handled
 */
int ui_edit_key(HWND focus, unsigned vk, int ctrl, int shift);

/*
    ui_edit_key for a message of the queue, before the dialog and accelerator translation

    msg       message just taken from the queue
    returns   1 when handled: do not translate or dispatch it
 */
int ui_edit_message(const MSG* msg);


/*
    gives the width a bar wants

    h         bar
    returns   width in pixels
 */
int ui_bar_width(HWND h);

/*
    shows an item as hot or pressed without the mouse, for screenshots of the automation mode

    h         bar
    index     item index; -1 for none
    pressed   nonzero for the pressed look
    returns   0 when there is no such item or it is a separator
 */
int ui_bar_show_state(HWND h, int index, int pressed);

/*
    names the colour behind the rounded corners of a combo box or button; the default is UI_C_WINDOW

    control   hooked control
    back      colour of what it sits on
 */
void ui_set_back(HWND control, UiColor back);

/*
    paints a tab control as a row of rounded pills

    h         tab control
    dc        device context
    rc        client rectangle
    hot       item under the mouse, -1 for none
 */
void ui_paint_tabs(HWND h, HDC dc, const RECT* rc, int hot);

/*
    makes a drop-down list combo box paint itself rounded, with a rounded drop-down

    combo     combo box of style CBS_DROPDOWNLIST
 */
void ui_hook_combo(HWND combo);

/*
    makes a push button paint itself rounded

    button    push button
 */
void ui_hook_button(HWND button);
/*
    puts a rounded box around a single line edit control, in place of its border

    edit      edit control
 */
void ui_hook_field(HWND edit);

#endif      // UI_MODERN_H
