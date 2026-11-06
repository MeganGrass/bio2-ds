/*
 * STAGE6.H - Stage 6 overlay work-data externs
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\STAGE6.H
 */
#ifndef STAGE6_H
#define STAGE6_H
#include "TYPES.H"
#include "SUB.H"
// D:\Bio2\prog\STAGE6.H
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif


/* Stage 6 setup routine and its data tables (defined in STAGE6.C). Sizes in the trailing comments are bytes. */
extern VOID Stage6(VOID);
extern USHORT Bs_size6[24][16];		// 8011B650		// 768 bytes
extern UCHAR Bs_check_sum6[24][16];		// 8011B950		// 384 bytes
extern USHORT Xa_sector06[66][3];		// 8011BAD0		// 396 bytes

/* Overlay work data used by STAGE6.C (addresses are STAGE6 overlay RAM, 8011xxxx) */
extern UCHAR Stage6_poly_tbl[];		// 8011B514		// 10 bytes per entry: tpage, clut, uv, size
extern UCHAR *Stage6_msg_ptr_tbl[];		// 8011B378		// message line pointers
extern UCHAR Stage6_msg_buf_w[];		// 8011BC78		// message print buffer
extern UCHAR Stage6_rnd_tbl[];		// 8011B640		// random clut index table
extern UCHAR Stage6_msg_len_tbl[];		// 8011B3C8		// chars per message line
extern USHORT Stage6_file_tbl[];		// 8011B648		// CD file numbers
extern UCHAR Stage6_obj_tbl[];		// 8011B5A0		// flash object table (8 bytes per entry)
extern UCHAR *Stage6_obj_adr_top;		// 8011BCF0		// current object table pointer
extern ULONG Stage6_flash_flg;		// 8011BC64		// visibility bits for flash
extern USHORT Stage6_flash_timer_end;		// 8011BCDE		// flash sequence frame counter
extern SHORT Stage6_object_num;		// 8011BCDA		// number of objects (DS lh/sh)
extern USHORT Stage6_flash_ph_0;		// 8011BCA2		// 0: timed sequence, 1: random flicker (DS lhu/sh)
extern UCHAR Stage6_rnd_clut_p;		// 8011BCE0		// random clut index
extern UCHAR Stage6_rnd_prev_0;		// 8011BCA4		// previous random clut index
extern SHORT Stage6_fade_step_mode;		// 8011BC6C		// fade step
extern SHORT Stage6_fade_value;		// 8011BCD2		// fade value
extern UCHAR Stage6_fade_num_0;		// 8011BCA0		// Fade_status id
extern UCHAR Stage6_exit_req_type;		// 8011BC62		// exit requested
extern UCHAR Stage6_dmy_type;		// 8011BC60		// unreferenced; PSYLINK common key 3 (keeps the two 1-byte commons after it in place)
extern UCHAR Stage6_cut_sel_0;		// 8011BC61		// next cut number
extern LIGHT_CUT_DATA *Stage6_light_bak_w;		// 8011BCE8		// saved room light data
extern ULONG Stage6_msg_state_type0;		// 8011BCD4		// message state machine (DS lw/sw)
extern ULONG Stage6_msg_timer;		// 8011BC9C		// message char timer (DS lw/sw, unsigned compares)
extern ULONG Stage6_mess_line;		// 8011BC98		// message line index (DS lw/sw)
extern ULONG Stage6_msg_chr_t;		// 8011BC70		// char index in line (DS lw/sw)
extern ULONG Stage6_msg_cnt;		// 8011BCF8		// loop index for message draw (DS lw/sw)
extern UCHAR Stage6_msg_bs;		// 8011BCE4		// message table base
extern ULONG Stage6_msg_idx_a;		// 8011BC68		// message length table index (DS lw/sw; runs past 255)
extern LONG Stage6_f_cnt;		// 8011BCA8		// frame counter (DS lw/sw)
extern UCHAR Stage6_unused_bcdc_min;		// 8011BCDC		// unused in source
extern UCHAR Stage6_unused_bcd8_end0;		// 8011BCD8		// unused in source
extern UCHAR Stage6_unused_bcec;		// 8011BCEC		// unused in source
extern UCHAR Stage6_data_tail[4];		// 8011BC5C		// retail: initialised {0x06,0x4f,0x6c,0x64}, no code reads it
extern UCHAR Stage6_dmy_b[34];		// 8011BCB0		// unreferenced; PSYLINK common key 160 (4-byte align gap precedes it, see STAGE6.C)
extern ULONG Stage6_unused;		// 8011BCF4		// unreferenced; PSYLINK common key 298
extern USHORT Stage6_unused_bce2;		// 8011BCE2		// unused in source (DS sh)
extern USHORT Stage6_unused_bc6e_id0;		// 8011BC6E		// unused in source

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

/* DS 0x80010804 (Stage6_main_ptr): stage main hook word in the image, set in STAGE6.C */
extern CODE_PTR Stage6_main_ptr;

#endif /* STAGE6_H_H */
