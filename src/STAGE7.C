/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STAGE7.C
 */

#include "TYPES.H"
#include "STAGE7.H"
#include "MAIN.H"
#include "MONITOR.H"

#include "STAGE\STG7_BS.H"

#include "STAGE\STG7_XA.H"

VOID Stage7(VOID)
{
    G.pBs_size = (USHORT*)Bs_size7;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum7;
    G.pXa_sector = Xa_sector07[0];
    Task_exit();
}
