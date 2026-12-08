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

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\BYTECODE.H"

// PARTS_W.Free layout of a part driven by the neck/swing code in EM_SUB.C.  the field notes give
// the neck use; Kami_rot05 adds N_rot_y to the part's Cdir_z and N_rot_z to its Cdir_x
struct tagPARTS_NECK_FREE_WORK
{
    SHORT N_rot_y;        // extra y angle added to the part's Cdir_y
    SHORT N_rot_z;        // extra z angle added to the part's Cdir_z
    SHORT Add_dir_y;      // per-frame y turn step
    SHORT Add_dir_z;      // per-frame z turn step
    SHORT L_rot_y;        // y turn limit to each side
    SHORT L_rot_z;        // z turn limit to each side
    UCHAR Sce_add_dir_y;  // y turn step used instead when Neck_flg has NECK_FLG_SCE_SPEED
    UCHAR Sce_add_dir_z;  // z turn step used instead when Neck_flg has NECK_FLG_SCE_SPEED
};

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

// the motion word: Move_no, Move_cnt, Hokan_flg and Mplay_flg (low byte first) of ENEMY_WORK or
// PLAYER_WORK, stored as one 32-bit value.  no is the motion number, cnt the frame to start from and
// hokan the number of interpolation frames; Mplay_flg is stored as 0.  the parts are added, so an
// argument over 8 bits carries into the next byte
#define MOVE_WORD(no, cnt, hokan)   (((hokan) << 16) + ((cnt) << 8) + (no))
#define SET_MOVE_WORD(p, word)      (*(ULONG*)&(p)->Move_no = (word))
#define SET_MOVE(p, no, cnt, hokan) SET_MOVE_WORD(p, MOVE_WORD(no, cnt, hokan))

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
    SHORT Size;                 // uniform model scale, applied by Joint_trans2 while EM_BE_JOINT_EXTRA is set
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
    USHORT Sce_flg;            // sub-player/scripted-event movement flags, see the Sce_flg bits below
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
    CODE_PTR pTbefore_func;     // callback the GAME.C draw loop runs before Joint_trans2
    CODE_PTR pTafter_func;      // callback the GAME.C draw loop runs after the enemy is drawn
    SHORT Spd_base_x;           // base movement speed, x
    SHORT Spd_base_y;           // base movement speed, y
    SHORT Spd_base_z;           // base movement speed, z
    SHORT Kage_ofs;             // player shadow offset along the facing direction (GAME.C)
    ULONG Free[12];              // enemy-specific scratch area, reinterpreted per EMxx_FREE struct
    UCHAR Stride_pad[4];    // pads to EM_WORK_SIZE (0x248); never read
};

// Frame record at Bone_adr: null-position vector at +0x06 (vx at +0x06, vy at +0x08, vz at +0x0A)
typedef struct tagKAN_BONE_REC
{
    USHORT dummy00[3];  // +0x00 .. +0x05 not read by EM_SUB.C
    SVECTOR Null_pos;   // +0x06 vx, +0x08 vy, +0x0A vz
} KAN_BONE_REC;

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
    UCHAR Type;     // effect type byte for Esp_call, ESP_TYPE()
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

// licker (EM22 / EM24) work kept in the enemy's generic Free[] area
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
    USHORT Attribute;       // behavior bit flags, see EM22_ATTR_* (EM22.H) / EM24_ATTR_* (EM24.H)
    UCHAR At_cnt;           // attack-cooldown counter
    UCHAR Wep_no;           // current weapon-hit-zone number (Wep_blood_tbl index)
    UCHAR Wall_at;          // turn step applied while backing away from a wall
    UCHAR Wep_bak;          // no access found
    UCHAR Gun_area;         // current "gun area" distance state
    UCHAR Dm_eff_rtn;       // damage-effect routine step
    SHORT Dest_x;            // wall-target destination position, x
    SHORT Dest_y;            // wall-target destination position, y
    SHORT Dest_z;            // wall-target destination position, z
    SHORT Sca_ofs;           // SCA probe offset along x used for wall checks
    CODE_PTR Dm_eff_func;    // damage-effect callback, called each update while non-null
    UCHAR Tongue_cnt;       // tongue-attack counter: start delay frames, then index of the tongue segment being extended
    SCHAR Spd_x_add;         // signed per-frame increment added to Spd_x during the leap
    SHORT Spd_y_add;         // per-frame increment added to Spd_y during the leap (gravity)
    SHORT Ground_y;          // Pos_y saved when the leap starts; floor height landed back on
};

// Id of a blood-effect table row: effect id, and a bit that EM20, EM25, EM2E, EM33 and EM3A test to pick the spawn
#define BLOOD_ID_ON_PART    (1 << 7)    // spawn on the part matrix, not at a world position
#define BLOOD_ID_MASK       0x7F        // effect id

// enemy blood-effect table row with a direction value (blood_id_tbl of EM20, EM25, EM26, EM2F)
struct tagBLOOD_DIR_TBL
{
    UCHAR Id;       // effect id for Esp_call; EM20 and EM25: BLOOD_ID_ON_PART
    UCHAR Type;     // effect type byte for Esp_call, ESP_TYPE()
    USHORT Dir;     // EM20: random direction spread; EM26: offset added to the facing; not read by EM25, EM2F
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

// enemy blood-effect table row with a palette offset (blood_id_tbl of EM2E, EM33, EM3A, EM3B)
struct tagBLOOD_PAL_TBL
{
    UCHAR Id;       // effect id for Esp_call; BLOOD_ID_ON_PART (EM3B masks it off)
    UCHAR Type;     // effect type byte base for Esp_call, ESP_TYPE() (added to Pal)
    USHORT Pal;     // CLUT steps added to Type, ESP_TYPE(0, clut)
    USHORT Zoom;    // blood-decal scale/zoom for Esp_call
};

struct tagDM_ESP
{
    SHORT X;        // effect local position offset, x
    SHORT Y;        // effect local position offset, y
    SHORT Z;        // effect local position offset, z
    SHORT Dir_y;    // direction offset added to the enemy's Cdir_y
    ULONG Parts;    // body-part/joint index this effect is drawn against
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

struct JH_TBL
{
    USHORT Point;   // index into the part's TMD vertex and normal tables
    USHORT Per;     // weight of the Parts0_no result (0x1000 scale; 0x1000 = Parts0_no only, 0 = Parts1_no only)
};

// one vertex-blend group between two body parts; Jh_set fills the work pointers at run time
struct JH_HEAD
{
    UCHAR Parts0_no;       // part whose world matrix transforms set 0
    UCHAR Parts1_no;       // part whose world matrix transforms set 1
    USHORT Vn_num;         // vertex count
    SVECTOR* p0Vec;        // set 0 transformed vertices
    SVECTOR* p0Nor;        // set 0 transformed normals
    SVECTOR* p0Ovec;       // set 0 original vertices (TMD vertices plus Parts0_off)
    SVECTOR* p0Onor;       // original normals, used for both sets
    SVECTOR Parts0_off;    // set 0 vertex offset
    SVECTOR* p1Vec;        // set 1 transformed vertices
    SVECTOR* p1Nor;        // set 1 transformed normals
    SVECTOR* p1Ovec;       // set 1 original vertices (TMD vertices plus Parts1_off)
    SVECTOR* p1Onor;       // neither Jh_set nor MulJh uses it
    SVECTOR Parts1_off;    // set 1 vertex offset
    JH_TBL* pJh;           // per-vertex blend table
};

// one VRAM rectangle copy for Tex_Ani_move; pages are 64 VRAM pixels wide and are counted from
// G.pEm's Tpage
struct TEX_MOVE_DATA
{
    UCHAR Mo_u;         // source rect x within the source page
    UCHAR Mo_v;         // source rect y
    UCHAR Mo_w;         // source rect width
    UCHAR Mo_h;         // source rect height
    UCHAR Moto_tpage;   // source page offset
    UCHAR Saki_tpage;   // destination page offset
    UCHAR Sa_u;         // destination x within the destination page
    UCHAR Sa_v;         // destination y
};

struct tagTEX_MOVE_SEQ
{
    UCHAR Tbl_no;    // TEX_MOVE_DATA row index for this step, 0xFF terminates the sequence
    UCHAR Timer;     // number of frames to hold this step before advancing
};

// Externs

extern JH_HEAD Aida_jh0_head;       // Aida vertex-blend head, group 0
extern JH_HEAD Aida_jh1_head;       // Aida vertex-blend head, group 1
extern JH_HEAD Aida_jh2_head;       // Aida vertex-blend head, group 2
extern JH_HEAD Aida_jh4_head;       // Aida vertex-blend head, group 4
extern JH_HEAD Aida_jh5_head;       // Aida vertex-blend head, group 5

// pointer into Free[], offset 4 bytes in, where this overlay's EMxx_FREE struct actually starts
#define ENEMY_FREE(p) ((ULONG*)((UCHAR*)(p)->Free + 4))

// tagENEMY_WORK.Be_flg bits (shared slot with tagPLAYER_WORK.Be_flg)
#define EM_BE_ENABLED         (1UL << 0 )  // master active/alive gate; set alone on spawn and on the new-game player, cleared to fully deactivate, tested before processing an enemy slot
#define EM_BE_DYING           (1UL << 1 )  // set by death and similar sequences; Oba_ck_hit and Oba_ck_only skip a pair if either work has it
#define EM_BE_FALLING         (1UL << 2 )  // while set, Oba_ck_hit never pushes this work (as its pEm2); it can still push others
#define SC_AT                 (1UL << 3 )  // Sca_ck_em skips the scenery collision check while set
// bits 4-5: no use found
#define EM_BE_OBJ_INTERACT    (1UL << 6 )  // Oma object-model collision checks return early while set
// bits 7-9: no use found
#define KAGE_MASK             (1UL << 10)  // hides the shadow: passed to MulKage as (Be_flg & bit) >> EM_BE_SHADOW_SHIFT, and a nonzero Flg clears the drawn bit
#define EM_BE_SHADOW_SHIFT    9            // brings KAGE_MASK down to the MulKage Flg value
#define EM_BE_JOINT_EXTRA     (1UL << 11)  // Joint_trans2 scales the model uniformly by Size while set
#define EM_BE_GRAPPLE_OK      (1UL << 12)  // Oba_ck_hit and Oba_ck_only skip a pair when both works have it
#define EM_BE_SND_RELATED     (1UL << 13)  // Snd_se_enem adds 0x10 to the sound number; ESP_R.C also picks another stage sound
#define EM_BE_TERRAIN         (1UL << 14)  // set in SCA.C when its check moves the work in z; cleared by Sca_ck_em (OBA.C)
// bit 15: no use found
#define EM_BE_NO_STUCK_EFFECT (1UL << 16)  // PL_WEP2.C spawns no effect where its projectile sticks into the work
#define EM_BE_SCRIPTED        (1UL << 17)  // set by Sce_Move (SCE_AT.C) when it displaces the work; no test found
#define EM_BE_ONE_SHOT        (1UL << 18)  // Op_PartsSort05/06 skip rebuilding M from Cdir while set
// bit 19: DISP_OFF (DEF\SCENARIO.H), shared with the object models: hides the model; Aida_Jh_sort and
// Jh_sort draw nothing, and Joint_trans2 passes only parts with Be_flg bit 12 or 15 to its drawing routine
#define EM_BE_EM37_STATE      (1UL << 20)  // toggled by EM37.C; Oba_ck_hit also limits the push-out when the pushing work (its pEm1) has it
// bit 21: no use found
// bits 22-23: a 2-bit number, the CLUT of the blood/hit effects spawned on the work, read as
// (Be_flg >> EM_BE_EFF_CLUT_SHIFT) & ESP_TYPE(0, 3)
#define EM_BE_EFF_CLUT_LO     (1UL << 22)  // low bit of the effect CLUT number
#define EM_BE_EFF_CLUT_HI     (1UL << 23)  // high bit of the effect CLUT number
#define EM_BE_EFF_CLUT_SHIFT  19           // brings the number down to the CLUT field of an effect type byte
#define EM_BE_SUPER_TRANS     (1UL << 24)  // with EM_BE_SUPER_MATRIX, Joint_trans2 also passes the translation through pSuper
#define EM_BE_SUPER_MATRIX    (1UL << 25)  // Joint_trans2 and Oba_set_ofs compose the work's rotation with the pSuper matrix
// bits 26-28: hit parts of a weapon target, tested against W_at_ck (PL_WEP.C)
#define EM_BE_HIT_PART0       (1UL << 26)  // hit part 0; SPL_AUTO.C also tests it before shooting at a downward aim
#define EM_BE_HIT_PART1       (1UL << 27)  // hit part 1
#define EM_BE_HIT_PART2       (1UL << 28)  // hit part 2; PL_WEP2.C can set Damage_no 2 only while it is set
#define EM_BE_HIT_PART_MASK   (EM_BE_HIT_PART0 | EM_BE_HIT_PART1 | EM_BE_HIT_PART2)
#define EM_BE_HIT_PART_SHIFT  26           // shift that brings the field down to the W_at_ck bits
// bits 29-31: the gun joint-target index (Jtg_no), mirrored from Status_flg STATUS_FLG_AIM_MASK or set by Hand_ck
#define EM_BE_AIM_DOWN        (1UL << 29)  // Jtg_no 1
#define EM_BE_AIM_LEVEL       (1UL << 30)  // Jtg_no 2
#define EM_BE_AIM_UP          (1UL << 31)  // Jtg_no 4; EM10 code tests it on the player
#define EM_BE_AIM_MASK        (EM_BE_AIM_DOWN | EM_BE_AIM_LEVEL | EM_BE_AIM_UP)
#define EM_BE_AIM_SHIFT       29           // shift that brings the field down to Jtg_no

// tagENEMY_WORK.Type bits (high bits only -- the low 12 bits, 0xFFF, are a per-overlay motion sub-type code whose meaning differs by enemy and is not globally nameable)
#define EM_TYPE_AUTO_FLG   (1 << 10)  // partner works only: Spl_Init turns STAT_SUB_PLAYER on for it, Splc_ret sets it and Splc_sce clears it; enemy overlays use bit 10 for their own purposes
#define EM_TYPE_ROOTCK_OFF (1 << 12)  // set by SPL.C and Spl_Scenario; Root_ck then copies the target to Dest without routing
// bit 13 (0x2000): set by several enemy overlays; SPL_AUTO.C, PLAYER.C and EM10 target searches skip works that have it
#define EM_TYPE_SCE_FLG    (1 << 14)  // scripted work: set for script control and by many enemy overlays during or after init; Root_ck does no routing while set
#define EM_TYPE_STOP_FLG   (1 << 15)  // GAME.C skips the work's routine while set and target searches skip it; no code in Bio2\prog sets it

// Sce_flg bits (tagENEMY_WORK and tagPLAYER_WORK, shared slot -- sub-player/scripted-event movement state, SCE2.C/SPL_SCE.C)
#define R_LOCK              (1UL << 0)   // triggers Foot_set_pl(pEm, 0, 0) on every Spl_Scenario call
#define L_LOCK              (1UL << 1)   // triggers Foot_set_pl(pEm, 0, 1) on every Spl_Scenario call
#define SCE_FLG_LOOP_ON     (1UL << 2)   // holds the current sub-player movement step: blocks the Routine_0 re-arm in Plc_dest, holds Routine_2 at 1 instead of advancing to 2 in Spl_sce_mv00/04, and chains Routine_1 forward in Spl_sce04/05/07/08/09 instead of returning
#define M_Q                 (1UL << 3)   // runs a second Joint_move pass in Spl_sce_mv00/04 when the first pass hasn't reached its target yet
#define SCE_FLG_SKIP_GATE   (1UL << 4)   // paired with SCE_FLG_SKIP_TOGGLE: with both set, Spl_Scenario skips the Routine_1 dispatch for this call
#define SCE_FLG_SKIP_TOGGLE (1UL << 5)   // XORed every Spl_Scenario call; with SCE_FLG_SKIP_GATE also set, this makes the dispatch run only every other call
#define H_N                 (1UL << 6)   // forces Hokan_flg to 0 (no interpolation) instead of 7 at the start of Spl_sce_mv00/04
#define M_R                 (1UL << 7)   // reverse playback: the Joint_move direction in Spl_sce_mv00/04 (JOINT_REV when set), and the Spd_get R_flg in mv04
#define SCE_FLG_SPD_INIT    (1UL << 8)   // triggers one extra Spd_get call before the loop starts in Spl_sce_mv04

// tagENEMY_WORK.Status_flg bits (shared slot with tagPLAYER_WORK.Status_flg, see above)
#define STATUS_FLG_TAMA_CK   (1U << 0)   // set and cleared by PL_WEP2.C firing code, also set by PLAYER.C and STATUS.C
#define STATUS_FLG_JUST_HIT  (1U << 1)   // set by PLAYER.C damage routines
// bits 2-8: no use found
#define STATUS_FLG_BIT9      (1U << 9)   // cleared on the player by ROOM.C and OM.C; nothing found that sets or tests it
#define STATUS_FLG_BIT10     (1U << 10)  // cleared on the player by ROOM.C and OM.C; nothing found that sets or tests it
#define STATUS_FLG_ROOT_CK   (1U << 11)  // Root_ck sets it when the neck-to-neck line to the player is clear, else clears it
#define STATUS_FLG_NEAR_DEATH (1U << 12) // near-death state on the player path (PLAYER.C; ST_SUB00.C also clears it)
// bits 13-15 (STATUS_FLG_AIM_MASK): the 3-bit Jtg_no gun joint-target index, mirrored into the ENEMY_WORK.Be_flg EM_BE_AIM_* bits;
// pl_mv05_w1_t1/pl_mv_w2 (PL_WEP.C) only ever write it as one of the 3 single-bit states below (never a general 0-7 index)
#define STATUS_FLG_AIM_DOWN  (1U << 13) // 0x2000, Jtg_no 1 -- gun joint-target: aiming down (KEY_AIM_DOWN held)
#define STATUS_FLG_AIM_LEVEL (1U << 14) // 0x4000, Jtg_no 2 -- gun joint-target: level/neutral aim (neither KEY_AIM_UP nor KEY_AIM_DOWN held)
#define STATUS_FLG_AIM_UP    (1U << 15) // 0x8000, Jtg_no 4 -- gun joint-target: aiming up (KEY_AIM_UP held)
#define STATUS_FLG_AIM_MASK  (STATUS_FLG_AIM_DOWN | STATUS_FLG_AIM_LEVEL | STATUS_FLG_AIM_UP) // the whole Jtg_no field
#define STATUS_FLG_AIM_SHIFT 13          // shift that brings the field down to Jtg_no
#define STATUS_FLG_AIM_UP_NO 15          // bit number of STATUS_FLG_AIM_UP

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
#if defined(EM_SUB_TU_DIRECTION_CK_SHORT_ARGS)
SHORT Direction_ck(SHORT Hontai_x, SHORT Hontai_z, SHORT Target_x, SHORT Target_z);
#else
LONG Direction_ck(LONG Hontai_x, LONG Hontai_z, LONG Target_x, LONG Target_z);
#endif

/*
    turns pEm's Cdir_y toward the point (Vec_x,Vec_z) by Add_dir, snapping
    to it when within one step; a negative Add_dir turns toward the
    opposite direction, i.e. away from the point
 */
#if defined(EM_SUB_TU_GOTO00_ALT_DECL)
INT Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, INT Add_dir);
#else
VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);
#endif

/*
    returns the turn step toward (Vec_x,Vec_z) without applying it: 0 when
    the heading is within one step, else Add_dir or -Add_dir
 */
#if defined(EM_SUB_TU_GOTO00_CK_ALT_DECL)
INT Goto00_ck(VOID* pEm, LONG Vec_x, LONG Vec_z, INT Add_dir);
#else
LONG Goto00_ck(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);
#endif

/*
    as Goto00, turning toward the absolute direction Dir
 */
#if defined(EM_SUB_TU_GOTO01_ALT_DECL)
INT Goto01(ENEMY_WORK* pEm, INT Dir, SHORT Add_dir);
#else
VOID Goto01(ENEMY_WORK* pEm, SHORT Dir, SHORT Add_dir);
#endif

/*
    returns the turn step (0, Add_dir, or -Add_dir) needed to turn pEm's
    Cdir_y toward Dir, without applying it
 */
LONG Goto01_ck(ENEMY_WORK* pEm, LONG Dir, LONG Add_dir);

/*
    returns 0 when the direction from pV to pP lies in the cone from
    Hed_dir - Hani_dir (included) to Hed_dir + Hani_dir (excluded), else 1
 */
#if defined(EM_SUB_TU_DIR_POS_CK_ALT_DECL)
INT Dir_pos_ck(VECTOR* pV, VECTOR* pP, INT Hed_dir, SHORT Hani_dir);
#else
LONG Dir_pos_ck(VECTOR* pV, VECTOR* pP, SHORT Hed_dir, SHORT Hani_dir);
#endif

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
#if defined(EM_SUB_TU_CDIR_CK_ALT_DECL)
INT Cdir_ck(VOID* pEm, VOID* pT);
#else
UCHAR Cdir_ck(ENEMY_WORK* pEm, ENEMY_WORK* pT);
#endif

/*
    as Cdir_ck, but compares pT's Cdir_y against the direction from pEm to
    pT rather than pEm's own Cdir_y
 */
UCHAR Cdir_ck2(ENEMY_WORK* pEm, ENEMY_WORK* pT);

/*
    returns 1 when G.Key_trg has any of the aim, run, aim-fire or direction
    key bits set, else 0
 */
#if defined(EM_SUB_TU_GACHA_CH_ALT_DECL)
INT Gacha_ch(VOID);
#else
ULONG Gacha_ch(VOID);
#endif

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
    point (rotated by its Cdir_y), and copies that Base_pos into pEm.
    R_flg is JOINT_FWD or JOINT_REV
 */
VOID Set_base_pos(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    sets pEm->Pos to its Base_pos plus the motion frame's null point rotated
    by pEm->Cdir_y; the frame is picked from G.pEm's motion counters.
    R_flg is JOINT_FWD or JOINT_REV
 */
VOID Null_pos_set(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    fills pSv with the null-point vector of the Kan/Seq frame selected by
    G.pEm's Move_no and Move_cnt (counted from the end of the sequence when
    R_flg is JOINT_REV), skipping entries flagged 0x8000
 */
VOID get_null_pos(SVECTOR* pSv, ULONG R_flg, ULONG Kan, ULONG Seq);

/*
    reads the current frame's motion vector, sets pEm->Spd to its change
    from Spd_base and keeps it as the new Spd_base. On frame 0 the base
    starts at zero or, with R_flg JOINT_REV (reverse playback), at this vector plus
    the sequence's first listed frame. The final packed store ORs the
    sign-extended x into the word, so a negative x leaves Spd_base_y at -1
 */
VOID Spd_get(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG R_flg);

/*
    returns the next pseudo-random byte, advancing G.Random
 */
#if defined(EM_SUB_TU_RND_ALT_DECL)
INT Rnd(VOID);
#else
UCHAR Rnd(VOID);
#endif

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
#if defined(EM_SUB_TU_ALT_DECL)
INT Texture_Move(MODEL_WORK* pMw, INT tex_page, ULONG mvmu, INT clut_plus);
#else
VOID Texture_Move(MODEL_WORK* pMw, USHORT tex_page, ULONG mvmu, SHORT clut_plus);
#endif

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
#if defined(EM_SUB_TU_ALT_DECL)
INT Rot_neck_em(ENEMY_WORK* pPm, INT Cdir_y);
#else
VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y);
#endif

/*
    as Rot_neck_em, but only returns the updated neck yaw offset through
    *pDir, leaving the part's matrix alone; *pDir is untouched when neck
    rotation is disabled
 */
VOID Rot_neck_em_n(ENEMY_WORK* pPm, SHORT Cdir_y, SHORT* pDir);

/*
    computes the yaw (pRot->vy) and pitch (pRot->vz) from point pSv0 to
    point pSv1; vx is not written, Front_dir_y is not used, and no value is
    returned despite the ULONG type (the callers ignore it). vy is left
    unwritten when both x and z deltas are 0, vz when the y delta and the
    planar distance are both 0
 */
ULONG Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y);

/*
    rebuilds pEm->M and runs the Kami_rot05 spring physics on the single
    hair/cloth part 9, parented on part 0
 */
VOID Op_PartsSort00(ENEMY_WORK* pEm);

/*
    runs Kami_rot05 on the chain of parts 15..18 hanging from part 8,
    adding part 8's neck yaw offset to the heading unless NECK_FLG_DISABLE
    is set; pEm->M is rebuilt unless EM_BE_ONE_SHOT is set
 */
VOID Op_PartsSort05(ENEMY_WORK* pEm);

/*
    as Op_PartsSort00, for part 15 parented on part 0, whose Workm is
    updated; pEm->M is rebuilt unless EM_BE_ONE_SHOT is set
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
    pEm's position passes Hit_ck_point4 and DISP_OFF is clear
 */
VOID Aida_Jh_sort(ENEMY_WORK* pEm);

/*
    as Aida_Jh_sort for part pP_ptr, only when that part is present; part
    Be_flg bit 0x400 scales it by Size in its own frame, bit 0x2000 scales
    it about its position along the world axes
 */
VOID Jh_sort(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif // EM_SUB_H
