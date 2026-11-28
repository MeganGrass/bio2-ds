/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MIZU_SYS.H
 */

#ifndef MIZU_SYS_H
#define MIZU_SYS_H

#include "DEF\TYPES.H"

extern UCHAR Mizu_size_tbl[15][2];    // grid size in cells {X, Z} per water Type
extern UCHAR Mizu_tbl[15];            // first Mizu_struct_tbl row of each water Type
extern USHORT Mizu_struct_tbl[125];   // one word per Z row, bit 15 = first cell: cell present
extern UCHAR Div_prim_coord[13][8];   // 13 quads of 4 {x, z} corners within a cell, in units of 100

/*
    sort the water-surface GT4 packets (toumei = semi-transparency on/off),
    then enable or hide each cell's packet depending on whether the cell
    centre lies in the quad G.Cccut, and run Mizu_div_ck
 */
VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei);

/*
    run Mizu_div_main for pEnemy[0], for pEnemy[1] if active, for every
    active Id 2 object model and for every other active enemy
 */
VOID Mizu_div_ck(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z);

/*
    if the XZ position of pEwork is over a present, still visible water cell
    and fewer than Sce.Mizu_div_max subdivisions are in use, hide that cell
    and draw a 13-quad replacement from Sce.pMizu_div with its clut and tpage
 */
VOID Mizu_div_main(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z, ENEMY_WORK* pEwork);

#endif      // MIZU_SYS_H
