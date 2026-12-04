/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\MEM_MAP.H
 */

#ifndef MEM_MAP_H
#define MEM_MAP_H

#include "TYPES.H"

// fixed RAM addresses; many buffers share or overlap an address

// base of the cached RAM segment (KSEG0)
#define KSEG0_BASE            0x80000000                       // ORed onto a 24-bit address to rebuild a RAM pointer

// end of the 2 MB of RAM
#define RAM_END               ((ULONG*)0x80200000)             // initial value of the LOADTASK.C pointer cells

// scratchpad memory (0x400 bytes)
#define ScratchPad            ((UCHAR*)0x1F800000)
#define SPAD_STACK_TOP        0x1F8003FC                       // initial stack pointer while the stack is in the scratchpad

// shared load buffers
#define RDTFile               0x8011A000                       // free work area base and TIM/table loads; stage overlays also load here
#define BSSFile               0x80190000                       // no code uses this name; same address as BG_BS_BUF
#define TIMFile               0x80198000                       // 320x240 TIM buffer and general load buffer
#define LZin                  0x80198000                       // no code uses this name; same address as TIMFile
#define LZout                 0x801A5800                       // no code uses this name; same address as BG_TIM_BUF
#define PLDFile               0x801BFA14                       // PLD buffer; the font TIM also loads here
#define VBFile                0x801BFA14                       // VB buffer, same address as PLDFile
#define Pl_model_copy_buf     ((UCHAR*)0x801CD414)             // player model copy, at PLDFile + 0xDA00

// stored pointer values beyond the 2 MB of RAM
#define LOADTASK_UNKNOWN_ADDR ((ULONG*)0x80703B50)             // LOADTASK.C pUnknown
#define PL_ROUTINE_SLOT8_WORD 0x80700FB8                       // PLAYER.C Pl_routine_0 slot 8

// initial stack tops of the three task threads
#define TASK0_STACK_TOP       0x801FFB00
#define TASK1_STACK_TOP       0x801FF400
#define TASK2_STACK_TOP       0x801FED00

// enemy overlay load area: two 0xD000-byte banks
#define EM_OV_LOAD_BASE       ((UCHAR (*)[0xD000])0x80100000)

// enemy and parts work built from the free work area must end below this; same address as BG_BS_BUF
#define EM_WORK_LIMIT         0x80190000

// SUB.C: TMD texture records
#define TMD_TEX_END           0x8018FFF0                       // end of the block the records are copied to

// MAIN.C: background decoding (Bg_draw)
#define BG_BS_BUF             0x80190000                       // BS chunk
#define BG_BS_INFO_BASE       0x8018FFF8                       // BG_BS_BUF - 8; no code uses this name
#define BG_IMG_BUF            0x80198000                       // decoded image strip, then a copy of the drawn background
#define SCRL_BUF              ((ULONG*)0x80198000)             // scroll buffer, paired with the room scroll buffer
#define BG_DCT_IN_BUF         0x80199E00                       // MDEC input
#define BG_TIM_BUF            0x801A5800                       // decompressed TIM

// CONFIG.C
#define CNF_PAL_BUF           ((ULONG*)0x801A8220)             // CONFIG.TIM second CLUT row, which follows its 128x256 image

// DIESPR.C: death screen
#define Die_spr_work          ((UCHAR*)0x801AD000)             // DIESPR work (pDiespr)
#define Die_vh_src            ((UCHAR*)0x801A4220)             // death sound VH, 0xC68 bytes
#define Die_vb_buf            ((UCHAR*)0x801A4E88)             // death sound VB, which follows the VH in DIEDxx.DIE

// DOOR.C and DOOR_EX.C
#define DOOR_DATA_ADDR        ((DOOR_DATA_BUF*)0x801A1000)     // door texture load; the door sound loads just below it
#define DOOR_MEM_ADDR         ((DOOR*)0x801BD000)              // DOOR block, followed by 10 DOOR_WORK slots
#define DOOR_SND_HEAD_ADDR    ((DOOR_SND_HEAD*)0x801FB700)     // EDT/VH staging block; SND.C also uses it as pEdt_adr[0]
#define DOOR_EX_DATA_ADDR     ((UCHAR*)0x80190000)             // clear screen file buffer

// ENDING.C
#define ENDING_LOAD_BUF       ((UCHAR*)0x8012A000)             // END00.TIM or END19.TIM, then ROOM800.SND over it

// ESP.C
#define ESP_CORE_BUF          ((UCHAR*)0x801FC400)             // CORE00.ESP

// MOVIE.C: frame buffers, chosen by MOVIE_TBL Work_top
#define MOVIE_FRAME_BUF0      ((ULONG*)0x80198000)             // Work_top 0
#define MOVIE_FRAME_BUF1      ((ULONG*)0x8014FC20)             // Work_top 1

// OPENING.C: TIM buffers for Opening_init and the timelines
#define OPENING_TEX_BUF       ((ULONG*)0x8011A000)             // OPEN10, OPEN12 and OPEN13
#define Opening_scene_tim_buf ((ULONG*)0x8013F814)             // OPEN11 and OPEN14, 0x25800 bytes
#define Opening_tim_load_buf  ((ULONG*)0x80165028)             // OPEN00 to OPEN04; the largest, OPEN01, is 0x25C20 bytes
#define OPENING_BG_BUF        ((ULONG*)0x80198000)             // background image buffer

// RESULT.C
#define RESULT_FREE_WORK_BASE ((UCHAR*)0x80160000)             // free work area once the BGM fade-out ends
#define RESULT_SAVE_INIT_SRC  ((ULONG*)0x8011C5F8)             // 0x798-byte initial SaveData inside the loaded INIT_TBL.DAT

// SELECT.C
#define SELECT_HEAP_BASE      ((ULONG*)0x80100000)             // work heap; SELECT_W.TIM is also loaded here

// SND.C: sound header and sequence buffers
#define Bgm_sub_vh_buf        ((UCHAR*)0x801ECE00)             // sub BGM VH/seq
#define Bgm_main_vh_buf       ((UCHAR*)0x801F2E00)             // main BGM VH/seq
#define Enemy_edt_buf         ((UCHAR*)0x801F8E10)             // enemy EDT/VH, up to 0xEA8 bytes
#define Core_edt_buf          ((UCHAR*)0x801F9D10)             // core EDT/VH
#define Arms_edt_buf          ((UCHAR*)0x801FAA00)             // arms EDT/VH, also the death sound VH

// STATUS.C and ST_SUBxx.C
#define St_img_buf            ((ULONG*)0x80198000)             // CD load buffer
#define St_sprt_a             ((UCHAR*)0x8019C000)             // SPRT pool
#define St_item_img           ((UCHAR*)0x8019C000)             // item images, 0x4B0 bytes per item id
#define St_tmd_a              ((UCHAR*)0x8019C300)             // file book model data, 0x64C bytes
#define St_tmd_b              ((UCHAR*)0x8019C94C)             // file page model data, 0x8C bytes
#define St_tmd_c              ((UCHAR*)0x8019C9D8)             // model work
#define St_load_buf           ((UCHAR*)0x801A0000)             // overlay CD/TIM load buffer
#define St_item_tbl           ((UCHAR*)0x801A21A0)             // item icon images passed to Set_item
#define St_load_buf2          ((UCHAR*)0x801A8220)             // second TIM, at St_load_buf + 0x8220
#define St_tim_buf2           ((ULONG*)0x801A8820)             // TIM uploaded by Status_init_m
#define St_pltex_buf          ((ULONG*)0x801B5000)             // VRAM save buffer for St_pltex_operation

// status screen primitive pools
#define St_prim_a             ((POLY_FT4*)0x80198000)          // item box textured quads
#define St_prim_e             ((SPRT*)0x80198100)              // ECG sprites
#define St_prim_f             ((LINE_F2*)0x80198180)           // ECG trace lines
#define St_face_sprt          ((SPRT*)0x80198700)              // face
#define St_prim_b             ((POLY_F4*)0x80198800)           // item box flat quads
#define St_face_sprt2         ((SPRT*)0x80198A00)              // sub player face
#define St_frame_f4           ((POLY_F4*)0x80198C00)           // frame quads
#define St_frame_sprt         ((SPRT*)0x80198C80)              // frame sprites
#define St_prim_c             ((LINE_F2*)0x80199000)           // item box lines
#define St_prim_d             ((SPRT*)0x80199200)              // item box and wall tile sprites
#define St_num_sprt           ((SPRT*)0x80199600)              // numbers
#define St_equip_sprt         ((SPRT*)0x8019A600)              // equip slot
#define St_itemlist_sprt      ((SPRT*)0x8019AC00)              // item list
#define St_message_f4         ((POLY_F4*)0x8019B200)           // message quads
#define St_message_sprt       ((SPRT*)0x8019B280)              // message sprites
#define St_menu0_sprt         ((SPRT*)0x8019B800)              // menu 0
#define St_menu1_sprt         ((SPRT*)0x8019BA00)              // menu 1
#define St_cursol0_sprt       ((SPRT*)0x8019BC00)              // cursor 0
#define St_cursol1_sprt       ((SPRT*)0x8019BD00)              // cursor 1
#define St_pool_c000          ((ST_POOL_C000*)0x8019C000)      // item picture quads or file select arrows
#define St_pool_c100          ((SPRT*)0x8019C100)              // file screen sprites
#define St_itp_sprt           ((SPRT*)0x8019C200)              // item picture sprites
#define St_itemget_sprt       ((SPRT*)0x8019C228)              // item get sprites
#define St_sprt_b             ((SPRT*)0x8019D000)              // map sprites

// TITLE.C
#define TITLE_FREE_WORK_BASE  ((UCHAR*)0x8011A000)             // free work area, reset by Init_tbl_load
#define TITLE_BG_WORK_BUF     ((ULONG*)0x80132420)             // TIT_BG.TIM, kept for Title_bg_reload
#define TITLE_ROOM_SND_BUF    ((UCHAR*)0x80168000)             // ROOM800.SND
#define TITLE_INIT_TBL_BUF    ((UCHAR*)0x8018D270)             // INIT_TBL.DAT, ends at 0x80190000
#define TITLE_PRIM_BUF        ((SPRT2*)0x8018F040)             // Title_prim primitive buffer (Prim_work_buf)

#endif      // MEM_MAP_H
