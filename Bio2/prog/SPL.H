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

/*
    per-frame update of a Spl enemy: runs Spl_Root_ck_sys, then, unless its G.Stop_flg bit
    is set (0x40000000 for G.pEnemy[1], else 0x20000000), the Routine_0 handler, neck
    rotation, the per-Id Spl_mv handler, the Oba collision check and the SCA collision check
*/
extern VOID Spl(register ENEMY_WORK* pEm);

/*
    defined in EM_SUB.C: sets up the Pl_jh_head vertex-blend work arrays from address Mode
    and returns the next free address
*/
extern ULONG Pl_jh_init(register ENEMY_WORK* pEm, register ULONG Mode);

/*
    defined in EM_SUB.C: blends the Pl_jh_head vertices into part 0's model and draws it,
    again for the mirror image when one is in view
*/
extern VOID Pl_jh_move(register ENEMY_WORK* pEm);

/*
    installs Spl as the move routine in G.Em_move_tbl entries 0x30-0x4B; the table is
    indexed by Id - 0x10, so these are enemy Ids 0x40-0x5B
*/
extern VOID Spl_set(VOID);

extern ENEMY_WORK* pSpl_near_em[3];    // nearest 3 enemies found by the proximity scan
extern SHORT Em_dir[3];                // direction from the scanning enemy to each near enemy
extern USHORT Em_l[3];                 // distance to each near enemy (low 16 bits), same index as pSpl_near_em

// Subpl_walk/back/dir/ato/run and Em4a_zobiparts_tbl are static tables in SPL_TBL.H (one copy per including file)

extern VOID* Spl_routine_0[9];     // Spl's per-state routine dispatch table, indexed by Routine_0
extern VOID* Spl_mv[28];           // Spl's per-Id per-frame handlers, run after the routine handler, indexed by Id - 0x40
extern VOID* Spl_in[28];           // Spl's per-Id init dispatch table, indexed by Id - 0x40
extern CODE_PTR Spl_dm[4];         // Spl_Damage's dispatch table, indexed by Routine_1
extern CODE_PTR Spl_die[1];        // Spl_Die's dispatch table, indexed by Routine_1
extern VOID* Spl_dead[1];          // Spl_Dead's dispatch table, indexed by Routine_1

extern SHORT Spl_r_pos[2][6];      // two (length, angle, angle) triples for Spl_soba_pos_set (row 0 normal, row 1 Sherry)

/*
    declarations only: Bio2 has no definition of or reference to these _rom arrays. the
    Spl_chenge functions pass local literal tables to Texture_Move_GT3/GT4; byte 0 of each
    of those is the polygon count, followed by that many polygon indices. the byte counts
    noted below are the lengths of the local tables of the matching names.
*/
extern UCHAR Spl_kuchi3_rom[];                 // 33 bytes
extern UCHAR Spl_kuchi4_rom[];                 // 12 bytes
extern UCHAR Spl_kubi3_rom[];                  // 12 bytes
extern UCHAR Spl_kubi4_rom[];                  // 5 bytes
extern UCHAR Spl_chenge08_kubi3_rom[];         // 14 bytes
extern UCHAR Spl_chenge05_kuchi3_rom[];        // 26 bytes
extern UCHAR Spl_chenge05_kuchi4_rom[];        // 6 bytes
extern UCHAR Spl_chenge05_kubi3_rom[];         // 4 bytes
extern UCHAR Spl_chenge05_kubi4_rom[];         // 5 bytes
extern UCHAR Spl_chenge05_me3_rom[];           // 9 bytes
extern UCHAR Spl_chenge05_me4_rom[];           // 14 bytes
extern UCHAR Spl_chenge06_body3_rom[];         // 32 bytes
extern UCHAR Spl_chenge06_body4_rom[];         // 14 bytes
extern UCHAR Spl_chenge06_kao3_rom[];          // 12 bytes
extern UCHAR Spl_chenge06_kao4_rom[];          // 5 bytes
extern UCHAR Spl_chenge06_atama4_rom[];        // 10 bytes
extern UCHAR Spl_chenge07_body3_rom[];         // 67 bytes
extern UCHAR Spl_chenge07_body4_rom[];         // 36 bytes
extern UCHAR Spl_chenge07_kao3_rom[];          // 32 bytes
extern UCHAR Spl_chenge07_kao4_rom[];
extern UCHAR Spl_chenge07_sub3_rom[];
extern UCHAR Spl_chenge07_sub4_rom[];
extern UCHAR Spl_chenge07_mune3_rom[];         // 6 bytes
extern UCHAR Spl_chenge07_mune4_rom[];         // 6 bytes
extern UCHAR Spl_chenge09_body3_rom[];
extern UCHAR Spl_chenge09_body4_rom[];
extern UCHAR Spl_chenge09_kao3_rom[];
extern UCHAR Spl_chenge09_kao4_rom[];
extern UCHAR Spl_chenge10_body3_rom[];
extern UCHAR Spl_chenge10_body4_rom[];

// declarations only: Bio2 has no definition of or reference to these; Spl_Init uses local per-Id tables
extern SHORT Spl_init_parts0_y_rom[];
extern SHORT Spl_init_ofs_y_rom[];
extern USHORT Spl_init_at_rom[];
extern SHORT Spl_init_kage_lo_rom[];
extern SHORT Spl_init_kage_hi_rom[];

extern VOID Spl_dm00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);  // SPL_AUTO.C: Spl_dm[0,1]
extern VOID Spl_dm01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);  // SPL_AUTO.C: Spl_dm[2,3]
extern VOID Spl_die00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq); // SPL_AUTO.C: Spl_die[0]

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
