/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MONITOR.H
 */

#ifndef MONITOR_H
#define MONITOR_H

#include <KERNEL.H>

struct tagTASK
{
    USHORT Tcb_status;      // 0=free, 1=sleep, 2=start, 4=resume, 0x7F=run, |0x40 suspended
    SHORT Tcb_sleep_ctr;    // sleep countdown, scheduler passes
    LONG (*pTcb_pc)(VOID);  // task entry point
    ULONG Tcb_th;           // kernel thread handle
    struct TCB* pTcb;       // kernel TCB bound to this slot
    ULONG Tcb_init_sp;      // initial stack pointer passed to OpenTh
    struct EXEC Tcb_exec;   // EXEC block (entry point/gp) passed to OpenTh
    ULONG* pPc;             // caller return address captured by Task_sleep
    USHORT R_no[6];         // unused; no references found in the decompiled code
    SHORT Ctr[8];           // unused; no references found in the decompiled code
    UCHAR Free[16];         // unused; no references found in the decompiled code
};

struct tagMONITOR
{
    ULONG Gp;        // unused; no references found in the decompiled code
    TASK Task[3];    // the three task slots
    TASK* pCtcb;     // slot currently being processed by Scheduler
};

struct tagLOADTASK
{
    ULONG File_no;        // FILECODE.H index of the overlay's CD file
    VOID (*Func)(VOID);   // overlay task entry point
    ULONG** Ld_adr;       // address of the overlay's load-destination cell
};

/*
    capture the caller's return address into dst; Task_sleep uses it to save
    the address its task should resume at. PSX builds store $ra directly;
    other builds use the compiler's return-address intrinsic, which is only
    valid when inlined into Task_sleep
 */
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
#define STORE_RA(dst) __asm__ volatile ("sw $31, 0(%0)" : : "r"(&(dst)) : "memory")
#elif defined(_MSC_VER)
VOID* _ReturnAddress(VOID);    // MSVC intrinsic, declared here so IntelliSense does not need the VC headers (host build only)
#include "DEF\TYPES.H"

#define STORE_RA(dst) ((dst) = (ULONG*)_ReturnAddress())    // host build stand-in
#else
#define STORE_RA(dst) ((dst) = (ULONG*)__builtin_return_address(0))    // host build stand-in
#endif

extern MONITOR Monitor;    // task scheduler state: the three task slots and the current-slot pointer

/*
    bind each task slot to kernel TCB i + 1 and set its stack pointer and gp
 */
VOID Init_scheduler(VOID);

/*
    runs once per frame over the three task slots; Tcb_status codes are
    2 = start a new thread (OpenTh), 1 = sleeping (count Tcb_sleep_ctr down
    and resume at zero), 4 = resume. Any resumed slot is set to 0x7F (running)
    and handed to the kernel with ChangeTh
 */
VOID Scheduler(VOID);

/*
    load the overlay for Task_no from the CD into its load cell, waiting for
    the transfer, then start its entry function as a new task on Level;
    returns the number of bytes read
 */
ULONG Task_lexecute(ULONG Level, ULONG Task_no);

/*
    same overlay load as Task_lexecute, but the calling task is replaced
    (Task_chain) instead of a new one being started on another level
 */
VOID Task_lchain(ULONG Task_no);

/*
    set a task slot's entry point and mark it to start on the next scheduler
    pass
 */
VOID Task_execute(ULONG Level, VOID* pFuncall);

/*
    put the current task to sleep for Sleep_counter scheduler passes; the
    caller's return address is saved so the task resumes after this call,
    and control returns to the main thread
 */
VOID Task_sleep(ULONG Sleep_counter);

/*
    close the current task's thread and return to the main thread
 */
VOID Task_exit(VOID);

/*
    close the thread for Level's task slot if it is active
 */
VOID Task_kill(ULONG Level);

/*
    replace the current task's entry point with pFuncall, closing its old
    thread first
 */
VOID Task_chain(VOID* pFuncall);

/*
    set the 0x40 suspend bit on a task's status; Task_signal clears it again
 */
VOID Task_suspend(ULONG Level);

/*
    clear the suspend bit set by Task_suspend
 */
VOID Task_signal(ULONG Level);

/*
    return the status code for Level's task slot
 */
ULONG Task_status(ULONG Level);

#endif // MONITOR_H
