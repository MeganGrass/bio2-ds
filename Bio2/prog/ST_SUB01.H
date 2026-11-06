/*
 * ST_SUB01.H - Status screen and item box prototypes and buffers
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\ST_SUB01.H
 */
#ifndef ST_SUB01_H
#define ST_SUB01_H
// D:\Bio2\prog\ST_SUB01.H
#include "TYPES.H"


/* Status screen sub-module 01: the item selection screen (St_select_*, Exchange_item) and the item box
 * (St_init_itembox, St_disp_itembox). */
extern VOID St_init01(VOID);
extern VOID St_main01(VOID);
extern VOID St_select_menu_m(VOID);
extern VOID St_select_item_m(VOID);
extern VOID Exchange_item(VOID);
extern VOID St_init_itembox(VOID);
extern VOID St_disp_itembox(VOID);

/* Ibox tables are function-local statics in ST_SUB01.C (St_main01, St_init_itembox,
   St_disp_itembox), each used by one function only; no header copies. */

/* DS 0x8019C000: item image buffer, 0x4B0 bytes per item id */
#define St_item_img		((UCHAR *)0x8019c000)
/* Item box cursor globals, defined in ST_SUB01.C. DS allocates each one once with the common symbols (St_init01 and
 * St_disp_itembox use the same address), so they are not per-file statics. */
extern SHORT Move_x;		// 0x800d4cd0 (halfword in binary)
extern USHORT sw;		// 0x800d766c (halfword in binary)


#endif /* ST_SUB01_H_H */
