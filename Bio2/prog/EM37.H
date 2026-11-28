/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM37.H
 */
#ifndef EM37_H
#define EM37_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SPL.H"
#include "DEF\FLAG.H"

/*
    tagPARTS_W.Be_flg bits used on this overlay's parts, with the meaning
    ko_joint_trans2 (JOINT.C) gives them; Jh_sort also reads bits 0x400
    and 0x2000
 */
// 0x40: no world-matrix rebuild from the parent; only Em37_part4_reveal_toggle uses it here (set and cleared on part 4)
#define EM37_PARTS_BE_FREEZE_XFORM      (1UL << 6)
// 0x400: scales the drawn part by its Size_x/y/z in its own frame; set on parts[0] by Em37_Init; Em37_mv0b clears it in state 6 and sets it again when state 9 has restored the length
#define EM37_PARTS_BE_SIZE_SCALE        (1UL << 10)
// 0x800: scales the part's position offset by its parent's Size_x/y/z; set on parts[1..3] by Em37_Init; Em37_mv0b clears it on parts[1] over the same span as 0x400
#define EM37_PARTS_BE_POS_SCALE_PARENT  (1UL << 11)
// 0x2000: scales the part by its Size_x/y/z along the world axes; set on parts[0] by Em37_mv0b over the span where 0x400 is clear
#define EM37_PARTS_BE_SIZE_SCALE_FIXED  (1UL << 13)
// 0x4000: the part is not drawn by ko_joint_trans2; set on parts[0..3] by Em37_Init (and again on parts[0] of slot 1 in Em37_mv08); Em37_part4_reveal_toggle clears and re-sets it on part 4
#define EM37_PARTS_BE_HIDDEN            (1UL << 14)

#ifdef OVL_38
#define EM_MAIN         Em237
#define PLDAMEGE_EM     Pldamege_Em237
#define PLDIE_EM        Pldie_Em237
#else
#define EM_MAIN         Em137
#define PLDAMEGE_EM     Pldamege_Em137
#define PLDIE_EM        Pldie_Em137
#endif

// cast to the signature this overlay calls Direction_ck with
#define Direction_ck    ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)

extern VOID Pad_vib_set0();            // queues a small-motor vibration (frames, delay)
extern VOID Pad_vib_set1();            // queues a large-motor vibration (frames, power, delay)
extern VOID Pad_vib_fade_set();        // queues a large-motor power ramp (frames, start, end, delay)

extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);        // applies the current motion frame; added to Routine_2 here as the motion-end flag
extern UCHAR Rnd(VOID);                                                                            // returns a random byte
extern VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);                         // turns Cdir_y toward a point
extern ULONG Jh_set(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh, ULONG Mem_top);              // sets up a vertex-blend group's work arrays
extern VOID Jh_sort(ENEMY_WORK* pEm, PARTS_W* pP_ptr);                                              // draws one part's polygons
extern VOID MulJh(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh);                               // blends a vertex-blend group between two parts
extern ULONG Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);                                        // hit box test; pushes pEm2 out of pEm1
extern ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG work_top);                                        // allocates a model's parts work area
extern VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm);                                                // plays an enemy sound effect
extern ULONG Pl_life_down(LONG Down_life, ULONG Mode);                                               // subtracts from the player's life
extern UCHAR Cdir_ck(ENEMY_WORK* pEm, ENEMY_WORK* pT);                                               // 1 if the two Cdir_y headings are within 0x400

/*
    per-frame update, skipped while Stop_flg bit 29 is set. a Type 8 work (the
    collision proxy) only runs Em37_ob_at1 and clears its active bit. others
    follow the body according to Nemoto_no, run the Routine_0 handler, quake,
    size sync, sound and hit test, and re-activate their proxy
    (G.pEnemy[No + 7]), copying their Be_flg bit 20 to it
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func hook: runs G5s_Jh_move while parts[0] is active
*/
static VOID Em37_after(ENEMY_WORK* pEm);

/*
    initialises a tentacle: basic work fields, hit boxes, shadow, slot number,
    damage/death handlers, parts scaling flags, vertex-blend groups (only when
    Pos_y is 0 on entry) and a Type 8 collision proxy. the proxy's own call
    returns after the slot number, with four hit boxes enabled and their
    widths changed. starts at move 08, or move 0f for Type 1
*/
static VOID Em37_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches through Em37_Move_type[Type & 0x3F]
*/
static VOID Em37_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// runs the Routine_1 branch check and move handler from the type00 tables
static VOID Em37_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// same through the type01 tables, which are empty; not referenced by Em37_Move_type
static VOID Em37_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv00_br(ENEMY_WORK* pEm); // empty branch check

// idle: hides parts[0] (clears its active bit), unlocks the neck body yaw and sets Timer0
static VOID Em37_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv01_br(ENEMY_WORK* pEm); // empty branch check

/*
    aims at the player, stretches the tentacle out, holds briefly, retracts
    and returns to move 00; no hit test
 */
static VOID Em37_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv02_br(ENEMY_WORK* pEm); // empty branch check

/*
    faces the player, stretches out and swings until the tip probe passes
    y -400 (an EM37_ATK_HIT gives a hit reaction without life loss), curls
    back, retracts and returns to move 00
 */
static VOID Em37_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv03_br(ENEMY_WORK* pEm); // empty branch check

/*
    strike at the per-slot angle in Em37_mv03_dir_tbl with one of two random
    motions; damages the player on EM37_ATK_HIT1 inside the second
    Em37_mv03_tbl frame window while the body's Life >= 0, then retracts.
    sets this tentacle's Syoku_flg bit in the body until it is back in
    move 00
 */
static VOID Em37_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv04_br(ENEMY_WORK* pEm); // empty branch check

// idle motion, turning Cdir_x toward the player; when Timer1 expires picks a new motion once (it reloads Timer0, not Timer1)
static VOID Em37_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv05_br(ENEMY_WORK* pEm); // empty branch check

// aims at the player, stretches to full length, then switches to move 04
static VOID Em37_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv06_br(ENEMY_WORK* pEm); // empty branch check

// shrinks the tentacle to nothing, then returns to move 00
static VOID Em37_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv07_br(ENEMY_WORK* pEm); // empty branch check

// plays motion 7 turning Cdir_x toward a point 500 above the player's root part, then switches to move 04
static VOID Em37_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv08_br(ENEMY_WORK* pEm); // empty branch check

/*
    sequence stepped partly by Em36_mv02 through Routine_2: waits at length 0,
    stretches out (1-2), jolts in x (3-4), shakes (6), then shrinks while
    turning (8)
 */
static VOID Em37_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv09_br(ENEMY_WORK* pEm); // empty branch check

/*
    stretches out at the per-slot pose and swings until the tip probe leaves
    its y/z limits, curls back and waits (6); Em36_mv02 then sets Routine_2
    to shake (7) and retract (9). stops in state 10
 */
static VOID Em37_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0a_br(ENEMY_WORK* pEm); // empty branch check

/*
    stretches out at the per-slot pose and sways, changing idle motion at
    random intervals; Routine_2 4 (set from outside) plays motion 7 or 8 and
    goes back to swaying
 */
static VOID Em37_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0b_br(ENEMY_WORK* pEm); // empty branch check

/*
    stretches out at a random Em37_mv0b_tbl pose and swings (an EM37_ATK_HIT
    costs life) until the tip probe leaves its limits, then curls and waits
    (6). Em36_mv01 sets Routine_2 to shake (7) and retract (9); in states 6-8
    the length follows the tentacle's x movement. state 0 clears this
    tentacle's Syoku_flg bit
 */
static VOID Em37_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0c_br(ENEMY_WORK* pEm); // empty branch check

/*
    stretches out 0x400 below the Em37_mv03_dir_tbl angle, plays motion 0x16
    while turning Cdir_z, then retracts; no hit test. sets this tentacle's
    Syoku_flg bit until it is back in move 00
 */
static VOID Em37_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0d_br(ENEMY_WORK* pEm); // empty branch check

/*
    stretches out while turning toward the player, then plays the per-slot
    motion. on frames 26..32 an EM37_ATK_HIT1 damages the player (Routine
    0x305), or, if this tentacle has not hit yet, the player's Damage_cnt is
    already set and Life >= 0, damages with Routine 0x405. then retracts.
    sets this tentacle's Syoku_flg bit and Be_flg bit 20 until it is back in
    move 00
 */
static VOID Em37_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0e_br(ENEMY_WORK* pEm); // empty branch check

/*
    death: stretches out and writhes with spray effects, falls and bounces on
    the floor (vibration), darkens, then flattens and fades (states 0..7).
    turns collision off for itself and its proxy and sets its Syoku_flg bit,
    which this move never clears
 */
static VOID Em37_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0f_br(ENEMY_WORK* pEm);                        // empty branch check
// holds at full length with collision off until Sce_free0 bit 0 is set, plays motion 13, then sets the length to 0 and switches to move 08
static VOID Em37_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches through Em37_dm[Routine_1 - 1][Damage_no]; the table has no
    entries
*/
static VOID Em37_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; not referenced by any table
static VOID Em37_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; not referenced by any table

/*
    dispatches through Em37_die[Routine_1 - 1][Damage_no]; the table has no
    entries
*/
static VOID Em37_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; not referenced by any table

/*
    dispatches through Em37_sce[Routine_1]; the table has no entries
*/
static VOID Em37_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; not referenced by any table

/*
    routine 7: does nothing
*/
static VOID Em37_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage handler registered in G.pPldamage_Em (pEm is the player);
    dispatches through Pldamage_Em37_tbl[Routine_1]
*/
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// Routine_1 0 and 1: hit reaction with a decaying push toward the body (G.pEnemy[2])
static VOID Em37_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// Routine_1 2: slides the player backward until a wall is hit, then plays the recovery motions
static VOID Em37_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);
// Routine_1 3: motion 0x04 with a decaying push toward the body, then the recovery motions
static VOID func_801046AC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);
// Routine_1 4: as func_801046AC with motion 0x05, plus two footstep sounds
static VOID Em37_pldm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler registered in G.pPldie_Em; dispatches through
    Pldie_Em37_tbl[Routine_1], which has no entries
*/
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rebuilds the root matrix from the enemy's Cdir and chains the world
    matrices of parts[0..3]
*/
static VOID Em37_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    rebuilds the local rotation matrices of parts[0..3] from their Cdir;
    pEm is not used
*/
static VOID Em37_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// sets up the three vertex-blend groups on parts[0] from Mem_top; returns the next free address
static ULONG G5s_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

// blends the three vertex-blend groups into parts[0] and draws it (Jh_sort)
static VOID G5s_Jh_move(ENEMY_WORK* pEm);

/*
    Goto00 in the y/z plane: turns Cdir_x toward the point by Add_dir,
    snapping when within Add_dir
*/
static VOID Goto00_x(ENEMY_WORK* pEm, LONG Vec_y, LONG Vec_z, SHORT Add_dir);

// places attack boxes 0..3 along parts[1] to parts[0], clears both hit bits and sets EM37_ATK_HIT from Oba_ck_hit(player, tentacle). that call returns 0 while the tentacle has Be_flg bit 2, which Em37_Init sets
static VOID Em37_ob_at(ENEMY_WORK* pEm);

// for a Type 8 proxy: places its boxes on parts[3..1] of G.pEnemy[No - 1] (its owner, 4 table slots lower), pushes the player out of them and stores both hit bits on the owner
static VOID Em37_ob_at1(ENEMY_WORK* pEm);

/*
    takes the first inactive G.pEnemy slot from index 2, builds a new enemy
    work in free work memory with pMoto's model and motion data, and
    allocates its parts. returns 0 past 0x8018FFFF. Id is not used
*/
static ENEMY_WORK* EM37_Set_enemy_work(UCHAR Id, ENEMY_WORK* pMoto);

/*
    sets this tentacle's bit (2 << No) in the body's Q0_t while Q_timer
    counts down, with vibration
*/
static VOID Em37_hari_quake(ENEMY_WORK* pEm);

// shows part 4 with its matrix frozen until a 150 count runs out, then hides it again (steps in Part4_state). nothing calls this, although Em37_mv0b sets Part4_state to 1
static VOID Em37_part4_reveal_toggle(ENEMY_WORK* pEm);

#endif      // EM37_H
