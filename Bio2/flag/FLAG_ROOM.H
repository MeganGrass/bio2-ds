/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ROOM.H
 */

#ifndef FLAG_ROOM_H
#define FLAG_ROOM_H

#define ROOM_FLG_0                  0   // Room_flg bit (word 0 cleared on room load, word 1 after each script pass); tested by Em23_move: the alligator may take the dropped gas cylinder
#define ROOM_FLG_1                  1   // tested by Em23: while set, the alligator's neck aims at the cylinder
#define ROOM_FLG_20                 20  // set by Em2f_Die_nml from its fifth call on; no C code tests it
#define ROOM_FLG_29                 29  // set when the alligator starts to take the cylinder in its mouth; no C code tests it
#define ROOM_FLG_30                 30  // set by Em23_explosion when the cylinder explosion ends; no C code tests it
#define ROOM_FLG_31                 31  // EM3B walking and falling moves do nothing while set

#endif     // FLAG_ROOM_H
