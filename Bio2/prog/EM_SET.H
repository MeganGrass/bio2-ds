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

// Enemy placement table entry used when setting up a room's enemies.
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

// Enemy placement debug/editor work area.
struct tagT_EM_SET
{
    UCHAR R_no_0;                        // room number digit 0
    UCHAR R_no_1;                        // room number digit 1
    UCHAR R_no_2;                        // room number digit 2
    UCHAR R_no_3;                        // room number digit 3
    CHAR C_em_no;                        // current enemy number
    UCHAR R1_bak;                        // room number digit 1 backup
    UCHAR List_no;                       // list index
    UCHAR Trans_be;                      // transition flag
    SHORT Menu_x;                        // menu x position
    SHORT Menu_y;                        // menu y position
    SHORT Menu_w;                        // menu width
    SHORT Menu_h;                        // menu height
    SHORT Gx;                            // grid x
    SHORT Gy;                            // grid y
    LONG View_y;                         // view y offset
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

// Sight-check point used by the enemy sight-line debug display.
struct tagSIGHT_TBL
{
    SHORT Pos_x; // sight point x position
    SHORT Pos_y; // sight point y position
    SHORT Size;  // sight point size
};

// Sight-line debug display work area.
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
// id object linked by Makefile.link.
#define Em_ov_bank ((UCHAR (*)[0xD000])EM_BIN_0_id)

extern UCHAR EM_BIN_0_id[];       // enemy overlay load area id object
extern DATA_POS cdemd0_pos[300];  // EMD position / size table, side 0
extern UCHAR cdemd0_sum[300];     // EMD checksum table, side 0
extern DATA_POS cdemd1_pos[300];  // EMD position / size table, side 1
extern UCHAR cdemd1_sum[300];     // EMD checksum table, side 1

/*
    allocates G.Enemy_num ENEMY_WORKs from G.pFree_work and links them
    into G.pEnemy[1..] (slot 0 is the player).
 */
VOID Enemy_work_set(VOID);

/*
    empty in the retail binary.
 */
VOID Em_set(VOID);

/*
    loads the EMD texture and model file for pEm into Mem_top, resolves
    the internal pointer table and maps the TMD; returns the next free
    address after the mapped model
 */
ULONG Emd_load(ULONG Id, ENEMY_WORK* pEm, ULONG Mem_top);

/*
    gets a work for enemy type Id, reusing an idle work of the same
    type or cloning a new one from a prototype; returns NULL when
    there is no prototype, no slot or no memory
 */
ENEMY_WORK* Set_enemy_work(UCHAR Id);

/*
    frees an enemy work.
 */
VOID Kill_enemy_work(ENEMY_WORK* pEm);

/*
    sets the move-table entry points inside both enemy overlay banks
    and invalidates the bank info.
 */
VOID Em_move_tbl_set(VOID);

/*
    makes sure the move overlay for enemy Id is resident in one of the
    two overlay banks, loading it if necessary.
 */
VOID Em_bin_load(ULONG Id);

/*
    reads EMD file Em_no to Address, picking the Leon-side or
    Claire-side archive by the current player; returns the Cd_read
    result
 */
ULONG Emd_load_file(ULONG Em_no, ULONG* Address);

#endif // EM_SET_H
