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

#include "TYPES.H"

#include "EM_SUB.H"

typedef struct EM_BIN_INFO
{
    USHORT Id;  // enemy overlay resident in this bank, 0xFF none
    USHORT Use; // bank in use: set by Em_bin_load, cleared by Set_room
} EM_BIN_INFO;

typedef struct DATA_POS
{
    ULONG Offset; // sector offset in the archive
    ULONG Size;   // file size in bytes
} DATA_POS;

/*
    carves G.Enemy_num ENEMY_WORKs (must be nonzero) from G.pFree_work,
    clears their Be_flg, links them into G.pEnemy[1..] and sets G.ppEnemy_end
    past the last
 */
VOID Enemy_work_set(VOID);

/*
    empty
 */
VOID Em_set(VOID);

/*
    loads the texture, then the model file, of pEm's enemy at Mem_top, uploads
    the texture, sets pEm's motion and TMD pointers (Model_type may share
    animation data) and maps the TMD. Ids 0x50..0x5A pick an alternate model
    from G.SaveData.Zapping_flg

    Id         not used; the enemy id is pEm->Id
    pEm        enemy work to fill in
    Mem_top    load address
    returns    first free address after the model
 */
ULONG Emd_load(ULONG Id, ENEMY_WORK* pEm, ULONG Mem_top);

/*
    gets a work for enemy type Id: reactivates an inactive one of that type,
    or builds a new one in free memory, cloned from an existing one, in the
    first inactive slot from G.pEnemy[2]. for a new work Work_no is the
    remaining slot-scan count (0x20 for G.pEnemy[2], counting down); the
    out-of-memory paths leave the slot pointing at the failed work

    Id         enemy id
    returns    the work, or NULL when no work of that type exists, no slot is
               free or memory is short
 */
ENEMY_WORK* Set_enemy_work(UCHAR Id);

/*
    deactivates an enemy work: clears Be_flg and the routine bytes and
    decrements G.Enemy_num; its memory is not reclaimed

    pEm    enemy work to deactivate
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
    nothing when Id has no overlay. G.Em_move_tbl[Id - 0x10] is set to the
    bank's entry on a load, and on a resident hit only for Ids 0x10..0x1F,
    which share one overlay and prefer bank 1; others prefer bank 0. When it
    is not resident and both banks are in use, the bank index is left out of
    range (-1 or 2) and used

    Id    enemy id, 0x10 and up
 */
VOID Em_bin_load(ULONG Id);

/*
    reads entry Em_no of CDEMD0_EMS (player ids 0xB, 0xD and ids with bit 0 clear)
    or CDEMD1_EMS (0xE and other ids with bit 0 set) to Address

    Em_no      file table entry
    Address    destination
    returns    number of bytes read
 */
ULONG Emd_load_file(ULONG Em_no, ULONG* Address);

#endif      // EM_SET_H
