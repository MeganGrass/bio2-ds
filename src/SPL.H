/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SPL.H
 */

#ifndef SPL_H
#define SPL_H

#include "TYPES.H"

#include "EM_SUB.H"

#define SplFree(p)          ((SPL_FREE_WORK*)(p)->Free)  // p: ENEMY_WORK*; its Free area as SPL_FREE_WORK

typedef struct SPL_FREE
{
    SHORT Dest_x;           // unused
    SHORT Dest_z;           // unused
    USHORT Move_flg;        // unused
    USHORT Dest_ll;         // unused
    SHORT Sake_dir;         // unused
    UCHAR Em_pos_flg;       // unused
    SHORT Sake_timer;       // unused
    SHORT Back_spd;         // unused
} SPL_FREE;

typedef struct SPL_FREE_WORK
{
    ULONG Step;             // Free[0]; low halfword is the heading Aida_mv08 copies to Cdir_y
    SHORT Goal_x;           // Free[1] low word: route goal x
    SHORT Goal_z;           // Free[1] high word: route goal z
    USHORT Flg;             // Free[2] low word: bits 0-1 goal mode, 0x1000 wall-avoid turn, 0x2000 far from goal, 0x4000 shot, 0x8000 move type changed
    USHORT Dist;            // Free[2] high word: XZ distance to the route goal
    SHORT Turn_dir;         // Free[3] low word: heading of the wall-avoid turn
    UCHAR Turn_sub;         // Free[3] byte 2: unused
    UCHAR Blink;            // Free[3] byte 3: frames with At_em_flg bit 15 set (bits 0-6), bit 7 set above 60
    SHORT Timer4;           // Free[4] low word: blocked-frame count, then wall-avoid turn frames left
    SHORT Timer4_hi;        // Free[4] high word: unused
    UCHAR Free5_b0;         // Free[5] byte 0: unused
    UCHAR Free5_b1;         // Free[5] byte 1: unused
    UCHAR Cool;             // Free[5] byte 2: frames before the next shot, counted down by Spl_Auto
    UCHAR Free5_b3;         // Free[5] byte 3: unused
    ULONG Free6[6];         // Free[6..11]: unused
} SPL_FREE_WORK;

typedef struct
{
    USHORT ofs_y[28];       // per Id - 0x40: Atd[0] Ofs_y (negated) and At_h are this times 18
    USHORT at[28];          // per Id - 0x40: Atd[0] At_w, At_d, W and D
} SPL_ATD_TBL;

typedef struct
{
    SHORT lo[28];           // per Id - 0x40: low half of the Kage_work_set size argument
    SHORT hi[28];           // per Id - 0x40: high half of the Kage_work_set size argument
} SPL_KAGE_TBL;

/*
    per-frame update of a Spl enemy: root check, then, unless frozen by G.Stop_flg
    (STOP_SPL for G.pEnemy[1], else STOP_EM), the Routine_0 handler, neck rotation,
    Spl_mv[Id - 0x40], Oba and SCA collision checks (SCA_SHERRY for Ids 0x45/0x4F,
    else SCA_SPL)

    pEm       enemy work
 */
VOID Spl(register ENEMY_WORK* pEm);

/*
    update for Id 0x40: copies part 0's 32-byte local matrix (rotation and position)
    to part 0x10

    pEm       enemy work
 */
static VOID Spl_mv40(register ENEMY_WORK* pEm);

/*
    update for Id 0x42: runs Spl_chenge04

    pEm       enemy work
 */
static VOID Spl_mv42(register ENEMY_WORK* pEm);

/*
    update for Id 0x41/0x43: when Type bit 0x800 is set, clears it, exchanges the model
    pointers of parts 0xF and 0xB and shows part 0xB instead of 0xF; then runs
    Spl_chenge09 and Spl_chenge10

    pEm       enemy work
 */
static VOID Spl_mv41(register ENEMY_WORK* pEm);

/*
    update for Id 0x44/0x46: copies part 0's 32-byte local matrix to part 0xF, then runs
    Spl_chenge05

    pEm       enemy work
 */
static VOID Spl_mv44(register ENEMY_WORK* pEm);

/*
    update for Id 0x45/0x4F: runs Op_PartsSort06 while COMMON_FLG_255 is set

    pEm       enemy work
 */
static VOID Spl_mv45(register ENEMY_WORK* pEm);

/*
    update for Id 0x47: runs Spl_chenge06

    pEm       enemy work
 */
static VOID Spl_mv47(register ENEMY_WORK* pEm);

/*
    update for Id 0x49: runs Spl_chenge07

    pEm       enemy work
 */
static VOID Spl_mv49(register ENEMY_WORK* pEm);

/*
    update for Id 0x48: runs Spl_chenge02

    pEm       enemy work
 */
static VOID Spl_mv48(register ENEMY_WORK* pEm);

/*
    update for Id 0x4A: runs Spl_chenge00, then Spl_chenge01

    pEm       enemy work
 */
static VOID Spl_mv4a(register ENEMY_WORK* pEm);

/*
    update for Id 0x4B: empty

    pEm       enemy work
 */
static VOID Spl_mv4b(register ENEMY_WORK* pEm);

/*
    update for Id 0x50/0x52/0x54/0x56/0x58/0x5A: when ZAPPING_EVENT_5 and
    ZAPPING_EVENT_15 are both clear and Type bit 0x100 is set, clears the bit and moves
    part 0's texture to Tpage + 2, CLUT Clut + 0x1E2

    pEm       enemy work
 */
static VOID Spl_mv50(register ENEMY_WORK* pEm);

/*
    update for Id 0x51/0x53/0x55/0x57/0x59/0x5B: runs Op_PartsSort05

    pEm       enemy work
 */
static VOID Spl_mv51(register ENEMY_WORK* pEm);

/*
    update for Id 0x4C/0x4D/0x4E: empty

    pEm       enemy work
 */
static VOID Spl_mv00(register ENEMY_WORK* pEm);

/*
    Routine_0 0: initialises routine and motion state, neck (except Id 0x4B), collision
    box, shadow and Parts0_pos_y from per-Id tables, then runs Spl_in[Id - 0x40].
    EM_TYPE_AUTO_FLG: turns STAT_SUB_PLAYER on. Otherwise: sets EM_TYPE_SCE_FLG, Life and
    Max_life -1, and STAT_SUB_PLAYER off for Ids 0x41/0x43/0x45/0x4F.
    EM_TYPE_SCE_FLG: Routine_0 PL_R0_SCENARIO, Routine_1 DEST_IDOL

    pEm       enemy work
    Kan       joint table, passed to JointMove
    Seq       motion sequence table, passed to JointMove
 */
static VOID Spl_Init(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    init for Id 0x40: hides part 0xF (with Type bit 0x800, part 0xB takes its model and
    is shown), hides part 0x10 and places it at part 0, moves the textures of parts 0,
    9, 0xA, 0xC and 0xD to Tpage, CLUT Clut + 0x1E0, and runs Sa_parts_allmv on parts 0
    and 0x10 with the pSa_dat_head value at +16 set to 0.
    With Type bit 0x200: runs it again with that value 0x1000, shows part 0x10 and runs
    Spl_chenge08

    pEm       enemy work
 */
static VOID Spl_in40(register ENEMY_WORK* pEm);

/*
    init for Id 0x42: hides part 0xF; with Type bit 0x800, part 0xB takes part 0xF's
    model pointers and is shown

    pEm       enemy work
 */
static VOID Spl_in42(register ENEMY_WORK* pEm);

/*
    init for Id 0x41/0x43: EM_TYPE_AUTO_FLG also sets Type bit 0x800. Hides part 0xF;
    with bit 0x800, clears it, exchanges the models of parts 0xF and 0xB and shows 0xB.
    Attaches part 0x10 to part 0 (visible if SCENARIO_FLG_80 is set), sets part 0 Be_flg
    bit 0x4000, installs Aida_before/Aida_after and sets up the vertex-blend buffers once.
    With STAT_SUB_PLAYER: neck follows the player, Routine_0 PL_R0_MOVE, Routine_1 0,
    Life from SaveData.Spl_life, Max_life 200.
    Clears the SplFree Flg, Timer4, Turn_dir, Blink, Cool and D_life_u

    pEm       enemy work
 */
static VOID Spl_in41(register ENEMY_WORK* pEm);

/*
    init for Id 0x44/0x46: hides part 0xF and places it at part 0, moves the textures of
    parts 0, 9 and 0xC to Tpage + 1, CLUT Clut + 0x1E1, and runs Sa_parts_allmv on
    parts 0 and 0xF with the pSa_dat_head value at +12 set to 0.
    With Type bit 0x200: runs it again with that value 0x1000, shows part 0xF and sets
    Type bit 0x100, which makes Spl_chenge05 run

    pEm       enemy work
 */
static VOID Spl_in44(register ENEMY_WORK* pEm);

/*
    init for Id 0x45/0x4F: with STAT_SUB_PLAYER, neck follows the player, Routine_0
    PL_R0_MOVE, Routine_1 0, Life from SaveData.Spl_life, Max_life 200. Clears the
    SplFree Flg, Timer4, Turn_dir, Blink, Cool and D_life_u, attaches part 0xF to part 0
    with Be_flg 0x40, and shows it if COMMON_FLG_255 is set

    pEm       enemy work
 */
static VOID Spl_in45(register ENEMY_WORK* pEm);

/*
    init for Id 0x47/0x49: same as Spl_in42

    pEm       enemy work
 */
static VOID Spl_in47(register ENEMY_WORK* pEm);

/*
    init for Id 0x48: empty

    pEm       enemy work
 */
static VOID Spl_in48(register ENEMY_WORK* pEm);

/*
    init for Id 0x4A: hides the shadow and part 0x17; with Type bit 0x800, part 0xB takes
    part 0x17's model.
    Then, for each Em4a_zobiparts_tbl pair: with Type bit 0x100 or 0x200 set, the first
    part takes the second's model, the second is hidden and both bits are cleared;
    otherwise Late_set(1) is applied to both, their models are exchanged, the second
    gets the first's parent and matrix, and the first is set up for the Spl_chenge00
    fade (Timer0 0, Attribute bit 1 set, Poly_rgb 0)

    pEm       enemy work
 */
static VOID Spl_in4a(ENEMY_WORK* pEm);

/*
    init for Id 0x4B: zeroes part 0's y position, disables neck rotation, sets
    Routine_0 PL_R0_SCENARIO, Routine_1 DEST_STOP and Be_flg EM_BE_DYING and SC_AT

    pEm       enemy work
 */
static VOID Spl_in4b(register ENEMY_WORK* pEm);

/*
    init for Id 0x50/0x52/0x54/0x56/0x58: empty

    pEm       enemy work
 */
static VOID Spl_in50(register ENEMY_WORK* pEm);

/*
    init for Id 0x5A: sets part 0 Be_flg bit 0x4000, installs Pl_jh_move/Aida_after,
    sets up the Pl_jh_head vertex-blend buffers once, and clears the SplFree Flg,
    Timer4, Turn_dir, Blink and D_life_u

    pEm       enemy work
 */
static VOID Spl_in_jelly_hair(register ENEMY_WORK* pEm);

/*
    init for Id 0x51/0x53/0x55/0x57/0x59/0x5B: sets the positions of parts 0xF-0x12,
    zeroes their Cdir_y and Free[0..1], and sets Be_flg bits 0x41 on them

    pEm       enemy work
 */
static VOID Spl_in51(register ENEMY_WORK* pEm);

/*
    init for Id 0x4C/0x4D/0x4E: empty

    pEm       enemy work
 */
static VOID Spl_in00(register ENEMY_WORK* pEm);

/*
    Routine_0 2: runs Spl_dm[Routine_1]

    pEm       enemy work
    Kan       joint table, passed on
    Seq       motion sequence table, passed on
 */
static VOID Spl_Damage(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Routine_0 3: runs Spl_die[Routine_1]

    pEm       enemy work
    Kan       joint table, passed on
    Seq       motion sequence table, passed on
 */
static VOID Spl_Die(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    Routine_0 7: runs Spl_dead[Routine_1]

    pEm       enemy work
    Kan       joint table, passed on
    Seq       motion sequence table, passed on
 */
static VOID Spl_Dead(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    dead handler: empty

    pEm       enemy work
    Kan       joint table, unused
    Seq       motion sequence table, unused
 */
static VOID Spl_dead00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq);

/*
    installs Spl as the move routine in G.Em_move_tbl[0x30..0x4B] (the table is indexed
    by Id - 0x10, so enemy Ids 0x40-0x5B)
 */
VOID Spl_set(VOID);

/*
    while Type bit 0x200 is set, cross-fades every Em4a_zobiparts_tbl pair, one step per
    call (the call that ends the first phase also makes the first step of the second),
    by moving the two Poly_rgb values in opposite directions: Timer0 0 until the first
    part's colour reaches 0x404040 (then the models are exchanged), Timer0 1 until it
    reaches 0 (then bit 0x200 is cleared, the models are exchanged back, the colours
    swapped, the first part's Attribute bit 1 cleared and the second part hidden)

    pEm       enemy work
 */
static VOID Spl_chenge00(ENEMY_WORK* pEm);

/*
    copies the 32-byte local matrices of parts 8, 0xC, 0xD, 0xE, 9, 10 and 0xB to parts
    0x11, 0x12, 0xF, 0x13, 0x14, 0x15 and 0x16

    pEm       enemy work
 */
static VOID Spl_chenge01(ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and takes every Em4a_zobiparts_tbl pair whose
    Timer0 is 0 or 1 through the end of the Spl_chenge00 fade in one call, setting the
    colours directly. At the end it clears bit 0x100 again, not the bit 0x200 that
    Spl_chenge00 clears. No caller

    pEm       enemy work
 */
static VOID Spl_chenge03(ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and queues a VRAM copy of a 0x40 x 0x100
    rectangle from x offset 0x80 to 0x40 relative to the Tpage position. No caller

    pEm       enemy work
 */
static VOID Spl_kizu00(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves the textures of parts 0-3, 5, 6, 9, 10,
    0xC and 0xD to Tpage + 2, CLUT Clut + 0x1E2

    pEm       enemy work
 */
static VOID Spl_chenge02(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it, gives part 1 part 0x10's model, hides parts 0x10
    and 2-7, and moves to Tpage + 2, CLUT Clut + 0x1E2, the listed mouth and neck
    polygons of part 8 and the textures of parts 0, 9, 10, 0xC and 0xD

    pEm       enemy work
 */
static VOID Spl_chenge04(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves to Tpage + 2, CLUT Clut + 0x1E2, the
    textures of parts 0, 9 and 0xC and the listed mouth, neck and eye polygons of part 8

    pEm       enemy work
 */
static VOID Spl_chenge05(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves to Tpage + 2, CLUT Clut + 0x1E2, the
    textures of parts 9 and 0xC, the listed body polygons of part 0 and the listed face
    (kao) and head (atama) polygons of part 8

    pEm       enemy work
 */
static VOID Spl_chenge06(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves to Tpage + 2, CLUT Clut + 0x1E2, the
    textures of parts 1, 9, 10, 0xC and 0xD and the listed polygons of part 0 (body and
    sub lists), parts 2 and 5 (mune lists) and part 8 (face)

    pEm       enemy work
 */
static VOID Spl_chenge07(register ENEMY_WORK* pEm);

/*
    moves to Tpage + 2, CLUT Clut + 0x1E2, the textures of parts 0, 9, 10, 0xC and 0xD
    and the listed mouth and neck polygons of part 8, without testing a Type bit.
    Called by Spl_in40

    pEm       enemy work
 */
static VOID Spl_chenge08(register ENEMY_WORK* pEm);

/*
    with Type bit 0x100 set, clears it and moves the listed body polygons of part 0 and
    face polygons of part 8 to Tpage + 2, CLUT Clut + 0x1E2

    pEm       enemy work
 */
static VOID Spl_chenge09(register ENEMY_WORK* pEm);

/*
    as Spl_chenge09 with Type bit 0x200, longer body lists and a different body UV offset

    pEm       enemy work
 */
static VOID Spl_chenge10(register ENEMY_WORK* pEm);

/*
    empty function, unused

    pEm       enemy work
 */
static VOID Spl_chenge_null(ENEMY_WORK* pEm);

#endif      // SPL_H
