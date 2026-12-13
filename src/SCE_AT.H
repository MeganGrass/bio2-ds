/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE_AT.H
 */

#ifndef SCE_AT_H
#define SCE_AT_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "SCE\SCE_SCRIPT.H"

#define SCE_RET_NONE                0   // Sce_at_check result: nothing to report; no caller reads it
#define SCE_RET_ACTION              1   // the checked work got a reaction (damage) or an action (kneeling pickup)

#define SCE_KEY_LOST_DISCARD        0               // G.Front_func_rtn of Key_lost: waiting for the answer to "discard the key?"
#define SCE_KEY_LOST_USE(slot)      ((slot) + 1)    // the key just used is in Item_work[slot]
#define SCE_KEY_LOST_SLOT(rtn)      ((rtn) - 1)     // the slot encoded by SCE_KEY_LOST_USE

#define SCE_HIKIDASHI_IDLE          0   // G.Front_func_rtn of Hikidashi_entrance, unnamed values count down per call: does nothing
#define SCE_HIKIDASHI_ASK           1   // ask whether to use the key or lock pick
#define SCE_HIKIDASHI_ANSWER        2   // wait for the answer and unlock the drawer
#define SCE_HIKIDASHI_CLOSE         4   // wait for the item screen to close
#define SCE_HIKIDASHI_TAKE          5   // open the item screen on the drawer's item
#define SCE_HIKIDASHI_CLOSEUP       35  // start of the wait on the close-up of an unlocked drawer

#define SCE_SAVE_CHECK              0   // G.Back_func_rtn of Save_entrance: look for an ink ribbon
#define SCE_SAVE_ANSWER             1   // wait for the answer to "save?"

#define SCE_ITEMBOX_INIT            0   // G.Back_func_rtn of Item_box_entrance: stop the game and start the lid sound
#define SCE_ITEMBOX_OPEN            1   // lid opening, speeding up
#define SCE_ITEMBOX_SLOW            2   // lid opening, slowing down
#define SCE_ITEMBOX_CLOSE           3   // wait a few frames, then reset the lid angle

typedef ULONG (*SCE_AT_FUNC)(VOID* pAot);

extern SCE_AOT* pCAot;
extern SCE_AT_FUNC Sce_at_jump_tbl[15];

/*
    test the registered AOTs against pEm and call the handler of each hit. an AOT is tested
    when its Type shares a bit with attribute and it is on pEm's floor (or on any floor).
    SAT_UNDER AOTs are tested at pEm's position (sets U_atari), SAT_FRONT ones 620 units in
    front of it (sets F_atari)

    pEm         work being tested; also stored in G.pEm
    attribute   SAT_PL, SAT_EM, SAT_OM or SAT_SPL: the kind of work pEm is
    auto_flg    SAT_AUTO = automatic AOTs, the handler of every hit is called;
                SAT_MANUAL = action-button AOTs, only the first hit with a nonzero Id
    returns     that handler's result (SAT_MANUAL), else SCE_RET_NONE
 */
ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg);

/*
    AOT 0x00: restore the atari values saved before the hit test

    pAot        not used
 */
ULONG Nothing(VOID* pAot);

/*
    AOT 0x01 door: start the door demo when the door needs no key or is unlocked; otherwise
    unlock it (without entering) when it opens from this side or the player has the key, or
    show the locked message. does nothing while the player stands on an object model, and only
    shows message 8 while a live partner has SPL_FLG_LEFT_BEHIND set (SplFree Move_flg)

    pAot        IN_DOOR_WORK of the door
 */
ULONG Sce_Door(VOID* pAot);

/*
    front function of Sce_Door: after the message, decrement the used key and, once it runs
    out, ask whether to discard it; a refusal leaves a count of 1
 */
VOID Key_lost(VOID);

/*
    AOT 0x02 item pickup

    pAot        SCE_ITEM_DATA of the item; item 30 is forced to 2 under SYS_WESTERN_VER
    returns     SCE_RET_ACTION when the player picks it up with an animation
                (ITEM_ACTION_KNEEL in Action), SCE_RET_NONE when the status screen opens directly
 */
ULONG Sce_Item(VOID* pAot);

/*
    AOT 0x03: does nothing

    pAot        not used
 */
ULONG Sce_Normal(VOID* pAot);

/*
    AOT 0x04: show a message

    pAot        Data0 message number, Data1 attribute (+0x300), Data2 high half of the stop-flag mask
 */
ULONG Sce_Message(VOID* pAot);

/*
    AOT 0x05: start a script event; does nothing while STOP_SCE is set

    pAot        Data0 task slot, byte 3 event number
 */
ULONG Sce_Event(VOID* pAot);

/*
    AOT 0x06: set or clear a flag bit; the word index uses only the low byte of Data1

    pAot        Data0 flag table, Data1 bit number, Data2 nonzero = set, 0 = clear
 */
ULONG Sce_Flg_chg(VOID* pAot);

/*
    AOT 0x07: set the water-surface Y (Water) of the checked work

    pAot        Data0 water-surface Y
 */
ULONG Sce_Water(VOID* pAot);

/*
    AOT 0x08: move the checked work and set EM_BE_SCRIPTED in its Be_flg

    pAot        Data0, Data1, Data2 x, y, z displacement
 */
ULONG Sce_Move(VOID* pAot);

/*
    AOT 0x09 typewriter: store the save-area number, stop the game and start Save_entrance as
    the back function

    pAot        not used; Data0 of pCAot is the save-area number
 */
ULONG Sce_Save(VOID* pAot);

/*
    back function of Sce_Save: ask whether to save when an ink ribbon (item 30) is carried; on
    yes set DOORDEMO_WAIT and SYS_SAVE_GAME, otherwise restore Stop_flg
 */
VOID Save_entrance(VOID);

/*
    AOT 0x0A item box: start Item_box_entrance as the back function

    pAot        not used; Data0 of pCAot is the lid object model, Data1 the tpage
 */
ULONG Sce_Itembox(VOID* pAot);

/*
    back function of Sce_Itembox: open the lid by rotating its object model, start the status
    screen in item box mode and, a few frames later, reset the lid angle
 */
VOID Item_box_entrance(VOID);

/*
    AOT 0x0B damage: damage the checked work; Life below 0 starts the death routine, otherwise
    the damage routine with Routine_1 = Data0, knocked away from the centre of pCAot's box, with
    pad vibration. skipped while Damage_cnt bit 7 is set; STATUS_FLG_JUST_HIT absorbs one hit

    pAot        Data0 Routine_1 of the damage routine, Data1 damage amount
    returns     SCE_RET_ACTION, also when the damage is skipped or absorbed
 */
ULONG Sce_Damage(VOID* pAot);

/*
    AOT 0x0C: open the status screen

    pAot        not used
 */
ULONG Sce_Status(VOID* pAot);

/*
    AOT 0x0D locked drawer or desk: once unlocked, show the close-up and start the item
    pickup; while locked, offer the key if carried

    pAot        Data0 Key_flg bit that unlocks it, Data1 index of the item AOT inside, Data2
                close-up camera cut
 */
ULONG Sce_Hikidashi(VOID* pAot);

/*
    front function of Sce_Hikidashi: SCE_HIKIDASHI_ASK and SCE_HIKIDASHI_ANSWER ask whether to
    use the key and consume it (nothing is consumed when Item_work[ITEM_SLOT_PERSONAL] holds ITEM_48). the
    close-up starts at SCE_HIKIDASHI_CLOSEUP and counts down to SCE_HIKIDASHI_TAKE, which opens
    the status screen on the item inside; SCE_HIKIDASHI_CLOSE waits for it to close, then
    unlocks the camera and clears OM_ENABLED and OM_FORCE_DRAW in the drawer model's Be_flg
 */
VOID Hikidashi_entrance(VOID);

/*
    AOT 0x0E: open a window

    pAot        byte 2 * 16 + byte 0 is the window number
 */
ULONG Sce_Windows(VOID* pAot);

/*
    per-frame AOT checks for the player, every live enemy, every enabled room object model and
    the partner; does nothing when the player is dead. the player also gets a manual check
    first while STAT_INSPECT is on. Water of each work is zeroed before its checks
 */
VOID Sce_at(VOID);

/*
    water-surface Y at a point: Data0 of the first water AOT (Id SCE_WATER) containing it; floor
    and Super are ignored

    Pos_x       x of the point
    Pos_z       z of the point
    returns     the water-surface Y, or 0 when no water AOT contains the point
 */
LONG Water_ck(LONG Pos_x, LONG Pos_z);

/*
    floor type (footstep sound) at a point on a floor, scanning the room's floor table
    backwards; records with FLOOR_REC_OFF set in the floor field are skipped

    check_x     x of the point
    check_z     z of the point
    nfloor      floor number
    returns     the type of the first record containing the point, 0x1D when none does
 */
#if defined(SCE_AT_TU_ALT_DECL)
INT Floor_check(LONG check_x, LONG check_z, ULONG nfloor);
#else
UCHAR Floor_check(LONG check_x, LONG check_z, ULONG nfloor);
#endif

#endif      // SCE_AT_H
