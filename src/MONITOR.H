/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MONITOR.H
 */

#ifndef MONITOR_H
#define MONITOR_H

#include "TYPES.H"

#include <KERNEL.H>

#define TASK_MAIN           0   // Level argument of the Task_* functions: boot, title and game loop
#define TASK_SUB            1   // screens and transitions over the main task (status, door, config, ...)
#define TASK_AUX            2   // stage overlay set-up, file text loading, the Extreme Battle result

#define TCB_FREE            0       // TASK Tcb_status: slot unused
#define TCB_SLEEP           1       // waiting for Tcb_sleep_ctr to run out
#define TCB_START           2       // open a thread at pTcb_pc on the next pass
#define TCB_RESUME          4       // switch back to the thread on the next pass (never set)
#define TCB_RUN             0x7F    // thread has been switched to
#define TCB_SUSPEND         0x40    // bit: Task_suspend; the scheduler skips the slot

typedef struct TASK
{
    USHORT Tcb_status;      // TCB_*
    SHORT Tcb_sleep_ctr;    // sleep countdown in scheduler passes
    LONG (*pTcb_pc)(VOID);  // task entry point
    ULONG Tcb_th;           // kernel thread handle
    TCB2* pTcb;             // kernel TCB entry of the slot (index slot + 1); Init_scheduler writes its SR
    ULONG Tcb_init_sp;      // initial stack pointer for OpenTh
    struct EXEC Tcb_exec;   // only gp is used, for OpenTh
    ULONG* pPc;             // caller return address saved by Task_sleep, not read
    USHORT R_no[6];         // not used
    SHORT Ctr[8];           // not used
    UCHAR Free[16];         // not used
} TASK;

typedef struct MONITOR
{
    ULONG Gp;        // not used
    TASK Task[3];    // task slots, TASK_*
    TASK* pCtcb;     // slot Scheduler is processing
} MONITOR;

typedef struct LOADTASK
{
    ULONG File_no;        // FILECODE.H index of the overlay's CD file
    VOID (*Func)(VOID);   // overlay task entry point
    ULONG** Ld_adr;       // load-destination cell of the overlay
} LOADTASK;

// stores the return address of the enclosing function in dst; Task_sleep uses it only in non-PSX builds
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
#define STORE_RA(dst) __asm__ volatile ("sw $31, 0(%0)" : : "r"(&(dst)) : "memory")
#elif defined(_MSC_VER)
VOID* _ReturnAddress(VOID);    // MSVC intrinsic, declared for IntelliSense

#define STORE_RA(dst) ((dst) = (ULONG*)_ReturnAddress())
#else
#define STORE_RA(dst) ((dst) = (ULONG*)__builtin_return_address(0))
#endif

/*
    frees the three task slots and sets up each: kernel TCB i + 1 with its SR,
    initial stack pointer and gp
 */
VOID Init_scheduler(VOID);

/*
    runs once per frame over the three task slots: status 2 starts a new thread
    (OpenTh), 1 counts Tcb_sleep_ctr down and resumes at zero, 4 resumes. A
    started or resumed slot becomes 0x7F and is switched to with ChangeTh
 */
VOID Scheduler(VOID);

/*
    loads the overlay of Task_no from the CD, waiting for the transfer, and
    starts its entry function as a task

    Level     task slot, TASK_*
    Task_no   Ld_task_tbl index, TASK_*
    returns   bytes read
 */
ULONG Task_lexecute(ULONG Level, ULONG Task_no);

/*
    loads the overlay like Task_lexecute, but replaces the calling task
    (Task_chain) instead of starting one on another slot

    Task_no   Ld_task_tbl index, TASK_*
 */
VOID Task_lchain(ULONG Task_no);

/*
    sets a task slot's entry point and marks it to start on the next scheduler pass

    Level       task slot, TASK_*
    pFuncall    entry function
 */
VOID Task_execute(ULONG Level, CODE_PTR pFuncall);

/*
    puts the current task to sleep and switches to the main thread; the task
    resumes after this call

    Sleep_counter    scheduler passes to sleep (0 and 1 both resume on the next)
 */
VOID Task_sleep(ULONG Sleep_counter);

/*
    closes the current task's thread and returns to the main thread
 */
VOID Task_exit(VOID);

/*
    closes the thread of a task slot if it is active

    Level    task slot, TASK_*
 */
VOID Task_kill(ULONG Level);

/*
    restarts the current task slot at pFuncall: sets entry point and start
    status, closes its thread and switches to the main thread

    pFuncall    new entry function
 */
VOID Task_chain(CODE_PTR pFuncall);

/*
    sets the 0x40 suspend bit of a task's status (already part of running
    status 0x7F); Task_signal clears it

    Level    task slot, TASK_*
 */
VOID Task_suspend(ULONG Level);

/*
    clears the 0x40 suspend bit unconditionally, so running status 0x7F
    becomes 0x3F, which Scheduler does not handle

    Level    task slot, TASK_*
 */
VOID Task_signal(ULONG Level);

/*
    returns the Tcb_status (TCB_*) of a task slot

    Level    task slot, TASK_*
 */
ULONG Task_status(ULONG Level);

#endif      // MONITOR_H
