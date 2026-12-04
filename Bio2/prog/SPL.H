/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL.H
 */
#ifndef SPL_H
#define SPL_H
#include "DEF\TYPES.H"
#include "EM_SUB.H"

// declared only: no code uses this type
struct tagSUBPLAY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR Work_no;
    UCHAR At_em_no;
    USHORT At_em_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    ULONG Sca_info;
    SCA_DATA* pSca_hit_data;
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    SHORT Spd_x;
    SHORT Spd_y;
    SHORT Spd_z;
    UCHAR In_screen;
    UCHAR Model_Tex_type;
    UCHAR Move_no;
    UCHAR Move_cnt;
    UCHAR Hokan_flg;
    UCHAR Mplay_flg;
    UCHAR Root_ck_cnt;
    CHAR D_life_u;
    CHAR D_life_c;
    CHAR D_life_d;
    USHORT Status_flg;
    SHORT Life;
    SHORT Timer0;
    SHORT Timer1;
    SHORT Fpos_x;
    SHORT Fpos_y;
    SHORT Fpos_z;
    SHORT Max_life;
    SHORT Base_pos_x;
    SHORT Base_pos_y;
    SHORT Base_pos_z;
    CHAR Timer2;
    SCHAR Timer3;
    ULONG* pKage_work;
    SHORT Neck_point_x;
    SHORT Neck_point_y;
    SHORT Neck_point_z;
    SHORT Size;
    ULONG* pNow_seq;
    ULONG* pSeq_t_ptr;
    ULONG* pSub0_kan_t_ptr;
    ULONG* pSub0_seq_t_ptr;
    ULONG* pSub1_kan_t_ptr;
    ULONG* pSub1_seq_t_ptr;
    ULONG* pRoom_kan_t_ptr;
    ULONG* pRoom_seq_t_ptr;
    PARTS_W* pSin_parts_ptr;
    ULONG* pParts_tmd;
    ULONG* pParts_packet;
    ULONG* pM_char_ptr;
    ULONG* pM_option_tmd;
    ULONG* pM_option_packet;
    ULONG* pM_Kage_work;
    ULONG* pEnemy_ptr;
    ULONG* pEnemy_neck;
    ULONG* pSa_dat;
    UCHAR Neck_flg;
    UCHAR Neck_no;
    SHORT Ground;
    SHORT Dest_x;
    SHORT Dest_z;
    USHORT Down_cnt;
    UCHAR At_hit_flg;
    UCHAR Set_flg_no;
    USHORT Sce_flg;
    UCHAR Em_set_flg;
    UCHAR Model_type;
    USHORT Damage_flg;
    UCHAR Damage_no;
    UCHAR Damage_cnt;
    SHORT Sce_free0;
    SHORT Sce_free1;
    SHORT Sce_free2;
    SHORT Sce_free3;
    SHORT Spl_flg;
    SHORT Parts0_pos_y;
    SCA_DATA* pT_xz;
    OBJ_MODEL_WORK* pOn_om;
    ULONG nOba;
    UCHAR Attw_timer;
    UCHAR Attw_seq_no;
    SHORT Eff_at_r;
    ULONG L_pl;
    ULONG L_spl;
    SHORT Dir_spl;
    CHAR Se_type;
    UCHAR Area_no;
    ULONG Tmp_routine;
    ULONG* pDamage_work;
    CODE_PTR pTbefore_func;
    CODE_PTR pTafter_func;
    SHORT Spd_base_x;
    SHORT Spd_base_y;
    SHORT Spd_base_z;
    SHORT Kage_ofs;
};

// only the SPL_FREE typedef (DEF\TYPES.H) names this struct; no code uses it or its fields.
// the sub-player AI reads the scratch area through SPL_FREE_WORK below
struct tagSPL_FREE
{
    SHORT Dest_x;           // no use found
    SHORT Dest_z;           // no use found
    USHORT Move_flg;        // no use found
    USHORT Dest_ll;         // no use found
    SHORT Sake_dir;         // no use found
    UCHAR Em_pos_flg;       // no use found
    SHORT Sake_timer;       // no use found
    SHORT Back_spd;         // no use found
};

/*
    Named view of ENEMY_WORK.Free[12] (48 bytes) used as AI scratch by the
    Spl / Aida / Sherry routines. Access through SPL_FREE(pEm).
*/
struct SPL_FREE_WORK
{
    ULONG Step;             // Free[0]; Aida_mv08 takes the low halfword as its heading (Oma_Spl_updown_ck stores Cdir_y there)
    SHORT Goal_x;           // Free[1] low word: route goal x
    SHORT Goal_z;           // Free[1] high word: route goal z
    USHORT Flg;             // Free[2] low word: bits 0-1 goal mode (Spl_Root_ck_sys), 0x1000 wall-avoid turn,
                            // 0x2000 set when the goal is over 8000 away (Sherry), 0x4000 set by Aida_mv05_w1_t0
                            // and on a shot hit, cleared when a shot starts, 0x8000 move type just changed
    USHORT Dist;            // Free[2] high word: XZ distance to the route goal
    SHORT Turn_dir;         // Free[3] low word: heading of the wall-avoid turn
    UCHAR Turn_sub;         // Free[3] byte 2: no use found
    UCHAR Blink;            // Free[3] byte 3: At_em_flg bit 15 frame counter (Spl_Auto)
    SHORT Timer4;           // Free[4] low word: blocked-frame count, then wall-avoid turn frames left
    SHORT Timer4_hi;        // Free[4] high word: no use found
    UCHAR Free5_b0;         // Free[5] byte 0: no use found
    UCHAR Free5_b1;         // Free[5] byte 1: no use found
    UCHAR Cool;             // Free[5] byte 2: cool-down frames after a shot sequence, counted down by Spl_Auto
    UCHAR Free5_b3;         // Free[5] byte 3: no use found
    ULONG Free6[6];         // Free[6..11]: no use found
};

#define SPL_FREE(p)     ((SPL_FREE_WORK*)(p)->Free)

/*
    Motion word: Move_no (byte 0), Move_cnt (byte 1), Hokan_flg (byte 2), Mplay_flg (byte 3),
    set as one word store.
*/
#define SPL_SET_MOVE(p, v)     (*(ULONG*)&(p)->Move_no = (ULONG)(v))

// collision-box (Atd[0]) tables, indexed by Id - 0x40
typedef struct
{
    USHORT ofs_y[28];    // Atd Ofs_y/At_h basis
    USHORT at[28];       // Atd At_w/At_d/W/D size
} SPL_ATD_TBL;

// shadow size tables, indexed by Id - 0x40
typedef struct
{
    SHORT lo[28];    // low half of the Kage_work_set size argument
    SHORT hi[28];    // high half of the Kage_work_set size argument
} SPL_KAGE_TBL;

/*
    installs Spl as the move routine in G.Em_move_tbl entries 0x30-0x4B; the table is
    indexed by Id - 0x10, so these are enemy Ids 0x40-0x5B
*/
extern VOID Spl_set(VOID);

// Subpl_walk/back/dir/ato/run and Em4a_zobiparts_tbl are static tables in SPL_TBL.H (one copy per including file)

// doc comments for SPL.C's own (static) functions

/*
    Id 0x40: copies part 0's 32-byte local matrix (rotation and position) to part 0x10
*/
static VOID Spl_mv40(register ENEMY_WORK* pEm);

/*
    Id 0x42: runs Spl_chenge04
*/
static VOID Spl_mv42(register ENEMY_WORK* pEm);

/*
    Id 0x41/0x43: when Type bit 0x800 is set, clears it, exchanges the model pointers of
    parts 0xF and 0xB and shows part 0xB instead of 0xF; then runs Spl_chenge09 and
    Spl_chenge10
*/
static VOID Spl_mv41(register ENEMY_WORK* pEm);

/*
    Id 0x44/0x46: copies part 0's 32-byte local matrix to part 0xF, then runs Spl_chenge05
*/
static VOID Spl_mv44(register ENEMY_WORK* pEm);

/*
    Id 0x45/0x4F: runs Op_PartsSort06 while Common_flg bit 0xFF is set
*/
static VOID Spl_mv45(register ENEMY_WORK* pEm);

/*
    Id 0x47: runs Spl_chenge06
*/
static VOID Spl_mv47(register ENEMY_WORK* pEm);

/*
    Id 0x49: runs Spl_chenge07
*/
static VOID Spl_mv49(register ENEMY_WORK* pEm);

/*
    Id 0x48: runs Spl_chenge02
*/
static VOID Spl_mv48(register ENEMY_WORK* pEm);

/*
    Id 0x4A: runs Spl_chenge00 then Spl_chenge01
*/
static VOID Spl_mv4a(register ENEMY_WORK* pEm);

/*
    Id 0x4B: empty
*/
static VOID Spl_mv4b(register ENEMY_WORK* pEm);

/*
    Id 0x50/0x52/0x54/0x56/0x58/0x5A: when Zapping_flg bits 5 and 0xF are both clear and
    Type bit 0x100 is set, clears the bit and moves part 0's texture to Tpage + 2, CLUT
    Clut + 0x1E2
*/
static VOID Spl_mv50(register ENEMY_WORK* pEm);

/*
    Id 0x51/0x53/0x55/0x57/0x59/0x5B: runs Op_PartsSort05
*/
static VOID Spl_mv51(register ENEMY_WORK* pEm);

/*
    Id 0x4C/0x4D/0x4E: empty
*/
static VOID Spl_mv00(register ENEMY_WORK* pEm);

/*
    Routine_0 0: initialises the routine and motion state, neck settings (except Id 0x4B),
    and the collision box, shadow and Parts0_pos_y from per-Id tables, and sets Type bit
    0x1000. with Type bit 0x400, turns STAT_SUB_PLAYER on and clears bit 0x1000;
    otherwise sets Type bit 0x4000, sets Life and Max_life to -1, and for Ids
    0x41/0x43/0x45/0x4F turns STAT_SUB_PLAYER off. with Type bit 0x4000, selects
    Routine_0 4, Routine_1 6. ends by running Spl_in[Id - 0x40]
*/
static VOID Spl_Init(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    init for Id 0x40: hides part 15 (with Type bit 0x800, part 11 takes part 15's model
    and is shown), hides part 16 and places it at part 0, moves the textures of parts 0,
    9, 10, 12 and 13 to Tpage, CLUT Clut + 0x1E0, and runs Sa_parts_allmv on parts 0 and
    16 with the weight of their second morph block set to 0. with Type bit 0x200, runs it
    again with that weight 0x1000, shows part 16 and runs Spl_chenge08
*/
static VOID Spl_in40(register ENEMY_WORK* pEm);

/*
    init for Id 0x42: hides part 0xF; with Type bit 0x800, part 0xB takes part 0xF's model
    pointers and is shown
*/
static VOID Spl_in42(register ENEMY_WORK* pEm);

/*
    init for Id 0x41/0x43: Type bit 0x400 also sets bit 0x800. hides part 0xF; with bit
    0x800, clears it, exchanges the models of parts 0xF and 0xB and shows 0xB. attaches
    part 0x10 to part 0 (visible if Scenario_flg bit 0x50 is set), sets part 0 Be_flg bit
    0x4000, installs Aida_before/Aida_after and sets up Aida's vertex-blend buffers once
    (Type bit 0x80). with STAT_SUB_PLAYER, looks at the player, starts AI routine 0 and
    loads Life from the save data (Max_life 200). clears the SPL_FREE AI fields and
    D_life_u
*/
static VOID Spl_in41(register ENEMY_WORK* pEm);

/*
    init for Id 0x44/0x46: hides part 0xF and places it at part 0, moves the textures of
    parts 0, 9 and 0xC to Tpage + 1, CLUT Clut + 0x1E1, and runs Sa_parts_allmv on parts
    0 and 0xF with the weight of their first morph block set to 0. with Type bit 0x200,
    runs it again with that weight 0x1000, shows part 0xF and sets Type bit 0x100, which
    makes Spl_chenge05 run
*/
static VOID Spl_in44(register ENEMY_WORK* pEm);

/*
    init for Id 0x45/0x4F: with STAT_SUB_PLAYER, looks at the player, starts AI routine 0
    and loads Life from the save data (Max_life 200). clears the SPL_FREE AI fields and
    D_life_u, attaches part 0xF to part 0 with Be_flg 0x40, and shows it if Common_flg bit
    0xFF is set
*/
static VOID Spl_in45(register ENEMY_WORK* pEm);

/*
    init for Id 0x47/0x49: same as Spl_in42
*/
static VOID Spl_in47(register ENEMY_WORK* pEm);

/*
    init for Id 0x48: empty
*/
static VOID Spl_in48(register ENEMY_WORK* pEm);

/*
    init for Id 0x4A: hides the shadow and part 0x17; with Type bit 0x800, part 0xB takes
    part 0x17's model. then, for each Em4a_zobiparts_tbl pair: with Type bit 0x100 or
    0x200 set, the first part takes the second's model, the second is hidden and both
    bits are cleared; otherwise Late_set(1) is applied to both, their models are
    exchanged, the second gets the first's parent and matrix, and the first is set up for
    the Spl_chenge00 fade (Timer0 0, Attribute bit 1 set, Poly_rgb 0)
*/
static VOID Spl_in4a(ENEMY_WORK* pEm);

/*
    init for Id 0x4B: zeroes part 0's y position, disables neck rotation, starts
    Routine_0 4, Routine_1 0x14 (an empty scenario handler) and sets Be_flg bits 1 and 3
*/
static VOID Spl_in4b(register ENEMY_WORK* pEm);

/*
    init for Id 0x50/0x52/0x54/0x56/0x58: empty
*/
static VOID Spl_in50(register ENEMY_WORK* pEm);

/*
    init for Id 0x5A: sets part 0 Be_flg bit 0x4000, installs Pl_jh_move/Aida_after, sets
    up the Pl_jh_head vertex-blend buffers once, and clears SPL_FREE Flg, Timer4,
    Turn_dir, Blink and D_life_u
*/
static VOID Spl_in_jelly_hair(register ENEMY_WORK* pEm);

/*
    init for Id 0x51/0x53/0x55/0x57/0x59/0x5B: sets the positions of parts 0xF-0x12,
    zeroes their Cdir_y and Free[0..1], and sets Be_flg bits 0x41 on them
*/
static VOID Spl_in51(register ENEMY_WORK* pEm);

/*
    init for Id 0x4C/0x4D/0x4E: empty
*/
static VOID Spl_in00(register ENEMY_WORK* pEm);

/*
    damage routine dispatch: runs Spl_dm[Routine_1]
*/
static VOID Spl_Damage(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    die routine dispatch: runs Spl_die[Routine_1]
*/
static VOID Spl_Die(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    dead routine dispatch: runs Spl_dead[Routine_1]
*/
static VOID Spl_Dead(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    dead body: empty
*/
static VOID Spl_dead00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    while Type bit 0x200 is set, cross-fades every Em4a_zobiparts_tbl pair, one step per
    call (the call that ends the first phase also makes the first step of the second), by
    moving the two Poly_rgb values in opposite directions: Timer0 0 until the
    first part's colour reaches 0x404040 (then the models are exchanged), Timer0 1 until
    it reaches 0 (then bit 0x200 is cleared, the models are exchanged back, the colours
    swapped, the first part's Attribute bit 1 cleared and the second part hidden)
*/
static VOID Spl_chenge00(ENEMY_WORK* pEm);

/*
    copies the 32-byte local matrices of parts 8, 0xC, 0xD, 0xE, 9, 10 and 0xB to parts
    0x11, 0x12, 0xF, 0x13, 0x14, 0x15 and 0x16
*/
static VOID Spl_chenge01(ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and queues a VRAM copy of a 0x40 x 0x100 rectangle
    from x offset 0x80 to 0x40 relative to the Tpage position. no caller
*/
static VOID Spl_kizu00(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and takes every Em4a_zobiparts_tbl pair whose
    Timer0 is 0 or 1 through the end of the Spl_chenge00 fade in one call, setting the
    colours directly instead of stepping them. at the end it clears bit 0x100 again, not
    the bit 0x200 that Spl_chenge00 clears. no caller
*/
static VOID Spl_chenge03(ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves the textures of parts 0-3, 5, 6, 9, 10,
    0xC and 0xD to Tpage + 2, CLUT Clut + 0x1E2
*/
static VOID Spl_chenge02(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it, gives part 1 part 0x10's model, hides parts 0x10
    and 2-7, and moves to Tpage + 2, CLUT Clut + 0x1E2, the listed mouth and neck polygons
    of part 8 and the textures of parts 0, 9, 10, 0xC and 0xD
*/
static VOID Spl_chenge04(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves to Tpage + 2, CLUT Clut + 0x1E2, the
    textures of parts 0, 9 and 0xC and the listed mouth, neck and eye polygons of part 8
*/
static VOID Spl_chenge05(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves to Tpage + 2, CLUT Clut + 0x1E2, the
    textures of parts 9 and 0xC, the listed body polygons of part 0 and the listed face
    (kao) and head (atama) polygons of part 8
*/
static VOID Spl_chenge06(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves to Tpage + 2, CLUT Clut + 0x1E2, the
    textures of parts 1, 9, 10, 0xC and 0xD and listed polygons of part 0 (body and sub
    lists), parts 2 and 5 (mune lists) and part 8 (face)
*/
static VOID Spl_chenge07(register ENEMY_WORK* pEm);

/*
    moves to Tpage + 2, CLUT Clut + 0x1E2, the textures of parts 0, 9, 10, 0xC and 0xD and
    the listed mouth and neck polygons of part 8, without testing any Type bit. called by
    Spl_in40
*/
static VOID Spl_chenge08(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves the listed body polygons of part 0 and
    face polygons of part 8 to Tpage + 2, CLUT Clut + 0x1E2
*/
static VOID Spl_chenge09(register ENEMY_WORK* pEm);

/*
    as Spl_chenge09 with Type bit 0x200, longer body lists and a different body UV offset
*/
static VOID Spl_chenge10(register ENEMY_WORK* pEm);

/*
    empty function, unused
*/
static VOID Spl_chenge_null(ENEMY_WORK* pEm);

#endif // SPL_H
