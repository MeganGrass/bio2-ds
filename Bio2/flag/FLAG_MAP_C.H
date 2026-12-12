/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_MAP_C.H
 */

#ifndef FLAG_MAP_C_H
#define FLAG_MAP_C_H

#define MAP_C_FLG_NONE              0   // Map_c_flg (MAP_DATA.Change_flag): room never changes colour
#define MAP_C_FLG_10A               1   // room 10A (page 3); set by scripts of 10A, 30B and by Status_init_m
#define MAP_C_FLG_21B               2   // room 21B (page 3); set by scripts of 21B, 404 and B1B
#define MAP_C_FLG_307               3   // room 307 (page 6, disc 2 table only); set by script of 307
#define MAP_C_FLG_30B               4   // room 30B (page 6); set by script of 30B and by Status_init_m
#define MAP_C_FLG_60B               5   // room 60B (page 16); set by scripts of 60B and F0B
#define MAP_C_FLG_60C               6   // room 60C (page 16); set by scripts of 60C and F0C
#define MAP_C_FLG_616               7   // room 616 (page 17); set by scripts of 616 and F16
#define MAP_C_FLG_20E_A_NOW         8   // room 20E: set with _A, cleared with _B; read on page 2 when Room_no is 14
#define MAP_C_FLG_20E_B_NOW         9   // room 20E: set with _B, cleared with _A; read on page 2 when Room_no is 14
#define MAP_C_FLG_401               10  // sprite of room 401 on map page 8; set by script of 40F
#define MAP_C_FLG_20E_A             11  // room 20E change made at camera cut 3; picks sprite row and CLUT
#define MAP_C_FLG_20E_B             12  // room 20E change made at any other cut; picks CLUT
#define MAP_C_FLG_216               13  // room 216 (page 5); set by scripts of 216, 304, 307 and B16

#endif     // FLAG_MAP_C_H
