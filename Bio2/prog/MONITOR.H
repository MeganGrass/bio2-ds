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
    struct TCB* pTcb;       // kernel TCB array entry slot + 1; Init_scheduler writes its SR
    ULONG Tcb_init_sp;      // initial stack pointer passed to OpenTh
    struct EXEC Tcb_exec;   // EXEC block; only gp is used (set by Init_scheduler, passed to OpenTh)
    ULONG* pPc;             // caller return address captured by Task_sleep (no reader found)
    USHORT R_no[6];         // unused
    SHORT Ctr[8];           // unused
    UCHAR Free[16];         // unused
};

struct tagMONITOR
{
    ULONG Gp;        // unused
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
    capture the caller's return address into dst. the PSX form stores $ra
    directly, but Task_sleep has its own asm for PSX builds and uses this
    macro only in other builds, where it expands to the compiler's
    return-address intrinsic; expanded inside Task_sleep, that gives the
    address Task_sleep returns to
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
    mark the three task slots free, point slot i at kernel TCB i + 1, write
    that TCB's SR, and set each slot's initial stack pointer and gp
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
    load the overlay for Task_no from the CD to the address held in its load
    cell, waiting for the transfer, then set its entry function to start as a
    task on Level; returns the number of bytes read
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
    put the current task to sleep until the Sleep_counter'th scheduler pass
    from now (0 and 1 both resume on the next pass) and switch to the main
    thread; the thread switch is what resumes it after this call. the
    caller's return address is also saved in the slot's pPc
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
    restart the current task slot at pFuncall: sets its entry point and the
    start status, closes its current thread and switches to the main thread
 */
VOID Task_chain(VOID* pFuncall);

/*
    set the 0x40 suspend bit on a task's status; Task_signal clears it again.
    the running status 0x7F already contains that bit
 */
VOID Task_suspend(ULONG Level);

/*
    clear the 0x40 suspend bit set by Task_suspend. the bit is cleared
    unconditionally, so a running status 0x7F becomes 0x3F, which Scheduler
    does not handle
 */
VOID Task_signal(ULONG Level);

/*
    return the status code for Level's task slot
 */
ULONG Task_status(ULONG Level);

#endif // MONITOR_H
