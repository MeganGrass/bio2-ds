/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM33.H
 */
#ifndef EM33_H
#define EM33_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"
#include "STATUS.H"

// EM3300 (OVL_35) entry point names
#ifdef OVL_35
#define Em133           Em233
#define Pldamage_Em133  Pldamage_Em233
#define Pldie_Em133     Pldie_Em233
#endif

// life taken from the player
#ifdef LOCALE_JA_JP
#define EM33_CRITICAL_DAMAGE   5     // grab hit in Em33_Mv_critical00
#define EM33_COMBO_DAMAGE      15    // combo hit
#define EM33_COMBO_DAMAGE_LOW  5     // combo hit with Type bit 1 set
#else
#define EM33_CRITICAL_DAMAGE   10    // grab hit in Em33_Mv_critical00
#define EM33_COMBO_DAMAGE      20    // combo hit
#define EM33_COMBO_DAMAGE_LOW  10    // combo hit with Type bit 1 set
#endif

typedef struct EM33_FREE
{
    UCHAR Status;           // walk/turn motion base (motion Status + 1); nonzero makes Mv_atck_ck pick the combo
    UCHAR Biri_cnt;         // frames of shock sparks left
    SHORT Em_keep;          // scratch: turn step, arm index (0 or 1) or target heading, by routine
    UCHAR No_atck[2];       // attack cooldown per arm, in frames
    UCHAR Rno1_stk;         // Routine_1 saved by Em33_Move
    UCHAR Rno2_stk;         // Routine_2 saved by Em33_Move
    UCHAR Rno3_stk;         // Routine_3 saved by Em33_Move
    UCHAR Jump_flg;         // 1 while in a jump or the death leap
    UCHAR Jump_on;          // unused
    UCHAR No_fire;          // cooldown of the damage type 16 sprays, in frames
    UCHAR Turn_on;          // nonzero makes Mv_turn_ck always start a turn
    UCHAR Stay;             // frames spent barely moving against solid collision
    SHORT Dmg_stk;          // stagger budget, 40 at start, lowered per hit; 0 or less starts a stagger
    UCHAR Core_rno0;        // eye routine (Mv_core_tbl index)
    UCHAR Core_rno1;        // eye sub-step
    UCHAR Core_free;        // eye wait or morph counter
    UCHAR No_jump;          // jump cooldown, in frames
    UCHAR Heart_rno0;       // heart pulse step: 0 start, 1 grow, 2 shrink
    UCHAR Heart_stop;       // nonzero holds the heart pulse
    SHORT Heart_size;       // heart pulse morph weight, 0 to 0x2800
    SCHAR Turn_keep;        // side of the last turn, -1 or 1
    UCHAR Turn_rev;         // turns to the same side in a row
    UCHAR Yure_time;        // frames of screen shake left
    UCHAR Yure_type;        // STAT_QUAKE_SMALL_NO or STAT_QUAKE_LARGE_NO: the quake bit set in G.Status_flg
    UCHAR No_yoro;          // nonzero suppresses the stagger
    UCHAR Padd00;           // pad
    SHORT Spdx_stk;         // Spd_x saved by Em33_Move
    SHORT Spdy_stk;         // Spd_y saved by Em33_Move
    SHORT Spdz_stk;         // Spd_z saved by Em33_Move
    UCHAR Mg_r0;            // magnum spray step: 0 idle, 1 start, 2 running
    UCHAR Mg_t0;            // magnum spray effect counter
    SHORT Mg_dir;           // magnum spray direction, toward the player
} EM33_FREE;

/*
    per-frame update, skipped while STOP_EM is set: counts the cooldowns down,
    runs the Routine_0 handler, then neck, shock sparks, eye, heart, magnum
    spray and collision; Stay counts the frames it barely moves against solid

    pEm       enemy work
 */
VOID Em133(ENEMY_WORK* pEm);

/*
    clears the private work, sets life (900, 750 easy), parts, shadow, hit box
    and the player callbacks; Type 1 starts waiting, EM_TYPE_SCE_FLG | 0x2002
    the scenario, others the entrance

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Em33_Move_tbl[Routine_1], saves the routine bytes and speed for the
    damage routine, and updates the screen shake

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    entrance: dispatches on Routine_2 through Mv_tojo_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the entrance pose once (scaled model, morph weights, parts 20-22
    flattened, heart stopped, undamageable) and advances when Sce_free0 is 1

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays and moves by the entrance motion until Sce_free0 is 2

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    steps the motion and lowers Timer0 by Rate, not below 0

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
    Rate      amount taken off Timer0
    returns   high half of the current sequence word
 */
static ULONG Mv_tojo20_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, SHORT Rate);

/*
    lowers Timer0 by 0x200, not below 0, and uses it as the morph weight of
    parts 9 and 6

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Mv_tojo20_1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    once Sce_free0 is 3, runs the staged transformation (flickering and
    fading morph weights, model size pulses, heart start, parts 20-22
    growing), then sets Sce_free1 and advances

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    one frame later, clears the entrance scaling and morph weights and
    switches to Em33_Mv_taiki, damageable

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_Mv_tojo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits 60 frames in motion 0, then walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks (motion Status + 1), turning toward the Root_ck waypoint while the
    player's life is not negative; when stuck for over 20 frames first turns
    to the area's esc_rot_tbl heading (up to 45 frames); runs the attack,
    turn and jump checks every frame

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    may switch to the critical, arm attack or combo routine from player
    life, range, bearing and cooldowns; with Status 0 and both arms cooling
    down, clears one cooldown at random

    pEm       enemy work
    returns   1 if it switched routine, -1 if it cleared a cooldown, else 0
 */
static LONG Mv_atck_ck(ENEMY_WORK* pEm);

/*
    turns toward the player at double motion speed until facing or for 32
    frames, then walks, running the attack and jump checks. Turn_rev counts
    turns to the same side as the previous one; at 3 the turn step is
    reversed and the count cleared

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the turn routine when a living player within 4500 is off
    the heading, at random or always while Turn_on is set

    pEm       enemy work
 */
static VOID Mv_turn_ck(ENEMY_WORK* pEm);

/*
    dispatches on Routine_2 through Mv_atck_tbl, then sprays blood from the
    attacking arm while Timer3 counts down

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts an arm swing and sets Routine_2 to 1; unless Routine_3 is set
    (follow-up swing), picks the arm on the player's side and rolls (4 in
    16, in Timer1) whether a follow-up may be tried

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the swing with arm hit and spark tests; if a follow-up was rolled,
    on sequence flag 0x20000 either chains one swing with the other arm or
    sets Turn_on; when the swing ends sets the arm's cooldown (not with
    Turn_on) and No_jump and returns to walking, unless the turn or kill
    check switches routine

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on sequence flag 0x1000000, if the part hits the room collision inside a
    fixed X/Z box, plays a sound and spawns type 6 effects on parts
    no-1..no+1

    pEm       enemy work
    no        arm part number
    returns   1 if the effects were spawned, else 0
 */
static LONG Arm_spark_ck(ENEMY_WORK* pEm, UCHAR no);

/*
    resumes the swing motion at a later frame with type 6 effects on the
    arm, then walks with that arm's cooldown at 30. nothing in this file
    selects this stage

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the player's life is negative, switches to Em33_Mv_taiki and sets
    EM_BE_DYING, SC_AT and EM_BE_OBJ_INTERACT

    pEm       enemy work
 */
static VOID Mv_kill_ck(ENEMY_WORK* pEm);

/*
    dispatches on Routine_2 through Mv_combo_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo opening: a lunge turning by a step chosen at the start; a hit
    goes on to Em33_Mv_combo10, a miss plays motion 12, then sets Status 0
    and No_atck[0] 30 and walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo swings: while sequence bits 16-18 hold a hit number other than
    the last one that landed, tests that hit, with sound and blood on a hit;
    the first 4 frames spray blood from part 9; runs the spark test
    every frame; goes on to Em33_Mv_combo20 when the motion ends

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo end: plays motion 6, then motion 0 for 31 frames, sets Status 0
    and No_atck[0] 60, and walks (or waits if the player is dead)

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_2 through Mv_critical_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab attempt: on a touch, goes to the kill if the player's life is
    below 20 and the player's heading is over a quarter turn from the
    enemy's, otherwise does EM33_CRITICAL_DAMAGE damage (or kills); a miss
    ends in walking

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab kill: binds the player in Routine_0 6, sets game over, and plays
    it out with blood and part darkening driven by the sequence flags

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    after the kill: plays motion 6, then holds motion 0 for good

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_2 through Mv_jump_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jumps toward the fixed point (5000, -16600), stopping there at height
    -6000 with a screen shake

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 1 until the summed |Spd_x| passes 1/16 of the player's
    distance from (5000, -16600), with Type bits EM_TYPE_SCE_FLG | 0x400 set

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jumps down to the centre of the room block that down_dest_tbl gives for
    the player's area, attacks and shakes the screen on landing, then walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    looks up jump_dest_tbl[enemy area][player area]

    pEm       enemy work
    Type      0 = first 11x11 table, otherwise the second
    returns   table entry; 0 allows a jump
 */
static LONG jump_ck_main(ENEMY_WORK* pEm, LONG Type);

/*
    when the player lives, No_jump is 0 and the jump table entry is 0,
    switches to the jump routine at random (3 in 16); the second table is
    used while Life is below 450 (375 easy)

    pEm       enemy work
 */
static VOID Mv_jump_ck(ENEMY_WORK* pEm);

/*
    stagger motion; part way through either switches to the jump (second
    jump table entry 0) or finishes the motion and walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_yoro(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    threat motion: sets Status 2 (which makes Mv_atck_ck choose the combo),
    then walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage routine: Em33_dmg_nml00 on Routine_2 0, else Em33_dmg_nml10;
    then the screen shake update

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the damage-type effects, restarts the eye flinch and sprays blood
    (not for damage type 1); while jumping, while No_yoro is set or when the
    player's life is below 20, just restores the saved move and runs it;
    else lowers Dmg_stk; at 0 or less it resets Dmg_stk and switches to the
    stagger (Life at or above 600, 500 easy) or, below that Life with Status
    0, to the threat routine; otherwise restores the saved move and runs it

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays and moves by the current motion; when it ends, walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage-type handler with no extra effect (empty)

    pEm       not used
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the Em33_magdmg spray

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_mag(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage types 4, 15 and 18: one blood spray on a random part from
    the Damage_no % 3 group of blood_rnd

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage types 9, 10, 16, 17 and 19: 3 blood sprays of type 2 (6 for
    types 10 and 16); type 16 acts at most once per 30 frames

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage type 11: 3 sprays of type 4 while in Routine_0 2, otherwise
    4 of type 5

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage type 14: starts the Biri_cnt sparks (15 frames in Routine_0
    2, otherwise 45) with 2 or 3 sprays

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    while Mg_r0 is nonzero, spawns eight effects per frame in a line
    leading away from the player (two more on the first frame), for three
    frames; the Damage_no % 3 test only changes the unused y of the step
    vector

    pEm       enemy work
 */
static VOID Em33_magdmg(ENEMY_WORK* pEm);

/*
    turns Cdir_y by rot toward the Em_keep heading

    pEm       enemy work
    rot       turn step
    returns   1 (without turning) once less than rot away, else 0
 */
static LONG Die_move_rot(ENEMY_WORK* pEm, SHORT rot);

/*
    death: runs the damage-type effects, staggers, walks along the area's
    escape heading until it meets a wall, plays further motions, leaps and
    falls to Pos_y -1600 or -1500, marks the enemy dead, leaps again, then
    lowers Pos_y by 180 a frame until it is below -13000. sprays blood at
    random until then

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario: dispatches on Routine_1 through Em33_sce_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 0: sets the starting motion and holds until Sce_free0
    is 1

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 1: drops to the ground with a sound and screen shake,
    then idles until Sce_free0 is 2

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 2: plays one arm swing, moving by it, with sound and arm
    blood; there is no hit test

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 3: waits for Sce_free0 3, then jumps; past height -9000
    goes to stage 4

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 4: plays motion 0, setting Sce_free1 to 1 each frame

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage callback, run on the player work; dispatches on Routine_1
    through pldamage_tbl

    pEm       player work
    Kan       passed on as the handler's Seq; the handlers overwrite it
    Seq       passed on as the handler's Kan; the handlers overwrite it
 */
VOID Pldamage_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player handler: knocks the player along a fixed angle chosen by
    Routine_1, slowing to a stop, until the motion ends

    pEm       player work
    Kan       overwritten with the player's joint motion table pointer
    Seq       overwritten with the player's sequence table pointer
 */
static VOID Em33_pldmg_push(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player handler for combo hits: plays a motion chosen by Routine_1 and
    places the player at the holder's catch part while the holder's
    sequence names one

    pEm       player work
    Kan       overwritten with the player's joint motion table pointer
    Seq       overwritten with the player's sequence table pointer
 */
static VOID Em33_pldmg_combo1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death callback: plays the grab death on the player work with
    vibration; on a sequence flag sprays blood, hides part 8 (and 15-18 for
    odd player Id) and tints parts 0, 9 and 13

    pEm       player work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
VOID Pldie_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty handler for Routine_0 7

    pEm       not used
    Kan       not used
    Seq       not used
 */
static VOID Em33_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eye motion: dispatches on Core_rno0 through Mv_core_tbl

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_core(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    sweeps the eye's vertical destination between its limits, pausing at
    random, while stepping the horizontal one toward the player's side

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_core00(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    after each random wait, moves the eye destination by a random step on
    neither, either or both axes

    pEm       not used
    pFp       private work of pEm
 */
static VOID Em33_Mv_core10(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    ramps part 11's morph weight up and back down, then returns to eye
    state 0

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_core20(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    adds Add to the eye's vertical destination and clamps it to +-15

    Add       step to add
    returns   1 if clamped high, -1 if clamped low, else 0
 */
static LONG Ck_core_tate(SHORT Add);

/*
    the same for the horizontal destination

    Add       step to add
    returns   as Ck_core_tate
 */
static LONG Ck_core_yoko(SHORT Add);

/*
    unless Heart_stop is set, cycles Heart_size and applies it as part 2's
    morph weights

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_heart(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    spawns the blood_id_tbl[type] effect, directed toward the player, at the
    part's position or attached to its matrix (table Id bit 0x80)

    pEm       enemy work
    parts     part number
    type      blood_id_tbl row
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    as Set_blood with the offset pOfs: added to the part position, or passed
    as the offset on the part matrix

    pEm       enemy work
    parts     part number
    type      blood_id_tbl row
    pOfs      offset from the part
 */
static VOID Set_blood_ofs(ENEMY_WORK* pEm, UCHAR parts, UCHAR type, SVECTOR* pOfs);

/*
    puts the player in the damage routine, Routine_1 = dir + PL_R1_DM_STAGGER_0

    dir       reaction direction
 */
static VOID Em33_Pl_to_dmg(UCHAR dir);

/*
    puts the player in PL_R0_EM_DAMAGE with Routine_1 = Type + Dir, linked to
    this enemy's player motion data

    pEm       enemy work
    Type      reaction group
    Dir       reaction direction
 */
static VOID Em33_Pl_to_dmg2(ENEMY_WORK* pEm, UCHAR Type, UCHAR Dir);

/*
    puts the player in the death routine
 */
static VOID Em33_Pl_to_die(VOID);

/*
    tests whether a living player who is not already reacting is within the
    touch_tbl radius of attack Type's part (XZ), and that part is within
    3300 of the enemy's own height

    pEm       enemy work
    Type      attack type, a touch_tbl row
    returns   1 on a touch, else 0
 */
static LONG Arm_touch_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    on a touch does 20 damage and starts the player's reaction or death

    pEm       enemy work
    Type      attack type, a touch_tbl row
    returns   1 for a reaction, -1 for death, 0 for a miss
 */
static LONG Arm_atck_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    the same for combo hits: EM33_COMBO_DAMAGE_LOW damage if Type & 2,
    else EM33_COMBO_DAMAGE; Type also picks the reaction and sets the
    player's Timer0 to Type & 1

    pEm       enemy work
    Type      attack type, a touch_tbl row
    returns   as Arm_atck_ck
 */
static LONG Combo_atck_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    tests part no with radius r against the room collision on the enemy's
    floor

    pEm       enemy work
    no        part number
    r         radius
    returns   Sca_ck_hit's result
 */
static LONG Ck_schit(ENEMY_WORK* pEm, ULONG no, LONG r);

/*
    moves the eye toward its destination angles and scrolls the UVs of the
    listed eye polygons of pP_ptr by this frame's movement

    pEm       enemy work
    pP_ptr    work of part 11, the eye
 */
static VOID Em33_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    sets morph weight number Ofs of part Parts to Rate and reblends the part

    pEm       enemy work
    Parts     part number
    Ofs       morph weight number
    Rate      weight, 0 to 0xFFF
 */
static VOID Set_sabun(ENEMY_WORK* pEm, ULONG Parts, ULONG Ofs, SHORT Rate);

/*
    while Yure_time runs, sets the Yure_type quake bit; when it reaches 0
    clears the small and large quake bits

    pEm       enemy work
 */
static VOID Em33_Yure_ck(ENEMY_WORK* pEm);

#endif      // EM33_H
