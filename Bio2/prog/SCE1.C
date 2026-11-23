/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE1.C
 */
#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "MAIN.H"
#include "CONFIG.H"
#include "SCE1.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "OM.H"
#include "OMA.H"
#include "PL_WEP2.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "DEF\SCENARIO.H"
#include "STATUS.H"
#include "SUB.H"
#include "GAME.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"
#include "SPL_TBL.H"

ULONG Break_point(SCE_TASK* pSce)
{
    pSce->Data++;
    return 1;
}

ULONG Nop(SCE_TASK* pSce)
{
    pSce->Data++;
    return 1;
}

ULONG Evt_end(SCE_TASK* pSce)
{
    LONG Sub_ctr; // current subroutine nesting level (signed byte); 0 means the top-level script is ending
    UCHAR* D0; // return address popped from Ret_addr for the caller level
    LONG Ifel_ctr; // if/else nesting depth saved for the level being returned to

    Sub_ctr = (SCHAR)pSce->Sub_ctr;
    if (Sub_ctr != 0)
    {
        Sub_ctr--;
        D0 = pSce->Ret_addr[Sub_ctr];
        Ifel_ctr = (SCHAR)pSce->Ifel_ctr[Sub_ctr];
        pSce->Sub_ctr = Sub_ctr;
        pSce->Data = D0;
        pSce->pS_SP = &pSce->Stack[Sub_ctr][Ifel_ctr + 1];
        return 1;
    }
    pSce->Status = 0;
    return 2;
}

ULONG Evt_next(SCE_TASK* pSce)
{
    pSce->Data++;
    return 2;
}

ULONG Evt_chain(SCE_TASK* pSce)
{
    Event_init(pSce, (UINT)pSce->Data[3]);
    return 1;
}

ULONG Evt_exec(SCE_TASK* pSce)
{
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UCHAR Evt_no; // event number to start
    UCHAR Task_level; // task level (slot priority) to start the event on

    pData = pSce->Data;
    Task_level = pData[1];
    Evt_no = pData[3];
    pSce->Data = pData + 4;
    Event_exec((UINT)Task_level, (UINT)Evt_no);
    return 1;
}

ULONG Evt_kill(SCE_TASK* pSce)
{
    Sce.Sce_task[pSce->Data[1]].Status = 0;
    pSce->Data += 2;
    return 1;
}

/*
    Forward-jump record of Ifel_ck and Else_ck: the USHORT jump offset is at +2;
    the opcode byte and the byte after it are not read here.
*/
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Ofs; // jump offset from the end of this record
} SCE_JMP_REC;

ULONG Ifel_ck(SCE_TASK* pSce)
{
    UCHAR* pData; // local alias for the opcode record at the script cursor
    ULONG D0; // absolute address of the else/endif target, pushed on the if/else stack

    pData = pSce->Data;
    pSce->Data = pData + 4;
    /*
        The jump target (the record end plus the USHORT offset) is computed from the
        already-advanced Data pointer, before the Ifel counter is raised.
    */
    D0 = (ULONG)pSce->Data + ((SCE_JMP_REC*)pData)->Ofs;
    pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr]++;
    *pSce->pS_SP++ = D0;
    return 1;
}

ULONG Else_ck(SCE_TASK* pSce)
{
    pSce->pS_SP = pSce->pS_SP + -1;
    pSce->Data = pSce->Data + ((SCE_JMP_REC*)pSce->Data)->Ofs;
    pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    return 1;
}

ULONG Endif(SCE_TASK* pSce)
{
    pSce->pS_SP = pSce->pS_SP + -1;
    pSce->Data += 2;
    pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    return 1;
}

// Sleep record: the USHORT count is at +2
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Sleep_cnt; // frames to sleep
} SCE_SLEEP_REC;

ULONG Sleep(SCE_TASK* pSce)
{
    // Sub_idx is a full-width signed index read from the signed Sub_ctr byte
    LONG Sub_idx;    // full-width signed index read from the signed Sub_ctr byte
    UCHAR Loop_cnt; // new loop level after pushing the sleep counter
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Sub_idx = (SCHAR)pSce->Sub_ctr;
    pSce->Data = pData + 1;
    Loop_cnt = pSce->Loop_ctr[Sub_idx] + 1;
    pSce->Loop_ctr[Sub_idx] = Loop_cnt;
    // Lcnt[Sub_idx] row at pSce + 0xA0 + Sub_idx * 8, column is the new loop level as a signed byte
    pSce->Lcnt[Sub_idx][(SCHAR)Loop_cnt] = ((SCE_SLEEP_REC*)pData)->Sleep_cnt;
    return 1;
}

ULONG Sleeping(register SCE_TASK* pSce)
{
    register ULONG Sub_ctr; // current subroutine nesting level

    Sub_ctr = pSce->Sub_ctr;
    if (--pSce->Lcnt[Sub_ctr][pSce->Loop_ctr[Sub_ctr]] == 0)
    {
        pSce->Data += 3;
        pSce->Loop_ctr[Sub_ctr]--;
    }
    return 2;
}

ULONG Wsleep(SCE_TASK* pSce)
{
    pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] + 1;
    pSce->Data++;
    return 1;
}

ULONG Wsleeping(SCE_TASK* pSce)
{
    if (((G.Status_flg & STAT_XA_VOICE) == 0) && ((Moji.Mess_flg & 0x80) == 0))
    {
        pSce->Data++;
        pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    }
    return 2;
}

// Loop-header record of For: SHORT break offset at +2 and SHORT loop count at +4.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Brk_ofs; // offset to the break target from the end of this record
    SHORT Lcnt; // loop count
} SCE_FOR_REC;

// Loop-header record of For2 and While and Do: SHORT break offset at +2.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Brk_ofs; // offset to the break target from the end of this record
} SCE_BRK_REC;

ULONG For(register SCE_TASK* pSce)
{
    register ULONG D0; // break offset read from the loop header
    register ULONG Sub_ctr; // current subroutine nesting level (sign-extended)
    register ULONG Loop_ctr; // new loop level after the push
    register UCHAR* pData; // local alias for the loop header at the script cursor

    pData = pSce->Data;
    Sub_ctr = (SCHAR)pSce->Sub_ctr;
    if (((SCE_FOR_REC*)pData)->Lcnt != 0)
    {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        D0 = ((SCE_FOR_REC*)pData)->Brk_ofs;
        pSce->Lcnt[Sub_ctr][(SCHAR)Loop_ctr] = ((SCE_FOR_REC*)pData)->Lcnt;
        pData += 6;
        pSce->Data = pData;
        pSce->Lbreak[Sub_ctr][(SCHAR)Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][(SCHAR)Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][(SCHAR)Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    }
    else
    {
        D0 = ((SCE_FOR_REC*)pData)->Brk_ofs;
        pSce->Data = pData + D0 + 6;
    }
    return 1;
}

ULONG For2(SCE_TASK* pSce)
{
    register ULONG D0; // break offset read from the loop header
    register ULONG Sub_ctr; // current subroutine nesting level
    register ULONG Loop_ctr; // new loop level after the push
    register UCHAR* pData; // local alias for the loop header at the script cursor

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    if ((&G.SaveData.F_atari)[pData[5]])
    {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        D0 = ((SCE_BRK_REC*)pData)->Brk_ofs;
        pSce->Lcnt[Sub_ctr][Loop_ctr] = (&G.SaveData.F_atari)[pData[5]];
        pSce->Data = pData += 6;
        pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    }
    else
    {
        D0 = ((SCE_BRK_REC*)pData)->Brk_ofs;
        pSce->Data = pData + D0 + 6;
    }
    return 1;
}

ULONG Next(SCE_TASK* pSce)
{
    ULONG Sub_idx; // current subroutine nesting level
    ULONG Loop_idx; // innermost loop level of that subroutine

    /*
        Lcnt[Sub][Loop] counts the passes of the innermost loop: while it is not zero, Data returns to the saved
        loop start; otherwise Data steps past this 2-byte opcode and the loop level is popped.
    */
    Sub_idx = pSce->Sub_ctr;
    Loop_idx = pSce->Loop_ctr[Sub_idx];
    if (--pSce->Lcnt[Sub_idx][Loop_idx])
    {
        pSce->Data = pSce->Lstack[Sub_idx][Loop_idx];
    }
    else
    {
        pSce->Data += 2;
        pSce->Loop_ctr[Sub_idx]--;
    }
    return 1;
}

ULONG While(register SCE_TASK* pSce)
{
    register ULONG D0; // break offset read from the loop header
    register ULONG Loop_ctr; // new loop level after the push
    register ULONG Sub_ctr; // current subroutine nesting level
    register UCHAR* pData; // local alias for the loop header at the script cursor

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = ((SCE_BRK_REC*)pData)->Brk_ofs;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pData += 4;
    pSce->Data = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    if (While_main(pSce, pData, (SCHAR)pData[-3]) != 0)
    {
        return 1;
    }
    else
    {
        pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
        pSce->Loop_ctr[Sub_ctr]--;
        return 1;
    }
}

ULONG Ewhile(SCE_TASK* pSce)
{
    SCHAR Sub_idx; // current subroutine nesting level (signed byte)

    Sub_idx = pSce->Sub_ctr;
    pSce->Data = pSce->Lstack[Sub_idx][pSce->Loop_ctr[Sub_idx]];
    pSce->Loop_ctr[Sub_idx] = pSce->Loop_ctr[Sub_idx] - 1;
    return 1;
}

ULONG Do(register SCE_TASK* pSce)
{
    register ULONG D0; // break offset read from the loop header
    register ULONG Sub_ctr; // current subroutine nesting level
    register ULONG Loop_ctr; // new loop level after the push
    register UCHAR* pData; // local alias for the loop header at the script cursor

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = ((SCE_BRK_REC*)pData)->Brk_ofs;
    pData += 4;
    pSce->Data = pData;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    return 1;
}

ULONG Edwhile(SCE_TASK* pSce)
{
    ULONG Sub_ctr; // current subroutine nesting level (sign-extended)
    UCHAR* pCmd; // start of this opcode record
    ULONG Ret; // result of the loop condition
    UCHAR* pData; // first condition term, just past the 2-byte opcode

    pCmd = pSce->Data;
    pData = pCmd + 2;
    pSce->Data = pData;
    // Sub_ctr is read as a signed byte and kept sign-extended in a ULONG for indexing.
    Sub_ctr = (SCHAR)pSce->Sub_ctr;
    Ret = While_main(pSce, pData, pCmd[1]);
    // Each branch returns 1 itself.
    if (Ret != 0)
    {
        pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
        return 1;
    }
    else
    {
        pSce->Loop_ctr[Sub_ctr]--;
        return 1;
    }
}

/*
    Condition term of While_main: SHORT logic operator at +0
    and the opcode byte of the next term at +2 (dispatched via Sce_jmp_tbl).
*/
typedef struct
{
    SHORT Logic_op; // logic operator joining this term to the next (0 = and, nonzero = or)
    UCHAR Op; // opcode of the next condition term
} SCE_COND_REC;

ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs)
{
    SHORT Logic_op; // logic operator joining the current term to the previous result (0 = and, nonzero = or)
    UINT Ret; // accumulated condition result
    UINT Cmd_ret; // result of the condition term just executed
    UCHAR* pEnd; // end of the condition terms

    pEnd = pData + Ofs;
    Ret = ((SCE_JMP_FUNC)(Sce_jmp_tbl[*pData]))(pSce);
    // Walk the condition terms with pData as the cursor
    pData = pSce->Data;
    while (pData != pEnd)
    {
        Logic_op = ((SCE_COND_REC*)pData)->Logic_op;
        pData += 2;
        pSce->Data = pData;
        // pData - 2 is the start of the term; its Op byte is the command opcode
        Cmd_ret = ((SCE_JMP_FUNC)(Sce_jmp_tbl[((SCE_COND_REC*)(pData - 2))->Op]))(pSce);
        pData = pSce->Data;
        if (Logic_op != 0)
        {
            Ret |= Cmd_ret;
        }
        else
        {
            Ret &= Cmd_ret;
        }
    }
    return Ret;
}

// Switch head record: USHORT break offset at +2
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Brk_ofs; // offset to the break target from the end of this record
} SCE_SWITCH_REC;

/*
    Case record: USHORT offset to the next case at +2, SHORT case value at +4;
    the opcode byte at +0 is the case marker.
*/
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Ofs; // jump offset from the end of this record
    SHORT Val; // case value to compare against
} SCE_CASE_REC;

ULONG Switch(register SCE_TASK* pSce)
{
    register ULONG D0; // break offset, then reused as the case skip offset
    register ULONG D1; // opcode byte of the current record, then the case value
    register ULONG D2; // value of the switched Sce_work variable
    register ULONG Work_no; // index of the switched variable
    register ULONG Sub_ctr; // current subroutine nesting level
    register ULONG Loop_ctr; // new loop level after the push
    register UCHAR* pData; // cursor over the case records

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Work_no = pData[1];
    D0 = ((SCE_SWITCH_REC*)pData)->Brk_ofs;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    pData += 4;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];

    // Work_no indexes (&G.F_atari)[Work_no], reading the save halfwords that follow it.
    D2 = (&G.SaveData.F_atari)[Work_no];

    while (1)
    {
        if ((D1 = *pData) == 21)
        {
            pData += 2;
            break;
        }
        if (D1 == 22)
        {
            pSce->Loop_ctr[Sub_ctr]--;
            pData += 2;
            break;
        }
        D0 = ((SCE_CASE_REC*)pData)->Ofs;
        D1 = ((SCE_CASE_REC*)pData)->Val;
        pData += 6;
        if (D2 == D1)
        {
            break;
        }
        pData += D0;
    }
    pSce->Data = pData;
    return 1;
}

ULONG Case(SCE_TASK* pSce)
{
    pSce->Data += 6;
    return 1;
}

ULONG Default(SCE_TASK* pSce)
{
    pSce->Data += 2;
    return 1;
}

ULONG Eswitch(SCE_TASK* pSce)
{
    pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] = pSce->Loop_ctr[(SCHAR)pSce->Sub_ctr] - 1;
    pSce->Data += 2;
    return 1;
}

// Goto record: SHORT jump offset at +4; the bytes at +1 and +2 are read individually
typedef struct
{
    UCHAR Dummy[4]; // unused opcode/operand bytes, already consumed by index
    SHORT Jmp_ofs; // jump offset from this record
} SCE_GOTO_REC;

/*
    The task level index is a ULONG holding the sign-extended Sub_ctr byte (lb), as in the prototype's ULONG Sub_ctr local;
    the jump offset is a LONG local loaded with lh, and the stack slot is Stack[level] + (Ifel_ctr + 1).
*/
ULONG Goto(SCE_TASK* pSce)
{
    ULONG Sub_idx; // current subroutine nesting level (sign-extended)
    UCHAR Ifel_val; // if/else depth to restore at the target
    UCHAR Loop_val; // loop level to restore at the target
    LONG Jmp_ofs; // signed jump offset from the record start
    UCHAR* pData; // local alias for the opcode record at the script cursor

    Sub_idx = (SCHAR)pSce->Sub_ctr;
    pData = pSce->Data;
    Ifel_val = pData[1];
    Loop_val = pData[2];
    Jmp_ofs = ((SCE_GOTO_REC*)pData)->Jmp_ofs;
    pSce->Ifel_ctr[Sub_idx] = Ifel_val;
    pSce->pS_SP = pSce->Stack[Sub_idx] + (Ifel_val + 1);
    pSce->Loop_ctr[Sub_idx] = Loop_val;
    pSce->Data = pData + Jmp_ofs;
    return 1;
}

ULONG Gosub(SCE_TASK* pSce)
{
    register ULONG D0; // index of the target subroutine in the script offset table
    register ULONG Sub_ctr; // subroutine nesting level, incremented for the call
    register UCHAR* pData; // script cursor, then the subroutine table

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    D0 = pData[1];
    pData += 2;
    pSce->Ret_addr[Sub_ctr] = pData;
    Sub_ctr++;
    pSce->Ifel_ctr[Sub_ctr] = -1;
    pSce->Loop_ctr[Sub_ctr] = -1;
    pSce->pS_SP = pSce->Stack[Sub_ctr];
    pData = Sce.pCScd;
    pSce->Data = pData + ((USHORT*)pData)[D0];
    pSce->Sub_ctr = Sub_ctr;
    return 1;
}

ULONG Return(SCE_TASK* pSce)
{
    SCHAR Sub_idx; // caller subroutine nesting level

    Sub_idx = (SCHAR)(pSce->Sub_ctr - 1);
    pSce->Sub_ctr = Sub_idx;
    pSce->Data = pSce->Ret_addr[Sub_idx];
    pSce->pS_SP = pSce->Stack[Sub_idx] + ((SCHAR)pSce->Ifel_ctr[Sub_idx] + 1);
    return 1;
}

ULONG Break(SCE_TASK* pSce)
{
    INT Sub_idx; // current subroutine nesting level
    INT Loop_idx; // innermost loop level being left

    Sub_idx = (SCHAR)pSce->Sub_ctr;
    Loop_idx = pSce->Loop_ctr[Sub_idx];
    pSce->Data = pSce->Lbreak[Sub_idx][Loop_idx];
    pSce->Ifel_ctr[Sub_idx] = pSce->Loop_if_class[Sub_idx][Loop_idx];
    pSce->Loop_ctr[Sub_idx] = Loop_idx - 1;
    return 1;
}

ULONG Work_copy(SCE_TASK* pSce)
{
    ULONG Dst_ofs; // byte offset from the end of the record to the destination
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UCHAR D0; // source Sce_work variable number
    UCHAR D2; // nonzero stores a halfword, zero stores a byte

    pData = pSce->Data;
    D0 = pData[1];
    Dst_ofs = pData[2];
    D2 = pData[3];
    pData += 4;
    pSce->Data = pData;
    if (D2 != 0)
    {
        *(SHORT*)(pData + Dst_ofs) = G.SaveData.Sce_work[D0 - 4];
    }
    else
    {
        pData[Dst_ofs] = (UCHAR)G.SaveData.Sce_work[D0 - 4];
    }
    return 1;
}

ULONG Rbj_reset(SCE_TASK* pSce)
{
    /*
        Replace_rdt is called through a LONG-returning cast rather than its own void prototype,
        matching the implicit-int-return convention used for interpreter opcode calls.
    */
    ((LONG (*)(VOID))Replace_rdt)();
    Sce.Rbj_reset_flg = 1;
    pSce->Data++;
    return 1;
}

// addresses of GLOBAL (G) flag words, indexed by Ck/Set's Flg_addr index operand (Flg_no)
ULONG* Flg_addr[40] =
{
    (ULONG*)&G.System_flg,                // 0 //
    (ULONG*)&G.Status_flg,                // 1 //
    (ULONG*)&G.Stop_flg,                  // 2 //
    (ULONG*)&G.SaveData.Scenario_flg[0],  // 3 //
    (ULONG*)&G.SaveData.Common_flg[0],    // 4 //
    (ULONG*)&G.SaveData.Room_flg[0],      // 5 //
    (ULONG*)&G.SaveData.Enemy_flg[0],     // 6 //
    (ULONG*)&G.SaveData.Enemy_flg2[0],    // 7 //
    (ULONG*)&G.SaveData.Item_flg[0],      // 8 //
    (ULONG*)&G.SaveData.Map_flg[0],       // 9 //
    (ULONG*)&G.Use_flg[0],                // 10 //
    (ULONG*)&Moji.Mess_flg,               // 11 //
    (ULONG*)&G.Room_enemy_flg,            // 12: Room_enemy_flg (low half) + Room_player_flg (high half) //
    (ULONG*)&G.SaveData.Pri_be_flg[0][0],  // 13 //
    (ULONG*)&G.SaveData.Pri_be_flg[1][0],  // 14 //
    (ULONG*)&G.SaveData.Pri_be_flg[2][0],  // 15 //
    (ULONG*)&G.SaveData.Pri_be_flg[3][0],  // 16 //
    (ULONG*)&G.SaveData.Pri_be_flg[4][0],  // 17 //
    (ULONG*)&G.SaveData.Pri_be_flg[5][0],  // 18 //
    (ULONG*)&G.SaveData.Pri_be_flg[6][0],  // 19 //
    (ULONG*)&G.SaveData.Pri_be_flg[7][0],  // 20 //
    (ULONG*)&G.SaveData.Pri_be_flg[8][0],  // 21 //
    (ULONG*)&G.SaveData.Pri_be_flg[9][0],  // 22 //
    (ULONG*)&G.SaveData.Pri_be_flg[10][0], // 23 //
    (ULONG*)&G.SaveData.Pri_be_flg[11][0], // 24 //
    (ULONG*)&G.SaveData.Pri_be_flg[12][0], // 25 //
    (ULONG*)&G.SaveData.Pri_be_flg[13][0], // 26 //
    (ULONG*)&G.SaveData.Pri_be_flg[14][0], // 27 //
    (ULONG*)&G.SaveData.Pri_be_flg[15][0], // 28 //
    (ULONG*)&G.SaveData.Zapping_flg[0],    // 29 //
    (ULONG*)&G.Rbj_set_flg,                // 30 //
    (ULONG*)&G.SaveData.Key_flg[0],        // 31 //
    (ULONG*)&G.SaveData.Map_c_flg[1],      // 32 //
    (ULONG*)&G.SaveData.Map_i_flg,         // 33 //
    (ULONG*)&G.SaveData.Item_flg2[0],      // 34 //
    (ULONG*)&G.SaveData.Map_o_flg,         // 35 //
    (ULONG*)&G.SaveData.ExData0[0],        // 36 //
    (ULONG*)&G.SaveData.ExData1[0],        // 37 //
    (ULONG*)&G.SaveData.ExData2[0],        // 38 //
    (ULONG*)&G.SaveData.ExData3[0],        // 39 //
};

/*
    Ck record: USHORT flag bit selector at +2. Selector layout: bits 0-4 = bit in the ULONG, bits 5-7 = word index
    (byte offset (Bit >> 3) & 0x1C) inside Flg_addr[Flg_no], bits 8+ = 0 means invert.
*/
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Bit; // flag bit selector
} SCE_CK_REC;

ULONG Ck(SCE_TASK* pSce)
{
    UCHAR* pData; // local alias for the opcode record at the script cursor
    LONG D0; // Flg_addr index
    LONG D1; // flag bit selector
    LONG D2; // result (1 when the tested bit is set; inverted when the selector high byte is 0)
    ULONG* pFlg; // flag word containing the tested bit

    pData = pSce->Data;
    D0 = pData[1];                  // Flg_addr index
    D1 = ((SCE_CK_REC*)pData)->Bit; // bit selector; LONG so that D1 >> 8 is an arithmetic shift
    pSce->Data = pData + 4;
    // word (D1 >> 5) & 7 of the flag array
    pFlg = Flg_addr[D0] + ((D1 >> 5) & 7);
    // the if/else form keeps the masked word in its own register
    if (*pFlg & (0x80000000U >> (D1 & 0x1F)))
    {
        D2 = 1;
    }
    else
    {
        D2 = 0;
    }
    // high byte of the selector 0: the result is inverted (test for a clear bit)
    if ((D1 >> 8) == 0)
    {
        D2 ^= 1;
    }
    return D2;
}

ULONG Set(SCE_TASK* pSce)
{
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UCHAR D0; // Flg_addr index
    LONG D1; // flag bit number
    LONG D2; // operation (0 = clear, 1 = set, 7 = toggle)
    ULONG* pFlg; // flag word containing the bit
    ULONG Top; // mask of the most significant bit, shifted right by Bit
    LONG Bit; // bit position within the flag word

    pData = pSce->Data;
    D0 = pData[1];
    D1 = pData[2];
    D2 = pData[3];
    pSce->Data = pData + 4;
    pFlg = Flg_addr[D0] + (D1 >> 5);
    Bit = D1 & 0x1F;
    Top = 0x80000000U;
    // every case returns 1
    switch (D2)
    {
    case 0:
        *pFlg &= ~(Top >> Bit);
        return 1;
    case 1:
        *pFlg |= Top >> Bit;
        return 1;
    case 7:
        *pFlg ^= Top >> Bit;
        return 1;
    }
    return 1;
}

// Compare record: USHORT comparison word at +2 and USHORT value at +4.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Cmp_word; // comparison operator and variable number, packed
    SHORT Cmp_val; // value to compare against
} SCE_CMP_REC;

ULONG Cmp(SCE_TASK* pSce)
{
    LONG Cmp_val; // value to compare against
    LONG Var_val; // current value of the Sce_work variable
    UINT Cmp_word; // packed comparison operator (high byte) and variable number (low byte)
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UINT Var_no; // Sce_work variable number (variables start at 4)

    pData = pSce->Data;
    Cmp_word = ((SCE_CMP_REC*)pData)->Cmp_word;
    Cmp_val = ((SCE_CMP_REC*)pData)->Cmp_val;
    pSce->Data = pData + 6;
    Var_no = Cmp_word & 0xFF;
    Var_val = G.SaveData.Sce_work[Var_no - 4];
    switch (Cmp_word >> 8)
    {
    case CMP_EQ:
        return (ULONG)(Var_val == Cmp_val);
    case CMP_GT:
        return (ULONG)(Cmp_val < Var_val);
    case CMP_GE:
        return (Var_val < Cmp_val) ^ 1;
    case CMP_LT:
        return (ULONG)(Var_val < Cmp_val);
    case CMP_LE:
        return (Cmp_val < Var_val) ^ 1;
    case CMP_NE:
        return (ULONG)(Var_val != Cmp_val);
    case CMP_AND:
        return (ULONG)((Var_val & Cmp_val) != 0);
    }
}

// Save record: SHORT value at +2
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Set_val; // value to store
} SCE_SAVE_REC;

ULONG Save(SCE_TASK* pSce)
{
    UCHAR Var_no; // destination Sce_work variable number (variables start at 4)
    LONG Set_val; // value to store
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Var_no = pData[1];
    Set_val = ((SCE_SAVE_REC*)pData)->Set_val;
    pSce->Data = pData + 4;
    G.SaveData.Sce_work[Var_no - 4] = Set_val;
    return 1;
}

ULONG Copy(SCE_TASK* pSce)
{
    UCHAR Dst_no; // destination Sce_work variable number
    UCHAR Src_no; // source Sce_work variable number
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Dst_no = pData[1];
    Src_no = pData[2];
    pSce->Data = pData + 3;
    G.SaveData.Sce_work[Dst_no - 4] = G.SaveData.Sce_work[Src_no - 4];
    return 1;
}

// Calc record (also used by Member_calc): USHORT command word at +2 and SHORT immediate at +4.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Cmd_word; // operation and destination variable number, packed
    SHORT Imm; // immediate operand
} SCE_CALC_REC;

ULONG Calc(SCE_TASK* pSce)
{
    LONG Imm; // immediate operand
    USHORT Cmd_word; // packed operation (low byte) and destination variable (high byte)
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Cmd_word = ((SCE_CALC_REC*)pData)->Cmd_word;
    Imm = ((SCE_CALC_REC*)pData)->Imm;
    pSce->Data = pData + 6;
    Calc_branch(Cmd_word & 0xFF, G.SaveData.Sce_work + ((Cmd_word >> 8) - 4), (INT)Imm);
    return 1;
}

ULONG Calc2(SCE_TASK* pSce)
{
    /*
        With LONG locals the Sce_work read is a single halfword load passed straight to Calc_branch,
        and the frame has 32 bytes with no extra stack slots.
    */
    LONG Op_no; // calculation operation number
    LONG Dst_no; // destination Sce_work variable number
    LONG Src_val; // operand read from a Sce_work variable
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Op_no = pData[1];
    Dst_no = pData[2];
    Src_val = G.SaveData.Sce_work[pData[3] - 4];
    pSce->Data = pData + 4;
    Calc_branch(Op_no, G.SaveData.Sce_work + (Dst_no - 4), Src_val);
    return 1;
}

VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num)
{
    LONG Value; // new value to store through Ans

    switch (Exp)
    {
    case CALC_ADD:
        Value = (USHORT)*Ans + Num;
        break;
    case CALC_SUB:
        Value = (USHORT)*Ans - Num;
        break;
    case CALC_MUL:
        *Ans = *Ans * Num;
        return;
    case CALC_DIV:
        {
            INT q; // quotient of *Ans / Num
            DIV_S(q, (INT)*Ans, Num);
            *Ans = (SHORT)q;
        }
        return;
    case CALC_MOD:
        {
            INT r; // remainder of *Ans / Num
            MOD_S(r, (INT)*Ans, Num);
            *Ans = (SHORT)r;
        }
        return;
    case CALC_OR:
        Value = (USHORT)*Ans | Num;
        break;
    case CALC_AND:
        Value = (USHORT)*Ans & Num;
        break;
    case CALC_XOR:
        Value = (USHORT)*Ans ^ Num;
        break;
    case CALC_NOT:
        Value = ~(USHORT)*Ans;
        break;
    case CALC_SL:
        Value = (USHORT)*Ans << Num;
        break;
    case CALC_SR_16BIT:
        Value = (INT)(USHORT)*Ans >> Num;
        break;
    case CALC_SR_32BIT:
        Value = (INT)*Ans >> Num;
        break;
    default:
        return;
    }
    *Ans = Value;
}

ULONG Sce_rnd(SCE_TASK* pSce)
{
    pSce->Data++;
    Sce_rnd_set();
    return 1;
}

ULONG Cut_chg(SCE_TASK* pSce)
{
    ULONG D0; // cut number in bits 0-6, bit 7 set to clear Bg_chg_flg afterwards
    ULONG* pStatus_flg; // local alias for G.Status_flg

    /*
        The address of G.Status_flg is cached in a local pointer and used both
        before and after the Cut_chg_main call.
    */
    pStatus_flg = &G.Status_flg;
    *pStatus_flg |= STAT_CAM_LOCK;
    D0 = pSce->Data[1];
    Cut_chg_main(D0 & 0x7F);
    *pStatus_flg |= STAT_BG_JUST_DRAWN;
    if ((D0 & 0x80) != 0)
    {
        Main.Bg_chg_flg = 0;
    }
    pSce->Data += 2;
    return 1;
}

ULONG Cut_old(SCE_TASK* pSce)
{
    Cut_chg_main((UINT)Sce.Cut_old);
    G.Status_flg = (G.Status_flg | STAT_BG_JUST_DRAWN) & ~STAT_CAM_LOCK;
    pSce->Data++;
    return 1;
}

VOID Cut_chg_main(ULONG Cut_no)
{
    /*
        The previous cut is copied from the SHORT field as a whole halfword before the new
        cut is stored, then kept as only its low byte in Sce.Cut_old.
    */
    Sce.Cut_old = G.SaveData.Cut_no;
    G.SaveData.Cut_no = Cut_no;
    Main.Bg_chg_flg = 1;
    Cut_change(Cut_no);
}

ULONG Cut_auto(SCE_TASK* pSce)
{
    if (pSce->Data[1] == 1)
    {
        G.Status_flg &= ~STAT_CAM_LOCK;
    }
    else
    {
        G.Status_flg |= STAT_CAM_LOCK;
    }
    pSce->Data += 2;
    return 1;
}

ULONG Cut_replace(SCE_TASK* pSce)
{
    register ULONG D0; // first cut number of the pair to swap
    register ULONG D1; // second cut number of the pair to swap
    register VCUT* pCcut; // cursor over the room cut table
    UCHAR Fcut; // from-cut of the current table entry (0xFF ends the table)
    ULONG cur; // copy of Fcut used for the comparisons

    D0 = pSce->Data[1];
    D1 = pSce->Data[2];
    pCcut = G.pRoom->pVcut;
    Fcut = pCcut->Fcut;
    while (Fcut != 0xFF)
    {
        cur = Fcut;
        if (cur == D0)
        {
            pCcut->Fcut = D1;
        }
        else if (cur == D1)
        {
            pCcut->Fcut = D0;
        }
        if (pCcut->Tcut == D0)
        {
            pCcut->Tcut = D1;
        }
        else if (pCcut->Tcut == D1)
        {
            pCcut->Tcut = D0;
        }
        pCcut++;
        Fcut = pCcut->Fcut;
    }
    if ((G.Cccut_next)->Fcut == D0)
    {
        Cut_change(D1);
    }
    pSce->Data += 3;
    return 1;
}

ULONG Cut_be_set(register SCE_TASK* pSce)
{
    register ULONG D0; // from-cut number to find, then the entry offset
    register ULONG Be_val; // Be_flg value to store
    register VCUT* pCcut = G.pRoom->pVcut; // cursor over the room cut table

    D0 = pSce->Data[1];
    while (pCcut->Fcut != D0)
    {
        pCcut++;
    }

    D0 = pSce->Data[2];
    Be_val = pSce->Data[3];
    pCcut += D0;
    pCcut->Be_flg = Be_val;

    pSce->Data += 4;
    return 1;
}

// Message record: USHORT stop data at +4
typedef struct
{
    UCHAR Dummy[4]; // unused opcode/operand bytes, already consumed by index
    USHORT Stop_hi; // high half of the message stop-flag mask
} SCE_MESSAGE_REC;

ULONG Message_on(SCE_TASK* pSce)
{
    UCHAR Mess_no; // message number
    UCHAR Attr_b; // message attribute bits
    USHORT Stop_hi; // high half of the stop-flag mask
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Mess_no = pData[2];
    Attr_b = pData[3];
    Stop_hi = ((SCE_MESSAGE_REC*)pData)->Stop_hi;
    pSce->Data = pData + 6;
    Mess_set(0, Attr_b | 0x300, (UINT)Mess_no, (UINT)Stop_hi << 0x10);
    G.Stop_flg |= (UINT)Stop_hi << 0x10;
    return 1;
}

ULONG Aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot for this AOT number

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == (SCE_AOT*)0x0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data += 0x14;
    return 1;
}

ULONG Aot_set_4p(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot for this AOT number

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == (SCE_AOT*)0x0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data[3] |= SCE_POINT4;
    pSce->Data += 0x1C;
    return 1;
}

ULONG Door_aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot for this AOT number

    /*
        The address of the Sce_aot slot is formed once and reused for both the
        empty-slot test and the store of the new AOT pointer.
    */
    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == (SCE_AOT*)0x0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data += 0x20;
    return 1;
}

ULONG Door_aot_set_4p(SCE_TASK* pSce)
{
    SCE_AOT** ppAot; // slot in G.Sce_aot for this AOT number

    // The address of the Sce_aot slot is formed once and used for both the NULL test and the store.
    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == (SCE_AOT*)0x0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    pSce->Data[3] |= SCE_POINT4;
    pSce->Data += 0x28;
    return 1;
}

// Item_aot record (Item_aot_set and Item_aot_set2): USHORT flag word at +18; the other bytes of the record are read as bytes by the handler.
typedef struct
{
    UCHAR Dummy[18]; // unused opcode/operand bytes, already consumed by index
    USHORT Flg_bit; // flag bit selector
} SCE_ITEM_AOT_REC;

ULONG Item_aot_set(SCE_TASK* pSce)
{
    // reserved to match the function's frame size; never read
    volatile INT Rsv[2];    // unused stack padding
    UCHAR Work_a; // AOT slot number, then the item action flags
    USHORT Flg_bit; // flag bit selector of the item
    ULONG Ret; // nonzero when the item has already been taken
    ULONG* p; // item flag array for the current stage
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UINT Ob_no; // object-model slot of the item (0x20 or more means none)
    tagGLOBAL* pG; // local alias for the global work area G

    pG = &G;
    pData = pSce->Data;
    Flg_bit = ((SCE_ITEM_AOT_REC*)pData)->Flg_bit;
    Ob_no = (UINT)pData[0x14];
    pSce->Data = pData + 0x16;
    Work_a = pData[1];
    if (pG->Sce_aot[Work_a] == (SCE_AOT*)0x0)
    {
        pG->nSce_aot++;
    }
    pG->Sce_aot[Work_a] = (SCE_AOT*)(pData + 2);
    if (3 < pG->SaveData.Stage_no)
    {
        p = Flg_addr[FLAG_ITEM_2];
    }
    else
    {
        p = Flg_addr[FLAG_ITEM];
    }
    Ret = Flg_ck((ULONG*)p, (UINT)Flg_bit);
    if (Ret != 0)
    {
        pG->Sce_aot[Work_a]->Id = SCE_NOTHING;
        if (Ob_no < 0x20)
        {
            pG->Ob_model[Ob_no].Be_flg = 0x80000000;
            pG->Ob_model[Ob_no].Free0 = 0;
        }
    }
    else
    {
        if (Ob_no < 0x20)
        {
            Work_a = pData[0x15];
            pG->Ob_model[Ob_no].Free0 = Work_a;
            if ((Work_a & ITEM_ACTION_BE_FLG) != 0)
            {
                pG->Ob_model[Ob_no].Be_flg = 0x80000000;
            }
        }
    }
    return 1;
}

ULONG Item_aot_set2(SCE_TASK* pSce)
{
    register ULONG D0; // AOT slot number, then the item action flags
    register ULONG Flg_no; // item flag bit number
    register ULONG Om_no; // object-model slot of the item (32 or more means none)
    register ULONG* A0; // item flag array for the current stage
    register ULONG* A1; // extra-data flag array for the current stage
    register ULONG Rate; // percent chance of the alternate item
    register UCHAR* pData; // local alias for the opcode record at the script cursor
    register tagGLOBAL* pG; // local alias for the global work area G
    SVECTOR Svec; // unused; reserved to match the function's frame size
    extern INT Stage_room_to_mapno(INT Stage_no, INT Room_no);
    extern VOID Flg_on(ULONG* p, ULONG x);

    pG = &G;
    pData = pSce->Data;

    Flg_no = *(USHORT*)(pData + 0x12);
    Om_no = pData[0x14];
    pSce->Data = pData + 0x18;

    D0 = pData[1];
    if (pG->Sce_aot[D0] == 0)
    {
        pG->nSce_aot++;
    }
    pG->Sce_aot[D0] = (SCE_AOT*)(pData + 2);

    if (G.SaveData.Stage_no >= 4)
    {
        A0 = Flg_addr[FLAG_ITEM_2];
        A1 = Flg_addr[FLAG_EX_1];
    }
    else
    {
        A0 = Flg_addr[FLAG_ITEM];
        A1 = Flg_addr[FLAG_EX_0];
    }

    if (!Flg_ck(pG->SaveData.Map_flg, Stage_room_to_mapno(pG->SaveData.Stage_no, pG->SaveData.Room_no)))
    {
        Rate = pData[0x16];
        if ((ULONG)((INT)Rnd_s32() * 100 / 256) < Rate)
        {
            Flg_on(A1, Flg_no);
        }
        else
        {
            Flg_on(A0, Flg_no);
        }
    }

    if (Flg_ck(A0, Flg_no))
    {
        pG->Sce_aot[D0]->Id = 0;
        if (Om_no < 32)
        {
            pG->Ob_model[Om_no].Be_flg = 0x80000000;
            pG->Ob_model[Om_no].Free0 = 0;
        }
    }
    else if (Om_no < 32)
    {
        D0 = pData[0x15];
        pG->Ob_model[Om_no].Free0 = D0;
        if (D0 & 2)
        {
            pG->Ob_model[Om_no].Be_flg = 0x80000000;
        }
    }

    return 1;
}

// Item_aot_set_4p record: USHORT flag word at +26
typedef struct
{
    UCHAR Dummy[26]; // unused opcode/operand bytes, already consumed by index
    USHORT Flg_bit; // flag bit selector
} SCE_ITEM_AOT4_REC;

ULONG Item_aot_set_4p(SCE_TASK* pSce)
{
    // reserved to match the function's frame size; never read
    volatile INT Rsv[2];    // unused stack padding
    UCHAR Work_a; // AOT slot number, then the item action flags
    USHORT Flg_bit; // flag bit selector of the item
    ULONG Ret; // nonzero when the item has already been taken
    ULONG* p; // item flag array for the current stage
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UINT Ob_no; // object-model slot of the item (0x20 or more means none)
    tagGLOBAL* pG; // local alias for the global work area G

    pG = &G;
    pData = pSce->Data;
    Flg_bit = ((SCE_ITEM_AOT4_REC*)pData)->Flg_bit;
    Ob_no = (UINT)pData[0x1C];
    pData[3] |= SCE_POINT4;
    pSce->Data = pData + 0x1E;
    Work_a = pData[1];
    if (pG->Sce_aot[Work_a] == (SCE_AOT*)0x0)
    {
        pG->nSce_aot++;
    }
    pG->Sce_aot[Work_a] = (SCE_AOT*)(pData + 2);
    if (3 < pG->SaveData.Stage_no)
    {
        p = Flg_addr[FLAG_ITEM_2];
    }
    else
    {
        p = Flg_addr[FLAG_ITEM];
    }
    Ret = Flg_ck((ULONG*)p, (UINT)Flg_bit);
    if (Ret != 0)
    {
        pG->Sce_aot[Work_a]->Id = SCE_NOTHING;
        if (Ob_no < 0x20)
        {
            pG->Ob_model[Ob_no].Be_flg = 0x80000000;
            pG->Ob_model[Ob_no].Free0 = 0;
        }
    }
    else
    {
        if (Ob_no < 0x20)
        {
            Work_a = pData[0x1D];
            pG->Ob_model[Ob_no].Free0 = Work_a;
            if ((Work_a & ITEM_ACTION_BE_FLG) != 0)
            {
                pG->Ob_model[Ob_no].Be_flg = 0x80000000;
            }
        }
    }
    return 1;
}

/*
    Aot_reset record: three signed halfwords at +4, +6 and +8 that are copied to +0, +2 and +4 of the data part of the
    aot entry.
*/
typedef struct
{
    UCHAR Dummy[4]; // unused opcode/operand bytes, already consumed by index
    SHORT Id_type; // new Id/Type pair for the AOT entry
    SHORT nFloor; // new floor number for the AOT entry
    SHORT X_s; // new X position for the AOT entry
} SCE_AOT_RESET_REC;

ULONG Aot_reset(SCE_TASK* pSce)
{
    register ULONG D0; // old AOT type, then the new Id/Type pair
    register ULONG D1; // new floor number
    register ULONG D2; // new X position
    register SHORT* A0; // data part of the AOT entry being rewritten
    register SCE_AOT* pAot; // AOT entry being reset
    register UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    pAot = G.Sce_aot[(SCHAR)pData[1]];
    D0 = pAot->Type;
    pAot->Id = pData[2];
    pAot->Type = pData[3] | (D0 & SCE_POINT4);
    if (D0 & SCE_POINT4)
    {
        A0 = (SHORT*)&((SCE_AOT*)&pAot->Data)->W;
    }
    else
    {
        A0 = (SHORT*)&pAot->Data;
    }
    D0 = ((SCE_AOT_RESET_REC*)pData)->Id_type;
    D1 = ((SCE_AOT_RESET_REC*)pData)->nFloor;
    D2 = ((SCE_AOT_RESET_REC*)pData)->X_s;
    A0[1] = D1;
    A0[0] = D0;
    A0[2] = D2;
    pSce->Data = pData + 10;
    return 1;
}

ULONG Aot_on(SCE_TASK* pSce)
{
    SCE_AOT* pArg; // data part of the AOT passed to its handler

    pCAot = G.Sce_aot[pSce->Data[1]];
    // +0x14: W field of the data part
    pArg = (SCE_AOT*)&((SCE_AOT*)&pCAot->Data)->W;
    if ((pCAot->Type & SCE_POINT4) == 0)
    {
        // +0xC: data part
        pArg = (SCE_AOT*)&pCAot->Data;
    }
    // Called through the table's own SCE_AT_FUNC type (ULONG return, result unused), as SCE_AT.C does.
    Sce_at_jump_tbl[pCAot->Id](pArg);
    pSce->Data += 2;
    return 1;
}

/*
    Object-model record of Obj_model_set (0x26 bytes). Bytes 0..7 are still read as bytes by the handler;
    at +0x20..+0x24 the record is read with the same unsigned halfword load as the earlier fields.
*/
typedef struct
{
    UCHAR Dummy[8]; // unused opcode/operand bytes, already consumed by index
    USHORT Work_d;      // 0x08
    USHORT Be_flg;      // 0x0A
    SHORT Work_a;       // 0x0C
    SHORT Work_b;       // 0x0E
    SHORT Pos_y_s;      // 0x10
    SHORT Pos_z;        // 0x12
    SHORT Cdir_x;       // 0x14
    SHORT Cdir_y;       // 0x16
    SHORT Cdir_z;       // 0x18
    SHORT Ofs_x;        // 0x1A
    SHORT Ofs_y;        // 0x1C
    SHORT Ofs_z;        // 0x1E
    SHORT At_w;     // 0x20
    SHORT Box_h;        // 0x22
    SHORT Box_d;        // 0x24
} SCE_OBJ_SET_REC;

ULONG Obj_model_set(SCE_TASK* pSce)
{
    OBJ_MODEL_WORK* pOm; // object-model slot being set up
    tagGLOBAL* pG = &G; // local alias for the global work area G
    UINT Om_no; // object-model slot number
    UINT Sup_mode; // parent type from the two high bits of Sup_flg
    UCHAR Sup_flg; // parent type (bits 6-7) and parent number (bits 0-5)
    ULONG* pTmd; // TMD address of this object in the room data
    UCHAR* pData; // local alias for the opcode record at the script cursor
    LONG Work_a; // scratch for the record fields copied into pOm
    LONG Work_b; // scratch for the record fields copied into pOm
    LONG Work_d; // scratch for the record fields copied into pOm
    LONG Pos_z; // Z position read from the record
    CC_PARTS_WORK* pCc; // color-change slot set up for this object

    pData = pSce->Data;

    Om_no = pData[1];
    pOm = &pG->Ob_model[Om_no];

    Work_a = pData[2];
    Work_b = pData[6];
    Work_d = ((SCE_OBJ_SET_REC*)pData)->Work_d;
    pOm->Id = Work_a;
    pOm->nFloor = Work_b;
    pOm->Type = Work_d;

    Sup_flg = pData[7];
    if (pOm->Be_flg)
    {
        pOm->Be_flg = 0;
    }
    else
    {
        pOm->Be_flg = (SHORT)(((SCE_OBJ_SET_REC*)pData)->Be_flg | OM_ENABLED);
    }

    // pObj_work_end is updated whenever this slot extends past the current end of the object-model array
    if (G.pObj_work_end < pOm + 1)
    {
        G.pObj_work_end = pOm + 1;
    }

    Work_a = ((SCE_OBJ_SET_REC*)pData)->Work_a;
    Work_b = ((SCE_OBJ_SET_REC*)pData)->Work_b;
    Work_d = ((SCE_OBJ_SET_REC*)pData)->Pos_y_s;
    Pos_z = ((SCE_OBJ_SET_REC*)pData)->Pos_z;
    pOm->Attribute = Work_a;
    pOm->Pos_x = Work_b;
    pOm->Pos_y = Work_d;
    pOm->Pos_z = Pos_z;

    if (Work_a & OM_DISABLED_2)
    {
        pOm->Be_flg &= ~OM_ENABLED;
    }

    Work_a = ((SCE_OBJ_SET_REC*)pData)->Cdir_x;
    Work_b = ((SCE_OBJ_SET_REC*)pData)->Cdir_y;
    Work_d = ((SCE_OBJ_SET_REC*)pData)->Cdir_z;

    pOm->Cdir_x = Work_a;
    pOm->Cdir_y = Work_b;
    pOm->Cdir_z = Work_d;
    Work_a = ((SCE_OBJ_SET_REC*)pData)->Ofs_x;
    Work_b = ((SCE_OBJ_SET_REC*)pData)->Ofs_y;
    Work_d = ((SCE_OBJ_SET_REC*)pData)->Ofs_z;
    pOm->Atd[0].Ofs_x = Work_a;
    pOm->Atd[0].Ofs_y = Work_b;
    pOm->Atd[0].Ofs_z = Work_d;
    Work_a = ((SCE_OBJ_SET_REC*)pData)->At_w;
    Work_b = ((SCE_OBJ_SET_REC*)pData)->Box_h;
    Work_d = ((SCE_OBJ_SET_REC*)pData)->Box_d;
    pOm->Atd[0].At_w = Work_a;
    pOm->Atd[0].At_h = Work_b;
    pOm->Atd[0].At_d = Work_d;
    pOm->Parts.Be_flg = 1;

    Sup_mode = Sup_flg & 0xC0;
    // a switch on the two high bits of the super flag
    switch (Sup_mode)
    {
    case SUPER_WORK_TYPE_IDMATRIX:
        pOm->pSuper = (ULONG*)&GsIDMATRIX;
        break;
    case SUPER_WORK_TYPE_PLAYER:
        pOm->pSuper = (ULONG*)pG->Player.M;
        break;
    case SUPER_WORK_TYPE_ENEMY:
        pOm->pSuper = (ULONG*)pG->pEnemy[Sup_flg & 0x3F]->M;
        break;
    case SUPER_WORK_TYPE_OBJECT:
        pOm->pSuper = (ULONG*)&pG->Ob_model[Sup_flg & 0x3F].Workm;
        break;
    }

    pTmd = pG->pRoom->pOmodel[Om_no].Tmd_adr;
    if (pTmd != (ULONG*)pG->pRoom)
    {
        Om_init(Om_no, pTmd);
    }
    else
    {
        pOm->Be_flg = 0;
    }

    RotMatrix((SVECTOR*)&pOm->Cdir_x, (MATRIX*)pOm->M);
    CompM((MATRIX*)pOm->pSuper, (MATRIX*)pOm->M, &pOm->Workm);

    Work_a = pData[3];
    Work_b = pData[4];
    Work_d = pData[5];

    if (Work_a & 0xC0)
    {
        pCc = &Cc_work.Cc_parts[Cc_work.Ccol_no];
        pCc->Cc_ctr = Work_a;
        pCc->Cc_wait = Work_b;
        pCc->Cc_num = Work_d;
        pCc->Cc_cnt = 0;
        pCc->pOm = pOm;
        Cc_work.Ccol_no++;
    }

    Oma_set_ofs(pOm);

    pSce->Data = pData + 0x26;

    return 1;
}

// Super_set record: SHORT position at +4..+8 and SHORT direction at +10..+14.
typedef struct
{
    UCHAR Dummy[4]; // unused opcode/operand bytes, already consumed by index
    SHORT Pos_x; // new X position
    SHORT Pos_y; // new Y position
    SHORT Pos_z; // new Z position
    SHORT Cdir_x; // new direction X
    SHORT Cdir_y; // new direction Y
    SHORT Cdir_z; // new direction Z
} SCE_SUPER_SET_REC;

ULONG Super_set(SCE_TASK* pSce)
{
    tagGLOBAL* pG = &G; // local alias for the global work area G
    UCHAR Sup_no; // parent part number (bit 7 selects a sub-part)
    MATRIX* pMat; // matrix of the parent
    UINT Sup_val; // parent type (bits 6-7) and parent number (bits 0-5)
    UINT Sup_mode; // parent type from the two high bits of Sup_val
    ENEMY_WORK* pEm; // work area being parented
    UCHAR* pData; // local alias for the opcode record at the script cursor
    LONG Work_a; // scratch for the record fields copied into pEm
    LONG Work_b; // scratch for the record fields copied into pEm
    LONG Work_c; // scratch for the record fields copied into pEm

    pData = pSce->Data;
    pEm = pSce->pWork;
    Sup_val = (UINT)pData[2];
    Sup_no = pData[3];
    Sup_mode = Sup_val & 0xC0;
    switch (Sup_mode)
    {
    case 0x00:
        pEm->pSuper = (ULONG*)&GsIDMATRIX;
        goto work_params;
    case 0x40:
        if ((Sup_no & 0x80) != 0)
        {
            pMat = &pG->Player.pSin_parts_ptr[Sup_no & 0x7F].Workm;
        }
        else
        {
            pMat = (MATRIX*)pG->Player.M;
        }
        break;
    case 0x80:
        // Sup_val - 0x80 is the enemy number (Sup_val & 0x3F)
        if ((Sup_no & 0x80) != 0)
        {
            pEm->pSuper = (ULONG*)&pG->pEnemy[Sup_val - 0x80]->pSin_parts_ptr[Sup_no & 0x7F].Workm;
            goto work_params;
        }
        pMat = (MATRIX*)&pG->pEnemy[Sup_val - 0x80]->M;
        break;
    case 0xC0:
        pMat = &pG->Ob_model[Sup_val - 0xC0].Workm;
        break;
    default:
        goto work_params;
    }
    pEm->pSuper = (ULONG*)pMat;
work_params:
    Work_a = ((SCE_SUPER_SET_REC*)pData)->Pos_x;
    Work_b = ((SCE_SUPER_SET_REC*)pData)->Pos_y;
    Work_c = ((SCE_SUPER_SET_REC*)pData)->Pos_z;
    pEm->Pos_x = Work_a;
    pEm->Pos_y = Work_b;
    pEm->Pos_z = Work_c;
    Work_a = ((SCE_SUPER_SET_REC*)pData)->Cdir_x;
    Work_b = ((SCE_SUPER_SET_REC*)pData)->Cdir_y;
    Work_c = ((SCE_SUPER_SET_REC*)pData)->Cdir_z;
    pEm->Cdir_x = Work_a;
    pEm->Cdir_y = Work_b;
    pEm->Cdir_z = Work_c;
    pSce->Data = pData + 0x10;
    return 1;
}

// Super_on record: SHORT location t[] at +4..+8 and SHORT rotation vx, vy, vz at +10..+14.
typedef struct
{
    UCHAR Dummy[4]; // unused opcode/operand bytes, already consumed by index
    SHORT t[3]; // new local-matrix position
    SHORT vx; // new rotation X
    SHORT vy; // new rotation Y
    SHORT vz; // new rotation Z
} SCE_SUPER_ON_REC;

ULONG Super_on(SCE_TASK* pSce)
{
    UCHAR Sup_no; // parent part number (bit 7 selects a sub-part)
    UINT Sup_val; // parent type (bits 6-7) and parent number (bits 0-5)
    MATRIX* pMat; // matrix of the parent
    ENEMY_WORK* pEm; // work area being placed
    UCHAR* pData; // local alias for the opcode record at the script cursor
    LONG Work_a; // scratch for the record fields
    LONG Work_b; // scratch for the record fields
    LONG Work_c; // scratch for the record fields
    MATRIX Loc_mtx; // local matrix built from the record offset and rotation
    MATRIX World_mtx; // local matrix composed with the parent matrix
    SVECTOR Rot_v; // rotation angles from the record, then the +X unit direction
    SVECTOR Dir_w; // unit direction transformed into world space

    pData = pSce->Data;
    Sup_val = (UINT)pData[2];
    Sup_no = pData[3];
    switch (Sup_val & 0xC0)
    {
    case SUPER_WORK_TYPE_IDMATRIX:
        pMat = &GsIDMATRIX;
        break;
    case SUPER_WORK_TYPE_PLAYER:
        if ((Sup_no & 0x80) != 0)
        {
            pMat = (MATRIX*)&G.Player.pSin_parts_ptr[Sup_no & 0x7F].Workm;
        }
        else
        {
            pMat = (MATRIX*)G.Player.M;
        }
        break;
    case SUPER_WORK_TYPE_ENEMY:
        if ((Sup_no & 0x80) != 0)
        {
            pEm = G.pEnemy[Sup_val - 0x80];
            pMat = (MATRIX*)&pEm->pSin_parts_ptr[Sup_no & 0x7F].Workm;
        }
        else
        {
            pMat = (MATRIX*)&G.pEnemy[Sup_val - 0x80]->M;
        }
        break;
    case 0xC0:
        pMat = &G.Ob_model[Sup_val - 0xC0].Workm;
        break;
    }
    Work_a = ((SCE_SUPER_ON_REC*)pData)->t[0];
    Work_b = ((SCE_SUPER_ON_REC*)pData)->t[1];
    Work_c = ((SCE_SUPER_ON_REC*)pData)->t[2];
    Loc_mtx.t[0] = Work_a;
    Loc_mtx.t[1] = Work_b;
    Loc_mtx.t[2] = Work_c;
    Work_a = ((SCE_SUPER_ON_REC*)pData)->vx;
    Work_b = ((SCE_SUPER_ON_REC*)pData)->vy;
    Work_c = ((SCE_SUPER_ON_REC*)pData)->vz;
    Rot_v.vx = Work_a;
    Rot_v.vy = Work_b;
    Rot_v.vz = Work_c;
    RotMatrix(&Rot_v, (MATRIX*)&Loc_mtx);
    CompM(pMat, &Loc_mtx, &World_mtx);
    pEm = pSce->pWork;
    pEm->Pos_x = World_mtx.t[0];
    pEm->Pos_y = World_mtx.t[1];
    pEm->Pos_z = World_mtx.t[2];
    Rot_v.vx = 1000;
    Rot_v.vy = 0;
    Rot_v.vz = 0;
    ApplyMatrixSV((MATRIX*)&World_mtx, &Rot_v, (SVECTOR*)&Dir_w);
    Bow_3D(&Dir_w, (SVECTOR*)&Rot_v);
    pEm->Cdir_x = Rot_v.vx;
    pEm->Cdir_y = Rot_v.vy;
    pEm->Cdir_z = Rot_v.vz + 0x400;
    pSce->Data = pData + 0x10;
    return 1;
}

// Super_reset record: SHORT Cdir_x at +2 and SHORT Dir_y_s, Dir_z_s at +4, +6.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Cdir_x; // new direction X
    SHORT Dir_y_s; // new direction Y
    SHORT Dir_z_s; // new direction Z
} SCE_SUPER_RESET_REC;

ULONG Super_reset(SCE_TASK* pSce)
{
    LONG Cdir_x;        // Cdir_x read from the record (kept signed; a direct copy loads it unsigned)
    LONG Dir_y_s;       // Cdir_y source, read from the record
    LONG Dir_z_s;       // Cdir_z source, read from the record
    ENEMY_WORK* pEm; // work area being detached from its parent
    UCHAR* pData; // local alias for the opcode record at the script cursor
    LONG Wm_x; // world X position to keep
    LONG Wm_y; // world Y position to keep
    LONG Wm_z; // world Z position to keep

    pEm = pSce->pWork;
    pData = pSce->Data;
    Wm_x = pEm->Workm.t[0];
    Wm_y = pEm->Workm.t[1];
    Wm_z = pEm->Workm.t[2];
    pEm->pSuper = (ULONG*)&GsIDMATRIX;
    pEm->Pos_x = Wm_x;
    pEm->Pos_y = Wm_y;
    pEm->Pos_z = Wm_z;
    Dir_y_s = ((SCE_SUPER_RESET_REC*)pData)->Dir_y_s;
    Dir_z_s = ((SCE_SUPER_RESET_REC*)pData)->Dir_z_s;
    Cdir_x = ((SCE_SUPER_RESET_REC*)pData)->Cdir_x;
    pEm->Cdir_x = Cdir_x;
    pEm->Cdir_y = Dir_y_s;
    pEm->Cdir_z = Dir_z_s;
    pSce->Data = pData + 8;
    return 1;
}

ULONG Work_set(SCE_TASK* pSce)
{
    UCHAR Kind; // work area kind to select
    UCHAR* pData; // local alias for the opcode record at the script cursor
    ENEMY_WORK* pEm; // object-model slot cast as a work area
    INT Idx; // index within the selected kind (signed)

    pData = pSce->Data;
    // The twelve speed fields are cleared as six word stores; each ULONG store below clears two adjacent SHORT fields.
    *(ULONG*)&pSce->Spd_x = 0;
    *(ULONG*)&pSce->Spd_z = 0;
    *(ULONG*)&pSce->Dspd_y = 0;
    *(ULONG*)&pSce->Aspd_x = 0;
    *(ULONG*)&pSce->Aspd_z = 0;
    *(ULONG*)&pSce->Adspd_y = 0;
    Kind = pData[1];
    Idx = (INT)(SCHAR)pData[2];
    pSce->Data = pData + 3;
    switch (Kind)
    {
    case WORK_TYPE_PLAYER:
        pSce->pWork = G.pEnemy[0];
        break;
    case WORK_TYPE_SUB_PLAYER:
        pSce->pWork = G.pEnemy[1];
        break;
    case WORK_TYPE_ENEMY:
        pSce->pWork = G.pEnemy[Idx + 2];
        break;
    case WORK_TYPE_OBJECT:
        pEm = (ENEMY_WORK*)(G.Ob_model + Idx);
        pSce->pWork = pEm;
        break;
    case WORK_TYPE_DOOR:
        pSce->pWork = (ENEMY_WORK*)pDwork[Idx];
        break;
    }
    return 1;
}

// Parts record: SHORT value at +4
typedef struct
{
    UCHAR Dummy[4]; // unused opcode/operand bytes, already consumed by index
    SHORT Parts_v; // value to store in the parts field
} SCE_PARTS_REC;

ULONG Parts_set(SCE_TASK* pSce)
{
    SHORT Parts_v; // value to store
    PARTS_W* pParts; // part being modified
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Parts_v = ((SCE_PARTS_REC*)pData)->Parts_v;
    pParts = pSce->pWork->pSin_parts_ptr + (SCHAR)pData[2];
    switch ((SCHAR)pData[3])
    {
    case PARTS_BE_FLAG0:
        *(SHORT*)&pParts->Be_flg = Parts_v;
        break;
    case PARTS_BE_FLAG1:
        *((SHORT*)&pParts->Be_flg + 1) = Parts_v;
        break;
    case PARTS_POLY_RGB0:
        *(SHORT*)&pParts->Poly_rgb = Parts_v;
        break;
    case PARTS_POLY_RGB1:
        ((CVECTOR*)&pParts->Poly_rgb)->b = (CHAR)Parts_v;
        break;
    case PARTS_CDIR_X:
        pParts->Cdir_x = Parts_v;
        break;
    case PARTS_CDIR_Y:
        pParts->Cdir_y = Parts_v;
        break;
    case PARTS_CDIR_Z:
        pParts->Cdir_z = Parts_v;
        break;
    }
    pSce->Data += 6;
    return 1;
}

// Speed record: USHORT value at +2
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Spd_val; // speed value
} SCE_SPEED_REC;

ULONG Speed_set(SCE_TASK* pSce)
{
    UCHAR Spd_idx; // index of the speed field to set
    USHORT Spd_val; // new speed value
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    Spd_idx = pData[1];
    Spd_val = ((SCE_SPEED_REC*)pData)->Spd_val;
    pSce->Data = pData + 4;
    // Spd_x, Spd_y, Spd_z, Dspd_x ... Adspd_z are consecutive SHORTs in SCE_TASK
    ((SHORT*)&pSce->Spd_x)[Spd_idx] = (SHORT)Spd_val;
    return 1;
}

ULONG Add_speed(SCE_TASK* pSce)
{
    ULONG S0; // X speed, then X rotation speed
    ULONG S1; // Y speed, then Y rotation speed
    ULONG S2; // Z speed, then Z rotation speed
    ENEMY_WORK* pEm; // work area being moved

    pEm = pSce->pWork;
    S0 = pSce->Spd_x;
    S1 = pSce->Spd_y;
    S2 = pSce->Spd_z;
    pEm->Pos_x += S0;
    pEm->Pos_y += S1;
    pEm->Pos_z += S2;
    S0 = pSce->Dspd_x;
    S1 = pSce->Dspd_y;
    S2 = pSce->Dspd_z;
    pEm->Cdir_x += S0;
    pEm->Cdir_y += S1;
    pEm->Cdir_z += S2;
    pSce->Data++;
    return 1;
}

ULONG Add_aspeed(SCE_TASK* pSce)
{
    pSce->Spd_x += pSce->Aspd_x;
    pSce->Spd_y += pSce->Aspd_y;
    pSce->Spd_z += pSce->Aspd_z;
    pSce->Dspd_x += pSce->Adspd_x;
    pSce->Dspd_y += pSce->Adspd_y;
    pSce->Dspd_z += pSce->Adspd_z;
    pSce->Data++;
    return 1;
}

// Pos_set record: SHORT Pos_x at +2, SHORT Pos_y_s and Pos_z_s at +4, +6.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Pos_x; // new X position
    SHORT Pos_y_s; // new Y position
    SHORT Pos_z_s; // new Z position
} SCE_POS_REC;

ULONG Pos_set(SCE_TASK* pSce)
{
    LONG S0; // new X position
    LONG S1; // new Y position
    LONG S2; // new Z position
    UCHAR* pData; // local alias for the opcode record at the script cursor
    ENEMY_WORK* pEm; // work area being moved

    pData = pSce->Data;
    pEm = pSce->pWork;
    S0 = ((SCE_POS_REC*)pData)->Pos_x;
    S1 = ((SCE_POS_REC*)pData)->Pos_y_s;
    S2 = ((SCE_POS_REC*)pData)->Pos_z_s;
    pData += 8;
    pEm->Pos_x = S0;
    pEm->Pos_y = S1;
    pEm->Pos_z = S2;
    pSce->Data = pData;
    return 1;
}

// Dir_set record: SHORT Cdir_x at +2, SHORT Dir_y_s and Dir_z_s at +4, +6.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Cdir_x; // new direction X
    SHORT Dir_y_s; // new direction Y
    SHORT Dir_z_s; // new direction Z
} SCE_DIR_REC;

ULONG Dir_set(SCE_TASK* pSce)
{
    LONG Cdir_x;        // Cdir_x read from the record (kept signed; a direct copy loads it unsigned)
    LONG Dir_y_s;       // Cdir_y source, read from the record
    LONG Dir_z_s;       // Cdir_z source, read from the record
    UCHAR* pData; // local alias for the opcode record at the script cursor
    ENEMY_WORK* pEm; // work area being turned

    pData = pSce->Data;
    pEm = pSce->pWork;
    Dir_y_s = ((SCE_DIR_REC*)pData)->Dir_y_s;
    Dir_z_s = ((SCE_DIR_REC*)pData)->Dir_z_s;
    Cdir_x = ((SCE_DIR_REC*)pData)->Cdir_x;
    pEm->Cdir_x = Cdir_x;
    pEm->Cdir_y = Dir_y_s;
    pEm->Cdir_z = Dir_z_s;
    pSce->Data = pData + 8;
    return 1;
}

// Member_set record: SHORT value at +2
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT D0; // value to store in the member field
} SCE_MEMBER_SET_REC;

ULONG Member_set(SCE_TASK* pSce)
{
    Member_set_branch(pSce->pWork, (UINT)pSce->Data[1], (INT)((SCE_MEMBER_SET_REC*)pSce->Data)->D0);
    pSce->Data += 4;
    return 1;
}

ULONG Member_set2(SCE_TASK* pSce)
{
    Member_set_branch(pSce->pWork, (UINT)pSce->Data[1], (INT)G.SaveData.Sce_work[pSce->Data[2] - 4]);
    pSce->Data += 3;
    return 1;
}

VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG D0)
{
    switch (Member)
    {
    case MEMBER_BE_FLAG0:       *(USHORT*)&pW->Be_flg = D0; break;
    case MEMBER_BE_FLAG1:       *((USHORT*)&pW->Be_flg + 1) = D0; break;
    case MEMBER_ROUTINE0:       pW->Routine_0 = D0; break;
    case MEMBER_ROUTINE1:       pW->Routine_1 = D0; break;
    case MEMBER_ROUTINE2:       pW->Routine_2 = D0; break;
    case MEMBER_ROUTINE3:       pW->Routine_3 = D0; break;
    case MEMBER_ID:             pW->Id = D0; break;
    case MEMBER_TYPE:           pW->Type = D0; break;
    case MEMBER_AT_OBJ_NO:      pW->At_obj_no = D0; break;
    case MEMBER_AT_SCE_NO:      pW->At_sce_no = D0; break;
    case MEMBER_ATTRIBUTE:      pW->Attribute = D0; break;
    case MEMBER_POS_X:          pW->Pos_x = D0; break;
    case MEMBER_POS_Y:          pW->Pos_y = D0; break;
    case MEMBER_POS_Z:          pW->Pos_z = D0; break;
    case MEMBER_CDIR_X:         pW->Cdir_x = D0; break;
    case MEMBER_CDIR_Y:         pW->Cdir_y = D0; break;
    case MEMBER_CDIR_Z:         pW->Cdir_z = D0; break;
    case MEMBER_NFLOOR:         pW->nFloor = D0; break;
    case MEMBER_STATUS_FLAG:    pW->Status_flg = D0; break;
    case MEMBER_GROUND:         pW->Ground = D0; break;
    case MEMBER_DEST_X:         pW->Dest_x = D0; break;
    case MEMBER_DEST_Z:         pW->Dest_z = D0; break;
    case MEMBER_SCE_FLAG:       pW->Sce_flg = D0; break;
    case MEMBER_SCE_FREE0:      pW->Sce_free0 = D0; break;
    case MEMBER_SCE_FREE1:      pW->Sce_free1 = D0; break;
    case MEMBER_SCE_FREE2:      pW->Sce_free2 = D0; break;
    case MEMBER_SCE_FREE3:      pW->Sce_free3 = D0; break;
    case MEMBER_SPD_X_BYTE:     *(UCHAR*)&pW->Spd_x = D0; break;
    case MEMBER_SPD_X:          pW->Spd_x = D0; break;
    case MEMBER_SPD_Y:          pW->Spd_y = D0; break;
    case MEMBER_SPD_Z:          pW->Spd_z = D0; break;
    case MEMBER_HOKAN_FLAG:     pW->Hokan_flg = D0; break;
    case MEMBER_OFS_X:          pW->Atd[0].Ofs_x = D0; break;
    case MEMBER_OFS_Y:          pW->Atd[0].Ofs_y = D0; break;
    case MEMBER_OFS_Z:          pW->Atd[0].Ofs_z = D0; break;
    case MEMBER_AT_W:           pW->Atd[0].At_w = D0; break;
    case MEMBER_AT_H:           pW->Atd[0].At_h = D0; break;
    case MEMBER_AT_D:           pW->Atd[0].At_d = D0; break;
    case MEMBER_PARTS0_POS_Y:   pW->Parts0_pos_y = D0; break;
    case MEMBER_SCA_OLD_X:      pW->Sca_old_x = D0; break;
    case MEMBER_SCA_OLD_Z:      pW->Sca_old_z = D0; break;
    case MEMBER_FREE1:          *(USHORT*)&pW->Free[1] = D0; break;
    case MEMBER_FREE2:          *((USHORT*)&pW->Free[1] + 1) = D0; break;
    case MEMBER_DAMAGE_CNT:     pW->Damage_cnt = D0; break;
    }
}

ULONG Member_copy(SCE_TASK* pSce)
{
    /*
        The SCE record is { opcode, destination, member }. Both operand bytes are read signed; plain
        char is unsigned in this build, so the record pointer is signed char. The destination selects
        Sce_work[Dst_no - 4] directly.
    */
    ULONG Dst_no; // destination Sce_work variable number
    ULONG Mem_no; // member number to read
    SCHAR* pData; // local alias for the opcode record at the script cursor

    pData = (SCHAR*)pSce->Data;
    Dst_no = pData[1];
    Mem_no = pData[2];
    pSce->Data = (UCHAR*)(pData + 3);
    G.SaveData.Sce_work[Dst_no - 4] = (SHORT)Load_member_branch(pSce->pWork, Mem_no);
    return 1;
}

// Member_cmp record: USHORT comparison word at +2 and SHORT value at +4.
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    USHORT Cmp_word; // comparison operator and variable number, packed
    SHORT Cmp_val; // value to compare against
} SCE_MEMBER_CMP_REC;

ULONG Member_cmp(SCE_TASK* pSce)
{
    INT Cmp_word; // packed comparison operator (high byte) and member number (low byte)
    UCHAR* pData; // local alias for the opcode record at the script cursor
    UINT Mem_val; // current value of the member
    ULONG Ret; // result; also the range-check flag for the operator
    INT Cmp_op; // comparison operator
    UINT Cmp_val; // value to compare against

    pData = pSce->Data;
    Cmp_word = ((SCE_MEMBER_CMP_REC*)pData)->Cmp_word;
    Cmp_val = (UINT)((SCE_MEMBER_CMP_REC*)pData)->Cmp_val;
    pSce->Data = pData + 6;
    Mem_val = Load_member_branch(pSce->pWork, Cmp_word & 0xFF);
    // empty volatile asm: scheduling barrier that keeps the copy of the call result ahead of the range test
    __asm__ volatile ("");
    Cmp_op = Cmp_word >> 8;
    Ret = (ULONG)((UINT)Cmp_op < 7);
    if (Ret != 0)
    {
        switch (Cmp_op)
        {
        case CMP_EQ:  return (ULONG)(Mem_val == Cmp_val);
        case CMP_GT:  return (ULONG)((INT)Cmp_val < (INT)Mem_val);
        case CMP_GE:  return ((INT)Mem_val < (INT)Cmp_val) ^ 1;
        case CMP_LT:  return (ULONG)((INT)Mem_val < (INT)Cmp_val);
        case CMP_LE:  return ((INT)Cmp_val < (INT)Mem_val) ^ 1;
        case CMP_NE:  return (ULONG)(Mem_val != Cmp_val);
        case CMP_AND: Ret = (ULONG)((Mem_val & Cmp_val) != 0); break;
        }
    }
    return Ret;
}

LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member)
{
    UINT Ret; // member value; 0 for an unknown member number

    Ret = (UINT)(Member < 0x2C);
    if (Ret != 0)
    {
        switch (Member)
        {
        case MEMBER_BE_FLAG0:       Ret = (UINT)(USHORT)pW->Be_flg; break;
        case MEMBER_BE_FLAG1:       Ret = (UINT)*((USHORT*)&pW->Be_flg + 1); break;
        case MEMBER_ROUTINE0:       Ret = (UINT)pW->Routine_0; break;
        case MEMBER_ROUTINE1:       Ret = (UINT)pW->Routine_1; break;
        case MEMBER_ROUTINE2:       Ret = (UINT)pW->Routine_2; break;
        case MEMBER_ROUTINE3:       Ret = (UINT)pW->Routine_3; break;
        case MEMBER_ID:             Ret = (UINT)pW->Id; break;
        case MEMBER_TYPE:           Ret = (UINT)pW->Type; break;
        case MEMBER_AT_OBJ_NO:      Ret = (UINT)pW->At_obj_no; break;
        case MEMBER_AT_SCE_NO:      Ret = (UINT)pW->At_sce_no; break;
        case MEMBER_ATTRIBUTE:      Ret = pW->Attribute; break;
        case MEMBER_POS_X:          Ret = pW->Pos_x; break;
        case MEMBER_POS_Y:          Ret = pW->Pos_y; break;
        case MEMBER_POS_Z:          Ret = pW->Pos_z; break;
        case MEMBER_CDIR_X:         Ret = (UINT)pW->Cdir_x; break;
        case MEMBER_CDIR_Y:         Ret = (UINT)pW->Cdir_y; break;
        case MEMBER_CDIR_Z:         Ret = (UINT)pW->Cdir_z; break;
        case MEMBER_NFLOOR:         Ret = (UINT)pW->nFloor; break;
        case MEMBER_STATUS_FLAG:    Ret = (UINT)pW->Status_flg; break;
        case MEMBER_GROUND:         Ret = (UINT)pW->Ground; break;
        case MEMBER_DEST_X:         Ret = (UINT)pW->Dest_x; break;
        case MEMBER_DEST_Z:         Ret = (UINT)pW->Dest_z; break;
        case MEMBER_SCE_FLAG:       Ret = (UINT)pW->Sce_flg; break;
        case MEMBER_SCE_FREE0:      Ret = (UINT)pW->Sce_free0; break;
        case MEMBER_SCE_FREE1:      Ret = (UINT)pW->Sce_free1; break;
        case MEMBER_SCE_FREE2:      Ret = (UINT)pW->Sce_free2; break;
        case MEMBER_SCE_FREE3:      Ret = (UINT)pW->Sce_free3; break;
        case MEMBER_SPD_X_BYTE:     Ret = (UINT)(UCHAR)pW->Spd_x; break;
        case MEMBER_SPD_X:          Ret = (UINT)pW->Spd_x; break;
        case MEMBER_SPD_Y:          Ret = (UINT)pW->Spd_y; break;
        case MEMBER_SPD_Z:          Ret = (UINT)pW->Spd_z; break;
        case MEMBER_HOKAN_FLAG:     Ret = (UINT)pW->Hokan_flg; break;
        case MEMBER_OFS_X:          Ret = (UINT)pW->Atd[0].Ofs_x; break;
        case MEMBER_OFS_Y:          Ret = (UINT)pW->Atd[0].Ofs_y; break;
        case MEMBER_OFS_Z:          Ret = (UINT)pW->Atd[0].Ofs_z; break;
        case MEMBER_AT_W:           Ret = (UINT)pW->Atd[0].At_w; break;
        case MEMBER_AT_H:           Ret = (UINT)pW->Atd[0].At_h; break;
        case MEMBER_AT_D:           Ret = (UINT)pW->Atd[0].At_d; break;
        case MEMBER_PARTS0_POS_Y:   Ret = (UINT)pW->Parts0_pos_y; break;
        case MEMBER_SCA_OLD_X:      Ret = (UINT)pW->Sca_old_x; break;
        case MEMBER_SCA_OLD_Z:      Ret = (UINT)pW->Sca_old_z; break;
        case MEMBER_FREE1:          Ret = (UINT)(USHORT)pW->Free[1]; break;
        case MEMBER_FREE2:          Ret = (UINT)*((USHORT*)&pW->Free[1] + 1); break;
        case MEMBER_DAMAGE_CNT:     Ret = (UINT)pW->Damage_cnt; break;
        }
    }
    return Ret;
}

ULONG Member_calc(SCE_TASK* pSce)
{
    LONG Imm; // immediate operand
    USHORT Cmd_word; // packed operation (low byte) and member number (high byte)
    SHORT* Ans; // address of the member being updated

    Cmd_word = ((SCE_CALC_REC*)pSce->Data)->Cmd_word;
    Imm = ((SCE_CALC_REC*)pSce->Data)->Imm;
    Ans = Load_member_addr_branch(pSce->pWork, (UINT)(Cmd_word >> 8));
    Calc_branch(Cmd_word & 0xFF, Ans, (INT)Imm);
    pSce->Data += 6;
    return 1;
}

ULONG Member_calc2(SCE_TASK* pSce)
{
    SHORT* Ans; // address of the member being updated

    Ans = Load_member_addr_branch(pSce->pWork, (UINT)pSce->Data[2]);
    Calc_branch((UINT)pSce->Data[1], Ans, (INT)G.SaveData.Sce_work[pSce->Data[3] - 4]);
    pSce->Data += 4;
    return 1;
}

SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member)
{
    ENEMY_WORK* pAddr; // address of the member; null for an unknown member number

    pAddr = (ENEMY_WORK*)(UINT)(Member < 0x2C);
    if ((ENEMY_WORK*)(UINT)(Member < 0x2C) != (ENEMY_WORK*)0x0)
    {
        switch (Member)
        {
        case MEMBER_BE_FLAG0:       pAddr = pW; break;
        case MEMBER_BE_FLAG1:       pAddr = (ENEMY_WORK*)((USHORT*)&pW->Be_flg + 1); break;
        case MEMBER_ROUTINE0:       pAddr = (ENEMY_WORK*)&pW->Routine_0; break;
        case MEMBER_ROUTINE1:       pAddr = (ENEMY_WORK*)&pW->Routine_1; break;
        case MEMBER_ROUTINE2:       pAddr = (ENEMY_WORK*)&pW->Routine_2; break;
        case MEMBER_ROUTINE3:       pAddr = (ENEMY_WORK*)&pW->Routine_3; break;
        case MEMBER_ID:             pAddr = (ENEMY_WORK*)&pW->Id; break;
        case MEMBER_TYPE:           pAddr = (ENEMY_WORK*)&pW->Type; break;
        case MEMBER_AT_OBJ_NO:      pAddr = (ENEMY_WORK*)&pW->At_obj_no; break;
        case MEMBER_AT_SCE_NO:      pAddr = (ENEMY_WORK*)&pW->At_sce_no; break;
        case MEMBER_ATTRIBUTE:      pAddr = (ENEMY_WORK*)&pW->Attribute; break;
        case MEMBER_POS_X:          pAddr = (ENEMY_WORK*)&pW->Pos_x; break;
        case MEMBER_POS_Y:          pAddr = (ENEMY_WORK*)&pW->Pos_y; break;
        case MEMBER_POS_Z:          pAddr = (ENEMY_WORK*)&pW->Pos_z; break;
        case MEMBER_CDIR_X:         pAddr = (ENEMY_WORK*)&pW->Cdir_x; break;
        case MEMBER_CDIR_Y:         pAddr = (ENEMY_WORK*)&pW->Cdir_y; break;
        case MEMBER_CDIR_Z:         pAddr = (ENEMY_WORK*)&pW->Cdir_z; break;
        case MEMBER_NFLOOR:         pAddr = (ENEMY_WORK*)&pW->nFloor; break;
        case MEMBER_STATUS_FLAG:    pAddr = (ENEMY_WORK*)&pW->Status_flg; break;
        case MEMBER_GROUND:         pAddr = (ENEMY_WORK*)&pW->Ground; break;
        case MEMBER_DEST_X:         pAddr = (ENEMY_WORK*)&pW->Dest_x; break;
        case MEMBER_DEST_Z:         pAddr = (ENEMY_WORK*)&pW->Dest_z; break;
        case MEMBER_SCE_FLAG:       pAddr = (ENEMY_WORK*)&pW->Sce_flg; break;
        case MEMBER_SCE_FREE0:      pAddr = (ENEMY_WORK*)&pW->Sce_free0; break;
        case MEMBER_SCE_FREE1:      pAddr = (ENEMY_WORK*)&pW->Sce_free1; break;
        case MEMBER_SCE_FREE2:      pAddr = (ENEMY_WORK*)&pW->Sce_free2; break;
        case MEMBER_SCE_FREE3:      pAddr = (ENEMY_WORK*)&pW->Sce_free3; break;
        case MEMBER_SPD_X_BYTE:
        case MEMBER_SPD_X:
        default:                    pAddr = (ENEMY_WORK*)&pW->Spd_x; break;
        case MEMBER_SPD_Y:          pAddr = (ENEMY_WORK*)&pW->Spd_y; break;
        case MEMBER_SPD_Z:          pAddr = (ENEMY_WORK*)&pW->Spd_z; break;
        case MEMBER_HOKAN_FLAG:     pAddr = (ENEMY_WORK*)&pW->Hokan_flg; break;
        case MEMBER_OFS_X:          pAddr = (ENEMY_WORK*)&pW->Atd[0].Ofs_x; break;
        case MEMBER_OFS_Y:          pAddr = (ENEMY_WORK*)&pW->Atd[0].Ofs_y; break;
        case MEMBER_OFS_Z:          pAddr = (ENEMY_WORK*)&pW->Atd[0].Ofs_z; break;
        case MEMBER_AT_W:           pAddr = (ENEMY_WORK*)&pW->Atd[0].At_w; break;
        case MEMBER_AT_H:           pAddr = (ENEMY_WORK*)&pW->Atd[0].At_h; break;
        case MEMBER_AT_D:           pAddr = (ENEMY_WORK*)&pW->Atd[0].At_d; break;
        case MEMBER_PARTS0_POS_Y:   pAddr = (ENEMY_WORK*)&pW->Parts0_pos_y; break;
        case MEMBER_SCA_OLD_X:      pAddr = (ENEMY_WORK*)&pW->Sca_old_x; break;
        case MEMBER_SCA_OLD_Z:      pAddr = (ENEMY_WORK*)&pW->Sca_old_z; break;
        case MEMBER_FREE1:          pAddr = (ENEMY_WORK*)&pW->Free[1]; break;
        case MEMBER_FREE2:          pAddr = (ENEMY_WORK*)((USHORT*)&pW->Free[1] + 1); break;
        case MEMBER_DAMAGE_CNT:     pAddr = (ENEMY_WORK*)&pW->Damage_cnt; break;
        }
    }
    return (SHORT*)pAddr;
}

// Dir_ck record: SHORT Vec_x at +2, SHORT Vec_z at +4 and SHORT Add_dir at +6
typedef struct
{
    UCHAR Dummy[2]; // unused opcode/operand bytes, already consumed by index
    SHORT Vec_x; // facing vector X
    SHORT Vec_z; // facing vector Z
    SHORT Add_dir; // angular tolerance
} SCE_DIR_CK_REC;

ULONG Dir_ck(SCE_TASK* pSce)
{
    LONG Ret; // result of the facing check (0 means not facing)
    UCHAR* pData; // local alias for the opcode record at the script cursor

    pData = pSce->Data;
    pSce->Data = pData + 8;
    Ret = Goto00_ck(pSce->pWork, (INT)((SCE_DIR_CK_REC*)pData)->Vec_x, (INT)((SCE_DIR_CK_REC*)pData)->Vec_z, ((SCE_DIR_CK_REC*)pData)->Add_dir);
    return (UINT)(Ret == 0);
}
