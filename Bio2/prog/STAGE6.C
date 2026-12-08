/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STAGE6.C
 */

#include "DEF\TYPES.H"
#include "STAGE6.H"
#include "EX_BATTLE.H"
#include "MAIN.H"
#include "MONITOR.H"

#include "DEF\STG6_BS.H"

#include "DEF\STG6_XA.H"

#ifdef LOCALE_JA_JP
#ifndef DISC2
// disc 1 only: initialised bytes no code reads
UCHAR Stage6_unused_data[4] = { 0xE8, 0x2B, 0x30, 0x4E };
#endif
#elif !defined(DISC2)
// disc 1 only: initialised bytes no code reads
UCHAR Stage6_unused_data[4] = { 0x06, 0x4F, 0x6C, 0x64 };
#endif

VOID Stage6(VOID)
{
    G.pBs_size = (USHORT*)Bs_size6;
    G.pBs_check_sum = (UCHAR*)Bs_check_sum6;
    G.pXa_sector = Xa_sector06[0];
    pEx_battle = (CODE_PTR)Ex_Battle_main;           // the one step the other stages lack: publish the briefing
    Task_exit();
}
