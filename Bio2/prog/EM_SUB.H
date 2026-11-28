/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM_SUB.H
 */

#ifndef EM_SUB_H
#define EM_SUB_H

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "JOINT.H"
#include "OMA.H"
#include "PLAYER.H"
#include "SCA.H"

/*
    shadow ("kage") work: an offset/half-size footprint following pPos, with
    one POLY_FT4 per display buffer in Prim[2]
 */
struct tagKAGE_WORK
{
    SHORT Off_x;        // shadow x offset from pPos (written as one 32-bit word with Off_z)
    SHORT Off_z;        // shadow z offset from pPos
    SHORT Half_x;       // shadow quad half-width, x
    SHORT Half_z;       // shadow quad half-width, z
    SHORT Pos_x;        // computed shadow x position (MulKage)
    SHORT Pos_y;        // shadow y position, MulKage's Grand argument
    SHORT Pos_z;        // computed shadow z position (MulKage)
    UCHAR Be_flg;       // work flag: nonzero = slot in use, &4 drawn, &8 skipped by Kage_work_sort
    SHORT Dir_y;        // shadow Y rotation direction
    VECTOR* pPos;       // world position this shadow follows
    POLY_FT4 Prim[2];   // shadow quad primitive, one per display buffer
};

/*
    shadow work for the 9-tile variant: same leading fields as tagKAGE_WORK;
    the nine tile primitives live in nine consecutive KAGE_WORKs at pKw_top
 */
struct tagKAGE_WORK9
{
    SHORT Off_x;        // shadow x offset from pPos (written as one 32-bit word with Off_z)
    SHORT Off_z;        // shadow z offset from pPos
    SHORT Half_x;       // shadow quad half-width, x
    SHORT Half_z;       // shadow quad half-width, z
    SHORT Pos_x;        // computed shadow x position
    SHORT Pos_y;        // computed shadow y position
    SHORT Pos_z;        // computed shadow z position
    UCHAR Be_flg;       // work flag: nonzero = slot in use, &4 drawn
    SHORT Dir_y;        // shadow Y rotation direction
    VECTOR* pPos;       // world position this shadow follows
    KAGE_WORK* pKw_top; // first of the nine tile KAGE_WORKs
};

struct tagENEMY_WORK
{
    ULONG Be_flg;        // "being" flag: slot-active/state bits, see EM_BE_* below
    UCHAR Routine_0;     // motion-routine state, byte 0 (often written with 1-3 as one 32-bit word)
    UCHAR Routine_1;     // motion-routine state, byte 1
    UCHAR Routine_2;     // motion-routine state, byte 2 (sub-step counter)
    UCHAR Routine_3;     // motion-routine state, byte 3
    UCHAR Id;            // enemy id number (ID_* table index)
    UCHAR Sc_id;         // collision id, passed shifted left 8 to Sca_get_ground (GAME.C)
    UCHAR At_obj_no;     // index into G.Ob_model of the object model attached to this enemy, 0xFF = none
    UCHAR At_sce_no;     // AOT scene id attached to this enemy
    UCHAR Work_no;       // work number set by the spawning code (Set_enemy_work does not store the G.pEnemy index)
    UCHAR At_em_no;      // Work_no of the enemy whose Oba collision check last hit this one, 0xFF = none
    USHORT At_em_flg;    // set by Oba_ck_em2: bit 0x8000 >> G.pEnemy index for each work that pushed this one
    ULONG Attribute;          // MODEL_WORK-compatible attribute flags (this struct is cast to MODEL_WORK* from here)
    ULONG* pTmd;              // GT3 TMD header
    ULONG* pPacket;           // GT3 primitive packet buffer
    ULONG* pTmd2;             // GT4 TMD header
    ULONG* pPacket2;          // GT4 primitive packet buffer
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
    ULONG Poly_rgb;            // packed poly color (CVECTOR cd/r/g/b), set per enemy/state
    ULONG* pSuper;             // parent MATRIX this enemy's parts are superimposed on
    AT_DATA Atd[4];            // per-part attack/hit-detection data
    UCHAR Tpage;               // texture page for Texture_Move
    UCHAR Clut;                // CLUT index for Texture_Move
    UCHAR nFloor;              // current floor/room number
    UCHAR Parts_num;           // number of body parts in pSin_parts_ptr
    ULONG* pKan_t_ptr;         // current animation Kan (joint) table pointer
    SHORT Water;               // water-surface Y level under this enemy (0 = not in water)
    USHORT Type;                // low bits (0xFFF) are a per-overlay motion sub-type code, meaning differs by enemy; high bits are shared flags, see EM_TYPE_* below
    ULONG Sca_info;            // collision/SCA attribute flags
    SCA_DATA* pSca_hit_data;   // SCA data this enemy is currently colliding against
    SHORT Sca_old_x;           // previous-frame SCA check position, x
    SHORT Sca_old_z;           // previous-frame SCA check position, z
    MATRIX Super_matrix;       // superimposed-model world matrix
    SVECTOR Super_vector;      // superimposed-model world offset
    SHORT Spd_x;               // current movement speed, x
    SHORT Spd_y;               // current movement speed, y
    SHORT Spd_z;               // current movement speed, z
    UCHAR In_screen;           // cleared at set-up; no reader found
    UCHAR Model_Tex_type;      // no C code accesses it by name
    UCHAR Move_no;             // current animation/motion number
    UCHAR Move_cnt;            // frame counter within the current motion
    UCHAR Hokan_flg;           // interpolation ("hokan") flag
    UCHAR Mplay_flg;           // fourth byte of the Move_no word; no access by name found
    UCHAR Root_ck_cnt;         // Root_ck countdown; with bit 7 set Root_ck skips the line-of-sight test and routing
    SCHAR D_life_u;      // upper hit-zone damage life, reduced by weapon SubDamage and held at -1 once negative
    SCHAR D_life_c;      // center hit-zone damage life
    SCHAR D_life_d;      // lower hit-zone damage life
    USHORT Status_flg;         // status bit flags, see STATUS_FLG_* below; same slot as PLAYER_WORK.Status_flg (PLAYER.H), since the two structs share this layout
    SHORT Life;                // current life/HP
    SHORT Timer0;              // general-purpose work timer 0
    SHORT Timer1;              // general-purpose work timer 1
    SHORT Fpos_x;              // front point x, set by Set_front_pos
    SHORT Fpos_y;              // not written by Set_front_pos; SELECT.C uses it as a target Cdir_y
    SHORT Fpos_z;              // front point z, set by Set_front_pos
    SHORT Max_life;            // maximum life/HP
    SHORT Base_pos_x;          // placement/base position, x
    SHORT Base_pos_y;          // placement/base position, y
    SHORT Base_pos_z;          // placement/base position, z
    CHAR Timer2;                // general-purpose work timer 2
    SCHAR Timer3;        // general-purpose work timer 3
    ULONG* pKage_work;         // this enemy's KAGE_WORK shadow-work slot
    SHORT Neck_point_x;        // neck joint target point, x
    SHORT Neck_point_y;        // neck joint target point, y
    SHORT Neck_point_z;        // neck joint target point, z
    SHORT Size;                 // uniform model scale, applied by Joint_trans2 while Be_flg bit 11 is set
    ULONG* pNow_seq;           // currently playing sequence data pointer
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
    ULONG* pM_char_ptr;        // mirror-image parts work (Mirror_model_cp)
    ULONG* pM_option_tmd;      // no C code accesses it by name
    ULONG* pM_option_packet;   // no C code accesses it by name
    ULONG* pM_Kage_work;       // no C code accesses it by name
    ULONG* pEnemy_ptr;         // linked work: grabber, look-at target of Rot_neck_em, or parent enemy
    ULONG* pEnemy_neck;        // look-at target work of Rot_neck
    ULONG* pSa_dat;            // morph (SA) data pointer
    UCHAR Neck_flg;            // neck-rotation mode bits, see NECK_FLG_* below -- this is the same physical slot as PLAYER_WORK.Neck_flg (PLAYER.H), not a separate field
    UCHAR Neck_no;             // neck joint index
    SHORT Ground;              // ground height under this enemy
    SHORT Dest_x;               // destination position, x
    SHORT Dest_z;               // destination position, z
    USHORT Down_cnt;           // only ever cleared; no reader found
    UCHAR At_hit_flg;          // no C code accesses it by name
    UCHAR Set_flg_no;          // G.SaveData.Room_flg number turned on when a scripted move finishes (SPL_SCE.C)
    USHORT Sce_flg;            // sub-player/scripted-event movement flags, see SCE_FLG_* below
    UCHAR Em_set_flg;          // placement's enemy-dead flag number (Em_dead_flg_on)
    UCHAR Model_type;          // model variant type
    USHORT Damage_flg;         // low byte: hit-angle classification, see DAMAGE_FLG_* below; high byte: caller-computed hit_flg payload (not fixed bits)
    UCHAR Damage_no;           // current damage/hit-reaction number
    UCHAR Damage_cnt;          // damage-reaction frame counter
    SHORT Sce_free0;           // scene-event scratch word 0
    SHORT Sce_free1;           // scene-event scratch word 1
    SHORT Sce_free2;           // scene-event scratch word 2
    SHORT Sce_free3;           // scene-event scratch word 3
    SHORT Spl_flg;              // only ever cleared; no reader found
    SHORT Parts0_pos_y;        // 4.12 scale that JOINT.C applies to the motion's root y position
    SCA_DATA* pT_xz;           // no C code accesses it by name
    OBJ_MODEL_WORK* pOn_om;    // object-model this enemy is riding/standing on
    ULONG nOba;                // number of Atd[] boxes used by the Oba collision checks
    UCHAR Attw_timer;          // attack-work timer
    UCHAR Attw_seq_no;         // attack-work sequence number
    SHORT Eff_at_r;             // extra target radius; a quarter is added to a weapon's attack box (PL_WEP.C)
    ULONG L_pl;                 // XZ distance to the player
    ULONG L_spl;                // XZ distance to the sub-player; SPL_AUTO.C ranks the 3 nearest visible live enemies (1-3) in bits 30-31
    SHORT Dir_spl;              // direction to the sub-player
    CHAR Se_type;                // sound type, copied from the placement record's Sound_flg
    UCHAR Area_no;              // no C code accesses it by name
    ULONG Tmp_routine;          // temporary saved routine state
    PARTS_W* pDamage_work;      // +0x200 bow parts that hit this enemy (pl_bow)
    VOID* pTbefore_func;        // callback the GAME.C draw loop runs before Joint_trans2
    VOID* pTafter_func;         // callback the GAME.C draw loop runs after the enemy is drawn
    SHORT Spd_base_x;           // base movement speed, x
    SHORT Spd_base_y;           // base movement speed, y
    SHORT Spd_base_z;           // base movement speed, z
    SHORT Kage_ofs;             // player shadow offset along the facing direction (GAME.C)
    ULONG Free[12];              // enemy-specific scratch area, reinterpreted per EMxx_FREE struct
    UCHAR Stride_pad[4];    // pads to EM_WORK_SIZE (0x248); never read
};

// pointer into Free[], offset 4 bytes in, where this overlay's EMxx_FREE struct actually starts
#define ENEMY_FREE(p) ((ULONG*)((UCHAR*)(p)->Free + 4))

// tagENEMY_WORK.Be_flg bits
#define EM_BE_ENABLED       (1UL << 0)   // master active/alive gate; set alone on spawn, cleared to fully deactivate, tested before processing an enemy slot
#define EM_BE_DYING         (1UL << 1)   // set by death and similar sequences; Oba_ck_em skips a pair if either work has it
#define EM_BE_FALLING       (1UL << 2)   // while set, Oba_ck_hit never pushes this work (as its pEm2); it can still push others
#define EM_BE_HITBOX_OFF    (1UL << 3)   // Sca_ck_em skips the scenery collision check while set
// bits 4-5 (0x10/0x20): no separate use found
#define EM_BE_OBJ_INTERACT  (1UL << 6)   // Oma object-model collision checks return early while set
// bits 7-9 (0x80/0x100/0x200): no separate use found
#define EM_BE_SHADOW_ALT    (1UL << 10)  // hides the shadow: passed to MulKage as (Be_flg & bit) >> 9, and a nonzero Flg clears the drawn bit
#define EM_BE_JOINT_EXTRA   (1UL << 11)  // Joint_trans2 scales the model uniformly by Size while set
#define EM_BE_GRAPPLE_OK    (1UL << 12)  // Oba_ck_em skips a pair when both works have it
#define EM_BE_SND_RELATED   (1UL << 13)  // Snd_se_enem adds 0x10 to the sound number; ESP_R.C also picks another stage sound
#define EM_BE_TERRAIN       (1UL << 14)  // set in SCA.C when its check moves the work in z; cleared by Sca_ck_em (OBA.C)
// bit 15 (0x8000): no use found
// bit 16 (0x10000): only seen set as part of a composite constant
#define EM_BE_SCRIPTED      (1UL << 17)  // set only in SCE_AT.C
#define EM_BE_ONE_SHOT      (1UL << 18)  // Op_PartsSort05/06 skip rebuilding M from Cdir while set
#define EM_BE_DIEDEMO_GRACE (1UL << 19)  // hides the model: Aida_Jh_sort and Jh_sort draw nothing, and Joint_trans2 passes only parts with Be_flg bit 12 or 15 to its drawing routine
#define EM_BE_EM37_STATE    (1UL << 20)  // toggled by EM37.C; Oba_ck_hit also limits the push-out when the pushing work (its pEm1) has it
// bit 21 (0x200000): no use found
// bits 22-23 (0x400000/0x800000): a 2-bit effect-variant selector, not independent flags -- extracted as (Be_flg >> 0x13 & 0x18) to offset into an Esp_call blood/hit-effect base
#define EM_BE_EM29_CLEARED  (1UL << 24)  // with bit 25, Joint_trans2 also passes the translation through pSuper; set and cleared by EM29.C
#define EM_BE_DIE_POSE      (1UL << 25)  // Joint_trans2 and Oba_set_ofs compose the work's rotation with the pSuper matrix
// bits 26-28 (0x4000000/0x8000000/0x10000000): target hit-zone mask, read by PL_WEP.C as (Be_flg >> 0x1A) & 7 and tested against W_at_ck
// bits 29-31: the 3-bit gun joint-target index (Jtg_no), not independent flags -- mirrored in from Status_flg bits 13-15 and consumed as Be_flg >> 0x1D

// tagENEMY_WORK.Type bits (high bits only -- the low 12 bits, 0xFFF, are a per-overlay motion sub-type code whose meaning differs by enemy and is not globally nameable)
#define EM_TYPE_SUB_PLAYER_OWNED (1U << 12)  // set by SPL.C and Spl_Scenario; Root_ck then copies the target to Dest without routing
// bit 13 (0x2000): set by several enemy overlays; SPL_AUTO.C, PLAYER.C and EM10 target searches skip works that have it
#define EM_TYPE_INIT_DONE        (1U << 14)  // set by many enemy overlays during or after init; Root_ck does no routing while set
// bit 15 (0x8000): tested read-only (GAME.C) alongside the enemy's own alive flag; no setter found in Bio2\prog

// Sce_flg bits (tagENEMY_WORK and tagPLAYER_WORK, shared slot -- sub-player/scripted-event movement state, SCE2.C/SPL_SCE.C)
#define SCE_FLG_FOOT_PL0    (1UL << 0)   // triggers Foot_set_pl(pEm, 0, 0) on every Spl_Scenario call
#define SCE_FLG_FOOT_PL1    (1UL << 1)   // triggers Foot_set_pl(pEm, 0, 1) on every Spl_Scenario call
#define SCE_FLG_HOLD_STEP   (1UL << 2)   // holds the current sub-player movement step: blocks the Routine_0 re-arm in Plc_dest, holds Routine_2 at 1 instead of advancing to 2 in Spl_sce_mv00/04, and chains Routine_1 forward in Spl_sce04/05/07/08/09 instead of returning
#define SCE_FLG_DUAL_MOVE   (1UL << 3)   // runs a second Joint_move pass in Spl_sce_mv00/04 when the first pass hasn't reached its target yet
#define SCE_FLG_SKIP_GATE   (1UL << 4)   // paired with SCE_FLG_SKIP_TOGGLE: with both set, Spl_Scenario skips the Routine_1 dispatch for this call
#define SCE_FLG_SKIP_TOGGLE (1UL << 5)   // XORed every Spl_Scenario call; with SCE_FLG_SKIP_GATE also set, this makes the dispatch run only every other call
#define SCE_FLG_NO_HOKAN    (1UL << 6)   // forces Hokan_flg to 0 (no interpolation) instead of 7 at the start of Spl_sce_mv00/04
#define SCE_FLG_JOINT_HI    (1UL << 7)   // becomes bit 16 of the Joint_move flags in Spl_sce_mv00/04, and is the Spd_get R_flg in mv04
#define SCE_FLG_SPD_INIT    (1UL << 8)   // triggers one extra Spd_get call before the loop starts in Spl_sce_mv04

// tagENEMY_WORK.Status_flg bits (shared slot with tagPLAYER_WORK.Status_flg, see above)
#define STATUS_FLG_TAMA_CK   (1U << 0)   // set and cleared by PL_WEP2.C firing code, also set by STATUS.C
#define STATUS_FLG_JUST_HIT  (1U << 1)   // set by PLAYER.C damage routines
// bits 2-10: no use found
#define STATUS_FLG_ROOT_CK   (1U << 11)  // Root_ck sets it when the neck-to-neck line to the player is clear, else clears it
#define STATUS_FLG_NEAR_DEATH (1U << 12) // near-death state on the player path (PLAYER.C)
// bits 13-15 (0xE000, >> 0xD): the 3-bit Jtg_no gun joint-target index, mirrored into ENEMY_WORK.Be_flg bits 29-31;
// pl_mv05_w1_t1/pl_mv_w2 (PL_WEP.C) only ever write it as one of the 3 single-bit states below (never a general 0-7 index)
#define STATUS_FLG_AIM_DOWN  (1U << 13) // 0x2000, Jtg_no 1 -- gun joint-target: aiming down (KEY_AIM_DOWN held)
#define STATUS_FLG_AIM_LEVEL (1U << 14) // 0x4000, Jtg_no 2 -- gun joint-target: level/neutral aim (neither KEY_AIM_UP nor KEY_AIM_DOWN held)
#define STATUS_FLG_AIM_UP    (1U << 15) // 0x8000, Jtg_no 4 -- gun joint-target: aiming up (KEY_AIM_UP held)

// tagENEMY_WORK.Neck_flg bits (shared slot with tagPLAYER_WORK.Neck_flg, see above), consumed by
// Rot_neck/Rot_neck_em/Rot_neck_em_n/Op_PartsSort05 (EM_SUB.C)
#define NECK_FLG_DISABLE         (1UL << 0)  // master disable: skip neck rotation processing entirely
#define NECK_FLG_LOCK_BODY_YAW   (1UL << 1)  // lock yaw to the body's facing direction, overriding the look-at target
#define NECK_FLG_CUSTOM_TARGET   (1UL << 2)  // aim at the explicit Neck_point_x/y/z point instead of the linked enemy's position (a 0x8000 sentinel in Neck_point_y aims at the neck of G.pEnemy[Neck_point_x]; index 0x15 selects the work's own neck)
#define NECK_FLG_FIXED_ANGLE     (1UL << 3)  // use a fixed yaw/pitch taken directly from Neck_point_y/z, bypassing the look-at calc (vx forced to 0)
#define NECK_FLG_FREEZE_PITCH    (1UL << 4)  // freeze pitch (vz) at the joint's current Cdir_z
#define NECK_FLG_PITCH_TURN_AWAY (1UL << 5)  // nodding pitch animation: Neck_point_x counts swings, Neck_point_y is the goal, Neck_point_z nonzero once started; ends as (NECK_FLG_LOCK_BODY_YAW|NECK_FLG_FREEZE_PITCH)
#define NECK_FLG_YAW_TURN_AWAY   (1UL << 6)  // side-to-side yaw animation using Neck_point_x/y/z the same way; ends as (NECK_FLG_LOCK_BODY_YAW|NECK_FLG_FREEZE_PITCH)
#define NECK_FLG_SCE_SPEED       (1UL << 7)  // use the Sce_add_dir_y/z turn steps instead of the normal ones; also suppresses Rot_neck's default self-target override

// tagENEMY_WORK.Damage_flg bits (shared slot with tagPLAYER_WORK.Damage_flg, see PLAYER.H), low byte --
// the high byte (0xFF00) is a caller-computed, per-hit hit_flg payload ORed in fresh at each attack check
// (Attack_r_ck1 etc., PL_WEP.C/PL_WEP2.C/EM10.C/...), not a set of fixed bits; low-byte bits below are
// classified by the attack-to-target angle (ang_dif) right after a hit lands and consumed the same frame
// (knockback direction/speed pick, death scream+gore effect part select) before the next low-byte clear
#define DAMAGE_FLG_HIT_FRONT (1UL << 5)  // 0x20, |ang_dif| < 0x400 (front ~180 deg arc): hit landed roughly in front of the target; selects the knockback Spd_x entry/turn direction in several Em*_dm0x reactions
#define DAMAGE_FLG_HIT_LEFT  (1UL << 6)  // 0x40, ang_dif in [0xA00,0xE00) i.e. ~225-315 deg: hit landed on the target's left side; with HIT_RIGHT, picks the left pSin_parts_ptr body part for the low-life death scream/gore effect (EM10_Damage etc.)
#define DAMAGE_FLG_HIT_RIGHT (1UL << 7)  // 0x80, ang_dif in [0x200,0x600) i.e. ~45-135 deg: hit landed on the target's right side; with HIT_LEFT, picks the right pSin_parts_ptr body part for the same death scream/gore effect
// Damage_flg &= 0xFF00 clears just the three fixed bits above (keeps the high-byte hit_flg payload) before
// the next angle re-classification; seen at every PL_WEP.C/PL_WEP2.C re-entry into the target-hit scan
#define DAMAGE_FLG_FIXED_CLEAR_MASK 0xFF00U  // clears HIT_FRONT/HIT_LEFT/HIT_RIGHT, keeps the high-byte hit_flg payload

// tagENEMY_WORK.Sca_info -- bit 0 is a real flag; the rest is NOT an independent bitmask
#define SCA_INFO_HIT  (1UL << 0)  // currently colliding with terrain/SCA; the whole field is a direct copy of Sca_ck_hit's return value, so this bit mirrors that function's own hit/no-hit result
// the high 16 bits are Sca_ck_hit's own packed return structure, reused as-is (not independently
// nameable from this field's call sites alone -- see Sca_ck_hit's own return-value packing, e.g.
// its high word's bit 4, which PLAYER.C tests through a (USHORT*)&Sca_info cast, element [1])

struct tagEM20_FREE
{
    UCHAR Area_keep;    // held room-area number for this zombie's wander target
    UCHAR Jump_flg;     // jump/lunge-attack in-progress flag
    SHORT Stress;       // stress level; past 450 forces Spin_flg
    UCHAR Spin_flg;     // requests Routine_2 = 2, then cleared
    UCHAR Fix_cnt;      // frames remaining fixed on the current destination
    UCHAR Hit_type;     // attack hit-check result: 0 no hit yet, else 1 or 2 by hit kind
    UCHAR Blood;        // number of blood effects Set_blood may still spawn
    UCHAR Em_next;      // one-shot latch used by several states
    UCHAR Kage_routine; // shadow-draw routine selector
    UCHAR Bang_ok;      // tested with Jump_flg in a damage check
    UCHAR Combo_flg;    // combo-reaction counter/flags; bit 7 blocks another combo
    SHORT Dash_turn;    // turn-rate limit while dashing
    UCHAR Kill_ok;      // no access found in EM20.C
    UCHAR Target_pl;    // 0 = target G.Player, nonzero = target the sub-player
    SHORT Yori_fx;      // "approach" target offset, x
    SHORT Yori_fz;      // "approach" target offset, z
    UCHAR No_hit;       // while nonzero Atck_hit_ck reports no hit
    UCHAR House_flg;    // set by spawn types 7 and 8; blocks the combo reaction
    UCHAR Outside;      // set by spawn type 9
    UCHAR No_atck;      // attack-cooldown counter
    UCHAR Stay;         // consecutive updates with XZ unchanged or At_em_no set (pushed by another work)
    UCHAR No_voice;     // voice/scream-cooldown counter
    UCHAR No_fire;      // fire/burn-immunity counter
};

struct tagEM20_BLOOD_TBL
{
    UCHAR Id;       // effect id for Esp_call; bit 0x80 spawns on the part matrix instead of at its world position
    UCHAR Type;     // blood-effect sub-type for Esp_call
    USHORT Dir;     // random direction-spread range around the target's facing
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagEM21F
{
    UCHAR Tmp;              // general-purpose scratch value, per motion state
    UCHAR Cnt;              // general-purpose work counter
    UCHAR Cnt2;             // general-purpose work counter 2
    UCHAR Cnt3;             // general-purpose work counter 3
    UCHAR Na_cnt;           // while nonzero, counts down and Em21_attack_ck starts no attack; set to 30 on fleeing
    UCHAR Sca_cnt;          // counts updates spent in SCA contact (Sca_info bit 0); cleared otherwise and by some moves
    UCHAR Obj_cnt;          // counts updates spent with At_em_no == 0; cleared otherwise
    UCHAR Idly_flg;         // idle wander target area
    UCHAR Idly_cnt;         // idle wander frame counter
    SCHAR Pl_dead_cnt; // countdown started at 120 by EM21_FLG_PLAYER_KILLED, decremented while the player's life is negative
    USHORT Dummy1;          // alignment pad
    SHORT Tmp_0;            // general-purpose scratch word 0
    SHORT Tmp_1;            // general-purpose scratch word 1
    SHORT Tmp_2;            // general-purpose scratch word 2
    USHORT Flg;             // motion-state bit flags, see EM21_FLG_* below
    ULONG Padd1;            // unused padding
    ULONG Padd2;            // unused padding
    ULONG Padd3;            // unused padding
    ULONG Padd4;            // unused padding
};

// EM21F.Flg bits (EM21.C)
#define EM21_FLG_TIMED_WAKE     0x0001  // latched once this crow has taken flight (takeoff/glide launch, or spawned already airborne); Em21_br_wait_i then also wakes it on the Timer0 countdown instead of only proximity/room triggers
#define EM21_FLG_SIGHT_CLEAR    0x0002  // EM_MAIN: the line to the player is unobstructed (Sca_ck_line); gates starting and continuing the crash/peck dive
#define EM21_FLG_GRABBED_PLAYER 0x0004  // the peck attack has grabbed the player; drives the damage loop in Em21_mv_peck_i and blocks this crow from being told to flee or hold off
#define EM21_FLG_NOTIFIED       0x0008  // set with EM21_FLG_GROUP_HOLD on every other crow when this one's peck grab lands; not otherwise tested in EM21.C
#define EM21_FLG_FLEE           0x0010  // tells this crow to break off its attack routine and return to perched wait (Em21_run_away_ck); set on every other crow once this one's peck attack finishes
#define EM21_FLG_SCE_MUTE       0x0020  // suppresses the random idle caw sound (Em21_mv_wait_i case 10) during the first phase of the scripted perched wait (Em21_sce_wait)
#define EM21_FLG_GROUP_HOLD     0x0040  // set on every other crow when this one grabs the player; blocks them from closing in on the player in Em21_Move until cleared
#define EM21_FLG_PLAYER_KILLED  0x0080  // set on every other crow when this one's peck attack kills the player; Em21_lock_off_ck consumes it to start their own Pl_dead_cnt countdown

struct tagBLOOD_DATA
{
    SHORT Pos_x;       // blood-point local position offset, x
    SHORT Pos_y;       // blood-point local position offset, y
    SHORT Pos_z;       // blood-point local position offset, z
    SHORT Parts_no;    // body-part/joint index this blood point is drawn against
};

struct tagWEP_BLOOD
{
    UCHAR Num;      // number of blood hit points to spawn (Blood_move)
    UCHAR Ofs_f;    // first blood-point row used when Blood_move's Front_flg is 0
    UCHAR Ofs_b;    // first blood-point row used when Front_flg is nonzero
    UCHAR Range;    // number of rows to pick from at random (power of two)
    UCHAR Id;       // blood-effect id for Esp_call
    UCHAR Type;     // blood-effect sub-type for Esp_call
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagDM_ESP2
{
    SHORT X;            // effect local position offset, x
    SHORT Y;            // effect local position offset, y
    SHORT Z;            // effect local position offset, z
    SHORT Dir_y;        // direction offset added to the enemy's Cdir_y
    USHORT Parts;       // body-part/joint index this effect is drawn against
    USHORT Next_flg;    // &1 continue to next table entry this step, &2 skip drawing this entry
};

struct tagEM22_FREE
{
    UCHAR Wall_dir_new;     // wall-collision direction found this frame
    UCHAR Sence_lv;         // sense/alert level used by the search routine
    UCHAR Tongue_Rno;       // tongue-attack routine step
    UCHAR Kage_Rno;         // shadow-draw routine selector
    USHORT Kage_x;          // shadow base half-width x (low half of Kage_work_set's Half word)
    USHORT Kage_z;          // shadow base half-width z (high half of Kage_work_set's Half word)
    SCA_DATA* pSca_dat;     // SCA wall/floor data this enemy is colliding against
    SCA_DATA* pDest_wall;   // SCA data for the destination wall
    ENEMY_WORK* pTarget;    // target enemy/player this enemy is tracking
    USHORT Attribute;       // behavior bit flags, see EM22_ATTR_* below
    UCHAR At_cnt;           // attack-cooldown counter
    UCHAR Wep_no;           // current weapon-hit-zone number (Wep_blood_tbl index)
    UCHAR Wall_at;          // turn step applied while backing away from a wall
    UCHAR Wep_bak;          // no access found in EM22.C or EM22_SUB.C
    UCHAR Gun_area;         // current "gun area" distance state
    UCHAR Dm_eff_rtn;       // damage-effect routine step
    SHORT Dest_x;            // wall-target destination position, x
    SHORT Dest_y;            // wall-target destination position, y
    SHORT Dest_z;            // wall-target destination position, z
    SHORT Sca_ofs;           // SCA probe offset along x used for wall checks
    VOID* Dm_eff_func;       // damage-effect callback, called each update while non-null
    UCHAR Tongue_cnt;       // tongue-attack counter: start delay frames, then index of the tongue segment being extended
    SCHAR Spd_x_add;         // signed per-frame increment added to Spd_x during the leap
    SHORT Spd_y_add;         // per-frame increment added to Spd_y during the leap (gravity)
    SHORT Ground_y;          // Pos_y saved when the leap starts; floor height landed back on
};

#define EM22_ATTR_DM_RECOVER       0x0001  // Em22_damage_after_ck/Em22_dm_no: latches across a nested Em22_mv dispatch so Em22_mv0f's attack-decision switch steers back into the tongue-attack branch instead of rolling a fresh random choice; cleared at Em22_mv0f's exit label and right after the nested dispatch call. While set, Em22_search_lv0/lv1 (past their early exits) return the player
#define EM22_ATTR_MOVING           0x0002  // a chase/approach Move_no is currently playing; Em22_mv08/Em22_mv09 test it to skip the Mot_play2 blend transition on re-entry, and Em22_mv0a clears it once the pounce-jump windup replaces the chase motion
#define EM22_ATTR_MUTE_SEQ_SOUND   0x0004  // Em22_mv12: scripted-event ("Sce_free0") pose; disables EM_MAIN's per-frame Em_seq_sound call while set
#define EM22_ATTR_WALL_XZ_DONE     0x0010  // Wall_turning skips the XZ approach while set; set on reaching Dest_x/Dest_z, on reaching Dest_y, or by Wall_turn_init
#define EM22_ATTR_WALL_Y_DONE      0x0020  // Wall_turning skips the Y approach while set; only Wall_turn_init sets it (reaching Dest_y sets WALL_XZ_DONE instead)
#define EM22_ATTR_WALL_CLIMB_UP    0x0040  // Em22_mv01: set with CLIMB_DOWN at the first wall turn and cleared when that turn ends; Em22_damage_ck picks Damage_no 0 and Em22_die_ck Damage_no 3 while set
#define EM22_ATTR_WALL_CLIMB_DOWN  0x0080  // Em22_mv01: set with CLIMB_UP, cleared when the second wall turn ends; for a work on a wall or above ground, Em22_damage_ck picks Damage_no 5 and Em22_die_ck Damage_no 4
#define EM22_ATTR_SKIP_SCA_CK      0x0100  // Em22_mv07: snapped onto the wall surface by Sca_get_pos; skips EM_MAIN's Sca_ck_em collision check for one frame, restoring Sca_old_x/z instead
#define EM22_ATTR_JUMP_FALL        0x0200  // Em22_mv0a: airborne during the pounce-jump drop; Em22_damage_ck/Em22_die_ck pick the mid-air damage reaction (Damage_no 7) and death reaction (Damage_no 5) while set

struct tagEM23_FREE
{
    USHORT Attribute;      // behavior bit flags, see EM23_ATTR_* below
    UCHAR Turn_cnt;        // scripted-turn step counter
    UCHAR Blood_rtn;       // no access found in EM23.C
    SHORT Def_x;           // scripted destination offset, x
    SHORT Def_z;           // scripted destination offset, z
    ULONG Rno_bak;         // last update's Routine_0..3 word; Mot_play_init compares it to force a motion restart
    CHAR Mouse_rtn;       // mouth-motion routine step
    CHAR Turn_flg;         // turn-in-progress flag
    UCHAR Gget_rtn;        // scripted-event ("get") routine step
    UCHAR Earthquake_ctr;  // Earthquake_move step, 0 = idle
    SHORT Mouse_ctr;       // mouth joint rotation offset
    SHORT Neck_ctr;        // neck joint rotation offset
    UCHAR Stumble_cnt;     // stumble/stagger frame counter
    UCHAR Head_rtn;        // head-motion routine step
    UCHAR Dm_timer;        // countdown; while nonzero the random damage reaction (Damage_no 4) is skipped
    UCHAR Dm_flg;          // only cleared at init in EM23.C
    UCHAR Dm_rtn_type;     // damage-reaction routine type
    UCHAR Dm_eff_rtn;      // damage-effect routine step
    UCHAR Roar_cnt;        // countdown started by a motion sequence flag
    UCHAR Rensha_cnt;      // rapid-hit ("rensha") window; a hit inside it reuses the previous blood table row
    VOID* Dm_eff_func;     // damage-effect callback, called each update while non-null
    UCHAR Bite_wait_cnt;     // frames remaining before the enemy may chase or bite again
};

// tagEM23_FREE.Attribute bits
#define EM23_ATTR_CINE        0x02  // busy/scripted-sequence lock, set whenever the enemy enters a cutscene or grabs the player; skips the grab/stumble check while set
#define EM23_ATTR_NECK_TRACK  0x04  // enables head/neck tracking of the player during normal movement; disabled during cutscenes
#define EM23_ATTR_ESCAPE_SET  0x08  // set once during the scripted escape/grab sequence; no read site found in this file
#define EM23_ATTR_LAST_FORM   0x10  // reached the scripted final-turn/last-form point; combined with camera cut 8 to pick the special low-life death animation
#define EM23_ATTR_LOW_LIFE    0x20  // critically low life; halves bite damage dealt and alters the aggro-distance check
#define EM23_ATTR_CAM_SWAP    0x40  // remembers whether the cutscene camera was swapped, so it can be restored

struct tagEM23_ESP
{
    SHORT X;        // effect local position offset, x (matches DM_ESP family)
    SHORT Y;        // effect local position offset, y
    SHORT Z;        // effect local position offset, z
    SHORT Dir_y;    // direction offset added to the enemy's Cdir_y
    ULONG Parts;    // body-part/joint index this effect is drawn against
};

// not referenced by any C code
struct tagEM23_WEP_ESP
{
    UCHAR Id;       // same leading fields as tagWEP_BLOOD
    UCHAR Type;     // effect sub-type
    USHORT Zoom;    // effect scale
};

struct tagEM25_FREE
{
    SHORT at_cnt;        // attack-cooldown counter
    SHORT Flip;          // left/right mirror-turn amount added to Cdir_y
    SHORT sch_flg;       // tested by EM25.C but never written there; while nonzero sc_timer counts
    SHORT sc_timer;      // counts while sch_flg is set; otherwise cleared and the Rno*_bak copies refreshed
    UCHAR Foot_flg;      // per-foot "already played step sound" bit flags
    UCHAR Foot_cnt;      // starts at 8; each new foot effect takes one while it is 3 or more
    UCHAR Place;         // current place/motion state index (Em25_move_tbl)
    UCHAR Jump_flg;      // jump-in-progress flag
    UCHAR Die_weak;       // "weak death" (non-redie) flag
    UCHAR Kage_routine;  // shadow-draw routine selector
    SHORT Sc_dir;        // scripted-turn target direction
    SCA_DATA* pWall;     // SCA wall data this enemy is locked against
    LONG Down_point;     // Y position to settle at when going down/underwater
    UCHAR Wall_pos;      // wall-lock position index
    UCHAR Em_next;       // next motion routine to switch to
    UCHAR Nowall_cnt;     // frames since no wall was found nearby
    UCHAR Rno1_bak;      // saved Routine_1
    UCHAR Rno2_bak;      // saved Routine_2
    UCHAR Rno3_bak;      // saved Routine_3
    UCHAR Cont_flg;      // set by wall moves; damage handlers then resume the routine saved in Rno*_bak
    UCHAR Target_pl;     // 0 = target G.Player, nonzero = target the sub-player
    UCHAR Foot_se;       // footstep sound-effect id
    UCHAR No_redie;      // suppresses the weak-death reaction when set
    SCHAR Hitline; // hit-reaction side: negative = back hit, 0/positive = front hit
    UCHAR Spark_cnt;     // spark-effect frame counter
    UCHAR Dmg_type;      // damage-reaction type, copied from Routine_1
    UCHAR No_fire;       // fire/burn-immunity counter
    UCHAR Water_rno;     // underwater death/sink routine step
    UCHAR Water_flt;         // floating-on-water flag, set once the corpse has gone down in water
    ENEMY_WORK* pPartner;    // another Em25 found in the room at init, or 0 if none
    SHORT Float_ofs;         // accumulated bob offset added to Water + 70 while floating
};

struct tagEM25_BLOOD_TBL
{
    UCHAR Id;       // effect id for Esp_call; bit 0x80 spawns on the part matrix instead of at its world position
    UCHAR Type;     // blood-effect sub-type for Esp_call
    USHORT Dir;     // not read by EM25_S0.C
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagEM26_FREE
{
    PLAYER_WORK* pTarget_pl;    // target (G.Player or sub-player) this enemy is chasing
    SHORT No_catch_cnt;         // frames remaining before another catch attempt is allowed
    SCHAR kasakasarot;   // side-to-side "scuttle" turn step, sign flips each frame
    SCHAR Catch_dir;     // no access found in EM26.C
    UCHAR First_catch;         // no access found in EM26.C
    UCHAR Atck_flg;            // set once the current attack has hit; blocks a second hit
    UCHAR Jump_flg;            // jump/lunge-in-progress flag
    SCHAR Chase_rot;     // turn-rate limit while chasing
};

struct tagEM26_BLOOD_TBL
{
    UCHAR Id;       // blood-effect id for Esp_call
    UCHAR Type;     // blood-effect sub-type for Esp_call
    USHORT Dir;     // fixed offset added to the target's Cdir_y
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

// not referenced by any C code
struct tagEM26_CATCH_TBL
{
    USHORT Id;    // catch-pose/part id
    SHORT fx;     // catch-hold position offset, x
    SHORT fy;     // catch-hold position offset, y
    SHORT fz;     // catch-hold position offset, z
};

struct tagEM27_FREE
{
    SHORT Drf_0;        // Cdir_y delay line output, used as the drift heading; takes Drf_1
    SHORT Drf_1;        // delay line, takes Drf_2
    SHORT Drf_2;        // delay line, takes Drf_3
    SHORT Drf_3;        // ends each shift holding Drf_6
    SHORT Drf_4;        // the shift assigns it to Drf_3 and straight back, so its value never changes
    SHORT Drf_5;        // not touched by the shift
    SHORT Drf_6;        // delay line, takes Drf_7
    SHORT Drf_7;        // delay line input, takes the current Cdir_y
    SHORT Dir_h;        // direction from the player to this enemy, relative to the player's facing, then adjusted
    SHORT Hajiki;       // grab countdown, reduced by 16 times Em27_gacha_ch; below 0 breaks the grab
    USHORT Etc_flg;     // misc motion bit flags, see EM27_EF_* below
};

// EM27_FREE.Etc_flg bits (EM27.C)
#define EM27_EF_FATAL        0x0001  // Em27_mv04: Life dropped below 0 during the grab attack; forces the harder release toss and the death-landing routine (0x103) instead of the normal recovery (0x101)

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

struct tagEM28_P_FREE
{
    UCHAR R0;     // per-part routine-step counter (PARTS_W Free area)
};

struct tagEM29_FREE
{
    SHORT R;               // orbit angle around the perch point
    SHORT Spd_r;           // orbit angular speed
    SHORT Dest_dir;        // destination flight direction
    USHORT Attribute;      // behavior bit flags, see EM29_ATTR_* below
    SHORT Dest_x;          // hold-target destination position, x
    SHORT Dest_y;          // hold-target destination position, y
    SHORT Dest_z;          // hold-target destination position, z
    UCHAR Target_no;       // index into Hold_tbl for the current hold point
    UCHAR Foot_die_flg;    // "killed by foot" death flag
    UCHAR Spark_timer;     // spark-effect frame timer
};

// EM29_FREE.Attribute bits (EM29.C)
#define EM29_ATTR_GRAB_ACTIVE  0x0001  // Em29_fly: approaching/holding a grab target; cleared on abort (in Em29_fly) or on landing from a dropped grab (Em29_fall)
#define EM29_ATTR_GRAB_HIT     0x0002  // Em29_fly: set on getting within 200 of the hold point; homing is skipped while set, and the outer radius check aborts and clears it
#define EM29_ATTR_FOOT_KILLED  0x0004  // EM_MAIN: killed by the player's foot stomp; Em29_die_ck selects the alternate death reaction
#define EM29_ATTR_FLYING       0x0008  // Em29_taiki/run/fly: set while idling/running/flying freely; gates the EM_MAIN position clamp and foot-stomp check; cleared once a grab lands

struct tagHOLD_TBL
{
    USHORT Parts_no;    // player body-part index this hold point attaches to
    SHORT Pos_x;         // hold local position offset, x
    SHORT Pos_y;         // hold local position offset, y
    SHORT Pos_z;         // hold local position offset, z
    SHORT Dir_x;         // hold local rotation, x
    SHORT Dir_y;         // hold local rotation, y
    SHORT Dir_z;         // hold local rotation, z
};

struct tagEM2A_FREE
{
    ULONG Rno_bak;          // last update's Routine_0..3 word; Mot_play_init compares it to force a motion restart
    SHORT Pold_x;           // previous-frame position used for pushback, x
    SHORT Pold_z;           // previous-frame position used for pushback, z
    VOID* Dm_eff_func;      // damage-effect callback, called each update while non-null
    USHORT Attribute;       // behavior bit flags, see EM2A_ATTR_* below
    USHORT Old_dis;         // distance moved since the last frame
    UCHAR Dm_eff_rtn;       // damage-effect routine step
    UCHAR Dm_wep;           // weapon type that caused the current damage, from Routine_1
    UCHAR LRpunch_wait;     // left/right punch attack cooldown
    UCHAR Cfpunch_wait;     // charge/front punch attack cooldown
    UCHAR Att_w_wait;        // frames before Em2a_att_w may be entered again
    UCHAR Att_c_wait;        // frames before Em2a_att_c may be entered again
    UCHAR Damage_no;        // no access found; the overlay uses ENEMY_WORK.Damage_no
    UCHAR Damage_old;       // saves ENEMY_WORK.Damage_no across a damage-effect step
    DM_ESP2* pEsp2;         // current entry in Spark_tbl for Dm_eff_spark
    ULONG Buf0;             // S_rnd seed state, word 0
    ULONG Buf1;             // S_rnd seed state, word 1
};

// EM2A_FREE.Attribute bits (EM2A.C). Only these two are tested on their own; the others are written
// by the 0x06/0x4B/0x1A type composites in Em2a_Init, or (bit 0x20, Em2a_brain) never tested
#define EM2A_ATTR_VARIANT2      0x0040  // Em2a_Init: tags a case-2 (Type&0x300==0x200) enemy; Em2a_brain then clears bit 0x20 instead of setting it half the time when queuing the close-range punch
#define EM2A_ATTR_SND_SUPPRESS  0x0080  // Em12a: when set, skips the per-frame Em_seq_sound call; no setter found

struct tagDM_ESP
{
    SHORT X;        // effect local position offset, x
    SHORT Y;        // effect local position offset, y
    SHORT Z;        // effect local position offset, z
    SHORT Dir_y;    // direction offset added to the enemy's Cdir_y
    ULONG Parts;    // body-part/joint index this effect is drawn against
};

// not referenced by any C code
struct tagDM_ESP3
{
    UCHAR Id;           // effect id
    UCHAR Type;         // effect sub-type
    UCHAR Parts;        // part index
    UCHAR Next_flg;     // name matches DM_ESP2.Next_flg
    SHORT X;            // offset x
    SHORT Y;            // offset y
    SHORT Z;            // offset z
    SHORT Dir_y;        // direction offset
};

// not referenced by any C code
struct tagDM_WEP_ESP
{
    UCHAR Id;       // same leading fields as tagWEP_BLOOD
    UCHAR Type;     // effect sub-type
    USHORT Zoom;    // effect scale
};

struct tagEM2B_FREE
{
    ULONG Rno_bak;          // last update's Routine_0..3 word; Mot_play_init compares it to force a motion restart
    USHORT Attribute;       // behavior bit flags, see EM2B_ATTR_* below
    SCHAR Breast_Rno; // chest-attack routine step
    SCHAR Dm_wep;     // weapon type that caused the current damage, from Routine_1
    VOID* Dm_eff_func;      // damage-effect callback, called each update while non-null
    VOID* At_eff_func;      // attack-effect callback, called while non-null; only ever cleared
    UCHAR Dm_eff_rtn;       // damage-effect routine step
    SCHAR At_eff_rtn; // only cleared at init
    SCHAR At_wait;    // attack-cooldown timer
    SCHAR Old_dir;    // previous-frame direction to the player
    SHORT Pold_x;           // previous arm/limb position used for pushback, x
    SHORT Pold_z;           // previous arm/limb position used for pushback, z
    SHORT Bak_x;            // backed-up position, x
    SHORT Bak_z;            // backed-up position, z
    USHORT Escape_cnt;      // frames since the last successful hit/escape
    UCHAR Fire_light_flg;    // while nonzero Em2b_fire_light_set is called each update
};

// tagEM2B_FREE.Attribute bits
#define EM2B_ATTR_DASH     0x01  // dash attack in progress; suppresses the normal hit-reaction/pain-animation roll while set
#define EM2B_ATTR_AIM_CK   0x02  // gates the aimed-shot interrupt check; set at spawn and never cleared, so the gate is always open
#define EM2B_ATTR_DEAD     0x04  // death sequence has begun; stops the chest/"breast" appendage idle animation
#define EM2B_ATTR_HOLD     0x08  // player has been fatally grabbed; switches to pulling the dying player in for the kill animation instead of applying more incremental damage

struct tagPARTS_FLY
{
    USHORT Parts_no;    // body-part index of the flying/detached part
    SHORT Dir_y;        // flight direction offset added to the enemy's Cdir_y
    SHORT Spd;          // horizontal flight speed
    SHORT Add;          // per-frame acceleration added to Spd
    SHORT Spd_y;        // vertical (fall/bounce) speed
    SHORT Timer;        // frames since launch, drives the gravity/bounce curve
    SHORT Cdirspd;      // part spin speed (Cdir_z)
    SHORT Cdiradd;      // per-frame acceleration added to Cdirspd (bounce direction)
    SHORT Cflg;         // which half-turn the spin is currently in
    SHORT Smoke_flg;    // smoke-trail effect enable flag
};

struct tagEM2d_FREE
{
    SHORT Dir_y;        // saved spawn/base facing direction
    LONG Pos_x;         // saved spawn/base position, x
    LONG Pos_z;         // saved spawn/base position, z
    SHORT Se_first;     // "first sound already played" flag
};

struct tagEM2F_FREE
{
    UCHAR Hand_no;      // this hand/vine's slot index
    UCHAR Att;          // attribute bits from Hand_tbl, matched against the parent's Req_att
    SHORT Set_fx;       // attach offset from the parent's part, x (from Hand_tbl)
    SHORT Set_fy;       // attach offset from the parent's part, y
    SHORT Set_fz;       // attach offset from the parent's part, z
    SHORT Set_dir;      // computed target direction this frame
    UCHAR No_atck;      // attack-cooldown counter
    UCHAR Act_type;     // action type; spawned as 1 on one randomly picked hand, else 0
    SHORT Base_dir;     // base rest direction for this hand
    SHORT Set_dirz;     // computed target pitch/elevation this frame
    UCHAR On_flg;       // only cleared at init
    UCHAR Hit_flg;       // attack-hit-already-checked flag for the current swing
    UCHAR Col_flg;      // collision-with-target flag
    UCHAR Sick_flg;     // poison/sick-attack flag
    UCHAR Set60A;       // initial-aim-set flag
    UCHAR Rno2_stk;     // saved Routine_2
    UCHAR Rno3_stk;     // saved Routine_3
    UCHAR Em_keep;      // attack repeats left: set to 2, zeroed after a hit, else counted down per attack
};

struct tagEM2E_FREE
{
    UCHAR Target_pl;        // 0 = target G.Player, nonzero = target the sub-player
    UCHAR Twins_flg;        // nonzero while a linked twin plant (pTg_em) is still alive
    UCHAR Nomove_flg;       // suppresses normal movement while an attack is playing
    UCHAR Atck_type;        // no access found in EM2E.C or EM2F.C
    UCHAR Flower_flg;       // flower bloom draw-active flag
    UCHAR Dmg_point;        // damage amount dealt by the current attack
    SHORT Flower_rate;      // flower bloom amount, 0..0x100
    UCHAR No_atck;          // attack-cooldown counter
    UCHAR No_catch;         // catch-attack-cooldown counter
    UCHAR No_poison;        // poison-attack-cooldown counter
    UCHAR Stick_cnt;        // frames remaining stuck/rooted after an attack
    UCHAR Em_next;          // scratch: saved Flower_flg, or a poison effect number
    UCHAR Hand_req;         // requested hand-attack bitmask, sent to the EM2F hands
    UCHAR Hand_rest;        // per-hand "resting" bitmask
    UCHAR Req_att;          // requested attack-type bitmask, matched against each hand's Att
    SHORT Life_half;        // half of Life, cached at spawn
    UCHAR Flower_r0;        // flower-growth routine step (move_flower_tbl index)
    UCHAR Flower_r1;        // flower-growth-complete flag
    UCHAR Flower_free;      // per-frame flower growth/shrink increment
    UCHAR Stay;             // frames spent stationary
    UCHAR Rno1_stk;         // saved Routine_1
    UCHAR Rno2_stk;         // saved Routine_2
    UCHAR Rno3_stk;         // saved Routine_3
    UCHAR Rev_flg;          // left/right orientation flip flag
    UCHAR No_rev;           // frames remaining before the orientation can flip again
    UCHAR Kage_routine;     // shadow-draw routine selector
    ENEMY_WORK* pTg_em;     // linked twin plant's ENEMY_WORK
    USHORT Die_cnt;         // death-sequence counter; &0x8000 marks the plant as dying
    UCHAR No_atck2[2];      // per-hand attack-cooldown counters
    UCHAR Biri_cnt;         // electric-shock reaction counter
    UCHAR Sick_flg;         // poison-attack-selected flag
    UCHAR Poison_type;      // poison-attack sub-type
    UCHAR No_fire;          // fire/burn-immunity counter
    UCHAR Catch_cnt;        // bit 7 set while the player is held, low 7 bits = bites remaining
};

struct tagEM2E_BLOOD_TBL
{
    UCHAR Id;       // effect id for Esp_call; bit 0x80 spawns on the part matrix instead of at its world position
    UCHAR Type;     // blood-effect sub-type base for Esp_call (added to Pal)
    USHORT Pal;     // palette offset added to Type for Esp_call
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagEM2E_HITSIZE
{
    USHORT No;    // body-part/joint index to hit-check (Arm_ck_main)
    SHORT R;      // hit-check radius for that part
};

struct tagEM2E_HAND
{
    UCHAR No;    // spawned hand's Type is No + 1
    UCHAR Att;   // copied to the hand's EM2F_FREE.Att
    SHORT Fx;    // copied to the hand's Set_fx
    SHORT Fy;    // copied to the hand's Set_fy
    SHORT Fz;    // copied to the hand's Set_fz
};

struct tagEM2F_BLOOD_TBL
{
    UCHAR Id;       // blood-effect id for Esp_call, spawned on the part matrix
    UCHAR Type;     // blood-effect sub-type for Esp_call
    USHORT Dir;     // not read by EM2F.C
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagEM30_FREE
{
    UCHAR Dm_timer0;        // damage-reaction step timer
    UCHAR Dm_cnt;           // damage-reaction hit counter
    UCHAR At_timer;         // attack-cooldown timer
    UCHAR Nige;             // flee-destination index (Em30_dest/Em30_dest303)
    USHORT Etc_flg;         // misc motion bit flags, see EM30_EF_* below
    SCHAR Iki_timer;  // breathing-animation step index
    CHAR Me_timer1;         // core "me" sub-motion repeat counter
    UCHAR Me_r_0;           // core "me" sub-motion dispatch index (Em30_core_me_sa_tbl)
    UCHAR Me_r_1;           // core "me" sub-motion state step
    SHORT Me_timer0;        // core "me" sub-motion SA-offset step value
    UCHAR K_timer;          // claw-attack sequence timer
    UCHAR K_seq;            // claw-attack sequence table index
    UCHAR K_zan;            // previous mouth-shape row, used to form the texture delta to the next one
    UCHAR Mg_rout0;         // breath/smoke-effect routine step
    SCHAR Mg_timer0;  // breath/smoke-effect step timer
    SHORT Mg_dir;           // breath/smoke-effect direction, toward the player
    UCHAR Fire_c;           // fire/burn-reaction counter
};

// EM30_FREE.Etc_flg bits (EM30.C)
#define EM30_EF_IKARI          0x0001  // Em30_mv01/02/03/04/05: selects the aggressive "ikari" attack animation/voice; forced on every frame by EM30_EF_LOW_LIFE; cleared in Em30_mv02/03/04 once the grab attack lands
#define EM30_EF_DM_HIT         0x0002  // Em30_Damage: hit-flinch active, Dm_cnt counting down via Dm_timer0 in EM_MAIN
#define EM30_EF_LOW_LIFE       0x0004  // Em30_Damage: latches once Life drops below 200; forces EM30_EF_IKARI on every frame in EM_MAIN
#define EM30_EF_NIGE           0x0008  // Em30_mv08: fleeing to the chosen Nige destination (Em30_dest/Em30_dest303), read by EM_MAIN's root check
#define EM30_EF_DIE_FX         0x0010  // Em30_die00: set entering death; gates the one-shot spray/transition block in Em30_Die
#define EM30_EF_ATK07_QUEUE    0x0020  // Em30_mv06: queues an immediate transition into the Routine_1==7 attack from Em30_mv01_br; consumed in Em30_mv02
#define EM30_EF_IKI            0x0040  // Em30_mv09: breathing/idle "iki" animation active; suppresses EM_MAIN's per-frame Em_seq_sound
#define EM30_EF_DM00           0x0080  // Em30_dm00: knockback reaction in progress; Em30_Damage re-enters dm00's tail while set

// view of a PARTS_W Free area; EM30.C defines the PF macro for it but uses neither member
struct tagEM30_PARTS_FREE
{
    UCHAR r0;    // first byte
    UCHAR r1;    // second byte
};

struct tagEM31_FREE
{
    UCHAR Dm_timer0;        // damage-reaction step timer
    UCHAR Dm_cnt;           // damage-reaction hit counter
    UCHAR At_timer;         // attack-cooldown timer
    UCHAR plus_life;        // regeneration tick counter while life is low and life_timer is active
    USHORT Etc_flg;         // misc motion bit flags
    SCHAR Iki_timer;  // breathing-animation step index
    CHAR Me_timer1;         // core "me" sub-motion repeat counter
    UCHAR Me_r_0;           // core "me" sub-motion dispatch index
    UCHAR Me_r_1;           // core "me" sub-motion state step
    SHORT Me_timer0;        // core "me" sub-motion SA-offset step value
    USHORT life_timer;      // frames left during which low-life regeneration is active
    UCHAR Yane_cnt;         // only cleared at init
    UCHAR Yane_no;          // cleared at init and has bit 4 randomly ORed in; no reader found
    UCHAR ikaku_num;        // threat/intimidation-display repeat counter
    UCHAR Mg_rout0;         // breath/smoke-effect routine step
    SCHAR Mg_timer0;  // breath/smoke-effect step timer
    SHORT Mg_dir;           // breath/smoke-effect direction, toward the player
    UCHAR Fire_c;           // fire/burn-reaction counter
};

struct tagEM33_FREE
{
    UCHAR Status;           // current motion-state selector (Move_no table base)
    UCHAR Biri_cnt;         // electric-shock reaction counter
    SHORT Em_keep;          // saved turn amount/attack-arm selector, reused across routine steps
    UCHAR No_atck[2];       // per-arm attack-cooldown counters
    UCHAR Rno1_stk;         // saved Routine_1
    UCHAR Rno2_stk;         // saved Routine_2
    UCHAR Rno3_stk;         // saved Routine_3
    UCHAR Jump_flg;         // jump-in-progress flag
    UCHAR Jump_on;          // no access found in EM33.C
    UCHAR No_fire;          // fire/burn-immunity counter
    UCHAR Turn_on;          // turn-in-progress flag
    UCHAR Stay;             // frames spent stationary
    SHORT Dmg_stk;          // stagger threshold, 40, reduced per hit; 0 or less starts a stagger
    UCHAR Core_rno0;        // exposed-core motion routine step
    UCHAR Core_rno1;        // exposed-core motion sub-state
    UCHAR Core_free;        // core pulse/glow animation counter
    UCHAR No_jump;          // jump-attack-cooldown counter
    UCHAR Heart_rno0;       // heart-pulse animation routine step
    UCHAR Heart_stop;       // heart-pulse animation paused flag
    SHORT Heart_size;       // heart-pulse animation current scale
    SCHAR Turn_keep;  // last scripted-turn direction, compared to detect oscillation
    UCHAR Turn_rev;         // consecutive-same-direction turn counter
    UCHAR Yure_time;        // screen-shake effect duration
    UCHAR Yure_type;        // shake type: sets G.Status_flg bit 0x80000000 >> Yure_type
    UCHAR No_yoro;          // flag: nonzero suppresses the stagger reaction
    UCHAR Padd00;           // alignment pad
    SHORT Spdx_stk;         // saved Spd_x
    SHORT Spdy_stk;         // saved Spd_y
    SHORT Spdz_stk;         // saved Spd_z
    UCHAR Mg_r0;            // breath/smoke-effect routine step
    UCHAR Mg_t0;            // breath/smoke-effect step timer
    SHORT Mg_dir;           // breath/smoke-effect direction, toward the player
};

struct tagEM33_BLOOD_TBL
{
    UCHAR Id;       // effect id for Esp_call; bit 0x80 spawns on the part matrix instead of at its world position
    UCHAR Type;     // blood-effect sub-type base for Esp_call (added to Pal)
    USHORT Pal;     // palette offset added to Type for Esp_call
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagEM34_FREE
{
    SHORT Kabe_dir;          // wall-following target direction (Em34_mv05_dir)
    USHORT Etc_flg;          // misc motion bit flags, see EM34_EF_* below
    UCHAR Dm_timer0;         // damage-reaction step timer
    UCHAR Dm_cnt;            // damage-reaction hit counter
    UCHAR At_timer;          // attack-cooldown timer
    UCHAR Kabe_no;           // wall-following SCA direction index
    UCHAR Mg_rout0;          // breath/smoke-effect routine step
    SCHAR Mg_timer0;   // breath/smoke-effect step timer
    SHORT Mg_dir;            // breath/smoke-effect direction, toward the player
    SHORT Jyu;               // fall-acceleration ramp subtracted from the gravity add
    UCHAR Tj_r;              // jump/trajectory routine selector
    UCHAR Iki;               // breathing-animation step index
    UCHAR Kuchi_r0;          // mouth-motion routine step
    UCHAR Kuchi_r1;          // mouth-motion sub-state
    SHORT Kuchi_t0;          // mouth jaw-open SA-offset step value
    SHORT Kuchi_t1;          // mouth jaw target amount
    CHAR Kuchi_t2;           // mouth-motion wait counter
    SCHAR Kuchi_t3;    // mouth-motion one-shot direction-change flag
    SHORT Kubi_dir_z;        // only cleared at init
    UCHAR J_timer0;          // jump-attack step timer
    UCHAR J_timer1;          // jump-attack secondary step timer
    UCHAR Kuchi_no;          // upper-jaw SA-entry index
    UCHAR Kuchi_no1;         // lower-jaw SA-entry index
    UCHAR Jump_num;          // number of jumps queued
    UCHAR Kin_cnt;           // counts frames with the player near; past 150, with Cu_cnt >= 2, starts routine 0xB01
    USHORT Etc_timer;        // general-purpose motion timer
    UCHAR Cu_cnt;            // attack-choice cooldown counter
    UCHAR Up_cnt;            // times routine 0x501 was chosen; 5 or more can start the jump routine
};

// EM34_FREE.Etc_flg bits (EM34.C)
#define EM34_EF_DM_REACT       0x0001  // EM_MAIN: damage-reaction timer (Dm_timer0/Dm_cnt) is counting down
#define EM34_EF_ATK_HIT        0x0002  // this attack has already landed on the player once; blocks a second hit until the routine restarts
#define EM34_EF_JUMPING        0x0004  // a leap/dive attack is in progress; cleared when the enemy enters the wall/ceiling-dismount routine (Em34_mv06)
#define EM34_EF_WALL_REDIR     0x0008  // the fall has already been redirected into the wall-climb routine (Routine_0 = 0x701); blocks re-triggering it
#define EM34_EF_FALLING        0x0010  // past the jump's apex (Spd_y has turned positive); switches in the falling animation and widens the turn-toward-player rate
#define EM34_EF_ON_LEDGE       0x0020  // landed with Ground == -3600 (a raised ledge); narrows the attack hitbox and changes target/area selection in several routines
#define EM34_EF_WIDE_CK        0x0040  // requests the wider 0x600 Sca_ck_em collision radius for this frame; read once and cleared in EM_MAIN
#define EM34_EF_JUMP_PEND      0x0080  // set when a leap/dive attack launches, cleared by the landing code; while set, Em34_die00 returns to the Tmp_routine attack and runs Em34_Move instead of continuing the death
#define EM34_EF_JUMP_SWAPPED   0x0100  // that Em34_die00 redirect has fired; once this is set and EM34_EF_JUMP_PEND is clear, Em34_Move forces Routine_0 to the death transition
#define EM34_EF_DM_FRAME       0x0200  // set only around the Em34_Move call made from the damage path; lets Em34_mv04 trigger its recoil reaction for the hit just taken
#define EM34_EF_DM_POSE        0x0400  // Em34_dm00's knockback pose is running; gates Em34_Damage_33 from re-dispatching the normal hit reaction while it plays
#define EM34_EF_EYE_FIXED      0x0800  // the death pose has fixed the eye-core targets; disables the random eye-wander destination updates in EM_MAIN
#define EM34_EF_ATK_FULL       0x1000  // the attack hitbox is already full size; disables the gradual Atd width ramp-up in EM_MAIN

struct tagMEDAMA
{
    SCHAR Tate;      // eye position, vertical ("tate")
    SCHAR Yoko;      // eye position, horizontal ("yoko")
    SCHAR Tate_d;    // destination vertical eye position
    SCHAR Yoko_d;    // destination horizontal eye position
    SHORT Tate_mv;         // vertical eye movement speed
    SHORT Yoko_mv;         // horizontal eye movement speed
    SHORT Tate_a;          // vertical eye acceleration direction (-1/0/1)
    SHORT Yoko_a;          // horizontal eye acceleration direction (-1/0/1)
    UCHAR* pMe3;           // eye-texture polygon list for Texture_Move_GT3
    UCHAR* pMe4;           // eye-texture polygon list for Texture_Move_GT4
    UCHAR Parts_no;        // eye body-part index
    CHAR T_max;            // vertical eye position clamp, max
    CHAR T_min;            // vertical eye position clamp, min
    CHAR Y_max;            // horizontal eye position clamp, max
    CHAR Y_min;            // horizontal eye position clamp, min
};

struct tagEM36_FREE
{
    UCHAR R0;               // motion routine-step dispatch index
    UCHAR R1;               // motion routine sub-state
    UCHAR R2;               // motion routine scratch state
    CHAR T1;                // one-shot countdown/flag, accessed signed via EF_T1S
    SHORT T0;               // SA-offset step value, general motion
    SHORT T2;               // SA-offset step value, secondary motion
    CHAR T3;                // decreasing reload value for T1 in one motion; Em37_K_mv03_tbl step index in another
    UCHAR Dm_timer0;        // damage-reaction step timer
    UCHAR Dm_cnt;           // damage-reaction hit counter
    UCHAR Q0_t;             // small-quake request bits: STAT_QUAKE_SMALL is on while nonzero
    UCHAR Q1_t;             // large-quake request bits: STAT_QUAKE_LARGE is on while nonzero
    UCHAR Q_timer;          // quake countdown (Em36_mv_quake)
    USHORT Etc_flg;         // misc motion bit flags
    UCHAR Syoku_flg;        // per-tentacle bit flags; EM37.C sets and clears bit No + 4
    UCHAR Kuchi_at_timer;   // mouth-attack cooldown timer
};

// tagEM37_FREE.etc_flg bits
#define EM37_SIZE_HOLD  0x01    // a move state is driving each part's Size_x directly; EM_MAIN's per-frame resync to the base segment's Size_x is skipped while set
#define EM37_ATK_HIT    0x02    // Em37_ob_at's attack-check test found this tentacle overlapping the player; each move state runs its own reaction (push/vibration, or life damage in some states)
#define EM37_ATK_HIT1   0x04    // set together with EM37_ATK_HIT by Em37_ob_at1 (the previous tentacle's attack-check, stored on this tentacle); consumed independently for a life-damage reaction

struct tagEM37_FREE
{
    UCHAR No;           // this tentacle's slot index (0..6)
    UCHAR Nemoto_no;    // root-attachment mode selector
    SHORT Pos_x;        // x span or target x used to scale Size_x down as the tentacle moves
    SHORT Size_x;       // saved part Size_x that the scaling starts from
    SHORT Px;           // saved base part x position
    SHORT etc_flg;      // misc motion bit flags (EM37_SIZE_HOLD / EM37_ATK_HIT / EM37_ATK_HIT1)
    UCHAR Q_timer;      // quake countdown (Em37_hari_quake)
    UCHAR Part4_state;  // part 4 show/hide step: 0 idle, 1 show, 2 hold, 3 hide
    USHORT Part4_timer; // frames remaining in the part 4 reveal hold
};

struct tagEM38_FREE
{
};

struct tagEM3A_FREE
{
    UCHAR Target_pl;        // 0 = target G.Player, nonzero = target the sub-player
    SCHAR Wing_free;  // wing-flap free-countdown used by the wing routine
    SHORT Fwing_ang;        // front-wing flap angle
    SHORT Bwing_ang;        // back-wing flap angle
    UCHAR Wroutine_0;       // wing-motion routine step (wing_move_tbl index)
    UCHAR Wroutine_1;       // wing-motion sub-state
    UCHAR Jump_flg;         // jump/launch-in-progress flag
    UCHAR Wing_flg;         // &1 wings flying; &0x80 runs the wing_move_tbl routine
    UCHAR Fly_type;         // current flight-pattern selector
    SCHAR Turn_rate;  // turn-rate limit while flying
    UCHAR Rno1_stk;         // saved Routine_1
    UCHAR Rno2_stk;         // saved Routine_2
    UCHAR Rno3_stk;         // saved Routine_3
    UCHAR Dmg_set;          // damage-reaction pending flag
    UCHAR Wall_ok;          // landing-on-wall allowed flag
    UCHAR On_wall;          // currently clinging to a wall flag
    UCHAR Catch_ok;         // catch-attack allowed flag
    UCHAR Atck_ok;          // attack allowed flag
    UCHAR No_catch;         // catch-attack-cooldown counter
    UCHAR Esc_limit;        // escape-attempt limit
    UCHAR Dmg_free;         // no access found in EM3A.C
    SCHAR Burn_cnt;   // wing burn level: starts at 30, lowered by burning, picks the wing colour; 0 = burnt out
    UCHAR Fire_cnt;         // fire/burn-effect frame counter
    UCHAR Kage_routine;     // shadow-draw routine selector
    UCHAR No_fire;          // fire/burn-immunity counter
    UCHAR Biri_cnt;         // electric-shock reaction counter
    SHORT Spdx_stk;         // saved Spd_x
    SHORT Spdy_stk;         // saved Spd_y
    SHORT Spdz_stk;         // saved Spd_z
    UCHAR Old_dmg;          // saved Routine_1 at the time of the last damage
    UCHAR No_snd;           // "sound already played" suppression flag
    SHORT Em_keep;          // saved value kept across routine steps (e.g. climb height)
    SHORT Posx_stk;         // Pos_x saved at take-off, compared to detect the bat stuck in place
    SHORT Posz_stk;         // Pos_z saved at take-off, compared to detect the bat stuck in place
    UCHAR Stuck_cnt;        // consecutive attempts that ended near the saved position
    UCHAR Wait_short;       // when nonzero, the next Timer0 wait in Em3a_Move_taiki is a fixed 20 frames
};

struct tagEM3A_BLOOD_TBL
{
    UCHAR Id;       // effect id for Esp_call; bit 0x80 spawns on the part matrix instead of at its world position
    UCHAR Type;     // blood-effect sub-type base for Esp_call (added to Pal)
    USHORT Pal;     // palette offset added to Type for Esp_call
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagEM3B_FREE
{
    UCHAR Target_pl;    // no access found in EM3B.C
    UCHAR No_set;       // countdown, decremented each update while nonzero
    UCHAR Set_cnt;      // number of linked bats currently placed
    UCHAR Ck_cnt;       // interval counter before re-checking Set_cnt against Set_max
    UCHAR No_atck;      // attack-cooldown counter
    UCHAR Em_keep;      // number of swarm points left to scatter this step
    SHORT Keep_x;       // scattered swarm-point base x; also reused as a turn step or saved position
    SHORT Keep_z;       // scattered swarm-point base z; also reused as a saved position
    UCHAR Set_max;      // maximum number of linked bats allowed (set_max_tbl)
    UCHAR Area_type;    // no access found in EM3B.C
    UCHAR Flgset;       // placement-done flag
    UCHAR Em_next;       // no access found in EM3B.C
};

struct tagEM3B_BLOOD_TBL
{
    UCHAR Id;       // blood-effect id for Esp_call; bit 0x80 is masked off
    UCHAR Type;     // blood-effect sub-type base for Esp_call (added to Pal)
    USHORT Pal;     // palette offset added to Type for Esp_call
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagTEX_MOVE_SEQ
{
    UCHAR Tbl_no;    // TEX_MOVE_DATA row index for this step, 0xFF terminates the sequence
    UCHAR Timer;     // number of frames to hold this step before advancing
};

// Externs

extern JH_HEAD Pl_jh_head;          // vertex-blend head used by Pl_jh_init / Pl_jh_move
extern JH_TBL Aida_jh0_tbl[73]; // Aida vertex-blend table, group 0
extern JH_HEAD Aida_jh0_head;       // Aida vertex-blend head, group 0
extern JH_TBL Aida_jh1_tbl[23]; // Aida vertex-blend table, group 1
extern JH_HEAD Aida_jh1_head;       // Aida vertex-blend head, group 1
extern JH_TBL Aida_jh2_tbl[23]; // Aida vertex-blend table, group 2
extern JH_HEAD Aida_jh2_head;       // Aida vertex-blend head, group 2
extern JH_TBL Aida_jh4_tbl[18]; // Aida vertex-blend table, group 4
extern JH_HEAD Aida_jh4_head;       // Aida vertex-blend head, group 4
extern JH_TBL Aida_jh5_tbl[18]; // Aida vertex-blend table, group 5
extern JH_HEAD Aida_jh5_head;       // Aida vertex-blend head, group 5
extern JH_TBL Kg_jh0_tbl[52];       // Kg vertex-blend table, group 0
extern JH_HEAD Kg_jh0_head;     // Kg vertex-blend head, group 0

// Prototypes

/*
    returns 1 when pV's x/z lies within the box pPxzhw (x origin, z origin,
    x extent, z extent), edges included, else 0. Each axis is one unsigned
    compare of (pos - origin) with the extent, so a position below the
    origin wraps to a large value and fails
 */
ULONG Hani_ck(VECTOR* pV, SHORT* pPxzhw);

/*
    advances pEm along its current XZ speed, rotated by Cdir_y + muki, and
    adds the result to Pos_x/Pos_z. declared without a parameter list: the
    definition takes (pEm, muki), and some callers also pass a third
    argument, which it does not read
 */
VOID Add_speedXZ();

/*
    advances pEm along its current speed vector, rotated by Cdir_y + muki_y
    and Cdir_z + muki_z, and adds the result to Pos_x/Pos_y/Pos_z
 */
VOID Add_speedXYZ(ENEMY_WORK* pEm, LONG muki_y, LONG muki_z);

/*
    as Add_speedXYZ, but the rotated speed is composed through pEm's super
    matrix first
 */
VOID Add_speedXYZsuper(ENEMY_WORK* pEm, LONG muki_y, LONG muki_z);

/*
    returns the 0..0xFFF direction angle from (Hontai_x,Hontai_z) to
    (Target_x,Target_z), using the low 16 bits of each coordinate (0x400
    when both differences are 0). The LONG return type is part of the call
    sites' code generation
 */
LONG Direction_ck(LONG Hontai_x, LONG Hontai_z, LONG Target_x, LONG Target_z);

/*
    turns pEm's Cdir_y toward the point (Vec_x,Vec_z) by Add_dir, snapping
    to it when within one step; a negative Add_dir turns toward the
    opposite direction, i.e. away from the point
 */
VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);

/*
    returns the turn step toward (Vec_x,Vec_z) without applying it: 0 when
    the heading is within one step, else Add_dir or -Add_dir
 */
LONG Goto00_ck(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);

/*
    as Goto00, turning toward the absolute direction Dir
 */
VOID Goto01(ENEMY_WORK* pEm, SHORT Dir, SHORT Add_dir);

/*
    returns the turn step (0, Add_dir, or -Add_dir) needed to turn pEm's
    Cdir_y toward Dir, without applying it
 */
LONG Goto01_ck(ENEMY_WORK* pEm, LONG Dir, LONG Add_dir);

/*
    returns 0 when the direction from pV to pP lies in the cone from
    Hed_dir - Hani_dir (included) to Hed_dir + Hani_dir (excluded), else 1
 */
LONG Dir_pos_ck(VECTOR* pV, VECTOR* pP, SHORT Hed_dir, SHORT Hani_dir);

/*
    returns 1 if the XZ distance from pV to pP is less than Ll
 */
LONG L_pos_ckXZ(VECTOR* pV, VECTOR* pP, ULONG Ll);

/*
    transforms pSv (or the origin if NULL) by pM, then returns 1 if the
    resulting XZ distance to pP is less than Ll
 */
LONG L_pos_ckXZM(MATRIX* pM, VECTOR* pP, ULONG Ll, SVECTOR* pSv);

/*
    returns nonzero when pT's Cdir_y is within a quarter turn of pEm's
    Cdir_y
 */
UCHAR Cdir_ck(ENEMY_WORK* pEm, ENEMY_WORK* pT);

/*
    as Cdir_ck, but compares pT's Cdir_y against the direction from pEm to
    pT rather than pEm's own Cdir_y
 */
UCHAR Cdir_ck2(ENEMY_WORK* pEm, ENEMY_WORK* pT);

/*
    returns 1 when G.Key_trg has any of the aim, run, aim-fire or direction
    key bits set, else 0
 */
ULONG Gacha_ch(VOID);

/*
    sight test of pTa against a box running from pEm toward pAi (length =
    their XZ distance, half-width Han), by two dot-product sign
    comparisons; returns 1 when both pairs of signs differ. The along-axis
    pair uses a third point that comes out as a world position (pEm + side
    offset - forward offset), not an offset to pTa
 */
ULONG Sikai_ck(ENEMY_WORK* pEm, VECTOR* pTa, LONG Han, VECTOR* pAi);

/*
    sets G.pEm's Base_pos to its position minus the motion frame's null
    point (rotated by its Cdir_y), and copies that Base_pos into pEm
 */
VOID Set_base_pos(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    sets pEm->Pos to its Base_pos plus the motion frame's null point rotated
    by pEm->Cdir_y; the frame is picked from G.pEm's motion counters
 */
VOID Null_pos_set(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    fills pSv with the null-point vector of the Kan/Seq frame selected by
    G.pEm's Move_no and Move_cnt (counted from the end of the sequence when
    R_flg is set), skipping entries flagged 0x8000
 */
VOID get_null_pos(SVECTOR* pSv, ULONG R_flg, ULONG Kan, ULONG Seq);

/*
    reads the current frame's motion vector, sets pEm->Spd to its change
    from Spd_base and keeps it as the new Spd_base. On frame 0 the base
    starts at zero or, with R_flg (reverse playback), at this vector plus
    the sequence's first listed frame. The final packed store ORs the
    sign-extended x into the word, so a negative x leaves Spd_base_y at -1
 */
VOID Spd_get(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    returns the next pseudo-random byte, advancing G.Random
 */
UCHAR Rnd(VOID);

/*
    when pEm's current sequence word has bit 0x8000000 set, plays the enemy
    sound numbered by its top four bits
 */
VOID Em_seq_sound(ENEMY_WORK* pEm);

/*
    counts *Set_timer down; when it is already 0, first steps *Set_seq_no to
    the next T_seq entry (wrapping at a 0xFF row), reloads the timer and
    queues that entry's VRAM rectangle move, offset by G.pEm's Tpage
 */
VOID Tex_Ani_move(TEX_MOVE_DATA* T_data, TEX_MOVE_SEQ* T_seq, DR_MOVE* Prim,
                  UCHAR* Set_timer, UCHAR* Set_seq_no);

/*
    rebuilds pEm->M and composes the matrix down to foot Foot_no's end part
    (parts 0, 1 and Foot_no * 3 + 2..4), then compares it with that part's
    previous Workm: Mode 0 shifts Pos_x/z so the foot stays put, otherwise
    the distance moved is stored in Spd_x
 */
VOID Foot_set_pl(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no);

/*
    initializes all 50 KAGE_WORK shadow slots: clears Be_flg and builds a
    grey semi-transparent quad using the player's texture page/CLUT in
    Prim[0], then copies it to Prim[1]
 */
VOID Kage_work_init(VOID);

/*
    clears Be_flg on all 5 KAGE_WORK9 (9-shadow) slots
 */
VOID Kage_work9_init(VOID);

/*
    claims the first free KAGE_WORK slot, stores it in *pK (0 if all 50 are
    used) and sets Off/Half (x low, z high), pPos and the color (0 means
    grey 0x808080). Be_flg becomes 5, so the drawn bit is set at once
 */
VOID Kage_work_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos);

/*
    claims a free KAGE_WORK9 slot and nine KAGE_WORK tiles starting at the
    first free one among slots 0..40 (the following eight are not checked),
    sets Off/Half/pPos, gives each tile its UV rect and a nonzero Color (0
    keeps the tile's old color), and stores the slot in *pK. *pK is zeroed
    when no tile slot is free, but left unchanged when no KAGE_WORK9 slot
    is free
 */
VOID Kage_work9_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos);

/*
    recomputes a shadow's world position from pPos plus its offset rotated
    by Dir_y, with height Grand, and marks it drawn; a nonzero Flg clears
    the drawn bit instead. does nothing for a NULL or unused slot
 */
VOID MulKage(KAGE_WORK* pKw, SHORT Grand, SHORT Dir_y, ULONG Flg);

/*
    for each KAGE_WORK with bit 4 set and bit 8 clear, projects its quad
    (spanning -Half - 2 to Half on each axis) and, if the position passes
    Hit_ck_point4, links it into the current ordering table
 */
VOID Kage_work_sort(VOID);

/*
    as Kage_work_sort for the KAGE_WORK9 entries with bit 4 set, drawing
    each as a 3x3 grid of tiles, depth biased 0x20 nearer
 */
VOID Kage_work9_sort(VOID);

/*
    sets the RGB of both draw-buffer copies of a KAGE_WORK's primitive,
    keeping the existing alpha/code byte
 */
VOID Kage_work_color_set(ULONG* pK, ULONG Color);

/*
    sets the RGB of all 9 KAGE_WORK primitives belonging to a KAGE_WORK9
    entry
 */
VOID Kage_work9_color_set(ULONG* pK, ULONG Color);

/*
    adds mvmu (u in the low byte, v from bit 16) to the UVs of every GT3
    and GT4 packet of pMw, both buffers, sets their texture page to
    tex_page and replaces the CLUT y field with clut_plus
 */
VOID Texture_Move(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus);

/*
    as Texture_Move, but only for the GT3 packet pairs listed in pPoly_no
    (a count byte followed by polygon indices)
 */
VOID Texture_Move_GT3(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus, UCHAR* pPoly_no);

/*
    as Texture_Move_GT3, for the GT4 packet pairs, with byte-wide UV deltas
 */
VOID Texture_Move_GT4(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus, UCHAR* pPoly_no);

/*
    divides each UV of the listed GT4 packet pairs by Late and adds an
    offset that keeps the point Ouv (u in the low half, v in the high)
    fixed; the already modified UVs are what gets scaled
 */
VOID Texture_Move_GT4_up(MODEL_WORK* pMw, ULONG Late, ULONG Ouv, UCHAR* pPoly_no);

/*
    computes the yaw (pRot->vy) and pitch (pRot->vz) from point pSv0 to
    point pSv1; vx is not written, Front_dir_y is not used, and no value is
    returned despite the ULONG type (the callers ignore it). vy is left
    unwritten when both x and z deltas are 0, vz when the y delta and the
    planar distance are both 0
 */
ULONG Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y);

/*
    steps the neck part's stored yaw/pitch offsets toward the pEnemy_neck
    work's neck (or the point chosen by the Neck_flg bits), within the
    part's turn steps and angle limits; the offsets are applied to the
    part's matrix only, and Cdir is restored. Cdir_y is added to the body
    facing
 */
VOID Rot_neck(ENEMY_WORK* pPm, SHORT Cdir_y);

/*
    yaw-only form of Rot_neck that tracks the pEnemy_ptr work's neck, using
    only the DISABLE, LOCK_BODY_YAW and SCE_SPEED bits
 */
VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y);

/*
    as Rot_neck_em, but only returns the updated neck yaw offset through
    *pDir, leaving the part's matrix alone; *pDir is untouched when neck
    rotation is disabled
 */
VOID Rot_neck_em_n(ENEMY_WORK* pPm, SHORT Cdir_y, SHORT* pDir);

/*
    rebuilds pEm->M and runs the Kami_rot05 spring physics on the single
    hair/cloth part 9, parented on part 0
 */
VOID Op_PartsSort00(ENEMY_WORK* pEm);

/*
    runs Kami_rot05 on the chain of parts 15..18 hanging from part 8,
    adding part 8's neck yaw offset to the heading unless NECK_FLG_DISABLE
    is set; pEm->M is rebuilt unless Be_flg bit 18 is set
 */
VOID Op_PartsSort05(ENEMY_WORK* pEm);

/*
    as Op_PartsSort00, for part 15 parented on part 0, whose Workm is
    updated; pEm->M is rebuilt unless Be_flg bit 18 is set
 */
VOID Op_PartsSort06(ENEMY_WORK* pEm);

/*
    advances one hair/cloth physics part under parent matrix opw: places it,
    takes new Z and X angles from how far it lags two points offset from its
    previous position, springs and damps the two free angles, and rebuilds
    its Workm with heading now_y. It also rewrites the player's part 8
    Workm. The packed position and lag words OR the shifted x into the
    low bits of y.
    Packed words are stored in two forms: the three *(LONG*)& stores cast
    the member's address, and the three ((VECTOR*)&Sv)->vx stores use a
    struct-lvalue cast. The two forms produce different alias dependencies
    even though each writes 4 bytes. The 11 scalar parameters must stay
    SHORT -- widening them to int would change the generated code
 */
VOID Kami_rot05(PARTS_W* pP_ptr, MATRIX* opw,
                SHORT jyu, SHORT mg, SHORT ow, SHORT air_u, SHORT z_under,
                SHORT jyu_x, SHORT mg_x, SHORT ow_x, SHORT air_u_x, SHORT x_under, SHORT now_y);

/*
    Z-axis angle of lag (rxz, ry): catan(rxz / -ry), plus 0x800 when -ry is
    negative; for ry == 0 returns 0xC00 (rxz negative) or 0x1400
 */
SHORT W_rot(SHORT rxz, SHORT ry);

/*
    X-axis angle of lag (rxz, ry): catan(rxz / -ry), negated when -ry is
    negative; for ry == 0 returns 0x400 (rxz negative) or 0xC00
 */
SHORT W_rot_x(SHORT rxz, SHORT ry);

/*
    gives the room's pRbj motion records to the player and enemies as their
    room kan/seq data. A record's flag bits select the targets: the player
    by bit 0 (in EX Battle by bit 0 or 1 according to Player_life, in a
    special run by bit 31), then active G.pEnemy works by the higher bits
 */
VOID Rbj_set(VOID);

/*
    marks pEm's Em_set_flg bit as killed in Enemy_flg, or Enemy_flg2 once
    Stage_no reaches 3 or a special run (STAT_SPECIAL_RUN) is active
 */
VOID Em_dead_flg_on(ENEMY_WORK* pEm);

/*
    allocates the work buffers of Aida's five vertex-blend groups from
    Mem_top, returning the next free address
 */
ULONG Aida_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    rebuilds the part matrices the groups use, blends Aida's five
    vertex-blend groups into part 0's TMD and draws it, and repeats with
    the mirror parts and matrix when a mirror is in view
 */
VOID Aida_Jh_move(ENEMY_WORK* pEm);

/*
    allocates the work buffer of Kg's single vertex-blend group (on part 2)
    from Mem_top, returning the next free address
 */
ULONG Kg_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blends Kg's vertex-blend group into part 2's TMD and draws that part
 */
VOID Kg_Jh_move(ENEMY_WORK* pEm);

/*
    allocates the Pl_jh_head vertex-blend work buffer from Mode (used as a
    memory-top address), returning the next free address
 */
ULONG Pl_jh_init(ENEMY_WORK* pEm, ULONG Mode);

/*
    blends the Pl_jh_head vertices into pEm's part 0 and draws that part,
    and repeats with the mirror parts and matrix when a mirror is in view
 */
VOID Pl_jh_move(ENEMY_WORK* pEm);

/*
    lays out a vertex-blend group's seven SVECTOR work arrays from Mem_top and
    fills the originals (pH_parts' listed vertices plus each part offset,
    and the listed normals); returns the next free address
 */
ULONG Jh_set(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh, ULONG Mem_top);

/*
    transforms a group's vertices/normals by each of its two parts' world
    matrices and writes the blend into pH_parts' TMD vertex and normal
    tables; JH_TBL.Per (0x1000 = all) is the weight of the Parts0_no result
 */
VOID MulJh(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh);

/*
    draws part 0's GT3/GT4 polygons with an identity model matrix when
    pEm's position passes Hit_ck_point4 and Be_flg bit 19 is clear
 */
VOID Aida_Jh_sort(ENEMY_WORK* pEm);

/*
    as Aida_Jh_sort for part pP_ptr, only when that part is present; part
    Be_flg bit 0x400 scales it by Size in its own frame, bit 0x2000 scales
    it about its position along the world axes
 */
VOID Jh_sort(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif // EM_SUB_H
