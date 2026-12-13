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
#define PL_R1_SCE_CLIMB_WALK    22           // climb up, stored by Oma_Spl_updown_ck from DEST_WALK
#define PL_R1_SCE_DROP_WALK     23           // climb down, from DEST_WALK
#define PL_R1_SCE_CLIMB_RUN     24           // climb up, from any other mode
#define PL_R1_SCE_DROP_RUN      25           // climb down, from any other mode
#define PL_R1_SCE_STAIRS        26           // Routine_1 of PL_R0_SCENARIO: stair walk (Aida_mv07), stored by Sca_hit_stairs
#define PL_R1_SCE_ZOMBIE_BITE   32           // Spl_sce20: bitten by a scripted zombie (Em10_sce02)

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

#define PL_MV_LOOP              1            // Routine_2 of pl_mv01..pl_mv04 and Aida_mv00..Aida_mv04: motion playing
#define PL_MV00_IDLE            1            // Routine_2 of pl_mv00: idle motion
#define PL_MV00_LONG_IDLE       2            // pl_mv00: motion 17
#define PL_MV00_LONG_IDLE_LOOP  3            // pl_mv00: motion 18
#define PL_MV06_KNEEL           1            // Routine_2 of pl_mv06 and its Aida and Sherry forms: kneel down
#define PL_MV06_OPEN_STATUS     2            // kneeling done
#define PL_MV06_STATUS_WAIT     3            // pl_mv06: stored after OPEN_STATUS, no case in the handler
#define PL_MV06_RISE_START      4            // start standing up
#define PL_MV06_RISE            5            // motion 6 reversed
#define PL_MV06_END             6            // back to PL_R0_MOVE
#define PL_MV07_APPROACH        1            // Routine_2 of pl_mv07 and Aida_mv07: walk to the stairs
#define PL_MV07_ENTER           2            // start the stair motion
#define PL_MV07_FIRST_STEP      3            // first stair motion
#define PL_MV07_STEPS           4            // repeated stair motion
#define PL_MV07_LAST_STEP       5            // last stair motion
#define PL_MV07_EXIT            6            // pl_mv07: leaving the stairs
#define PL_MV07_EXIT_WALK       7            // pl_mv07: walking off the stairs
#define PL_MV08_TURN            1            // Routine_3 of pl_mv08 and Aida_mv08: turn to the ledge
#define PL_MV08_CLIMB_START     2            // start the climb motion
#define PL_MV08_CLIMB           3            // climbing
#define PL_MV08_END             4            // climb finished
#define PL_MV09_STEP_OFF        1            // Routine_3 of pl_mv09 and Aida_mv09: step off the ledge
#define PL_MV09_FALL_START      2            // start the fall motion
#define PL_MV09_FALL            3            // falling
#define PL_MV09_LAND_START      4            // start the landing motion
#define PL_MV09_LAND            5            // landing
#define PL_MV09_END             6            // jump finished
#define PL_MV0A_TURN            1            // Routine_2 of pl_mv0a: turn to the object
#define PL_MV0A_REACH_START     2            // start reaching out
#define PL_MV0A_REACH           3            // reaching
#define PL_MV0A_PUSH_START      4            // start pushing
#define PL_MV0A_PUSH            5            // pushing
#define PL_MV0A_RELEASE         6            // let go
#define PL_MV0A_END             7            // push finished
#define PL_MV0B_TURN            1            // Routine_2 of pl_mv0b: first phase, turn
#define PL_MV0B_WALK            2            // second phase, walk
#define PL_DM_PLAY              1            // Routine_2 of pl_dm00, pl_dm01, Spl_dm00, Spl_dm01: reaction motion playing
#define PL_DM_END               2            // reaction finished
#define PL_DM02_SLIDE           1            // Routine_2 of pl_dm02: thrown back
#define PL_DM02_SLIDE_END_START 2            // start the end of the slide
#define PL_DM02_SLIDE_END       3            // end of the slide
#define PL_DM02_END             4            // recovered without a wall hit
#define PL_DM02_WALL_HIT_START  5            // start the wall hit
#define PL_DM02_WALL_HIT        6            // hitting the wall
#define PL_DM02_SIT_START       7            // start sliding down the wall
#define PL_DM02_SIT             8            // sitting
#define PL_DM02_GETUP_START     9            // start getting up
#define PL_DM02_GETUP           10           // getting up
#define PL_DM02_RECOVER         11           // motion 6 reversed
#define PL_DM03_SLIDE           1            // Routine_2 of pl_dm03: knockdown slide
#define PL_DM03_DOWN_START      2            // start lying down
#define PL_DM03_DOWN            3            // down
#define PL_DM03_GETUP_START     4            // start getting up
#define PL_DM03_GETUP           5            // getting up
#define PL_DM03_RECOVER         6            // last recovery motion
#define PL_DIE_FALL             1            // Routine_2 of pl_die00 and Spl_die00: death motion
#define PL_DIE_END              2            // death motion finished
#define PL_AIM_RAISE            0            // Routine_2 of PL_R1_MV_AIM (aim handler index): raise the weapon
#define PL_AIM_READY            1            // aiming
#define PL_AIM_FIRE             2            // firing
#define PL_AIM_LOWER            3            // lowering
#define PL_AIM_RELOAD           4            // reloading
#define PL_AIM_TURN             5            // turning while aiming
#define PL_AIM_STICK            6            // knife stuck in the ground (pl_mv05_w0_t6)
#define PL_AIM_RUN              1            // Routine_3 of the aim handlers: setup done
#define PL_AIM_RAISE_END        2            // pl_mv05_w1_t0: raise motion finished
#define PL_AUTO_AIM             1            // Routine_3 of pl_mv05_w2_t2 and pl_mv05_w5_t2: first firing phase
#define PL_AUTO_FIRE            2            // firing loop
#define PL_AUTO_STOP            3            // fire released
#define PL_AUTO_RECOVER         4            // recovery motion
#define PL_AUTO_DONE            5            // back to aiming
#define PL_AIM3_SHOT            1            // Routine_3 of pl_mv05_w3_t2: shot motion
#define PL_AIM3_FOLLOW_UP       2            // follow-up motion

#define PL_SC_ID_EM             0x04         // Sc_id: enemies (SCA_GROUND(Sc_id) is SCA_EM)
#define PL_SC_ID_PL             0x80         // Sc_id: player and sub-player (SCA_GROUND(Sc_id) is SCA_PL)

#define PL_TYPE_JH_INIT         (1 << 7)     // Id 0x40+ characters: Jh buffers allocated
#define PL_TYPE_TEX_CHG         (1 << 8)     // Id 0x40+ characters: one-shot texture or part change request; set by Spl_in44 and room scripts
#define PL_TYPE_FADE            (1 << 9)     // Id 0x40+ characters: cross-fade to the alternate parts pending; set only by room scripts
#define PL_TYPE_MODEL_SWAP      (1 << 11)    // Id 0x40+ characters: part model swap; set by Spl_in41 for the partner and by room scripts
#define PL_TYPE_FLG_MASK        0xF000       // bits 12-15, kept by Weapon_chg when a new weapon Id is stored in bits 0-11
#define PL_TYPE_WEP_ID_MASK     0x1F         // low 5 bits of the weapon ITEM_* Id in bits 0-11

#define PL_TYPE_MOVE_CDIR       10           // Type: move type 10 (Aida_Move_type0a)
#define PL_TYPE_MOVE_MASK       0xF          // move type 0-10: indexes the Aida_/Sherry_ St_pos and Move_type tables
#define PL_TYPE_MOVE_KEEP       0xFF00       // Type bits kept when a new move type is ORed in (clears the low byte)
#define PL_TYPE_MOVE_NEAR       (1 << 0)     // move type bit 0: set in the types Spl_em_pos_ck picks with an enemy within 3000 (1, 3, 5, 7, 9); Aida_em10_at05 tests it

#define PL_SCA_FRONT_SHIFT      16           // Sca_info: high word: Sca_ck_hit result for the front position (Fpos_x/Fpos_z)

#define PL_HOKAN_NONE           0            // Hokan_flg, SetMove blend frames: no blend, the motion starts at once
#define PL_HOKAN_SHORT          3            // 3 frames: damage motions and pl_mv07/pl_mv08 steps
#define PL_HOKAN_MID            5            // 5 frames: pl_mv08 jump to Move_cnt 86
#define PL_HOKAN_NORMAL         7            // 7 frames: usual motion start
#define PL_HOKAN_LONG           15           // 15 frames: weapon aim motion 9 and sub-player specials

#define PL_DLIFE_FINE           0            // D_life_u (selects the motion tables): player: Life >= 101 and Poison_timer 0; sub-player: Life/Max_life >= 2000/4096, Spl_poison bit 0 clear
#define PL_DLIFE_CAUTION        1            // player: Life <= 100 or poisoned; sub-player: Life/Max_life < 2000/4096 or Spl_poison bit 0 set
#define PL_DLIFE_DANGER         2            // player: Life <= 20; sub-player: Life/Max_life < 800/4096

#define PL_MOT_BACK             0            // Move_no, base set (pKan_t_ptr): back-walk, D_life_u fine
#define PL_MOT_BACK_ENEMY       1            // base set: pl_mv03 back-walk while Lim_dir_ck finds an enemy; also Spl_sce08
#define PL_MOT_BACK_CAUTION     9            // base set: back-walk, D_life_u caution and danger

#define PL_WMOT_WALK            0            // Move_no, weapon set (pSub0_kan_t_ptr): walk, fine; also turn in place
#define PL_WMOT_RUN             1            // weapon set: run, fine
#define PL_WMOT_IDLE            2            // weapon set: idle, fine
#define PL_WMOT_WALK_CAUTION    3            // weapon set: walk, caution
#define PL_WMOT_RUN_CAUTION     4            // weapon set: run, caution
#define PL_WMOT_IDLE_CAUTION    5            // weapon set: idle, caution
#define PL_WMOT_WALK_DANGER     6            // weapon set: walk, danger
#define PL_WMOT_RUN_DANGER      7            // weapon set: run, danger
#define PL_WMOT_IDLE_DANGER     8            // weapon set: idle, danger
#define PL_WMOT_AIM_RAISE       9            // weapon set: raise; reversed to lower; from frame 3 to turn while aiming
#define PL_WMOT_FIRE_LEVEL      10           // weapon set, pl_mv05_w1_t2, pl_mv05_w4_t2 and Aida: fire level
#define PL_WMOT_AIM_LEVEL       11           // weapon set, pl_mv05_w1_t1 and Aida: aim level (pl_mv05_w2_t1 differs)
#define PL_WMOT_FIRE_UP         12           // weapon set, pl_mv05_w1_t2, pl_mv05_w4_t2 and Aida: fire up
#define PL_WMOT_AIM_UP          13           // weapon set, pl_mv05_w1_t1 and Aida: aim up
#define PL_WMOT_FIRE_DOWN       14           // weapon set, pl_mv05_w1_t2, pl_mv05_w4_t2 and Aida: fire down
#define PL_WMOT_AIM_DOWN        15           // weapon set, pl_mv05_w1_t1 and Aida: aim down
#define PL_WMOT_RELOAD          16           // weapon set: reload
#define PL_WMOT_LONG_IDLE       17           // weapon set: pl_mv00 long idle, start
#define PL_WMOT_LONG_IDLE_LOOP  18           // weapon set: pl_mv00 long idle, repeated

#define PARTS_FOOT_R            4                            // right foot part (leg parts 2-4)
#define PARTS_FOOT_L            7                            // left foot part (leg parts 5-7)
#define PartsFoot(foot)         ((foot) * 3 + PARTS_FOOT_R)  // part number of foot 0 (right) or 1 (left)
#define PartsFootMv(pEm)        PartsFoot(MoveStepFoot(pEm))  // part number of the foot in the current motion frame

#endif     // PL_BE_H
