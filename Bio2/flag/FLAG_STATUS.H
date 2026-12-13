/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_STATUS.H
 */

#ifndef FLAG_STATUS_H
#define FLAG_STATUS_H

#define STAT_QUAKE_RASTA            (1UL << 1)  // G.Status_flg (bits 0 and 12 unused): screen quake uses Scr_rasta (Scr_quake); MEM_CARD.C also saves SYS_WESTERN_VER in it
#define STAT_QUAKE_LARGE            (1UL << 2)  // screen quake, large amplitude
#define STAT_QUAKE_SMALL            (1UL << 3)  // screen quake, small amplitude
#define STAT_CINESCO                (1UL << 4)  // cutscene letterbox: Draw ramps the curtain up; pause and status screens blocked; PAD.C ignores MESS_ON
#define STAT_VOICE_OVER             (1UL << 5)  // XA voice streaming
#define STAT_PL_BUSY                (1UL << 6)  // player busy or locked (damage, death, stairs, item get, message, status screen); gates Sce_Hikidashi
#define STAT_BG_HOLD                (1UL << 7)  // player motion holds the camera cut: set with STAT_PL_BUSY; Swap_Cbuff sets no Bg_chg_flg while set
#define STAT_CAM_LOCK               (1UL << 8)  // camera lock
#define STAT_GUEST_REG              (1UL << 9)  // guest fingerprint registration pending (Computer613)
#define STAT_BIT10                  (1UL << 10) // never set by C code; cleared on room entry (SCE0.C)
#define STAT_BIT11                  (1UL << 11) // never set by C code; cleared on room entry (SCE0.C)
#define STAT_OM_MOVE                (1UL << 13) // pushing a movable object (set by Om_move)
#define STAT_SAVEGAME_EX            (1UL << 14) // save holds Ex-mode data: set by Save_push in Extreme Battle, by ENDING and by Ending_next_set
#define STAT_STATUS_SCREEN          (1UL << 15) // status screen requested or open; with SYS_CONFIG, the option screen
#define STAT_MIRROR_MATRIX          (1UL << 16) // mirror reflection matrix on
#define STAT_DOOR_LOAD              (1UL << 17) // door load pending: set by Door_texture_load and Door_snd_trans, cleared when the door sound transfer ends
#define STAT_TAMA_CK                (1UL << 18) // ammo check request: set by PL_WEP.C every frame weapon 17 is held aimed, cleared by EM2B.C
#define STAT_FADE_CK                (1UL << 19) // set by stage 6 room scripts: green anti-B.O.W. gas tint (Sce_fade_ck, fade slot 2 at level 0x800); Set_room clears it
#define STAT_CAM_CHANGE             (1UL << 20) // set by Swap_Cbuff after Bg_draw and by Cut_chg/Cut_old; main loop clears it after Scheduler(); blocks pause
#define STAT_INSPECT                (1UL << 21) // check button pressed; main loop clears it after Scheduler()
#define STAT_BG_CLEAR               (1UL << 22) // one-shot request: Set_door calls BgSetMode(BG_MODE_CLEAR) and clears it; set by room scripts 108 and 505, no C code
#define STAT_INF_WEAPON_USED        (1UL << 23) // unlimited weapon (ITEM_15, 17, 18) used, set by Tama_ck_i; the ending takes 50 off the rank score
#define STAT_SKIP_UPDATE            (1UL << 24) // GAME.C skips the timer, script and movement update while set; nothing sets it
#define STAT_4TH_SURVIVOR           (1UL << 25) // special run: set with SYS_4TH_SURVIVOR by Title, and by ENDING for 4th Survivor or To-fu
#define STAT_EASY_MODE              (1UL << 26) // saved copy of SYS_EASY_MODE: set on a new game and in Save_push, restored by Load_pop
#define STAT_TIMER                  (1UL << 27) // on-screen timer on: Game_loop updates Count_down_timer (counts up under SYS_4TH_SURVIVOR)
#define STAT_SUB_PLAYER             (1UL << 28) // partner on
#define STAT_SAVEGAME_ARR           (1UL << 29) // set in Save_push when SYS_ARRANGE is set; Load_pop reads it back
#define STAT_SCENARIO_B             (1UL << 30) // clear = scenario A, set = B
#define STAT_PLAYER                 (1UL << 31) // clear = PL0, set = PL1

#define STAT_4TH_SURVIVOR_NO        6   // bit number from the top (31 - bit), for shift masks and Flg_on: STAT_4TH_SURVIVOR
#define STAT_SAVEGAME_EX_NO         17  // STAT_SAVEGAME_EX
#define STAT_QUAKE_SMALL_NO         28  // STAT_QUAKE_SMALL
#define STAT_QUAKE_LARGE_NO         29  // STAT_QUAKE_LARGE

#define STAT_NO_MASK(No)            (0x80000000 >> (No))  // Status_flg mask of a STAT_*_NO bit number

#endif     // FLAG_STATUS_H
