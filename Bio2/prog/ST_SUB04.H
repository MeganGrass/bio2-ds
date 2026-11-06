/*
 * ST_SUB04.H - Status screen display routine prototypes
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\ST_SUB04.H
 */
#ifndef ST_SUB04_H
#define ST_SUB04_H
// D:\Bio2\prog\ST_SUB04.H
#include "TYPES.H"
#include "GAME.H"


/* Status screen display routines (ST_SUB04.C). Each St_init_disp_* sets up the sprites or primitives for a
 * panel once, and the matching St_disp_* draws it every frame. print_num draws the number sprites. */
extern VOID St_init_disp_num(VOID);
extern VOID St_disp_num(VOID);
extern ULONG print_num(register SPRT *sp, register ULONG in, register ULONG pos, register ULONG mode);
extern VOID St_init_disp_cursol0(VOID);
extern VOID St_disp_cursol0(register ULONG type);
extern VOID St_init_disp_cursol1(VOID);
extern VOID St_disp_cursol1(register ULONG type);
extern VOID St_init_disp_face(VOID);
extern VOID St_disp_face(VOID);
extern VOID St_init_disp_message(VOID);
extern VOID St_disp_message(VOID);
extern VOID St_init_disp_frame(ULONG type);
extern VOID St_disp_frame(ULONG type);
extern VOID St_init_disp_menu0(VOID);
extern VOID St_disp_menu0(VOID);
extern VOID St_init_disp_menu1(register ULONG ctype, register ULONG wtype);
extern VOID St_disp_menu1(register ULONG wtype);
extern VOID St_init_disp_itemlist(VOID);
extern VOID St_disp_itemlist(VOID);
extern VOID St_init_disp_equip(VOID);
extern VOID St_disp_equip(VOID);
extern VOID St_init_disp_wall(VOID);
extern VOID St_disp_wall(VOID);
extern VOID St_init_disp_ECG(VOID);
extern VOID St_disp_ECG(register ULONG type);
extern VOID St_init_disp_itp(register ULONG type);
extern VOID St_disp_itp(register ULONG type);
extern VOID St_init_disp_filesel(VOID);
extern VOID St_disp_filesel(VOID);
extern VOID St_init_disp_file(VOID);
extern VOID St_disp_file(VOID);
extern VOID ST_Om_trans(VOID);
extern VOID model_disp(register MODEL_WORK *pOm, register ULONG type, register ULONG no);

/* DS 0x800D6C20 / 0x800D6BF0: end-of-list primitive tables */
/* DS 0x800CBC28: frame counter for the itp animation */
/* DS 0x8019A600..0x8019C200: SPRT pools per display section (one SPRT = 0x14 bytes) */
/* St_equip_sprt: SPRT pool at DS 0x8019a600, Equip sprites: 7 x 2 written by St_init_disp_equip */
/* St_num_sprt: SPRT pool at DS 0x80199600, Number sprites: 160 written by St_init_disp_num (buffers interleaved) */
/* St_itemlist_sprt: SPRT pool at DS 0x8019ac00, Item list sprites: 7 x 2 written by St_init_disp_itemlist */
/* St_cursol0_sprt: SPRT pool at DS 0x8019bc00, cursor 0 pool, 3 x 2 sprites */
/* St_cursol1_sprt: SPRT pool at DS 0x8019bd00, cursor 1 pool, 2 x 2 sprites */
/* St_face_sprt: SPRT pool at DS 0x80198700, Face sprites: 13 x 2 written by St_init_disp_face */
/* St_face_sprt2: SPRT pool at DS 0x80198a00, Face sub-sprites: 10 x 2 written by St_init_disp_face */
/* St_menu0_sprt: SPRT pool at DS 0x8019b800, Menu 0 sprites: 8 x 2 written by St_init_disp_menu0 */
/* St_message_f4: POLY_F4 pool at DS 0x8019b200, Message frame polygons: 2 written by St_init_disp_message */
/* St_message_sprt: SPRT pool at DS 0x8019b280, Message sprites: 17 x 2 written by St_init_disp_message */
/* St_menu1_sprt: SPRT pool at DS 0x8019ba00, Menu 1 sprites: up to 9 x 2 written by St_init_disp_menu1 */
/* St_frame_f4: POLY_F4 pool at DS 0x80198c00, Frame polygons: 2 written by St_init_disp_frame */
/* St_frame_sprt: SPRT pool at DS 0x80198c80, Frame sprites: 17 x 2 written by St_init_disp_frame (type != 0) */
typedef union {
	POLY_FT4 ft4[2];		/* itp: two item polygons */
	SPRT sp[4];		/* file select: 2 x 2 sprites */
} ST_POOL_C000;
/* St_pool_c000: ST_POOL_C000 pool at DS 0x8019c000 */
/* St_pool_c100: SPRT pool at DS 0x8019c100, Pool c100 sprites: 8 (see St_disp_file and St_init_disp_file) */
/* St_itp_sprt: SPRT pool at DS 0x8019c200, Itp sprites: 2 written by St_init_disp_itp */
/* St_itemget_sprt: SPRT pool at DS 0x8019c228, Item-get sprites: 8 x 2 written by St_init_disp_itp (type != 0) */
/* DS 0x80198000 .. 0x80199214: ECG / wall primitive pools */
/* St_prim_e: SPRT pool at DS 0x80198100, ECG sprites: 4 (2 per buffer) written by St_init_disp_ECG */
/* St_prim_f: LINE_F2 pool at DS 0x80198180, ECG lines: 32 x 2 written by St_init_disp_ECG */
/* St_prim_d: SPRT pool at DS 0x80199200, SPRT (wall): 2 buffers x 35 sprites, step 2 */


/* Globals defined in ST_SUB04.C */
	extern ECG_POINT Ecg_normal_tbl[80];				// 0x800aaad8
	extern ECG_POINT Ecg_caution0_tbl[80];				// 0x800aab78
	extern ECG_POINT Ecg_caution1_tbl[80];				// 0x800aac18
	extern ECG_POINT Ecg_danger_tbl[80];				// 0x800aacb8
	extern ECG_POINT Ecg_poison_tbl[80];				// 0x800aad58
	extern UCHAR Ecg_col_tbl[5][6];						// 0x800ab160
	extern ECG_POINT* Ecg_line_tbl[5];					// 0x800ab180
#endif /* ST_SUB04_H_H */
