/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MONITOR.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <KERNEL.H>
#include <STRINGS.H>
#include "MONITOR.H"
#include "CD.H"
#include "DOOR.H"
#include "MAIN.H"
#include "DEF\FILECODE.H"

static const CHAR ExecuteStr[8] = "execute";    // Task_lexecute's Cd_read message string (Cd_read does not use it)

// overlay entry functions named in Ld_task_tbl (each defined in its own overlay source file)
extern VOID Title(VOID);          // TITLE.BIN
extern VOID Mem_card(VOID);       // MEM_CARD.BIN
extern VOID Die_demo(VOID);       // DIEDEMO.BIN
extern VOID Select_main(VOID);    // SELECT.BIN
extern VOID Config(VOID);         // CONFIG.BIN
extern VOID Opening(VOID);        // OPENING.BIN
extern VOID Result_task(VOID);    // RESULT.BIN
extern VOID Ending(VOID);         // ENDING.BIN
extern VOID Stage1(VOID);         // STAGE1.BIN
extern VOID Stage2(VOID);         // STAGE2.BIN
extern VOID Stage3(VOID);         // STAGE3.BIN
extern VOID Stage4(VOID);         // STAGE4.BIN
extern VOID Stage5(VOID);         // STAGE5.BIN
extern VOID Stage6(VOID);         // STAGE6.BIN
extern VOID Stage7(VOID);         // STAGE7.BIN

/*
    overlay load-address cells; each holds an overlay's load destination, and
    Ld_task_tbl[].Ld_adr takes their address. The cells are defined in MEM_OVL.C,
    included right after ASM.S so the table lands after it
 */
extern ULONG* Title_adr;       // TITLE.BIN load destination
extern ULONG* Diedemo_adr;     // DIEDEMO.BIN load destination
extern ULONG* Ending_adr;      // ENDING.BIN load destination
extern ULONG* Mem_card_adr;    // MEM_CARD.BIN load destination
extern ULONG* Select_adr;      // SELECT.BIN load destination
extern ULONG* Config_adr;      // CONFIG.BIN load destination
extern ULONG* Opening_adr;     // OPENING.BIN load destination
extern ULONG* Result_adr;      // RESULT.BIN load destination
extern ULONG* Stage_adr;       // STAGE1..STAGE7.BIN load destination

static const CHAR ChainStr[8] = "chain";    // Task_lchain's Cd_read message string (Cd_read does not use it)

// overlay task table: File_no indexes FILECODE.H, Func is the overlay's task entry point,
// Ld_adr is the address of its load-destination cell
static LOADTASK Ld_task_tbl[15] =
{
    { TITLE_BIN,    Title,       &Title_adr   },     // 0 //
    { MEM_CARD_BIN, Mem_card,    &Mem_card_adr },    // 1 //
    { DIEDEMO_BIN,  Die_demo,    &Diedemo_adr  },    // 2 //
    { SELECT_BIN,   Select_main, &Select_adr  },     // 3 //
    { CONFIG_BIN,   Config,      &Config_adr  },     // 4 //
    { OPENING_BIN,  Opening,     &Opening_adr },     // 5 //
    { ENDING_BIN,   Ending,      &Ending_adr  },     // 6 //
    { RESULT_BIN,   Result_task, &Result_adr  },     // 7 //
    { STAGE1_BIN,   Stage1,      &Stage_adr   },     // 8 //
    { STAGE2_BIN,   Stage2,      &Stage_adr   },     // 9 //
    { STAGE3_BIN,   Stage3,      &Stage_adr   },     // 10 //
    { STAGE4_BIN,   Stage4,      &Stage_adr   },     // 11 //
    { STAGE5_BIN,   Stage5,      &Stage_adr   },     // 12 //
    { STAGE6_BIN,   Stage6,      &Stage_adr   },     // 13 //
    { STAGE7_BIN,   Stage7,      &Stage_adr   },     // 14 //
};

MONITOR Monitor;    // task scheduler state: the three task slots and the current-slot pointer

static ULONG* pPc;    // return address of the last Task_sleep caller

// kernel table-of-tables base address, the ULONG index of its TCB-array entry, the TCB register
// index holding SR, the SR value written to each task TCB (0x404: IEp, and interrupt mask bit 10),
// and the size of one TCB (TCB_SIZE is not used)
#define KERNEL_TOT_ADDR 0x100
#define KERNEL_TCB_BASE_IDX 4
#define TCB_SR_REG_IDX 35
#define TCB_SR_INIT 0x404
#define TCB_SIZE 0xC0

VOID Init_scheduler(VOID)
{
    register LONG i;    // task slot index
    register ULONG* pToT;    // kernel Table of Tables at 0x100

    pToT = (ULONG*)KERNEL_TOT_ADDR;
    for (i = 0; i < 3; i++)
    {
        Monitor.Task[i].Tcb_status = 0;
        // TCB array base is the head word of table entry 2 (0x110); the array is indexed by i + 1
        Monitor.Task[i].pTcb = &((struct TCB*)pToT[KERNEL_TCB_BASE_IDX])[i + 1];
        Monitor.Task[i].pTcb->reg[TCB_SR_REG_IDX] = TCB_SR_INIT;    // SR: IEp | IM bit 10
        Monitor.Task[i].Tcb_exec.gp = GetGp();
    }

    Monitor.Task[0].Tcb_init_sp = TASK0_STACK_TOP;
    Monitor.Task[1].Tcb_init_sp = TASK1_STACK_TOP;
    Monitor.Task[2].Tcb_init_sp = TASK2_STACK_TOP;
}

VOID Scheduler(VOID)
{
    TASK* pCt;    // task slot being scheduled

    pCt = Monitor.Task;
    do
    {
        Monitor.pCtcb = pCt;
        switch (pCt->Tcb_status)
        {
        case 2:    // start new thread
            EnterCriticalSection();
            pCt->Tcb_th = OpenTh(pCt->pTcb_pc, pCt->Tcb_init_sp, pCt->Tcb_exec.gp);
            ExitCriticalSection();
            pCt->Tcb_status = 0x7F;
            ChangeTh(pCt->Tcb_th);
            break;

        case 1:    // sleeping
            if (--pCt->Tcb_sleep_ctr > 0)
            {
                break;
            }
            // fall through
        case 4:    // resume
            pCt->Tcb_status = 0x7F;
            ChangeTh(pCt->Tcb_th);
            break;
        }
    } while (++pCt < &Monitor.Task[3]);
}

ULONG Task_lexecute(ULONG Level, ULONG Task_no)
{
    ULONG Size;    // bytes read by Cd_read

    Size = Cd_read(Ld_task_tbl[Task_no].File_no, *Ld_task_tbl[Task_no].Ld_adr, 0, (UCHAR*)ExecuteStr);
    Task_execute(Level, (&Ld_task_tbl[Task_no])->Func);    // table entry is re-addressed after the call
    return Size;
}

VOID Task_lchain(ULONG Task_no)
{
    Cd_read(Ld_task_tbl[Task_no].File_no, *Ld_task_tbl[Task_no].Ld_adr, 0, (UCHAR*)ChainStr);
    Task_chain(Ld_task_tbl[Task_no].Func);
}

VOID Task_execute(ULONG Level, VOID* pFuncall)
{
    Monitor.Task[Level].pTcb_pc = (LONG (*)(VOID))pFuncall;
    Monitor.Task[Level].Tcb_status = 2;
}

VOID Task_sleep(ULONG Sleep_counter)
{
    TASK* pCt;    // current task slot

    pCt = Monitor.pCtcb;
    pCt->Tcb_sleep_ctr = (SHORT)Sleep_counter;
    pCt->Tcb_status = 1;
    // pPc = caller's $ra; the address of pPc is copied to $8, then $ra is stored through $8
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("addu $8,%0,$0\n\tsw $31,0($8)" : : "r"(&pPc) : "$8", "memory");
#else
    STORE_RA(pPc);
#endif
    pCt->pPc = pPc;
    ChangeTh(0xFF000000);    // back to the main thread
}

VOID Task_exit(VOID)
{
    TASK* pCt;    // current task slot

    pCt = Monitor.pCtcb;
    pCt->Tcb_status = 0;
    EnterCriticalSection();
    CloseTh(pCt->Tcb_th);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

VOID Task_kill(ULONG Level)
{
    TASK* pT;    // slot of the task being killed

    pT = &Monitor.Task[Level];
    if (pT->Tcb_status != 0)
    {
        pT->Tcb_status = 0;
        EnterCriticalSection();
        CloseTh(pT->Tcb_th);
        ExitCriticalSection();
    }
}

VOID Task_chain(VOID* pFuncall)
{
    TASK* pCt;    // current task slot

    pCt = Monitor.pCtcb;
    pCt->Tcb_status = 2;
    pCt->pTcb_pc = (LONG (*)(VOID))pFuncall;
    EnterCriticalSection();
    CloseTh(pCt->Tcb_th);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

VOID Task_suspend(ULONG Level)
{
    Monitor.Task[Level].Tcb_status |= 0x40;
}

VOID Task_signal(ULONG Level)
{
    Monitor.Task[Level].Tcb_status &= ~0x40;
}

ULONG Task_status(ULONG Level)
{
    return Monitor.Task[Level].Tcb_status;
}
