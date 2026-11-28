/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM_SET.H
 */

#ifndef EM_SET_H
#define EM_SET_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"
#include "DOOR.H"

// Enemy placement table entry. Only tagT_EM_SET uses it, and no code uses that.
struct tagEM_TBL
{
    UCHAR Be_flg;     // enemy work active flag
    UCHAR Id;         // enemy type id
    USHORT Type;      // enemy subtype
    UCHAR nFloor;     // floor number
    UCHAR Sound_flg;  // sound flag
    UCHAR Model_type; // model load type flags
    UCHAR Em_set_flg; // placement flags
    SHORT Pos_x;      // x position
    SHORT Pos_y;      // y position
    SHORT Pos_z;      // z position
    SHORT Cdir_y;     // current y rotation
};

// Work area holding a menu, enemy placement tables and marker primitives. Not used by any code in Bio2.
struct tagT_EM_SET
{
    UCHAR R_no_0;                        // R_no byte 0
    UCHAR R_no_1;                        // R_no byte 1
    UCHAR R_no_2;                        // R_no byte 2
    UCHAR R_no_3;                        // R_no byte 3
    CHAR C_em_no;                        // current enemy number
    UCHAR R1_bak;                        // R_no_1 backup
    UCHAR List_no;                       // list index
    UCHAR Trans_be;                      // Trans_be byte
    SHORT Menu_x;                        // menu x position
    SHORT Menu_y;                        // menu y position
    SHORT Menu_w;                        // menu width
    SHORT Menu_h;                        // menu height
    SHORT Gx;                            // Gx value
    SHORT Gy;                            // Gy value
    LONG View_y;                         // view y value
    EM_TBL* CEm_tbl;                     // current enemy table pointer
    EM_TBL Em_tbl[34];                   // enemy placement table
    EM_TBL Test_em_tbl[34];              // test enemy placement table
    SCE_EM_SET_WORK* pTest_esd_tbl[16];  // test SCE work pointers
    UCHAR Test_esd_num[16];              // test SCE work counts
    DR_MODE Dr_mode[2];                  // draw mode per buffer
    POLY_G3 Em_prim[2][34];              // enemy marker primitives
    LINE_F2 Em_line_prim[2][34][3];      // enemy line primitives
    TILE Menu_prim[2];                   // menu tile primitives
};

// Sight point entry. Only tagSIGHT_WORK uses it, and no code uses that.
struct tagSIGHT_TBL
{
    SHORT Pos_x; // sight point x position
    SHORT Pos_y; // sight point y position
    SHORT Size;  // sight point size
};

// Sight-line display work area. Not used by any code in Bio2.
struct tagSIGHT_WORK
{
    LONG Sight_num;                // number of active sight points
    SIGHT_TBL Sight_tbl[20];       // sight point table
    LINE_F2 Sight_line[2][20][4];  // sight line primitives
};

// Enemy placement entry for a room's static enemy table.
struct tagROOM_ENEMY_TBL
{
    SHORT Pos_x;      // x position
    SHORT Pos_y;      // y position
    SHORT Pos_z;      // z position
    SHORT Cdir_y;     // initial y rotation
    SHORT Type;       // enemy subtype
    UCHAR Work_no;    // work slot number
    UCHAR Id;         // enemy type id
    UCHAR nFloor;     // floor number
    UCHAR Sound_flg;  // sound flag
    UCHAR Model_type; // model load type flags
};

// One room's entry in the per-stage enemy jump table.
struct tagSET_EM_JMP
{
    ULONG Num;             // number of entries in pAdr
    ROOM_ENEMY_TBL* pAdr;  // room enemy table pointer
};

// Which enemy overlay is resident in an overlay bank.
struct tagEM_BIN_INFO
{
    USHORT Id;  // overlay id resident in this bank
    USHORT Use; // bank in-use flag
};

// CD sector offset / size of a file inside an archive.
struct tagDATA_POS
{
    ULONG Offset; // CD sector offset
    ULONG Size;   // file size in bytes
};

// Enemy overlay load area: two 0xD000-byte banks, starting at the EM_BIN_0
// id object linked by makefile.link.
#define Em_ov_bank ((UCHAR (*)[0xD000])EM_BIN_0_id)

extern UCHAR EM_BIN_0_id[];       // enemy overlay load area id object
extern DATA_POS cdemd0_pos[300];  // CDEMD0_EMS position / size table
extern UCHAR cdemd0_sum[300];     // CDEMD0_EMS checksum table
extern DATA_POS cdemd1_pos[300];  // CDEMD1_EMS position / size table
extern UCHAR cdemd1_sum[300];     // CDEMD1_EMS checksum table

/*
    carves G.Enemy_num ENEMY_WORKs (must be nonzero) from G.pFree_work,
    clears their Be_flg, links them into G.pEnemy[1..] (slot 0 is the
    player) and sets G.ppEnemy_end past the last
 */
VOID Enemy_work_set(VOID);

/*
    does nothing.
 */
VOID Em_set(VOID);

/*
    loads the texture, then the model file, for pEm's enemy id (the Id
    argument is not read) at Mem_top, uploads the texture, sets pEm's
    motion and TMD pointers (reworked per Model_type) and maps the TMD;
    returns the next free address after the model
 */
ULONG Emd_load(ULONG Id, ENEMY_WORK* pEm, ULONG Mem_top);

/*
    gets a work for enemy type Id: reactivates an inactive one of that type,
    or builds a new one in free memory, cloned from an existing one, using
    the first inactive pointer slot from G.pEnemy[2]; returns NULL when
    there is no prototype, no slot or no memory. For a new work Work_no is
    the remaining slot-scan count (0x20 for G.pEnemy[2], counting down),
    and the out-of-memory paths leave the slot pointing at the failed work
 */
ENEMY_WORK* Set_enemy_work(UCHAR Id);

/*
    deactivates an enemy work: clears Be_flg and the routine bytes and
    decrements G.Enemy_num; its memory is not reclaimed
 */
VOID Kill_enemy_work(ENEMY_WORK* pEm);

/*
    fills G.Em_ov_mtbl with the entry addresses inside both enemy overlay
    banks and sets both banks' resident ids to 0xFF (none)
 */
VOID Em_move_tbl_set(VOID);

/*
    makes the move overlay for enemy Id resident in one of the two overlay
    banks, loading it if neither holds it, and marks that bank in use; does
    nothing when Id has no overlay entry. G.Em_move_tbl[Id - 0x10] is set
    to the bank's entry on a load, and on a resident hit only for Ids
    0x10..0x1F, which share one overlay and prefer bank 1; others prefer
    bank 0. When it is not resident and both banks are in use, the bank
    index is left out of range (-1 or 2) and used
 */
VOID Em_bin_load(ULONG Id);

/*
    reads entry Em_no of CDEMD0_EMS (player ids 0xB, 0xD and other even
    ids) or CDEMD1_EMS (0xE and other odd ids) to Address; returns the
    number of bytes read
 */
ULONG Emd_load_file(ULONG Em_no, ULONG* Address);

#endif // EM_SET_H
