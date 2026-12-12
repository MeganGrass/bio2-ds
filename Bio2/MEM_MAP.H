/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MEM_MAP.H
 */

#ifndef MEM_MAP_H
#define MEM_MAP_H

#include "TYPES.H"

#define KSEG0_BASE            0x80000000                       // ORed onto a 24-bit address to rebuild a RAM pointer
#define KSEG0_DEBUG           ((ULONG*)0x80200000)             // value of the unused TASK_ADDR.C pointers

#define TASK0_STACK_TOP       0x801FFB00                       // task 0 initial stack pointer
#define TASK1_STACK_TOP       0x801FF400                       // task 1 initial stack pointer
#define TASK2_STACK_TOP       0x801FED00                       // task 2 initial stack pointer; free work must stay below it

#define EM_OV_LOAD_BASE       ((UCHAR (*)[0xD000])0x80100000)  // enemy overlay load area: two 0xD000-byte banks
#define EM_WORK_LIMIT         0x80190000                       // enemy and parts work must end below this

#define UNKNOWN_ADDR          ((ULONG*)0x80703B50)             // value of TASK_ADDR.C pUnknown; unreferenced
#define PL_ROUTINE_8          0x80700FB8                       // Pl_routine_0 slot 8; a constant, not a function address

#define SCRATCHPAD            ((UCHAR*)0x1F800000)             // scratchpad memory (0x400 bytes)
#define SPAD_STACK_TOP        0x1F8003FC                       // stack pointer while the stack is in the scratchpad

#define TMD_TEX_END           0x8018FFF0                       // SUB.C: end of the block the TMD records are copied to

#define TEX_TIM_BUF           ((ULONG*)0x8011A000)             // MAIN.C: TEX.TIM, before its VRAM upload
#define BG_BS_BUF             0x80190000                       // BS chunk
#define BG_IMG_BUF            0x80198000                       // decoded image strip, then a copy of the drawn background
#define SCRL_BUF              ((ULONG*)0x80198000)             // scroll buffer; full-screen images load here
#define BG_DCT_IN_BUF         0x80199E00                       // MDEC input
#define BG_TIM_BUF            0x801A5800                       // decompressed TIM

#define CNF_TIM_BUF           ((ULONG*)0x80198000)             // CONFIG.C: CONFIG.TIM, and CORE01.TIM on exit, before their VRAM upload
#define CNF_PAL_BUF           ((ULONG*)0x801A8220)             // CONFIG.TIM second CLUT row, after its 128x256 image

#define DIE_FILE_BUF          ((ULONG*)0x80198000)             // DIESPR.C: DIEDxx.DIE, which starts with the death TIM
#define DIE_SPR_WORK          ((UCHAR*)0x801AD000)             // DIESPR work (pDiespr)
#define DIE_VH_SRC            ((UCHAR*)0x801A4220)             // death sound VH, 0xC68 bytes
#define DIE_VB_BUF            ((UCHAR*)0x801A4E88)             // death sound VB, after the VH in DIEDxx.DIE

#define DOOR_DATA_ADDR        ((DOOR_DATA_BUF*)0x801A1000)     // DOOR.C: door data; the door sound loads just below it
#define DOOR_MEM_ADDR         ((DOOR*)0x801BD000)              // DOOR block, followed by the DOOR_WORK slots
#define DOOR_SND_HEAD_ADDR    ((DOOR_SND_HEAD*)0x801FB700)     // EDT/VH staging block, also pEdt_adr[SE_BANK_DOOR]
#define DOOR_EX_DATA_ADDR     ((UCHAR*)0x80190000)             // DOOR_EX.C: clear screen file buffer

#define ENDING_LOAD_BUF       ((UCHAR*)0x8012A000)             // END00.TIM or END19.TIM, then ROOM800.SND over it

#define ESP_CORE_BUF          ((UCHAR*)0x801FC400)             // CORE00.ESP

#define EX_BATTLE_TIM_BUF     ((ULONG*)0x80198000)             // the Ex_open_tbl TIMs, each before its VRAM upload

#define MOVIE_FRAME_BUF0      ((ULONG*)0x80198000)             // MOVIE.C: frame buffer for Work_top 0
#define MOVIE_FRAME_BUF1      ((ULONG*)0x8014FC20)             // frame buffer for Work_top 1
#ifdef LOCALE_TEX_PAL
#define CAPTION_IMAGE_BUF     ((UCHAR*)0x800FA000)             // subtitle image, 0x6000 bytes
#endif

#define OPENING_TEX_BUF       ((ULONG*)0x8011A000)             // OPEN10, OPEN12 and OPEN13
#define OPENING_SCENE_TIM_BUF ((ULONG*)0x8013F814)             // OPEN11 and OPEN14, 0x25800 bytes
#define OPENING_TIM_LOAD_BUF  ((ULONG*)0x80165028)             // OPEN00 to OPEN04; the largest, OPEN01, is 0x25C20 bytes
#define OPENING_BG_BUF        ((ULONG*)0x80198000)             // background image buffer

#define PLD_LOAD_BUF          ((UCHAR*)0x801BFA14)             // player PLD file; the part before its TIM is copied to PL_MODEL_COPY_BUF
#define PL_PACKET_BUF         0x801BFA14                       // player model packets, built over the loaded PLD file
#define PL_MODEL_COPY_BUF     ((UCHAR*)0x801CD414)             // player model copy, PLD_LOAD_BUF + 0xDA00; STATUS.C also uses it

#define RESULT_MOJI_TIM_BUF   ((ULONG*)0x8011A000)             // RES_MOJI_TIM, before its VRAM upload
#define RESULT_INIT_TBL_BUF   ((ULONG*)0x8011A000)             // INIT_TBL.DAT
#define RESULT_FREE_WORK_BASE ((UCHAR*)0x80160000)             // free work area once the BGM fade-out ends
#define RESULT_SAVE_INIT_SRC  ((ULONG*)((SAVE_DATA*)RESULT_INIT_TBL_BUF + 5))    // SaveData record 5 of the loaded INIT_TBL.DAT

#define FREE_WORK_BASE        ((UCHAR*)0x8011A000)             // free work area base; the stage overlay loads here
#define FONT_TIM_BUF          ((ULONG*)0x801BFA14)             // stage font TIM before its VRAM upload; overwrites the player packets

#define SELECT_HEAP_BASE      ((ULONG*)0x80100000)             // work heap; SELECT_W.TIM is also loaded here

#define CORE_VB_BUF           ((UCHAR*)0x80198000)             // whole core VB, before its SPU transfer
#define VB_STREAM_BUF         ((ULONG*)0x801BFA14)             // Cd_read_s buffer for the streamed core, arms and enemy VBs
#define BGM_SUB_VH_BUF        ((UCHAR*)0x801ECE00)             // sub BGM VH/seq
#define BGM_MAIN_VH_BUF       ((UCHAR*)0x801F2E00)             // main BGM VH/seq
#define ENEMY_EDT_BUF         ((UCHAR*)0x801F8E10)             // enemy EDT/VH, up to 0xEA8 bytes
#define CORE_EDT_BUF          ((UCHAR*)0x801F9D10)             // core EDT/VH
#define ARMS_EDT_BUF          ((UCHAR*)0x801FAA00)             // arms EDT/VH, also the death sound VH

#define ST_IMG_BUF            ((ULONG*)0x80198000)             // STATUS.C: CD load buffer
#define ST_SPRT_A             ((UCHAR*)0x8019C000)             // SPRT pool
#define ST_ITEM_IMG           ((UCHAR*)0x8019C000)             // item images, 0x4B0 bytes per item id
#define ST_TMD_A              ((UCHAR*)0x8019C300)             // file book model data, 0x64C bytes
#define ST_TMD_B              ((UCHAR*)0x8019C94C)             // file page model data, 0x8C bytes
#define ST_TMD_C              ((UCHAR*)0x8019C9D8)             // model work
#define ST_LOAD_BUF           ((UCHAR*)0x801A0000)             // overlay CD/TIM load buffer
#define ST_ITEM_TBL           ((UCHAR*)0x801A21A0)             // item icon images passed to Set_item
#define ST_LOAD_BUF2          ((UCHAR*)0x801A8220)             // second TIM, ST_LOAD_BUF + 0x8220
#define ST_TIM_BUF2           ((ULONG*)0x801A8820)             // TIM uploaded by Status_init_m
#define ST_PLTEX_BUF          ((ULONG*)0x801B5000)             // VRAM save buffer for St_pltex_operation

#define ST_PRIM_A             ((POLY_FT4*)0x80198000)          // status primitive pool: item box textured quads
#define ST_PRIM_E             ((SPRT*)0x80198100)              // ECG sprites
#define ST_PRIM_F             ((LINE_F2*)0x80198180)           // ECG trace lines
#define ST_FACE_SPRT          ((SPRT*)0x80198700)              // face
#define ST_PRIM_B             ((POLY_F4*)0x80198800)           // item box flat quads
#define ST_FACE_SPRT2         ((SPRT*)0x80198A00)              // sub player face
#define ST_FRAME_F4           ((POLY_F4*)0x80198C00)           // frame quads
#define ST_FRAME_SPRT         ((SPRT*)0x80198C80)              // frame sprites
#define ST_PRIM_C             ((LINE_F2*)0x80199000)           // item box lines
#define ST_PRIM_D             ((SPRT*)0x80199200)              // item box and wall tile sprites
#define ST_NUM_SPRT           ((SPRT*)0x80199600)              // numbers
#define ST_EQUIP_SPRT         ((SPRT*)0x8019A600)              // equip slot
#define ST_ITEMLIST_SPRT      ((SPRT*)0x8019AC00)              // item list
#define ST_MESSAGE_F4         ((POLY_F4*)0x8019B200)           // message quads
#define ST_MESSAGE_SPRT       ((SPRT*)0x8019B280)              // message sprites
#define ST_MENU0_SPRT         ((SPRT*)0x8019B800)              // menu 0
#define ST_MENU1_SPRT         ((SPRT*)0x8019BA00)              // menu 1
#define ST_CURSOL0_SPRT       ((SPRT*)0x8019BC00)              // cursor 0
#define ST_CURSOL1_SPRT       ((SPRT*)0x8019BD00)              // cursor 1
#define ST_POOL_0             ((ST_POOL_C000*)0x8019C000)      // item picture quads or file select arrows
#define ST_POOL_1             ((SPRT*)0x8019C100)              // file screen sprites
#define ST_ITP_SPRT           ((SPRT*)0x8019C200)              // item picture sprites
#define ST_ITEMGET_SPRT       ((SPRT*)0x8019C228)              // item get sprites
#define ST_SPRT_B             ((SPRT*)0x8019D000)              // map sprites

#define TITLE_TIM_BUF         ((ULONG*)0x8011A000)             // title, logo and menu text TIMs, each before its VRAM upload
#define TITLE_FREE_WORK_BASE  ((UCHAR*)0x8011A000)             // free work area, reset by Init_tbl_load
#define TITLE_BG_WORK_BUF     ((ULONG*)0x80132420)             // TIT_BG.TIM, kept for Title_bg_reload
#define TITLE_ROOM_SND_BUF    ((UCHAR*)0x80168000)             // ROOM800.SND
#define TITLE_INIT_TBL_BUF    ((UCHAR*)0x80190000 - INIT_TBL_NUM * sizeof(SAVE_DATA))    // INIT_TBL.DAT, ends at 0x80190000
#ifdef LOCALE_JA_JP
#define TITLE_PRIM_BUF        ((SPRT2*)0x8018EFC0)             // Prim_work_buf, ends at 0x80190000; two more cells than the others
#else
#define TITLE_PRIM_BUF        ((SPRT2*)0x8018F040)             // Prim_work_buf, ends at 0x80190000
#endif

#endif      // MEM_MAP_H
