/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE5.C
 */
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "STAGE5.H"
#include "MONITOR.H"
#include "DOOR.H"

#include "DEF\STG5_BS.H"

#include "DEF\STG5_XA.H"

/*
    points the BS size, checksum and XA sector tables at stage 5's
    data, then ends the task
*/
VOID Stage5(VOID)
{
    G.pBs_size = (USHORT*)Bs_size5;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum5;
    G.pXa_sector = Xa_sector05[0];
    Task_exit();
}
