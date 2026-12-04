/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE7.C
 */
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "STAGE7.H"
#include "MONITOR.H"
#include "DOOR.H"

#include "DEF\STG7_BS.H"

#include "DEF\STG7_XA.H"

/*
    sets up stage 7: points the BS size, checksum and XA tables at
    this stage's data, then ends the task
*/
VOID Stage7(VOID)
{
    G.pBs_size = (USHORT*)Bs_size7;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum7;
    G.pXa_sector = Xa_sector07[0];
    Task_exit();
}
