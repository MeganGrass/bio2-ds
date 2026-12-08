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

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "DEF\BYTECODE.H"

struct tagPLAYER_WORK
{
    ULONG Be_flg;         // "being" flag: slot-active/state bits, see EM_BE_* (EM_SUB.H)
    UCHAR Routine_0;      // motion-routine state, byte 0 (often written with 1-3 as one 32-bit word)
    UCHAR Routine_1;      // motion-routine state, byte 1
    UCHAR Routine_2;      // motion-routine state, byte 2 (sub-step counter)
    UCHAR Routine_3;      // motion-routine state, byte 3
    UCHAR Id;             // player character id (selects the PLD file and per-character branches)
    UCHAR Sc_id;          // collision id (Player_set stores 0x80); passed shifted left 8 to Sca_get_ground and, in pl_mv08/09, to Oma_ob_pull2
    UCHAR At_obj_no;      // index into G.Ob_model of the object model attached to this player, 0xFF = none
    UCHAR At_sce_no;      // AOT scene id attached to this player
    UCHAR Work_no;        // work number, as ENEMY_WORK.Work_no
    UCHAR At_em_no;       // Work_no of the work whose Oba collision check last hit this one, 0xFF = none
    USHORT At_em_flg;     // set by Oba_ck_em2, one bit per G.pEnemy index that pushed this work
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
    SHORT Old_x2;              // previous-frame Atd[0].X (GAME.C)
    SHORT Old_y2;              // previous-frame Atd[0].Y
    SHORT Old_z2;              // previous-frame Atd[0].Z
    USHORT dummy00;            // alignment pad
    MATRIX Workm;              // working transform matrix for this frame
    SHORT Cdir_x;              // current facing direction, x
    SHORT Cdir_y;              // current facing direction, y (heading)
    SHORT Cdir_z;              // current facing direction, z
    USHORT dummy01;            // alignment pad
    ULONG Poly_rgb;            // packed poly color (CVECTOR cd/r/g/b)
    ULONG* pSuper;             // parent MATRIX this player's parts are superimposed on
    AT_DATA Atd[4];            // per-part attack/hit-detection data
    UCHAR Tpage;               // texture page for Texture_Move
    UCHAR Clut;                // CLUT index for Texture_Move
    UCHAR nFloor;              // current floor level (one level is -1800 in y)
    UCHAR Parts_num;           // number of body parts in pSin_parts_ptr
    ULONG* pKan_t_ptr;         // current animation Kan (joint) table pointer
    SHORT Water;               // water-surface Y level under the player (0 = not in water)
    USHORT Type;                // low 12 bits (0xFFF) are the equipped weapon id; the upper bits are flags
    ULONG Sca_info;            // collision/SCA attribute flags
    SCA_DATA* pSca_hit_data;   // SCA data this player is currently colliding against
    SHORT Sca_old_x;           // previous-frame SCA check position, x
    SHORT Sca_old_z;           // previous-frame SCA check position, z
    MATRIX Super_matrix;       // superimposed-model world matrix
    SVECTOR Super_vector;      // superimposed-model world offset
    SHORT Spd_x;               // current movement speed, x
    SHORT Spd_y;               // current movement speed, y
    SHORT Spd_z;               // current movement speed, z
    UCHAR In_screen;           // cleared at enemy set-up; no reader found
    UCHAR Model_Tex_type;      // no C code accesses it by name
    UCHAR Move_no;             // current animation/motion number
    UCHAR Move_cnt;            // frame counter within the current motion
    UCHAR Hokan_flg;           // interpolation ("hokan") frames remaining
    UCHAR Mplay_flg;           // fourth byte of the Move_no word; no access by name found
    UCHAR Root_ck_cnt;         // Root_ck countdown; bit 7 disables its route search
    SCHAR D_life_u;    // player: life class that picks the motion tables, 0 = fine, 1 = Life <= 100 or poisoned,
                       // 2 = Life <= 20 (same slot as ENEMY_WORK.D_life_u)
    SCHAR D_life_c;    // same slot as ENEMY_WORK.D_life_c
    SCHAR D_life_d;    // same slot as ENEMY_WORK.D_life_d
    USHORT Status_flg;         // player status bit flags; this is the same physical slot as ENEMY_WORK.Status_flg
                               // (EM_SUB.H, see STATUS_FLG_* there) -- tagPLAYER_WORK and tagENEMY_WORK share this layout
    SHORT Life;                // current life/HP
    SHORT Timer0;              // general-purpose work timer 0
    SHORT Timer1;              // general-purpose work timer 1
    SHORT Fpos_x;              // front point x, set by Set_front_pos
    SHORT Fpos_y;              // not written by Set_front_pos
    SHORT Fpos_z;              // front point z, set by Set_front_pos
    SHORT Max_life;            // maximum life/HP (200, or 400 for player Id 13)
    SHORT Base_pos_x;          // placement/base position, x
    SHORT Base_pos_y;          // placement/base position, y
    SHORT Base_pos_z;          // placement/base position, z
    CHAR Timer2;                // general-purpose work timer 2 (plain CHAR, unsigned on this toolchain)
    SCHAR Timer3;              // general-purpose work timer 3
    ULONG* pKage_work;         // this player's KAGE_WORK9 shadow-work slot
    SHORT Neck_point_x;        // neck joint target point, x
    SHORT Neck_point_y;        // neck joint target point, y
    SHORT Neck_point_z;        // neck joint target point, z
    SHORT Size;                 // uniform model scale, applied by Joint_trans2 while EM_BE_JOINT_EXTRA is set
    ULONG* pNow_seq;          // currently playing sequence data pointer
    ULONG* pSeq_t_ptr;         // current animation Seq table pointer
    ULONG* pSub0_kan_t_ptr;    // sub-motion 0 Kan table pointer
    ULONG* pSub0_seq_t_ptr;    // sub-motion 0 Seq table pointer
    ULONG* pSub1_kan_t_ptr;    // sub-motion 1 Kan table pointer
    ULONG* pSub1_seq_t_ptr;    // sub-motion 1 Seq table pointer
    ULONG* pRoom_kan_t_ptr;    // room-specific motion Kan table pointer
    ULONG* pRoom_seq_t_ptr;    // room-specific motion Seq table pointer
    PARTS_W* pSin_parts_ptr;   // body-part work array (indexed per joint)
    ULONG* pParts_tmd;         // no C code accesses it by name
    ULONG* pParts_packet;      // no C code accesses it by name
    ULONG* pM_char_ptr;        // mirror-image parts work (used by Pl_jh_move)
    ULONG* pM_option_tmd;      // no C code accesses it by name
    ULONG* pM_option_packet;   // no C code accesses it by name
    ULONG* pM_Kage_work;       // no C code accesses it by name
    ULONG* pEnemy_ptr;         // linked enemy: the target Lim_dir_ck found (self if none), also stored by enemy
                               // code; Pl_Em_damage/Pl_Em_die pick their handler by its Id
    ULONG* pEnemy_neck;        // enemy the neck aims at, set by Pl_neck (self if none found)
    ULONG* pSa_dat;            // SA (motion-trans) data pointer
    UCHAR Neck_flg;            // neck-rotation mode bits, see NECK_FLG_* (EM_SUB.H) -- this is the same physical slot as ENEMY_WORK.Neck_flg, not a separate field
    UCHAR Neck_no;             // neck joint index
    SHORT Ground;              // ground height under the player
    SHORT Dest_x;               // destination position, x
    SHORT Dest_z;               // destination position, z
    USHORT Down_cnt;           // only ever cleared; no reader found
    UCHAR At_hit_flg;          // no C code accesses it by name
    UCHAR Set_flg_no;          // G.SaveData.Room_flg number turned on when a scripted move finishes (SPL_SCE.C)
    USHORT Sce_flg;            // sub-player/scripted-event movement flags, see the Sce_flg bits in EM_SUB.H
    UCHAR Em_set_flg;          // placement's enemy-dead flag number (Em_dead_flg_on)
    UCHAR Model_type;          // model variant type
    USHORT Damage_flg;         // low byte: hit-angle classification, see EM_SUB.H's DAMAGE_FLG_*; high byte: caller-computed hit_flg payload (not fixed bits)
    UCHAR Damage_no;           // current damage/hit-reaction number
    UCHAR Damage_cnt;          // bit 7 is set during damage reactions and some moves; Player_move counts the low
                               // 7 bits down once a frame
    SHORT Sce_free0;           // scene-event scratch word 0
    SHORT Sce_free1;           // scene-event scratch word 1
    SHORT Sce_free2;    // low word of the Sce_free2/Sce_free3 pair; see PL_Hit_em below
    SHORT Sce_free3;     // high word of the Sce_free2/Sce_free3 pair; see PL_Hit_em below
    SHORT Spl_flg;              // only ever cleared; no reader found
    SHORT Parts0_pos_y;        // 4.12 scale that JOINT.C applies to the motion's root y position
    SCA_DATA* pT_xz;           // SCA data for XZ-plane collision target; unused in this source tree
    OBJ_MODEL_WORK* pOn_om;    // object-model the player is riding/standing on (set by Oma_pl_updown_ck and
                               // pl_mv09, among others; used by pl_mv08/09)
    ULONG nOba;                // number of Atd[] boxes used by the Oba collision checks (Player_set stores 1)
    UCHAR Attw_timer;          // attack-weapon timer
    UCHAR Attw_seq_no;         // attack-weapon sequence number
    SHORT Eff_at_r;             // extra target radius; a quarter is added to a weapon's attack box (PL_WEP.C)
    ULONG L_pl;                 // XZ distance to the player, as in ENEMY_WORK;
                                 // unused for G.Player's own slot
    ULONG L_spl;                // XZ distance to the sub-player, as in ENEMY_WORK;
                                 // same caveat as L_pl
    SHORT Dir_spl;              // direction to the sub-player, as in ENEMY_WORK; same caveat
    CHAR Se_type;                // sound-effect type
    UCHAR Area_no;              // no C code accesses it by name
    ULONG Tmp_routine;          // temporary saved routine state
    ULONG* pDamage_work;       // same slot as ENEMY_WORK.pDamage_work (used by pl_bow)
    CODE_PTR pTbefore_func;     // pre-motion callback (Pl_before)
    CODE_PTR pTafter_func;      // post-motion callback (Pl_after)
    SHORT Spd_base_x;           // base movement speed, x
    SHORT Spd_base_y;           // base movement speed, y
    SHORT Spd_base_z;           // base movement speed, z
    SHORT Kage_ofs;             // player shadow offset along the facing direction (GAME.C)
    USHORT Step_cdir_y;     // facing saved when a step up/down check succeeds (Oma_Spl_updown_ck); Aida_mv08 loads it into Cdir_y
    USHORT Step_pad;        // upper half of the step word; no access by name, keeps Poison_timer at offset 0x218
    USHORT Poison_timer;    // nonzero while poisoned; Player_move only tests it and never counts it down
    UCHAR Poison_down;      // frames until the next poison Life drain; counts down and reloads with 30 after
                            // reaching 0, so a drain happens every 31 frames
};

// Camera-view Esp table records, 8 bytes each
struct tagPL_VIEW_OFS
{
    SHORT Ofs_dist;      // +0x00 offset of the two test points from the camera, sideways and vertically
    SHORT Dir_vx;        // +0x02 direction in the part's local space, x
    SHORT Dir_vy;        // +0x04 direction in the part's local space, y
    SHORT Ofs_height;    // +0x06 subtracted from the test points' y
};

/* Section-offset table of a PLD file. Player_set reads the file to PLD_LOAD_BUF (MEM_MAP.H);
   the table sits at the byte offset held in the file's first word. Seq/Kan/Tmd offsets are
   applied to the copy at PL_MODEL_COPY_BUF, the Tim offset to PLD_LOAD_BUF itself. Player_set
   copies the Tim_ofs bytes before the TIM to that copy. */
struct tagPL_DATA_TBL
{
    INT Seq_ofs;    // Seq table offset
    INT Kan_ofs;    // Kan table offset
    INT Tmd_ofs;    // TMD offset
    INT Tim_ofs;    // TIM offset
};

/* Player routine / damage / die dispatch. The Pl_* dispatch tables hold 32-bit code
   addresses and are called with (pEm, Kan, Seq) (or (pEm, Key, Key_trg) for Pl_mv_pad).
   PL_TBL_FN takes the address of the table symbol and indexes it as an array of
   function pointers; it is also used for G.pPldamage_Em and G.pPldie_Em. */
typedef VOID (*PL_FUNC)(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

typedef struct tagPL_DATA_TBL PL_DATA_TBL;

// Globals defined in PLAYER.C
extern USHORT  Pld_no[16];              // PLxx_PLD names (FILECODE.H), by enemy Id
extern ULONG (*gpPl_pac_ptr)[1];        // part 11's pPacket, saved by Player_set
extern ULONG (*gpPl_tmd_ptr)[1];        // part 11's pTmd, saved by Player_set
extern ULONG (*gpPl_pac2_ptr)[1];       // part 11's pPacket2, saved by Player_set
extern CHAR    Ana_mode;                // turn-input strength, index into Pad_speed_scale_tbl
extern ULONG (*gpPl_tmd2_ptr)[1];       // part 11's pTmd2, saved by Player_set

/*
    hit-enemy pointer kept in the Sce_free2 (low half) / Sce_free3 (high half) pair.
    PL_WEP.C stores a Pos_em_at_ck result there and PL_WEP2.C a Weapon_at_ck result,
    both of which are the hit enemy's address on a normal hit. Esp_0e reads the pair
    as the enemy pointer and uses its Atd[0] X/Y/Z.
 */
#define PL_Hit_em(pPl)    (*(ENEMY_WORK**)&(pPl)->Sce_free2)

#define PL_TBL_FN(tbl, idx)    (((PL_FUNC*)&(tbl))[idx])

/*
    set up pEm's model from a data block whose first word is the byte offset
    of a table of byte offsets: [0] seq table, [1] kan table, [2] TMD,
    [3] TIM. returns the TIM block's address, where the parts work is built
    after the TIM is uploaded. unused: no caller anywhere in this codebase
 */
ULONG Pl_model_set(ENEMY_WORK* pEm, ULONG pData, UCHAR Tpage, UCHAR Clut);

// Function prototypes
/*
    load the PLD file for pEm->Id (TIM, TMD, motion tables, parts work),
    set max life, the first attack box and the before/after draw callbacks,
    take the equipped weapon from St and load it, seed G.Random, and set
    STATUS_FLG_TAMA_CK when Tama_ck_i is nonzero for that weapon. also clears
    G.Player.Water and the poison tint, and for Id 0 or 2 with Common_flg
    0x3E set runs Texture_Move on part 0
 */
VOID Player_set(ENEMY_WORK* pEm);

/*
    pTbefore_func callback, run before the player is drawn: for odd Ids
    below 10 while STOP_ALL is clear, runs Op_PartsSort05;
    otherwise runs Aida_Jh_move for Id 14, and Op_PartsSort06 for Id 15
    when COMMON_FLG_255 is set
 */
VOID Pl_before(ENEMY_WORK* pEm);

/*
    pTafter_func callback, run after the player is drawn: runs Pl_jh_move
    (vertex blend into part 0) for player Id 10
 */
VOID Pl_after(ENEMY_WORK* pEm);

/*
    per-frame player update, skipped while STOP_ALL is set: clears
    STAT_BG_HOLD and the low five bits of G.Room_player_flg, counts
    Damage_cnt down, tints part 0 of player Id 13 by remaining life and
    poison, drains Life while poisoned (never below 1), dispatches the
    Routine_0 table, aims the neck, runs pl_bow for weapon 12, then G_rot,
    Gat_rot and Mag_down
 */
VOID Player_move(ENEMY_WORK* pEm);

/*
    Routine_0 0: one-time setup that switches to Routine_0 1; poses the
    start motion, sets the neck limits, the attack box and extra parts by
    player Id, creates the shadow if Kage9 slot 0 is free, and clears the
    bow for weapon 12
 */
VOID Pl_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 1: runs the Routine_1 pad handler (Pl_mv_pad) and then the
    Routine_1 motion handler (Pl_mv)
 */
VOID Pl_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    standing pad handler: while Routine_2 or Move_cnt is 0, re-evaluates the
    life class D_life_u (a change resets Routine_2, restarting the motion;
    the walk, run, back-walk and turn pad handlers do the same). switches
    Routine_1 to turn, back-walk, walk or run from the d-pad, to the aim
    routine 5 when armed, and on the action key tries stairs or a climb
    up/down, else sets STAT_INSPECT on the trigger frame
 */
VOID pl_mv00_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    standing motion: plays the idle motion picked by D_life_u; player Id 11
    holding weapon 0, 1, 8 or 19 goes to motions 17 and 18 after 300 frames
 */
VOID pl_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walking pad handler: re-evaluates D_life_u; without up, switches to
    stand, turn or back-walk and returns; otherwise steers, and switches to
    run, push (STAT_PUSH_OBJ) or aim, or handles the action key as
    pl_mv00_pad does
 */
VOID pl_mv01_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    walking motion: plays the walk motion for D_life_u and moves by its
    speed, with footstep sounds and water splashes at parts 11 and 14;
    Spd_x loses a third while Water is less than Ground - 500 (water over 500
    deep; Water is not tested for 0 here)
 */
VOID pl_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    running pad handler: re-evaluates D_life_u; unless up and run are both
    held, switches to stand, turn, back-walk or walk and returns; otherwise
    steers while Spd_x is above 50, and handles the inspect and aim keys
 */
VOID pl_mv02_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    running motion: as pl_mv01 with the run motions; takes a further 17 off
    Spd_x when D_life_u is below 2, and for player Id 13 spawns an effect
    every 8th frame
 */
VOID pl_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    back-walk pad handler: re-evaluates D_life_u; without down, switches to
    stand, turn or walk; otherwise steers, sets STAT_INSPECT on the inspect
    trigger (no stairs or climb check) and switches to aim when armed
 */
VOID pl_mv03_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    back-walk motion with footsteps and splashes as pl_mv01. while D_life_u
    is 0, checks every 15 frames with Lim_dir_ck(5000, 800) and plays motion
    1 while an enemy is found, motion 0 otherwise
 */
VOID pl_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    searches G.pEnemy from slot 2 for the nearest live enemy closer than Lim,
    without Type bits (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG | 0x2000), that has a clear neck-to-neck line, lies within
    Dir of pEm's heading and whose own heading is not within a quarter turn
    of pEm's; stores it (or pEm itself) in pEnemy_ptr and returns 1 if one
    was found, else 0
 */
ULONG Lim_dir_ck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir);

/*
    every 46th call (unless NECK_FLG_DISABLE is set), picks the neck target
    for pEnemy_neck from G.pEnemy slot 1 up: live works without Type bits
    (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG), with a clear line and within Dir of the heading, taking the nearest one closer than Lim that
    lacks Type bit 0x2000, else the nearest one with it (no distance
    limit), else pEm itself
 */
VOID Pl_neck(ENEMY_WORK* pEm, ULONG Lim, SHORT Dir);

/*
    turn-in-place pad handler: re-evaluates D_life_u, turns Cdir_y while
    left/right are held (stand when released), switches to back-walk, walk,
    run or aim, and handles the action key as pl_mv00_pad does
 */
VOID pl_mv04_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    turn-in-place motion: plays the walk motion for D_life_u with the speed
    cleared and no movement, with footstep sounds and water splashes
 */
VOID pl_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 6
 */
VOID pl_mv06_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    move 6, set by Sce_Item for kneeling item pickups: plays motion 6, opens
    the status screen (ST_TYPE_ITEM_GET) and waits at step 3; from step 4 plays
    motion 6 backwards and returns to standing
 */
VOID pl_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 7
 */
VOID pl_mv07_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    stair walk, set up by Sca_hit_stairs (Timer0 = heading, Timer1 = step
    count, Timer2 nonzero = going down): turns to the stairs, changes nFloor,
    plays Timer1 cycles of the room's stair motion, then steps off and
    returns to standing. meanwhile the shadow follows Pl_kage_pos, slid
    sideways from part 0. ENEMY_WORK.Timer2 is plain CHAR, unsigned on this
    toolchain; the six zero tests read it through *(SCHAR*)&pEm->Timer2 to
    force a signed byte read. the field's type itself must stay plain CHAR:
    Spl_sp40_00 and Spl_sp44_00 (SPL_SP.C) count it down through a bare read
 */
VOID pl_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 8
 */
VOID pl_mv08_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    move 8, set by Oma_pl_updown_ck: turns to the nearest quarter heading,
    then switches to move 9 (drop) if Routine_2 bit 1 is set; otherwise
    plays the room's climb-up motion, raising nFloor and moving forward and
    up one level partway (different frames and distance for Id 15), while
    Oma_ob_pull2 draws the player within pOn_om's bounds
 */
VOID pl_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 9
 */
VOID pl_mv09_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    jump down a level: plays the take-off motion, then falls with growing
    speed, noting in pOn_om an object whose top is the ground; calls Pl_water
    for up to 5 frames of the fall once the ground is below the water surface,
    vibrates the pad on nearing the ground, plays the landing motion and returns to standing
 */
VOID pl_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    push pad handler: during the push loop (Routine_2 5), when d-pad up is
    released or STAT_PUSH_OBJ is clear, goes to step 6 (reverse of motion 7),
    plays a sound and cancels pad vibration
 */
VOID pl_mv0a_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    push-object sequence: turns to the nearest quarter heading, plays motion
    7, loops motion 8 (sound and vibration at frame 1, Foot_set_pl on flagged
    frames, moving by the speed), then motion 7 backwards and back to standing
 */
VOID pl_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op pad handler for move 11
 */
VOID pl_mv0b_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    turns to the nearest quarter heading, then moves forward with motion 0
    for 46 frames and returns to standing, with footstep sounds. sets
    STAT_PL_BUSY and Damage_cnt bit 7 and does not clear them here
 */
VOID pl_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 2: sets STAT_PL_BUSY and dispatches Pl_dm by Routine_1
 */
VOID Pl_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit reaction in place: plays motion 5 with a sound picked by whether
    Routine_1 is 0, then clears the damage state, returns to standing and
    sets STATUS_FLG_JUST_HIT
 */
VOID pl_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger reaction: Routine_1 bit 0 picks motion 3 or 4, the sound, and
    Spd_x -200 or +200; slides while Hokan_flg is nonzero, then returns to
    standing and sets STATUS_FLG_JUST_HIT
 */
VOID pl_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knock-back: slides backwards and returns to standing. if Sca_info bit 0
    is set while still in the first phase, instead falls, lies for a Timer0
    that grows as Life drops (Gacha_ch input shortens it), and gets up
 */
VOID pl_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown with a forward slide (positive Spd_x): falls, lies for a Timer0
    that grows as Life drops (Gacha_ch input shortens it, less than in
    pl_dm02), gets up and returns to standing
 */
VOID pl_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 3: sets STAT_PL_BUSY and dispatches Pl_die_t by Routine_1
 */
VOID Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: plays motion 2 with sound and pad vibration, disables neck
    rotation, calls Foot_set_pl while Hokan_flg is 0, then sets Routine_0 7
 */
VOID pl_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 5: sets STAT_PL_BUSY, clears EM_BE_FALLING and calls the
    G.pPldamage_Em handler for the Id of the enemy in pEnemy_ptr
 */
VOID Pl_Em_damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 6: sets STAT_PL_BUSY, clears EM_BE_FALLING and calls the
    G.pPldie_Em handler for the Id of the enemy in pEnemy_ptr
 */
VOID Pl_Em_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 7: at Routine_1 0, recolours the shadow and starts a Timer0 of
    60; then widens the shadow every frame until Timer0 runs out (61 frames)
    and Routine_1 becomes 2, after which it does nothing
 */
VOID Pl_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    subtract damage from G.Player.Life. hits under 41 grow by half while
    SYS_ALT_DATA_SET is set or Life is over 120; while Sce_timer is 3, hits
    under 30 are then multiplied by 5 and hits under 60 doubled. on Life < 0:
    Mode 1 sets it to 0, sets the near-death flag (STATUS_FLG_NEAR_DEATH) and
    returns 1; Mode 0 does the same if Life is at least -14 and the flag was
    clear, else sets Damage_cnt bit 7 and SYS_GAME_OVER and returns 2 (Life
    stays negative). returns 0 otherwise; any
    other Mode returns no defined value
 */
ULONG Pl_life_down(LONG Down_life, ULONG Mode);

/*
    add Up_life to G.Player.Life, clear the near-death flag and clamp to
    Max_life. declared ULONG but returns no value
 */
ULONG Pl_life_up(LONG Up_life);

/*
    does nothing with 3 or more enemies or a weapon with no Pl_view_no_tbl
    entry. otherwise, if the entry's direction, rotated by pParts->Workm,
    passes between two points either side of the camera, spawns Esp
    0x70002C8 at jittered positions 512 ahead of the camera: one, plus five
    for entries after the first. the firing code passes part 11 as pParts
 */
VOID Pl_view_esp_set(ENEMY_WORK* pEm, PARTS_W* pParts);

/* The per-life-class motion and speed tables are initialised locals of the pl_mv* routines,
   indexed by D_life_u (0 = fine, 1 = caution, 2 = danger). The zero SVECTOR initialisers
   of Sv in pl_mv07 and dummy_sv in pl_mv0b share one compiler-generated copy. */

#endif // PLAYER_H
