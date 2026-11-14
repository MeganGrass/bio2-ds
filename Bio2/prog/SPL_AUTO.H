/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL_AUTO.H
 */
#ifndef SPL_AUTO_H
#define SPL_AUTO_H

#include "DEF\TYPES.H"

// Packed routine word: Routine_0 = bits 0-7, Routine_1 = 8-15, Routine_2 = 16-23, Routine_3 = 24-31.
#define SPL_SET_ROUTINE(p, v)   (*(ULONG*)&(p)->Routine_0 = (ULONG)(v))
// Flag and distance words read and written through a plain halfword pointer, so the compiler reloads
// them after any other store through pEm instead of reusing an earlier load.
#define SPL_FLG(p)              (*(USHORT*)&SPL_FREE(p)->Flg)
#define SPL_DIST(p)             (*(USHORT*)&SPL_FREE(p)->Dist)

extern ULONG Oma_Spl_updown_ck(register ENEMY_WORK* pEm);
extern VOID Aida_Jh_move(register ENEMY_WORK* pEm);
extern USHORT Up_add_Spl_tbl[];    // index Id + 0x10
extern SHORT Down_add_Spl_tbl[];   // index Id + 0x10
extern SHORT Down_add_tbl[];       // index Id + 8

// Route points for the sub-player AI, one row per character ([1] is Sherry).
extern SHORT Spl_r_pos[2][6];

// Dispatch tables (filled by the game at link time); defined in SPL_AUTO.C. Aida_Move_type and
// Sherry_Move_type index the per-move-type branch tables (mv_br_type00..0a), which pick the motion
// for each AI state. The St_pos tables give the starting position for each character.
extern VOID* Aida_Move_type[11];
extern VOID* Aida_mv_br_type00[];
extern VOID* Aida_mv_br_type01[];
extern VOID* Aida_mv_br_type02[];
extern VOID* Aida_mv_br_type03[];
extern VOID* Aida_mv_br_type04[];
extern VOID* Aida_mv_br_type05[];
extern VOID* Aida_mv_br_type06[];
extern VOID* Aida_mv_br_type07[];
extern VOID* Aida_mv_br_type08[];
extern VOID* Aida_mv_br_type09[];
extern VOID* Aida_mv_br_type0a[];
extern VOID* Aida_mv_type00[];
extern VOID* Aida_mv05_w1_tbl[];
extern VOID* Aida_mv05_w1_br_tbl[];
extern VOID* Aida_em_at00_pl[];
extern VOID* Aida_em_at00_spl[];
extern VOID* Aida_em_at01[];
extern VOID* Aida_em_at05[];
extern UCHAR E_A_at_tbl[48];       // Aida attack selector, indexed by enemy Id - 0x10
extern UCHAR Aida_St_pos[11];
extern VOID* Sherry_Move_type[11];
extern VOID* Sherry_mv_br_type00[];
extern VOID* Sherry_mv_br_type01[];
extern VOID* Sherry_mv_br_type02[];
extern VOID* Sherry_mv_br_type03[];
extern VOID* Sherry_mv_br_type04[];
extern VOID* Sherry_mv_br_type05[];
extern VOID* Sherry_mv_br_type06[];
extern VOID* Sherry_mv_br_type07[];
extern VOID* Sherry_mv_br_type08[];
extern VOID* Sherry_mv_br_type09[];
extern VOID* Sherry_mv_br_type0a[];
extern UCHAR Sherry_St_pos[12];

/*
    sets the sub-player's route target. Sherry (Ids 0x45, 0x4F) uses the second row of Spl_r_pos; the
    sub-player walks to the Spl_r_pos point for its mode, or to the player when there is no guide
    point. Root_ck then steps toward the goal, and Dist keeps the distance to it.
*/
extern VOID Spl_Root_ck_sys(register ENEMY_WORK* pEm);

/*
    runs the per-frame sub-player AI. While At_em_flg bit 0x8000 is set, Blink counts up on its low 7
    bits and sets bit 0x80 above 0x3C; Cool counts down toward zero. Sherry (Ids 0x45, 0x4F) runs
    Sherry_move; everyone else runs Aida_move.
*/
extern VOID Spl_Auto(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    empty; kept as a placeholder entry point
*/
extern VOID Aida(register ENEMY_WORK* pEm);

/*
    runs Aida_Jh_move before the sub-player's own move routine
*/
extern VOID Aida_before(register ENEMY_WORK* pEm);

/*
    empty
*/
extern VOID Aida_after(register ENEMY_WORK* pEm);

/*
    picks the nearer of two candidate positions (turned by dir, then by dir2 from pEm's own facing by
    ll) and writes it to pPos; returns that candidate's distance
*/
extern ULONG Spl_soba_pos_set(register SHORT ll, register SHORT dir, register SHORT dir2, register SVECTOR* pPos);

/*
    finds the three living enemies nearest to pEm and fills pSpl_near_em/Em_l, nearest first
*/
extern VOID Spl_enemy_ck(register ENEMY_WORK* pEm);

/*
    checks pEm's position against the near enemies found by Spl_enemy_ck and returns a bit-flag/type
    result bounded by Lim
*/
extern ULONG Spl_em_pos_ck(register ENEMY_WORK* pEm, register ULONG Lim);

/*
    among the near enemies, picks the one with the clearest line (Ok) or, failing that, a blocked one
    (Ng); returns whichever is found, or 0
*/
extern ULONG Spl_em_cdir_ck(register ENEMY_WORK* pEm);

/*
    returns the near enemy to lock onto that is not pYo, falling back to the player if only the player
    is near
*/
extern ULONG Spl_pllock_get(register ENEMY_WORK* pEm, register ENEMY_WORK* pYo);

/*
    applies Down_life to the player's damage count/life and sets routine 3 on death
*/
extern ULONG Spl_life_down(register ENEMY_WORK* pEm, register LONG Down_life, register ULONG Mode);

// Aida move routines also called directly from Spl_sce[0x16..0x1A] (SPL_SCE.C).

/*
    Aida's dive/grab attack: routine 2 scales and falls (nFloor from Pos_y), routine 3 steps the ground
    catch and hit test, routine 4 runs the room-exit joint move
*/
extern VOID Aida_mv07(register ENEMY_WORK* pEm);

/*
    Aida's climb/mount attack state machine (Routine_3 cases 0-5)
*/
extern VOID Aida_mv08(register ENEMY_WORK* pEm);

/*
    Aida's drag/carry attack state machine (Routine_3 cases 0-5); case 6's next_state uses the same
    __complex__ unsigned char / __real__ idiom as Aida_mv08's case 4: both if/else branches write the
    new Routine_1 value into next_state's real half so they share one register, which the later read
    then reuses for the store back to Routine_1
*/
extern VOID Aida_mv09(register ENEMY_WORK* pEm);

/*
    Aida movement step. Spl_pos_ck_timer counts down; every 16th frame (timer reset to 0xF) the
    position is re-checked. When the position check changes the low type nibble, the new start state
    is loaded from Aida_St_pos with the 0x8000 flag set. The move routine for the low type nibble runs
    every frame.
*/
static VOID Aida_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 00 step
*/
static VOID Aida_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 01 step
*/
static VOID Aida_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 02 step
*/
static VOID Aida_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 03 step
*/
static VOID Aida_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 04 step
*/
static VOID Aida_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 05 step
*/
static VOID Aida_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 06 step
*/
static VOID Aida_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 07 step
*/
static VOID Aida_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 08 step
*/
static VOID Aida_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 09 step
*/
static VOID Aida_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move-type 0a step
*/
static VOID Aida_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    em10's attack-00 handler for Aida_em_at00_pl (Type selects the branch)
*/
static VOID Aida_em10_at00_pl(register ENEMY_WORK* pEm, register ULONG Type);

/*
    em10's attack-00 handler for Aida_em_at00_spl
*/
static VOID Aida_em10_at00_spl(register ENEMY_WORK* pEm);

/*
    em25's attack-00 handler for Aida_em_at00_pl (Type selects the branch)
*/
static VOID Aida_em25_at00_pl(register ENEMY_WORK* pEm, register ULONG Type);

/*
    em25's attack-00 handler for Aida_em_at00_spl
*/
static VOID Aida_em25_at00_spl(register ENEMY_WORK* pEm);

/*
    em26's attack-00 handler for Aida_em_at00_pl; empty
*/
static VOID Aida_em26_at00_pl(VOID);

/*
    em26's attack-00 handler for Aida_em_at00_spl; empty
*/
static VOID Aida_em26_at00_spl(VOID);

/*
    branch table target for Aida move 00's Routine_1 (Aida_mv_br_type00 entry 0)
*/
static VOID Aida_mv00_br(register ENEMY_WORK* pEm);

/*
    branch table target for Aida move 00's Routine_1, alternate entry (Aida_mv_br_type00 entry 1)
*/
static VOID Aida_mv00_br_1(register ENEMY_WORK* pEm);

/*
    Aida move 00 step: dispatches through Aida_mv_br_type00/Aida_mv_type00 on Routine_1
*/
static VOID Aida_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    em10's attack-01 handler
*/
static VOID Aida_em10_at01(register ENEMY_WORK* pEm);

/*
    em25's attack-01 handler
*/
static VOID Aida_em25_at01(register ENEMY_WORK* pEm);

/*
    em26's attack-01 handler; empty
*/
static VOID Aida_em26_at01(VOID);

/*
    branch table target for Aida move 01's Routine_1 (Aida_mv_br_type01 entry 1)
*/
static VOID Aida_mv01_br(register ENEMY_WORK* pEm);

/*
    branch table target for Aida move 01's Routine_1, alternate entry
*/
static VOID Aida_mv01_br_1(register ENEMY_WORK* pEm);

/*
    Aida move 01 step: the "random turn" state machine shared with Aida_mv02
*/
static VOID Aida_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Aida move 02's Routine_1 (Aida_mv_br_type02 entry 2)
*/
static VOID Aida_mv02_br(register ENEMY_WORK* pEm);

/*
    branch table target for Aida move 02's Routine_1, alternate entry
*/
static VOID Aida_mv02_br_1(register ENEMY_WORK* pEm);

/*
    Aida move 02 step: the other half of the "random turn" state machine started in Aida_mv01
*/
static VOID Aida_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Aida move 03's Routine_1
*/
static VOID Aida_mv03_br(register ENEMY_WORK* pEm);

/*
    Aida move 03 step
*/
static VOID Aida_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Aida move 04's Routine_1; reads G.Player.Pos_x/Pos_z directly rather than
    through a pointer local
*/
static VOID Aida_mv04_br(register ENEMY_WORK* pEm);

/*
    Aida move 04 step
*/
static VOID Aida_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Aida move 05's Routine_1
*/
static VOID Aida_mv05_br(register ENEMY_WORK* pEm);

/*
    Aida move 05 step
*/
static VOID Aida_mv05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move 05, weapon-1 branch: dispatches through Aida_mv05_w1_br_tbl/Aida_mv05_w1_tbl
*/
static VOID Aida_mv05_w1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move 05/weapon-1 sub-state 0 branch target; empty
*/
static VOID Aida_mv05_w1_t0_br(VOID);

/*
    Aida move 05/weapon-1 sub-state 0: aims the gun motion from Gun_at_mot[Status_flg >> 13]
*/
static VOID Aida_mv05_w1_t0(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    em10's attack-05 handler, shared by Aida_em_at05 entries 0 and 1
*/
static VOID Aida_em10_at05(register ENEMY_WORK* pEm);

/*
    Aida move 05/weapon-1 sub-state 1 branch target
*/
static VOID Aida_mv05_w1_t1_br(register ENEMY_WORK* pEm);

/*
    Aida move 05/weapon-1 sub-state 1
*/
static VOID Aida_mv05_w1_t1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move 05/weapon-1 sub-state 2 branch target; empty
*/
static VOID Aida_mv05_w1_t2_br(VOID);

/*
    Aida move 05/weapon-1 sub-state 2
*/
static VOID Aida_mv05_w1_t2(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move 05/weapon-1 sub-state 3 branch target; empty
*/
static VOID Aida_mv05_w1_t3_br(VOID);

/*
    Aida move 05/weapon-1 sub-state 3
*/
static VOID Aida_mv05_w1_t3(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move 05/weapon-1 sub-state 4 branch target; empty
*/
static VOID Aida_mv05_w1_t4_br(VOID);

/*
    Aida move 05/weapon-1 sub-state 4
*/
static VOID Aida_mv05_w1_t4(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Aida move 05/weapon-1 sub-state 5 branch target; empty
*/
static VOID Aida_mv05_w1_t5_br(VOID);

/*
    Aida move 05/weapon-1 sub-state 5
*/
static VOID Aida_mv05_w1_t5(register ENEMY_WORK* pEm);

/*
    branch table target for Aida move 06's Routine_1; empty
*/
static VOID Aida_mv06_br(VOID);

/*
    Aida move 06 step
*/
static VOID Aida_mv06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Aida move 07's Routine_1; empty
*/
static VOID Aida_mv07_br(VOID);

/*
    branch table target for Aida move 08's Routine_1; empty
*/
static VOID Aida_mv08_br(VOID);

/*
    branch table target for Aida move 09's Routine_1; empty
*/
static VOID Aida_mv09_br(VOID);

/*
    branch table target for Aida move 0a's Routine_1; empty
*/
static VOID Aida_mv0a_br(VOID);

/*
    empty routine
*/
static VOID Aida_mv_nop_br(VOID);

/*
    Aida move 0a step: direction-locked approach/attack toward the player using a cached Cdir_y pointer
*/
static VOID Aida_mv0a(register ENEMY_WORK* pEm);

/*
    branch table target for Aida move 0b's Routine_1: approach/attack toward the player, direction
    passed as LONG through function-pointer casts to Goto01/Goto01_ck
*/
static VOID Aida_mv0b_br(register ENEMY_WORK* pEm);

/*
    empty routine; nothing refers to it
*/
static VOID Aida_mv0b_nop(VOID);

/*
    branch table target for Aida move 0b's Routine_1, alternate entry: tracks the nearest enemy
    (pSpl_near_em[0]) and heads for it or for Dest_x/Dest_z depending on distance/Sca_info
*/
static VOID Aida_mv0b_br_1(register ENEMY_WORK* pEm);

/*
    Aida move 0b step
*/
static VOID Aida_mv0b(register ENEMY_WORK* pEm);

/*
    branch table target for Aida move 0c's Routine_1
*/
static VOID Aida_mv0c_br(register ENEMY_WORK* pEm);

/*
    per-frame Sherry AI: mirrors Aida_move's state-change/start-state logic using Sherry's own tables
*/
static VOID Sherry_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 00 step
*/
static VOID Sherry_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 01 step
*/
static VOID Sherry_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 02 step
*/
static VOID Sherry_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 03 step
*/
static VOID Sherry_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 04 step
*/
static VOID Sherry_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 05 step
*/
static VOID Sherry_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 06 step
*/
static VOID Sherry_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 07 step
*/
static VOID Sherry_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 08 step
*/
static VOID Sherry_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 09 step
*/
static VOID Sherry_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move-type 0a step
*/
static VOID Sherry_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Sherry move 00's Routine_1
*/
static VOID Sherry_mv00_br(register ENEMY_WORK* pEm);

/*
    Sherry move 00 step
*/
static VOID Sherry_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    branch table target for Sherry move 01's Routine_1
*/
static VOID Sherry_mv01_br(register ENEMY_WORK* pEm);

/*
    branch table target for Sherry move 02's Routine_1
*/
static VOID Sherry_mv02_br(register ENEMY_WORK* pEm);

/*
    empty routine
*/
static VOID Spl_nop_br(VOID);

/*
    branch table target for Sherry move 06's Routine_1
*/
static VOID Sherry_mv06_br(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Sherry move 06 step: direction-locked approach/attack toward the player using a cached Cdir_y pointer
*/
static VOID Sherry_mv06(register ENEMY_WORK* pEm);

/*
    branch table target for Sherry move 0b's Routine_1: tracks the nearest enemy and heads for it or
    for Dest_x/Dest_z depending on distance/Sca_info, mirroring Aida_mv0b_br_1
*/
static VOID Sherry_mv0b_br(register ENEMY_WORK* pEm);

/*
    Spl death-motion step 0
*/
extern VOID Spl_dm00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Spl death-motion step 1
*/
extern VOID Spl_dm01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Spl death routine, state 0
*/
extern VOID Spl_die00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

#endif // SPL_AUTO_H
