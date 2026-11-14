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

struct tagSPL_FREE
{
    SHORT Dest_x;           // destination x
    SHORT Dest_z;           // destination z
    USHORT Move_flg;        // movement state flags
    USHORT Dest_ll;         // squared distance to destination
    SHORT Sake_dir;         // avoidance direction
    UCHAR Em_pos_flg;       // enemy-position flag
    SHORT Sake_timer;       // avoidance timer
    SHORT Back_spd;         // backing-away speed
};

struct TEX_MOVE_DATA
{
    UCHAR Mo_u;         // source rect x offset (motion/origin "moto")
    UCHAR Mo_v;         // source rect y offset
    UCHAR Mo_w;         // source rect width
    UCHAR Mo_h;         // source rect height
    UCHAR Moto_tpage;   // source texpage
    UCHAR Saki_tpage;   // destination texpage
    UCHAR Sa_u;         // destination x offset
    UCHAR Sa_v;         // destination y offset
};

struct JH_TBL
{
    USHORT Point;   // vertex index into the part's vertex table
    USHORT Per;     // blend weight toward part1 (0x1000 scale; 0 = part0, 0x1000 = part1)
};

struct JH_HEAD
{
    UCHAR Parts0_no;       // part index of body 0
    UCHAR Parts1_no;       // part index of body 1
    USHORT Vn_num;         // vertex count
    SVECTOR* p0Vec;        // body 0 working vertex buffer (runtime pointer, zero in ROM)
    SVECTOR* p0Nor;        // body 0 working normal buffer (runtime pointer, zero in ROM)
    SVECTOR* p0Ovec;       // body 0 original vertex buffer (runtime pointer, zero in ROM)
    SVECTOR* p0Onor;       // body 0 original normal buffer (runtime pointer, zero in ROM)
    SVECTOR Parts0_off;    // body 0 vertex offset
    SVECTOR* p1Vec;        // body 1 working vertex buffer (runtime pointer, zero in ROM)
    SVECTOR* p1Nor;        // body 1 working normal buffer (runtime pointer, zero in ROM)
    SVECTOR* p1Ovec;       // body 1 original vertex buffer (runtime pointer, zero in ROM)
    SVECTOR* p1Onor;       // body 1 original normal buffer (runtime pointer, zero in ROM)
    SVECTOR Parts1_off;    // body 1 vertex offset
    JH_TBL* pJh;           // per-vertex blend table
};

/*
    Named view of ENEMY_WORK.Free[12] (48 bytes) used as AI scratch by the
    Spl / Aida / Sherry routines. Access through SPL_FREE(pEm).
*/
struct SPL_FREE_WORK
{
    ULONG Step;             // Free[0]
    SHORT Goal_x;           // Free[1] low word
    SHORT Goal_z;           // Free[1] high word
    USHORT Flg;             // Free[2] low word
    USHORT Dist;            // Free[2] high word
    SHORT Turn_dir;         // Free[3] low word
    UCHAR Turn_sub;         // Free[3] byte 2
    UCHAR Blink;            // Free[3] byte 3
    SHORT Timer4;           // Free[4] low word
    SHORT Timer4_hi;        // Free[4] high word
    UCHAR Free5_b0;         // Free[5] byte 0
    UCHAR Free5_b1;         // Free[5] byte 1
    UCHAR Cool;             // Free[5] byte 2
    UCHAR Free5_b3;         // Free[5] byte 3
    ULONG Free6[6];         // Free[6..11]
};

#define SPL_FREE(p)     ((SPL_FREE_WORK*)(p)->Free)

/*
    Motion word: Move_no (byte 0), Move_cnt (byte 1), Hokan_flg (byte 2), Mplay_flg (byte 3),
    set as one word store.
*/
#define SPL_SET_MOVE(p, v)     (*(ULONG*)&(p)->Move_no = (ULONG)(v))

/*
    per-frame update for a Spl/Aida/Sherry sub-player or enemy: route/root check, routine
    dispatch, neck rotation, motion for Id, object-hit check, stage-collision check
*/
extern VOID Spl(register ENEMY_WORK* pEm);

/*
    allocates and initialises the player jelly-hair head for the given mode
*/
extern ULONG Pl_jh_init(register ENEMY_WORK* pEm, register ULONG Mode);

/*
    blends and applies the player jelly-hair joint matrices
*/
extern VOID Pl_jh_move(register ENEMY_WORK* pEm);

/*
    installs Spl as the move routine for enemy Ids 0x30-0x4B
*/
extern VOID Spl_set(VOID);

extern ENEMY_WORK* pSpl_near_em[3];    // nearest 3 enemies found by the proximity scan
extern SHORT Em_dir[3];                // direction from the scanning enemy to each near enemy
extern USHORT Em_l[3];                 // distance to each near enemy, same index as pSpl_near_em

// Subpl_walk/back/dir/ato/run and Em4a_zobiparts_tbl are static tables in SPL_TBL.H (one copy per including file)

extern VOID* Spl_routine_0[9];     // Spl's per-state routine dispatch table, indexed by Routine_0
extern VOID* Spl_mv[28];           // Spl's per-Id motion dispatch table, indexed by Id - 0x40
extern VOID* Spl_in[28];           // Spl's per-Id init dispatch table, indexed by Id - 0x40
extern CODE_PTR Spl_dm[4];         // Spl_Damage's dispatch table, indexed by Routine_1
extern CODE_PTR Spl_die[1];        // Spl_Die's dispatch table, indexed by Routine_1
extern VOID* Spl_dead[1];          // Spl_Dead's dispatch table, indexed by Routine_1

extern SHORT Spl_r_pos[2][6];      // sub-player route target points (row 0 normal, row 1 Sherry)

/*
    ROM poly-id lists for the Spl_chenge family's Texture_Move_GT3/GT4 calls; each list's
    byte 0 is the poly count followed by that many poly ids. Unused: superseded by the
    inline literal copies local to Spl_chenge04/05/06/07/08/09/10.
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
extern UCHAR Spl_chenge07_mune3_rom[];         // 12 bytes
extern UCHAR Spl_chenge07_mune4_rom[];         // 7 bytes
extern UCHAR Spl_chenge09_body3_rom[];
extern UCHAR Spl_chenge09_body4_rom[];
extern UCHAR Spl_chenge09_kao3_rom[];
extern UCHAR Spl_chenge09_kao4_rom[];
extern UCHAR Spl_chenge10_body3_rom[];
extern UCHAR Spl_chenge10_body4_rom[];

// Spl_Init per-Id tables (parts0 y, ofs/at, kage lo/hi); per-array split not established from the binary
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
    copies part 0x10's matrix from part 0 (model swap for motion 0x40)
*/
static VOID Spl_mv40(register ENEMY_WORK* pEm);

/*
    motion 0x42: runs Spl_chenge04
*/
static VOID Spl_mv42(register ENEMY_WORK* pEm);

/*
    motion 0x41/0x43: swaps part 0xF/0xB TMD and packet pointers when the 0x800 type bit
    is set, then runs Spl_chenge09 and Spl_chenge10
*/
static VOID Spl_mv41(register ENEMY_WORK* pEm);

/*
    motion 0x44/0x46: copies part 0xF's matrix from part 0, then runs Spl_chenge05
*/
static VOID Spl_mv44(register ENEMY_WORK* pEm);

/*
    motion 0x45/0x4F: sorts the parts when the Common_flg 0xFF bit is set
*/
static VOID Spl_mv45(register ENEMY_WORK* pEm);

/*
    motion 0x47: runs Spl_chenge06
*/
static VOID Spl_mv47(register ENEMY_WORK* pEm);

/*
    motion 0x49: runs Spl_chenge07
*/
static VOID Spl_mv49(register ENEMY_WORK* pEm);

/*
    motion 0x48: runs Spl_chenge02
*/
static VOID Spl_mv48(register ENEMY_WORK* pEm);

/*
    motion 0x4A: runs Spl_chenge00 then Spl_chenge01
*/
static VOID Spl_mv4a(register ENEMY_WORK* pEm);

/*
    motion 0x4B: empty
*/
static VOID Spl_mv4b(register ENEMY_WORK* pEm);

/*
    motion 0x50/0x52/0x54/0x56/0x58/0x5A/0x5C/0x5E: retextures a part when not zapped
    and the 0x100 type bit is set
*/
static VOID Spl_mv50(register ENEMY_WORK* pEm);

/*
    motion 0x51/0x53/0x55/0x57/0x59/0x5B/0x5D/0x5F: sorts the parts
*/
static VOID Spl_mv51(register ENEMY_WORK* pEm);

/*
    motion 0x4C/0x4D/0x4E: empty
*/
static VOID Spl_mv00(register ENEMY_WORK* pEm);

/*
    initialises a Spl/Aida/Sherry enemy: joint model, attack distance, shadow, life and
    type bits from the per-Id tables, then runs Spl_in[Id - 0x40]
*/
static VOID Spl_Init(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Spl's init body (Id 0x40): swaps part pointers, repositions and rotates a part,
    retextures several parts, and runs Spl_chenge08 when the 0x200 type bit is set
*/
static VOID Spl_in40(register ENEMY_WORK* pEm);

/*
    Spl's init body (Id 0x42): swaps parts 0xF/0xB pointers when the 0x800 type bit is set
*/
static VOID Spl_in42(register ENEMY_WORK* pEm);

/*
    Aida's init body (Id 0x41/0x43): swaps part pointers, places part 0x10, sets neck/life
    when the sub-player flag is set, and clears the SPL_FREE scratch fields
*/
static VOID Spl_in41(register ENEMY_WORK* pEm);

/*
    init body (Id 0x44/0x46): repositions/rotates part 0xF from part 0, retextures parts,
    and triggers the 0x200-type texture swap
*/
static VOID Spl_in44(register ENEMY_WORK* pEm);

/*
    init body (Id 0x45/0x4F): sets neck/life for the sub-player, repositions part 0xF, and
    sets its visibility flag from Common_flg
*/
static VOID Spl_in45(register ENEMY_WORK* pEm);

/*
    init body (Id 0x47): swaps parts 0xF/0xB pointers when the 0x800 type bit is set
*/
static VOID Spl_in47(register ENEMY_WORK* pEm);

/*
    init body (Id 0x48): empty
*/
static VOID Spl_in48(register ENEMY_WORK* pEm);

/*
    init body (Id 0x4A): clears the kage/part 0x17 flags, swaps parts 0xB/0xC, then either
    copies or exchanges each Em4a_zobiparts_tbl part pair depending on the type's form bits
*/
static VOID Spl_in4a(ENEMY_WORK* pEm);

/*
    init body (Id 0x4B): resets part 0's y position and the neck/routine state
*/
static VOID Spl_in4b(register ENEMY_WORK* pEm);

/*
    init body (Id 0x50..0x5E): empty
*/
static VOID Spl_in50(register ENEMY_WORK* pEm);

/*
    marks the body part as jelly-hair and hooks Pl_jh_move/Aida_after, clearing the
    SPL_FREE scratch fields
*/
static VOID Spl_in_jelly_hair(register ENEMY_WORK* pEm);

/*
    init body (Id 0x51..0x5F): repositions and re-flags parts 0xF-0x12
*/
static VOID Spl_in51(register ENEMY_WORK* pEm);

/*
    init body (Id 0x4C/0x4D/0x4E): empty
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
    cross-fades a Em4a_zobiparts_tbl part pair's TMD/packet pointers and colour when the
    0x200 type bit is set
*/
static VOID Spl_chenge00(ENEMY_WORK* pEm);

/*
    copies matrices between head/limb part pairs
*/
static VOID Spl_chenge01(ENEMY_WORK* pEm);

/*
    draws a wound sprite for the current Tpage when the 0x100 type bit is set
*/
static VOID Spl_kizu00(register ENEMY_WORK* pEm);

/*
    reverse of Spl_chenge00 for the 0x100 type bit
*/
static VOID Spl_chenge03(ENEMY_WORK* pEm);

/*
    retextures several parts when the 0x100 type bit is set
*/
static VOID Spl_chenge02(register ENEMY_WORK* pEm);

/*
    retextures mouth/neck polygons and swaps parts 0x10/1 when the 0x100 type bit is set
*/
static VOID Spl_chenge04(register ENEMY_WORK* pEm);

/*
    retextures mouth/neck/eye polygons when the 0x100 type bit is set
*/
static VOID Spl_chenge05(register ENEMY_WORK* pEm);

/*
    retextures body/face/head polygons when the 0x100 type bit is set
*/
static VOID Spl_chenge06(register ENEMY_WORK* pEm);

/*
    retextures body/chest/face/sub polygons when the 0x100 type bit is set
*/
static VOID Spl_chenge07(register ENEMY_WORK* pEm);

/*
    retextures mouth/neck polygons unconditionally (follow-up to Spl_chenge04)
*/
static VOID Spl_chenge08(register ENEMY_WORK* pEm);

/*
    retextures body/face polygons when the 0x100 type bit is set
*/
static VOID Spl_chenge09(register ENEMY_WORK* pEm);

/*
    retextures body/face polygons when the 0x200 type bit is set
*/
static VOID Spl_chenge10(register ENEMY_WORK* pEm);

/*
    empty function, unused
*/
static VOID Spl_chenge_null(ENEMY_WORK* pEm);

#endif // SPL_H
