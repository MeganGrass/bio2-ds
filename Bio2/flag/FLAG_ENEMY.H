/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ENEMY.H
 */

#ifndef FLAG_ENEMY_H
#define FLAG_ENEMY_H

#define ENEMY_FLG_199       199     // Enemy_flg bit (bit 0 = top bit of word 0); room 10D, scenario B script: set when the item carried by enemy 0x2A becomes pickable
#define ENEMY_FLG_200       200     // room 20C, scenario B script: same
#define ENEMY_FLG_201       201     // room 20D, scenario B script: same
#define ENEMY_FLG_218       218     // EB room B19 script: tested before it spawns three more enemies; Em_set_flg of its first spawn, so set by that enemy's death or Sce_em_set2's roll

#endif      // FLAG_ENEMY_H
