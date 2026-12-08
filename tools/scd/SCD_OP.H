/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\SCD_OP.H
 */

/*
    Prototypes of the opcodes of the room-script bytecode (SCD), 0x00-0x8E, as tools\scd\scd.exe
    reads and writes them. A room script is a C function (sce_init for the init block,
    sce_init_NN and sce_event_NN for the scripts of the init and event blocks, NN is the table index);
    every opcode is a call with its parameters in the order of the bytes in the record. Constant
    filler bytes of a record are not parameters. The constants for the operands are in SCENARIO.H
    and SCD_DEF.H; any number is valid in place of a name.

    Each entry gives the opcode, the length of the whole record (opcode byte included, little endian),
    the handler that executes it (function and source file in Bio2\prog), the number of call sites in the 500
    retail room files of the two USA discs (SLUS-00748, SLUS-00756; the Japanese rooms are not counted),
    what it does, and each parameter with its record offset, type (u = unsigned, s = signed, 8 or 16 bit)
    and meaning. The prototypes can be regenerated and checked against the opcode table of the tool with
    "scd -g" and "scd -v".

    Return types. The predicate opcodes (Ck, Cmp, Dir_ck, Member_cmp, Sce_key_ck, Sce_trg_ck,
    Keep_Item_ck, Sce_Item_cmp, Sce_em_pos_ck, Poison_ck) and Work_copy return int and are the
    terms of a condition; every other opcode returns void. An event number is written as the
    function name of the callee (Evt_exec(TASK_ANY, sce_event_04);), a number is accepted as well.

    Language constructs. These opcodes have no call form; the compiler writes them, with every
    relative offset, condition length and table offset, from C control flow, and the decompiler
    reads them back. They are described in the entries below.

        if (term && term) { }  else if (...) { }  else { }      Ifel_ck, Else_ck, Endif
        for (sce_i = 0; sce_i < N; sce_i++) { }                  For, Next
        while (term && term || term) { }                         While, Ewhile
        do { } while (term && term || term);                     Do, Edwhile
        switch (V) { case N: ... break; default: ... }           Switch, Case, Default, Eswitch, Break
        goto L_xxxx;  L_xxxx:                                    Goto
        return;                                                  Return

    Conditions. A term is a call of a predicate opcode; terms are joined by && (logic word 0) or
    || (logic word 1, only in while and do conditions) and are evaluated left to right without
    C precedence. A condition may be 1 (no term), or start with a Work_copy, which always
    evaluates to true. A predicate used as a plain statement that returns false pops the if-stack of
    the running script, so predicates belong in conditions only.

    Scenario variables. The Flag, Flag0, Flag1 and Work_no operands of Cmp, Save, Copy, Calc, Calc2,
    Work_copy, Member_set2, Member_copy, Member_calc2, Switch and For2 are variable numbers into one
    run of signed 16 bit values that starts at G.SaveData.F_atari: numbers 0-3 are F_atari, U_atari,
    Use_id and Get_id, 4-11 are Sce_work[0-7], 12-15 DSce_work[0-3], 16-23 Sce_tmp_work[0-7], and 24-35
    are Stage_no, Room_no, Cut_no, Room_no_old, Cut_no_old, Sce_random, Player_life, Sce_timer,
    Change_player, Def_em_set, Def_aot_set and Count_down_timer. The names are the SCE_VAR constants
    of SCD_DEF.H. The handlers read Sce_work[number - 4], which is the same cell. The Flag operand of
    Ck, Set and the flag-change Aot is not a variable but a flag bank (group FLAG_BANK in SCENARIO.H).

    Work areas. Work_set(type, n) chooses the current work (the actor that Pos_set, Dir_set,
    Speed_set, Add_speed, Member_*, Plc_*, Parts_set, Super_*, Col_chg_set, Sce_parts_* and Splc_*
    act on): 1 player (G.pEnemy[0]), 2 sub-player (G.pEnemy[1]), 3 enemy (G.pEnemy[n + 2], where n is
    the Em_no given to Sce_em_set), 4 object model (G.Ob_model[n]), 5 door (pDwork[n]). It also
    clears the twelve speed registers of the task. The Work_kind and Work_no operands of the sprite
    opcodes name a matrix instead (Get_matrix in SCE2.C; the Work_type of Se_on takes only kinds 0-4
    and a work number, as a position origin, and has no body-part form): kind 0 world
    identity, 1 player, 2 sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set the matrix
    is a body part, bits 5-6 give the owner (0 player, 1 sub-player, 2 enemy Work_no) and bits 0-4 the
    part index. Retail uses 0x80-0x8A (player parts), 0xA0 and 0xAB (sub-player parts) and
    0xC0-0xCD (enemy parts). Super_set and Super_on use a different selector, ON_WORLD .. ON_OM
    in bits 6-7 and the number in bits 0-5.

    Trigger areas (Aot). The Aot_set family creates a trigger area; Id is the kind (group SCE_ID in
    SCENARIO.H) and Data0-Data2 hold a payload that depends on it. SCE_MESSAGE: Data0 Mess_no, Data1
    Attr, Data2 Stop_data. SCE_EVENT: Data0 Task_level, Data1 (Evt_no << 8) | 0x18. SCE_FLAG_CHG: Data0
    flag bank, Data1 bit index, Data2 nonzero sets and 0 clears. SCE_WATER: Data0 water value.
    SCE_MOVE: Data0-Data2 X, Y and Z displacement added to the triggering actor. SCE_SAVE: Data0
    save-area number. SCE_ITEMBOX: Data0 lid object number, Data1 texture page. SCE_DAMAGE: Data0
    hit routine (Routine_1), Data1 damage. SCE_HIKIDASHI: Data0 key flag number, Data1 AOT number of
    the item inside the drawer, Data2 camera cut. SCE_WINDOWS: window number = low byte of Data1 * 16
    + low byte of Data0. SCE_STATUS and SCE_NORMAL use no payload. SCE_DOOR and SCE_ITEM take the
    door and item records of the Door_aot_set and Item_aot_set opcodes. The SCE_SAVE and SCE_ITEMBOX
    handlers (and the SCE_HIKIDASHI item lookup) read the payload at the box-record offset, so on a
    four-corner area they read corner coordinates instead.

    Script tasks. There are 10 room script tasks (slots 0-9) and 4 door scene tasks (slots 10-13).
    At room start script 0 of the init block runs on slot 0 and event 0 on slot 1; every frame the
    scheduler restarts event 1 on slot 0 (unless G.Stop_flg bit 25, STOP_ROOM_TRANS, is set), so
    sce_event_01 is the per-frame script. Other scripts run
    through Evt_exec, Evt_chain, Gosub and the SCE_EVENT trigger areas. A task yields on Evt_next,
    Sleeping and Wsleeping. The event numbers of Evt_chain, Evt_exec and Gosub always index the event
    block, also when the call is made from the init script.

    Units. Positions and sizes are world units (signed 16 bit), Y is negative upward (-1800 per
    floor level, nFloor). Angles are 4096 per turn (0x400 is 90 degrees). Times are game frames.
*/

#ifndef SCD_OP_H
#define SCD_OP_H

// Counter of the for loop, written by the decompiler as "for (sce_i = 0; sce_i < N; sce_i++)". It is a
// placeholder: the real counter is on the loop stack of the task.
extern int sce_i;

// A Goto whose three constant bytes are not the canonical 0xFF, 0xFF, 0x00: goto_ex(L, Ifel_ctr,
// Loop_ctr, Nop) keeps them (19 uses in retail, for example goto_ex(L_004C, 1, 255, 0)).
#define goto_ex(Label, Ifel_ctr, Loop_ctr, Nop) goto Label

// Emits the given bytes verbatim. The decompiler writes a script that does not decompile into
// the structured forms as one function of raw calls; the retail room scripts need none.
void raw(int byte, ...);

// The bytes after the last script of a block are kept as
//     const unsigned char sce_init_pad[] = { 0x00, 0x00 };
//     const unsigned char sce_event_pad[] = { ... };
// and "#pragma scd nopad init|event" marks a block end that is not 4-aligned and has no tail bytes.

/*
 *  0x00  Nop
 *
 *  Length: 1 byte
 *  Handler: Nop (SCE1.C); retail call sites: 16311
 *
 *  Does nothing. The handler advances Data by 1.
 *
 *  Notes:
 *    - A real statement, not padding the compiler invents: it keeps following records on the 2-byte
 *      boundary (retail puts one after every odd-length record such as Copy, Member_copy,
 *      Member_set2 and often after Work_set, Evt_next, Plc_motion) and the decompiler prints it
 *      explicitly (the 19959 Nop bytes of the retail data include the 3648 implicit else-terminator
 *      Nops (2 per else)). The only Nops the compiler adds on its own are the two that end an else
 *      block.
 *    - Opcodes 0x1E-0x20 are Nop aliases (Nop_1E, Nop_1F, Nop_20), also 1 byte.
 */
void Nop(void);

/*
 *  0x01  Evt_end
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Evt_end (SCE1.C); retail call sites: 5209
 *
 *  Ends the running script. Inside a Gosub it returns to the caller; at the top level it frees the
 *  task (Status = 0) and yields.
 *
 *  Notes:
 *    - Byte +1 is the constant 0x00 (implicit). The handler never advances Data. Every script ends
 *      with Evt_end; it is written explicitly.
 */
void Evt_end(void);

/*
 *  0x02  Evt_next
 *
 *  Length: 1 byte
 *  Handler: Evt_next (SCE1.C); retail call sites: 4419
 *
 *  Yields the task until the next frame, then continues after this opcode.
 *
 *  Notes:
 *    - Used as the frame delay in wait loops (do { Evt_next(); Nop(); } while (Ck(...));). Followed
 *      by a Nop in 2870 of 4419 uses (the Nop is a separate statement).
 */
void Evt_next(void);

/*
 *  0x03  Evt_chain
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 const 00, +2 const 18, +3 u8 event number
 *  Handler: Evt_chain (SCE1.C); retail call sites: 35
 *
 *  Replaces the running script with event Evt_no on the same task and starts it from the top; the
 *  current script never resumes.
 *
 *  Parameters:
 *    Evt_no (+3, event number): Event number: index into the event table (pScd), written in source
 *        as the callee function name (Evt_chain(sce_event_25);). Encoded in byte +3.
 *
 *  Notes:
 *    - Layout is 03 00 18 NN: byte +1 is 0x00 and byte +2 is the Gosub opcode 0x18, both implicit.
 *    - Evt_chain does not advance Data; Event_init loads the new start address.
 *    - Event_init leaves Sub_ctr unchanged and resets only the if and loop counters of level 0,
 *      so a chain made inside a Gosub keeps the Gosub level and its caller is still resumed.
 */
void Evt_chain(void (*Evt_no)(void));

/*
 *  0x04  Evt_exec
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Task_level, +2 const 18, +3 u8 event number
 *  Handler: Evt_exec (SCE1.C); retail call sites: 1503
 *
 *  Starts event Evt_no as a new concurrent task and continues with the next opcode.
 *
 *  Parameters:
 *    Task_level (+1, u8): Task slot: 0 and 1 are the fixed slots (0 = per-frame, 1 = room-entry),
 *        2-9 pick that slot, TASK_ANY, 0xFF (any value >= 10) = the first free slot of 2-9 (the
 *        last one is reused when all are busy). Retail: 0xFF in 1333 of 1503 uses, explicit slots
 *        2-9 in 166, 0xA in 4. Constants: TASK_ANY (SCD_DEF.H).
 *    Evt_no (+3, event number): Event number, written as the callee function name (Evt_exec(0xFF,
 *        sce_event_04);). Encoded in byte +3.
 *
 *  Notes:
 *    - Layout is 04 TL 18 NN: byte +2 is the constant Gosub opcode 0x18 (implicit).
 *    - In door-scene mode (Sce.Type != 0) the free-slot search covers slots 10-13.
 */
void Evt_exec(int Task_level, void (*Evt_no)(void));

/*
 *  0x05  Evt_kill
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Evt_no
 *  Handler: Evt_kill (SCE1.C); retail call sites: 93
 *
 *  Stops the script task in slot Evt_no (Sce_task[Evt_no].Status = 0).
 *
 *  Parameters:
 *    Evt_no (+1, u8): Task slot number (0-13), not an event number. Retail values are 3-9 (9 in 51
 *        of 93 uses).
 *
 *  Notes:
 *    - The operand is not an event number; the handler indexes Sce.Sce_task[] directly.
 */
void Evt_kill(int Evt_no);

/*
 *  0x06  Ifel_ck
 *
 *  Language construct, written as C control flow and not as a call: if (term && term ...) { ... }
 *  Length: 4 bytes. Layout: opcode byte, +1 const 00, +2 u16 Ofs
 *  Handler: Ifel_ck (SCE1.C)
 *
 *  Opens an if block. The conditions that follow are ordinary opcodes returning a bool; when one
 *  returns 0 the block is skipped.
 *
 *  Notes:
 *    - Layout 06 00 lo hi. Ofs is measured from the end of this 4-byte record to the first byte
 *      after the closing Endif (plain if), or to the first byte after the 4-byte Else_ck record
 *      that ends the true body (if-else). The compiler computes it.
 *    - Retail has 4974 Ifel_ck = 3150 Endif + 1824 Else_ck.
 *    - A condition may be 1 (if (1)): an Ifel_ck with no condition opcode; the only retail case is
 *      a first statement that is a Work_copy, which always succeeds.
 *    - || is only supported inside while/do conditions, not in if.
 */

/*
 *  0x07  Else_ck
 *
 *  Language construct, written as C control flow and not as a call: else { ... } / else if (...) {
 *      ... }
 *  Length: 4 bytes. Layout: opcode byte, +1 const 00, +2 u16 Ofs
 *  Handler: Else_ck (SCE1.C)
 *
 *  Marks the end of the true body of an if-else and the start of the else body.
 *
 *  Notes:
 *    - Layout 07 00 lo hi. Ofs is measured from the Else_ck opcode itself to the first byte after
 *      the else body.
 *    - An if-else has no Endif. The else body ends with two Nop bytes (1824 of 1824); the compiler
 *      adds them. The Ifel_ck target is the first byte after this 4-byte record.
 */

/*
 *  0x08  Endif
 *
 *  Language construct, written as C control flow and not as a call: end of a plain if (closing
 *      brace, no else)
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Endif (SCE1.C)
 *
 *  Pops the if. Closes plain ifs only.
 *
 *  Notes:
 *    - Layout 08 00, implicit. Emitted by the compiler for every if without an else.
 */

/*
 *  0x09  Sleep
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 const 0A, +2 u16 Lcnt
 *  Handler: Sleep (SCE1.C); retail call sites: 6992
 *
 *  Waits Lcnt frames: the handler stacks the count and the embedded Sleeping opcode (byte +1 =
 *  0x0A) counts it down once per frame.
 *
 *  Parameters:
 *    Lcnt (+2, u16): Number of game frames to wait (the script scheduler runs once per game frame),
 *        16 bit unsigned.
 *
 *  Notes:
 *    - 4 bytes: 09 0A lo hi; byte +1 is the Sleeping opcode (implicit). 6992 of 6992 retail Sleeps
 *      have 0x0A there.
 *    - While waiting, Sleep and the Wsleep/Wsleeping pair occupy one level of the task's
 *      loop-counter stack (Loop_ctr) and release it when the wait ends.
 */
void Sleep(int Lcnt);

/*
 *  0x0A  Sleeping
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u16 Lcnt
 *  Handler: Sleeping (SCE1.C); retail call sites: 0
 *
 *  The counting half of Sleep: decrements the stacked frame count and yields; when it reaches 0
 *  execution moves 3 bytes on.
 *
 *  Parameters:
 *    Lcnt (+1, u16): Encoded bytes +1..+2; the handler does not read them, the count comes from the
 *        preceding Sleep.
 *
 *  Notes:
 *    - Never occurs standalone in retail (always embedded in Sleep). Layout from the DS handler
 *      only.
 */
void Sleeping(int Lcnt);

/*
 *  0x0B  Wsleep
 *
 *  Length: 1 byte
 *  Handler: Wsleep (SCE1.C); retail call sites: 644
 *
 *  Starts a wait: increments the loop level (Data += 1). Always immediately followed by Wsleeping
 *  (644 adjacent pairs).
 *
 *  Notes:
 *    - Together with Wsleeping this is the "wait until the message window / XA voice is finished"
 *      idiom after Message_on or Xa_on.
 */
void Wsleep(void);

/*
 *  0x0C  Wsleeping
 *
 *  Length: 1 byte
 *  Handler: Wsleeping (SCE1.C); retail call sites: 644
 *
 *  Yields every frame until no XA voice is streaming (STAT_XA_VOICE clear) and the message window
 *  flag Moji.Mess_flg & 0x80 is clear; then continues and pops the loop level.
 */
void Wsleeping(void);

/*
 *  0x0D  For
 *
 *  Language construct, written as C control flow and not as a call: for (sce_i = 0; sce_i < N;
 *      sce_i++) { ... }
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 s16 Ofs, +4 s16 Lcnt
 *  Handler: For (SCE1.C)
 *
 *  Repeats the body Lcnt times (the body is run Lcnt times, Next decrements).
 *
 *  Notes:
 *    - Layout 0D 00 ofs(2) cnt(2); Ofs is from the end of this 6-byte record to the first byte
 *      after Next. Both Ofs and Lcnt are SHORT in the DS source. Lcnt 0 skips the loop.
 *    - The loop variable sce_i is a decompiler convention only; the real counter lives in the
 *      task's Lcnt[] stack.
 */

/*
 *  0x0E  Next
 *
 *  Language construct, written as C control flow and not as a call: end of a for (closing brace)
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Next (SCE1.C)
 *
 *  Loop end: decrements the counter and jumps back to the body start while it is non-zero.
 *
 *  Notes:
 *    - Layout 0E 00, implicit.
 */

/*
 *  0x0F  While
 *
 *  Language construct, written as C control flow and not as a call: while (term && term || term) {
 *      ... }
 *  Length: 4 bytes + condition area (variable). Layout: opcode byte, +1 u8 ConditionLen, +2 s16 Ofs
 *  Handler: While (SCE1.C)
 *
 *  Pre-test loop. The condition terms follow the 4-byte record; the loop is skipped when the
 *  condition is false.
 *
 *  Notes:
 *    - Layout 0F len lo hi: byte +1 = ConditionLen (total byte length of the condition area), Ofs
 *      is from the end of the record to the first byte after Ewhile (SHORT in DS).
 *    - Condition area: first term is a bare opcode, every further term is a u16 logic word (0 =
 *      AND, nonzero = OR) followed by the opcode. The source writes && and ||, evaluated strictly
 *      left to right (C precedence is ignored). Retail only has single-term conditions.
 */

/*
 *  0x10  Ewhile
 *
 *  Language construct, written as C control flow and not as a call: end of a while (closing brace)
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Ewhile (SCE1.C)
 *
 *  Jumps back to the While record to re-test the condition.
 *
 *  Notes:
 *    - Layout 10 00, implicit. The handler never advances Data.
 */

/*
 *  0x11  Do
 *
 *  Language construct, written as C control flow and not as a call: do { ... } while (term);
 *  Length: 4 bytes. Layout: opcode byte, +1 const 00, +2 s16 Ofs
 *  Handler: Do (SCE1.C)
 *
 *  Opens a post-test loop.
 *
 *  Notes:
 *    - Layout 11 00 lo hi; Ofs (SHORT) is from the end of the record to the first byte after the
 *      Edwhile record plus its condition area.
 */

/*
 *  0x12  Edwhile
 *
 *  Language construct, written as C control flow and not as a call: end of a do-while: } while
 *      (term && term || term);
 *  Length: 2 bytes + condition area (variable). Layout: opcode byte, +1 u8 ConditionLen
 *  Handler: Edwhile (SCE1.C)
 *
 *  Evaluates the condition and loops back to the body while it is true.
 *
 *  Notes:
 *    - Layout 12 len, byte +1 = ConditionLen; the condition area follows with the same term layout
 *      as While. Retail: 300 do-while loops, all with one term.
 */

/*
 *  0x13  Switch
 *
 *  Language construct, written as C control flow and not as a call: switch (V) { ... }
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Work_no, +2 u16 Ofs
 *  Handler: Switch (SCE1.C)
 *
 *  Compares scenario variable V against each Case value and jumps into the matching case; otherwise
 *  to Default or past Eswitch.
 *
 *  Notes:
 *    - Layout 13 V lo hi, Ofs (USHORT) from the end of the record to the first byte after Eswitch
 *      (break target). The case list follows immediately.
 *    - V indexes (&G.SaveData.F_atari)[V] as a signed 16 bit value.
 */

/*
 *  0x14  Case
 *
 *  Language construct, written as C control flow and not as a call: case N:
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u16 Ofs, +4 s16 Expression
 *  Handler: Case (SCE1.C)
 *
 *  One switch label. The Switch handler scans the Case records, comparing their values.
 *
 *  Notes:
 *    - Layout 14 00 ofs(2) val(2): Ofs (USHORT) is the distance from the end of this 6-byte record
 *      to the next Case/Default/Eswitch (0 when two case labels are adjacent); the value is SHORT.
 *      Adjacent case A: case B: labels compile to two Case records with Ofs 0.
 *    - Source: case N:; break; becomes a Break opcode.
 */

/*
 *  0x15  Default
 *
 *  Language construct, written as C control flow and not as a call: default:
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Default (SCE1.C)
 *
 *  The default label of a switch. The Switch handler jumps here when no Case matches.
 */

/*
 *  0x16  Eswitch
 *
 *  Language construct, written as C control flow and not as a call: end of a switch (closing brace)
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Eswitch (SCE1.C)
 *
 *  Ends the switch and pops its loop level.
 */

/*
 *  0x17  Goto
 *
 *  Language construct, written as C control flow and not as a call: goto L_xxxx; (goto_ex(L,
 *      Ifel_ctr, Loop_ctr, Nop); for non-standard bytes)
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Ifel_ctr, +2 u8 Loop_ctr, +3 const 00, +4 s16 Ofs
 *  Handler: Goto (SCE1.C)
 *
 *  Unconditional jump within the same script; also restores the if/else and loop nesting counters.
 *
 *  Notes:
 *    - Layout 17 Ifel Loop 00 ofs(2): bytes +1/+2 are the nesting counters to restore (retail
 *      0xFF/0xFF almost always; 0x01/0xFF in 7 and 0xFF/0x00 in 12 cases, kept by goto_ex), Ofs is
 *      a SHORT measured from the Goto opcode address. 322 retail gotos, all land on an opcode
 *      boundary of the same script.
 */

/*
 *  0x18  Gosub
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 event number
 *  Handler: Gosub (SCE1.C); retail call sites: 2265
 *
 *  Calls event Evt_no as a subroutine on the current task; control returns after the callee's
 *  Evt_end or Return.
 *
 *  Parameters:
 *    Evt_no (+1, event number): Event number, written as the callee function name
 *        (Gosub(sce_event_02);). The event table in use is the event block (pScd), also when called
 *        from the init script.
 *
 *  Notes:
 *    - Nesting depth is 4 levels (Sub_ctr 0-3).
 */
void Gosub(void (*Evt_no)(void));

/*
 *  0x19  Return
 *
 *  Language construct, written as C control flow and not as a call: return;
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Return (SCE1.C)
 *
 *  Returns from the current Gosub (Sub_ctr - 1, restores the caller's Data and stacks). Layout 19
 *  00.
 */

/*
 *  0x1A  Break
 *
 *  Language construct, written as C control flow and not as a call: break;
 *  Length: 2 bytes. Layout: opcode byte, +1 const 00
 *  Handler: Break (SCE1.C)
 *
 *  Leaves the innermost loop or switch: jumps to its break target and pops the loop level. Layout
 *  1A 00. The handler restores the if counter saved by the loop but does not move the if-stack
 *  pointer, so entries pushed by ifs opened inside the loop stay on the stack.
 */

/*
 *  0x1B  For2
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 s16 Ofs, +4 const 00, +5 u8 Flag
 *  Handler: For2 (SCE1.C); retail call sites: 0
 *
 *  Alternative to For whose count is read from scenario variable Flag at run time (loop runs
 *  (&F_atari)[Flag] times; skipped when that is 0). Closed by the shared Next.
 *
 *  Parameters:
 *    Ofs (+2, s16): SHORT offset from the end of this 6-byte record to the break target. The
 *        compiler does NOT compute it for For2: it is a plain call and the number is emitted as
 *        written.
 *    Flag (+5, u8): Scenario variable number holding the loop count (group SCE_VAR in SCD_DEF.H).
 *
 *  Notes:
 *    - Layout 1B 00 ofs(2) 00 flag. Never occurs in the retail data; layout comes from the DS
 *      handler only.
 */
void For2(int Ofs, int Flag);

/*
 *  0x1C  Break_point
 *
 *  Length: 1 byte
 *  Handler: Break_point (SCE1.C); retail call sites: 4
 *
 *  Debugger hook; does nothing (Data += 1).
 */
void Break_point(void);

/*
 *  0x1D  Work_copy
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Work_no, +2 u8 Work_dest, +3 u8 DataType
 *  Handler: Work_copy (SCE1.C); retail call sites: 1846
 *
 *  Copies scenario variable Work_no into the script bytes that follow this record (self-modifying
 *  code), patching a later instruction's operand with a runtime value. Always evaluates true.
 *
 *  Parameters:
 *    Work_no (+1, u8): Source scenario variable number (the handler reads Sce_work[Work_no - 4];
 *        see group SCE_VAR in SCD_DEF.H). Retail uses 4-9 and 0xC-0xE. Constants: group SCE_VAR (SCD_DEF.H).
 *    Work_dest (+2, u8): Byte offset from the END of this 4-byte record to the operand byte (or low
 *        byte of the SHORT) in the script stream that is overwritten. Not a variable index.
 *    DataType (+3, u8): 0 = store the low byte, nonzero = store a SHORT (1 in retail).
 *
 *  Notes:
 *    - Returns 1, so it can be a term of an if condition: if (Work_copy(5, 8, 1) && Work_copy(4, 2,
 *      1) && Dir_ck(0, 0, 350)) patches the operands of the Dir_ck that follows. 60 retail ifs
 *      begin with a Work_copy.
 *    - The patched bytes are modified in RAM only; the script on disc stays unchanged.
 */
int Work_copy(int Work_no, int Work_dest, int DataType);

/*
 *  0x1E  Nop_1E
 *
 *  Length: 1 byte
 *  Handler: Nop (SCE1.C); retail call sites: 0
 *
 *  Alias of Nop in the opcode table (Sce_jmp_tbl[0x1E] = Nop). 1 byte.
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Nop_1E(void);

/*
 *  0x1F  Nop_1F
 *
 *  Length: 1 byte
 *  Handler: Nop (SCE1.C); retail call sites: 0
 *
 *  Alias of Nop in the opcode table. 1 byte.
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Nop_1F(void);

/*
 *  0x20  Nop_20
 *
 *  Length: 1 byte
 *  Handler: Nop (SCE1.C); retail call sites: 0
 *
 *  Alias of Nop in the opcode table. 1 byte.
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Nop_20(void);

/*
 *  0x21  Ck
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Flag, +2 u8 Bit, +3 u8 OnOff
 *  Handler: Ck (SCE1.C); retail call sites: 4560
 *
 *  Tests one flag bit. True when the bit's state equals OnOff (set when OnOff is nonzero, clear
 *  when it is 0).
 *
 *  Parameters:
 *    Flag (+1, u8): Flag bank (0 FLAG_SYSTEM .. 39 FLAG_EX_3), index into Flg_addr[40].
 *        Constants: group FLAG_BANK (SCENARIO.H).
 *    Bit (+2, u8): Bit selector, 0-255: bits 0-4 = bit number counted from the MSB of a 32-bit word
 *        (mask 0x80000000 >> n), bits 5-7 = word index inside the bank (so 0x1A = word 0 bit 26,
 *        0x20 = word 1 bit 0). Constants: BIT(name) of a FLAG.H mask (SYS_*, STAT_*,
 *        STOP_*, ROOM_EF_*, ROOM_PF_*, MESS_ON, MESS_FLG_*; see SCD_DEF.H), or ZAPPING_EVENT_* for FLAG_ZAPPING.
 *    OnOff (+3, u8): 1 = true if the bit is set, 0 = true if the bit is clear. Any nonzero value
 *        behaves as 1 (retail has a 4 twice). Constants: OFF, ON (SCD_DEF.H).
 *
 *  Notes:
 *    - The handler returns bool; used as a condition term.
 */
int Ck(int Flag, int Bit, int OnOff);

/*
 *  0x22  Set
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Flag, +2 u8 Bit, +3 u8 Operator
 *  Handler: Set (SCE1.C); retail call sites: 5171
 *
 *  Changes one flag bit.
 *
 *  Parameters:
 *    Flag (+1, u8): Flag bank (same table as Ck). Constants: group FLAG_BANK (SCENARIO.H).
 *    Bit (+2, u8): Bit number counted from the MSB, 0-255; bits 5-7 select the word inside the bank
 *        (no wrap mask in Set). Constants: BIT(name) of a FLAG.H mask (SYS_*, STAT_*,
 *        STOP_*, ROOM_EF_*, ROOM_PF_*, MESS_ON, MESS_FLG_*; see SCD_DEF.H), or ZAPPING_EVENT_* for FLAG_ZAPPING.
 *    Operator (+3, u8): Set operator: 0 OFF clears the bit, 1 ON sets it, 7 toggles
 *        it (xor). Other values do nothing. Retail uses only 0 and 1. Constants: OFF,
 *        ON, SET_TOGGLE (SCD_DEF.H).
 */
void Set(int Flag, int Bit, int Operator);

/*
 *  0x23  Cmp
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Flag, +3 u8 Operator, +4 s16 Num
 *  Handler: Cmp (SCE1.C); retail call sites: 906
 *
 *  Compares a scenario variable with a constant. True when variable OP Num holds (signed 16 bit).
 *
 *  Parameters:
 *    Flag (+2, u8): Scenario variable number (group SCE_VAR in SCD_DEF.H); the handler reads Sce_work[Flag
 *        - 4]. Constants: group SCE_VAR (SCD_DEF.H).
 *    Operator (+3, u8): comparison (0 EQ, 1 GT, 2 GE, 3 LT, 4 LE, 5 NE, 6 AND = (variable & Num) != 0).
 *        Constants: group CMP (SCENARIO.H).
 *    Num (+4, s16): Constant to compare against, signed 16 bit.
 *
 *  Notes:
 *    - Layout 23 00 flag op num(2): byte +1 is the implicit 0x00. Values above 6 for Operator are
 *      undefined (the DS switch has no default).
 *    - Cmp(0x1A, EQ, n) is the "current cut is n" test (314 uses).
 */
int Cmp(int Flag, int Operator, int Num);

/*
 *  0x24  Save
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Flag, +2 s16 Num
 *  Handler: Save (SCE1.C); retail call sites: 1553
 *
 *  Stores a constant into a scenario variable (variable = Num).
 *
 *  Parameters:
 *    Flag (+1, u8): Destination scenario variable number (Sce_work[Flag - 4]). Constants: group SCE_VAR
 *        (SCD_DEF.H).
 *    Num (+2, s16): Value to store, signed 16 bit.
 */
void Save(int Flag, int Num);

/*
 *  0x25  Copy
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Flag0, +2 u8 Flag1
 *  Handler: Copy (SCE1.C); retail call sites: 1413
 *
 *  variable[Flag0] = variable[Flag1].
 *
 *  Parameters:
 *    Flag0 (+1, u8): Destination scenario variable number. Constants: group SCE_VAR (SCD_DEF.H).
 *    Flag1 (+2, u8): Source scenario variable number. Constants: group SCE_VAR (SCD_DEF.H).
 *
 *  Notes:
 *    - 3 bytes (odd length, followed by a Nop in retail). Copy(4, 0x10) / Copy(0x10, 4) shuttle
 *      values through the scratch variable 0x10.
 */
void Copy(int Flag0, int Flag1);

/*
 *  0x26  Calc
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Operator, +3 u8 Flag, +4 s16 Num
 *  Handler: Calc (SCE1.C); retail call sites: 3255
 *
 *  Arithmetic/logic on a scenario variable with a constant: variable[Flag] = variable[Flag] OP Num.
 *
 *  Parameters:
 *    Operator (+2, u8): CALC_* (0 ADD, 1 SUB, 2 MUL, 3 DIV, 4 MOD, 5 OR, 6 AND, 7 XOR, 8 NOT
 *        (ignores Num), 9 SL, 10 SR_16BIT (shift of the unsigned 16 bit value), 11 SR_32BIT
 *        (arithmetic shift of the signed value)). Other values do nothing. Constants: CALC_*
 *        (SCENARIO.H).
 *    Flag (+3, u8): Destination/first-operand scenario variable number; retail uses 0x10 almost
 *        exclusively. Constants: group SCE_VAR (SCD_DEF.H).
 *    Num (+4, s16): Constant operand, signed 16 bit; a shift count for SL/SR.
 *
 *  Notes:
 *    - Layout 26 00 op flag num(2). The result is stored back as a signed 16 bit. DIV/MOD are
 *      signed.
 */
void Calc(int Operator, int Flag, int Num);

/*
 *  0x27  Calc2
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Operator, +2 u8 Flag0, +3 u8 Flag1
 *  Handler: Calc2 (SCE1.C); retail call sites: 328
 *
 *  Same as Calc with a variable as second operand: variable[Flag0] = variable[Flag0] OP
 *  variable[Flag1].
 *
 *  Parameters:
 *    Operator (+1, u8): CALC_* (same table as Calc). Constants: CALC_* (SCENARIO.H).
 *    Flag0 (+2, u8): Destination/first-operand scenario variable number. Constants: group SCE_VAR
 *        (SCD_DEF.H).
 *    Flag1 (+3, u8): Second-operand scenario variable number. Constants: group SCE_VAR (SCD_DEF.H).
 */
void Calc2(int Operator, int Flag0, int Flag1);

/*
 *  0x28  Sce_rnd
 *
 *  Length: 1 byte
 *  Handler: Sce_rnd (SCE1.C); retail call sites: 73
 *
 *  Draws a new script random number into scenario variable 29 (G.SaveData.Sce_random); the
 *  scheduler also does this once per frame.
 */
void Sce_rnd(void);

/*
 *  0x29  Cut_chg
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Cut_no
 *  Handler: Cut_chg (SCE1.C); retail call sites: 1298
 *
 *  Switches the fixed camera to cut Cut_no, locks the camera cut (STAT_CAM_LOCK) and flags a
 *  background redraw.
 *
 *  Parameters:
 *    Cut_no (+1, u8): Camera cut number: bits 0-6 = the cut passed to Cut_chg_main; bit 7
 *        additionally clears Main.Bg_chg_flg afterwards.
 *
 *  Notes:
 *    - The previous cut is remembered in Sce.Cut_old (for Cut_old).
 */
void Cut_chg(int Cut_no);

/*
 *  0x2A  Cut_old
 *
 *  Length: 1 byte
 *  Handler: Cut_old (SCE1.C); retail call sites: 97
 *
 *  Returns to the cut that was active before the last Cut_chg and clears STAT_CAM_LOCK.
 */
void Cut_old(void);

/*
 *  0x2B  Message_on
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Mess_no, +3 u8 Attr, +4 u16 Stop_data
 *  Handler: Message_on (SCE1.C); retail call sites: 1148
 *
 *  Shows message Mess_no in the message window and freezes the game systems selected by Stop_data.
 *
 *  Parameters:
 *    Mess_no (+2, u8): Message number in the room's message table.
 *    Attr (+3, u8): Message attribute bits; the handler passes Attr | 0x300 to Mess_set. 0 in 1134
 *        of 1148 retail uses.
 *    Stop_data (+4, u16): High 16 bits of the stop-flag mask: it is OR'd (shifted left 16) into
 *        G.Stop_flg and passed to Mess_set; retail values are 0 (554), 0xFFFF (403), 0xFF00, 0xEFFF
 *        and 0xEF00.
 *
 *  Notes:
 *    - Normally followed by Wsleep/Wsleeping to wait for the message to finish.
 */
void Message_on(int Mess_no, int Attr, int Stop_data);

/*
 *  0x2C  Aot_set
 *
 *  Length: 20 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X, +8 s16 Z, +10 u16 W, +12 u16 D, +14 u16 Data0, +16 u16 Data1, +18 u16 Data2
 *  Handler: Aot_set (SCE1.C); retail call sites: 1440
 *
 *  Creates (or replaces) an AOT trigger box in slot Aot.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X (+6, s16): box corner X, signed world units (relative to the parent when Super bit 7 is
 *        set).
 *    Z (+8, s16): box corner Z, signed world units.
 *    W (+10, u16): box width along X, unsigned world units.
 *    D (+12, u16): box depth along Z, unsigned world units.
 *    Data0 (+14, u16): Payload word 0 (Id-specific): SCE_MESSAGE Mess_no, SCE_EVENT Task_level,
 *        SCE_FLAG_CHG flag bank, SCE_WATER water value (stored in the work's Water), SCE_MOVE X
 *        displacement, SCE_SAVE save-area number (stored in Save_area; Sce_Save, SCE_AT.C),
 *        SCE_ITEMBOX lid object number (Ibox_Futa_no; Sce_Itembox), SCE_DAMAGE enemy hit routine
 *        (becomes Routine_1; Sce_Damage), SCE_HIKIDASHI key flag number in Key_flg (Sce_Hikidashi),
 *        SCE_WINDOWS low part of the window number (low byte; Sce_Windows). SCE_STATUS has no
 *        payload. Constants: group FLAG_BANK when Id is SCE_FLAG_CHG (SCENARIO.H).
 *    Data1 (+16, u16): Payload word 1 (Id-specific): SCE_MESSAGE Attr (the handler adds 0x300 before
 *        calling Mess_set), SCE_EVENT (Evt_no << 8) | 0x18, SCE_FLAG_CHG bit, SCE_MOVE Y offset,
 *        SCE_ITEMBOX tpage (St.Itembox_tpage), SCE_DAMAGE damage subtracted from the entity's Life,
 *        SCE_HIKIDASHI number of the SCE_ITEM AOT inside the drawer, SCE_WINDOWS high part of the
 *        window number (low byte; window number = high * 16 + low). Constants: as the Bit of Ck
 *        when Id is SCE_FLAG_CHG.
 *    Data2 (+18, u16): Payload word 2 (Id-specific): SCE_MESSAGE Stop_data (retail 0xFFFF; the
 *        handler shifts it left by 16), SCE_FLAG_CHG 0 = clear / nonzero = set, SCE_MOVE Z offset,
 *        SCE_HIKIDASHI cut number passed to Cut_change. Constants: group SET_OP when Id is SCE_FLAG_CHG
 *        (SCD_DEF.H).
 *
 *  Notes:
 *    - The 18 script bytes from +2 become the AOT record in place: Id, Type, nFloor, Super, X, Z,
 *      W, D, Data[3]. Use Aot_reset to change Id/Type/Data later.
 */
void Aot_set(int Aot, int Id, int Type, int nFloor, int Super, int X, int Z, int W, int D, int Data0, int Data1, int Data2);

/*
 *  0x2D  Obj_model_set
 *
 *  Length: 38 bytes. Layout: opcode byte, +1 u8 Om_no, +2 u8 Id, +3 u8 Cc_ctr, +4 u8 Cc_wait, +5 u8
 *      Cc_num, +6 u8 nFloor, +7 u8 Super, +8 u16 Type, +10 u16 Be_flg, +12 s16 Attribute, +14 s16
 *      Pos_x, +16 s16 Pos_y, +18 s16 Pos_z, +20 s16 Cdir_x, +22 s16 Cdir_y, +24 s16 Cdir_z, +26 s16
 *      Ofs_x, +28 s16 Ofs_y, +30 s16 Ofs_z, +32 s16 At_w, +34 s16 At_h, +36 s16 At_d
 *  Handler: Obj_model_set (SCE1.C); retail call sites: 1740
 *
 *  Initialises an object-model slot (G.Ob_model[Om_no]) with its model, transform and collision
 *  box.
 *
 *  Parameters:
 *    Om_no (+1, u8): Object model slot 0-31; the TMD comes from the room's pOmodel[Om_no] entry
 *        (the slot is disabled when that entry points at the room itself).
 *    Id (+2, u8): Object Id stored in G.Ob_model[Om_no].Id (NORMAL_OM 0, MIZU 1 water,
 *        OM_BOX 2 pushable box). Constants: NORMAL_OM, MIZU, OM_BOX (SCENARIO.H).
 *    Cc_ctr (+3, u8): Colour-change control byte; when bits 6-7 are nonzero (retail 0x82) a Cc_work
 *        slot is created with Cc_ctr, Cc_wait and Cc_num. 0 otherwise. Constants: COL_CHG, TC_LOOP
 *        (SCENARIO.H).
 *    Cc_wait (+4, u8): Colour-change wait value (only used when Cc_ctr bits 6-7 are set).
 *    Cc_num (+5, u8): Colour-change number/colour index (only used when Cc_ctr bits 6-7 are set).
 *    nFloor (+6, u8): Floor level; stored in the model's nFloor.
 *    Super (+7, u8): Parent selector: bits 6-7 = 00 world, 0x40 player matrix, 0x80 G.pEnemy[n]
 *        matrix, 0xC0 G.Ob_model[n] matrix (n = bits 0-5). Constants:
 *        ON_WORLD .. ON_OM, optionally | number (SCENARIO.H).
 *    Type (+8, u16): Model Type word stored in G.Ob_model[Om_no].Type.
 *    Be_flg (+10, u16): OM_* Be_flg bits. OM_ENABLED is OR'd in automatically. Constants: the
 *        Be_flg bits OM_ENABLED .. OM_SLOT_FREED, OR'ed together (SCENARIO.H).
 *    Attribute (+12, s16): Attribute bits; OM_DISABLED_2 (0x20) clears OM_ENABLED again.
 *        Constants: the Attribute bits SEMI_ON .. OM_DISABLED_2, OR'ed together
 *        (SCENARIO.H).
 *    Pos_x (+14, s16): Model position X, signed.
 *    Pos_y (+16, s16): Model position Y, signed (negative = up).
 *    Pos_z (+18, s16): Model position Z, signed.
 *    Cdir_x (+20, s16): Model rotation X, signed, 4096 per turn.
 *    Cdir_y (+22, s16): Model rotation Y, signed, 4096 per turn (0x400 = 90 degrees).
 *    Cdir_z (+24, s16): Model rotation Z, signed, 4096 per turn.
 *    Ofs_x (+26, s16): Collision box centre offset X, signed.
 *    Ofs_y (+28, s16): Collision box centre offset Y, signed.
 *    Ofs_z (+30, s16): Collision box centre offset Z, signed.
 *    At_w (+32, s16): Collision box width, signed.
 *    At_h (+34, s16): Collision box height, signed.
 *    At_d (+36, s16): Collision box depth, signed.
 *
 *  Notes:
 *    - 38 bytes. If the slot's Be_flg is already nonzero the handler clears it to 0 instead of
 *      enabling the model.
 */
void Obj_model_set(int Om_no, int Id, int Cc_ctr, int Cc_wait, int Cc_num, int nFloor, int Super, int Type, int Be_flg, int Attribute, int Pos_x, int Pos_y, int Pos_z, int Cdir_x, int Cdir_y, int Cdir_z, int Ofs_x, int Ofs_y, int Ofs_z, int At_w, int At_h, int At_d);

/*
 *  0x2E  Work_set
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Work_type, +2 s8 Work_no
 *  Handler: Work_set (SCE1.C); retail call sites: 5722
 *
 *  Selects the work area (player, sub-player, enemy, object or door) that the following Pos_set,
 *  Dir_set, Speed_set, Member_*, Plc_* and Add_speed opcodes act on, and clears the task's twelve
 *  speed values.
 *
 *  Parameters:
 *    Work_type (+1, u8): work kind: 1 PLAYER (G.pEnemy[0]), 2 SUB_PLAYER (G.pEnemy[1]), 3 ENEMY
 *        (G.pEnemy[Work_no + 2]), 4 OBJECT (G.Ob_model[Work_no]), 5 DOOR (pDwork[Work_no]). Other
 *        values leave pWork unchanged. Constants: group WORK_KIND (SCENARIO.H).
 *    Work_no (+2, s8): Enemy, object or door number (signed byte); ignored for types 1 and 2. For
 *        enemies it is the Sce_em_set Em_no.
 */
void Work_set(int Work_type, int Work_no);

/*
 *  0x2F  Speed_set
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Spd_type, +2 u16 Num
 *  Handler: Speed_set (SCE1.C); retail call sites: 1810
 *
 *  Writes one of the task's twelve velocity registers (consumed by Add_speed and Add_aspeed).
 *
 *  Parameters:
 *    Spd_type (+1, u8): speed register: 0-2 speed X/Y/Z, 3-5 rotation speed X/Y/Z (added to Cdir), 6-8
 *        speed acceleration X/Y/Z (added to speed by Add_aspeed), 9-11 rotation acceleration X/Y/Z.
 *        Constants: group SPEED (SCENARIO.H).
 *    Num (+2, u16): Value, stored as a signed 16 bit.
 *
 *  Notes:
 *    - Add_speed does Pos += Spd, Cdir += Dspd, Add_aspeed does Spd += Aspd, Dspd += Adspd.
 */
void Speed_set(int Spd_type, int Num);

/*
 *  0x30  Add_speed
 *
 *  Length: 1 byte
 *  Handler: Add_speed (SCE1.C); retail call sites: 1082
 *
 *  Adds the speed registers to the current work: Pos_x/y/z += Spd_x/y/z, Cdir_x/y/z += Dspd_x/y/z.
 */
void Add_speed(void);

/*
 *  0x31  Add_aspeed
 *
 *  Length: 1 byte
 *  Handler: Add_aspeed (SCE1.C); retail call sites: 402
 *
 *  Adds the acceleration registers: Spd_x/y/z += Aspd_x/y/z, Dspd_x/y/z += Adspd_x/y/z.
 */
void Add_aspeed(void);

/*
 *  0x32  Pos_set
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 s16 Pos_x, +4 s16 Pos_y, +6 s16 Pos_z
 *  Handler: Pos_set (SCE1.C); retail call sites: 1673
 *
 *  Sets the current work's position.
 *
 *  Parameters:
 *    Pos_x (+2, s16): world position X, signed.
 *    Pos_y (+4, s16): world position Y (negative = up), signed.
 *    Pos_z (+6, s16): world position Z, signed.
 *
 *  Notes:
 *    - Layout 32 00 x(2) y(2) z(2); byte +1 is implicit.
 */
void Pos_set(int Pos_x, int Pos_y, int Pos_z);

/*
 *  0x33  Dir_set
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 s16 Cdir_x, +4 s16 Cdir_y, +6 s16 Cdir_z
 *  Handler: Dir_set (SCE1.C); retail call sites: 572
 *
 *  Sets the current work's rotation.
 *
 *  Parameters:
 *    Cdir_x (+2, s16): rotation about X (4096 units per full turn), signed.
 *    Cdir_y (+4, s16): rotation about Y (heading; 4096 units per full turn), signed.
 *    Cdir_z (+6, s16): rotation about Z (4096 units per full turn), signed.
 *
 *  Notes:
 *    - Layout 33 00 x(2) y(2) z(2).
 */
void Dir_set(int Cdir_x, int Cdir_y, int Cdir_z);

/*
 *  0x34  Member_set
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Member, +2 s16 Num
 *  Handler: Member_set (SCE1.C); retail call sites: 2400
 *
 *  Writes a constant into one member of the current work area.
 *
 *  Parameters:
 *    Member (+1, u8): member number 0-43 (Be_flg halves, Routine_0-3, Id, Type, At_obj_no,
 *        At_sce_no, Attribute, Pos, Cdir, nFloor, Status_flg, Ground, Dest_x/z, Sce_flg,
 *        Sce_free0-3, Spd, Hokan_flg, Atd offsets and sizes, Parts0_pos_y, Sca_old_x/z, Free[1]
 *        halves, Damage_cnt).
 *        Values above 43 are ignored. Constants: group MEMBER (SCENARIO.H).
 *    Num (+2, s16): Value, signed 16 bit, truncated to the member's width.
 */
void Member_set(int Member, int Num);

/*
 *  0x35  Member_set2
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Member, +2 u8 Flag
 *  Handler: Member_set2 (SCE1.C); retail call sites: 2886
 *
 *  Writes scenario variable Flag into a member of the current work area.
 *
 *  Parameters:
 *    Member (+1, u8): member number, as in Member_set. Constants: group MEMBER (SCENARIO.H).
 *    Flag (+2, u8): Source scenario variable number. Constants: group SCE_VAR (SCD_DEF.H).
 *
 *  Notes:
 *    - 3 bytes, followed by a Nop in retail.
 */
void Member_set2(int Member, int Flag);

/*
 *  0x36  Se_on
 *
 *  Length: 12 bytes. Layout: opcode byte, +1 u8 VAB, +2 s16 EDT, +4 s16 Work_type, +6 s16 Pos_x, +8
 *      s16 Pos_y, +10 s16 Pos_z
 *  Handler: Se_on (SCE2.C); retail call sites: 1598
 *
 *  Plays sound effect number EDT from VAB bank VAB at a position (world point or relative to a
 *  work).
 *
 *  Parameters:
 *    VAB (+1, u8): Sound bank: SND_DOOR 0, SND_ARMS 1, SND_ROOM 2, SND_ENEM 3, SND_CORE 4.
 *        Constants: SND_* (SCENARIO.H).
 *    EDT (+2, s16): Low byte = sound effect number inside the bank (EDT table entry), high byte =
 *        3D flag passed to Snd_se_stad (nonzero = positional). E.g. 0x10A = effect 10 with 3D flag
 *        1. Constants: ON << 8 (the 3D flag).
 *    Work_type (+4, s16): Low byte = what the position is relative to (NO_WK 0 =
 *        absolute point, 1 player, 2 sub-player, 3 enemy, 4 object), high byte = enemy/object
 *        number. E.g. 0x0404 = object 4. Constants: group WORK_KIND | (number << 8) (SCENARIO.H).
 *    Pos_x (+6, s16): Offset X, added to the referenced work's X (signed).
 *    Pos_y (+8, s16): Offset Y, added to the referenced work's Y (signed).
 *    Pos_z (+10, s16): Offset Z, added to the referenced work's Z (signed).
 *
 *  Notes:
 *    - 12 bytes. The handler has no case for kinds above 4 (WORK_TYPE_DOOR, body parts) and then
 *      reads the origin through an unassigned work pointer; retail never uses them.
 */
void Se_on(int VAB, int EDT, int Work_type, int Pos_x, int Pos_y, int Pos_z);

/*
 *  0x37  Sca_id_set
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Col_no, +2 u16 Id
 *  Handler: Sca_id_set (SCE2.C); retail call sites: 530
 *
 *  Changes the Id of a room collision record: Id = (old & 0x7F) | (Id & 0xFF80).
 *
 *  Parameters:
 *    Col_no (+1, u8): Collision record number within the room's SCA table; the handler adds 1
 *        (record 0 is the table header).
 *    Id (+2, u16): New Id bits; only bits 7-15 are used (the low 7 bits of the existing Id are
 *        preserved).
 */
void Sca_id_set(int Col_no, int Id);

/*
 *  0x38  Flr_set
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Flr_no, +2 u8 OnOff
 *  Handler: Flr_set (SCE2.C); retail call sites: 56
 *
 *  Turns a room floor entry on or off by clearing or setting its disable bit (0x80 of the flag
 *  word).
 *
 *  Parameters:
 *    Flr_no (+1, u8): Floor entry number in the room's floor table; numbers outside the table are
 *        ignored.
 *    OnOff (+2, u8): 1 clears the 0x80 bit, any other value sets it. Constants: OFF, ON
 *        (SCD_DEF.H).
 */
void Flr_set(int Flr_no, int OnOff);

/*
 *  0x39  Dir_ck
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 s16 Vec_x, +4 s16 Vec_z, +6 s16 Add_dir
 *  Handler: Dir_ck (SCE1.C); retail call sites: 4
 *
 *  Tests whether the current work is already facing the world point (Vec_x, Vec_z): true when its
 *  heading Cdir_y is within Add_dir to either side of the direction to that point (Goto00_ck
 *  returns 0).
 *
 *  Parameters:
 *    Vec_x (+2, s16): Target X, signed world units.
 *    Vec_z (+4, s16): Target Z, signed world units.
 *    Add_dir (+6, s16): Turn step in 4096-per-turn angle units; the tolerance window is 2 * Add_dir
 *        wide, centred on the target direction (retail 64-350).
 *
 *  Notes:
 *    - Layout 39 00 x(2) z(2) dir(2). In retail the operands are usually patched at run time by the
 *      Work_copy terms that precede it in the same condition.
 */
int Dir_ck(int Vec_x, int Vec_z, int Add_dir);

/*
 *  0x3A  Sce_espr_on
 *
 *  Length: 16 bytes. Layout: opcode byte, +1 const 00, +2 u8 Esp_id, +3 u8 Esp_dt, +4 u8 Work_kind,
 *      +5 s8 Work_no, +6 u16 Mag_late, +8 s16 Svec_x, +10 s16 Svec_y, +12 s16 Svec_z, +14 s16 Dir_y
 *  Handler: Sce_espr_on (SCE2.C); retail call sites: 2059
 *
 *  Creates an ESP sprite effect attached to a work matrix (Esp_call).
 *
 *  Parameters:
 *    Esp_id (+2, u8): ESP effect number (bits 24-31 of the Esp_call flag word); selects the effect,
 *        e.g. ESP19.EFF.
 *    Esp_dt (+3, u8): Effect type byte, bits 16-23 of the Esp_call flag word: its low 3 bits select
 *        the move table of effect Esp_id, the upper 5 bits offset the CLUT.
 *    Work_kind (+4, u8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND for a whole body, or PL_PARTS_WK, SPL_PARTS_WK,
 *        EM_PARTS_WK | part index (SCENARIO.H).
 *    Work_no (+5, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 *    Mag_late (+6, u16): Low 16 bits of the Esp_call flag word, stored as the effect's Mag (its size
 *        value).
 *    Svec_x (+8, s16): effect offset X relative to the attached matrix, signed.
 *    Svec_y (+10, s16): effect offset Y relative to the attached matrix, signed.
 *    Svec_z (+12, s16): effect offset Z relative to the attached matrix, signed.
 *    Dir_y (+14, s16): effect heading (Esp_call direction argument), signed, 4096 units per turn.
 *
 *  Notes:
 *    - Layout 3A 00 id dt kind no mv(2) vx vy vz dir: flag word = Esp_id << 24 | Esp_dt << 16 |
 *      Mag_late. Work_kind 0 (world matrix) in 1846 of them.
 */
void Sce_espr_on(int Esp_id, int Esp_dt, int Work_kind, int Work_no, int Mag_late, int Svec_x, int Svec_y, int Svec_z, int Dir_y);

/*
 *  0x3B  Door_aot_set
 *
 *  Length: 32 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X, +8 s16 Z, +10 u16 W, +12 u16 D, +14 s16 Next_pos_x, +16 s16 Next_pos_y, +18
 *      s16 Next_pos_z, +20 s16 Next_cdir_y, +22 u8 Next_stage, +23 u8 Next_room, +24 u8 Next_cut,
 *      +25 u8 Next_nfloor, +26 u8 Dtex_type, +27 u8 Door_type, +28 u8 Knock_type, +29 u8 Key_id,
 *      +30 u8 Key_type, +31 u8 Free
 *  Handler: Door_aot_set (SCE1.C); retail call sites: 1105
 *
 *  Creates a door AOT (Id SCE_DOOR) with the destination room and key information.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X (+6, s16): box corner X, signed world units (relative to the parent when Super bit 7 is
 *        set).
 *    Z (+8, s16): box corner Z, signed world units.
 *    W (+10, u16): box width along X, unsigned world units.
 *    D (+12, u16): box depth along Z, unsigned world units.
 *    Next_pos_x (+14, s16): player X in the destination room, signed world units.
 *    Next_pos_y (+16, s16): player Y in the destination room, signed world units.
 *    Next_pos_z (+18, s16): player Z in the destination room, signed world units.
 *    Next_cdir_y (+20, s16): player heading in the destination room (4096 units per turn, 0x400 = a
 *        quarter turn).
 *    Next_stage (+22, u8): destination stage, zero based (0 = ST1, 1 = ST2 ...), taken modulo 9.
 *    Next_room (+23, u8): destination room number within the stage.
 *    Next_cut (+24, u8): destination camera cut number.
 *    Next_nfloor (+25, u8): destination floor level (world Y = Next_nfloor * -1800).
 *    Dtex_type (+26, u8): door texture/sound set (Dinfo[] index, DO2 file) loaded for the door-open
 *        scene. Constants: HASIGO (SCENARIO.H).
 *    Door_type (+27, u8): door style from SCENARIO.H (0 NORMAL .. 6 NO_DOOR, 0x80 NOBU2).
 *        Constants: NORMAL .. NO_DOOR, | NOBU2 (SCENARIO.H).
 *    Knock_type (+28, u8): knock sound type by its name; no engine code reads the byte. 0 in all
 *        retail uses.
 *    Key_id (+29, u8): bit 7 set = the door needs a key flag; bits 0-5 = bit number in
 *        G.SaveData.Key_flg that records "unlocked". 0 = never locked. Constants:
 *        DOOR_LOCK | number (SCENARIO.H).
 *    Key_type (+30, u8): item Id of the key consumed to unlock (an item number), or
 *        ID_UTIKAGI_O 0xFE (unlockable from this side without a key) or
 *        ID_UTIKAGI_C 0xFF (locked from the other side). Ignored while Key_id bit 7 is
 *        clear or the flag is already set. Constants: DOOR_KEY_TYPE_NONE, ID_UTIKAGI_O,
 *        ID_UTIKAGI_C (SCENARIO.H); other values are item ids.
 *    Free (+31, u8): unused pad byte; 0 in all retail uses, stored verbatim.
 *
 *  Notes:
 *    - 32 bytes. The first fourteen bytes match Aot_set; the rest give the player's arrival in the
 *      next room and the lock data.
 */
void Door_aot_set(int Aot, int Id, int Type, int nFloor, int Super, int X, int Z, int W, int D, int Next_pos_x, int Next_pos_y, int Next_pos_z, int Next_cdir_y, int Next_stage, int Next_room, int Next_cut, int Next_nfloor, int Dtex_type, int Door_type, int Knock_type, int Key_id, int Key_type, int Free);

/*
 *  0x3C  Cut_auto
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 OnOff
 *  Handler: Cut_auto (SCE1.C); retail call sites: 426
 *
 *  Turns automatic camera cut switching on or off.
 *
 *  Parameters:
 *    OnOff (+1, u8): 1 clears STAT_CAM_LOCK (cuts follow the player automatically again); any other
 *        value sets it (cut locked, as Cut_chg does). Constants: OFF, ON (SCD_DEF.H).
 */
void Cut_auto(int OnOff);

/*
 *  0x3D  Member_copy
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 s8 Flag, +2 s8 Member
 *  Handler: Member_copy (SCE1.C); retail call sites: 3098
 *
 *  Copies a member of the current work area into a scenario variable (variable[Flag] = member
 *  Member).
 *
 *  Parameters:
 *    Flag (+1, s8): Destination scenario variable number (signed byte in the handler). Constants:
 *        group SCE_VAR (SCD_DEF.H).
 *    Member (+2, s8): member number (signed byte in the handler). Constants: group MEMBER
 *        (SCENARIO.H).
 *
 *  Notes:
 *    - 3 bytes, followed by a Nop in retail.
 */
void Member_copy(int Flag, int Member);

/*
 *  0x3E  Member_cmp
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Member, +3 u8 Operator, +4 s16 Num
 *  Handler: Member_cmp (SCE1.C); retail call sites: 486
 *
 *  Compares a member of the current work area with a constant: member OP Num.
 *
 *  Parameters:
 *    Member (+2, u8): member number 0-43. Constants: group MEMBER (SCENARIO.H).
 *    Operator (+3, u8): comparison (0 EQ .. 6 AND). Constants: group CMP (SCENARIO.H).
 *    Num (+4, s16): Constant, signed 16 bit.
 *
 *  Notes:
 *    - Layout 3E 00 member op num(2).
 */
int Member_cmp(int Member, int Operator, int Num);

/*
 *  0x3F  Plc_motion
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Routine_1, +2 u8 Move_no, +3 u8 Sce_flg
 *  Handler: Plc_motion (SCE2.C); retail call sites: 2209
 *
 *  Starts a scripted motion on the current work: sets Routine_0 = 4 (script control) and Routine_1
 *  = the motion routine, clears Move_cnt and Sce_free0/1.
 *
 *  Parameters:
 *    Routine_1 (+1, u8): Script routine, group PLC_ROUTINE of SCENARIO.H (0-3 motion playback, 4 walk, 5 run,
 *        6 idle ...). Stored as the work's Routine_1; Routine_0 is forced to 4 and Routine_2 and
 *        Routine_3 to 0. Constants: group PLC_ROUTINE (SCENARIO.H).
 *    Move_no (+2, u8): Motion (animation) number stored in Move_no.
 *    Sce_flg (+3, u8): Initial Sce_flg value (byte). Constants: the Sce_flg bits
 *        (R_LOCK .. SCE_FLG_SPD_INIT), OR'ed together (SCD_DEF.H).
 */
void Plc_motion(int Routine_1, int Move_no, int Sce_flg);

/*
 *  0x40  Plc_dest
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 u8 Routine_1, +3 u8 Set_flg_no, +4 s16
 *      Dest_x, +6 s16 Dest_z
 *  Handler: Plc_dest (SCE2.C); retail call sites: 658
 *
 *  Orders the current work to walk/run to a world point: sets Routine_0 = 4 and Routine_1, clears
 *  Sce_flg and Sce_free1, loads Sce_free0 from column 1 of the Subpl_* table of the routine, and
 *  stores the point in Dest_x/z and Sce_free2/3. The Routine bytes are not rewritten when the old
 *  Sce_flg has SCE_FLG_LOOP_ON and Routine_1 already holds the routine.
 *
 *  Parameters:
 *    Routine_1 (+2, u8): Movement routine, group PLC_ROUTINE (4/0x12 walk, 5 run, 7 backward, 8 slow backward,
 *        9 turn); stored as Routine_1 with Routine_0 forced to 4. Constants: group PLC_ROUTINE
 *        (SCENARIO.H).
 *    Set_flg_no (+3, u8): Stored verbatim in the work's Set_flg_no.
 *    Dest_x (+4, s16): Destination X, signed.
 *    Dest_z (+6, s16): Destination Z, signed.
 *
 *  Notes:
 *    - Layout 40 00 routine setflg x(2) z(2).
 */
void Plc_dest(int Routine_1, int Set_flg_no, int Dest_x, int Dest_z);

/*
 *  0x41  Plc_neck
 *
 *  Length: 10 bytes. Layout: opcode byte, +1 u8 Neck_flg, +2 s16 Neck_point_x, +4 s16 Neck_point_y,
 *      +6 s16 Neck_point_z, +8 s16 Free
 *  Handler: Plc_neck (SCE2.C); retail call sites: 1734
 *
 *  Controls where the current work's head looks.
 *
 *  Parameters:
 *    Neck_flg (+1, u8): Neck mode: 0 FRONT, 1 COORD (look at the point), 2 ANGLE, 3 YES
 *        (nod), 4 NO (shake), 5 TRACK (follow a work: Neck_point_x = work type, Neck_point_y =
 *        enemy number), 6 AUTO (Neck_flg = 0). NECK_FREE 7 and NECK_INIT 8 have no handler
 *        case. Constants: NECK_* (SCENARIO.H).
 *    Neck_point_x (+2, s16): Mode 1: look-at point X. Mode 5: work type. Modes 3 and 4: swing
 *        count. Modes 0, 2 and 6 do not use it.
 *    Neck_point_y (+4, s16): Mode 1: look-at point Y. Mode 5: enemy number. Mode 2: yaw relative
 *        to the body, 4096 units per turn. Modes 3 and 4: overwritten with the swing goal.
 *    Neck_point_z (+6, s16): Mode 1: look-at point Z. Mode 2: pitch. Modes 3 and 4: must be 0; the
 *        neck code sets it to 1 when the swing starts.
 *    Free (+8, s16): Not padding. Stored in the part-8 (neck) Free[6] bytes as the scripted turn
 *        steps: low byte yaw, high byte pitch (used while NECK_FLG_SCE_SPEED is set).
 *
 *  Notes:
 *    - 10 bytes.
 */
void Plc_neck(int Neck_flg, int Neck_point_x, int Neck_point_y, int Neck_point_z, int Free);

/*
 *  0x42  Plc_ret
 *
 *  Length: 1 byte
 *  Handler: Plc_ret (SCE2.C); retail call sites: 251
 *
 *  Gives the current work back to its own AI: Routine_0 = 1 (others 0), Neck_flg = 0 and Type bits
 *  12 and 14 cleared (all of bits 12-15 when the work's Id is below 0x10).
 */
void Plc_ret(void);

/*
 *  0x43  Plc_flg
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Operator, +2 u16 Num
 *  Handler: Plc_flg (SCE2.C); retail call sites: 77
 *
 *  Modifies the current work's Sce_flg.
 *
 *  Parameters:
 *    Operator (+1, u8): PLC_FLG_*: 0 OR, 1 EQUAL (assign), 2 XOR. Constants: PLC_FLG_*
 *        (SCENARIO.H).
 *    Num (+2, u16): Mask/value, 16 bit unsigned. Constants: the Sce_flg bits (R_LOCK ..
 *        SCE_FLG_SPD_INIT), OR'ed together (SCD_DEF.H).
 */
void Plc_flg(int Operator, int Num);

/*
 *  0x44  Sce_em_set
 *
 *  Length: 22 bytes. Layout: opcode byte, +1 const 00, +2 s8 Em_no, +3 u8 Id, +4 u16 Type, +6 u8
 *      nFloor, +7 u8 Sound_flg, +8 u8 Model_type, +9 u8 Em_set_flg, +10 s16 Pos_x, +12 s16 Pos_y,
 *      +14 s16 Pos_z, +16 s16 Cdir_y, +18 s16 Motion, +20 s16 Ctr_flg
 *  Handler: Sce_em_set (SCE2.C); retail call sites: 1899
 *
 *  Spawns an enemy (or sets up the sub-player slot) unless its spawn flag is already set.
 *
 *  Parameters:
 *    Em_no (+2, s8): Enemy slot number: stored in G.pEnemy[Em_no + 2]; -1 selects the sub-player
 *        slot. This is the number later used by Work_set(EM_WK, n).
 *    Id (+3, u8): Enemy model Id (EMD file number); selects the Em_bin_load and the model/kind.
 *    Type (+4, u16): Enemy Type word stored verbatim; bit 0x4000 (EM_TYPE_SCE_FLG) locks the neck (Neck_flg =
 *        LOCK_BODY_YAW | FREEZE_PITCH | SCE_SPEED).
 *    nFloor (+6, u8): Floor level; Ground = -1800 * nFloor.
 *    Sound_flg (+7, u8): Sound bank pair number (Se_type); also tracked in Sce.Se_tmp0/Se_tmp1.
 *    Model_type (+8, u8): Model type byte. A spawn with the same Id as the previous one reuses all
 *        of its model pointers. Otherwise the model is loaded, and bit 0x80 takes the Sub0/Sub1
 *        tables from the previous spawn; the bit is cleared when the enemy kind differs.
 *    Em_set_flg (+9, u8): Spawn flag bit: the enemy is not spawned when this bit is already set in
 *        Enemy_flg (stage 0-2) or Enemy_flg2 (stage 3+, or STAT_SPECIAL_RUN); 0xFF = no flag,
 *        always spawn.
 *    Pos_x (+10, s16): Spawn X, signed.
 *    Pos_y (+12, s16): Spawn Y, signed.
 *    Pos_z (+14, s16): Spawn Z, signed.
 *    Cdir_y (+16, s16): Spawn heading, signed, 4096 per turn.
 *    Motion (+18, s16): Initial Timer0 value (SHORT).
 *    Ctr_flg (+20, s16): Initial Timer1 value (SHORT), copied to Sce_flg when Motion is nonzero.
 *        Constants: the Sce_flg bits (SCD_DEF.H).
 *
 *  Notes:
 *    - 22 bytes.
 */
void Sce_em_set(int Em_no, int Id, int Type, int nFloor, int Sound_flg, int Model_type, int Em_set_flg, int Pos_x, int Pos_y, int Pos_z, int Cdir_y, int Motion, int Ctr_flg);

/*
 *  0x45  Col_chg_set
 *
 *  Length: 5 bytes. Layout: opcode byte, +1 u8 Cc_ctr, +2 u8 Cc_cnt, +3 u8 Cc_wait, +4 u8 Cc_num
 *  Handler: Col_chg_set (SCE2.C); retail call sites: 2
 *
 *  Updates the colour-change slot owned by the current work (Cc_work).
 *
 *  Parameters:
 *    Cc_ctr (+1, u8): New control byte; the slot's old top two bits are OR'ed into it.
 *        Constants: TC_LOOP (SCENARIO.H).
 *    Cc_cnt (+2, u8): Counter value.
 *    Cc_wait (+3, u8): Wait value.
 *    Cc_num (+4, u8): Colour number.
 *
 *  Notes:
 *    - Does nothing when the current work has no colour-change slot.
 */
void Col_chg_set(int Cc_ctr, int Cc_cnt, int Cc_wait, int Cc_num);

/*
 *  0x46  Aot_reset
 *
 *  Length: 10 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u16 Data0, +6 u16
 *      Data1, +8 u16 Data2
 *  Handler: Aot_reset (SCE1.C); retail call sites: 1320
 *
 *  Rewrites Id, Type and the three payload words of an existing AOT slot in place.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number (signed byte in the handler).
 *    Id (+2, u8): New AOT type (group SCE_ID); SCE_NOTHING 0 disables the trigger. Constants:
 *        trigger area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): New trigger flags; SCE_POINT4 (0x80) of the old Type is preserved. Constants:
 *        SAT_AUTO .. SCE_POINT4, OR'ed together (SCENARIO.H).
 *    Data0 (+4, u16): New payload word 0 (see Aot_set). Constants: group FLAG_BANK when Id is SCE_FLAG_CHG
 *        (SCENARIO.H).
 *    Data1 (+6, u16): New payload word 1. Constants: as the Bit of Ck when Id is SCE_FLAG_CHG.
 *    Data2 (+8, u16): New payload word 2. Constants: group SET_OP when Id is SCE_FLAG_CHG (SCD_DEF.H).
 */
void Aot_reset(int Aot, int Id, int Type, int Data0, int Data1, int Data2);

/*
 *  0x47  Aot_on
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Aot
 *  Handler: Aot_on (SCE1.C); retail call sites: 347
 *
 *  Runs the AOT in slot Aot immediately, as if its trigger had fired (calls its Id handler with its
 *  data).
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]) of an AOT created earlier by one of the
 *        Aot_set opcodes. The handler makes it the current AOT (pCAot) and calls
 *        Sce_at_jump_tbl[Id] with the data part of the record (the W field for a SCE_POINT4 AOT).
 */
void Aot_on(int Aot);

/*
 *  0x48  Super_set
 *
 *  Length: 16 bytes. Layout: opcode byte, +1 const 00, +2 u8 Work_type, +3 u8 Work_no, +4 s16
 *      Pos_x, +6 s16 Pos_y, +8 s16 Pos_z, +10 s16 Cdir_x, +12 s16 Cdir_y, +14 s16 Cdir_z
 *  Handler: Super_set (SCE1.C); retail call sites: 84
 *
 *  Parents the current work to a matrix and gives it a local position and rotation relative to that
 *  matrix.
 *
 *  Parameters:
 *    Work_type (+2, u8): Parent selector (ON_WORLD .. ON_OM): bits 6-7 = 0x00 world (identity),
 *        0x40 player, 0x80 enemy, 0xC0 object; bits 0-5 = enemy/object number n (0x82 = enemy 2).
 *        Constants: ON_WORLD .. ON_OM, optionally | number (SCENARIO.H).
 *    Work_no (+3, u8): Part selector: bit 7 set = use part matrix (bits 0-6 = part index) of the
 *        player or enemy, clear = the whole-body matrix. Constants: ON_PARTS | part number
 *        (SCENARIO.H).
 *    Pos_x (+4, s16): Local position X, signed.
 *    Pos_y (+6, s16): Local position Y, signed.
 *    Pos_z (+8, s16): Local position Z, signed.
 *    Cdir_x (+10, s16): Local rotation X, signed.
 *    Cdir_y (+12, s16): Local rotation Y, signed.
 *    Cdir_z (+14, s16): Local rotation Z, signed.
 *
 *  Notes:
 *    - 16 bytes. The handler decodes bits 6-7 as above, not bit 7 alone.
 */
void Super_set(int Work_type, int Work_no, int Pos_x, int Pos_y, int Pos_z, int Cdir_x, int Cdir_y, int Cdir_z);

/*
 *  0x49  Super_reset
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 s16 Cdir_x, +4 s16 Cdir_y, +6 s16 Cdir_z
 *  Handler: Super_reset (SCE1.C); retail call sites: 26
 *
 *  Detaches the current work from its parent matrix, keeping its world position, and sets its
 *  rotation.
 *
 *  Parameters:
 *    Cdir_x (+2, s16): rotation about X (4096 units per full turn), signed.
 *    Cdir_y (+4, s16): rotation about Y (heading; 4096 units per full turn), signed.
 *    Cdir_z (+6, s16): rotation about Z (4096 units per full turn), signed.
 */
void Super_reset(int Cdir_x, int Cdir_y, int Cdir_z);

/*
 *  0x4A  Plc_gun
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Routine_1
 *  Handler: Plc_gun (SCE2.C); retail call sites: 0
 *
 *  Sets Routine_0 = 4 and Routine_1 = the operand on the current work (Routine_2 and Routine_3 =
 *  0) and clears Sce_free0/1.
 *
 *  Parameters:
 *    Routine_1 (+1, u8): Routine number stored in Routine_1 (Routine_0 is forced to 4). Constants:
 *        group PLC_ROUTINE (SCENARIO.H).
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Plc_gun(int Routine_1);

/*
 *  0x4B  Cut_replace
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Fcut, +2 u8 Tcut
 *  Handler: Cut_replace (SCE1.C); retail call sites: 286
 *
 *  Swaps two camera cut numbers throughout the room's cut table (Fcut and Tcut columns). Then, if
 *  the table entry at G.Cccut_next now reads Fcut in its Fcut column (the test follows the swap),
 *  calls Cut_change(Tcut).
 *
 *  Parameters:
 *    Fcut (+1, u8): First cut number of the pair to swap.
 *    Tcut (+2, u8): Second cut number of the pair to swap.
 */
void Cut_replace(int Fcut, int Tcut);

/*
 *  0x4C  Sce_espr_kill
 *
 *  Length: 5 bytes. Layout: opcode byte, +1 u8 Esp_id, +2 u8 Esp_type, +3 s8 Work_kind, +4 s8
 *      Work_no
 *  Handler: Sce_espr_kill (SCE2.C); retail call sites: 213
 *
 *  Kills the ESP effects Esp_id/Esp_type attached to the matrix selected by Work_kind/Work_no
 *  (Esp_kill).
 *
 *  Parameters:
 *    Esp_id (+1, u8): ESP effect number (bits 24-31 of the Esp_call flag word); selects the effect,
 *        e.g. ESP19.EFF.
 *    Esp_type (+2, u8): effect type value passed to Esp_kill/Esp_ctrl; matches the effect type
 *        given when it was created.
 *    Work_kind (+3, s8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND for a whole body, or PL_PARTS_WK, SPL_PARTS_WK,
 *        EM_PARTS_WK | part index (SCENARIO.H).
 *    Work_no (+4, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 */
void Sce_espr_kill(int Esp_id, int Esp_type, int Work_kind, int Work_no);

/*
 *  0x4D  Door_model_set
 *
 *  Length: 22 bytes. Layout: opcode byte, +1 u8 Work_no, +2 u8 Id, +3 u8 Type, +4 u8 Be_flg, +5 u8
 *      Model_no, +6 u16 Attribute2, +8 s16 Attribute, +10 s16 Pos_x, +12 s16 Pos_y, +14 s16 Pos_z,
 *      +16 s16 Cdir_x, +18 u16 Cdir_y, +20 u16 Cdir_z
 *  Handler: Door_model_set (DOOR.C); retail call sites: 0
 *
 *  Sets up a door work slot (pDwork[Work_no]) with its model, transform and parent.
 *
 *  Parameters:
 *    Work_no (+1, u8): Door work slot number (pDwork[]).
 *    Id (+2, u8): Door work Id.
 *    Type (+3, u8): Door work Type.
 *    Be_flg (+4, u8): Door work Be_flg.
 *    Model_no (+5, u8): Door model number loaded by Door_model_init.
 *    Attribute2 (+6, u16): Flags: DOOR_ATTR2_PARENT = parent is door slot (Attribute2 &
 *        DOOR_ATTR2_PARENT_MASK), else GsWSMATRIX; DOOR_ATTR2_EXIT_SOUND = set pDoor->Sound_flg;
 *        DOOR_ATTR2_VLOOP_GATE (tested on slot 0) = keep Main.Vloop. All DOOR_ATTR2_* are in DOOR.H.
 *    Attribute (+8, s16): Door work Attribute.
 *    Pos_x (+10, s16): Door position X, signed.
 *    Pos_y (+12, s16): Door position Y, signed.
 *    Pos_z (+14, s16): Door position Z, signed.
 *    Cdir_x (+16, s16): Door rotation X, signed.
 *    Cdir_y (+18, u16): Door rotation Y, 4096 per turn (stored into a SHORT member).
 *    Cdir_z (+20, u16): Door rotation Z, 4096 per turn (stored into a SHORT member).
 *
 *  Notes:
 *    - 22 bytes. Handler is in DOOR.C. Never occurs in retail.
 */
void Door_model_set(int Work_no, int Id, int Type, int Be_flg, int Model_no, int Attribute2, int Attribute, int Pos_x, int Pos_y, int Pos_z, int Cdir_x, int Cdir_y, int Cdir_z);

/*
 *  0x4E  Item_aot_set
 *
 *  Length: 22 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X, +8 s16 Z, +10 u16 W, +12 u16 D, +14 u16 iItem, +16 u16 nItem, +18 u16
 *      Item_flg, +20 u8 Om_no, +21 u8 Action
 *  Handler: Item_aot_set (SCE1.C); retail call sites: 612
 *
 *  Creates an item pickup AOT (Id SCE_ITEM) and configures its visible model; the AOT is disabled
 *  if the item was already taken.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X (+6, s16): box corner X, signed world units (relative to the parent when Super bit 7 is
 *        set).
 *    Z (+8, s16): box corner Z, signed world units.
 *    W (+10, u16): box width along X, unsigned world units.
 *    D (+12, u16): box depth along Z, unsigned world units.
 *    iItem (+14, u16): item Id given by the pickup.
 *    nItem (+16, u16): quantity given by the pickup.
 *    Item_flg (+18, u16): bit number in G.SaveData.Item_flg (stage 0-3) or Item_flg2 (stage 4+)
 *        that records "already taken"; when set the AOT is disabled (Id forced to SCE_NOTHING) and
 *        its model is removed.
 *    Om_no (+20, u8): Ob_model slot (0-31) of the item's visible model; 0xFF or any value >= 32
 *        means no model.
 *    Action (+21, u8): pickup action stored in the model's Free0: ITEM_ACTION_NORMAL 0 stand,
 *        ITEM_ACTION_KNEEL 1 kneel, bit 1 (value 2, ITEM_ACTION_BE_FLG) additionally sets the model
 *        Be_flg to OM_SLOT_FREED (hidden). Constants: ITEM_ACTION_*, OR'ed together (SCENARIO.H).
 *
 *  Notes:
 *    - 22 bytes. Layout is Aot_set up to W/D followed by iItem, nItem, Item_flg, Om_no, Action. The
 *      flag array is Item_flg for stage 0-3 and Item_flg2 for stage 4+.
 */
void Item_aot_set(int Aot, int Id, int Type, int nFloor, int Super, int X, int Z, int W, int D, int iItem, int nItem, int Item_flg, int Om_no, int Action);

/*
 *  0x4F  Sce_key_ck
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Flag, +2 u16 Key
 *  Handler: Sce_key_ck (SCE2.C); retail call sites: 2
 *
 *  Tests the pad keys: returns Flag when a key of Key is held, Flag ^ 1 otherwise.
 *
 *  Parameters:
 *    Flag (+1, u8): Result when the key test passes: 1 = true when a key in Key is held, 0 = true
 *        when none is held.
 *    Key (+2, u16): Pad key bit mask tested against G.Key (retail 0x0020). Constants: KEY_*, OR'ed
 *        together (PAD_DEF.H).
 */
int Sce_key_ck(int Flag, int Key);

/*
 *  0x50  Sce_trg_ck
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Flag, +2 u16 Key_trg
 *  Handler: Sce_trg_ck (SCE2.C); retail call sites: 4
 *
 *  Tests the pad key triggers (new presses this frame): returns Flag when a key of Key_trg was just
 *  pressed, Flag ^ 1 otherwise.
 *
 *  Parameters:
 *    Flag (+1, u8): 1 = true on a new press, 0 = true when none was pressed.
 *    Key_trg (+2, u16): Pad key bit mask tested against G.Key_trg (retail 0x1000 or 0x3000).
 *        Constants: KEY_*, OR'ed together (PAD_DEF.H).
 */
int Sce_trg_ck(int Flag, int Key_trg);

/*
 *  0x51  Sce_bgm_control
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Work_no, +2 u8 Op, +3 u8 Data0, +4 u8 Data1, +5 u8
 *      Data2
 *  Handler: Sce_bgm_control (SCE2.C); retail call sites: 2068
 *
 *  BGM channel command: packs its five bytes into one code word for Snd_bgm_ctr (channel << 28 |
 *  command << 24 | program << 16 | volume << 8 | pan).
 *
 *  Parameters:
 *    Work_no (+1, u8): BGM channel: 0 BGM_MAIN, 1 BGM_SUB0, 2 BGM_SUB1. Constants: BGM_MAIN,
 *        BGM_SUB0, BGM_SUB1 (SCENARIO.H).
 *    Op (+2, u8): Command: 0 BGM_NOP, 1 BGM_START, 2 BGM_STOP, 3 BGM_RESTART, 4 BGM_PAUSE, 5
 *        BGM_FADEOUT. Constants: BGM_NOP .. BGM_FADEOUT (SCENARIO.H).
 *    Data0 (+3, u8): Program selector for the volume/pan below: 0 = master (MAIN_VOL), n =
 *        program n - 1 (PROG0_VOL ...). Constants: MAIN_VOL, PROG0_VOL .. PROG2_VOL,
 *        BGM_PROG_4 (SCENARIO.H).
 *    Data1 (+4, u8): Volume + 1 (0 = leave the volume unchanged), 0x5A in many retail uses.
 *    Data2 (+5, u8): Pan + 1 (0 = leave the pan unchanged).
 *
 *  Notes:
 *    - Retail has Op 0..5 and Data0 up to 0x5A in one case (not only 0-3).
 */
void Sce_bgm_control(int Work_no, int Op, int Data0, int Data1, int Data2);

/*
 *  0x52  Sce_espr_control
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Esp_id, +2 u8 Esp_type, +3 u8 Esp_rtn, +4 s8
 *      Work_kind, +5 s8 Work_no
 *  Handler: Sce_espr_control (SCE2.C); retail call sites: 0
 *
 *  Sets Routine0 of every ESP effect that has effect number Esp_id, type Esp_type and the matrix
 *  selected by Work_kind/Work_no (Esp_ctrl).
 *
 *  Parameters:
 *    Esp_id (+1, u8): ESP effect number (bits 24-31 of the Esp_call flag word); selects the effect,
 *        e.g. ESP19.EFF.
 *    Esp_type (+2, u8): effect type value passed to Esp_kill/Esp_ctrl; matches the effect type
 *        given when it was created.
 *    Esp_rtn (+3, u8): Routine number passed (as USHORT) to Esp_ctrl.
 *    Work_kind (+4, s8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND for a whole body, or PL_PARTS_WK, SPL_PARTS_WK,
 *        EM_PARTS_WK | part index (SCENARIO.H).
 *    Work_no (+5, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Sce_espr_control(int Esp_id, int Esp_type, int Esp_rtn, int Work_kind, int Work_no);

/*
 *  0x53  Sce_fade_set
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Work_no, +2 u8 Hrate, +3 u8 Mask_rgb, +4 s16 Add
 *  Handler: Sce_fade_set (SCE2.C); retail call sites: 181
 *
 *  Starts a screen fade on fade channel Work_no.
 *
 *  Parameters:
 *    Work_no (+1, u8): Fade channel index (Main.Fade[]).
 *    Hrate (+2, u8): Fade rate (Hrate). Constants: FADE_BLEND_* (SCENARIO.H).
 *    Mask_rgb (+3, u8): Colour mask: bit 2 = red, bit 1 = green, bit 0 = blue (FADE_MASK_RED 4,
 *        GREEN 2, BLUE 1); retail 7. Constants: FADE_MASK_*, OR'ed together (SCENARIO.H).
 *    Add (+4, s16): Value added to the fade level Kido every frame (tile brightness is Kido >> 7;
 *        a negative Kido means finished). Negative: Kido starts at Add - 0x8000 wrapped to 16 bits,
 *        near the top, and counts down. Zero or positive: Kido starts at 0.
 */
void Sce_fade_set(int Work_no, int Hrate, int Mask_rgb, int Add);

/*
 *  0x54  Sce_espr3d_on
 *
 *  Length: 22 bytes. Layout: opcode byte, +1 const 00, +2 u8 Esp_id, +3 u8 Esp_dt, +4 s8 Work_kind,
 *      +5 s8 Work_no, +6 u16 Mag_late, +8 s16 Svec_x, +10 s16 Svec_y, +12 s16 Svec_z, +14 s16 Dsv_x,
 *      +16 s16 Dsv_y, +18 s16 Dsv_z, +20 s16 Dir_y
 *  Handler: Sce_espr3d_on (SCE2.C); retail call sites: 704
 *
 *  Creates a 3D-path ESP effect between two points relative to a matrix (Esp_call3D).
 *
 *  Parameters:
 *    Esp_id (+2, u8): ESP effect number (bits 24-31 of the Esp_call flag word); selects the effect,
 *        e.g. ESP19.EFF.
 *    Esp_dt (+3, u8): Effect type byte, bits 16-23 of the Esp_call flag word: its low 3 bits select
 *        the move table of effect Esp_id, the upper 5 bits offset the CLUT.
 *    Work_kind (+4, s8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND for a whole body, or PL_PARTS_WK, SPL_PARTS_WK,
 *        EM_PARTS_WK | part index (SCENARIO.H).
 *    Work_no (+5, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 *    Mag_late (+6, u16): Low 16 bits of the Esp_call flag argument, stored as the effect's Mag; retail
 *        values include 0x1000 (482 of 1846 Sce_espr_on sites), 0x2000, 0x1800, 0x1400, 0x3000,
 *        0x0800.
 *    Svec_x (+8, s16): effect offset X relative to the attached matrix, signed.
 *    Svec_y (+10, s16): effect offset Y relative to the attached matrix, signed.
 *    Svec_z (+12, s16): effect offset Z relative to the attached matrix, signed.
 *    Dsv_x (+14, s16): second vector X (copied into the effect's Cdir_x/y/z), signed.
 *    Dsv_y (+16, s16): second vector Y, signed.
 *    Dsv_z (+18, s16): second vector Z, signed.
 *    Dir_y (+20, s16): effect heading (Esp_call direction argument), signed, 4096 units per turn.
 *
 *  Notes:
 *    - 22 bytes. Svec is the start offset, Dsv the second vector; flag word as Sce_espr_on.
 */
void Sce_espr3d_on(int Esp_id, int Esp_dt, int Work_kind, int Work_no, int Mag_late, int Svec_x, int Svec_y, int Svec_z, int Dsv_x, int Dsv_y, int Dsv_z, int Dir_y);

/*
 *  0x55  Member_calc
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Operator, +3 u8 Member, +4 s16 Num
 *  Handler: Member_calc (SCE1.C); retail call sites: 0
 *
 *  Arithmetic on a member of the current work with a constant: member = member OP Num (CALC_*).
 *  The result is written as a signed 16 bit value at the member's address, also for byte
 *  members; a member number above 43 gives a null address.
 *
 *  Parameters:
 *    Operator (+2, u8): CALC_* (same table as Calc). Constants: CALC_* (SCENARIO.H).
 *    Member (+3, u8): member number 0-43. Constants: group MEMBER (SCENARIO.H).
 *    Num (+4, s16): Constant, signed 16 bit.
 *
 *  Notes:
 *    - Never occurs in retail. Layout 55 00 op member num(2).
 */
void Member_calc(int Operator, int Member, int Num);

/*
 *  0x56  Member_calc2
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Operator, +2 u8 Member, +3 u8 Work_no
 *  Handler: Member_calc2 (SCE1.C); retail call sites: 0
 *
 *  Arithmetic on a member of the current work with a variable: member = member OP
 *  variable[Work_no].
 *
 *  Parameters:
 *    Operator (+1, u8): CALC_* (same table as Calc). Constants: CALC_* (SCENARIO.H).
 *    Member (+2, u8): member number 0-43. Constants: group MEMBER (SCENARIO.H).
 *    Work_no (+3, u8): Scenario variable number (Sce_work[Work_no - 4]). Constants: group SCE_VAR
 *        (SCD_DEF.H).
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Member_calc2(int Operator, int Member, int Work_no);

/*
 *  0x57  Sce_bgmtbl_set
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 u8 Room, +3 u8 Stage, +4 u8 Main, +5 u8
 *      Sub, +6 u16 PANVT
 *  Handler: Sce_bgmtbl_set (SCE2.C); retail call sites: 256
 *
 *  Writes the BGM table entry (Main and Sub) of one room, selected by the bytes at +2 and +3.
 *
 *  Parameters:
 *    Room (+2, u8): Room offset within the stage: added to the stage's first table entry.
 *    Stage (+3, u8): Stage number counted from 1: Snd_bgm_tbl_set reads PANVT[value + 0x7F], which
 *        for 1 and up is nroom[value - 1], the stage's first entry (nroom is linked directly after
 *        PANVT).
 *    Main (+4, u8): Main BGM number (0x00-0x3F), low byte of the table value.
 *    Sub (+5, u8): Sub BGM number (0x00-0x3F), high byte of the table value.
 *    PANVT (+6, u16): Control bits OR'd into the value (BGM_PANVT_*). Retail uses 0x0000, 0x0040,
 *        0x8000, 0x8040, 0xC000 and 0xC040 (0x8040 is BGM_PANVT_03 | BGM_PANVT_01). Constants:
 *        BGM_PANVT_*, OR'ed together (SCENARIO.H).
 *
 *  Notes:
 *    - 8 bytes.
 */
void Sce_bgmtbl_set(int Room, int Stage, int Main, int Sub, int PANVT);

/*
 *  0x58  Plc_rot
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Free_no, +2 s16 Sce_free
 *  Handler: Plc_rot (SCE2.C); retail call sites: 48
 *
 *  Writes a value into Sce_free0 or Sce_free1 of the current work. The motion playback routines
 *  add Sce_free0 to Cdir_y while the motion runs and Sce_free1 when it ends.
 *
 *  Parameters:
 *    Free_no (+1, u8): PLC_ROT_SCE_FREE0 0 or PLC_ROT_SCE_FREE1 1. Constants: PLC_ROT_*
 *        (SCENARIO.H).
 *    Sce_free (+2, s16): Value, signed 16 bit.
 */
void Plc_rot(int Free_no, int Sce_free);

/*
 *  0x59  Xa_on
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Mode, +2 u16 Num
 *  Handler: Xa_on (SCE2.C); retail call sites: 631
 *
 *  Plays an XA voice/stream and sets STAT_XA_VOICE.
 *
 *  Parameters:
 *    Mode (+1, u8): XA_MODE_STAGE 0 (sector of the current stage, G.pXa_sector) or XA_MODE_OTHER 1
 *        (Xa_sector00). Retail always uses 0. Constants: XA_MODE_* (SCENARIO.H).
 *    Num (+2, u16): XA file number.
 */
void Xa_on(int Mode, int Num);

/*
 *  0x5A  Weapon_chg
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Plw_no
 *  Handler: Weapon_chg (SCE2.C); retail call sites: 13
 *
 *  Equips the weapon whose item Id is Plw_no (0 unequips) and reloads the player's weapon data.
 *
 *  Parameters:
 *    Plw_no (+1, u8): Item Id of the weapon to equip; 0 = unequip. Stored in the low 12 bits of
 *        the player's Type, from which PL_WEP.C also forms the player's PLW weapon file number.
 */
void Weapon_chg(int Plw_no);

/*
 *  0x5B  Plc_cnt
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Move_cnt
 *  Handler: Plc_cnt (SCE2.C); retail call sites: 395
 *
 *  Sets the current work's Move_cnt (motion counter).
 *
 *  Parameters:
 *    Move_cnt (+1, u8): Counter value, 0-255.
 */
void Plc_cnt(int Move_cnt);

/*
 *  0x5C  Sce_shake_on
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 s8 Slide_ofs, +2 s8 Copy_ofs
 *  Handler: Sce_shake_on (SCE2.C); retail call sites: 430
 *
 *  Screen shake: one frame of line-transfer distortion, every scanline slid by -Slide_ofs and
 *  copied with Copy_ofs. line_trans moves a line only when the negated slide is zero or negative
 *  and the slide or copy offset is nonzero, so a negative Slide_ofs has no effect.
 *
 *  Parameters:
 *    Slide_ofs (+1, s8): Slide offset, signed byte; the handler negates it (nonzero in retail).
 *    Copy_ofs (+2, s8): Copy offset, signed byte (nonzero in retail).
 */
void Sce_shake_on(int Slide_ofs, int Copy_ofs);

/*
 *  0x5D  Mizu_div_set
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Div_max
 *  Handler: Mizu_div_set (SCE2.C); retail call sites: 31
 *
 *  Allocates the water-surface subdivision polygons (Div_max sets of 0x548 bytes) from the free
 *  work area.
 *
 *  Parameters:
 *    Div_max (+1, u8): Number of subdivision sets; must be nonzero (for 0 the handler does not
 *        advance Data and returns the Data pointer, which the scheduler treats as a failed
 *        condition).
 */
void Mizu_div_set(int Div_max);

/*
 *  0x5E  Keep_Item_ck
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Item_no
 *  Handler: Keep_Item_ck (SCE2.C); retail call sites: 23
 *
 *  True when the inventory holds item Item_no (Search_item_id >= 0).
 *
 *  Parameters:
 *    Item_no (+1, u8): inventory item Id (not an inventory slot).
 *
 *  Notes:
 *    - It only searches the inventory; it does not test whether an item can be added.
 */
int Keep_Item_ck(int Item_no);

/*
 *  0x5F  Xa_vol
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Cd_vol
 *  Handler: Xa_vol (SCE2.C); retail call sites: 25
 *
 *  Sets the XA/CD volume (Cd.Vol) when Cd_vol < 0x80.
 *
 *  Parameters:
 *    Cd_vol (+1, u8): Volume 0x00-0x7F; larger values are ignored.
 */
void Xa_vol(int Cd_vol);

/*
 *  0x60  Kage_set
 *
 *  Length: 14 bytes. Layout: opcode byte, +1 u8 Work_type, +2 s8 Work_no, +3 u8 R, +4 u8 G, +5 u8
 *      B, +6 u16 Half_x, +8 u16 Half_z, +10 u16 Off_x, +12 u16 Off_z
 *  Handler: Kage_set (SCE2.C); retail call sites: 37
 *
 *  Configures the shadow (Kage) of the player, sub-player or an enemy: colour and quad
 *  size/offset. Any other Work_type writes through an unassigned shadow pointer.
 *
 *  Parameters:
 *    Work_type (+1, u8): 1 player, 2 sub-player, 3 enemy (G.pEnemy[Work_no + 2]); retail only uses
 *        3. Constants: group WORK_KIND (SCENARIO.H).
 *    Work_no (+2, s8): Enemy number for type 3 (signed byte).
 *    R (+3, u8): red component 0-255.
 *    G (+4, u8): green component 0-255.
 *    B (+5, u8): blue component 0-255.
 *    Half_x (+6, u16): Shadow half width.
 *    Half_z (+8, u16): Shadow half depth.
 *    Off_x (+10, u16): Shadow offset X.
 *    Off_z (+12, u16): Shadow offset Z.
 *        The four values are stored into SHORT members, so the game treats them as signed.
 *
 *  Notes:
 *    - R, G, B are packed as R | G << 8 | B << 16 into one colour word for Kage_work_color_set.
 */
void Kage_set(int Work_type, int Work_no, int R, int G, int B, int Half_x, int Half_z, int Off_x, int Off_z);

/*
 *  0x61  Cut_be_set
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Fcut, +2 u8 Vcut_num, +3 u8 Be_flg
 *  Handler: Cut_be_set (SCE1.C); retail call sites: 277
 *
 *  Enables or disables a camera cut entry (Be_flg) in the room cut table.
 *
 *  Parameters:
 *    Fcut (+1, u8): from-cut number in the room cut table.
 *    Vcut_num (+2, u8): Offset from the first table entry whose Fcut equals Fcut, selecting the
 *        cut-table row to modify.
 *    Be_flg (+3, u8): New Be_flg value: 0 off, 1 on.
 */
void Cut_be_set(int Fcut, int Vcut_num, int Be_flg);

/*
 *  0x62  Sce_Item_lost
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Item_no
 *  Handler: Sce_Item_lost (SCE2.C); retail call sites: 68
 *
 *  Removes item Item_no from the inventory (clears the slot) and re-sorts the inventory.
 *
 *  Parameters:
 *    Item_no (+1, u8): inventory item Id (not an inventory slot).
 */
void Sce_Item_lost(int Item_no);

/*
 *  0x63  Plc_gun_eff
 *
 *  Length: 1 byte
 *  Handler: Plc_gun_eff (SCE2.C); retail call sites: 0
 *
 *  Does nothing visible (the handler writes dead stores to its stack); 1 byte.
 *
 *  Notes:
 *    - Never occurs in retail.
 */
void Plc_gun_eff(void);

/*
 *  0x64  Sce_espr_on2
 *
 *  Length: 16 bytes. Layout: opcode byte, +1 u8 Dir_y_id0, +2 u8 Esp_id, +3 u8 Esp_dt, +4 s8
 *      Work_kind, +5 s8 Work_no, +6 u16 Mag_late, +8 s16 Svec_x, +10 s16 Svec_y, +12 s16 Svec_z, +14
 *      u16 Dir_y_id1
 *  Handler: Sce_espr_on2 (SCE2.C); retail call sites: 103
 *
 *  Variant of Sce_espr_on that uses Esp_call2 with a split direction word.
 *
 *  Parameters:
 *    Dir_y_id0 (+1, u8): low byte of the word passed to Esp_call2/Esp_call3D2; stored as the
 *        effect's Id2, which Sce_espr_kill2 matches.
 *    Esp_id (+2, u8): ESP effect number (bits 24-31 of the Esp_call flag word); selects the effect,
 *        e.g. ESP19.EFF.
 *    Esp_dt (+3, u8): Effect type byte, bits 16-23 of the Esp_call flag word: its low 3 bits select
 *        the move table of effect Esp_id, the upper 5 bits offset the CLUT.
 *    Work_kind (+4, s8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND for a whole body, or PL_PARTS_WK, SPL_PARTS_WK,
 *        EM_PARTS_WK | part index (SCENARIO.H).
 *    Work_no (+5, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 *    Mag_late (+6, u16): Low 16 bits of the Esp_call flag argument, stored as the effect's Mag; retail
 *        values include 0x1000 (482 of 1846 Sce_espr_on sites), 0x2000, 0x1800, 0x1400, 0x3000,
 *        0x0800.
 *    Svec_x (+8, s16): effect offset X relative to the attached matrix, signed.
 *    Svec_y (+10, s16): effect offset Y relative to the attached matrix, signed.
 *    Svec_z (+12, s16): effect offset Z relative to the attached matrix, signed.
 *    Dir_y_id1 (+14, u16): high half of the word passed to Esp_call2; the effect's heading (DirY).
 *
 *  Notes:
 *    - 16 bytes. Direction word = Dir_y_id1 << 16 | Dir_y_id0.
 */
void Sce_espr_on2(int Dir_y_id0, int Esp_id, int Esp_dt, int Work_kind, int Work_no, int Mag_late, int Svec_x, int Svec_y, int Svec_z, int Dir_y_id1);

/*
 *  0x65  Sce_espr_kill2
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Esp_id
 *  Handler: Sce_espr_kill2 (SCE2.C); retail call sites: 60
 *
 *  Kills every ESP effect whose Id2 byte equals the operand, regardless of attachment
 *  (Esp_kill2). Id2 is not the effect number: it is the Dir_y_id0 byte of Sce_espr_on2 and
 *  Sce_espr3d_on2, and 0 for effects made by Sce_espr_on and Sce_espr3d_on.
 *
 *  Parameters:
 *    Esp_id (+1, u8): The Id2 value to match (the prototype names it Esp_id).
 */
void Sce_espr_kill2(int Esp_id);

/*
 *  0x66  Plc_stop
 *
 *  Length: 1 byte
 *  Handler: Plc_stop (SCE2.C); retail call sites: 199
 *
 *  Toggles a scripted stop on the current work: the first call saves its Routine word and sets
 *  0x1404 (stopped); the next call restores the saved word.
 */
void Plc_stop(void);

/*
 *  0x67  Aot_set_4p
 *
 *  Length: 28 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X0, +8 s16 Z0, +10 s16 X1, +12 s16 Z1, +14 s16 X2, +16 s16 Z2, +18 s16 X3, +20
 *      s16 Z3, +22 u16 Data0, +24 u16 Data1, +26 u16 Data2
 *  Handler: Aot_set_4p (SCE1.C); retail call sites: 73
 *
 *  Creates an AOT trigger with a free four-corner area (X0,Z0 .. X3,Z3) instead of a box.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X0 (+6, s16): first corner X (SCE_POINT4 area), signed, relative to the parent when Super bit
 *        7 is set.
 *    Z0 (+8, s16): first corner Z, signed.
 *    X1 (+10, s16): second corner X, signed.
 *    Z1 (+12, s16): second corner Z, signed.
 *    X2 (+14, s16): third corner X, signed.
 *    Z2 (+16, s16): third corner Z, signed.
 *    X3 (+18, s16): fourth corner X, signed.
 *    Z3 (+20, s16): fourth corner Z, signed.
 *    Data0 (+22, u16): AOT payload word 0, meaning fixed by Id (see the trigger area table in the Aot
 *        payload list at the top of this file). Constants: group FLAG_BANK when Id is SCE_FLAG_CHG
 *        (SCENARIO.H).
 *    Data1 (+24, u16): AOT payload word 1, meaning fixed by Id. Constants: as the Bit of Ck when Id
 *        is SCE_FLAG_CHG.
 *    Data2 (+26, u16): AOT payload word 2, meaning fixed by Id. Constants: group SET_OP when Id is
 *        SCE_FLAG_CHG (SCD_DEF.H).
 *
 *  Notes:
 *    - 28 bytes. The handler ORs SCE_POINT4 (0x80) into the record's Type in RAM; retail bytes have
 *      it clear and the compiler emits bytes as written.
 */
void Aot_set_4p(int Aot, int Id, int Type, int nFloor, int Super, int X0, int Z0, int X1, int Z1, int X2, int Z2, int X3, int Z3, int Data0, int Data1, int Data2);

/*
 *  0x68  Door_aot_set_4p
 *
 *  Length: 40 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X0, +8 s16 Z0, +10 s16 X1, +12 s16 Z1, +14 s16 X2, +16 s16 Z2, +18 s16 X3, +20
 *      s16 Z3, +22 s16 Next_pos_x, +24 s16 Next_pos_y, +26 s16 Next_pos_z, +28 s16 Next_cdir_y, +30
 *      u8 Next_stage, +31 u8 Next_room, +32 u8 Next_cut, +33 u8 Next_nfloor, +34 u8 Dtex_type, +35
 *      u8 Door_type, +36 u8 Knock_type, +37 u8 Key_id, +38 u8 Key_type, +39 u8 Free
 *  Handler: Door_aot_set_4p (SCE1.C); retail call sites: 34
 *
 *  Four-corner version of Door_aot_set.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X0 (+6, s16): first corner X (SCE_POINT4 area), signed, relative to the parent when Super bit
 *        7 is set.
 *    Z0 (+8, s16): first corner Z, signed.
 *    X1 (+10, s16): second corner X, signed.
 *    Z1 (+12, s16): second corner Z, signed.
 *    X2 (+14, s16): third corner X, signed.
 *    Z2 (+16, s16): third corner Z, signed.
 *    X3 (+18, s16): fourth corner X, signed.
 *    Z3 (+20, s16): fourth corner Z, signed.
 *    Next_pos_x (+22, s16): player X in the destination room, signed world units.
 *    Next_pos_y (+24, s16): player Y in the destination room, signed world units.
 *    Next_pos_z (+26, s16): player Z in the destination room, signed world units.
 *    Next_cdir_y (+28, s16): player heading in the destination room (4096 units per turn, 0x400 = a
 *        quarter turn).
 *    Next_stage (+30, u8): destination stage, zero based (0 = ST1, 1 = ST2 ...), taken modulo 9.
 *    Next_room (+31, u8): destination room number within the stage.
 *    Next_cut (+32, u8): destination camera cut number.
 *    Next_nfloor (+33, u8): destination floor level (world Y = Next_nfloor * -1800).
 *    Dtex_type (+34, u8): door texture/sound set (Dinfo[] index, DO2 file) loaded for the door-open
 *        scene. Constants: HASIGO (SCENARIO.H).
 *    Door_type (+35, u8): door style from SCENARIO.H (0 NORMAL .. 6 NO_DOOR, 0x80 NOBU2).
 *        Constants: NORMAL .. NO_DOOR, | NOBU2 (SCENARIO.H).
 *    Knock_type (+36, u8): knock sound type by its name; no engine code reads the byte. 0 in all
 *        retail uses.
 *    Key_id (+37, u8): bit 7 set = the door needs a key flag; bits 0-5 = bit number in
 *        G.SaveData.Key_flg that records "unlocked". 0 = never locked. Constants:
 *        DOOR_LOCK | number (SCENARIO.H).
 *    Key_type (+38, u8): item Id of the key consumed to unlock (an item number), or
 *        ID_UTIKAGI_O 0xFE (unlockable from this side without a key) or
 *        ID_UTIKAGI_C 0xFF (locked from the other side). Ignored while Key_id bit 7 is
 *        clear or the flag is already set. Constants: DOOR_KEY_TYPE_NONE, ID_UTIKAGI_O,
 *        ID_UTIKAGI_C (SCENARIO.H); other values are item ids.
 *    Free (+39, u8): unused pad byte; 0 in all retail uses, stored verbatim.
 *
 *  Notes:
 *    - 40 bytes. SCE_POINT4 is OR'd into Type at run time.
 */
void Door_aot_set_4p(int Aot, int Id, int Type, int nFloor, int Super, int X0, int Z0, int X1, int Z1, int X2, int Z2, int X3, int Z3, int Next_pos_x, int Next_pos_y, int Next_pos_z, int Next_cdir_y, int Next_stage, int Next_room, int Next_cut, int Next_nfloor, int Dtex_type, int Door_type, int Knock_type, int Key_id, int Key_type, int Free);

/*
 *  0x69  Item_aot_set_4p
 *
 *  Length: 30 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X0, +8 s16 Z0, +10 s16 X1, +12 s16 Z1, +14 s16 X2, +16 s16 Z2, +18 s16 X3, +20
 *      s16 Z3, +22 u16 iItem, +24 u16 nItem, +26 u16 Item_flg, +28 u8 Om_no, +29 u8 Action
 *  Handler: Item_aot_set_4p (SCE1.C); retail call sites: 8
 *
 *  Four-corner version of Item_aot_set.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X0 (+6, s16): first corner X (SCE_POINT4 area), signed, relative to the parent when Super bit
 *        7 is set.
 *    Z0 (+8, s16): first corner Z, signed.
 *    X1 (+10, s16): second corner X, signed.
 *    Z1 (+12, s16): second corner Z, signed.
 *    X2 (+14, s16): third corner X, signed.
 *    Z2 (+16, s16): third corner Z, signed.
 *    X3 (+18, s16): fourth corner X, signed.
 *    Z3 (+20, s16): fourth corner Z, signed.
 *    iItem (+22, u16): item Id given by the pickup.
 *    nItem (+24, u16): quantity given by the pickup.
 *    Item_flg (+26, u16): bit number in G.SaveData.Item_flg (stage 0-3) or Item_flg2 (stage 4+)
 *        that records "already taken"; when set the AOT is disabled (Id forced to SCE_NOTHING) and
 *        its model is removed.
 *    Om_no (+28, u8): Ob_model slot (0-31) of the item's visible model; 0xFF or any value >= 32
 *        means no model.
 *    Action (+29, u8): pickup action stored in the model's Free0: ITEM_ACTION_NORMAL 0 stand,
 *        ITEM_ACTION_KNEEL 1 kneel, bit 1 (value 2, ITEM_ACTION_BE_FLG) additionally sets the model
 *        Be_flg to OM_SLOT_FREED (hidden). Constants: ITEM_ACTION_*, OR'ed together (SCENARIO.H).
 *
 *  Notes:
 *    - 30 bytes. SCE_POINT4 is OR'd into Type at run time.
 */
void Item_aot_set_4p(int Aot, int Id, int Type, int nFloor, int Super, int X0, int Z0, int X1, int Z1, int X2, int Z2, int X3, int Z3, int iItem, int nItem, int Item_flg, int Om_no, int Action);

/*
 *  0x6A  Light_pos_set
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Pos_no, +3 u8 XYZ, +4 s16 Position
 *  Handler: Light_pos_set (SCE2.C); retail call sites: 114
 *
 *  Writes one coordinate of a light position in the current cut's light table.
 *
 *  Parameters:
 *    Pos_no (+2, u8): light position slot 0-2.
 *    XYZ (+3, u8): axis selector for the light position write: 11 = X, 12 = Y, 13 = Z
 *        (MEMBER_POS_X/Y/Z values); other values write nothing.
 *    Position (+4, s16): new light coordinate, signed.
 *
 *  Notes:
 *    - 6 bytes; the target is G.pRoom->pLight[G.SaveData.Cut_no].Pos[Pos_no].
 */
void Light_pos_set(int Pos_no, int XYZ, int Position);

/*
 *  0x6B  Light_kido_set
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Brit_no, +2 u16 Brightness
 *  Handler: Light_kido_set (SCE2.C); retail call sites: 149
 *
 *  Sets a light's falloff distance in the current cut: pLight[Cut_no].L[Brit_no] = Brightness.
 *
 *  Parameters:
 *    Brit_no (+1, u8): Light number 0-2.
 *    Brightness (+2, u16): Falloff distance of a point light (LIGHT_CUT_DATA L); 0x7530 = 30000
 *        is a typical value.
 */
void Light_kido_set(int Brit_no, int Brightness);

/*
 *  0x6C  Rbj_reset
 *
 *  Length: 1 byte
 *  Handler: Rbj_reset (SCE1.C); retail call sites: 17
 *
 *  Compacts the room's RBJ data, dropping the entries selected by G.Rbj_set_flg (Replace_rdt),
 *  and sets Sce.Rbj_reset_flg.
 */
void Rbj_reset(void);

/*
 *  0x6D  Sce_scr_move
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 const 00, +2 s16 Scrl_y
 *  Handler: Sce_scr_move (SCE2.C); retail call sites: 9
 *
 *  Sets the screen scroll offset G.Scrl_y.
 *
 *  Parameters:
 *    Scrl_y (+2, s16): Vertical scroll, signed (0 in all 9 retail uses).
 */
void Sce_scr_move(int Scrl_y);

/*
 *  0x6E  Parts_set
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 s8 Ptr, +3 u8 Work_type, +4 s16 Num
 *  Handler: Parts_set (SCE1.C); retail call sites: 254
 *
 *  Writes a value into one field of a body part of the current work.
 *
 *  Parameters:
 *    Ptr (+2, s8): Part index (signed byte).
 *    Work_type (+3, u8): Field selector: 0 Poly_rgb low half, 1 Poly_rgb blue, 2 Be_flg
 *        low half, 3 Be_flg high half, 4 Cdir_x, 5 Cdir_y, 6 Cdir_z. Constants: group PARTS_FIELD
 *        (SCENARIO.H).
 *    Num (+4, s16): Value, signed 16 bit.
 */
void Parts_set(int Ptr, int Work_type, int Num);

/*
 *  0x6F  Movie_on
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Str_num
 *  Handler: Movie_on (SCE2.C); retail call sites: 28
 *
 *  Starts movie Str_num (Init_movie_work).
 *
 *  Parameters:
 *    Str_num (+1, u8): Movie table index (Movie_tbl).
 */
void Movie_on(int Str_num);

/*
 *  0x70  Splc_ret
 *
 *  Length: 1 byte
 *  Handler: Splc_ret (SCE2.C); retail call sites: 16
 *
 *  Returns the sub-player to normal following (Routine_0 = 1, neck target set to the player and
 *  Neck_flg 0, Type bits 12 and 14 cleared and 0x400 set, STAT_SUB_PLAYER set, Life from
 *  SaveData.Dummy[0], Max_life 200; for Id 0x45 or 0x4F bit 0x2000 of Free[2] is cleared).
 */
void Splc_ret(void);

/*
 *  0x71  Splc_sce
 *
 *  Length: 1 byte
 *  Handler: Splc_sce (SCE2.C); retail call sites: 8
 *
 *  Puts the sub-player under script control (Routine 4/6, neck lock, STAT_SUB_PLAYER cleared, Life
 *  = Max_life = -1).
 */
void Splc_sce(void);

/*
 *  0x72  Super_on
 *
 *  Length: 16 bytes. Layout: opcode byte, +1 const 00, +2 u8 Work_type, +3 u8 Work_no, +4 s16
 *      Mat_x, +6 s16 Mat_y, +8 s16 Mat_z, +10 s16 Rot_x, +12 s16 Rot_y, +14 s16 Rot_z
 *  Handler: Super_on (SCE1.C); retail call sites: 8
 *
 *  Like Super_set but applies the parent matrix once: it stores the composed position in Pos and a
 *  rotation derived from the composed matrix's X axis in Cdir (Cdir_z gets 0x400 added). The
 *  work's own parent pointer (pSuper) is left unchanged.
 *
 *  Parameters:
 *    Work_type (+2, u8): Parent selector, as Super_set. Constants: ON_WORLD .. ON_OM, optionally |
 *        number (SCENARIO.H).
 *    Work_no (+3, u8): Part selector, as Super_set. Constants: ON_PARTS | part number
 *        (SCENARIO.H).
 *    Mat_x (+4, s16): Local offset X, signed.
 *    Mat_y (+6, s16): Local offset Y, signed.
 *    Mat_z (+8, s16): Local offset Z, signed.
 *    Rot_x (+10, s16): Local rotation X, signed.
 *    Rot_y (+12, s16): Local rotation Y, signed.
 *    Rot_z (+14, s16): Local rotation Z, signed.
 *
 *  Notes:
 *    - 16 bytes.
 */
void Super_on(int Work_type, int Work_no, int Mat_x, int Mat_y, int Mat_z, int Rot_x, int Rot_y, int Rot_z);

/*
 *  0x73  Mirror_set
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 u8 Flag, +2 s16 Position, +4 s16 Min, +6 s16 Max
 *  Handler: Mirror_set (SCE2.C); retail call sites: 4
 *
 *  Enables the mirror effect (STAT_MIRROR_MATRIX) with the given plane and extent.
 *
 *  Parameters:
 *    Flag (+1, u8): G.Mirror_flg.
 *    Position (+2, s16): Mirror plane position, signed (e.g. 0xB2A8 = -19800).
 *    Min (+4, s16): Mirror extent minimum, signed.
 *    Max (+6, s16): Mirror extent maximum, signed.
 */
void Mirror_set(int Flag, int Position, int Min, int Max);

/*
 *  0x74  Sce_fade_adjust
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 No, +2 s16 Brightness
 *  Handler: Sce_fade_adjust (SCE2.C); retail call sites: 103
 *
 *  Sets the fade level Kido of fade channel No, clears its tile colour and restores the
 *  full-screen rectangle (Fade_adjust).
 *
 *  Parameters:
 *    No (+1, u8): Fade channel number.
 *    Brightness (+2, s16): New Kido, signed.
 */
void Sce_fade_adjust(int No, int Brightness);

/*
 *  0x75  Sce_espr3d_on2
 *
 *  Length: 22 bytes. Layout: opcode byte, +1 u8 Dir_y_id0, +2 u8 Esp_id, +3 u8 Esp_dt, +4 s8
 *      Work_kind, +5 s8 Work_no, +6 u16 Mag_late, +8 s16 Svec_x, +10 s16 Svec_y, +12 s16 Svec_z, +14
 *      s16 Dsv_x, +16 s16 Dsv_y, +18 s16 Dsv_z, +20 u16 Dir_y_id1
 *  Handler: Sce_espr3d_on2 (SCE2.C); retail call sites: 22
 *
 *  Variant of Sce_espr3d_on that uses Esp_call3D2 with a split direction word.
 *
 *  Parameters:
 *    Dir_y_id0 (+1, u8): low byte of the word passed to Esp_call2/Esp_call3D2; stored as the
 *        effect's Id2, which Sce_espr_kill2 matches.
 *    Esp_id (+2, u8): ESP effect number (bits 24-31 of the Esp_call flag word); selects the effect,
 *        e.g. ESP19.EFF.
 *    Esp_dt (+3, u8): Effect type byte, bits 16-23 of the Esp_call flag word: its low 3 bits select
 *        the move table of effect Esp_id, the upper 5 bits offset the CLUT.
 *    Work_kind (+4, s8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND for a whole body, or PL_PARTS_WK, SPL_PARTS_WK,
 *        EM_PARTS_WK | part index (SCENARIO.H).
 *    Work_no (+5, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 *    Mag_late (+6, u16): Low 16 bits of the Esp_call flag argument, stored as the effect's Mag; retail
 *        values include 0x1000 (482 of 1846 Sce_espr_on sites), 0x2000, 0x1800, 0x1400, 0x3000,
 *        0x0800.
 *    Svec_x (+8, s16): effect offset X relative to the attached matrix, signed.
 *    Svec_y (+10, s16): effect offset Y relative to the attached matrix, signed.
 *    Svec_z (+12, s16): effect offset Z relative to the attached matrix, signed.
 *    Dsv_x (+14, s16): second vector X (copied into the effect's Cdir_x/y/z), signed.
 *    Dsv_y (+16, s16): second vector Y, signed.
 *    Dsv_z (+18, s16): second vector Z, signed.
 *    Dir_y_id1 (+20, u16): high half of the word passed to Esp_call3D2; the effect's heading
 *        (DirY).
 *
 *  Notes:
 *    - 22 bytes.
 */
void Sce_espr3d_on2(int Dir_y_id0, int Esp_id, int Esp_dt, int Work_kind, int Work_no, int Mag_late, int Svec_x, int Svec_y, int Svec_z, int Dsv_x, int Dsv_y, int Dsv_z, int Dir_y_id1);

/*
 *  0x76  Sce_Item_get
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Item_no, +2 u8 Num
 *  Handler: Sce_Item_get (SCE2.C); retail call sites: 2
 *
 *  Adds Num of item Item_no to the inventory: reads the item's picture from ITPS_ITP into the free
 *  work area and calls Set_item, which fills the slot and uploads the icon.
 *
 *  Parameters:
 *    Item_no (+1, u8): inventory item Id (not an inventory slot).
 *    Num (+2, u8): Quantity.
 */
void Sce_Item_get(int Item_no, int Num);

/*
 *  0x77  Sce_line_start
 *
 *  Length: 4 bytes. Layout: opcode byte, +1 u8 Ot_no, +2 u16 Prio
 *  Handler: Sce_line_start (SCE2.C); retail call sites: 5
 *
 *  Begins a line-transfer (scanline distortion) effect: line_mode_set(Ot_no, Prio).
 *
 *  Parameters:
 *    Ot_no (+1, u8): Ordering table, 0-2 (G.Ot0, Ot1, Ot2); other values leave the table pointer
 *        unassigned.
 *    Prio (+2, u16): Entry index within that ordering table.
 */
void Sce_line_start(int Ot_no, int Prio);

/*
 *  0x78  Sce_line_main
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Line_no, +2 s16 Slide_ofs, +4 s16 Copy_ofs
 *  Handler: Sce_line_main (SCE2.C); retail call sites: 49
 *
 *  Queues the move of one scanline of the line effect: line_trans(Line_no, Slide_ofs, Copy_ofs,
 *  draw offset). Nothing is moved when Slide_ofs is positive or both offsets are 0.
 *
 *  Parameters:
 *    Line_no (+1, u8): Scanline number (0-239).
 *    Slide_ofs (+2, s16): Slide, signed.
 *    Copy_ofs (+4, s16): Copy offset, signed.
 */
void Sce_line_main(int Line_no, int Slide_ofs, int Copy_ofs);

/*
 *  0x79  Sce_line_end
 *
 *  Length: 1 byte
 *  Handler: Sce_line_end (SCE2.C); retail call sites: 5
 *
 *  Ends the line-transfer effect (line_scr_end).
 */
void Sce_line_end(void);

/*
 *  0x7A  Sce_parts_bomb
 *
 *  Length: 16 bytes. Layout: opcode byte, +1 const 00, +2 u8 Ptr, +3 u8 Poly_R, +4 u8 Poly_G, +5 u8
 *      Poly_B, +6 s16 Free0, +8 s16 Free2, +10 s16 Free6, +12 s16 Free1, +14 s16 Free3
 *  Handler: Sce_parts_bomb (SCE2.C); retail call sites: 1
 *
 *  Makes a body part of the current work explode: Be_flg |= 0x4A, clears Free[4], sets its colour
 *  and its Free[] parameters.
 *
 *  Parameters:
 *    Ptr (+2, u8): body part index into pWork->pSin_parts_ptr[].
 *    Poly_R (+3, u8): Part colour red.
 *    Poly_G (+4, u8): Part colour green.
 *    Poly_B (+5, u8): Part colour blue.
 *    Free0 (+6, s16): Part Free[0] value, signed.
 *    Free2 (+8, s16): Part Free[2] value, signed.
 *    Free6 (+10, s16): Part Free[6] value, signed.
 *    Free1 (+12, s16): Part Free[1] value, signed.
 *    Free3 (+14, s16): Part Free[3] value, signed.
 *
 *  Notes:
 *    - Used once in the corpus (Leon disc, room 1010).
 */
void Sce_parts_bomb(int Ptr, int Poly_R, int Poly_G, int Poly_B, int Free0, int Free2, int Free6, int Free1, int Free3);

/*
 *  0x7B  Sce_parts_down
 *
 *  Length: 16 bytes. Layout: opcode byte, +1 u8 Ptr, +2 s16 Old_x, +4 s16 Old_z, +6 s16 Old_y, +8
 *      s16 Timer1, +10 s16 Old_x2, +12 s16 Old_y2, +14 s16 Old_z2
 *  Handler: Sce_parts_down (SCE2.C); retail call sites: 3
 *
 *  Makes a body part of the current work fall off: Be_flg |= 0x1062, Timer3 = 0, and sets its old
 *  position and Timer1 fields.
 *
 *  Parameters:
 *    Ptr (+1, u8): body part index into pWork->pSin_parts_ptr[].
 *    Old_x (+2, s16): Old position X.
 *    Old_z (+4, s16): Old position Z (Z precedes Y in the record).
 *    Old_y (+6, s16): Old position Y.
 *    Timer1 (+8, s16): Timer, stored as a byte.
 *    Old_x2 (+10, s16): Secondary old position X.
 *    Old_y2 (+12, s16): Secondary old position Y.
 *    Old_z2 (+14, s16): Secondary old position Z.
 */
void Sce_parts_down(int Ptr, int Old_x, int Old_z, int Old_y, int Timer1, int Old_x2, int Old_y2, int Old_z2);

/*
 *  0x7C  Light_color_set
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Col_no, +2 u8 R, +3 u8 G, +4 u8 B, +5 const 00
 *  Handler: Light_color_set (SCE2.C); retail call sites: 0
 *
 *  Sets a light colour of the current cut: pLight[Cut_no].Col[Col_no] = (R, G, B).
 *
 *  Parameters:
 *    Col_no (+1, u8): light colour slot 0-2.
 *    R (+2, u8): red component 0-255.
 *    G (+3, u8): green component 0-255.
 *    B (+4, u8): blue component 0-255.
 *
 *  Notes:
 *    - 6 bytes; byte +5 is ignored by the handler. Never occurs in retail.
 */
void Light_color_set(int Col_no, int R, int G, int B);

/*
 *  0x7D  Light_pos_set2
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Lit_no, +2 u8 Pos_no, +3 u8 XYZ, +4 s16 Position
 *  Handler: Light_pos_set2 (SCE2.C); retail call sites: 24
 *
 *  Light_pos_set for an explicit light table Lit_no instead of the current cut.
 *
 *  Parameters:
 *    Lit_no (+1, u8): light table index 0-15 (G.pRoom->pLight[Lit_no]); the non-"2" light opcodes
 *        use the current cut's table instead.
 *    Pos_no (+2, u8): light position slot 0-2.
 *    XYZ (+3, u8): axis selector for the light position write: 11 = X, 12 = Y, 13 = Z
 *        (MEMBER_POS_X/Y/Z values); other values write nothing.
 *    Position (+4, s16): new light coordinate, signed.
 */
void Light_pos_set2(int Lit_no, int Pos_no, int XYZ, int Position);

/*
 *  0x7E  Light_kido_set2
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u8 Lit_no, +3 u8 Brit_no, +4 u16
 *      Brightness
 *  Handler: Light_kido_set2 (SCE2.C); retail call sites: 40
 *
 *  Light_kido_set for an explicit light table.
 *
 *  Parameters:
 *    Lit_no (+2, u8): light table index 0-15 (G.pRoom->pLight[Lit_no]); the non-"2" light opcodes
 *        use the current cut's table instead.
 *    Brit_no (+3, u8): Light number 0-2.
 *    Brightness (+4, u16): Falloff distance of a point light (LIGHT_CUT_DATA L); 0x7530 = 30000
 *        is a typical value.
 */
void Light_kido_set2(int Lit_no, int Brit_no, int Brightness);

/*
 *  0x7F  Light_color_set2
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Lit_no, +2 u8 Col_no, +3 u8 R, +4 u8 G, +5 u8 B
 *  Handler: Light_color_set2 (SCE2.C); retail call sites: 12
 *
 *  Light_color_set for an explicit light table.
 *
 *  Parameters:
 *    Lit_no (+1, u8): light table index 0-15 (G.pRoom->pLight[Lit_no]); the non-"2" light opcodes
 *        use the current cut's table instead.
 *    Col_no (+2, u8): light colour slot 0-2.
 *    R (+3, u8): red component 0-255.
 *    G (+4, u8): green component 0-255.
 *    B (+5, u8): blue component 0-255.
 */
void Light_color_set2(int Lit_no, int Col_no, int R, int G, int B);

/*
 *  0x80  Se_vol
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Volume_Se
 *  Handler: Se_vol (SCE2.C); retail call sites: 14
 *
 *  Toggle: the first call scales the sound-effect volume to Volume_Se percent (saving the old
 *  value), the next call restores it.
 *
 *  Parameters:
 *    Volume_Se (+1, u8): Percentage (retail 0..0x78), not an absolute 0-255 value.
 */
void Se_vol(int Volume_Se);

/*
 *  0x81  Sce_Item_cmp
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Operator, +2 u8 Num
 *  Handler: Sce_Item_cmp (SCE2.C); retail call sites: 2
 *
 *  Compares the quantity of the currently equipped item (0 if none) with Num: equipped OP Num.
 *  Returns 1 for an unknown operator.
 *
 *  Parameters:
 *    Operator (+1, u8): comparison (0 EQ .. 6 AND). Constants: group CMP (SCENARIO.H).
 *    Num (+2, u8): Quantity to compare with (unsigned byte).
 *
 *  Notes:
 *    - Occurs once per disc, both in room 60A.
 */
int Sce_Item_cmp(int Operator, int Num);

/*
 *  0x82  Sce_espr_task
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Work_kind, +2 s8 Work_no
 *  Handler: Sce_espr_task (SCE2.C); retail call sites: 13
 *
 *  Kills every ESP effect attached to the matrix of Work_kind/Work_no; Work_kind ALL_WK (6)
 *  kills all effects.
 *
 *  Parameters:
 *    Work_kind (+1, u8): work/matrix selector for Get_matrix: 0 world (identity), 1 player, 2
 *        sub-player, 3 enemy Work_no, 4 object Work_no; with bit 7 set it selects a body part
 *        matrix: bits 5-6 = owner (0 player, 1 sub-player, 2 enemy Work_no), bits 0-4 = part index
 *        (0xC0 | n etc.). ALL_WK (6) is accepted by Sce_espr_task only. Constants:
 *        group WORK_KIND (SCENARIO.H).
 *    Work_no (+2, s8): enemy/object number for Work_kind 3/4 and for part selectors owned by an
 *        enemy; enemy numbers are the Sce_em_set Em_no (G.pEnemy[Work_no + 2]); signed byte.
 */
void Sce_espr_task(int Work_kind, int Work_no);

/*
 *  0x83  Plc_heal
 *
 *  Length: 1 byte
 *  Handler: Plc_heal (SCE2.C); retail call sites: 1
 *
 *  Clears poison and refills the player's Life to Max_life. 1 byte.
 *
 *  Notes:
 *    - Occurs once in the corpus (Leon disc, room 410).
 */
void Plc_heal(void);

/*
 *  0x84  St_map_hint
 *
 *  Length: 2 bytes. Layout: opcode byte, +1 u8 Tag
 *  Handler: St_map_hint (SCE2.C); retail call sites: 7
 *
 *  Opens the status screen on the map page for a hint (STAT_STATUS_SCREEN, St_type 4, door-demo
 *  fade out).
 *
 *  Parameters:
 *    Tag (+1, u8): Hint number stored in St.dm00; the map screen uses it to choose the map page and
 *        the room to highlight.
 */
void St_map_hint(int Tag);

/*
 *  0x85  Sce_em_pos_ck
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Em_no0, +2 u8 Em_no1, +3 u8 Flg, +4 u16 Att
 *  Handler: Sce_em_pos_ck (SCE2.C); retail call sites: 2
 *
 *  True when the straight line between two characters is not blocked by a collision line
 *  (Sca_ck_line == 0).
 *
 *  Parameters:
 *    Em_no0 (+1, u8): G.pEnemy[] index of the first character (0 player, 1 sub-player, 2+ = enemy n
 *        + 2: a direct index here).
 *    Em_no1 (+2, u8): G.pEnemy[] index of the second character.
 *    Flg (+3, u8): Passed as Sca_ck_line's flag argument.
 *    Att (+4, u16): Collision attribute mask (USHORT; retail 0x8400).
 */
int Sce_em_pos_ck(int Em_no0, int Em_no1, int Flg, int Att);

/*
 *  0x86  Poison_ck
 *
 *  Length: 1 byte
 *  Handler: Poison_ck (SCE2.C); retail call sites: 16
 *
 *  True while the player is poisoned (Poison_timer != 0).
 */
int Poison_ck(void);

/*
 *  0x87  Poison_clr
 *
 *  Length: 1 byte
 *  Handler: Poison_clr (SCE2.C); retail call sites: 16
 *
 *  Cures poison (timer and Poison_down cleared) and resets the player's routine to 1.
 */
void Poison_clr(void);

/*
 *  0x88  Sce_Item_lost2
 *
 *  Length: 3 bytes. Layout: opcode byte, +1 u8 Item_no, +2 u8 Num
 *  Handler: Sce_Item_lost2 (SCE2.C); retail call sites: 4
 *
 *  Removes Num of item Item_no from the inventory; the slot is cleared when the count reaches 0.
 *
 *  Parameters:
 *    Item_no (+1, u8): inventory item Id (not an inventory slot).
 *    Num (+2, u8): Quantity to remove.
 */
void Sce_Item_lost2(int Item_no, int Num);

/*
 *  0x89  Evt_next2
 *
 *  Length: 1 byte
 *  Handler: Evt_next2 (SCE2.C); retail call sites: 4
 *
 *  Resets the sub-player's life: G.pEnemy[1]->Life = Max_life = 200, SaveData.Dummy[0] = 200 and
 *  SaveData.Dummy1[1] = 0. Not a yield despite the name. 1 byte.
 */
void Evt_next2(void);

/*
 *  0x8A  Vib_set0
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 const 00, +2 u16 data0, +4 u16 data1
 *  Handler: Vib_set0 (SCE2.C); retail call sites: 295
 *
 *  Queues a small-motor rumble for the controller: Pad_vib_set0(Time, Attr).
 *
 *  Parameters:
 *    data0 (+2, u16): Duration in frames (0 does nothing).
 *    data1 (+4, u16): Delay/attribute value stored in the request's Delay field.
 *
 *  Notes:
 *    - Layout 8A 00 time(2) attr(2).
 */
void Vib_set0(int data0, int data1);

/*
 *  0x8B  Vib_set1
 *
 *  Length: 6 bytes. Layout: opcode byte, +1 u8 Id, +2 u16 data0, +4 u16 data1
 *  Handler: Vib_set1 (SCE2.C); retail call sites: 449
 *
 *  Queues a large-motor rumble: Pad_vib_set1(Time, Id, Attr).
 *
 *  Parameters:
 *    Id (+1, u8): Large-motor power 0-255 (not an identifier).
 *    data0 (+2, u16): Duration in frames.
 *    data1 (+4, u16): Delay/attribute value.
 */
void Vib_set1(int Id, int data0, int data1);

/*
 *  0x8C  Vib_fade_set
 *
 *  Length: 8 bytes. Layout: opcode byte, +1 const 00, +2 u8 data0, +3 u8 data1, +4 u16 data2, +6
 *      u16 data3
 *  Handler: Vib_fade_set (SCE2.C); retail call sites: 437
 *
 *  Queues a large-motor rumble whose power ramps: Pad_vib_fade_set(Time, Pow_st, Pow_ed, Attr).
 *
 *  Parameters:
 *    data0 (+2, u8): Start power (Pow_st), 0-255.
 *    data1 (+3, u8): End power (Pow_ed), 0-255.
 *    data2 (+4, u16): Duration in frames.
 *    data3 (+6, u16): Delay/attribute value.
 *
 *  Notes:
 *    - Layout 8C 00 st ed time(2) attr(2).
 */
void Vib_fade_set(int data0, int data1, int data2, int data3);

/*
 *  0x8D  Item_aot_set2
 *
 *  Length: 24 bytes. Layout: opcode byte, +1 u8 Aot, +2 u8 Id, +3 u8 Type, +4 u8 nFloor, +5 u8
 *      Super, +6 s16 X, +8 s16 Z, +10 u16 W, +12 u16 D, +14 u16 iItem, +16 u16 nItem, +18 u16
 *      Item_flg, +20 u8 Om_no, +21 u8 Action, +22 u8 Rnd_flg, +23 const 00
 *  Handler: Item_aot_set2 (SCE1.C); retail call sites: 518
 *
 *  Extreme Battle variant of Item_aot_set: while the room's Map_flg bit is clear, a random roll
 *  first sets bit Item_flg in either the ExData array or the taken-flag array.
 *
 *  Parameters:
 *    Aot (+1, u8): AOT slot number 0-31 (G.Sce_aot[32]). The slot is pointed at this record's bytes
 *        +2 onward, so the script bytes themselves become the live AOT record; re-using a slot
 *        number replaces the entry.
 *    Id (+2, u8): AOT type from SCENARIO.H (0 SCE_NOTHING .. 14 SCE_WINDOWS); selects the trigger
 *        handler in Sce_at_jump_tbl and fixes the meaning of Data0..Data2. Constants: trigger
 *        area ids from SCE_NOTHING to SCE_WINDOWS (SCENARIO.H).
 *    Type (+3, u8): AOT trigger flags, attribute bits (SAT_AUTO 0x00, SAT_PL 0x01,
 *        SAT_EM 0x02, SAT_OM 0x04 (objects), SAT_SU 0x08 (sub-player), SAT_MANUAL 0x10,
 *        SAT_FRONT 0x20, SAT_UNDER 0x40, SCE_POINT4 0x80). Retail uses 0x31 (3151 of 3790 call
 *        sites), 0x41, 0x21, 0x42, 0x51, 0x00 and a few others. Constants: SAT_AUTO ..
 *        SCE_POINT4, OR'ed together (SCENARIO.H).
 *    nFloor (+4, u8): floor level the trigger lives on; world Y = nFloor * -1800. Bit 7 set means
 *        the floor is not compared (all floors). Constants: SCE_FLOOR_ANY (SCENARIO.H).
 *    Super (+5, u8): parent selector. Bit 7 set attaches the box to a work: bit 6 clear =
 *        G.Ob_model[Super & 0x3F], bit 6 set = G.pEnemy[Super & 0x3F]; X/Z are then relative to
 *        that work's position. 0 in 3762 of 3790 retail call sites; the others are 0x80-0x82
 *        (objects) and 0xC2/0xC3 (enemies). Constants: SCE_SUPER_ATTACH, | SCE_SUPER_ENEMY,
 *        | number (SCENARIO.H).
 *    X (+6, s16): box corner X, signed world units (relative to the parent when Super bit 7 is
 *        set).
 *    Z (+8, s16): box corner Z, signed world units.
 *    W (+10, u16): box width along X, unsigned world units.
 *    D (+12, u16): box depth along Z, unsigned world units.
 *    iItem (+14, u16): item Id given by the pickup.
 *    nItem (+16, u16): quantity given by the pickup.
 *    Item_flg (+18, u16): bit number in Item_flg / Item_flg2 recording "already taken" (see
 *        Item_aot_set Item_flg).
 *    Om_no (+20, u8): Ob_model slot (0-31) of the item's visible model; 0xFF or any value >= 32
 *        means no model.
 *    Action (+21, u8): pickup action stored in the model's Free0: ITEM_ACTION_NORMAL 0 stand,
 *        ITEM_ACTION_KNEEL 1 kneel, bit 1 (value 2, ITEM_ACTION_BE_FLG) additionally sets the model
 *        Be_flg to OM_SLOT_FREED (hidden). Constants: ITEM_ACTION_*, OR'ed together (SCENARIO.H).
 *    Rnd_flg (+22, u8): percent chance (0-100) that the item flag goes to the ExData array instead
 *        of Item_flg; 0 in all retail uses.
 *
 *  Notes:
 *    - 24 bytes. Extra fields Rnd_flg and a trailing 0x00. The flag arrays are Item_flg/EX_0 (stage
 *      0-3) and Item_flg2/EX_1. Occurs only in the Extreme Battle rooms.
 *    - The roll is made only while the room's Map_flg bit is clear, and sets bit Item_flg in one of
 *      the two arrays. The area is then disabled if the bit is set in Item_flg/Item_flg2, so
 *      on that pass the item remains only when the roll goes to the ExData array.
 */
void Item_aot_set2(int Aot, int Id, int Type, int nFloor, int Super, int X, int Z, int W, int D, int iItem, int nItem, int Item_flg, int Om_no, int Action, int Rnd_flg);

/*
 *  0x8E  Sce_em_set2
 *
 *  Length: 24 bytes. Layout: opcode byte, +1 const 00, +2 s8 Em_no, +3 u8 Id, +4 u16 Type, +6 u8
 *      nFloor, +7 u8 Sound_flg, +8 u8 Model_type, +9 u8 Em_set_flg, +10 s16 Pos_x, +12 s16 Pos_y,
 *      +14 s16 Pos_z, +16 s16 Cdir_y, +18 s16 Motion, +20 s16 Ctr_flg, +22 u8 Rnd_flg, +23 const 00
 *  Handler: Sce_em_set2 (SCE2.C); retail call sites: 680
 *
 *  Extreme Battle variant of Sce_em_set: while the room's Map_flg bit is clear, a random roll sets
 *  bit Em_set_flg either in ExData2/ExData3 or in Enemy_flg/Enemy_flg2. The enemy then spawns
 *  unless the bit is set in the Enemy_flg array (Em_set_flg 0xFF always spawns).
 *
 *  Parameters:
 *    Em_no (+2, s8): Enemy slot number: stored in G.pEnemy[Em_no + 2]; -1 selects the sub-player
 *        slot. This is the number later used by Work_set(EM_WK, n).
 *    Id (+3, u8): Enemy model Id (EMD file number); selects the Em_bin_load and the model/kind.
 *    Type (+4, u16): Enemy Type word stored verbatim; bit 0x4000 (EM_TYPE_SCE_FLG) locks the neck (Neck_flg =
 *        LOCK_BODY_YAW | FREEZE_PITCH | SCE_SPEED).
 *    nFloor (+6, u8): Floor level; Ground = -1800 * nFloor.
 *    Sound_flg (+7, u8): Sound bank pair number (Se_type); also tracked in Sce.Se_tmp0/Se_tmp1.
 *    Model_type (+8, u8): Model type byte, handled as in Sce_em_set.
 *    Em_set_flg (+9, u8): Spawn flag bit: the enemy is not spawned when this bit is already set in
 *        Enemy_flg (stage 0-2) or Enemy_flg2 (stage 3+, or STAT_SPECIAL_RUN); 0xFF = no flag,
 *        always spawn.
 *    Pos_x (+10, s16): world position X, signed.
 *    Pos_y (+12, s16): world position Y (negative = up), signed.
 *    Pos_z (+14, s16): world position Z, signed.
 *    Cdir_y (+16, s16): rotation about Y (heading; 4096 units per full turn), signed.
 *    Motion (+18, s16): Initial Timer0 value (SHORT).
 *    Ctr_flg (+20, s16): Initial Timer1 value (SHORT), copied to Sce_flg when Motion is nonzero.
 *        Constants: the Sce_flg bits (SCD_DEF.H).
 *    Rnd_flg (+22, u8): Percent chance (0-100) that Em_set_flg is set in the ExData array instead
 *        of the Enemy_flg array; retail 0 or 100.
 *
 *  Notes:
 *    - 24 bytes. Layout is Sce_em_set plus Rnd_flg (+22) and a trailing 0x00.
 */
void Sce_em_set2(int Em_no, int Id, int Type, int nFloor, int Sound_flg, int Model_type, int Em_set_flg, int Pos_x, int Pos_y, int Pos_z, int Cdir_y, int Motion, int Ctr_flg, int Rnd_flg);

#endif      // SCD_OP_H
