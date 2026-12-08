/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PC_EVENT.H
 */

#ifndef PC_EVENT_H
#define PC_EVENT_H

#include "DEF\TYPES.H"

// indices into pc_mes_ofs (def\MSG_PC.H)
enum
{
    MES_A00,
    MES_A10,
    MES_A11,
    MES_A20,
    MES_A21,
    MES_CARD00,
    MES_CARD01,
    MES_CARD10,
    MES_CARD20,
    MES_PRESS,
};

// no code references these
enum
{
    DUMMY0,
    DUMMY1,
    MES_613_0,
    MES_613_1,
    MES_613_2,
    MES_613_3,
    MES_613_4,
    MES_613_5,
    MES_613_6,
    MES_613_7,
    MES_613_8,
    MES_613_9,
};

// Computer200 states (G.Up_eve_rtn)
enum
{
    E1_INIT,
    E1_A1,
    E1_A3,
    E1_A8,
    E1_A9,
    E1_A10,
    E1_A11,
    E1_A12,
    E1_A13,
    E1_PRESS_KEY,
    E1_PRESS_KEY2,
    E1_EXIT,
    E1_EXIT2,
    E1_EXIT3,
};

// Computer613 states (G.Up_eve_rtn)
enum
{
    E2_INIT,
    E2_SET_UP,
    E2_SET_UP2,
    E2_SET_UP3,
    E2_INPUT1,
    E2_INPUT2,
    E2_NO_GUEST,
    E2_GUEST,
    E2_ENTRY_END,
    E2_ENTRY_END2,
    E2_ENTRY_END3,
    E2_EXIT,
    E2_EXIT2,
};

/*
    per-frame handler for the DOOR LOCK SERVICE terminal, stepped by
    G.Up_eve_rtn: shows whether the hall side doors are locked, offers to use
    the ID card (item 0x35), and on use consumes it, sets COMMON_FLG_CARD_USED
    and plays the unlock cuts. draws the console and window each frame; the
    Japanese, Italian, German, French and Spanish builds also print up to two pc_mes_data lines under the console
 */
VOID Computer200(VOID);

/*
    per-frame handler for the fingerprint and guest-registration terminal,
    stepped by G.Up_eve_rtn: user name entry, where "GUEST" sets
    STAT_GUEST_REG and COMMON_FLG_GUEST_REG; when entered with STAT_GUEST_REG
    set it shows the registration-complete pages and clears that flag. draws
    the console and window each frame; the Japanese, Italian, German, French and Spanish builds also print up to two
    room messages under the console (the Italian, German, French and Spanish builds take them from pMessage_sub)
 */
VOID Computer613(VOID);

/*
    reset the console, sprites and keyboard cursor in pCom_work, save
    G.Next_cut_no, switch to cut Cut_no and sleep one frame; with Open_flg,
    play a sound and animate the window frame open, sleeping until done
 */
VOID Computer_init(ULONG Cut_no, ULONG Open_flg);

/*
    end the terminal: with Close_flg, play a sound and animate the frame
    closed; then clear the event state, release the work area, restore the
    saved cut, resume task 0 and end this task
 */
VOID Computer_exit(ULONG Close_flg);

#endif // PC_EVENT_H
