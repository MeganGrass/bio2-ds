/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM_SET.H
 */

#ifndef EM_SET_H
#define EM_SET_H

#include "DEF\TYPES.H"

// Which enemy overlay is resident in an overlay bank.
struct tagEM_BIN_INFO
{
    USHORT Id;  // overlay id resident in this bank
    USHORT Use; // bank in-use flag
};

// CD sector offset / size of a file inside an archive
struct tagDATA_POS
{
    ULONG Offset; // CD sector offset
    ULONG Size;   // file size in bytes
};

extern UCHAR EM_BIN_0_id[];       // enemy overlay load area id object

// Enemy overlay load area: two 0xD000-byte banks, starting at the EM_BIN_0
// id object linked by makefile.link.
#define Em_ov_bank ((UCHAR (*)[0xD000])EM_BIN_0_id)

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
