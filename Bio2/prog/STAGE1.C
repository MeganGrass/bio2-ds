/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE1.C
 */
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "STAGE1.H"
#include "MONITOR.H"
#include "DOOR.H"

#include "DEF\STG1_BS.H"

#include "DEF\STG1_XA.H"

/*
    sets up stage 1: points the BS size, checksum, and XA sector tables at this stage's data, then ends the task
*/
VOID Stage1(VOID)
{
    G.pBs_size = (USHORT*)Bs_size1;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum1;
    G.pXa_sector = Xa_sector01[0];
    Task_exit();
}
