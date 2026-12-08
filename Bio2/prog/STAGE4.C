/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STAGE4.C
 */

#include "DEF\TYPES.H"
#include "STAGE4.H"
#include "MAIN.H"
#include "MONITOR.H"

#include "DEF\STG4_BS.H"

#include "DEF\STG4_XA.H"

VOID Stage4(VOID)
{
    G.pBs_size = (USHORT*)Bs_size4;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum4;
    G.pXa_sector = Xa_sector04[0];
    Task_exit();
}
