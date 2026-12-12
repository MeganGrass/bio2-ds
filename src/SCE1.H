/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE1.H
 */

#ifndef SCE1_H
#define SCE1_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "SCE0.H"

extern ULONG* Flg_addr[];

/*
    skips a breakpoint opcode

    pSce   script task, Data at the opcode record
 */
ULONG Break_point(SCE_TASK* pSce);

/*
    skips a no-op opcode

    pSce   script task, Data at the opcode record
 */
ULONG Nop(SCE_TASK* pSce);

/*
    ends the current Gosub level and resumes its caller; at the top level (Sub_ctr 0) idles the task

    pSce      script task, Data at the opcode record
    returns   SCE_RET_NEXT after a Gosub level, SCE_RET_YIELD at the top level
 */
ULONG Evt_end(SCE_TASK* pSce);

/*
    skips the opcode and ends the task's turn for this frame

    pSce      script task, Data at the opcode record
    returns   SCE_RET_YIELD
 */
ULONG Evt_next(SCE_TASK* pSce);

/*
    restarts the task at event byte 3 of the record (Event_init); Data is not advanced

    pSce   script task, Data at the opcode record
 */
ULONG Evt_chain(SCE_TASK* pSce);

/*
    starts event Evt_no on task slot Task_level (Event_exec)

    pSce   script task, Data at the opcode record
 */
ULONG Evt_exec(SCE_TASK* pSce);

/*
    idles the script task whose slot is record byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Evt_kill(SCE_TASK* pSce);

/*
    opens an if block: pushes the jump target (record end + Ofs) taken when the condition opcode that
    follows returns FALSE

    pSce   script task, Data at the opcode record
 */
ULONG Ifel_ck(SCE_TASK* pSce);

/*
    reached at the end of a taken if branch: pops the block and jumps by Ofs, counted from this
    opcode, past the else branch

    pSce   script task, Data at the opcode record
 */
ULONG Else_ck(SCE_TASK* pSce);

/*
    closes an if block, popping its jump target

    pSce   script task, Data at the opcode record
 */
ULONG Endif(SCE_TASK* pSce);

/*
    pushes a timed-sleep level holding the record's frame count and advances one byte, to the
    Sleeping opcode

    pSce   script task, Data at the opcode record
 */
ULONG Sleep(SCE_TASK* pSce);

/*
    counts down the sleep level; at zero pops it and steps over this 3-byte record

    pSce      script task, Data at the opcode record
    returns   SCE_RET_YIELD, on the last count too
 */
ULONG Sleeping(SCE_TASK* pSce);

/*
    pushes a wait level and continues at the Wsleeping opcode that follows

    pSce   script task, Data at the opcode record
 */
ULONG Wsleep(SCE_TASK* pSce);

/*
    once STAT_VOICE_OVER and MESS_ON are both clear, advances past this opcode and pops the Wsleep level

    pSce      script task, Data at the opcode record
    returns   SCE_RET_YIELD
 */
ULONG Wsleeping(SCE_TASK* pSce);

/*
    opens a counted loop: a zero count skips the body, otherwise a loop level records the count,
    body start and break target

    pSce   script task, Data at the opcode record
 */
ULONG For(SCE_TASK* pSce);

/*
    as For, but the count is the save-data halfword numbered, from F_atari, by record byte 5

    pSce   script task, Data at the opcode record
 */
ULONG For2(SCE_TASK* pSce);

/*
    closes a For body: counts the loop level down and, while it is not zero, returns to the loop start;
    otherwise steps past this 2-byte opcode and pops the level

    pSce   script task, Data at the opcode record
 */
ULONG Next(SCE_TASK* pSce);

/*
    opens a while loop: evaluates the condition at once, then enters the body or jumps to the break
    target and pops the level

    pSce   script task, Data at the opcode record
 */
ULONG While(SCE_TASK* pSce);

/*
    closes a While body: returns to the While opcode and pops the level, which While pushes again

    pSce   script task, Data at the opcode record
 */
ULONG Ewhile(SCE_TASK* pSce);

/*
    opens a do-while loop, recording the loop start and break target without testing a condition

    pSce   script task, Data at the opcode record
 */
ULONG Do(SCE_TASK* pSce);

/*
    closes a Do body: evaluates the condition, then returns to the loop start or pops the level

    pSce   script task, Data at the opcode record
 */
ULONG Edwhile(SCE_TASK* pSce);

/*
    runs the condition opcodes in the Ofs bytes from pData, ORing (operator nonzero) or ANDing
    each later result into the first

    pSce      script task, Data at the opcode record
    pData     first condition opcode
    Ofs       length in bytes of the condition opcodes
    returns   combined condition result, nonzero when true
 */
ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs);

/*
    opens a switch block on the save-data halfword numbered, from F_atari, by record byte 1; continues
    in the body of the matching Case or of Default, or after Eswitch when neither exists

    pSce   script task, Data at the opcode record
 */
ULONG Switch(SCE_TASK* pSce);

/*
    skips a case label record

    pSce   script task, Data at the opcode record
 */
ULONG Case(SCE_TASK* pSce);

/*
    skips a default label record

    pSce   script task, Data at the opcode record
 */
ULONG Default(SCE_TASK* pSce);

/*
    closes a switch block, popping its loop level

    pSce   script task, Data at the opcode record
 */
ULONG Eswitch(SCE_TASK* pSce);

/*
    jumps by the record's offset and sets the if and loop depths from the record; the if depth byte
    is read unsigned, so 0xFF places pS_SP at stack index 256

    pSce   script task, Data at the opcode record
 */
ULONG Goto(SCE_TASK* pSce);

/*
    calls script event record byte 1: saves the return address, goes one Sub_ctr level deeper with
    no open blocks and jumps to the event

    pSce   script task, Data at the opcode record
 */
ULONG Gosub(SCE_TASK* pSce);

/*
    returns from a Gosub: drops one Sub_ctr level and resumes at its saved return address

    pSce   script task, Data at the opcode record
 */
ULONG Return(SCE_TASK* pSce);

/*
    leaves the innermost loop or switch: jumps to its break target, restores the saved if depth and
    pops the loop level; pS_SP is not moved

    pSce   script task, Data at the opcode record
 */
ULONG Break(SCE_TASK* pSce);

/*
    writes a save-data halfword (Sce_work number, record byte 1) into the script bytes after this
    record, at offset byte 2: as a halfword when byte 3 is nonzero, else as its low byte

    pSce   script task, Data at the opcode record
 */
ULONG Work_copy(SCE_TASK* pSce);

/*
    calls Replace_rdt, which drops the room's RBJ entries marked in Rbj_set_flg, and sets Sce.Rbj_reset_flg

    pSce   script task, Data at the opcode record
 */
ULONG Rbj_reset(SCE_TASK* pSce);

/*
    condition: tests a bit of the flag array Flg_addr[record byte 1]; Bit_OnOff holds the bit number in its
    low byte; when its high byte is 0 the result is inverted

    pSce      script task, Data at the opcode record
    returns   TRUE when the tested state holds, else FALSE
 */
ULONG Ck(SCE_TASK* pSce);

/*
    clears (byte 3 = 0), sets (1) or toggles (7) bit byte 2 of the flag array Flg_addr[byte 1]

    pSce   script task, Data at the opcode record
 */
ULONG Set(SCE_TASK* pSce);

/*
    condition: compares a save-data word (Sce_work number, low byte of Flag_Operator) with Num using the
    operator in the high byte; AND tests for a shared set bit. an unknown operator has no return statement

    pSce      script task, Data at the opcode record
    returns   TRUE when the comparison holds, else FALSE
 */
ULONG Cmp(SCE_TASK* pSce);

/*
    stores Num into the save-data word numbered by record byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Save(SCE_TASK* pSce);

/*
    copies the save-data word numbered by byte 2 to the one numbered by byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Copy(SCE_TASK* pSce);

/*
    applies operation CALC_* (low byte of Operator_Flag) with operand Num to the save-data word
    numbered by its high byte

    pSce   script task, Data at the opcode record
 */
ULONG Calc(SCE_TASK* pSce);

/*
    applies operation CALC_* (byte 1) to the save-data word numbered by byte 2, with the word numbered by
    byte 3 as the operand

    pSce   script task, Data at the opcode record
 */
ULONG Calc2(SCE_TASK* pSce);

/*
    applies one operation to *Ans; shared by Calc, Calc2, Member_calc and Member_calc2. an unknown
    operation changes nothing

    Exp   operation, CALC_*
    Ans   value to update
    Num   operand (unused by CALC_NOT)
 */
VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num);

/*
    generates a new script random number (Sce_rnd_set)

    pSce   script task, Data at the opcode record
 */
ULONG Sce_rnd(SCE_TASK* pSce);

/*
    changes to camera cut byte 1 (bits 0-6) and locks the camera; bit 7 sets Bg_chg_flg to BG_CHG_NONE afterwards

    pSce   script task, Data at the opcode record
 */
ULONG Cut_chg(SCE_TASK* pSce);

/*
    restores the previous camera cut and unlocks the camera

    pSce   script task, Data at the opcode record
 */
ULONG Cut_old(SCE_TASK* pSce);

/*
    switches to a camera cut, saving the previous one in Sce.Cut_old and setting Bg_chg_flg to BG_CHG_NEW_CUT

    Cut_no   camera cut number
 */
VOID Cut_chg_main(ULONG Cut_no);

/*
    turns automatic camera-cut switching on (byte 1 = 1, clears STAT_CAM_LOCK) or off (sets it)

    pSce   script task, Data at the opcode record
 */
ULONG Cut_auto(SCE_TASK* pSce);

/*
    swaps camera cut numbers byte 1 and byte 2 in the Fcut and Tcut fields of the room's cut table,
    then changes to the second if the entry at G.Cccut_next starts from the first

    pSce   script task, Data at the opcode record
 */
ULONG Cut_replace(SCE_TASK* pSce);

/*
    sets Be_flg (byte 3) of the cut table entry byte 2 entries after the first one whose Fcut is byte 1;
    the search has no end check

    pSce   script task, Data at the opcode record
 */
ULONG Cut_be_set(SCE_TASK* pSce);

/*
    displays room message byte 2 with attribute byte 3 and ORs Stop_data, as the high half, into G.Stop_flg

    pSce   script task, Data at the opcode record
 */
ULONG Message_on(SCE_TASK* pSce);

/*
    registers the AOT entry of slot byte 1, whose data starts at record byte 2; counts a new slot in G.nSce_aot

    pSce   script task, Data at the opcode record
 */
ULONG Aot_set(SCE_TASK* pSce);

/*
    as Aot_set, with SAT_POINT4 set in the entry's type

    pSce   script task, Data at the opcode record
 */
ULONG Aot_set_4p(SCE_TASK* pSce);

/*
    as Aot_set, for a door record

    pSce   script task, Data at the opcode record
 */
ULONG Door_aot_set(SCE_TASK* pSce);

/*
    as Door_aot_set, with SAT_POINT4 set in the entry's type

    pSce   script task, Data at the opcode record
 */
ULONG Door_aot_set_4p(SCE_TASK* pSce);

/*
    as Aot_set for an item. when its Item_flg taken flag is set, the AOT becomes SCE_NOTHING and the item's
    object model (slot Om_no, when below 32) gets Be_flg OM_SLOT_FREED and Free0 0; otherwise the Action byte
    is stored in the model's Free0, which frees the model the same way when ITEM_ACTION_BE_FLG is set

    pSce   script task, Data at the opcode record
 */
ULONG Item_aot_set(SCE_TASK* pSce);

/*
    as Item_aot_set, but while the room's Map_flg bit is clear it first rolls: with the record's percent
    chance it sets the item's bit in Ex_item_flg or Ex_item_flg2 (by stage), otherwise it sets the taken flag

    pSce   script task, Data at the opcode record
 */
ULONG Item_aot_set2(SCE_TASK* pSce);

/*
    as Item_aot_set, with SAT_POINT4 set in the entry's type

    pSce   script task, Data at the opcode record
 */
ULONG Item_aot_set_4p(SCE_TASK* pSce);

/*
    rewrites AOT entry byte 1: its Id, its type (keeping SAT_POINT4) and the first three halfwords of its
    data part

    pSce   script task, Data at the opcode record
 */
ULONG Aot_reset(SCE_TASK* pSce);

/*
    calls the handler of the entry's Id (Sce_at_jump_tbl) with its data part; sets pCAot

    pSce   script task, Data at the opcode record
 */
ULONG Aot_on(SCE_TASK* pSce);

/*
    initialises object-model slot byte 1: id, floor, type, attribute, position, direction, collision box,
    parent matrix, model and optional colour-change record. a slot whose Be_flg is already nonzero gets
    Be_flg 0 instead of the record's value with OM_ENABLED

    pSce   script task, Data at the opcode record
 */
ULONG Obj_model_set(SCE_TASK* pSce);

/*
    parents the task's work to the identity matrix, the player, an enemy or an object model (or one of
    their parts), then sets its position and direction from the record. the enemy number indexes
    G.pEnemy directly

    pSce   script task, Data at the opcode record
 */
ULONG Super_set(SCE_TASK* pSce);

/*
    places the task's work in world space at the record's position and rotation relative to a parent
    chosen as in Super_set (object models have no parts); pSuper is not changed

    pSce   script task, Data at the opcode record
 */
ULONG Super_on(SCE_TASK* pSce);

/*
    detaches the task's work from its parent, keeping its world position, and sets a new direction

    pSce   script task, Data at the opcode record
 */
ULONG Super_reset(SCE_TASK* pSce);

/*
    selects the work this task controls (player, sub-player, enemy, object model or door) and clears
    the task's speed fields

    pSce   script task, Data at the opcode record
 */
ULONG Work_set(SCE_TASK* pSce);

/*
    sets one field of a part of the task's work: half of Be_flg, color bytes of Poly_rgb or a rotation
    angle

    pSce   script task, Data at the opcode record
 */
ULONG Parts_set(SCE_TASK* pSce);

/*
    sets one of the task's speed or acceleration fields (Spd_x .. Adspd_z) to Num

    pSce   script task, Data at the opcode record
 */
ULONG Speed_set(SCE_TASK* pSce);

/*
    adds the task's Spd fields to its work's position and the Dspd fields to its direction

    pSce   script task, Data at the opcode record
 */
ULONG Add_speed(SCE_TASK* pSce);

/*
    adds the Aspd fields to the Spd fields and the Adspd fields to the Dspd fields

    pSce   script task, Data at the opcode record
 */
ULONG Add_aspeed(SCE_TASK* pSce);

/*
    sets the controlled work's position

    pSce   script task, Data at the opcode record
 */
ULONG Pos_set(SCE_TASK* pSce);

/*
    sets the controlled work's direction

    pSce   script task, Data at the opcode record
 */
ULONG Dir_set(SCE_TASK* pSce);

/*
    sets one member field of the controlled work to the immediate Num

    pSce   script task, Data at the opcode record
 */
ULONG Member_set(SCE_TASK* pSce);

/*
    sets one member field of the controlled work from the save-data word numbered by record byte 2

    pSce   script task, Data at the opcode record
 */
ULONG Member_set2(SCE_TASK* pSce);

/*
    writes D0, truncated to the field's width, into a member of a work; an unknown member does nothing

    pW       work to change
    Member   member number, MEMBER_* (sce\SCE_WORK.H)
    D0       value to write
 */
VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG D0);

/*
    copies one member field of the controlled work (byte 2) into the save-data word numbered by byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Member_copy(SCE_TASK* pSce);

/*
    condition: compares one member field of the controlled work with Num using the operator in the
    high byte of Member_Operator; AND tests for a shared set bit

    pSce      script task, Data at the opcode record
    returns   TRUE when the comparison holds; FALSE otherwise, also for an unknown operator
 */
ULONG Member_cmp(SCE_TASK* pSce);

/*
    reads a member of a work

    pW        work to read
    Member    member number, MEMBER_* (sce\SCE_WORK.H)
    returns   the member's value, 0 for an unknown number
 */
LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member);

/*
    applies operation CALC_* with operand Num to one member field of the controlled work

    pSce   script task, Data at the opcode record
 */
ULONG Member_calc(SCE_TASK* pSce);

/*
    applies operation CALC_* to one member field, with a save-data word as the operand

    pSce   script task, Data at the opcode record
 */
ULONG Member_calc2(SCE_TASK* pSce);

/*
    finds a member of a work; Member_calc writes a halfword there whatever the field's width

    pW        work to look in
    Member    member number, MEMBER_* (sce\SCE_WORK.H)
    returns   address of the member, null for an unknown number
 */
SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member);

/*
    condition: tests whether the controlled work faces the point (Vec_x, Vec_z) within Add_dir of the record

    pSce      script task, Data at the opcode record
    returns   TRUE when Goto00_ck reports 0, else FALSE
 */
ULONG Dir_ck(SCE_TASK* pSce);

#endif      // SCE1_H
