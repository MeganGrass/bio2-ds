/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM36.H
 */
#ifndef EM36_H
#define EM36_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "SPL.H"
#include "DEF\FLAG.H"


// EM36_FREE.Etc_flg bits (struct declared in EM_SUB.H)
#define EM36_ETC_DM_TIMER       0x01    // Dm_timer0/Dm_cnt damage-reaction countdown is running
#define EM36_ETC_ROUTINE_BUSY   0x02    // an exclusive move (attack lunge or damage knock-back) owns Routine_2
#define EM36_ETC_DYING          0x04    // fatal damage has landed; the enemy is moving into its death sequence
#define EM36_ETC_CORE_FIXED     0x08    // core-part idle wobble is frozen (post-death/quake state)

#ifdef OVL_37
#define EM_MAIN     Em236
#define EM_PLDM     Pldamege_Em236
#define EM_PLDIE    Pldie_Em236
#else
#define EM_MAIN     Em136
#define EM_PLDM     Pldamege_Em136
#define EM_PLDIE    Pldie_Em136
#endif

// retail narrows Direction_ck's arguments and result to 16 bits; the shared
// prototype takes and returns LONG
#define Direction_ck ((SHORT (*)())Direction_ck)

/*
    most callees (Rnd, Joint_move, Oba_set_ofs, Rot_neck_em_n, ...) and the
    later-defined statics of this file are called without a prototype in
    scope (implicit int declarations, arguments passed unnarrowed), matching
    the retail call sites; the handful declared below are old-style
    file-scope declarations with no parameter list, for the same reason
*/
extern UCHAR Sa_morph_trans(); // TMD vertex morph (resident)
extern VOID Pad_vib_set0();    // Dual Shock vibration helper (resident)
extern VOID Pad_vib_set1();    // Dual Shock vibration helper (resident)
extern VOID Pad_vib_fade_set(); // Dual Shock vibration fade helper (resident)
extern UCHAR Rnd();            // returns a pseudo-random byte
extern ULONG Joint_move();     // old-style declaration, no parameter list
extern ULONG Jh_set();         // old-style declaration, no parameter list

/*
    top-level per-frame update entry point for this enemy
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    runs the jaw-hinge part update once movement is done
*/
static VOID Em36_after(ENEMY_WORK* pEm);

/*
    resets this enemy's work block for a fresh spawn
*/
static VOID Em36_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    top-level movement dispatcher: picks the active movement sub-type
*/
static VOID Em36_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement sub-type 0: picks the active movement pattern
*/
static VOID Em36_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 00
*/
static VOID Em36_mv00_br(ENEMY_WORK* pEm);

/*
    movement pattern 00
*/
static VOID Em36_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 01
*/
static VOID Em36_mv01_br(ENEMY_WORK* pEm);

/*
    movement pattern 01
*/
static VOID Em36_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 02
*/
static VOID Em36_mv02_br(ENEMY_WORK* pEm);

/*
    movement pattern 02
*/
static VOID Em36_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 03
*/
static VOID Em36_mv03_br(ENEMY_WORK* pEm);

/*
    movement pattern 03
*/
static VOID Em36_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 04
*/
static VOID Em36_mv04_br(ENEMY_WORK* pEm);

/*
    movement pattern 04
*/
static VOID Em36_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 05
*/
static VOID Em36_mv05_br(ENEMY_WORK* pEm);

/*
    movement pattern 05
*/
static VOID Em36_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 06
*/
static VOID Em36_mv06_br(ENEMY_WORK* pEm);

/*
    movement pattern 06
*/
static VOID Em36_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 07
*/
static VOID Em36_mv07_br(ENEMY_WORK* pEm);

/*
    movement pattern 07
*/
static VOID Em36_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 08
*/
static VOID Em36_mv08_br(ENEMY_WORK* pEm);

/*
    movement pattern 08
*/
static VOID Em36_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch/dispatch entry for movement pattern 09
*/
static VOID Em36_mv09_br(ENEMY_WORK* pEm);

/*
    movement pattern 09
*/
static VOID Em36_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire-weapon damage effect burst
*/
static VOID Em36_firedm(ENEMY_WORK* pEm);

/*
    flamethrower-weapon damage effect burst
*/
static VOID Em36_ryudm(ENEMY_WORK* pEm);

/*
    explosive-weapon damage effect burst
*/
static VOID Em36_bomdm(ENEMY_WORK* pEm);

/*
    small-arms damage effect burst
*/
static VOID Em36_spdm(ENEMY_WORK* pEm);

/*
    top-level damage dispatcher
*/
static VOID Em36_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage sub-state 00
*/
static VOID Em36_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    top-level death dispatcher
*/
static VOID Em36_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death-sequence sub-state 00
*/
static VOID Em36_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted scenario/cutscene handler
*/
static VOID Em36_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario sub-state 00
*/
static VOID Em36_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle handler once this enemy is dead
*/
static VOID Em36_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    this overlay's exported player-damage entry point (EM_MAIN caller side)
*/
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction pose
*/
static VOID Em36_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage reaction pose, variant 01
*/
static VOID Em36_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    this overlay's exported player-death entry point
*/
VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-death reaction pose
*/
static VOID Em36_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jaw-hinge part init
*/
static ULONG G5a_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    jaw-hinge part movement
*/
static VOID G5a_Jh_move(ENEMY_WORK* pEm);

/*
    core-part movement dispatcher
*/
static VOID Em37_K(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core movement state 00
*/
static VOID Em37_K_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core movement state 01
*/
static VOID Em37_K_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core movement state 02
*/
static VOID Em37_K_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core movement state 03
*/
static VOID Em37_K_mv03(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core movement state 04
*/
static VOID Em37_K_mv04(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    core movement state 05 (name unknown)
*/
static VOID func_80104B94(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    sets the movement routine on every core part
*/
static VOID Em36_set_em37_all(ULONG R);

/*
    sets the movement routine on one core part
*/
static VOID Em36_set_em37_1set(ULONG No, ULONG R);

/*
    screen-shake effect while a quake is active
*/
static INT Em36_mv_quake(ENEMY_WORK* pEm);

/*
    sets a core part's destination offset
*/
static VOID Em36_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y);

/*
    eye-part movement for medama entry No
*/
static VOID Em36_core_me_mv(ENEMY_WORK* pEm, UCHAR No);

/*
    handles the post-death wait before this enemy is removed
*/
static VOID Em36_die_wait(ENEMY_WORK* pEm);

#endif // EM36_H
