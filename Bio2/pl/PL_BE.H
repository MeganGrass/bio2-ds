/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\pl\PL_BE.H
 */

#ifndef PL_BE_H
#define PL_BE_H

#define PL_R0_INIT              0            // Routine_0: Pl_init: one-time setup, then PL_R0_MOVE
#define PL_R0_MOVE              1            // Pl_move: normal state, Routine_1 is PL_R1_MV_*
#define PL_R0_DAMAGE            2            // Pl_damage: hit reaction, Routine_1 is PL_R1_DM_*
#define PL_R0_DIE               3            // Pl_die: dying, then PL_R0_DEAD
#define PL_R0_SCENARIO          4            // scripted movement, Routine_1 is the DEST_* mode
#define PL_R0_EM_DAMAGE         5            // enemy hold or grab: runs the G.pPldamage_Em handler of pEnemy_ptr
#define PL_R0_EM_DIE            6            // enemy kill sequence: runs the G.pPldie_Em handler of pEnemy_ptr
#define PL_R0_DEAD              7            // Pl_dead: corpse

#define PL_R1_MV_STAND          0            // Routine_1 of PL_R0_MOVE: standing
#define PL_R1_MV_WALK           1            // walking
#define PL_R1_MV_RUN            2            // running
#define PL_R1_MV_BACK           3            // walking backwards
#define PL_R1_MV_TURN           4            // turning in place
#define PL_R1_MV_AIM            5            // aiming a weapon
#define PL_R1_MV_ITEM_GET       6            // kneeling item pickup, stored by Sce_Item
#define PL_R1_MV_STAIRS         7            // walking stairs, stored by Sca_hit_stairs
#define PL_R1_MV_CLIMB          8            // climb up (Routine_2 PL_R2_CLIMB_UP) or down (PL_R2_CLIMB_DOWN)
#define PL_R1_MV_JUMP_DOWN      9            // jump down a level, stored by pl_mv08
#define PL_R1_MV_PUSH           10           // pushing an object
#define PL_R1_MV_QUARTER_STEP   11           // pl_mv0b; no C code stores it

#define PL_R1_DM_FLINCH_0       0            // Routine_1 of PL_R0_DAMAGE (Pl_dm index): flinch in place, sound SOUND_CORE_PL0
#define PL_R1_DM_FLINCH_1       1            // flinch in place, sound SOUND_CORE_PL1
#define PL_R1_DM_STAGGER_0      2            // stagger, bit 0 clear (Spd_x -200); enemies store this + direction
#define PL_R1_DM_STAGGER_1      3            // stagger, bit 0 set (Spd_x +200)
#define PL_R1_DM_KNOCKBACK      4            // knock-back
#define PL_R1_DM_KNOCKDOWN      5            // knockdown with a forward slide

#define PL_R1_DIE               0            // PL_R0_DIE: only entry of Pl_die_t
#define PL_R1_EMDM_0            0            // PL_R0_EM_DAMAGE, PL_R0_EM_DIE: variant 0, the enemy handler interprets it
#define PL_R1_DEAD_START        0            // PL_R0_DEAD: recolours the shadow, Timer0 = 60
#define PL_R1_DEAD_WIDEN        1            // PL_R0_DEAD: widens the shadow until Timer0 runs out
#define PL_R1_DEAD_DONE         2            // PL_R0_DEAD: finished, nothing more is done

#define PL_R2_CLIMB_UP          0            // Routine_2 of pl_mv08: climb up
#define PL_R2_CLIMB_DOWN        2            // drop; pl_mv08 tests this bit, then switches to PL_R1_MV_JUMP_DOWN

#define PL_SC_ID_EM             0x04         // Sc_id: enemies (SCA_GROUND(Sc_id) is SCA_EM)
#define PL_SC_ID_PL             0x80         // Sc_id: player and sub-player (SCA_GROUND(Sc_id) is SCA_PL)

#define PL_TYPE_JH_INIT         (1 << 7)     // sub-player: Jh buffers allocated
#define PL_TYPE_TEX_CHG         (1 << 8)     // sub-player: texture change pending
#define PL_TYPE_FADE            (1 << 9)     // sub-player: fade pending; no C code in src sets it
#define PL_TYPE_MODEL_SWAP      (1 << 11)    // sub-player: part model swap pending
#define PL_TYPE_FLG_MASK        0xF000       // bits 12-15, kept by Weapon_chg when a new weapon Id is stored in bits 0-11

#define PL_TYPE_MOVE_CDIR       10           // Type: move type 10 (Aida_Move_type0a)
#define PL_TYPE_MOVE_MASK       0xF          // move type 0-10: indexes the Aida_/Sherry_ St_pos and Move_type tables
#define PL_TYPE_MOVE_KEEP       0xFF00       // Type bits kept when a new move type is ORed in (clears the low byte)

#define PL_SCA_FRONT_SHIFT      16           // Sca_info: high word: Sca_ck_hit result for the front position (Fpos_x/Fpos_z)

#define PL_HOKAN_NONE           0            // Hokan_flg, SetMove blend frames: no blend, the motion starts at once
#define PL_HOKAN_SHORT          3            // 3 frames: damage motions and pl_mv07/pl_mv08 steps
#define PL_HOKAN_MID            5            // 5 frames: pl_mv08 jump to Move_cnt 86
#define PL_HOKAN_NORMAL         7            // 7 frames: usual motion start
#define PL_HOKAN_LONG           15           // 15 frames: weapon aim motion 9 and sub-player specials

#define PL_DLIFE_FINE           0            // D_life_u (selects the motion tables): player: Life >= 101 and Poison_timer 0; sub-player: Life/Max_life >= 2000/4096, Spl_poison bit 0 clear
#define PL_DLIFE_CAUTION        1            // player: Life <= 100 or poisoned; sub-player: Life/Max_life < 2000/4096 or Spl_poison bit 0 set
#define PL_DLIFE_DANGER         2            // player: Life <= 20; sub-player: Life/Max_life < 800/4096

#endif     // PL_BE_H
