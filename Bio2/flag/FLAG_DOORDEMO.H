/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_DOORDEMO.H
 */

#ifndef FLAG_DOORDEMO_H
#define FLAG_DOORDEMO_H

#define DOORDEMO_IDLE           0   // Game.Doordemo_flg: no sequence; the pad opens the status/config screens and pauses only in this state
#define DOORDEMO_WAIT           1   // waits for the message box and fade, stops the game; door: Set_door and fade-in, else fade-out to SCREEN
#define DOORDEMO_SCREEN         2   // after the fade-out runs the config, status or save screen, then PLAYER_RESET; a timed-out player demo leaves Game_loop
#define DOORDEMO_PLAYER_RESET   3   // restarts the player's routine and starts the fade-in; used at game start and after the screens
#define DOORDEMO_STOP           4   // sets the STOP_MASK bits of G.Stop_flg, then FADE_IN (unused)
#define DOORDEMO_FADE_IN        5   // restores G.Stop_flg and returns to IDLE while the fade-in is still running
#define DOORDEMO_HOLD           6   // holds Game_loop one frame at a time until another task changes the state (unused)
#define DOORDEMO_WINDOWS        7   // runs the Windows task (computer terminals, G.Window_no) and returns to IDLE at once

#endif      // FLAG_DOORDEMO_H
