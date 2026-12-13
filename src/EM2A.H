/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2A.H
 */
#ifndef EM2A_H
#define EM2A_H

#include "TYPES.H"

#include "EM_SUB.H"

// entry names of the second copy of this overlay
#ifdef OVL_2D
#define Em12a          Em22a
#define Em12a_Pldamage Em22a_Pldamage
#endif

// entries of Em2a_mv_br and Em2a_mv (no Em2a_where in LOCALE_JA_JP)
#ifdef LOCALE_JA_JP
#define EM2A_MV_NUM  18
#else
#define EM2A_MV_NUM  19
#endif

#define TYPE_2A_612  7  // Type & EM_TYPE_RTN_MASK: scripted scene 612 (Em2a_612); keeps the main motion tables

#define TYPE_2A_LIFE_FIXED  (0 << 8)  // Type & TYPE_2A_LIFE_MASK, Life entry and attacks: fixed Life 20250
#define TYPE_2A_LIFE0_NO_CF (1 << 8)  // Em2a_life[0]; no Em2a_att_cf, longer walk limit; forced in rooms 109, 10D, 117, 20D and 507 (own Life)
#define TYPE_2A_LIFE1       (2 << 8)  // Em2a_life[1]; forced in rooms 20C and 602 (own Life); also spawned in ROOM1090, A100, B110, E020 and E080
#define TYPE_2A_LIFE2       (3 << 8)  // Em2a_life[2]; spawned in ROOM10C0 (4th Survivor) and ROOMF110
#define TYPE_2A_LIFE_MASK   0x300     // Type bits 8-9
#define TYPE_2A_LIFE_SHIFT  8         // brings the Life entry down to 0-3

#define EM2A_ATTR_LIFE1         0x0040  // EM2A_FREE.Attribute: set when spawned with TYPE_2A_LIFE1 (not by the room override); Em2a_brain then clears bit 0x20 half the time instead of setting it; bit 0x20 is never read
#define EM2A_ATTR_SND_SUPPRESS  0x0080  // skips Em_seq_sound in Em12a; never set

#define EM2A_R1_WAIT       0   // Routine_1 of EM_R0_MOVE: idle (Em2a_taiki)
#define EM2A_R1_WALK       1   // walk (Em2a_walk)
#define EM2A_R1_RUN        2   // run (Em2a_walkf)
#define EM2A_R1_ATT_CLOSE  3   // close attack (Em2a_att_c)
#define EM2A_R1_SWIPE_R    4   // right-arm swipe (Em2a_att2_r)
#define EM2A_R1_SWIPE_L    5   // left-arm swipe (Em2a_att2_l)
#define EM2A_R1_ATT_WIDE   6   // wide attack (Em2a_att_w)
#define EM2A_R1_ATT_THROW  7   // throw attack (Em2a_att_t)
#define EM2A_R1_ATT_LONG   8   // long-range attack (Em2a_att_cf)
#define EM2A_R1_SCE_117    9   // scripted scene (Em2a_117)
#define EM2A_R1_SCE_30A    10  // Em2a_30a
#define EM2A_R1_SCE_602    11  // Em2a_602
#define EM2A_R1_SCE_507    12  // Em2a_507
#define EM2A_R1_SCE_604L   13  // Em2a_604l
#define EM2A_R1_SCE_604C   14  // Em2a_604c
#define EM2A_R1_SCE_20D    15  // Em2a_20d
#define EM2A_R1_KILL       16  // kill sequence (Em2a_cri)
#define EM2A_R1_SCE_612    17  // Em2a_612
#define EM2A_R1_WHERE      18  // after the player's death (Em2a_where)

#define EM2A_PLDM_KNOCKBACK  0    // Routine_1 of PL_R0_EM_DAMAGE: Em2a_pl_dm
#define EM2A_PLDM_SLIDE      1    // Em2a_pl_dm_b
#define EM2A_PLDM_DEATH      2    // Em2a_pl_dm_c
#define EM2A_DM_LATCHED      255  // Routine_1 after Em2a_Damage or Em2a_Die has seen the hit

#define EM2A_WALK_LOOP   1  // Routine_2 of Em2a_walk, Em2a_walkf: walking
#define EM2A_ATT_SWING   1  // Routine_2 of the attacks: the swing motion
#define EM2A_ATT_END     2  // ends the attack
#define EM2A_ATT_REWIND  2  // Em2a_att_t: motion reversed; no code stores it
#define EM2A_ATT_ABORT   3  // Em2a_att_c: gives up

#define EM2A_117_WAIT       1  // Routine_2 of Em2a_117: waits for Sce_free0
#define EM2A_117_PLAY       2  // plays motion 14
#define EM2A_30A_WAIT       1  // Routine_2 of Em2a_30a: waits for Sce_free0 bit 0
#define EM2A_30A_MOT1       2  // motion 1
#define EM2A_30A_ROOM       3  // room motion 0
#define EM2A_30A_MOT1_LOOP  4  // motion 1 from then on
#define EM2A_602_WAIT       1  // Routine_2 of Em2a_602: waits for Sce_free0
#define EM2A_602_DROP       2  // drops in
#define EM2A_602_LAND       3  // finishes the motion
#define EM2A_602_END_WAIT   4  // waits for Sce_free1
#define EM2A_507_WAIT       1  // Routine_2 of Em2a_507: waits on Sce_free0
#define EM2A_507_MOT1       2  // motion 1
#define EM2A_507_HOLD       3  // motion 12 held near its start
#define EM2A_507_PLAY       4  // motion 12 played out
#define EM2A_507_END_WAIT   5  // waits for Sce_free0 bit 3

#define EM2A_604L_WAIT       1   // Routine_2 of Em2a_604l: waits for step 1
#define EM2A_604L_DROP       2   // drops in
#define EM2A_604L_LAND       3   // finishes the motion
#define EM2A_604L_WAIT2      4   // waits for step 2
#define EM2A_604L_MOT1       5   // motion 1 until step 3
#define EM2A_604L_MOT9       6   // motion 9
#define EM2A_604L_WAIT4      7   // waits for step 4
#define EM2A_604L_ROOM1      8   // room motion 1
#define EM2A_604L_TURN       9   // at step 5, half turn
#define EM2A_604L_MOT8       10  // motion 8 until step 6
#define EM2A_604L_ROOM2      11  // room motion 2 until step 7
#define EM2A_604L_ROOM3      12  // room motion 3
#define EM2A_604L_TURN2      13  // at step 8, half turn
#define EM2A_604L_ROOM4      14  // room motion 4
#define EM2A_604L_SKIP       15  // moves straight on
#define EM2A_604L_ROOM4_END  16  // room motion 4 to its end
#define EM2A_604L_ROOM0      17  // room motion 0

#define EM2A_604C_WAIT   1   // Routine_2 of Em2a_604c: waits for Sce_free0 1
#define EM2A_604C_MOT1   2   // motion 1 until 2
#define EM2A_604C_MOT2   3   // motion 2
#define EM2A_604C_WAIT6  4   // waits for 6
#define EM2A_604C_MOT1B  5   // motion 1 until 3
#define EM2A_604C_ROOM1  6   // room motion 1
#define EM2A_604C_TURN   7   // at 4, half turn
#define EM2A_604C_MOT1C  8   // motion 1 until 5
#define EM2A_604C_ROOM4  9   // room motion 4
#define EM2A_604C_TURN2  10  // quarter turn
#define EM2A_604C_ROOM0  11  // room motion 0

#define EM2A_20D_WAIT     1  // Routine_2 of Em2a_20d: waits for Sce_free0 1
#define EM2A_20D_PLAY     2  // plays motion 16
#define EM2A_20D_END      3  // starts walking
#define EM2A_KILL_DRAW    1  // Routine_2 of Em2a_cri: draws the player in
#define EM2A_KILL_STRIKE  2  // motion 12
#define EM2A_KILL_FINISH  3  // motion 13
#define EM2A_612_WAIT     1  // Routine_2 of Em2a_612: waits for Sce_free0
#define EM2A_612_PLAY     2  // plays motion 0
#define EM2A_612_DONE     3  // stopped

#define EM2A_DMF_PLAY   1  // Routine_3 of Em2a_dm_f: flinching
#define EM2A_DMF_END    2  // starts walking
#define EM2A_DMB_END    1  // Routine_3 of Em2a_dm_b: starts walking
#define EM2A_DOWN_FALL  1  // Routine_3 of Em2a_dm_down: motion 10
#define EM2A_DOWN_WAIT  2  // waits for Sce_free0
#define EM2A_DOWN_POSE  3  // first frame of motion 11
#define EM2A_DOWN_PLAY  4  // plays motion 11
#define EM2A_DOWN_DONE  5  // stays down

#define EM2A_KNOCK_SLIDE       1  // Routine_2 of Em2a_pl_dm: sliding
#define EM2A_KNOCK_RISE_INIT   2  // starts sub1 motion 3
#define EM2A_KNOCK_RISE        3  // sub1 motion 3
#define EM2A_KNOCK_END         4  // returns control
#define EM2A_SLIDE_MOVE        1  // Routine_2 of Em2a_pl_dm_b: sliding
#define EM2A_SLIDE_RISE_INIT   2  // starts sub1 motion 1
#define EM2A_SLIDE_RISE_INIT2  4  // same as 2; no code stores it
#define EM2A_SLIDE_RISE        5  // sub1 motion 1
#define EM2A_SLIDE_RECOVER     6  // the player's own motion, reversed
#define EM2A_DEATH_TURN        1  // Routine_2 of Em2a_pl_dm_c: turns to the enemy
#define EM2A_DEATH_MOT16_INIT  2  // starts motion 16
#define EM2A_DEATH_MOT16       3  // motion 16
#define EM2A_DEATH_WAIT        4  // waits 36 frames
#define EM2A_DEATH_MOT5_INIT   5  // starts motion 5
#define EM2A_DEATH_MOT5        6  // motion 5

typedef struct EM2A_FREE
{
    ULONG Rno_bak;          // Routine_0..3 word of the last update; Mot_play_init restarts the motion when it differs
    SHORT Pold_x;           // x of the attack part at the last hit test, the hit point for Pl_dm_set
    SHORT Pold_z;           // z of the attack part at the last hit test
    CODE_PTR Dm_eff_func;   // damage effect, called each update while set
    USHORT Attribute;       // EM2A_ATTR_*
    USHORT Old_dis;         // XZ distance moved in the last update; never read
    UCHAR Dm_eff_rtn;       // damage effect step
    UCHAR Dm_wep;           // weapon that caused the current damage, from Routine_1
    UCHAR LRpunch_wait;     // frames until the next arm swipe may start
    UCHAR Cfpunch_wait;     // frames until the next long-range attack may start
    UCHAR Att_w_wait;       // frames until Em2a_att_w may be entered again
    UCHAR Att_c_wait;       // frames until Em2a_att_c may be entered again
    UCHAR Damage_no;        // ENEMY_WORK.Damage_no saved by Dm_eff_0f
    UCHAR Damage_old;       // ENEMY_WORK.Damage_no put aside while Dm_eff_0f swaps in the saved one
    DM_ESP2* pEsp2;         // next Spark_tbl entry for Dm_eff_spark
    ULONG Buf0;             // S_rnd calls left in the current run
    ULONG Buf1;             // S_rnd bit word, shifted once per call
} EM2A_FREE;

#define EF(p) ((EM2A_FREE*)((UCHAR*)(p)->Free + 4))  // work area, 4 bytes into ENEMY_WORK.Free

/*
    per-frame entry point: steers with Root_ck and, unless STOP_EM is set,
    runs the Routine_0 handler, counts down the damage and attack timers, runs
    the pending damage effect, plays the sequence sounds and does the
    collision checks

    pEm  enemy work
 */
VOID Em12a(ENEMY_WORK* pEm);

/*
    post-motion callback (pTafter_func): blends the joint meshes and queues
    them for drawing with Ty_Jh_move

    pEm  enemy work
 */
static VOID Em2a_after(ENEMY_WORK* pEm);

/*
    EM_R0_INIT: sets up the enemy. swaps the main and sub0 motion tables
    unless Type & EM_TYPE_RTN_MASK is TYPE_2A_612, registers Em12a_Pldamage,
    picks the starting Routine_1 and Life (20000 plus an Em2a_life entry chosen
    by Type bits TYPE_2A_LIFE_MASK, overridden in some rooms), clears the timers
    and sets up neck tracking, the joint meshes, the hit box and the shadow

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE: runs the break and move handlers for Routine_1, then calls
    Mot_play_init so a changed routine restarts its motion, and saves the
    routine word

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks an attack from the distance, direction, cooldowns and the player's
    life and damage state, and may turn toward the destination. does nothing
    while the player's Life is negative or its Routine_0/Routine_1 are
    PL_R0_EM_DAMAGE/EM2A_PLDM_SLIDE

    pEm  enemy work
 */
static VOID Em2a_brain(ENEMY_WORK* pEm);

/*
    idle break: does nothing

    pEm  enemy work
 */
static VOID Em2a_taiki_br(ENEMY_WORK* pEm);

/*
    idle: does nothing

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk break: does nothing

    pEm  enemy work
 */
static VOID Em2a_walk_br(ENEMY_WORK* pEm);

/*
    walks (motion 1) toward the destination, turning away from a wall it keeps
    hitting; runs Em2a_brain and switches to Em2a_walkf when the player is
    farther than a limit set by Type bits TYPE_2A_LIFE_MASK, or to Em2a_where when the
    player's Life is negative (LOCALE_JA_JP has no Life test and no
    Em2a_where)

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk-fast break: does nothing

    pEm  enemy work
 */
static VOID Em2a_walkf_br(ENEMY_WORK* pEm);

/*
    runs (motion 8) toward the destination with the same wall escape; runs
    Em2a_brain and switches back to Em2a_walk when a living player is within
    0xED8

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_walkf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    close-attack break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_c_br(ENEMY_WORK* pEm);

/*
    close attack (motion 2): gives up and starts Att_c_wait if the player gets
    out of reach during the first 0x33 frames; a hit by part 12 damages the
    player by 50, and if that kills, sets game over, starts Em2a_pl_dm_c on the
    player and switches to Em2a_cri

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    right-arm swipe break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att2_r_br(ENEMY_WORK* pEm);

/*
    right-arm swipe (motion 6, part 12): a hit damages the player by 20;
    starts LRpunch_wait when the motion ends

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att2_r(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    left-arm swipe break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att2_l_br(ENEMY_WORK* pEm);

/*
    left-arm swipe (motion 7, part 15): a hit damages the player by 20;
    starts LRpunch_wait when the motion ends

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att2_l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wide-attack break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_w_br(ENEMY_WORK* pEm);

/*
    wide attack (motion 12, part 12): sets EM_BE_FALLING while it runs; a hit
    puts the player in PL_R0_DAMAGE, spawns two effects and deals 40;
    starts Att_w_wait when the motion ends

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    throw-attack break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_t_br(ENEMY_WORK* pEm);

/*
    throw attack (motion 15, part 15): a hit turns the player toward the
    enemy, sets its damage routine and deals 10. EM2A_ATT_REWIND holds a second
    hit at frame 0x16, but nothing in this function advances to it

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    long-range attack break: does nothing

    pEm  enemy work
 */
static VOID Em2a_att_cf_br(ENEMY_WORK* pEm);

/*
    long-range attack (motion 3, part 12): starts Cfpunch_wait, turns toward
    the player and deals 30 damage on a hit

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_att_cf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 117 break: does nothing

    pEm  enemy work
 */
static VOID Em2a_117_br(ENEMY_WORK* pEm);

/*
    scripted scene 117: when Sce_free0 is set, locks the camera, places the
    enemy and plays motion 14; at frame 0x33 holds the frame for 10 updates
    while moving 1000 up each one, setting Sce_free1 after the last, then
    moves the enemy to a second position and clears EM_TYPE_SCE_FLG. switches
    to walking when the motion ends

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_117(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 30a break: does nothing

    pEm  enemy work
 */
static VOID Em2a_30a_br(ENEMY_WORK* pEm);

/*
    scripted scene 30a, stepped by bits 0-2 of Sce_free0: motion 1, then room
    motion 0, then motion 1 from then on

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_30a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 602 break: does nothing

    pEm  enemy work
 */
static VOID Em2a_602_br(ENEMY_WORK* pEm);

/*
    scripted scene 602: when Sce_free0 is set, drops the enemy from Pos_y
    -4000 to 0 holding a frame of motion 14, finishes the motion and switches
    to walking once Sce_free1 is set

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_602(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 507 break: does nothing

    pEm  enemy work
 */
static VOID Em2a_507_br(ENEMY_WORK* pEm);

/*
    scripted scene 507, stepped by bits of Sce_free0: motion 1, then motion 12
    held near its start and then played out, then walking when bit 3 is set;
    bit 3 at the start skips straight to that last step

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_507(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 604l break: does nothing

    pEm  enemy work
 */
static VOID Em2a_604l_br(ENEMY_WORK* pEm);

/*
    scripted scene 604l, stepped by Sce_free0 values 1..8: drops the enemy
    from above, then chains overlay and room motions with two half turns

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_604l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 604c break: does nothing

    pEm  enemy work
 */
static VOID Em2a_604c_br(ENEMY_WORK* pEm);

/*
    scripted scene 604c, stepped by Sce_free0 values: chains overlay and room
    motions, with a half turn and later a quarter turn

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_604c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 20d break: does nothing

    pEm  enemy work
 */
static VOID Em2a_20d_br(ENEMY_WORK* pEm);

/*
    scripted scene 20d: when Sce_free0 is 1, plays motion 16 from frame 0x1A,
    then clears EM_TYPE_SCE_FLG and switches to walking

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_20d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    kill-sequence break: does nothing

    pEm  enemy work
 */
static VOID Em2a_cri_br(ENEMY_WORK* pEm);

/*
    kill sequence started by Em2a_att_c on a lethal hit: draws the player to a
    point in front of the enemy and plays motions 2, 12 (with the strike
    effect, sounds and vibration) and 13

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_cri(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 612 break: does nothing

    pEm  enemy work
 */
static VOID Em2a_612_br(ENEMY_WORK* pEm);

/*
    scripted scene 612: sets ENEMY_WORK.Attribute bit 0x80 and poses motion 0;
    once Sce_free0 is set plays it until Sce_free0 is 2, then stops

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_612(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#ifndef LOCALE_JA_JP
/*
    player-dead break: does nothing

    pEm  enemy work
 */
static VOID Em2a_where_br(ENEMY_WORK* pEm);

/*
    turns the enemy toward the direction from the player to itself, which
    faces it away from the player; plays motion 1 on the frames when
    G.Cbuf_id is nonzero

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);
#endif

/*
    player reaction 2, the death started by Em2a_att_c: turns the player
    toward or away from the enemy by their relative facing and plays a
    sequence of motions with death sounds, with no exit

    pEm  player work
    Kan  joint (Kan) table pointer of the player
    Seq  sequence table pointer of the player
 */
static VOID Em2a_pl_dm_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no for a new hit: 3 (death) when Life is below 20000;
    otherwise 4 (no reaction) three calls in four, else 1 if Damage_flg has
    DAMAGE_FLG_HIT_FRONT and 0 if not

    pEm  enemy work
 */
static VOID Em2a_damage_ck(ENEMY_WORK* pEm);

/*
    EM_R0_DAMAGE: for a new hit (Routine_1 not EM2A_DM_LATCHED) saves the weapon type,
    starts its damage effect and picks Damage_no; then runs the Damage_no
    reaction

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 0, hit without DAMAGE_FLG_HIT_FRONT: plays motion 4 or 5 at
    random while turning toward the player, then walks

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 1, hit with DAMAGE_FLG_HIT_FRONT: plays motion 9, then walks

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 3, death: sets the dead flag and plays motion 10; when
    Sce_free0 is set poses the first frame of motion 11, and when it is set
    again plays that motion and stays down

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_dm_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 4, no reaction: restores the routine word from Tmp_routine and
    runs that move handler at once; switches to walking if the saved routine
    is not a move

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to 0 on entering the death routine

    pEm  enemy work
 */
static VOID Em2a_die_ck(ENEMY_WORK* pEm);

/*
    EM_R0_DIE: runs Em2a_die_ck once, then calls through
    Em2a_die[Damage_no]; that table has no entries

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage entry point: runs the Em2a_pldm_tbl handler selected by the
    player's Routine_1

    pEm  player work
    Kan  joint (Kan) table pointer, passed on to the handler
    Seq  sequence table pointer, passed on to the handler
 */
VOID Em12a_Pldamage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 0, chosen by Pl_dm_set when the player does not face away
    from the hit point: knockback on the enemy's sub1 motions 2 and 3 (Spd_x
    starts at -0x258), then returns control

    pEm  player work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_pl_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 1, chosen by Pl_dm_set when the player faces away from the
    hit point: slides (Spd_x starts at 0x1F4) on sub1 motions 4, 1 and 6 (the
    last with the player's own tables), then returns control

    pEm  player work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_SCENARIO: empty

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DEAD: empty

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets up the five joint-blend heads Ty_jh0..4 on the enemy's part 0 mesh,
    allocating their arrays from Mem_top

    pEm      enemy work
    Mem_top  first free address
    returns  next free address
 */
static ULONG Ty_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blends the joint vertices and normals of the five heads (MulJh), then
    queues the mesh for drawing (Jh_sort)

    pEm  enemy work
 */
static VOID Ty_Jh_move(ENEMY_WORK* pEm);

/*
    attack hit test: returns 1, once until Timer0 is cleared, when Move_cnt
    is in Start..End and the player is within At_dis of part Parts_no. saves
    the part's x/z in Pold_x/Pold_z, except when the player's Life is
    negative (not tested with LOCALE_JA_JP)

    pEm       enemy work
    Parts_no  attack part
    Start     first Move_cnt frame of the hit window
    End       last Move_cnt frame of the hit window
    At_dis    reach, XZ distance from the part to the player
 */
static ULONG Em2a_Att_ck(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis);

/*
    swipe hit test: returns 1, once until Timer0 is cleared, when the player
    is within reach and inside the arc swept by the part since the last call.
    saves the part's x/z unless Life is negative (not tested with LOCALE_JA_JP)

    pEm       enemy work
    Parts_no  attack part
    Start     first Move_cnt frame of the hit window
    End       last Move_cnt frame of the hit window
    At_dis    angle units added to each side of the swept arc
    At_w      L_pl must be below the mean part distance plus (At_w + 500) / 2
 */
static ULONG Att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w);

/*
    takes Att off the player's life with Pl_life_down; on a death sets the
    player's routine word to PL_R0_DIE

    Att  damage
 */
static VOID Em2a_add_dm(ULONG Att);

/*
    returns 1 on one random call in each run of N calls, else 0

    N        calls per run
    pBuf     calls left in the run (EM2A_FREE.Buf0)
    pBuf2    bit word, shifted once per call (EM2A_FREE.Buf1)
    returns  1 on the selected call of the run
 */
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    returns the direction to the player relative to the enemy's facing, in
    -0x7FF..0x800

    pEm      enemy work
    returns  relative direction, angle units
 */
static LONG Get_dir_pl(ENEMY_WORK* pEm);

/*
    puts the player into PL_R0_DAMAGE, with PL_R1_DM_FLINCH_0 or _1 from Cdir_ck's
    facing test, and records pEm as its enemy

    pEm      enemy work
    returns  no value is set
 */
static LONG Pl_dm_set_normal(ENEMY_WORK* pEm);

/*
    puts the player into PL_R0_EM_DAMAGE (Em12a_Pldamage) with pEm as its enemy and
    pEm's sub1 motion tables. Routine_1 is EM2A_PLDM_SLIDE when the player faces
    away from pSv (heading within 90 degrees of the direction from pSv to its
    Old_x/Old_z), else EM2A_PLDM_KNOCKBACK; it turns by 0x200 toward pEm's heading,
    or the opposite one when Routine_1 is EM2A_PLDM_KNOCKBACK. no value is set

    pEm       enemy work
    pSv       hit point, the part's earlier position; x/z are overwritten with
              the player's position plus (facing away) or minus the part's movement
    Parts_no  attack part
 */
static LONG Pl_dm_set(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG Parts_no);

/*
    restarts the damage-effect step and spawns the blood, flame or spark
    effect for weapon Dm_wep (some weapons have none)

    pEm      enemy work
    returns  no value is set
 */
static ULONG Dm_eff(ENEMY_WORK* pEm);

/*
    spawns No effects at random Blood_tbl entries

    pEm   enemy work
    No    number of effects
    Id    effect id
    Type  effect type, ESP_TYPE()
    Zoom  effect zoom
    Atr   bit 1: only the 18-entry half chosen by relative facing; bit 0: only
          the 6-entry block chosen by Damage_no % 3
 */
static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr);

/*
    blood effect for weapons 15 and 18: spawns once, then as Dm_eff_func
    spawns again at steps 4, 7 and 10 if KEY_AIM_FIRE is held, using the
    Damage_no saved at the start

    pEm  enemy work
 */
static VOID Dm_eff_0f(ENEMY_WORK* pEm);

/*
    spawns No effects from consecutive DM_ESP entries, adding a random 0..510
    to Zoom; not called

    pEm   enemy work
    No    number of effects
    Id    effect id
    Type  effect type, ESP_TYPE()
    Zoom  base effect zoom
    pEsp  first entry
 */
static VOID Dm_eff_disp(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, DM_ESP* pEsp);

/*
    spawns all seven Flame_tbl effects at once, passing each entry's Dir_y as
    the effect magnitude

    pEm  enemy work
 */
static VOID Dm_eff_flame(ENEMY_WORK* pEm);

/*
    spark effect: the first call installs itself as Dm_eff_func; each later
    call consumes one chain of Spark_tbl entries (one entry each in this
    table), spawning those without Next_flg bit 1, and uninstalls itself after
    the 24th such call

    pEm  enemy work
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    turns Cdir_y away from the point (Vec_x, Vec_z) by at most Add_dir; a
    negative Add_dir turns toward it

    pEm      enemy work
    Vec_x    point x
    Vec_z    point z
    Add_dir  maximum turn, angle units (4096 per turn)
 */
static VOID Goto00_r(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);

/*
    returns the turn sign that steers away from the centre of the
    pSca_hit_data rectangle; does not check that pointer

    pEm      enemy work
    returns  -1 or 1
 */
static LONG Sca_escape(ENEMY_WORK* pEm);

#endif      // EM2A_H
