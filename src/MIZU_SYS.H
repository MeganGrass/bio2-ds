/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MIZU_SYS.H
 */

#ifndef MIZU_SYS_H
#define MIZU_SYS_H

#include "TYPES.H"
#include "EM_SUB.H"
#include "OMA.H"

extern UCHAR Div_prim_coord[13][8];

/*
    draws the water surface of one model: sorts its GT4 packets, shows each
    cell only if its centre lies inside the quad G.Cccut, then runs Mizu_div_ck

    pOwork    water object model
    toumei    semi-transparency on/off for the sorted packets
 */
VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei);

/*
    runs Mizu_div_main for the player, the partner if enabled, every enabled
    Id 2 object model of the room and every other enabled enemy

    pOwork    water object model
    Size_x    grid width in cells
    Size_z    grid depth in cells
 */
VOID Mizu_div_ck(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z);

/*
    when pEwork stands on a present, still visible cell and fewer than
    Sce.Mizu_div_max subdivisions are used, hides the cell and draws a 13-quad
    replacement from Sce.pMizu_div with the cell's clut and tpage

    pOwork    water object model
    Size_x    grid width in cells
    Size_z    grid depth in cells
    pEwork    actor whose XZ position selects the cell
 */
VOID Mizu_div_main(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z, ENEMY_WORK* pEwork);

#endif      // MIZU_SYS_H
