/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM28.H
 */
#ifndef EM28_H
#define EM28_H

#include "DEF\TYPES.H"

struct tagEM28_FREE
{
    USHORT Ko_timer;        // frames before the offspring-spawn routine (0x601) may start again
    USHORT Re_timer;        // counts while roughly facing the player; high enough starts routine 0x201
    UCHAR Kudure_t;         // set to a random count and decremented; no code acts on it
    UCHAR At_timer;         // attack-cooldown timer
    USHORT Etc_flg;         // misc motion bit flags, see EM28_EF_* below
    SCHAR Ude_life;   // arm hit points
    UCHAR Iki_timer;        // breathing-animation step index
    SCHAR Dm_cnt;     // damage-reaction counter/flag byte
    UCHAR Mg_rout0;         // breath/smoke-effect routine step
    SCHAR Mg_timer0;  // breath/smoke-effect step timer
    SHORT Mg_dir;           // breath/smoke-effect direction, toward the player
    UCHAR Fire_c;           // fire/burn-reaction counter
};

struct tagEM28_P_FREE
{
    UCHAR R0;     // per-part routine-step counter (PARTS_W Free area)
};

#ifdef OVL_2B
#define EM_MAIN     Em228
#define PLDAMEGE_EM Pldamege_Em228
#define PLDIE_EM    Pldie_Em228
#else
#define EM_MAIN     Em128
#define PLDAMEGE_EM Pldamege_Em128
#define PLDIE_EM    Pldie_Em128
#endif

// PARTS_W.Be_flg bits used by EM28.C; the shared joint code (JOINT.C's ko_joint_trans2 and
// J_seq, and for the two own-scale bits also EM_SUB.C's Jh_sort) acts on them
#define EM28_PARTS_BE_MANUAL_XFORM 0x0040  // ko_joint_trans2 does not rebuild Workm; set on part 9, which Em28_ude moves by hand
#define EM28_PARTS_BE_FIXED_ROT    0x0200  // J_seq does not rebuild the rotation matrix M; set on parts 10-12 from Em28_dm00 until Em28_ude resets them
#define EM28_PARTS_BE_SELF_SCALE   0x0400  // the part is drawn scaled by its own Size_x/y/z, turning with the part; used while parts grow
#define EM28_PARTS_BE_PARENT_SCALE 0x0800  // ko_joint_trans2 rebuilds Workm with the part's offset scaled by its parent's Size_x/y/z; set on follower parts of a growing chain
#define EM28_PARTS_BE_AXIS_SCALE   0x2000  // the part is drawn scaled by its own Size_x/y/z along world axes; used by the arm debris (Em28_ude) and the death collapse (Em28_die00)
#define EM28_PARTS_BE_SPIT_GROW    0x4000  // ko_joint_trans2 does not draw the part; set on part 2 by Em28_Init (never cleared here) and on parts 4 and 13-15 by Em28_mv08, which clears it on 13-15 as they start to grow and on 4 when parts 2 and 3 do

// EM28_FREE.Etc_flg bits (EM28.C)
#define EM28_EF_ARM_LOST     0x0001  // Em28_ude: arm just severed, starts the regrow effect
#define EM28_EF_ARM_REGROW   0x0002  // Em28_ude: arm regrowth effect running
#define EM28_EF_SHRINK_DONE  0x0008  // Em28_mv08: head shape has finished shrinking
#define EM28_EF_GROW_16Y     0x0010  // Em28_mv08: pSin_parts_ptr+16 Y growth finished
#define EM28_EF_GROW_16XZ    0x0020  // Em28_mv08: pSin_parts_ptr+16 X/Z growth finished
#define EM28_EF_GROW_18Y     0x0040  // Em28_mv08: pSin_parts_ptr+18 Y growth finished
#define EM28_EF_GROW_18XZ    0x0080  // Em28_mv08: pSin_parts_ptr+18 X/Z growth finished
#define EM28_EF_BREATH       0x0100  // breathing-sway animation of part 1 active (EM_MAIN)
#define EM28_EF_KNOCKBACK    0x0200  // Em28_dm00: knockback slide in progress
#define EM28_EF_SPAWNED      0x0400  // Em28_mv06: offspring enemy slot cleared once
#define EM28_EF_KNOCKBACK2   0x1000  // Em28_dm01/Em28_dm02: knockback reaction in progress
#define EM28_EF_DIE_RESTORE  0x2000  // Em28_Die: death resumes the saved routine instead of dying
#define EM28_EF_NECK_LOCK    0x4000  // disables the EM_MAIN neck turn

/*
    per-frame entry: sets the route point toward the player (Root_ck); then,
    unless STOP_ENEMY_MOVE is set, counts down the timers, runs the
    Routine_0 handler, moves the eye texture (part 1), applies the breathing
    morph, the pending Em28_mgdm effect and the arm sequence, adds a third of
    the eased neck yaw toward the player to each of parts 2-4 (unless
    NECK_LOCK), places the boxes, pushes this work out of other enemies and
    checks scenery collision
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func callback: Kg_Jh_move, which applies and draws the joint
    mesh on part 2
 */
static VOID Em28_after(ENEMY_WORK* pEm);

/*
    sets Life (600; in easy mode 450 with SYS_ALT_DATA_SET, else 400), the
    three boxes, EF and eye state, part scales, handlers and the after-draw
    callback. Type low bits 1 start walking (routine 1) with breathing; any
    other value shrinks parts, sets EM_TYPE_SCE_FLG and starts routine 8
 */
static VOID Em28_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em28_Move_type entry for the low six bits of Type
 */
static VOID Em28_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the move handler for the Routine_1
    that results
 */
static VOID Em28_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em28_Move_type00 with the type-1 tables, which are empty
 */
static VOID Em28_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    always switches to routine 1; two Goto00_ck results are discarded
 */
static VOID Em28_mv00_br(ENEMY_WORK* pEm);

/*
    plays motion 0 from a random frame; Em28_mv00_br leaves routine 0 before
    this handler is dispatched through the type tables
 */
static VOID Em28_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from walking, picks the turn-around (routine 2: player within 6000 and
    more than 0x4C8 off the facing, with Re_timer above 60; Re_timer counts
    while the player is more than 0x400 off), the spawn (6: Ko_timer 0, under
    5 enemies, point 2000 ahead clear), the arm swipe (3: player ahead within
    3500, its Damage_cnt and At_timer 0) or the backward walk (9: ahead within
    2000); the later tests win. also counts down Kudure_t
 */
static VOID Em28_mv01_br(ENEMY_WORK* pEm);

/*
    walks forward with root motion, turning toward the route point while the
    speed is above 10; adds 50 to the frame's speed when it is outside the
    current camera cut's quad
 */
static VOID Em28_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv02_br(ENEMY_WORK* pEm);

/*
    turn-around: plays motion 8 while turning away from the player, then adds
    a half turn to the facing and walks. sets DIE_RESTORE (a hit clears it,
    see Em28_Damage), and meanwhile keeps Dm_cnt set and the arm points above
    0
 */
static VOID Em28_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv03_br(ENEMY_WORK* pEm);

/*
    arm swipe: aims during the early frames (giving up if the player gets away)
    and on frames 54-75 hits once if the arm reaches the player: 30 damage,
    the player goes to the enemy-damage or death routine, with vibration,
    sound and effects. turns 0x400 when the motion ends. meanwhile keeps
    Dm_cnt set, the arm points above 0 and At_timer at 15
 */
static VOID Em28_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv04_br(ENEMY_WORK* pEm);

/*
    plays motion 2 with its root motion, then switches to routine 5
 */
static VOID Em28_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv05_br(ENEMY_WORK* pEm);

/*
    plays motion 3 with its root motion, then switches to routine 1
 */
static VOID Em28_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv06_br(ENEMY_WORK* pEm);

/*
    spawns up to three enemy 0x27 works (Type 2) at part 4 during motion 5
    (the first without checking the enemy count; the first use also frees the
    work in G.pEnemy[3]), then sets the spawn cooldown and goes to routine 1,
    or to the swipe if the player is within 4000 with Damage_cnt 0
 */
static VOID Em28_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv07_br(ENEMY_WORK* pEm);

/*
    plays motion 10 with its root motion, then switches to routine 1
 */
static VOID Em28_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_mv08_br(ENEMY_WORK* pEm);

/*
    start-up sequence: waits for Sce_free0 bit 0, twitches, then grows the
    shrunken parts toward full size while reducing the part 1 morph from
    0x1000 to 0 (breathing starts when it gets there), with effects; finally
    clears EM_TYPE_SCE_FLG and walks
 */
static VOID Em28_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns to walking when the player is beyond 3500, which overrides the
    other tests. else swipes when the player is ahead (Damage_cnt and At_timer
    0) with Timer0 under 30, or turns around when Re_timer is above 90 and the
    player is more than 0x5F4 off the facing. Re_timer gains 2 a frame while
    the player is more than 0x400 off
 */
static VOID Em28_mv09_br(ENEMY_WORK* pEm);

/*
    moves backwards at speed 10 for 130-161 frames, then walks. Spd_x stays
    10, so neither turn toward the player is reached
 */
static VOID Em28_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit effects for weapon numbers 10 and 16
 */
static VOID Em28_firedm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 11, also used by Em28_dm02 for 17
 */
static VOID Em28_ryudm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 9
 */
static VOID Em28_bomdm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 17
 */
static VOID Em28_bom2dm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 14 on several parts; nonzero Flg adds two
    more
 */
static VOID Em28_spdm(ENEMY_WORK* pEm, UCHAR Flg);

/*
    while Mg_rout0 is set (weapon numbers 5 and 6), spawns four effects a
    frame for four frames (and one more on the first), along a line running
    from the enemy away from the direction the player was in when it started
 */
static VOID Em28_mgdm(ENEMY_WORK* pEm);

/*
    damage routine (Routine_1 = weapon number). first call: hit effects, arm
    damage (the arm points reach 0 only with the player on one side) and
    DIE_RESTORE cleared. if EF->Dm_cnt is set, the saved routine is restored
    and carries on with no new reaction. otherwise, or when the restored
    routine is itself a damage routine, runs Em28_dm00 if the arm points are
    0, else the Em28_dm entry for the weapon and Damage_no
 */
static VOID Em28_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arm-loss reaction: detaches the arm and staggers about for 180 frames,
    then signals the regrowth, plays motions 11 and 3 and walks with 6 arm
    points again
 */
static VOID Em28_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arm sequence, pP_ptr = part 9, called every frame: after ARM_LOST the arm
    falls and bounces, flattens and fades; once part 9's Timer0 reads 255,
    parts 12 down to 9 grow back one at a time
 */
static VOID Em28_ude(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    flinch: plays motion 6 with its root motion, then walks
 */
static VOID Em28_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy flinch (weapon numbers 11, 14 and 17): motion 6, then effects and
    motion 10, then walks; 14 also repeats the Em28_spdm effects. sets
    KNOCKBACK2 and, unlike Em28_dm01, never clears it
 */
static VOID Em28_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death routine: with DIE_RESTORE set, puts Life at 0 and carries on with the
    saved routine; otherwise runs Em28_die00
 */
static VOID Em28_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: marks the enemy dead, plays the death motion with weapon effects,
    then collapses (flattening the parts, shrinking the boxes, changing colour
    and shadow). finally hides every part but part 1, spawns enemy 0x27 works
    until the enemy count reaches 4, twitches part 1 for 500 frames and then
    stops the breathing animation
 */
static VOID Em28_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Em28_sce entry for Routine_1; the table is empty
 */
static VOID Em28_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em28_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty: Routine_0 7 does nothing
 */
static VOID Em28_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side handler while held by this enemy (pEm is the player work):
    runs the Pldamage_Em28_tbl entry for Routine_1; both are Em28_pldm00
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit player: plays motion Routine_1 and its sound with root motion, then
    returns the player to routine 1
 */
static VOID Em28_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backward slide of the player through two motions with falling speed, then
    back to routine 1 with neck rotation left disabled. not referenced
 */
static VOID Em28_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Pldie_Em28_tbl entry for Routine_1; the table is empty
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eases the eye texture offsets (v within 3, u within 15) toward their
    targets and shifts the listed polygons of part pP_ptr by this frame's
    change
 */
static VOID Em28_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif // EM28_H
