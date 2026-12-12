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

#include "TYPES.H"

enum
{
    MES_A00,      // E1_A1 lower line
    MES_A10,      // E1_A3 released, upper line
    MES_A11,      // E1_A3 released, lower line
    MES_A20,      // E1_A3 locked, upper line
    MES_A21,      // E1_A3 locked, lower line
    MES_CARD00,   // E1_A8 upper line
    MES_CARD01,   // E1_A8 lower line
    MES_CARD10,   // E1_A11 lower line
    MES_CARD20,   // E1_A13 lower line
    MES_PRESS,    // E1_PRESS_KEY lower line
};

enum
{
    DUMMY0,       // not used
    DUMMY1,       // not used
    MES_613_0,    // not used
    MES_613_1,    // not used
    MES_613_2,    // not used
    MES_613_3,    // not used
    MES_613_4,    // not used
    MES_613_5,    // not used
    MES_613_6,    // not used
    MES_613_7,    // not used
    MES_613_8,    // not used
    MES_613_9,    // not used
};

enum
{
    E1_INIT,           // allocate the work area, open the terminal
    E1_A1,             // title page
    E1_A3,             // door lock status
    E1_A8,             // card key hint
    E1_A9,             // offer the Blue Card Key
    E1_A10,            // wait for the answer, consume the card
    E1_A11,            // ID card check text
    E1_A12,            // unlock cuts
    E1_A13,            // lock released message
    E1_PRESS_KEY,      // press any key page (no state sets it)
    E1_PRESS_KEY2,     // any-key entry (no state sets it)
    E1_EXIT,           // close the terminal
    E1_EXIT2,          // not handled
    E1_EXIT3,          // not handled
};

enum
{
    E2_INIT,           // allocate the work area, open the terminal
    E2_SET_UP,         // title banner
    E2_SET_UP2,        // staff registry title
    E2_SET_UP3,        // accessing message
    E2_INPUT1,         // user name prompt
    E2_INPUT2,         // user name entry
    E2_NO_GUEST,       // name not accepted
    E2_GUEST,          // "GUEST" entered, sets STAT_GUEST_REG
    E2_ENTRY_END,      // please wait (entered with STAT_GUEST_REG set)
    E2_ENTRY_END2,     // registration complete
    E2_ENTRY_END3,     // registration validity, clears STAT_GUEST_REG
    E2_EXIT,           // close the terminal
    E2_EXIT2,          // close the terminal without the frame animation
};

/*
    DOOR LOCK SERVICE terminal task step, run each frame by Windows and
    stepped by G.Up_eve_rtn (E1_*): shows whether the hall side doors are
    locked and offers to use the Blue Card Key (ITEM_53), which is consumed to
    set COMMON_FLG_70 and play the unlock cuts. the JA/IT/DE/FR/ES builds also
    print up to two room message lines under the console
 */
VOID Computer200(VOID);

/*
    fingerprint and guest registration terminal task step, run each frame by
    Windows and stepped by G.Up_eve_rtn (E2_*): user name entry, where "GUEST"
    sets STAT_GUEST_REG and COMMON_FLG_91; entered with STAT_GUEST_REG set it
    shows the registration-complete pages and clears that flag. the
    JA/IT/DE/FR/ES builds also print up to two room message lines under the
    console
 */
VOID Computer613(VOID);

/*
    reset the console, sprites and keyboard cursor of
    pCom_work, save G.Next_cut_no, switch to a cut and sleep one frame

    Cut_no    cut to switch to
    Open_flg  nonzero plays a sound and animates the window frame open
 */
VOID Computer_init(ULONG Cut_no, ULONG Open_flg);

/*
    end the terminal: clear the event state, release the work area, restore
    the saved cut, resume the main task and end this task

    Close_flg nonzero plays a sound and animates the window frame closed first
 */
VOID Computer_exit(ULONG Close_flg);

#endif      // PC_EVENT_H
