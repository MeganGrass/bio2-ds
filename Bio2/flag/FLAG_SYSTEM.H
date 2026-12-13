/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_SYSTEM.H
 */

#ifndef FLAG_SYSTEM_H
#define FLAG_SYSTEM_H

#define SYS_TOFU_SURVIVOR           (1UL << 0)  // G.System_flg: To-Fu Survivor run, set only with SYS_4TH_SURVIVOR; kept by Init_global
#define SYS_INTRO_PENDING           (1UL << 1)  // play the intro: set at boot and after a demo not skipped; cleared by Capcom_logo or Title_init
#define SYS_TIMER_EXPIRED           (1UL << 2)  // timer has expired (0:00)
#define SYS_4TH_SURVIVOR            (1UL << 3)  // 4th Survivor / To-Fu run: timer counts up; set by Title_information and the MEM_CARD.C load
#define SYS_SURVIVOR_INTRO          (1UL << 4)  // room 304 script tests and sets it to run the intro once; kept by Init_global; no C code sets, clears or tests it
#define SYS_EASY_MODE               (1UL << 5)  // easy difficulty
#define SYS_WESTERN_VER             (1UL << 6)  // western version: alternate enemy life, 1.5x damage under 41, ITEM_30 pickup of 2; in Japan also aiming, menus
#define SYS_NEW_GAME_DIED           (1UL << 7)  // set by Game_loop for a new never-saved scenario A game that died; kept by Init_global
#define SYS_DIE_BLOOD               (1UL << 8)  // death demo blood effect on
#define SYS_MOVIE                   (1UL << 9)  // STR movie playing: Swap_Cbuff runs Movie(); pause and status/config screens blocked
#define SYS_MEM_CARD                (1UL << 10) // memory card load: set before the MEM_CARD task for load mode; the task sets it if load ends without Load_pop
#define SYS_JAPAN_VER               (1UL << 11) // Japan: set at boot (Init_system), never elsewhere; changes death demo, enemy vibration, messages, title menu
#define SYS_RESET                   (1UL << 12) // soft game reset: set by Pad_set when a demo ends or is skipped and by Config_exit; main restarts
#define SYS_DEMO_MODE               (1UL << 13) // demo playback: set by Title_main_select, cleared by Init_global
#define SYS_CURTAIN_OFF             (1UL << 14) // set during a door transition and while the status, config or save screen runs: curtain tiles not drawn
#define SYS_MOVIE_UPDATE            (1UL << 15) // movie display state: Movie() copies Movie_Isrgb24 and the width into the other display environment
#define SYS_FADE_OUT                (1UL << 16) // fade out pending: set by Game_loop; main draws the fade, DOOR.C waits for it
#define SYS_NEW_GAME                (1UL << 17) // new game started from the title menu; cleared by Title_main_load and Init_global
#define SYS_SAVE_GAME               (1UL << 18) // save requested by the save-point confirmation (SCE_AT.C); Game_loop clears it and starts MEM_CARD.BIN
#define SYS_ARRANGE                 (1UL << 19) // Arrange Mode on
#define SYS_PSP_OFF                 (1UL << 20) // camera sprites off (Psp_set and Psp_trans skipped); set by the death demo
#define SYS_ENDING                  (1UL << 21) // end game: Game_loop chains ENDING.BIN while set; set by the ending scripts (rooms 11C, 700, 703, G00); Result_exit sets it around its save; pause blocked
#define SYS_BIT22                   (1UL << 22) // unused by C code
#define SYS_BIT23                   (1UL << 23) // unused by C code
#define SYS_EX_BATTLE               (1UL << 24) // Extra Battle mode: set by Title_ex_init, MEM_CARD.C load and ENDING.C; kept by Init_global
#define SYS_DOOR                    (1UL << 25) // door sequence in progress: set by Set_door and Door_init, cleared by Door_exit, Door_ex_end, Door_ex_result
#define SYS_GAME_OVER               (1UL << 26) // game over: set by enemy death code and Pl_life_down; Game_loop starts TASK_DIEDEMO and clears it
#define SYS_CONFIG                  (1UL << 27) // CONFIG.BIN: in game a request cleared before the overlay starts; stays set while it runs from the title
#define SYS_SPAD_STACK              (1UL << 28) // set or reset SpadStack
#define SYS_BS_READ_SKIP            (1UL << 29) // Bg_draw skips the BS file CD read once and clears it; nothing sets it
#define SYS_IN_GAME                 (1UL << 30) // in game: set in Title_game_init; cleared by Die_move_end and Init_global
#define SYS_PAD_REPEAT              (1UL << 31) // pad auto-repeat tick set by Pad_set; menu code accepts a repeated direction

#endif     // FLAG_SYSTEM_H
