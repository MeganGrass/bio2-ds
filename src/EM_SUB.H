/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM_SUB.H
 */

#ifndef EM_SUB_H
#define EM_SUB_H

#include "TYPES.H"

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "SCE\SCE_SCRIPT.H"

#define MOVE_WORD(no, cnt, hokan)   (((hokan) << 16) + ((cnt) << 8) + (no))        // motion word: no motion number, cnt start frame, hokan interpolation frames; an argument over 8 bits carries into the next byte
#define SET_MOVE_WORD(p, word)      (*(ULONG*)&(p)->Move_no = (word))              // stores the word over p's Move_no..Mplay_flg bytes
#define SetMove(p, no, cnt, hokan)  SET_MOVE_WORD(p, MOVE_WORD(no, cnt, hokan))    // sets p's motion; Mplay_flg becomes 0

#define BLOOD_ID_ON_PART    (1 << 7)    // blood-effect table row Id (EM20, EM25, EM2E, EM33, EM3A): spawn on the part matrix, not at a world position
#define BLOOD_ID_MASK       0x7F        // blood-effect row Id: effect id

#define AT_EM_BIT(no)       (0x8000 >> (no))                // At_em_flg bit of G.pEnemy[no]
#define AT_EM_PL            AT_EM_BIT(0)                    // At_em_flg: pushed by the player (slot 0)
#define AtEm(pEm, mask)     ((pEm)->At_em_flg & (mask))     // At_em_flg bits of pEm in mask

#define L_SPL_DIST_MASK     0x3FFFFFFF                          // L_spl bits 0-29: XZ distance to the sub-player
#define L_SPL_RANK_MASK     0xC0000000                          // bits 30-31: rank among the 3 nearest visible live enemies, 0 unranked
#define L_SPL_RANK1         0x40000000                          // nearest to the sub-player
#define L_SPL_RANK2         0x80000000                          // second nearest
#define L_SPL_RANK3         0xC0000000                          // third nearest
#define SplDist(pEm)        ((pEm)->L_spl & L_SPL_DIST_MASK)    // distance to the sub-player
#define SplRank(pEm)        ((pEm)->L_spl & L_SPL_RANK_MASK)    // L_SPL_RANK1..3, 0 unranked

#define PartsNeck(pParts)   ((PARTS_NECK_FREE_WORK*)(pParts)->Free)  // the neck or hair-spring angles of a part (PARTS_W.Free)

typedef struct PARTS_NECK_FREE_WORK
{
    SHORT N_rot_y;       // y turn offset: added to Cdir_y by Rot_neck, to Cdir_z by Kami_rot05
    SHORT N_rot_z;       // z turn offset: added to Cdir_z by Rot_neck, to Cdir_x by Kami_rot05
    SHORT Add_dir_y;     // y turn step per frame
    SHORT Add_dir_z;     // z turn step per frame
    SHORT L_rot_y;       // y turn limit to each side
    SHORT L_rot_z;       // z turn limit to each side
    UCHAR Sce_add_dir_y; // y turn step used instead under NECK_FLG_SCE_SPEED
    UCHAR Sce_add_dir_z; // z turn step used instead under NECK_FLG_SCE_SPEED
} PARTS_NECK_FREE_WORK;

typedef struct KAGE_WORK
{
    SHORT Off_x;      // x offset from pPos; Off_x and Off_z are written as one word
    SHORT Off_z;      // z offset from pPos
    SHORT Half_x;     // quad half-width x; Half_x and Half_z are written as one word
    SHORT Half_z;     // quad half-width z
    SHORT Pos_x;      // world x, computed by MulKage
    SHORT Pos_y;      // world y, MulKage's Grand argument
    SHORT Pos_z;      // world z, computed by MulKage
    UCHAR Be_flg;     // 0 free; bit 2 drawn, bit 3 skipped by Kage_work_sort
    SHORT Dir_y;      // y rotation
    VECTOR* pPos;     // position the shadow follows
    POLY_FT4 Prim[2]; // shadow quad, one per display buffer
} KAGE_WORK;

typedef struct KAGE_WORK9
{
    SHORT Off_x;        // x offset from pPos; Off_x and Off_z are written as one word
    SHORT Off_z;        // z offset from pPos
    SHORT Half_x;       // quad half-width x; Half_x and Half_z are written as one word
    SHORT Half_z;       // quad half-width z
    SHORT Pos_x;        // world x
    SHORT Pos_y;        // world y
    SHORT Pos_z;        // world z
    UCHAR Be_flg;       // 0 free; bit 2 drawn
    SHORT Dir_y;        // y rotation
    VECTOR* pPos;       // position the shadow follows
    KAGE_WORK* pKw_top; // first of the nine tile KAGE_WORKs
} KAGE_WORK9;

typedef struct ENEMY_WORK
{
    ULONG Be_flg;                   // EM_BE_* state bits
    UCHAR Routine_0;                // routine state byte 0; the four routine bytes are often written as one word
    UCHAR Routine_1;                // routine state byte 1
    UCHAR Routine_2;                // routine state byte 2
    UCHAR Routine_3;                // routine state byte 3
    UCHAR Id;                       // enemy id, EMD_xx
    UCHAR Sc_id;                    // collision id; SCA_GROUND(Sc_id) is the Sca_get_ground mask (GAME.C)
    UCHAR At_obj_no;                // index into G.Ob_model of the attached object model, 0xFF none
    UCHAR At_sce_no;                // attached AOT scene id
    UCHAR Work_no;                  // work number; Set_enemy_work stores its slot-scan countdown, not the G.pEnemy index
    UCHAR At_em_no;                 // Work_no of the enemy whose Oba check last hit this one, 0xFF none
    USHORT At_em_flg;               // set by Oba_ck_em2: AT_EM_BIT(no) for each G.pEnemy work that pushed this one
    ULONG Attribute;                // MODEL_WORK attribute flags; the struct is cast to MODEL_WORK* from here
    ULONG* pTmd;                    // GT3 TMD header
    ULONG* pPacket;                 // GT3 primitive packet buffer
    ULONG* pTmd2;                   // GT4 TMD header
    ULONG* pPacket2;                // GT4 primitive packet buffer
    SHORT M[3][3];                  // rotation matrix
    LONG Pos_x;                     // world position x
    LONG Pos_y;                     // world position y
    LONG Pos_z;                     // world position z
    SHORT Old_x;                    // previous-frame world position x
    SHORT Old_y;                    // previous-frame world position y
    SHORT Old_z;                    // previous-frame world position z
    SHORT Old_x2;                   // previous-frame Atd[0].X (GAME.C)
    SHORT Old_y2;                   // previous-frame Atd[0].Y
    SHORT Old_z2;                   // previous-frame Atd[0].Z
    USHORT dummy00;                 // pad
    MATRIX Workm;                   // working matrix
    SHORT Cdir_x;                   // facing direction x
    SHORT Cdir_y;                   // facing direction y (heading)
    SHORT Cdir_z;                   // facing direction z
    USHORT dummy01;                 // pad
    ULONG Poly_rgb;                 // packed polygon color
    ULONG* pSuper;                  // parent matrix the parts are superimposed on
    AT_DATA Atd[4];                 // attack / hit-detection boxes
    UCHAR Tpage;                    // texture page
    UCHAR Clut;                     // CLUT
    UCHAR nFloor;                   // floor number
    UCHAR Parts_num;                // number of parts in pSin_parts_ptr
    ULONG* pKan_t_ptr;              // Kan (joint) table of the current motion
    SHORT Water;                    // water surface y under this enemy, 0 not in water
    USHORT Type;                    // bits 0-11: per-overlay motion sub-type; high bits: EM_TYPE_* flags
    ULONG Sca_info;                 // SCA_HIT_* bits from Sca_ck_hit (bit 0 SCA_HIT_SOLID: hit); the player also holds a second set in the high word
    struct SCA_DATA* pSca_hit_data; // SCA data currently collided with
    SHORT Sca_old_x;                // previous SCA check position x
    SHORT Sca_old_z;                // previous SCA check position z
    MATRIX Super_matrix;            // superimposed-model world matrix
    SVECTOR Super_vector;           // superimposed-model world offset
    SHORT Spd_x;                    // movement speed x
    SHORT Spd_y;                    // movement speed y
    SHORT Spd_z;                    // movement speed z
    UCHAR In_screen;                // only ever cleared
    UCHAR Model_Tex_type;           // not accessed by name
    UCHAR Move_no;                  // motion number
    UCHAR Move_cnt;                 // frame within the motion
    UCHAR Hokan_flg;                // interpolation frames of the motion change
    UCHAR Mplay_flg;                // fourth byte of the motion word; not accessed by name
    UCHAR Root_ck_cnt;              // Root_ck countdown; with bit 7 set Root_ck skips the line-of-sight test and routing
    SCHAR D_life_u;                 // upper hit-zone life, lowered by weapon SubDamage and held at -1 once negative
    SCHAR D_life_c;                 // center hit-zone life
    SCHAR D_life_d;                 // lower hit-zone life
    USHORT Status_flg;              // STATUS_FLG_* bits; same slot as PLAYER_WORK.Status_flg
    SHORT Life;                     // current life
    SHORT Timer0;                   // work timer 0
    SHORT Timer1;                   // work timer 1
    SHORT Fpos_x;                   // front point x, set by Set_front_pos
    SHORT Fpos_y;                   // not written by Set_front_pos; SELECT.C uses it as a target Cdir_y
    SHORT Fpos_z;                   // front point z, set by Set_front_pos
    SHORT Max_life;                 // maximum life
    SHORT Base_pos_x;               // base position x (Set_base_pos)
    SHORT Base_pos_y;               // base position y
    SHORT Base_pos_z;               // base position z
    CHAR Timer2;                    // work timer 2
    SCHAR Timer3;                   // work timer 3
    ULONG* pKage_work;              // shadow slot (KAGE_WORK)
    SHORT Neck_point_x;             // neck target point x; a turn counter under NECK_FLG_YAW_TURN_AWAY and NECK_FLG_PITCH_TURN_AWAY
    SHORT Neck_point_y;             // neck target point y; a target angle under the two TURN_AWAY modes
    SHORT Neck_point_z;             // neck target point z; a set-up flag under the two TURN_AWAY modes
    SHORT Size;                     // model scale, applied by Joint_trans2 while EM_BE_JOINT_EXTRA is set
    ULONG* pNow_seq;                // current Seq frame word (MoveFlag), bits in FLAG\FLAG_ANIM.H
    ULONG* pSeq_t_ptr;              // Seq table of the current motion
    ULONG* pSub0_kan_t_ptr;         // sub-motion 0 Kan table
    ULONG* pSub0_seq_t_ptr;         // sub-motion 0 Seq table
    ULONG* pSub1_kan_t_ptr;         // sub-motion 1 Kan table
    ULONG* pSub1_seq_t_ptr;         // sub-motion 1 Seq table
    ULONG* pRoom_kan_t_ptr;         // room motion Kan table (Rbj_set)
    ULONG* pRoom_seq_t_ptr;         // room motion Seq table (Rbj_set)
    struct PARTS_W* pSin_parts_ptr; // body-part work array, one PARTS_W per joint
    ULONG* pParts_tmd;              // not accessed by name
    ULONG* pParts_packet;           // not accessed by name
    ULONG* pM_char_ptr;             // mirror-image parts work
    ULONG* pM_option_tmd;           // not accessed by name
    ULONG* pM_option_packet;        // not accessed by name
    ULONG* pM_Kage_work;            // not accessed by name
    ULONG* pEnemy_ptr;              // linked work: a grabber, Rot_neck_em's look-at target or the parent enemy
    ULONG* pEnemy_neck;             // Rot_neck's look-at target work
    ULONG* pSa_dat;                 // morph (SA) data
    UCHAR Neck_flg;                 // NECK_FLG_* neck mode bits; same slot as PLAYER_WORK.Neck_flg
    UCHAR Neck_no;                  // neck part index
    SHORT Ground;                   // ground height under this enemy
    SHORT Dest_x;                   // destination x
    SHORT Dest_z;                   // destination z
    USHORT Down_cnt;                // only ever cleared
    UCHAR At_hit_flg;               // not accessed by name
    UCHAR Set_flg_no;               // G.SaveData.Room_flg number turned on when a scripted move finishes (SPL_SCE.C)
    USHORT Sce_flg;                 // scripted-move options, SCE_FLG_*
    UCHAR Em_set_flg;               // enemy-dead flag number of the placement (Em_dead_flg_on)
    UCHAR Model_type;               // MODEL_TYPE_* model options
    USHORT Damage_flg;              // low byte: DAMAGE_FLG_* hit-angle class; high byte: the caller's hit_flg payload
    UCHAR Damage_no;                // current damage reaction number
    UCHAR Damage_cnt;               // see DAMAGE_CNT_*; weapon hit checks skip the work while nonzero
    SHORT Sce_free0;                // script word 0; scripted moves: Cdir_y step per motion frame, turn rate of walk/run/back/turn; else per overlay
    SHORT Sce_free1;                // script word 1; scripted moves: added to Cdir_y when the motion ends; else per overlay
    SHORT Sce_free2;                // script word 2; Plc_dest: Root_ck target x; else per overlay
    SHORT Sce_free3;                // script word 3; Plc_dest: Root_ck target z; else per overlay
    SHORT Spl_flg;                  // only ever cleared
    SHORT Parts0_pos_y;             // 4.12 scale JOINT.C applies to the motion's root y position
    struct SCA_DATA* pT_xz;         // not accessed by name
    struct OBJ_MODEL_WORK* pOn_om;  // object model this enemy stands on
    ULONG nOba;                     // number of Atd[] boxes used by the Oba checks
    UCHAR Attw_timer;               // attack-work timer
    UCHAR Attw_seq_no;              // attack-work sequence number
    SHORT Eff_at_r;                 // extra target radius; a quarter widens a weapon's attack box (PL_WEP.C)
    ULONG L_pl;                     // XZ distance to the player
    ULONG L_spl;                    // SplDist and SplRank; SPL_AUTO.C sets L_SPL_RANK1..3
    SHORT Dir_spl;                  // direction to the sub-player
    CHAR Se_type;                   // sound type, copied from the placement's Sound_flg
    UCHAR Area_no;                  // not accessed by name
    ULONG Tmp_routine;              // saved routine word
    struct PARTS_W* pDamage_work;   // bow part that hit this enemy (PL_WEP2.C)
    CODE_PTR pTbefore_func;         // callback run by the GAME.C draw loop before Joint_trans2
    CODE_PTR pTafter_func;          // callback run by the GAME.C draw loop after the enemy is drawn
    SHORT Spd_base_x;               // base movement speed x
    SHORT Spd_base_y;               // base movement speed y
    SHORT Spd_base_z;               // base movement speed z
    SHORT Kage_ofs;                 // player shadow offset along the facing (GAME.C)
    ULONG Free[12];                 // overlay work: its EMxx_FREE struct starts at Free[1]; partner: SplClimbDir is Free[0], SPL_FREE starts at Free[1]
    UCHAR Stride_pad[4];            // pads the struct to 0x248, the slot size in the enemy-work region; never read
} ENEMY_WORK;

// these headers use ENEMY_WORK, so they follow it
#include "JOINT.H"
#include "MD_SUB.H"
#include "OMA.H"
#include "SCA.H"

typedef struct KAN_BONE_REC
{
    USHORT dummy00[3]; // +0x00 not read
    SVECTOR Null_pos;  // +0x06 null-position vector
} KAN_BONE_REC;

typedef struct BLOOD_DATA
{
    SHORT Pos_x;    // local position offset x
    SHORT Pos_y;    // local position offset y
    SHORT Pos_z;    // local position offset z
    SHORT Parts_no; // body-part index the blood point is drawn against
} BLOOD_DATA;

typedef struct WEP_BLOOD
{
    UCHAR Num;   // number of blood points to spawn (Blood_move)
    UCHAR Ofs_f; // first blood-point row when Blood_move's Front_flg is 0
    UCHAR Ofs_b; // first blood-point row when Front_flg is nonzero
    UCHAR Range; // number of rows picked from at random (power of two)
    UCHAR Id;    // blood-effect id for Esp_call
    UCHAR Type;  // effect type for Esp_call, ESP_TYPE()
    USHORT Zoom; // blood-decal zoom for Esp_call
} WEP_BLOOD;

typedef struct DM_ESP2
{
    SHORT X;         // local position offset x
    SHORT Y;         // local position offset y
    SHORT Z;         // local position offset z
    SHORT Dir_y;     // direction added to the enemy's Cdir_y
    USHORT Parts;    // body-part index the effect is drawn against
    USHORT Next_flg; // bit 0: continue to the next entry this step; bit 1: skip drawing this entry
} DM_ESP2;

typedef struct EM22_FREE
{
    UCHAR Wall_dir_new;   // wall-collision direction found this frame
    UCHAR Sence_lv;       // alert level of the search routine
    UCHAR Tongue_Rno;     // tongue-attack routine step
    UCHAR Kage_Rno;       // shadow-draw routine selector
    USHORT Kage_x;        // shadow half-width x (low half of Kage_work_set's Half word)
    USHORT Kage_z;        // shadow half-width z (high half of Kage_work_set's Half word)
    SCA_DATA* pSca_dat;   // SCA data the enemy is colliding against
    SCA_DATA* pDest_wall; // SCA data of the destination wall
    ENEMY_WORK* pTarget;  // target the enemy is tracking
    USHORT Attribute;     // behavior bits, EM22_ATTR_* (EM22.H) / EM24_ATTR_* (EM24.H)
    UCHAR At_cnt;         // attack-cooldown counter
    UCHAR Wep_no;         // current weapon-hit-zone number (Wep_blood_tbl index)
    UCHAR Wall_at;        // turn step applied while backing away from a wall
    UCHAR Wep_bak;        // not accessed
    UCHAR Gun_area;       // "gun area" distance state
    UCHAR Dm_eff_rtn;     // damage-effect routine step
    SHORT Dest_x;         // wall-target destination x
    SHORT Dest_y;         // wall-target destination y
    SHORT Dest_z;         // wall-target destination z
    SHORT Sca_ofs;        // SCA probe offset along x for wall checks
    CODE_PTR Dm_eff_func; // damage-effect callback, called each update while non-null
    UCHAR Tongue_cnt;     // tongue-attack counter: start delay frames, then the index of the tongue segment being extended
    SCHAR Spd_x_add;      // signed per-frame Spd_x increment during the leap
    SHORT Spd_y_add;      // per-frame Spd_y increment during the leap (gravity)
    SHORT Ground_y;       // Pos_y saved when the leap starts; the floor height landed back on
} EM22_FREE;

typedef struct BLOOD_DIR_TBL
{
    UCHAR Id;    // effect id for Esp_call; EM20 and EM25: BLOOD_ID_ON_PART
    UCHAR Type;  // effect type for Esp_call, ESP_TYPE()
    USHORT Dir;  // EM20: random direction spread; EM26: offset added to the facing; not read by EM25, EM2F
    USHORT Zoom; // blood-decal zoom for Esp_call
} BLOOD_DIR_TBL;

typedef struct BLOOD_PAL_TBL
{
    UCHAR Id;    // effect id for Esp_call; BLOOD_ID_ON_PART (EM3B masks it off)
    UCHAR Type;  // effect type base for Esp_call, ESP_TYPE() (Pal is added)
    USHORT Pal;  // CLUT steps added to Type, ESP_TYPE(0, clut)
    USHORT Zoom; // blood-decal zoom for Esp_call
} BLOOD_PAL_TBL;

typedef struct DM_ESP
{
    SHORT X;     // local position offset x
    SHORT Y;     // local position offset y
    SHORT Z;     // local position offset z
    SHORT Dir_y; // direction added to the enemy's Cdir_y
    ULONG Parts; // body-part index the effect is drawn against
} DM_ESP;

typedef struct EM2F_FREE
{
    UCHAR Hand_no;  // slot index of this hand/vine
    UCHAR Att;      // attribute bits from Hand_tbl, matched against the parent's Req_att
    SHORT Set_fx;   // attach offset x from the parent's part (from Hand_tbl)
    SHORT Set_fy;   // attach offset y
    SHORT Set_fz;   // attach offset z
    SHORT Set_dir;  // target direction computed this frame
    UCHAR No_atck;  // attack-cooldown counter
    UCHAR Act_type; // action type; spawned as 1 on one randomly picked hand, else 0
    SHORT Base_dir; // rest direction
    SHORT Set_dirz; // target pitch computed this frame
    UCHAR On_flg;   // only cleared at init
    UCHAR Hit_flg;  // set once the current swing has been hit-checked
    UCHAR Col_flg;  // collision-with-target flag
    UCHAR Sick_flg; // poison-attack flag
    UCHAR Set60A;   // initial-aim-set flag
    UCHAR Rno2_stk; // saved Routine_2
    UCHAR Rno3_stk; // saved Routine_3
    UCHAR Em_keep;  // attack repeats left: set to 2, zeroed after a hit, else counted down per attack
} EM2F_FREE;

typedef struct EM2E_FREE
{
    UCHAR Target_pl;    // 0 target G.Player, nonzero target the sub-player
    UCHAR Twins_flg;    // nonzero while the linked twin plant (pTg_em) is alive
    UCHAR Nomove_flg;   // suppresses normal movement while an attack plays
    UCHAR Atck_type;    // not accessed
    UCHAR Flower_flg;   // flower bloom draw-active flag
    UCHAR Dmg_point;    // damage dealt by the current attack
    SHORT Flower_rate;  // flower bloom amount, 0..0x100
    UCHAR No_atck;      // attack-cooldown counter
    UCHAR No_catch;     // catch-attack cooldown counter
    UCHAR No_poison;    // poison-attack cooldown counter
    UCHAR Stick_cnt;    // frames left rooted after an attack
    UCHAR Em_next;      // scratch: saved Flower_flg, or a poison effect number
    UCHAR Hand_req;     // requested hand-attack bitmask, sent to the EM2F hands
    UCHAR Hand_rest;    // per-hand resting bitmask
    UCHAR Req_att;      // requested attack-type bitmask, matched against each hand's Att
    SHORT Life_half;    // half of Life, cached at spawn
    UCHAR Flower_r0;    // flower-growth routine step (move_flower_tbl index)
    UCHAR Flower_r1;    // flower-growth-complete flag
    UCHAR Flower_free;  // per-frame flower growth / shrink step
    UCHAR Stay;         // frames spent stationary
    UCHAR Rno1_stk;     // saved Routine_1
    UCHAR Rno2_stk;     // saved Routine_2
    UCHAR Rno3_stk;     // saved Routine_3
    UCHAR Rev_flg;      // left/right orientation flip flag
    UCHAR No_rev;       // frames left before the orientation can flip again
    UCHAR Kage_routine; // shadow-draw routine selector
    ENEMY_WORK* pTg_em; // linked twin plant's work
    USHORT Die_cnt;     // death-sequence counter; bit 0x8000 marks the plant as dying
    UCHAR No_atck2[2];  // per-hand attack-cooldown counters
    UCHAR Biri_cnt;     // electric-shock reaction counter
    UCHAR Sick_flg;     // poison-attack-selected flag
    UCHAR Poison_type;  // poison-attack sub-type
    UCHAR No_fire;      // fire/burn-immunity counter
    UCHAR Catch_cnt;    // bit 7 set while the player is held; bits 0-6 bites left
} EM2E_FREE;

typedef struct MEDAMA
{
    SCHAR Tate;     // eye position, vertical ("tate")
    SCHAR Yoko;     // eye position, horizontal ("yoko")
    SCHAR Tate_d;   // destination vertical eye position
    SCHAR Yoko_d;   // destination horizontal eye position
    SHORT Tate_mv;  // vertical eye speed
    SHORT Yoko_mv;  // horizontal eye speed
    SHORT Tate_a;   // vertical eye acceleration direction (-1/0/1)
    SHORT Yoko_a;   // horizontal eye acceleration direction (-1/0/1)
    UCHAR* pMe3;    // eye-texture polygon list for Texture_Move_GT3
    UCHAR* pMe4;    // eye-texture polygon list for Texture_Move_GT4
    UCHAR Parts_no; // eye body-part index
    CHAR T_max;     // vertical position clamp, max
    CHAR T_min;     // vertical position clamp, min
    CHAR Y_max;     // horizontal position clamp, max
    CHAR Y_min;     // horizontal position clamp, min
} MEDAMA;

typedef struct EM36_FREE
{
    UCHAR Kuchi_r0;       // mouth routine number (Em37_K_tbl index)
    UCHAR Kuchi_r1;       // step within the mouth routine
    UCHAR unused;         // zeroed by Em36_Init, never read
    CHAR T1;              // one-shot countdown / flag, accessed signed via EF_T1S
    SHORT T0;             // SA-offset step value, general motion
    SHORT T2;             // SA-offset step value, secondary motion
    CHAR T3;              // decreasing reload value for T1 in one motion; Em37_K_mv03_tbl step index in another
    UCHAR Dm_timer0;      // damage-reaction step timer
    UCHAR Dm_cnt;         // damage-reaction hit counter
    UCHAR Q0_t;           // small-quake request bits: STAT_QUAKE_SMALL is on while nonzero
    UCHAR Q1_t;           // large-quake request bits: STAT_QUAKE_LARGE is on while nonzero
    UCHAR Q_timer;        // quake countdown (Em36_mv_quake)
    USHORT Etc_flg;       // misc motion bit flags
    UCHAR Syoku_flg;      // per-tentacle bit flags; EM37.C sets and clears bit No + 4
    UCHAR Kuchi_at_timer; // mouth-attack cooldown timer
} EM36_FREE;

typedef struct JH_TBL
{
    USHORT Point; // index into the part's TMD vertex and normal tables
    USHORT Per;   // weight of the Parts0_no result (ONE = Parts0_no only, 0 = Parts1_no only)
} JH_TBL;

typedef struct JH_HEAD
{
    UCHAR Parts0_no;    // part whose world matrix transforms set 0
    UCHAR Parts1_no;    // part whose world matrix transforms set 1
    USHORT Vn_num;      // vertex count
    SVECTOR* p0Vec;     // set 0 transformed vertices
    SVECTOR* p0Nor;     // set 0 transformed normals
    SVECTOR* p0Ovec;    // set 0 original vertices (TMD vertices plus Parts0_off)
    SVECTOR* p0Onor;    // original normals, used for both sets
    SVECTOR Parts0_off; // set 0 vertex offset
    SVECTOR* p1Vec;     // set 1 transformed vertices
    SVECTOR* p1Nor;     // set 1 transformed normals
    SVECTOR* p1Ovec;    // set 1 original vertices (TMD vertices plus Parts1_off)
    SVECTOR* p1Onor;    // not used by Jh_set or MulJh
    SVECTOR Parts1_off; // set 1 vertex offset
    JH_TBL* pJh;        // per-vertex blend table
} JH_HEAD;

typedef struct TEX_MOVE_DATA
{
    UCHAR Mo_u;       // source x within the source page
    UCHAR Mo_v;       // source y
    UCHAR Mo_w;       // source width
    UCHAR Mo_h;       // source height
    UCHAR Moto_tpage; // source page offset
    UCHAR Saki_tpage; // destination page offset
    UCHAR Sa_u;       // destination x within the destination page
    UCHAR Sa_v;       // destination y
} TEX_MOVE_DATA;

typedef struct TEX_MOVE_SEQ
{
    UCHAR Tbl_no; // TEX_MOVE_DATA row of this step, 0xFF ends the sequence
    UCHAR Timer;  // frames to hold this step
} TEX_MOVE_SEQ;

extern JH_HEAD Aida_jh0_head;
extern JH_HEAD Aida_jh1_head;
extern JH_HEAD Aida_jh2_head;
extern JH_HEAD Aida_jh4_head;
extern JH_HEAD Aida_jh5_head;

/*
    tests whether pV's x/z lies within a box, edges included. each axis is one
    unsigned compare of (pos - origin) with the extent, so a position below the
    origin wraps to a large value and fails

    pV         position to test
    pPxzhw     box: x origin, z origin, x extent, z extent
    returns    1 inside the box, else 0
 */
ULONG Hani_ck(VECTOR* pV, SHORT* pPxzhw);

/*
    adds pEm's XZ speed, rotated by Cdir_y + muki, to Pos_x/Pos_z. declared
    without a parameter list; the definition takes (pEm, muki) and some callers
    pass a third argument, which it does not read

    pEm     enemy work
    muki    angle added to Cdir_y
 */
VOID Add_speedXZ();

/*
    adds pEm's speed vector, rotated by Cdir_y + muki_y and Cdir_z + muki_z, to
    Pos_x/Pos_y/Pos_z

    pEm       enemy work
    muki_y    angle added to Cdir_y
    muki_z    angle added to Cdir_z
 */
VOID Add_speedXYZ(ENEMY_WORK* pEm, LONG muki_y, LONG muki_z);

/*
    as Add_speedXYZ, but the rotated speed is composed through pEm's super
    matrix first

    pEm       enemy work
    muki_y    angle added to Cdir_y
    muki_z    angle added to Cdir_z
 */
VOID Add_speedXYZsuper(ENEMY_WORK* pEm, LONG muki_y, LONG muki_z);

/*
    computes the direction angle from (Hontai_x,Hontai_z) to (Target_x,Target_z)
    from the low 16 bits of each coordinate; 0x400 when both differences are 0.
    the LONG return type is part of the call sites' code generation

    Hontai_x    origin x
    Hontai_z    origin z
    Target_x    target x
    Target_z    target z
    returns     angle, 0..0xFFF
 */
#if defined(EM_SUB_TU_DIRECTION_CK_SHORT_ARGS)
SHORT Direction_ck(SHORT Hontai_x, SHORT Hontai_z, SHORT Target_x, SHORT Target_z);
#else
LONG Direction_ck(LONG Hontai_x, LONG Hontai_z, LONG Target_x, LONG Target_z);
#endif

/*
    turns pEm's Cdir_y toward the point (Vec_x,Vec_z) by Add_dir, snapping to it
    when within one step; a negative Add_dir turns away from the point

    pEm        enemy work
    Vec_x      target x
    Vec_z      target z
    Add_dir    turn step per call
 */
#if defined(EM_SUB_TU_GOTO00_ALT_DECL)
INT Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, INT Add_dir);
#else
VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);
#endif

/*
    computes the turn step of Goto00 without applying it

    pEm        enemy work
    Vec_x      target x
    Vec_z      target z
    Add_dir    turn step
    returns    0 when the heading is within one step, else Add_dir or -Add_dir
 */
#if defined(EM_SUB_TU_GOTO00_CK_ALT_DECL)
INT Goto00_ck(VOID* pEm, LONG Vec_x, LONG Vec_z, INT Add_dir);
#else
LONG Goto00_ck(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);
#endif

/*
    as Goto00, turning toward the absolute direction Dir

    pEm        enemy work
    Dir        target direction, 0..0xFFF
    Add_dir    turn step per call
 */
#if defined(EM_SUB_TU_GOTO01_ALT_DECL)
INT Goto01(ENEMY_WORK* pEm, INT Dir, SHORT Add_dir);
#else
VOID Goto01(ENEMY_WORK* pEm, SHORT Dir, SHORT Add_dir);
#endif

/*
    computes the turn step of Goto01 without applying it

    pEm        enemy work
    Dir        target direction, 0..0xFFF
    Add_dir    turn step
    returns    0, Add_dir or -Add_dir
 */
LONG Goto01_ck(ENEMY_WORK* pEm, LONG Dir, LONG Add_dir);

/*
    tests whether the direction from pV to pP lies in the cone from Hed_dir -
    Hani_dir (included) to Hed_dir + Hani_dir (excluded)

    pV          origin
    pP          target
    Hed_dir     cone center direction
    Hani_dir    cone half-angle
    returns     0 inside the cone, else 1
 */
#if defined(EM_SUB_TU_DIR_POS_CK_ALT_DECL)
INT Dir_pos_ck(VECTOR* pV, VECTOR* pP, INT Hed_dir, SHORT Hani_dir);
#else
LONG Dir_pos_ck(VECTOR* pV, VECTOR* pP, SHORT Hed_dir, SHORT Hani_dir);
#endif

/*
    tests whether the XZ distance from pV to pP is below Ll

    pV         first position
    pP         second position
    Ll         distance limit
    returns    1 when closer than Ll, else 0
 */
LONG L_pos_ckXZ(VECTOR* pV, VECTOR* pP, ULONG Ll);

/*
    transforms pSv by pM, then tests whether the XZ distance from the result to
    pP is below Ll

    pM         matrix, translation included
    pP         position to compare with
    Ll         distance limit
    pSv        point in pM's space; NULL for the origin
    returns    1 when closer than Ll, else 0
 */
LONG L_pos_ckXZM(MATRIX* pM, VECTOR* pP, ULONG Ll, SVECTOR* pSv);

/*
    tests whether pT's Cdir_y is within a quarter turn of pEm's

    pEm        enemy work
    pT         enemy work to compare
    returns    nonzero when within a quarter turn
 */
#if defined(EM_SUB_TU_CDIR_CK_ALT_DECL)
INT Cdir_ck(VOID* pEm, VOID* pT);
#else
UCHAR Cdir_ck(ENEMY_WORK* pEm, ENEMY_WORK* pT);
#endif

/*
    as Cdir_ck, but compares pT's Cdir_y against the direction from pEm to pT

    pEm    enemy work
    pT     enemy work to compare
 */
INT Cdir_ck2(ENEMY_WORK* pEm, ENEMY_WORK* pT);

/*
    tests whether G.Key_trg has any of the aim, run, aim-fire or direction key
    bits set

    returns    1 when one is set, else 0
 */
#if defined(EM_SUB_TU_GACHA_CH_ALT_DECL)
INT Gacha_ch(VOID);
#else
ULONG Gacha_ch(VOID);
#endif

/*
    sight test of pTa against a box running from pEm toward pAi (length = their
    XZ distance, half-width Han), by two dot-product sign comparisons. the
    along-axis pair uses a third point that comes out as a world position (pEm +
    side offset - forward offset), not an offset to pTa

    pEm        viewer
    pTa        point to test
    Han        half-width of the box
    pAi        far end of the box
    returns    1 when both pairs of signs differ, else 0
 */
ULONG Sikai_ck(ENEMY_WORK* pEm, VECTOR* pTa, LONG Han, VECTOR* pAi);

/*
    sets G.pEm's Base_pos to its position minus the motion frame's null point
    (rotated by its Cdir_y) and copies that Base_pos into pEm

    pEm      enemy work receiving the copy
    Kan      Kan table of the motion
    Seq      Seq table of the motion
    R_flg    JOINT_FWD or JOINT_REV
 */
VOID Set_base_pos(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    sets pEm's position to its Base_pos plus the motion frame's null point rotated
    by pEm->Cdir_y; the frame comes from G.pEm's motion counters

    pEm      enemy work
    Kan      Kan table of the motion
    Seq      Seq table of the motion
    R_flg    JOINT_FWD or JOINT_REV
 */
VOID Null_pos_set(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    reads the null-point vector of the Kan/Seq frame selected by G.pEm's Move_no
    and Move_cnt (counted from the end of the sequence when R_flg is JOINT_REV),
    skipping words flagged SEQ_NULL_SKIP

    pSv      receives the vector
    R_flg    JOINT_FWD or JOINT_REV
    Kan      Kan table of the motion
    Seq      Seq table of the motion
 */
VOID get_null_pos(SVECTOR* pSv, ULONG R_flg, ULONG Kan, ULONG Seq);

/*
    reads the current frame's motion vector, sets pEm->Spd to its change from
    Spd_base and keeps it as the new Spd_base. on frame 0 the base starts at zero
    or, with JOINT_REV, at this vector plus the sequence's first listed frame.
    the final packed store ORs the sign-extended x into the word, so a negative x
    leaves Spd_base_y at -1

    pEm      enemy work
    Kan      Kan table of the motion
    Seq      Seq table of the motion
    R_flg    JOINT_FWD or JOINT_REV
 */
VOID Spd_get(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    advances G.Random

    returns    next pseudo-random byte
 */
#if defined(EM_SUB_TU_RND_ALT_DECL)
INT Rnd(VOID);
#else
UCHAR Rnd(VOID);
#endif

/*
    plays the enemy sound MoveEmSeNo of pEm's current frame word when its
    SEQ_EM_SE bit is set

    pEm    enemy work
 */
VOID Em_seq_sound(ENEMY_WORK* pEm);

/*
    counts *Set_timer down; when it is already 0, first steps *Set_seq_no to the
    next T_seq entry (wrapping at a 0xFF row), reloads the timer and queues that
    entry's VRAM rectangle move, offset by G.pEm's Tpage

    T_data        rectangle table
    T_seq         step sequence
    Prim          move primitive to link
    Set_timer     frame countdown
    Set_seq_no    current T_seq index
 */
VOID Tex_Ani_move(TEX_MOVE_DATA* T_data, TEX_MOVE_SEQ* T_seq, DR_MOVE* Prim,
                  UCHAR* Set_timer, UCHAR* Set_seq_no);

/*
    rebuilds pEm->M and composes the matrix down to foot Foot_no's end part
    (parts 0, 1 and Foot_no * 3 + 2..4), then compares it with that part's
    previous Workm

    pEm        enemy work
    Mode       0 shifts Pos_x/z so the foot stays put; otherwise the distance
               moved is stored in Spd_x
    Foot_no    foot index
 */
VOID Foot_set_pl(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no);

/*
    initializes all 50 KAGE_WORK shadow slots: clears Be_flg and builds a grey
    semi-transparent quad with the player's texture page/CLUT in Prim[0], then
    copies it to Prim[1]
 */
VOID Kage_work_init(VOID);

/*
    clears Be_flg on all 5 KAGE_WORK9 (9-tile shadow) slots
 */
VOID Kage_work9_init(VOID);

/*
    claims the first free KAGE_WORK slot and sets its Off/Half, pPos and color.
    Be_flg becomes 5, so the drawn bit is set at once

    pK       receives the slot; 0 when all 50 are used
    Off      x offset in the low half, z offset in the high half
    Half     half-width x in the low half, z in the high half
    Color    RGB; 0 means grey 0x808080
    pPos     position to follow
 */
VOID Kage_work_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos);

/*
    claims a free KAGE_WORK9 slot and nine KAGE_WORK tiles starting at the first
    free one among slots 0..40 (the following eight are not checked), sets
    Off/Half/pPos and each tile's UV rect and a nonzero Color. *pK is zeroed when
    no tile slot is free, but left unchanged when no KAGE_WORK9 slot is free

    pK       receives the slot
    Off      x offset in the low half, z offset in the high half
    Half     half-width x in the low half, z in the high half
    Color    RGB; 0 keeps the tile's old color
    pPos     position to follow
 */
VOID Kage_work9_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos);

/*
    recomputes a shadow's world position from pPos plus its offset rotated by
    Dir_y, with height Grand, and marks it drawn; does nothing for a NULL or
    unused slot

    pKw      shadow slot
    Grand    shadow height (y)
    Dir_y    rotation of the offset
    Flg      nonzero clears the drawn bit again
 */
VOID MulKage(KAGE_WORK* pKw, SHORT Grand, SHORT Dir_y, ULONG Flg);

/*
    for each KAGE_WORK with bit 2 (value 4) set and bit 3 (value 8) clear,
    projects its quad (spanning -Half - 2 to Half on each axis) and, if the
    position passes Hit_ck_point4, links it into the current ordering table
 */
VOID Kage_work_sort(VOID);

/*
    as Kage_work_sort for the KAGE_WORK9 entries with bit 2 set, drawing each as
    a 3x3 grid of tiles, depth biased 0x20 nearer
 */
VOID Kage_work9_sort(VOID);

/*
    sets the RGB of both draw-buffer copies of a KAGE_WORK's primitive, keeping
    the existing alpha/code byte

    pK       KAGE_WORK slot
    Color    RGB
 */
VOID Kage_work_color_set(ULONG* pK, ULONG Color);

/*
    sets the RGB of the 9 KAGE_WORK primitives of a KAGE_WORK9 entry

    pK       KAGE_WORK9 slot
    Color    RGB
 */
VOID Kage_work9_color_set(ULONG* pK, ULONG Color);

/*
    adds mvmu to the UVs of every GT3 and GT4 packet of pMw (both buffers), sets
    their texture page bits to tex_page and replaces the CLUT y field with
    clut_plus

    pMw          model
    tex_page     texture page, low 5 bits
    mvmu         UV step: u in the low byte, v from bit 16
    clut_plus    CLUT y field
 */
#if defined(EM_SUB_TU_ALT_DECL)
INT Texture_Move(MODEL_WORK* pMw, INT tex_page, ULONG mvmu, INT clut_plus);
#else
VOID Texture_Move(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus);
#endif

/*
    as Texture_Move, but only for the GT3 packet pairs listed in pPoly_no

    pMw          model
    tex_page     texture page, low 5 bits
    mvmu         UV step: u in the low byte, v from bit 16
    clut_plus    CLUT y field
    pPoly_no     count byte followed by polygon indices
 */
VOID Texture_Move_GT3(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus, UCHAR* pPoly_no);

/*
    as Texture_Move_GT3, for the GT4 packet pairs, with byte-wide UV steps

    pMw          model
    tex_page     texture page, low 5 bits
    mvmu         UV step: u in the low byte, v from bit 16
    clut_plus    CLUT y field
    pPoly_no     count byte followed by polygon indices
 */
VOID Texture_Move_GT4(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus, UCHAR* pPoly_no);

/*
    divides each UV of the listed GT4 packet pairs by Late and adds an offset that
    keeps the point Ouv fixed; the already modified UVs are what gets scaled

    pMw         model
    Late        divisor
    Ouv         fixed point: u in the low half, v in the high half
    pPoly_no    count byte followed by polygon indices
 */
VOID Texture_Move_GT4_up(MODEL_WORK* pMw, ULONG Late, ULONG Ouv, UCHAR* pPoly_no);

/*
    steps the neck part's turn offsets (PARTS_NECK_FREE_WORK N_rot_y, N_rot_z)
    toward the pEnemy_neck work's neck, or the point chosen by the Neck_flg bits,
    within the part's turn steps and angle limits. the offsets are applied to the
    part's matrix only; Cdir is restored

    pPm       enemy work with the neck
    Cdir_y    body facing added to the part's heading
 */
VOID Rot_neck(ENEMY_WORK* pPm, SHORT Cdir_y);

/*
    yaw-only form of Rot_neck that tracks the pEnemy_ptr work's neck, using only
    the DISABLE, LOCK_BODY_YAW and SCE_SPEED bits

    pPm       enemy work with the neck
    Cdir_y    body facing added to the part's heading
 */
#if defined(EM_SUB_TU_ALT_DECL)
INT Rot_neck_em(ENEMY_WORK* pPm, INT Cdir_y);
#else
VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y);
#endif

/*
    as Rot_neck_em, but only returns the updated neck yaw offset, leaving the
    part's matrix alone; *pDir is untouched when neck rotation is disabled

    pPm       enemy work with the neck
    Cdir_y    body facing added to the part's heading
    pDir      receives the yaw offset
 */
VOID Rot_neck_em_n(ENEMY_WORK* pPm, SHORT Cdir_y, SHORT* pDir);

/*
    computes the yaw (pRot->vy) and pitch (pRot->vz) from point pSv0 to point
    pSv1. vx is not written and Front_dir_y is not used; no value is returned
    despite the ULONG type. vy is left unwritten when both x and z deltas are 0,
    vz when the y delta and the planar distance are both 0

    pSv0           origin
    pSv1           target
    pRot           receives the angles
    Front_dir_y    not used
 */
ULONG Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y);

/*
    rebuilds pEm->M and runs the Kami_rot05 spring physics on the single
    hair/cloth part 9, parented on part 0

    pEm    enemy work
 */
VOID Op_PartsSort00(ENEMY_WORK* pEm);

/*
    runs Kami_rot05 on the chain of parts 15..18 hanging from part 8, adding part
    8's neck yaw offset to the heading unless NECK_FLG_DISABLE is set; pEm->M is
    rebuilt unless EM_BE_ONE_SHOT is set

    pEm    enemy work
 */
VOID Op_PartsSort05(ENEMY_WORK* pEm);

/*
    as Op_PartsSort00, for part 15 parented on part 0, whose Workm is updated;
    pEm->M is rebuilt unless EM_BE_ONE_SHOT is set

    pEm    enemy work
 */
VOID Op_PartsSort06(ENEMY_WORK* pEm);

/*
    advances one hair/cloth part under parent matrix opw: takes Z and X angles
    from how far it lags two points, springs and damps the two free angles and
    rebuilds its Workm (also rewrites the player's part 8 Workm). the scalar
    parameters must stay SHORT

    pP_ptr, opw                hair/cloth part, parent world matrix
    jyu, jyu_x                 lag offset along y of the first / second lag point
    mg, mg_x                   y added to the first / second lag point
    ow, ow_x, air_u, air_u_x   spring strength ow * sin(angle - under) >> 12, damping divisor
    z_under, x_under, now_y    rest angle of the Z / X spring; heading y of the part
 */
VOID Kami_rot05(PARTS_W* pP_ptr, MATRIX* opw,
                SHORT jyu, SHORT mg, SHORT ow, SHORT air_u, SHORT z_under,
                SHORT jyu_x, SHORT mg_x, SHORT ow_x, SHORT air_u_x, SHORT x_under, SHORT now_y);

/*
    computes the Z-axis angle of the lag (rxz, ry): catan(rxz / -ry), plus 0x800
    when -ry is negative; for ry == 0 returns 0xC00 (rxz negative) or 0x1400

    rxz        lag in the horizontal plane
    ry         lag in y
    returns    angle
 */
SHORT W_rot(SHORT rxz, SHORT ry);

/*
    computes the X-axis angle of the lag (rxz, ry): catan(rxz / -ry), negated
    when -ry is negative; for ry == 0 returns 0x400 (rxz negative) or 0xC00

    rxz        lag in the horizontal plane
    ry         lag in y
    returns    angle
 */
SHORT W_rot_x(SHORT rxz, SHORT ry);

/*
    gives the room's pRbj motion records to the player and enemies as their room
    kan/seq data. a record's flag bits select the targets: the player by bit 0 (in
    EX Battle by bit 0 or 1 according to Player_life, in a special run by bit 31),
    then active G.pEnemy works by the higher bits
 */
VOID Rbj_set(VOID);

/*
    marks pEm's Em_set_flg bit as killed in Enemy_flg, or Enemy_flg2 once Stage_no
    reaches 3 or a special run (STAT_4TH_SURVIVOR) is active

    pEm    enemy work
 */
VOID Em_dead_flg_on(ENEMY_WORK* pEm);

/*
    allocates the work buffers of Aida's five vertex-blend groups from Mem_top

    pEm        enemy work
    Mem_top    first free address
    returns    next free address
 */
ULONG Aida_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    rebuilds the part matrices the groups use, blends Aida's five vertex-blend
    groups into part 0's TMD and draws it, and repeats with the mirror parts and
    matrix when a mirror is in view

    pEm    enemy work
 */
VOID Aida_Jh_move(ENEMY_WORK* pEm);

/*
    allocates the work buffer of Kg's single vertex-blend group (on part 2) from
    Mem_top

    pEm        enemy work
    Mem_top    first free address
    returns    next free address
 */
ULONG Kg_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blends Kg's vertex-blend group into part 2's TMD and draws that part

    pEm    enemy work
 */
VOID Kg_Jh_move(ENEMY_WORK* pEm);

/*
    allocates the Pl_jh_head vertex-blend work buffer from Mode (used as a
    memory-top address)

    pEm        enemy work
    Mode       first free address
    returns    next free address
 */
ULONG Pl_jh_init(ENEMY_WORK* pEm, ULONG Mode);

/*
    blends the Pl_jh_head vertices into pEm's part 0 and draws that part, and
    repeats with the mirror parts and matrix when a mirror is in view

    pEm    enemy work
 */
VOID Pl_jh_move(ENEMY_WORK* pEm);

/*
    lays out a vertex-blend group's seven SVECTOR work arrays from Mem_top and
    fills the originals (pH_parts' listed vertices plus each part offset, and the
    listed normals)

    pEm         enemy work
    pH_parts    part whose TMD holds the vertices
    pJhh        blend group
    Mem_top     first free address
    returns     next free address
 */
ULONG Jh_set(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh, ULONG Mem_top);

/*
    transforms a group's vertices/normals by each of its two parts' world matrices
    and writes the blend into pH_parts' TMD vertex and normal tables; JH_TBL.Per
    (ONE = all) is the weight of the Parts0_no result

    pEm         enemy work
    pH_parts    part whose TMD receives the blend
    pJhh        blend group
 */
VOID MulJh(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh);

/*
    draws part 0's GT3/GT4 polygons with an identity model matrix when pEm's
    position passes Hit_ck_point4 and DISP_OFF is clear

    pEm    enemy work
 */
VOID Aida_Jh_sort(ENEMY_WORK* pEm);

/*
    as Aida_Jh_sort for part pP_ptr, only when that part is present; part Be_flg
    bit 0x400 scales it by Size in its own frame, bit 0x2000 scales it about its
    position along the world axes

    pEm       enemy work
    pP_ptr    part to draw
 */
VOID Jh_sort(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif      // EM_SUB_H
