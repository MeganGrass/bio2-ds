/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE3.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"

#include "STAGE3.H"
#include "MONITOR.H"
#include "DOOR.H"

#include "DEF\STG3_BS.H"

#include "DEF\STG3_XA.H"

/*
    stage 3 setup: points the BS size, checksum and XA tables at this stage's data, then ends the task
*/
VOID Stage3(VOID)
{
    G.pBs_size = (USHORT*)Bs_size3;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum3;
    G.pXa_sector = Xa_sector03[0];
    Task_exit();
}
