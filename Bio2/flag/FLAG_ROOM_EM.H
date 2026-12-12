/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ROOM_EM.H
 */

#ifndef FLAG_ROOM_EM_H
#define FLAG_ROOM_EM_H

#define ROOM_EF_00                  (1U << 0)   // G.Room_enemy_flg (cleared at room setup; meaning depends on enemy type); 0x21: one is attacking the player; 0x27: one leapt off the player until motion frame 1
#define ROOM_EF_04                  (1U << 4)   // 0x2F: a floor-hole ivy died by fire, the others die too; 0x3B: attack lock
#define ROOM_EF_05                  (1U << 5)   // 0x20: dog leap attack launched; 0x25: wall move; 0x2E: target left at 0 life; 0x3A: catch lock
#define ROOM_EF_06                  (1U << 6)   // 0x20: dog's critical attack killed the player; 0x2E: attack lock
#define ROOM_EF_07                  (1U << 7)   // 0x20: first dog woke, later ones wake after a delay; 0x2E: one has grabbed the player
#define ROOM_EF_08                  (1U << 8)   // set by EM10 each frame its Hanare_cnt is nonzero; no C code tests it

#endif     // FLAG_ROOM_EM_H
