/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_SPL.H
 */

#ifndef FLAG_SPL_H
#define FLAG_SPL_H

#define SPL_FLG_NONE           0x0000  // SPL_FREE.Move_flg: all bits clear (set at init)
#define SPL_FLG_GOAL_MASK      0x0003  // goal mode field, read by Spl_Root_ck_sys
#define SPL_FLG_GOAL_SIDE      0x0000  // goal mode: Spl_soba_pos_set point to either side of the player, the one nearer the partner
#define SPL_FLG_GOAL_POS       0x0001  // goal mode: the stored Dest_x/Dest_z; never set by the code
#define SPL_FLG_GOAL_BEHIND    0x0002  // goal mode: Spl_soba_pos_set point behind the player
#define SPL_FLG_AVOID_TURN     0x1000  // blocked over 60 frames: turning to Sake_dir while Sake_timer counts down
#define SPL_FLG_LEFT_BEHIND    0x2000  // Sherry: Dest_ll went over 8000; doors then show "I can't leave Sherry alone."
#define SPL_FLG_KEEP_AIM       0x4000  // gun stays raised: set on raising it and by a hit, cleared as each shot starts
#define SPL_FLG_TYPE_CHANGED   0x8000  // the last move type re-check changed the move type

#endif      // FLAG_SPL_H
