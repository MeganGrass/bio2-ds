/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\ovl\TASK_TBL.H
 */

#ifndef _TASK_TBL_H_
#define _TASK_TBL_H_

#include "MONITOR.H"

extern ULONG* Title_adr;
extern ULONG* Diedemo_adr;
extern ULONG* Ending_adr;
extern ULONG* Mem_card_adr;
extern ULONG* Select_adr;
extern ULONG* Config_adr;
extern ULONG* Opening_adr;
extern ULONG* Result_adr;
extern ULONG* Stage_adr;

// overlay table, indexed by TASK_*
static LOADTASK Ld_task_tbl[15] =
{
    { TITLE_BIN,    Title,        &Title_adr     },  //  0 //
    { MEM_CARD_BIN, Mem_card,     &Mem_card_adr  },  //  1 //
    { DIEDEMO_BIN,  Die_demo,     &Diedemo_adr   },  //  2 //
    { SELECT_BIN,   Select_main,  &Select_adr    },  //  3 //
    { CONFIG_BIN,   Config,       &Config_adr    },  //  4 //
    { OPENING_BIN,  Opening,      &Opening_adr   },  //  5 //
    { ENDING_BIN,   Ending,       &Ending_adr    },  //  6 //
    { RESULT_BIN,   Result_task,  &Result_adr    },  //  7 //
    { STAGE1_BIN,   Stage1,       &Stage_adr     },  //  8 //
    { STAGE2_BIN,   Stage2,       &Stage_adr     },  //  9 //
    { STAGE3_BIN,   Stage3,       &Stage_adr     },  // 10 //
    { STAGE4_BIN,   Stage4,       &Stage_adr     },  // 11 //
    { STAGE5_BIN,   Stage5,       &Stage_adr     },  // 12 //
    { STAGE6_BIN,   Stage6,       &Stage_adr     },  // 13 //
    { STAGE7_BIN,   Stage7,       &Stage_adr     },  // 14 //
};

#endif      // _TASK_TBL_H_
