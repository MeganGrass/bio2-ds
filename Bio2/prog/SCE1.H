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
    UCHAR Id;       // trigger id (opcode-specific; SCE_NOTHING marks it inert)
    UCHAR Type;     // flags; bit SCE_POINT4 marks the four-point variant
    UCHAR nFloor;   // floor number the trigger is active on
    UCHAR Super;    // superimposed-trigger flag
    SHORT X;        // trigger center X
    SHORT Z;        // trigger center Z
    USHORT W;       // trigger box width
    USHORT D;       // trigger box depth
    USHORT Data[0]; // +0x0C: AOT data, zero length as in retail
};

// Flg_addr: pointer table (4-byte entries), defined in SCE1.C
extern ULONG* Flg_addr[];

VOID Replace_rdt(VOID);                            // ROOM.C
INT Stage_room_to_mapno(INT Stage_no, INT Room_no); // SCE0.C

/* Event script opcode handlers (SCE1.C, one per opcode of Sce_jmp_tbl). Groups: control flow (if/else,
    loops, switch, goto/gosub/return), variables (set, calc, compare, copy), cuts and messages, action
    object (AOT) setup, enemy speed and position, and member access. Each returns the interpreter status. */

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
    evaluates an if/elseif condition record and pushes its jump target for a later Else_ck/Endif.
*/
ULONG Ifel_ck(SCE_TASK* pSce);

/*
    takes the else branch of an if/elseif block, jumping past the if branch.
*/
ULONG Else_ck(SCE_TASK* pSce);

/*
    closes an if/elseif block.
*/
ULONG Endif(SCE_TASK* pSce);

/*
    pushes a timed-sleep level: the record's count is stored in the new loop level's Lcnt slot.
*/
ULONG Sleep(SCE_TASK* pSce);

/*
    counts down the current timed-sleep level each frame until it reaches zero.
*/
ULONG Sleeping(SCE_TASK* pSce);

/*
    waits one frame at this point in the script.
*/
ULONG Wsleep(SCE_TASK* pSce);

/*
    ends a Wsleep wait once no message or XA voice is active.
*/
ULONG Wsleeping(SCE_TASK* pSce);

/* opens a counted loop: a zero count skips the body, otherwise a new loop level records the
    count, body start and break target. */
ULONG For(SCE_TASK* pSce);

/*
    opens a counted loop whose count comes from a save-data word, otherwise the same as For.
*/
ULONG For2(SCE_TASK* pSce);

/*
    closes a For loop body: returns to the loop start while the count remains, otherwise pops the loop level.
*/
ULONG Next(SCE_TASK* pSce);

/*
    opens a while loop: evaluates the condition immediately and either enters the body or jumps to the break target.
*/
ULONG While(SCE_TASK* pSce);

/*
    closes a While loop body, returning to the saved loop start.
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
    evaluates a chained while/do condition expression, combining each term with its logic operator.
*/
ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs);

/*
    opens a switch block and jumps to the matching Case, or to Default/Eswitch if none matches.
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
    jumps to a label elsewhere in the script, restoring the if/loop depth recorded at the label.
*/
ULONG Goto(SCE_TASK* pSce);

/*
    calls a script subroutine, saving the return address for this task level.
*/
ULONG Gosub(SCE_TASK* pSce);

/*
    returns from a Gosub call to the saved return address.
*/
ULONG Return(SCE_TASK* pSce);

/*
    breaks out of the innermost loop to its break target.
*/
ULONG Break(SCE_TASK* pSce);

/*
    copies a save-data word into the script, as a byte or a halfword.
*/
ULONG Work_copy(SCE_TASK* pSce);

/*
    resets the room's background-swap state and replaces the current room data.
*/
ULONG Rbj_reset(SCE_TASK* pSce);

/*
    tests a bit in one of the GLOBAL flag words named in Flg_addr, optionally inverted.
*/
ULONG Ck(SCE_TASK* pSce);

/*
    sets, clears or toggles a bit in one of the GLOBAL flag words named in Flg_addr.
*/
ULONG Set(SCE_TASK* pSce);

/*
    compares a save-data word against an immediate value.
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
    reseeds the script's random number generator.
*/
ULONG Sce_rnd(SCE_TASK* pSce);

/*
    changes the active camera cut, locking the camera during the switch.
*/
ULONG Cut_chg(SCE_TASK* pSce);

/*
    restores the previous camera cut.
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
    swaps two camera cut numbers throughout the room's cut graph.
*/
ULONG Cut_replace(SCE_TASK* pSce);

/*
    sets the visibility flag of one of a camera cut's linked cuts.
*/
ULONG Cut_be_set(SCE_TASK* pSce);

/*
    displays a message box and arms the message-wait stop flag.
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
    registers an item's AOT entry and, once its pickup flag is already set, marks the linked object model collected.
*/
ULONG Item_aot_set(SCE_TASK* pSce);

/*
    registers an item's AOT entry, randomly choosing between two flag sets when the room's map flag isn't yet set.
*/
ULONG Item_aot_set2(SCE_TASK* pSce);

/*
    registers an item's AOT entry with the four-point variant flag set.
*/
ULONG Item_aot_set_4p(SCE_TASK* pSce);

/*
    rewrites an existing AOT entry's id, type and position fields.
*/
ULONG Aot_reset(SCE_TASK* pSce);

/*
    calls the AOT handler for an existing entry's type (Sce_at_jump_tbl).
*/
ULONG Aot_on(SCE_TASK* pSce);

/*
    initialises an object-model slot: id, position, direction, offsets, collision parts and super matrix.
*/
ULONG Obj_model_set(SCE_TASK* pSce);

/* attaches an enemy's super matrix to the player, another enemy, or an object model, then applies
    its position and direction. */
ULONG Super_set(SCE_TASK* pSce);

/*
    like Super_set, but also computes the enemy's world position and direction through the chosen super matrix.
*/
ULONG Super_on(SCE_TASK* pSce);

/*
    detaches an enemy's super matrix, keeping its current world position, and applies a new direction.
*/
ULONG Super_reset(SCE_TASK* pSce);

/* selects which work structure this task controls (player, sub-player, enemy, object or door)
    and clears its speed fields. */
ULONG Work_set(SCE_TASK* pSce);

/*
    sets one field of a linked parts work (visibility flag, poly color, or rotation axis).
*/
ULONG Parts_set(SCE_TASK* pSce);

/*
    sets one of the task's speed/acceleration fields.
*/
ULONG Speed_set(SCE_TASK* pSce);

/*
    applies the task's speed and rotation-speed fields to its work structure.
*/
ULONG Add_speed(SCE_TASK* pSce);

/*
    applies the task's acceleration fields to its speed fields.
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
    writes D0 into one named member field of an enemy/object work structure.
*/
VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG D0);

/*
    copies one member field of the controlled work structure into a save-data word.
*/
ULONG Member_copy(SCE_TASK* pSce);

/*
    compares one member field of the controlled work structure against an immediate value.
*/
ULONG Member_cmp(SCE_TASK* pSce);

/*
    reads one named member field of an enemy/object work structure.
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
    returns the address of one named member field of an enemy/object work structure.
*/
SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member);

/*
    tests whether the controlled work structure is facing within a given angle of a direction.
*/
ULONG Dir_ck(SCE_TASK* pSce);

#endif // SCE1_H
