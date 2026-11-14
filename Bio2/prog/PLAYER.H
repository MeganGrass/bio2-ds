/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PLAYER.H
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "JOINT.H"
#include "OMA.H"
#include "SCA.H"

// Attack structs used by the weapon tables declared in PL_WEP.H and PL_WEP2.H
struct tagATTACK_SEQ
{
    UCHAR Tbl_no;   // row index into the attack-work table
    UCHAR Timer;    // active frame count for this attack
};

struct tagATTACK_WEAPON_TBL
{
    ATTACK_WORK3* At_work_top;   // weapon's attack-work table
    ATTACK_SEQ* At_seq_top;      // weapon's attack-sequence table
};

struct tagATTACK_WORK3
{
    UCHAR Status;        // status flag; unused in this source tree
    UCHAR Ck_kin;        // near-range hit check
    UCHAR Ck_tyu;        // mid-range hit check
    UCHAR Ck_en;         // far-range hit check
    SHORT Off0_x;        // near-range hit box X offset
    SHORT Off0_z;        // near-range hit box Z offset
    SHORT R0_x;          // near-range hit box X radius
    SHORT Half0_R_z;     // near-range hit box half Z radius
    SHORT Off1_x;        // mid-range hit box X offset
    SHORT Off1_z;        // mid-range hit box Z offset
    SHORT R1_x;          // mid-range hit box X radius
    SHORT Half1_R_z;     // mid-range hit box half Z radius
    SHORT Off2_x;        // far-range hit box X offset
    SHORT Off2_z;        // far-range hit box Z offset
    SHORT R2_x;          // far-range hit box X radius
    SHORT Half2_R_z;     // far-range hit box half Z radius
};

struct tagPLAYER_WORK
{
    ULONG Be_flg;         // "being" flag: slot-active/state bits (&1, &0x40000, &0x80000, &0x80000000, ...)
    UCHAR Routine_0;      // motion-routine state, byte 0 (often written with 1-3 as one 32-bit word)
    UCHAR Routine_1;      // motion-routine state, byte 1
    UCHAR Routine_2;      // motion-routine state, byte 2 (sub-step counter)
    UCHAR Routine_3;      // motion-routine state, byte 3
    UCHAR Id;             // player character id (selects the PLD file and per-character branches)
    UCHAR Sc_id;          // scenario/stage id (also the high byte of the Oma_ob_pull2 pull id in pl_mv08/09)
    UCHAR At_obj_no;      // index into G.Ob_model of the object model attached to this player, 0xFF = none
    UCHAR At_sce_no;      // AOT scene id attached to this player
    UCHAR Work_no;        // this player's own slot index in G.pEnemy
    UCHAR At_em_no;       // index of the enemy attached to/targeting this player, 0xFF = none
    USHORT At_em_flg;     // attachment bit flag (OBA)
    ULONG Attribute;          // MODEL_WORK-compatible attribute flags (this struct is cast to MODEL_WORK* from here)
    ULONG* pTmd;              // main TMD model pointer
    ULONG* pPacket;           // main TMD's GPU packet buffer
    ULONG* pTmd2;             // secondary/head TMD model pointer
    ULONG* pPacket2;          // secondary TMD's GPU packet buffer
    SHORT M[3][3];            // current rotation matrix (model-space)
    LONG Pos_x;                // world position, x
    LONG Pos_y;                // world position, y
    LONG Pos_z;                // world position, z
    SHORT Old_x;               // previous-frame world position, x
    SHORT Old_y;               // previous-frame world position, y
    SHORT Old_z;               // previous-frame world position, z
    SHORT Old_x2;              // second previous-frame/neck rotation x
    SHORT Old_y2;              // second previous-frame/neck rotation y
    SHORT Old_z2;              // second previous-frame/neck rotation z
    USHORT dummy00;            // alignment pad
    MATRIX Workm;              // working transform matrix for this frame
    SHORT Cdir_x;              // current facing direction, x
    SHORT Cdir_y;              // current facing direction, y (heading)
    SHORT Cdir_z;              // current facing direction, z
    USHORT dummy01;            // alignment pad
    ULONG Poly_rgb;            // packed poly color (CVECTOR cd/r/g/b), set per state (e.g. Sherry's poison tint)
    ULONG* pSuper;             // parent MATRIX this player's parts are superimposed on
    AT_DATA Atd[4];            // per-part attack/hit-detection data
    UCHAR Tpage;               // texture page for Texture_Move
    UCHAR Clut;                // CLUT index for Texture_Move
    UCHAR nFloor;              // current floor/room number
    UCHAR Parts_num;           // number of body parts in pSin_parts_ptr
    ULONG* pKan_t_ptr;         // current animation Kan (joint) table pointer
    SHORT Water;               // water-surface Y level under the player (0 = not in water)
    USHORT Type;                // equipped-weapon type bit flags (G.Player.Type & 0xFFF selects the weapon)
    ULONG Sca_info;            // collision/SCA attribute flags
    SCA_DATA* pSca_hit_data;   // SCA data this player is currently colliding against
    SHORT Sca_old_x;           // previous-frame SCA check position, x
    SHORT Sca_old_z;           // previous-frame SCA check position, z
    MATRIX Super_matrix;       // superimposed-model world matrix
    SVECTOR Super_vector;      // superimposed-model world offset
    SHORT Spd_x;               // current movement speed, x
    SHORT Spd_y;               // current movement speed, y
    SHORT Spd_z;               // current movement speed, z
    UCHAR In_screen;           // nonzero while the player is visible on screen
    UCHAR Model_Tex_type;      // model/texture variant selector
    UCHAR Move_no;             // current animation/motion number
    UCHAR Move_cnt;            // frame counter within the current motion
    UCHAR Hokan_flg;           // interpolation ("hokan") flag
    UCHAR Mplay_flg;           // motion-play state flag
    UCHAR Root_ck_cnt;         // root-joint collision check counter
    SCHAR D_life_u;    // damage life threshold, upper
    SCHAR D_life_c;    // damage life threshold, center
    SCHAR D_life_d;    // damage life threshold, lower
    USHORT Status_flg;         // player status bit flags; this is the same physical slot as ENEMY_WORK.Status_flg
                               // (EM_SUB.H, see STATUS_FLG_* there) -- tagPLAYER_WORK and tagENEMY_WORK share this layout
    SHORT Life;                // current life/HP
    SHORT Timer0;              // general-purpose work timer 0
    SHORT Timer1;              // general-purpose work timer 1
    SHORT Fpos_x;              // fine (sub-pixel) position, x
    SHORT Fpos_y;              // fine (sub-pixel) position, y
    SHORT Fpos_z;              // fine (sub-pixel) position, z
    SHORT Max_life;            // maximum life/HP (200, or 400 for player Id 13)
    SHORT Base_pos_x;          // placement/base position, x
    SHORT Base_pos_y;          // placement/base position, y
    SHORT Base_pos_z;          // placement/base position, z
    CHAR Timer2;                // general-purpose work timer 2 (read unsigned; see pl_mv07's cast note in PLAYER.C)
    SCHAR Timer3;              // general-purpose work timer 3
    ULONG* pKage_work;         // this player's KAGE_WORK9 shadow-work slot
    SHORT Neck_point_x;        // neck joint target point, x
    SHORT Neck_point_y;        // neck joint target point, y
    SHORT Neck_point_z;        // neck joint target point, z
    SHORT Size;                 // collision/hit size
    ULONG* pNow_seq;           // currently playing sequence data pointer
    ULONG* pSeq_t_ptr;         // current animation Seq table pointer
    ULONG* pSub0_kan_t_ptr;    // sub-motion 0 Kan table pointer
    ULONG* pSub0_seq_t_ptr;    // sub-motion 0 Seq table pointer
    ULONG* pSub1_kan_t_ptr;    // sub-motion 1 Kan table pointer
    ULONG* pSub1_seq_t_ptr;    // sub-motion 1 Seq table pointer
    ULONG* pRoom_kan_t_ptr;    // room-specific motion Kan table pointer
    ULONG* pRoom_seq_t_ptr;    // room-specific motion Seq table pointer
    PARTS_W* pSin_parts_ptr;   // body-part work array (indexed per joint)
    ULONG* pParts_tmd;         // body-part TMD model pointer
    ULONG* pParts_packet;      // body-part TMD's GPU packet buffer
    ULONG* pM_char_ptr;        // character model data pointer
    ULONG* pM_option_tmd;      // optional/accessory TMD model pointer
    ULONG* pM_option_packet;   // optional/accessory TMD's GPU packet buffer
    ULONG* pM_Kage_work;       // optional model's KAGE_WORK shadow-work slot
    ULONG* pEnemy_ptr;         // nearest/targeted enemy, set by Lim_dir_ck (self if none found)
    ULONG* pEnemy_neck;        // enemy the neck aims at, set by Pl_neck (self if none found)
    ULONG* pSa_dat;            // SA (motion-trans) data pointer
    UCHAR Neck_flg;            // neck-rotation mode bits, see NECK_FLG_* (EM_SUB.H) -- this is the same physical slot as ENEMY_WORK.Neck_flg, not a separate field
    UCHAR Neck_no;             // neck joint index
    SHORT Ground;              // ground height under the player
    SHORT Dest_x;               // destination position, x
    SHORT Dest_z;               // destination position, z
    USHORT Down_cnt;           // knock-down counter
    UCHAR At_hit_flg;          // attack-hit flag
    UCHAR Set_flg_no;          // placement/set flag number
    USHORT Sce_flg;            // sub-player/scripted-event movement flags, see EM_SUB.H's SCE_FLG_*
    UCHAR Em_set_flg;          // enemy placement-set flag
    UCHAR Model_type;          // model variant type
    USHORT Damage_flg;         // low byte: hit-angle classification, see EM_SUB.H's DAMAGE_FLG_*; high byte: caller-computed hit_flg payload (not fixed bits)
    UCHAR Damage_no;           // current damage/hit-reaction number
    UCHAR Damage_cnt;          // damage-reaction frame counter (&0x80 set while reacting; counts down otherwise)
    SHORT Sce_free0;           // scene-event scratch word 0
    SHORT Sce_free1;           // scene-event scratch word 1
    SHORT Sce_free2;    // low word of the Sce_free2/Sce_free3 pair; see PL_Hit_em below
    SHORT Sce_free3;     // high word of the Sce_free2/Sce_free3 pair; see PL_Hit_em below
    SHORT Spl_flg;              // sub-player-link flag
    SHORT Parts0_pos_y;        // part 0 Y position (used for the water/Esp-splash checks in pl_mv01..pl_mv04)
    SCA_DATA* pT_xz;           // SCA data for XZ-plane collision target; unused in this source tree
    OBJ_MODEL_WORK* pOn_om;    // object-model the player is riding/standing on (set in pl_mv09, used by pl_mv08/09)
    ULONG nOba;                // obstacle-object index (always 1 for the player; set once in Player_set)
    UCHAR Attw_timer;          // attack-weapon timer
    UCHAR Attw_seq_no;         // attack-weapon sequence number
    SHORT Eff_at_r;             // attack-effect radius
    ULONG L_pl;                 // squared distance to the player, in the layout-sibling ENEMY_WORK;
                                 // unused for G.Player's own slot
    ULONG L_spl;                // squared distance to the sub-player, in the layout-sibling ENEMY_WORK;
                                 // same caveat as L_pl
    SHORT Dir_spl;              // direction to the sub-player, in the layout-sibling ENEMY_WORK; same caveat
    CHAR Se_type;                // sound-effect type
    UCHAR Area_no;              // current area number
    ULONG Tmp_routine;          // temporary saved routine state
    ULONG* pDamage_work;       // damage-effect work pointer
    VOID* pTbefore_func;        // pre-motion callback (Pl_before)
    VOID* pTafter_func;         // post-motion callback (Pl_after)
    SHORT Spd_base_x;           // base movement speed, x
    SHORT Spd_base_y;           // base movement speed, y
    SHORT Spd_base_z;           // base movement speed, z
    SHORT Kage_ofs;             // shadow Y offset
    USHORT Retail_214;    // unnamed halfword before Poison_timer; read by Oma_Spl_updown_ck and Aida_mv08
    USHORT Retail_216;     // unnamed halfword; never read, keeps Poison_timer at its original offset
    USHORT Poison_timer;    // poison status countdown; nonzero while poisoned, drains Life every 30 frames
    UCHAR Poison_down;      // 30-frame subtick for Poison_timer's life drain (counts down, reloads at 0)
};

/* Hit-enemy pointer kept in the Sce_free2/Sce_free3 pair.
 * Pos_em_at_ck() returns the enemy pointer for the enemy it hits; PL_WEP.C and PL_WEP2.C
 * store that 32-bit value into Sce_free2 (low) / Sce_free3 (high). Esp_0e reads it as the
 * enemy pointer and uses its Atd[0] X/Y/Z.
 * Use the pair as one pointer: PL_Hit_em(&G.Player). */
#define PL_Hit_em(pPl)    (*(ENEMY_WORK**)&(pPl)->Sce_free2)

/* Player routine / damage / die dispatch. All Pl_* dispatch tables hold 32-bit code
   addresses and are called with (pEm, Kan, Seq) (or (pEm, Key, Key_trg) for the *_pad tables).
   The owner headers declare them as pointer-to-array; PL_TBL_FN takes the address of the
   symbol and indexes it as an array of function pointers. */
typedef VOID (*PL_FUNC)(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);
#define PL_TBL_FN(tbl, idx)    (((PL_FUNC*)&(tbl))[idx])

// Function prototypes
/*
    load the player's PLD (model/TIM/TMD/parts), wire up dispatch hooks,
    set the initial attack box and max life, and equip the starting weapon
 */
VOID Player_set(ENEMY_WORK* pEm);

/*
    pre-move hook: sorts parts for odd-numbered player models, and runs
    Aida's/Sherry's extra per-frame hook, before Player_move runs
 */
VOID Pl_before(ENEMY_WORK* pEm);

/*
    post-move hook: runs Pl_jh_move for player Id 10 (Sherry's Jh companion)
 */
VOID Pl_after(ENEMY_WORK* pEm);

/*
    per-frame player update: ages damage/poison timers, tints Sherry's model
    by poison level, dispatches through the Routine_0 table, then updates
    neck aim, body rotation, and the gun-arm bow pose
 */
VOID Player_move(ENEMY_WORK* pEm);

/*
    Routine_0 case 1 entry: one-time setup of neck/attack-box geometry per
    player Id, shadow work, and bow clear
 */
VOID Pl_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 1 continuation: dispatches pad input then motion through
    the Pl_mv_pad/Pl_mv tables, indexed by Routine_1
 */
VOID Pl_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    standing-still pad handler: refreshes D_life_u from life/poison, and
    switches Routine_0 into run/walk/backwalk/turn/inspect from the pad keys
 */
VOID pl_mv00_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    standing-still motion: plays the idle animation picked by D_life_u, and
    for player 11 times out into an impatience animation
 */
VOID pl_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walking pad handler: refreshes D_life_u, turns while walking, and
    switches Routine_0 to stop/run/backwalk/push/inspect
 */
VOID pl_mv01_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    walking motion: starts the walk animation, applies walk speed, plays the
    footstep sound and water-splash Esp effects, decelerates in water
 */
VOID pl_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    running pad handler: refreshes D_life_u, turns while running above a
    speed threshold, and switches Routine_0 to stop/backwalk/walk/inspect
 */
VOID pl_mv02_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    running motion: like pl_mv01 but at run speed/animation, plus Sherry's
    motorcycle exhaust Esp effect every few frames
 */
VOID pl_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backward-walk pad handler: refreshes D_life_u, turns while backing up,
    and switches Routine_0 to stop/run/walk/inspect
 */
VOID pl_mv03_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    backward-walk motion: like pl_mv01 but reversed, with an extra
    directional check that swaps in a sidestep animation
 */
VOID pl_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    finds the nearest live, line-of-sight, correctly-facing non-enemy target
    within Lim distance and records it in pEnemy_ptr
 */
ULONG Lim_dir_ck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir);

/*
    retriggers every 0x2D frames: picks the nearest valid enemy (or, failing
    that, the nearest sub-target) to aim the player's neck at, via pEnemy_neck
 */
VOID Pl_neck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir);

/*
    turning-in-place pad handler: refreshes D_life_u, rotates Cdir_y by the
    pad-speed table while held, and switches Routine_0 to run/backwalk/walk/inspect
 */
VOID pl_mv04_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    turning-in-place motion: plays the turn animation and the walk
    footstep/splash effects while stationary
 */
VOID pl_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused no-op pad handler for the status-screen routine
 */
VOID pl_mv06_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    opens the status/inventory screen: plays the open animation, waits with
    the screen up, then closes and returns control to Routine_0
 */
VOID pl_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused no-op pad handler for the ladder-climb routine
 */
VOID pl_mv07_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    ladder-climb sequence: steps through the climb animation states, tracks
    a separate shadow position (Pl_kage_pos) while off the floor, and
    returns control to Routine_0 on completion
 */
VOID pl_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused no-op pad handler for the push/fall routine
 */
VOID pl_mv08_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    push-object / fall-off-ledge sequence: turns to face the push/fall
    direction, then runs the fall/landing animation while pulling the
    ridden object (with a one-off position offset for Sherry, Id 15)
 */
VOID pl_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused no-op pad handler for the jump-down routine
 */
VOID pl_mv09_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    jump-down-from-ledge sequence: falls under gravity, checks the landing
    ground/riding object, applies pad vibration and timed water splashes,
    then plays the landing animation
 */
VOID pl_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    push-object pad handler: releases the push state (with pad vibration)
    once the push key is released or blocked while in Routine_2 state 5
 */
VOID pl_mv0a_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    push-object sequence: turns to face the object, plays the push animation
    with pad vibration and footstep cues, then returns control to Routine_0
 */
VOID pl_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused no-op pad handler for the busy-wait routine
 */
VOID pl_mv0b_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    busy-wait sequence: turns to face, then counts Timer0 down before
    returning control to Routine_0
 */
VOID pl_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 2 entry: dispatches to the pl_dm table by Routine_1
 */
VOID Pl_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    basic hit reaction: plays the stagger animation with a sound cued by
    Routine_1, then clears damage state and marks Status_flg
 */
VOID pl_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    directional stagger reaction (front/back by Routine_1 bit 0): knocks
    back, plays the stagger animation, then clears damage state
 */
VOID pl_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy knockdown reaction: knocks back, falls, gets back up, with a
    recovery delay (Timer0) scaled by remaining life
 */
VOID pl_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lighter knockdown reaction: forward-facing variant of pl_dm02's
    knockdown/get-up sequence
 */
VOID pl_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 3 entry: dispatches to the single-entry pl_die_t table
 */
VOID Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death animation: plays the collapse animation with sound and pad
    vibration, then stops (Routine_0 7) once it finishes
 */
VOID pl_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 5 entry: forwards a hit taken from the ridden/possessed
    enemy to that enemy's own damage handler, via G.pPldamage_Em
 */
VOID Pl_Em_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 6 entry: forwards death from the ridden/possessed enemy
    to that enemy's own die handler, via G.pPldie_Em
 */
VOID Pl_Em_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 7: grows the shadow and counts down a short delay after
    death, advancing Routine_1 when it expires
 */
VOID Pl_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    applies incoming damage to the player's life, with difficulty/scenario
    scaling; Mode 1 reports a plain zero-crossing, Mode 0 also allows a
    near-death grace margin and flags SYS_GAME_OVER on a real death
 */
ULONG Pl_life_down(LONG Down_life, ULONG Mode);

/*
    heals the player by Up_life, clears the near-death flag, and clamps
    the result to Max_life
 */
ULONG Pl_life_up(LONG Up_life);

/*
    camera-view Esp spawn (only while G.Enemy_num < 3); pParts is part 11 of
    the player (pSin_parts_ptr + 11), whose Workm is the view matrix
 */
VOID Pl_view_esp_set(ENEMY_WORK* pEm, PARTS_W* pParts);

/*
    Model/TIM/TMD loader; returns the data address past the TIM block. pData
    is a block whose first words are UCHAR offsets to: [0] seq table, [1] kan
    table, [2] TMD, [3] TIM (then parts data). Unused: no caller anywhere in
    this codebase
 */
ULONG Pl_model_set(ENEMY_WORK* pEm, ULONG pData, UCHAR Tpage, UCHAR Clut);

// Camera-view Esp table records, 8 bytes each
struct tagPL_VIEW_OFS
{
    SHORT Ofs_dist;      // +0x00 left/right view distance offset
    SHORT Dir_vx;        // +0x02 view direction vector, x
    SHORT Dir_vy;        // +0x04 view direction vector, y
    SHORT Ofs_height;    // +0x06 view height offset
};

extern UCHAR       Pl_view_no_tbl[];    // indexed by Type & 0xFFF
extern PL_VIEW_OFS Pl_view_ofs_tbl[];   // camera-view table, indexed in step with Pl_view_no_tbl

// Cross-module (owners: EM_SUB.C, PAD.C)
ULONG Pl_jh_init(ENEMY_WORK* pEm, ULONG Mode);
VOID Pl_jh_move(ENEMY_WORK* pEm);
VOID Pad_vib_set0(LONG Time, LONG Attr);
VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);
VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);
VOID Pad_vib_init(VOID);

/* Player move tables are the initialiser templates of the local copies in pl_mv00,
   pl_mv01_pad, pl_mv01, pl_mv02_pad, pl_mv02, pl_mv03_pad and pl_mv04_pad (indexed by D_life_u: 0 = healthy,
   1 = caution, 2 = danger); they have no global name. The zero SVECTOR template is the
   initialiser of the local Sv in pl_mv07 and of dummy_sv in pl_mv0b; the compiler shares one copy. */

// Player-side work / flags
extern UCHAR Pl_poison_tint;    // poison tint level (0..0x40)
extern UCHAR Pl_stk_in;         // pad flag written by PAD.C

/* Model load buffer (Player_set): read into Font_tim_buf (PLDFile in TYPES.H; no pointer
 * variable for it), then copied into the player-file buffer. */
/* Word table at Font_tim_buf + Font_tim_buf[0] (Player_set). Offsets: Seq/Kan/Tmd from
 * the Pl_model_copy_buf base, Tim from the Font_tim_buf base. */
struct tagPL_DATA_TBL
{
    INT Seq_ofs;    // Seq table offset
    INT Kan_ofs;    // Kan table offset
    INT Tmd_ofs;    // TMD offset
    INT Tim_ofs;    // TIM offset
};
typedef struct tagPL_DATA_TBL PL_DATA_TBL;
// View into Font_tim_buf: the model copy sits inside the player-file buffer, +0xDA00
#define Pl_model_copy_buf ((UCHAR*)PLDFile + 0xDA00)
extern const UCHAR s_Pl_cd_msg_80010ec8[4];    // Cd_read file name (.rdata)

// Globals defined in PLAYER.C
extern USHORT  Pld_no[16];              // PLxx_PLD names (FILECODE.H), by enemy Id
extern UCHAR   Pl_neck_timer;           // neck-animation retrigger countdown
extern UCHAR   Pld_name[40];            // player model file path buffer
extern PL_FUNC Pl_routine[9];           // Routine_0 dispatch table
extern PL_FUNC Pl_mv_pad[12];           // pad-input move dispatch table
extern PL_FUNC Pl_mv[12];               // move dispatch table
extern VECTOR  Pl_kage_pos;             // shadow (Kage) position
extern PL_FUNC Pl_dm[6];                // damage dispatch table
extern PL_FUNC Pl_die_t[1];             // die dispatch table
extern ULONG (*gpPl_pac_ptr)[1];        // player TMD packet pointer
extern ULONG (*gpPl_tmd_ptr)[1];        // player TMD pointer
extern ULONG (*gpPl_pac2_ptr)[1];       // sub-model TMD packet pointer
extern CHAR    Ana_mode;                // analog-stick deflection class, index into s__800a2694
extern ULONG (*gpPl_tmd2_ptr)[1];       // sub-model TMD pointer
#endif // PLAYER_H
