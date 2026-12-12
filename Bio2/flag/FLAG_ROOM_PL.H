/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ROOM_PL.H
 */

#ifndef FLAG_ROOM_PL_H
#define FLAG_ROOM_PL_H

#define ROOM_PF_STATE_A             (1U << 0)   // G.Room_player_flg (cleared at room setup; Player_move clears bits 0-4 each frame): gunfire: shot fired (SMG, flamethrower, Gatling: every firing frame); not knife or bow gun
#define ROOM_PF_STATE_B             (1U << 1)   // walking, backing and turning footsteps, start of a walk (player); partner's scripted walks
#define ROOM_PF_LOUD_STEP           (1U << 2)   // start of a run, running footsteps, landing, stairs, climbing, pushing
#define ROOM_PF_WEAPON_A            (1U << 3)   // ready-to-fire pose (re)started; no C code tests it
#define ROOM_PF_WEAPON_B            (1U << 4)   // ready-to-fire pose (re)started with a weapon other than the knife

#endif     // FLAG_ROOM_PL_H
