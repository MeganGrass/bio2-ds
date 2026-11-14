/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM34.H
 */
#ifndef EM34_H
#define EM34_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "SPL.H"
#include "DEF\FLAG.H"

// the generic Free[] area of the overlay ENEMY_WORK begins 4 bytes after the
// shared ENEMY_WORK.Free (two halfwords precede it in retail)
#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])

// byte timer that follows the last EM34_FREE member in the generic Free[]
// area (no member of that name in the shared EM34_FREE)
#define EM34_RETAIL_24(pEm) (EM_FREE_AREA(pEm)[sizeof(EM34_FREE)])

// retail narrows the four Direction_ck arguments to 16 bits (lh) at the
// call; the shared prototype takes LONG
#define Direction_ck(Hx, Hz, Tx, Tz) Direction_ck((SHORT)(Hx), (SHORT)(Hz), (SHORT)(Tx), (SHORT)(Tz))

#ifdef OVL_36
#define EM_MAIN      Em234
#define PLDAMEGE_EM  Pldamege_Em234
#define PLDIE_EM     Pldie_Em234
#else
#define EM_MAIN      Em134
#define PLDAMEGE_EM  Pldamege_Em134
#define PLDIE_EM     Pldie_Em134
#endif

// pEm->pSin_parts_ptr[26].Be_flg bits (EM34.C) -- part 26 is this enemy's
// neck part (pEm->Neck_no = 26); PARTS_W.Be_flg is a generic field with
// per-overlay meaning (see JOINT.H), so this bit is local to EM34.C only
#define EM34_PARTS_BE_HEAD_GONE  0x4000  // the head has been severed from the neck part onward; set for the headless-from-spawn variant (Em34_Init, Type 3) and when the head is lost mid-fight or at the death-pose head-off transition (Em34_mv00, Routine_2 cases 5/6); cleared only by the headed-spawn init path (Em34_Init, Type 0)

/*
    most callees (Root_ck, Guide_check, Joint_move, Goto00_ck, Sca_ck_em,
    Oba_set_ofs, ...) and the later-defined statics of this file are called
    without a prototype in scope (implicit int declarations, arguments
    passed unnarrowed), matching the retail call sites; the handful declared
    below are old-style file-scope declarations with no parameter list,
    for the same reason
*/
extern UCHAR Rnd(VOID);     // returns a pseudo-random byte
extern ULONG Joint_move();  // old-style declaration, no parameter list
extern ULONG Jh_set();      // old-style declaration, no parameter list
extern VOID Add_speedXZ();  // old-style declaration, no parameter list
extern VOID Goto01();       // old-style declaration, no parameter list
extern VOID Goto00();       // old-style declaration, no parameter list
extern LONG Goto00_ck();    // old-style declaration, no parameter list

// per-frame think entry point: runs the root/guide checks, decrements the
// timers kept in the overlay Free[] area, dispatches to the current
// Routine_0 handler, then updates the mouth/jaw/neck/core parts and sound
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    runs the jaw-hinge part update once movement is done
*/
static VOID Em34_after(ENEMY_WORK* pEm);

/*
    resets this enemy's work block for a fresh spawn
*/
static VOID Em34_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    top-level movement dispatcher: picks the active movement sub-type
*/
static VOID Em34_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement sub-type 0: normal walking/attacking state machine
*/
static VOID Em34_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement sub-type 1: alternate (scripted) state machine
*/
static VOID Em34_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 00
*/
static VOID Em34_mv00_br(ENEMY_WORK* pEm);

/*
    movement pattern 00
*/
static VOID Em34_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 01
*/
static VOID Em34_mv01_br(ENEMY_WORK* pEm);

/*
    movement pattern 01
*/
static VOID Em34_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 02
*/
static VOID Em34_mv02_br(ENEMY_WORK* pEm);

/*
    movement pattern 02
*/
static VOID Em34_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 03
*/
static VOID Em34_mv03_br(ENEMY_WORK* pEm);

/*
    movement pattern 03
*/
static VOID Em34_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 04
*/
static VOID Em34_mv04_br(ENEMY_WORK* pEm);

/*
    movement pattern 04
*/
static VOID Em34_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 05
*/
static VOID Em34_mv05_br(ENEMY_WORK* pEm);

/*
    movement pattern 05
*/
static VOID Em34_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 06
*/
static VOID Em34_mv06_br(ENEMY_WORK* pEm);

/*
    movement pattern 06
*/
static VOID Em34_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 07
*/
static VOID Em34_mv07_br(ENEMY_WORK* pEm);

/*
    movement pattern 07
*/
static VOID Em34_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 08
*/
static VOID Em34_mv08_br(ENEMY_WORK* pEm);

/*
    movement pattern 08
*/
static VOID Em34_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 09
*/
static VOID Em34_mv09_br(ENEMY_WORK* pEm);

/*
    movement pattern 09
*/
static VOID Em34_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 0a
*/
static VOID Em34_mv0a_br(ENEMY_WORK* pEm);

/*
    movement pattern 0a
*/
static VOID Em34_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 0b
*/
static VOID Em34_mv0b_br(ENEMY_WORK* pEm);

/*
    movement pattern 0b
*/
static VOID Em34_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 0c
*/
static VOID Em34_mv0c_br(ENEMY_WORK* pEm);

/*
    movement pattern 0c
*/
static VOID Em34_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 0d
*/
static VOID Em34_mv0d_br(ENEMY_WORK* pEm);

/*
    movement pattern 0d
*/
static VOID Em34_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 0e
*/
static VOID Em34_mv0e_br(ENEMY_WORK* pEm);

/*
    movement pattern 0e
*/
static VOID Em34_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 0f
*/
static VOID Em34_mv0f_br(ENEMY_WORK* pEm);

/*
    movement pattern 0f
*/
static VOID Em34_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 10
*/
static VOID Em34_mv10_br(ENEMY_WORK* pEm);

/*
    movement pattern 10
*/
static VOID Em34_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// arms the claw-hit particle flag on the claw part selected by Flg
static INT Em34_Tume_color(ENEMY_WORK* pEm, ULONG Flg);

/*
    fire-weapon damage effect burst
*/
static VOID Em34_firedm(ENEMY_WORK* pEm);

/*
    flamethrower-weapon damage effect burst
*/
static VOID Em34_ryudm(ENEMY_WORK* pEm);

/*
    explosive-weapon damage effect burst
*/
static VOID Em34_bomdm(ENEMY_WORK* pEm);

/*
    heavy explosive-weapon damage effect burst
*/
static VOID func_80106004(ENEMY_WORK* pEm);

/*
    small-arms damage effect burst
*/
static VOID Em34_spdm(ENEMY_WORK* pEm);

/*
    magnum-weapon damage effect burst
*/
static VOID Em34_mgdm(ENEMY_WORK* pEm);

/*
    top-level damage dispatcher
*/
static VOID Em34_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage reaction, weapon class 33
*/
static VOID Em34_Damage_33(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage sub-state 00 of weapon class 33
*/
static VOID Em34_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage reaction, weapon class 34
*/
static VOID Em34_Damage_34(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage sub-state 00 of weapon class 34
*/
static VOID Em34_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    top-level death dispatcher
*/
static VOID Em34_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted scenario/cutscene handler
*/
static VOID Em34_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario sub-state 00
*/
static VOID Em34_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle handler once this enemy is dead
*/
static VOID Em34_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction pose
*/
static VOID Em34_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction pose, variant 01
*/
static VOID Em34_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-death reaction pose, variant 00
*/
static VOID Em34_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-death reaction pose, variant 01
*/
static VOID Em34_pldie01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mouth-part movement dispatcher
*/
static VOID Em34_kuchi_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 0
*/
static VOID Em34_kuchi_mv0(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 1
*/
static VOID Em34_kuchi_mv1(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 2
*/
static VOID Em34_kuchi_mv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 3
*/
static VOID Em34_kuchi_mv3(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 4
*/
static VOID Em34_kuchi_mv4(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 5
*/
static VOID Em34_kuchi_mv5(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth-part animation frame 6
*/
static VOID Em34_kuchi_mv6(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    this overlay's exported player-damage entry point (EM_MAIN caller side)
*/
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    this overlay's exported player-death entry point
*/
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jaw-hinge part init
*/
static ULONG Em34_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    jaw-hinge part movement
*/
static VOID Em34_Jh_move(ENEMY_WORK* pEm);

/*
    neck part movement
*/
static VOID Em34_kubi(ENEMY_WORK* pEm);

/*
    death-sequence sub-state 00
*/
static VOID Em34_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    builds a movement speed vector from a facing direction
*/
static VOID Em34_dir_spd(ENEMY_WORK* pEm, SHORT Dir, SVECTOR* pSpd);

/*
    wall-facing direction from a side flag
*/
static ULONG Em34_kabe_dir(ENEMY_WORK* pEm, SHORT Ck);

/*
    builds the right-hand attack matrix
*/
static VOID Em34_hand_right(ENEMY_WORK* pEm, MATRIX* pM);

/*
    builds the left-hand attack matrix
*/
static VOID Em34_hand_left(ENEMY_WORK* pEm, MATRIX* pM);

/*
    foot-plant position/speed correction
*/
static VOID Foot_set_Em34(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no);

/*
    eye-part movement for medama entry No
*/
static VOID Em34_core_me_mv(ENEMY_WORK* pEm, UCHAR No);

/*
    old-style declaration: callers pass unnarrowed ints, no implicit-decl blocks (as retail)
*/
static VOID Em34_core_set_dest();

/*
    distance to a position offset from the player, with an occupied-spot retry
*/
static ULONG Em34_pl_pos(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG L, USHORT Flg);

/*
    picks this enemy's up/down spawn positions relative to the player
*/
static VOID Em34_pos_set(ENEMY_WORK* pEm);

#endif    // EM34_H
