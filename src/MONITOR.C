/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MONITOR.C
 */

#include "TYPES.H"
#include <KERNEL.H>
#include "MONITOR.H"
#include "CD.H"
#include "CONFIG.H"
#include "DIEDEMO.H"
#include "ENDING.H"
#include "MEM_CARD.H"
#include "OPENING.H"
#include "RESULT.H"
#include "SELECT.H"
#include "STAGE1.H"
#include "STAGE2.H"
#include "STAGE3.H"
#include "STAGE4.H"
#include "STAGE5.H"
#include "STAGE6.H"
#include "STAGE7.H"
#include "TITLE.H"
#include "FILE\FILECODE.H"
#include "MEM_MAP.H"

static const CHAR ExecuteStr[8] = "execute"; // Task_lexecute's Cd_read message, not used by Cd_read
static const CHAR ChainStr[8] = "chain";     // Task_lchain's Cd_read message, not used by Cd_read

#include "OVL\TASK_TBL.H"

MONITOR Monitor;      // task scheduler state
static ULONG* pPc;   // return address of the last Task_sleep caller

#define KERNEL_TOT_ADDR     0x100   // kernel table of tables
#define KERNEL_TCB_BASE_IDX 4       // ULONG index of its TCB array entry
#define TCB_SR_INIT         0x404   // SR of each task TCB: IEp and interrupt mask bit 10
#define TCB_SIZE            0xC0    // size of one TCB (not used)

VOID Init_scheduler(VOID)
{
    register LONG i; // task slot index
    register ULONG* pToT;

    pToT = (ULONG*)KERNEL_TOT_ADDR;
    for (i = 0; i < 3; i++)
    {
        Monitor.Task[i].Tcb_status = TCB_FREE;
        // TCB array base is the head word of table entry 2 (0x110), indexed by i + 1
        Monitor.Task[i].pTcb = &((TCB2*)pToT[KERNEL_TCB_BASE_IDX])[i + 1];
        Monitor.Task[i].pTcb->SR = TCB_SR_INIT;
        Monitor.Task[i].Tcb_exec.gp = GetGp();
    }

    Monitor.Task[0].Tcb_init_sp = TASK0_STACK_TOP;
    Monitor.Task[1].Tcb_init_sp = TASK1_STACK_TOP;
    Monitor.Task[2].Tcb_init_sp = TASK2_STACK_TOP;
}

VOID Scheduler(VOID)
{
    TASK* pCt; // slot being scheduled

    pCt = Monitor.Task;
    do
    {
        Monitor.pCtcb = pCt;
        switch (pCt->Tcb_status)
        {
        case TCB_START:     // start new thread
            EnterCriticalSection();
            pCt->Tcb_th = OpenTh(pCt->pTcb_pc, pCt->Tcb_init_sp, pCt->Tcb_exec.gp);
            ExitCriticalSection();
            pCt->Tcb_status = TCB_RUN;
            ChangeTh(pCt->Tcb_th);
            break;

        case TCB_SLEEP:     // sleeping
            if (--pCt->Tcb_sleep_ctr > 0)
            {
                break;
            }
            // fall through
        case TCB_RESUME:    // resume
            pCt->Tcb_status = TCB_RUN;
            ChangeTh(pCt->Tcb_th);
            break;
        }
    } while (++pCt < &Monitor.Task[3]);
}

ULONG Task_lexecute(ULONG Level, ULONG Task_no)
{
    ULONG Size;

    Size = Cd_read(Ld_task_tbl[Task_no].File_no, *Ld_task_tbl[Task_no].Ld_adr, CD_READ_VSYNC, (UCHAR*)ExecuteStr);
    Task_execute(Level, (&Ld_task_tbl[Task_no])->Func);    // table entry is re-addressed after the call
    return Size;
}

VOID Task_lchain(ULONG Task_no)
{
    Cd_read(Ld_task_tbl[Task_no].File_no, *Ld_task_tbl[Task_no].Ld_adr, CD_READ_VSYNC, (UCHAR*)ChainStr);
    Task_chain(Ld_task_tbl[Task_no].Func);
}

VOID Task_execute(ULONG Level, CODE_PTR pFuncall)
{
    Monitor.Task[Level].pTcb_pc = (LONG (*)(VOID))pFuncall;
    Monitor.Task[Level].Tcb_status = TCB_START;
}

VOID Task_sleep(ULONG Sleep_counter)
{
    TASK* pCt; // current task slot

    pCt = Monitor.pCtcb;
    pCt->Tcb_sleep_ctr = (SHORT)Sleep_counter;
    pCt->Tcb_status = TCB_SLEEP;
    // stores the caller's $ra in pPc through $8
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("addu $8,%0,$0\n\tsw $31,0($8)" : : "r"(&pPc) : "$8", "memory");
#else
    STORE_RA(pPc);
#endif
    pCt->pPc = pPc;
    ChangeTh(DescTH);    // back to the main thread
}

VOID Task_exit(VOID)
{
    TASK* pCt; // current task slot

    pCt = Monitor.pCtcb;
    pCt->Tcb_status = TCB_FREE;
    EnterCriticalSection();
    CloseTh(pCt->Tcb_th);
    ExitCriticalSection();
    ChangeTh(DescTH);
}

VOID Task_kill(ULONG Level)
{
    TASK* pT; // slot to kill

    pT = &Monitor.Task[Level];
    if (pT->Tcb_status != TCB_FREE)
    {
        pT->Tcb_status = TCB_FREE;
        EnterCriticalSection();
        CloseTh(pT->Tcb_th);
        ExitCriticalSection();
    }
}

VOID Task_chain(CODE_PTR pFuncall)
{
    TASK* pCt; // current task slot

    pCt = Monitor.pCtcb;
    pCt->Tcb_status = TCB_START;
    pCt->pTcb_pc = (LONG (*)(VOID))pFuncall;
    EnterCriticalSection();
    CloseTh(pCt->Tcb_th);
    ExitCriticalSection();
    ChangeTh(DescTH);
}

VOID Task_suspend(ULONG Level)
{
    Monitor.Task[Level].Tcb_status |= TCB_SUSPEND;
}

VOID Task_signal(ULONG Level)
{
    Monitor.Task[Level].Tcb_status &= ~TCB_SUSPEND;
}

ULONG Task_status(ULONG Level)
{
    return Monitor.Task[Level].Tcb_status;
}
