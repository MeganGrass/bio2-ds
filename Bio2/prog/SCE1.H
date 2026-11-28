/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE1.H
 */

#ifndef SCE1_H
#define SCE1_H

#include "DEF\TYPES.H"

struct tagSCE_AOT
{
    UCHAR Id;       // handler number SCE_* (index into Sce_at_jump_tbl); SCE_NOTHING marks it inert
    UCHAR Type;     // trigger attribute bits: who triggers it, SCE_MANUAL, SCE_FRONT, SCE_UNDER, SCE_POINT4
    UCHAR nFloor;   // floor number the trigger is active on; bit 7 set = any floor
    UCHAR Super;    // bit 7: X/Z are relative to a work; bit 6: enemy (else object model); bits 0-5: its number
    SHORT X;        // trigger box corner X (with SCE_POINT4, the four X/Z points start here)
    SHORT Z;        // trigger box corner Z
    USHORT W;       // trigger box width
    USHORT D;       // trigger box depth
    USHORT Data[0]; // +0x0C: AOT data, zero-length array
};

// Flg_addr: pointer table (4-byte entries), defined in SCE1.C
extern ULONG* Flg_addr[];

VOID Replace_rdt(VOID);                            // ROOM.C
INT Stage_room_to_mapno(INT Stage_no, INT Room_no); // SCE0.C

/* Event script opcode handlers of Sce_jmp_tbl in SCE1.C, plus their helpers. Groups: control flow (if/else,
    loops, switch, goto/gosub/return), variables (set, calc, compare, copy), cuts and messages, action
    object (AOT) setup, work speed and position, and member access. A handler returns 1 to continue,
    2 to yield; the condition opcodes return the test result, where 0 makes the scheduler take the
    innermost if block's jump target. */

/*
    breakpoint opcode: advances past it and continues.
*/
ULONG Break_point(SCE_TASK* pSce);

/*
    no-op opcode: advances past it and continues.
*/
ULONG Nop(SCE_TASK* pSce);

/*
    ends the current subroutine level and resumes the caller, or stops the task if already at the top level.
*/
ULONG Evt_end(SCE_TASK* pSce);

/*
    advances past the opcode and yields for one frame.
*/
ULONG Evt_next(SCE_TASK* pSce);

/*
    starts another event on the task's own level.
*/
ULONG Evt_chain(SCE_TASK* pSce);

/*
    starts an event on another task level.
*/
ULONG Evt_exec(SCE_TASK* pSce);

/*
    stops another task level.
*/
ULONG Evt_kill(SCE_TASK* pSce);

/*
    opens an if block: pushes the jump target (record end + offset) taken if a following
    condition opcode returns 0, and continues with that condition.
*/
ULONG Ifel_ck(SCE_TASK* pSce);

/*
    reached at the end of a taken if branch: pops the block and jumps by the record's offset,
    counted from this opcode, past the else branch.
*/
ULONG Else_ck(SCE_TASK* pSce);

/*
    closes an if block, popping its jump target.
*/
ULONG Endif(SCE_TASK* pSce);

/*
    pushes a timed-sleep level, stores the record's count in its Lcnt slot and advances one
    byte, to the Sleeping opcode.
*/
ULONG Sleep(SCE_TASK* pSce);

/*
    counts down the current timed-sleep level, yielding each call; at zero it pops the level
    and steps over its 3 bytes.
*/
ULONG Sleeping(SCE_TASK* pSce);

/*
    pushes a wait level and continues at the following Wsleeping opcode.
*/
ULONG Wsleep(SCE_TASK* pSce);

/*
    yields each call; once no XA voice is streaming and Mess_flg bit 0x80 is clear, also
    advances past this opcode and pops the Wsleep level.
*/
ULONG Wsleeping(SCE_TASK* pSce);

/*
    opens a counted loop: a zero count skips the body, otherwise a new loop level records the
    count, body start and break target.
*/
ULONG For(SCE_TASK* pSce);

/*
    as For, but the count is the save-data halfword whose number, counted from F_atari, is at
    record byte 5.
*/
ULONG For2(SCE_TASK* pSce);

/*
    closes a For loop body: decrements the innermost loop's pass count, Lcnt[Sub][Loop]; while it is
    not zero, Data returns to the saved loop start, otherwise Data steps past this 2-byte opcode and
    the loop level is popped.
*/
ULONG Next(SCE_TASK* pSce);

/*
    opens a while loop: evaluates the condition immediately and either enters the body or jumps to the break target.
*/
ULONG While(SCE_TASK* pSce);

/*
    closes a While loop body: returns to the While opcode and pops the level, which While
    pushes again.
*/
ULONG Ewhile(SCE_TASK* pSce);

/*
    opens a do-while loop, recording the loop start and break target without testing a condition yet.
*/
ULONG Do(SCE_TASK* pSce);

/*
    closes a Do loop: evaluates the condition and either returns to the loop start or pops the loop level.
*/
ULONG Edwhile(SCE_TASK* pSce);

/*
    runs the condition opcodes in the Ofs bytes from pData, ORing (operator nonzero) or ANDing
    each later result into the first, and returns the result.
*/
ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs);

/*
    opens a switch block on a save-data halfword and continues in the body of the matching Case
    or of Default; on reaching Eswitch it pops the block and continues after it.
*/
ULONG Switch(SCE_TASK* pSce);

/*
    a matched case label; advances past its record.
*/
ULONG Case(SCE_TASK* pSce);

/*
    the default case label; advances past its record.
*/
ULONG Default(SCE_TASK* pSce);

/*
    closes a switch block.
*/
ULONG Eswitch(SCE_TASK* pSce);

/*
    jumps by the record's offset and sets the if and loop depths to the values in the record.
    the if depth byte is read unsigned, so 0xFF places pS_SP at stack index 256.
*/
ULONG Goto(SCE_TASK* pSce);

/*
    calls script event record[1] as a subroutine: saves the return address, goes one Sub_ctr
    level deeper with no open blocks and jumps to the event.
*/
ULONG Gosub(SCE_TASK* pSce);

/*
    returns from a Gosub call to the saved return address.
*/
ULONG Return(SCE_TASK* pSce);

/*
    leaves the innermost loop or switch: jumps to its break target and restores the saved if
    depth. pS_SP is not moved.
*/
ULONG Break(SCE_TASK* pSce);

/*
    writes a save-data halfword into the script bytes after this record, as a byte or a
    halfword.
*/
ULONG Work_copy(SCE_TASK* pSce);

/*
    calls Replace_rdt, which compacts the room's RBJ entries according to Rbj_set_flg, and sets
    Sce.Rbj_reset_flg.
*/
ULONG Rbj_reset(SCE_TASK* pSce);

/*
    returns whether a bit of a flag array listed in Flg_addr is set, or clear when the
    selector's high byte is 0.
*/
ULONG Ck(SCE_TASK* pSce);

/*
    clears, sets or toggles a bit of a flag array listed in Flg_addr.
*/
ULONG Set(SCE_TASK* pSce);

/*
    compares a save-data word against an immediate value and returns the result. there is no
    default return for an unknown operator.
*/
ULONG Cmp(SCE_TASK* pSce);

/*
    stores an immediate value into a save-data word.
*/
ULONG Save(SCE_TASK* pSce);

/*
    copies one save-data word to another.
*/
ULONG Copy(SCE_TASK* pSce);

/*
    applies an immediate arithmetic/logic operation to a save-data word.
*/
ULONG Calc(SCE_TASK* pSce);

/*
    applies an arithmetic/logic operation to a save-data word, using another save-data word as the operand.
*/
ULONG Calc2(SCE_TASK* pSce);

/*
    applies one arithmetic/logic operation to *Ans; shared by Calc/Calc2/Member_calc/Member_calc2.
*/
VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num);

/*
    generates a new script random number (Sce_rnd_set).
*/
ULONG Sce_rnd(SCE_TASK* pSce);

/*
    changes the camera cut and leaves the camera locked; bit 7 of the cut operand clears
    Bg_chg_flg afterwards.
*/
ULONG Cut_chg(SCE_TASK* pSce);

/*
    restores the previous camera cut and unlocks the camera.
*/
ULONG Cut_old(SCE_TASK* pSce);

/*
    switches to a new camera cut, remembering the previous one.
*/
VOID Cut_chg_main(ULONG Cut_no);

/*
    turns automatic camera-cut switching on or off.
*/
ULONG Cut_auto(SCE_TASK* pSce);

/*
    swaps two camera cut numbers in the from and to fields of the room's cut table, then
    changes to the second if the entry at G.Cccut_next starts from the first.
*/
ULONG Cut_replace(SCE_TASK* pSce);

/*
    sets Be_flg of the cut table entry a given number of entries after the first one with the
    given from-cut. the search has no end check.
*/
ULONG Cut_be_set(SCE_TASK* pSce);

/*
    displays a room message and ORs the record's value (as the high half) into G.Stop_flg.
*/
ULONG Message_on(SCE_TASK* pSce);

/*
    registers an action-object-trigger (AOT) entry.
*/
ULONG Aot_set(SCE_TASK* pSce);

/*
    registers an AOT entry with the four-point variant flag set.
*/
ULONG Aot_set_4p(SCE_TASK* pSce);

/*
    registers a door's AOT entry.
*/
ULONG Door_aot_set(SCE_TASK* pSce);

/*
    registers a door's AOT entry with the four-point variant flag set.
*/
ULONG Door_aot_set_4p(SCE_TASK* pSce);

/*
    registers an item's AOT entry. if its taken flag is set, makes the AOT SCE_NOTHING and
    gives the item's object model Be_flg 0x80000000 and Free0 0; otherwise stores the action
    byte in the model's Free0, hiding the model the same way when ITEM_ACTION_BE_FLG is set.
*/
ULONG Item_aot_set(SCE_TASK* pSce);

/*
    as Item_aot_set, but while the room's Map_flg bit is clear it first rolls: with the
    record's percent chance it sets the item's bit in ExData0/ExData1 (by stage), otherwise
    it sets the taken flag.
*/
ULONG Item_aot_set2(SCE_TASK* pSce);

/*
    registers an item's AOT entry with the four-point variant flag set.
*/
ULONG Item_aot_set_4p(SCE_TASK* pSce);

/*
    rewrites an existing AOT entry's id, type (keeping SCE_POINT4) and the first three
    halfwords of its data part.
*/
ULONG Aot_reset(SCE_TASK* pSce);

/*
    calls the handler for an existing entry's Id (Sce_at_jump_tbl) with its data part.
*/
ULONG Aot_on(SCE_TASK* pSce);

/*
    initialises an object-model slot: id, floor, type, attribute, position, direction,
    collision box, parent matrix, model and optional colour-change record. a slot whose Be_flg
    is already nonzero gets Be_flg 0 instead of the record's value with OM_ENABLED.
*/
ULONG Obj_model_set(SCE_TASK* pSce);

/*
    parents the task's work to the identity matrix, the player, an enemy or an object model (or
    one of their parts), then sets its position and direction from the record. the enemy number
    indexes G.pEnemy directly.
*/
ULONG Super_set(SCE_TASK* pSce);

/*
    places the task's work in world space at the record's position and rotation relative to a
    parent chosen as in Super_set (object models have no parts); pSuper is not changed.
*/
ULONG Super_on(SCE_TASK* pSce);

/*
    detaches the task's work from its parent, keeping its current world position, and applies a
    new direction.
*/
ULONG Super_reset(SCE_TASK* pSce);

/*
    selects which work this task controls (player, sub-player, enemy, object or door) and
    clears the task's speed fields.
*/
ULONG Work_set(SCE_TASK* pSce);

/*
    sets one field of a part of the task's work: half of Be_flg, color bytes of Poly_rgb, or a
    rotation angle.
*/
ULONG Parts_set(SCE_TASK* pSce);

/*
    sets one of the task's speed/acceleration fields.
*/
ULONG Speed_set(SCE_TASK* pSce);

/*
    adds the task's Spd fields to its work's position and the Dspd fields to its direction.
*/
ULONG Add_speed(SCE_TASK* pSce);

/*
    adds the Aspd fields to the Spd fields and the Adspd fields to the Dspd fields.
*/
ULONG Add_aspeed(SCE_TASK* pSce);

/*
    sets the controlled work structure's position.
*/
ULONG Pos_set(SCE_TASK* pSce);

/*
    sets the controlled work structure's direction.
*/
ULONG Dir_set(SCE_TASK* pSce);

/*
    sets one member field of the controlled work structure to an immediate value.
*/
ULONG Member_set(SCE_TASK* pSce);

/*
    sets one member field of the controlled work structure from a save-data word.
*/
ULONG Member_set2(SCE_TASK* pSce);

/*
    writes D0, truncated to the field's width, into the member numbered MEMBER_* of a work
    structure; an unknown number does nothing.
*/
VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG D0);

/*
    copies one member field of the controlled work structure into a save-data word.
    the record is { opcode, destination, member }; the destination selects
    G.SaveData.Sce_work[destination - 4] directly.
*/
ULONG Member_copy(SCE_TASK* pSce);

/*
    compares one member field of the controlled work structure against an immediate value and
    returns the result (0 for an unknown operator).
*/
ULONG Member_cmp(SCE_TASK* pSce);

/*
    returns the value of the member numbered MEMBER_* of a work structure, or 0 for an unknown
    number.
*/
LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member);

/*
    applies an immediate arithmetic/logic operation to one member field of the controlled work structure.
*/
ULONG Member_calc(SCE_TASK* pSce);

/*
    applies an arithmetic/logic operation to one member field, using a save-data word as the operand.
*/
ULONG Member_calc2(SCE_TASK* pSce);

/*
    returns the address of the member numbered MEMBER_* of a work structure, or null for an
    unknown number. Member_calc writes a halfword there whatever the field's width.
*/
SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member);

/*
    returns 1 when the controlled work faces the point (Vec_x, Vec_z) within the record's angle
    (Goto00_ck returns 0).
*/
ULONG Dir_ck(SCE_TASK* pSce);

#endif // SCE1_H
