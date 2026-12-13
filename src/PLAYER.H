/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PLAYER.H
 */

#ifndef PLAYER_H
#define PLAYER_H

#include "TYPES.H"

#include <LIBGTE.H>
#include "EM_SUB.H"
#include "JOINT.H"
#include "OMA.H"
#include "SCA.H"
#include "SCE\SCE_SCRIPT.H"

#define PL_Hit_em(pPl)    (*(ENEMY_WORK**)&(pPl)->Sce_free2)    // enemy that was hit: pointer held in the Sce_free2 / Sce_free3 pair of pPl

#define PL_TYPE_WEP_MASK    0x0FFF                              // PLAYER_WORK.Type: equipped weapon, ITEM_* (ITEM_00 = none)
#define PlWeapon(pPl)       ((pPl)->Type & PL_TYPE_WEP_MASK)    // equipped weapon of pPl

#define PL_TBL_FN(tbl, idx)    (((PL_FUNC*)&(tbl))[idx])    // function pointer idx of the PL_FUNC table tbl (Pl_mv_pad, Pl_mv, Pl_dm, Pl_die_t, ...)

typedef struct PLAYER_WORK
{
    ULONG Be_flg;             // EM_BE_* state bits, as ENEMY_WORK.Be_flg
    UCHAR Routine_0;          // Pl_routine_0 handler, PL_R0_* (8 is never stored)
    UCHAR Routine_1;          // variant of Routine_0, PL_R1_*: Pl_mv_pad / Pl_mv index (1), Pl_dm index (2), Pl_die_t index (3),
                              // state (7); read by the G.pPldamage_Em / G.pPldie_Em handler (5, 6)
    UCHAR Routine_2;          // step of the Routine_1 handler, 0 = first call; pl_mv08 and pl_mv09 test PL_R2_* bits
    UCHAR Routine_3;          // second step counter (pl_mv08, pl_mv09, the PL_WEP*.C aim routines)
    UCHAR Id;                 // character id, PLD_* (pl\PL_ID.H), indexes Pld_no; bit 0 (PLD_CLAIRE) is set for Claire in Ids 0-9
    UCHAR Sc_id;              // collision id, PL_SC_ID_PL; SCA_GROUND(Sc_id) is the Sca_get_ground mask
    UCHAR At_obj_no;          // not referenced
    UCHAR At_sce_no;          // not referenced
    UCHAR Work_no;            // work number, as ENEMY_WORK.Work_no
    UCHAR At_em_no;           // Work_no of the work whose Oba check last hit this one, 0xFF = none
    USHORT At_em_flg;         // set by Oba_ck_em2: AT_EM_BIT(no) for each G.pEnemy work that pushed this one
    ULONG Attribute;          // MODEL_WORK attribute flags; the struct is cast to MODEL_WORK* from here
    ULONG* pTmd;              // TMD object 0 (3 words into the TMD)
    ULONG* pPacket;           // packet buffer of pTmd
    ULONG* pTmd2;             // TMD object 1 (10 words into the TMD)
    ULONG* pPacket2;          // packet buffer of pTmd2
    SHORT M[3][3];            // rotation matrix
    LONG Pos_x;               // world position x
    LONG Pos_y;               // world position y
    LONG Pos_z;               // world position z
    SHORT Old_x;              // previous-frame position x
    SHORT Old_y;              // previous-frame position y
    SHORT Old_z;              // previous-frame position z
    SHORT Old_x2;             // previous-frame Atd[0].X (GAME.C)
    SHORT Old_y2;             // previous-frame Atd[0].Y
    SHORT Old_z2;             // previous-frame Atd[0].Z
    USHORT dummy00;           // pad
    MATRIX Workm;             // working matrix
    SHORT Cdir_x;             // facing direction x
    SHORT Cdir_y;             // facing direction y (heading)
    SHORT Cdir_z;             // facing direction z
    USHORT dummy01;           // pad
    ULONG Poly_rgb;           // packed polygon colour
    ULONG* pSuper;            // parent matrix of the parts
    AT_DATA Atd[4];           // attack / hit boxes; Atd[0] is set in Player_set
    UCHAR Tpage;              // texture page of the PLD TIM
    UCHAR Clut;               // CLUT of the PLD TIM
    UCHAR nFloor;             // floor level, one level is -1800 in y
    UCHAR Parts_num;          // number of parts in pSin_parts_ptr
    ULONG* pKan_t_ptr;        // current motion Kan table
    SHORT Water;              // water surface y under the player, 0 = none
    USHORT Type;              // bits 0-11 (PL_TYPE_WEP_MASK): equipped weapon, ITEM_* (PlWeapon);
                              // bits 12-15: EM_TYPE_ROOTCK_OFF, LOW_PRIO_FLG, SCE_FLG, STOP_FLG
    ULONG Sca_info;           // Sca_ck_hit result, SCA_HIT_*; GAME.C ORs the front-position probe into the high word
    SCA_DATA* pSca_hit_data;  // SCA data this work collides with
    SHORT Sca_old_x;          // previous SCA check position x
    SHORT Sca_old_z;          // previous SCA check position z
    MATRIX Super_matrix;      // world matrix of the superimposed model
    SVECTOR Super_vector;     // world offset of the superimposed model
    SHORT Spd_x;              // speed x
    SHORT Spd_y;              // speed y
    SHORT Spd_z;              // speed z
    UCHAR In_screen;          // only ever cleared
    UCHAR Model_Tex_type;     // not referenced
    UCHAR Move_no;            // current motion number
    UCHAR Move_cnt;           // frame counter of the current motion
    UCHAR Hokan_flg;          // motion blend frames left, PL_HOKAN_*; counted down by JointMove
    UCHAR Mplay_flg;          // fourth byte of the motion word; stored only as 0 by SetMove
    UCHAR Root_ck_cnt;        // Root_ck counter
    SCHAR D_life_u;           // life class, PL_DLIFE_* (0 fine, 1 caution, 2 danger); re-evaluated by the pad handlers
    SCHAR D_life_c;           // not used by the player; same slot as ENEMY_WORK.D_life_c
    SCHAR D_life_d;           // not used by the player; same slot as ENEMY_WORK.D_life_d
    USHORT Status_flg;        // STATUS_FLG_* (EM_SUB.H), same slot as ENEMY_WORK.Status_flg
    SHORT Life;               // current life
    SHORT Timer0;             // work timer 0
    SHORT Timer1;             // work timer 1
    SHORT Fpos_x;             // front point x, set by Set_front_pos
    SHORT Fpos_y;             // not written by Set_front_pos
    SHORT Fpos_z;             // front point z, set by Set_front_pos
    SHORT Max_life;           // maximum life, 200 (400 for Id 13)
    SHORT Base_pos_x;         // base position x
    SHORT Base_pos_y;         // base position y
    SHORT Base_pos_z;         // base position z
    CHAR Timer2;              // work timer 2; plain CHAR, SPL_SP.C counts it down through a bare read
    SCHAR Timer3;             // work timer 3
    ULONG* pKage_work;        // KAGE_WORK9 shadow slot
    SHORT Neck_point_x;       // neck target point x
    SHORT Neck_point_y;       // neck target point y
    SHORT Neck_point_z;       // neck target point z
    SHORT Size;               // model scale, applied by Joint_trans2 while EM_BE_JOINT_EXTRA is set
    ULONG* pNow_seq;          // current Seq frame word (MoveFlag), bits in FLAG\FLAG_ANIM.H
    ULONG* pSeq_t_ptr;        // current motion Seq table
    ULONG* pSub0_kan_t_ptr;   // sub-motion 0 Kan table
    ULONG* pSub0_seq_t_ptr;   // sub-motion 0 Seq table
    ULONG* pSub1_kan_t_ptr;   // sub-motion 1 Kan table
    ULONG* pSub1_seq_t_ptr;   // sub-motion 1 Seq table
    ULONG* pRoom_kan_t_ptr;   // room motion Kan table
    ULONG* pRoom_seq_t_ptr;   // room motion Seq table
    PARTS_W* pSin_parts_ptr;  // parts work array, one PARTS_W per joint
    ULONG* pParts_tmd;        // not referenced
    ULONG* pParts_packet;     // not referenced
    ULONG* pM_char_ptr;       // alternate parts work, swapped into pSin_parts_ptr by EM_SUB.C
    ULONG* pM_option_tmd;     // not referenced
    ULONG* pM_option_packet;  // not referenced
    ULONG* pM_Kage_work;      // not referenced
    ULONG* pEnemy_ptr;        // linked enemy: Lim_dir_ck target (self if none); Pl_Em_damage and Pl_Em_die dispatch on its Id
    ULONG* pEnemy_neck;       // enemy the neck aims at, set by Pl_neck (self if none)
    ULONG* pSa_dat;           // motion-trans (SA) data
    UCHAR Neck_flg;           // NECK_FLG_* (EM_SUB.H), same slot as ENEMY_WORK.Neck_flg
    UCHAR Neck_no;            // neck part index
    SHORT Ground;             // ground height under the player
    SHORT Dest_x;             // destination x
    SHORT Dest_z;             // destination z
    USHORT Down_cnt;          // only ever cleared
    UCHAR At_hit_flg;         // not referenced
    UCHAR Set_flg_no;         // Room_flg number set when a scripted move ends; read by the sub-player (SPL_SCE.C, SPL_AUTO.C)
    USHORT Sce_flg;           // SCE_FLG_* scripted-move options (EM_BE.H); the player only clears it
    UCHAR Em_set_flg;         // not used by the player
    UCHAR Model_type;         // not used by the player
    USHORT Damage_flg;        // low byte DAMAGE_FLG_HIT_* angle bits (EM_BE.H), high byte hit payload; the player's own value is only cleared
    UCHAR Damage_no;          // hit reaction number
    UCHAR Damage_cnt;         // DAMAGE_CNT_* (EM_SUB.H): HOLD during damage reactions and some moves; Player_move counts the DAMAGE_CNT_MASK bits down
    SHORT Sce_free0;          // script word 0; scripted moves: Cdir_y step per motion frame, turn rate of walk/run/back/turn
    SHORT Sce_free1;          // script word 1; scripted moves: added to Cdir_y when the motion ends
    SHORT Sce_free2;          // script word 2; Plc_dest: Root_ck target x; otherwise low half of the PL_Hit_em pointer
    SHORT Sce_free3;          // script word 3; Plc_dest: Root_ck target z; otherwise high half of the PL_Hit_em pointer
    SHORT Spl_flg;            // only ever cleared
    SHORT Parts0_pos_y;       // 4.12 scale JOINT.C applies to the motion's root y position
    SCA_DATA* pT_xz;          // SCA data for XZ collision; not referenced
    OBJ_MODEL_WORK* pOn_om;   // object model the player stands on (Oma_pl_updown_ck, pl_mv09; used by pl_mv08 and pl_mv09)
    ULONG nOba;               // number of Atd[] boxes used by the Oba checks, 1 for the player
    UCHAR Attw_timer;         // attack timer
    UCHAR Attw_seq_no;        // attack sequence number
    SHORT Eff_at_r;           // extra target radius; a quarter widens a weapon's attack box (PL_WEP.C)
    ULONG L_pl;               // XZ distance to the player, as in ENEMY_WORK; unused for G.Player
    ULONG L_spl;              // XZ distance to the sub-player, as in ENEMY_WORK; unused for G.Player
    SHORT Dir_spl;            // direction to the sub-player, as in ENEMY_WORK; unused for G.Player
    CHAR Se_type;             // sound type
    UCHAR Area_no;            // not referenced
    ULONG Tmp_routine;        // saved routine word
    ULONG* pDamage_work;      // same slot as ENEMY_WORK.pDamage_work (pl_bow)
    CODE_PTR pTbefore_func;   // callback run before the player is drawn (Pl_before)
    CODE_PTR pTafter_func;    // callback run after the player is drawn (Pl_after)
    SHORT Spd_base_x;         // base speed x
    SHORT Spd_base_y;         // base speed y
    SHORT Spd_base_z;         // base speed z
    SHORT Kage_ofs;           // shadow offset along the facing direction (GAME.C)
    USHORT Step_cdir_y;       // heading that Aida_mv08 loads into Cdir_y (SplClimbDir in the partner work)
    USHORT Step_pad;          // upper half of the same word; keeps Poison_timer at offset 0x218
    USHORT Poison_timer;      // nonzero while poisoned; Player_move never counts it down
    UCHAR Poison_down;        // frames until the next poison drain; reloaded with 30 after reaching 0
} PLAYER_WORK;

typedef struct PL_VIEW_OFS
{
    SHORT Ofs_dist;      // +0x00 offset of the two test points from the camera, sideways and vertically
    SHORT Dir_vx;        // +0x02 direction in the part's local space, x
    SHORT Dir_vy;        // +0x04 direction in the part's local space, y
    SHORT Ofs_height;    // +0x06 subtracted from the test points' y
} PL_VIEW_OFS;

typedef struct PL_DATA_TBL
{
    INT Seq_ofs;    // Seq table offset
    INT Kan_ofs;    // Kan table offset
    INT Tmd_ofs;    // TMD offset
    INT Tim_ofs;    // TIM offset
} PL_DATA_TBL;

typedef VOID (*PL_FUNC)(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);    // handler of the Pl_* tables; the pad handlers get (pEm, Key, Key_trg)

extern USHORT Pld_no[16];
extern CHAR Ana_mode;
extern ULONG (*gpPl_pac_ptr)[1];
extern ULONG (*gpPl_tmd_ptr)[1];
extern ULONG (*gpPl_pac2_ptr)[1];
extern ULONG (*gpPl_tmd2_ptr)[1];

/*
    sets up pEm's model from a data block whose first word is the byte offset of a table of
    byte offsets: [0] Seq table, [1] Kan table, [2] TMD, [3] TIM. the parts work is built
    after the TIM. no caller

    pEm        player work
    pData      address of the data block
    Tpage      texture page of the TIM
    Clut       CLUT of the TIM
    returns    address of the TIM block
 */
ULONG Pl_model_set(ENEMY_WORK* pEm, ULONG pData, UCHAR Tpage, UCHAR Clut);

/*
    loads the PLD file for pEm->Id (TIM, TMD, motion tables, parts work) and initialises the
    player: max life, attack box, draw callbacks, the equipped weapon from St (loaded with
    Pl_weapon_ch and its arms sound bank) and G.Random. sets STATUS_FLG_TAMA_CK when Tama_ck_i
    is nonzero for the weapon; for Id 0 or 2 with COMMON_FLG_62 set runs Texture_Move on part 0

    pEm    player work
 */
VOID Player_set(ENEMY_WORK* pEm);

/*
    pTbefore_func callback, run before the player is drawn: odd Ids below 10 run
    Op_PartsSort05 while STOP_PL is clear; otherwise Id 14 runs Aida_Jh_move and Id 15 runs
    Op_PartsSort06 when COMMON_FLG_255 is set

    pEm    player work
 */
VOID Pl_before(ENEMY_WORK* pEm);

/*
    pTafter_func callback, run after the player is drawn: Id 10 runs Pl_jh_move

    pEm    player work
 */
VOID Pl_after(ENEMY_WORK* pEm);

/*
    per-frame player update, skipped while STOP_PL is set. clears STAT_BG_HOLD and the low
    five bits of G.Room_player_flg, counts Damage_cnt down, tints part 0 of Id 13 by life and
    poison, drains Life while poisoned (never below 1), runs the Routine_0 handler, aims the
    neck, runs pl_bow for weapon 12, then G_rot, Gat_rot and Mag_down

    pEm    player work
 */
VOID Player_move(ENEMY_WORK* pEm);

/*
    PL_R0_INIT: one-time setup, then Routine_0 becomes PL_R0_MOVE. poses the start motion, sets the
    neck limits, attack box and extra parts by Id, creates the shadow if Kage9 slot 0 is
    free, clears the bow for weapon 12

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    PL_R0_MOVE: runs the Routine_1 pad handler (Pl_mv_pad), then the Routine_1 motion
    handler (Pl_mv)

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stand pad handler. while Routine_2 or Move_cnt is 0, re-evaluates D_life_u (a change
    resets Routine_2; the other move pad handlers do the same). d-pad selects turn, back-walk,
    walk or run; the action key tries stairs or climb up/down, else sets STAT_INSPECT on the
    trigger frame; the aim key with a weapon selects the aim move (5)

    pEm        player work
    Key        held keys (G.Key)
    Key_trg    keys pressed this frame (G.Key_trg)
 */
VOID pl_mv00_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    stand motion: plays the idle motion for D_life_u. Id 11 holding weapon 0, 1, 8 or 19
    plays motions 17 and 18 after 300 frames

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk pad handler. without up, switches to stand, turn or back-walk; otherwise steers and
    switches to run, push (STAT_OM_MOVE) or aim, or handles the action key as pl_mv00_pad does

    pEm        player work
    Key        held keys (G.Key)
    Key_trg    keys pressed this frame (G.Key_trg)
 */
VOID pl_mv01_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    walk motion: plays the walk motion for D_life_u and moves by its speed, with footsteps and
    water splashes at parts 11 and 14. Spd_x loses a third while Water < Ground - 500

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run pad handler. unless up and run are both held, switches to stand, turn, back-walk or
    walk; otherwise steers while Spd_x is above 50 and handles the inspect and aim keys

    pEm        player work
    Key        held keys (G.Key)
    Key_trg    keys pressed this frame (G.Key_trg)
 */
VOID pl_mv02_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    run motion: as pl_mv01 with the run motions. Spd_x loses a further 17 when D_life_u is
    below 2; Id 13 spawns an effect every 8th frame

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    back-walk pad handler. without down, switches to stand, turn or walk; otherwise steers,
    sets STAT_INSPECT on the inspect trigger (no stairs or climb check) and switches to aim
    when armed

    pEm        player work
    Key        held keys (G.Key)
    Key_trg    keys pressed this frame (G.Key_trg)
 */
VOID pl_mv03_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    back-walk motion with footsteps and splashes as pl_mv01. while D_life_u is 0, checks every
    15 frames with Lim_dir_ck(5000, 800) and plays motion 1 while an enemy is found, motion 0
    otherwise

    pEm    player work
    Kan    Kan table of the current motion
    Seq    Seq table of the current motion
 */
VOID pl_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    finds the nearest enemy for the player to face: searches G.pEnemy from slot 2 for a live
    enemy closer than Lim, without Type bits EM_TYPE_STOP_FLG, EM_TYPE_SCE_FLG and EM_TYPE_LOW_PRIO_FLG, with
    a clear neck-to-neck line, within Dir of pEm's heading and whose own heading is not within
    a quarter turn of it. stores the enemy (or pEm if none) in pEnemy_ptr

    pEm        player work
    Lim        maximum distance
    Dir        maximum angle from the heading (Goto00_ck units)
    returns    1 if an enemy was found, else 0
 */
ULONG Lim_dir_ck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir);

/*
    picks the neck target pEnemy_neck, every 46th call unless NECK_FLG_DISABLE is set. from
    G.pEnemy slot 1 up, live works without Type bits EM_TYPE_STOP_FLG and EM_TYPE_SCE_FLG,
    with a clear line and within Dir of the heading: the nearest one closer than Lim that
    lacks EM_TYPE_LOW_PRIO_FLG, else the nearest one with it (any distance), else pEm itself

    pEm    player work
    Lim    maximum distance
    Dir    maximum angle from the heading (Goto00_ck units)
 */
VOID Pl_neck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir);

/*
    turn-in-place pad handler. turns Cdir_y while left or right is held (stand when released),
    switches to back-walk, walk, run or aim, and handles the action key as pl_mv00_pad does

    pEm        player work
    Key        held keys (G.Key)
    Key_trg    keys pressed this frame (G.Key_trg)
 */
VOID pl_mv04_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    turn-in-place motion: plays the walk motion for D_life_u with the speed cleared, with
    footsteps and water splashes

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 6

    pEm        unused
    Key        unused
    Key_trg    unused
 */
VOID pl_mv06_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    move 6, set by Sce_Item for kneeling item pickups: plays motion 6, opens the status screen
    (ST_TYPE_ITEM_GET) and waits at PL_MV06_STATUS_WAIT; from PL_MV06_RISE_START plays motion 6 backwards and returns
    to standing

    pEm    player work
    Kan    Kan table of the current motion
    Seq    Seq table of the current motion
 */
VOID pl_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 7

    pEm        unused
    Key        unused
    Key_trg    unused
 */
VOID pl_mv07_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    stair walk, set up by Sca_hit_stairs (Timer0 = heading, Timer1 = motion cycles, Timer2
    nonzero = going down): turns to the stairs, changes nFloor, plays the room's stair motion
    Timer1 times, then steps off and returns to standing. the shadow follows Pl_kage_pos, slid
    sideways from part 0. the zero tests of Timer2 read it as SCHAR

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 8

    pEm        unused
    Key        unused
    Key_trg    unused
 */
VOID pl_mv08_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    move 8, set by Oma_pl_updown_ck: turns to the nearest quarter heading, then goes to move 9
    (drop) if Routine_2 has PL_R2_CLIMB_DOWN; otherwise plays the room's climb-up motion,
    raising nFloor and moving forward and up one level partway (other frames and distance for
    Id 15), while Oma_ob_pull2 keeps the player within pOn_om's bounds

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 9

    pEm        unused
    Key        unused
    Key_trg    unused
 */
VOID pl_mv09_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    jump down a level: plays the take-off motion, then falls with growing speed, noting in
    pOn_om an object whose top is the ground. calls Pl_water for up to 5 frames of the fall
    once the ground is below the water surface, vibrates the pad near the ground, plays the
    landing motion and returns to standing

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    push pad handler: during the push loop (PL_MV0A_PUSH), when KEY_AIM_UP is released or
    STAT_OM_MOVE is clear, goes to PL_MV0A_RELEASE (motion 7 reversed), plays a sound and cancels the
    pad vibration

    pEm        player work
    Key        held keys (G.Key)
    Key_trg    unused
 */
VOID pl_mv0a_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    push sequence: turns to the nearest quarter heading, plays motion 7, loops motion 8 (sound
    and vibration at frame 1, Foot_set_pl on flagged frames, moving by the speed), then motion
    7 backwards and returns to standing

    pEm    player work
    Kan    Kan table of the current motion
    Seq    Seq table of the current motion
 */
VOID pl_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 11

    pEm        unused
    Key        unused
    Key_trg    unused
 */
VOID pl_mv0b_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    turns to the nearest quarter heading, then moves forward with motion 0 for 46 frames and
    returns to standing, with footsteps. sets STAT_PL_BUSY and DAMAGE_CNT_HOLD and does not
    clear them here

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    PL_R0_DAMAGE: sets STAT_PL_BUSY and runs the Pl_dm handler for Routine_1

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit reaction in place: plays motion 5 with the sound chosen by Routine_1, then clears the
    damage state, returns to standing and sets STATUS_FLG_JUST_HIT

    pEm    player work
    Kan    Kan table of the current motion
    Seq    Seq table of the current motion
 */
VOID pl_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger reaction: Routine_1 bit 0 picks motion 3 or 4, the sound and Spd_x -200 or +200;
    slides while Hokan_flg is nonzero, then returns to standing and sets STATUS_FLG_JUST_HIT

    pEm    player work
    Kan    Kan table of the current motion
    Seq    Seq table of the current motion
 */
VOID pl_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knock-back: slides backwards and returns to standing. if Sca_info has SCA_HIT_SOLID during
    the first phase, falls instead, lies for a Timer0 that grows as Life drops (Gacha_ch input
    shortens it) and gets up

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown with a forward slide (positive Spd_x): falls, lies for a Timer0 that grows as
    Life drops (Gacha_ch input shortens it, less than in pl_dm02), gets up and returns to
    standing

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID pl_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    PL_R0_DIE: sets STAT_PL_BUSY and runs the Pl_die_t handler for Routine_1

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: plays motion 2 with sound and pad vibration, disables neck rotation, calls
    Foot_set_pl while Hokan_flg is 0, then sets Routine_0 PL_R0_DEAD

    pEm    player work
    Kan    Kan table of the current motion
    Seq    Seq table of the current motion
 */
VOID pl_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    PL_R0_EM_DAMAGE: sets STAT_PL_BUSY, clears EM_BE_FALLING and runs the G.pPldamage_Em handler
    for the Id of the enemy in pEnemy_ptr

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_Em_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    PL_R0_EM_DIE: sets STAT_PL_BUSY, clears EM_BE_FALLING and runs the G.pPldie_Em handler for
    the Id of the enemy in pEnemy_ptr

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_Em_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    PL_R0_DEAD: at PL_R1_DEAD_START, recolours the shadow and starts a Timer0 of 60; then widens
    the shadow every frame until Timer0 runs out (61 frames) and Routine_1 becomes 2, after
    which it does nothing

    pEm    player work
    Kan    unused
    Seq    unused
 */
VOID Pl_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    subtracts damage from G.Player.Life. hits under 41 grow by half while SYS_WESTERN_VER is
    set or Life is over 120; while Sce_timer is 3, hits under 30 are then multiplied by 5 and
    hits under 60 doubled. when Life drops below 0, Mode 1 sets it to 0 and the near-death
    flag (STATUS_FLG_NEAR_DEATH); Mode 0 does the same if Life is at least -14 and the flag
    was clear, else sets DAMAGE_CNT_HOLD and SYS_GAME_OVER (Life stays negative)

    Down_life    damage
    Mode         0 or 1; any other value returns nothing defined
    returns      1 near death, 2 game over (Mode 0 only), 0 otherwise
 */
ULONG Pl_life_down(LONG Down_life, ULONG Mode);

/*
    adds Up_life to G.Player.Life, clears the near-death flag and clamps to Max_life. declared
    ULONG but returns no value

    Up_life    life to add
 */
ULONG Pl_life_up(LONG Up_life);

/*
    does nothing with 3 or more enemies or a weapon with no Pl_view_no_tbl entry. otherwise,
    if the entry's direction, rotated by pParts->Workm, passes between two points either side
    of the camera, spawns Esp 0x70002C8 at jittered positions 512 ahead of the camera: one,
    plus five for entries after the first

    pEm       player work; its weapon selects the Pl_view_no_tbl entry
    pParts    part the direction is relative to (the firing code passes part 11)
 */
VOID Pl_view_esp_set(ENEMY_WORK* pEm, PARTS_W* pParts);

#endif      // PLAYER_H
