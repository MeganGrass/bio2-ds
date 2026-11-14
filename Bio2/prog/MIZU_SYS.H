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

extern UCHAR Mizu_size_tbl[15][2];    // cells X, Z per water type
extern UCHAR Mizu_tbl[15];            // row index into struct tbl
extern USHORT Mizu_struct_tbl[125];   // per-row cell presence bits
extern UCHAR Div_prim_coord[13][8];   // subdivision quad coords

/*
    sort the water-surface GT4 packets, then enable or hide each cell
    depending on whether it lies in the current cut
 */
VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei);

/*
    run the ripple subdivision for the player, the partner (if active),
    every active Id 2 object model and every active enemy
 */
VOID Mizu_div_ck(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z);

/*
    if pEwork stands on a visible water cell, hide that cell and emit a
    13-prim subdivided replacement into Sce.pMizu_div
 */
VOID Mizu_div_main(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z, ENEMY_WORK* pEwork);

#endif      // MIZU_SYS_H
