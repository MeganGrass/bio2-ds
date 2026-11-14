/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\def\FLAG.H
 */

#ifndef FLAG_H
#define FLAG_H

#define SOUND_CORE_CURSOR           0x04040000  // Menu cursor move SE (CNF_SE)
#define SOUND_CORE_CANCEL           0x04050000  // Menu cancel SE (CNF_SE)
#define SOUND_CORE_CONFIRM          0x04060000  // Menu confirm SE (CNF_SE)

#define BG_MODE_CLEAR               2           // Clear screen using TILE structure (Bg_set_mode() function sets this)

// G.System_flg -- every bit mapped against current Bio2\prog usage (2026-11-12)
#define SYS_TOFU_SURVIVOR           (1UL << 0)   // To-Fu Survivor On/Off
#define SYS_INTRO_PENDING           (1UL << 1)   // Set at boot; Capcom_logo clears it when Padoff_stop_flg[1][1] == 2
#define SYS_TIMER_EXPIRED           (1UL << 2)   // Timer has expired (0:00)
#define SYS_TIMER                   (1UL << 3)   // Timer On/Off (also the 4th Survivor start selector in Title_game_init)
#define SYS_ROOM_LOAD_WAIT          (1UL << 4)   // beta source only (Room_set/Em_set_init): room-load synchronisation flag, cleared once initial room setup finishes, waited on with Task_sleep before continuing. Unreferenced in Bio2\prog -- the preserve-mask at MAIN.C:730 keeps whatever value it already has across Init_global, but nothing here sets, clears, or tests it
#define SYS_EASY_MODE               (1UL << 5)   // Easy Mode On/Off
#define SYS_ALT_DATA_SET            (1UL << 6)   // selects the alternate life/message/item data tables; set once at boot (Init_system), never cleared in this build
#define SYS_FRESH_START             (1UL << 7)   // set once when a new, non-arrange, non-save-continued game begins in scenario A; no code in this tree reads it back
#define SYS_DIE_BLOOD               (1UL << 8)   // Death demo blood effect On/Off
#define SYS_STR_MOVIE               (1UL << 9)   // STR movie is streaming; Swap_Cbuff and the OPENING and Capcom_logo paths test it
#define SYS_CARD_LOAD               (1UL << 10)  // Memory card load (dual use: input mode and success result)
#define SYS_ALT_DEATH_FX            (1UL << 11)  // in Bio2\prog (read-only, no setter found): gates Die_blood_move_init, offsets vibration intensity on several enemy bite attacks, and selects an alternate Die_vcut_set camera-cut table. The beta source tree's Init_global instead sets this bit unconditionally every reset to gate a debug Padd2_menu() call; retail's own Init_global preserve-mask (MAIN.C:730) keeps whatever value this bit already had but never sets it, so it reads permanently 0 in the shipped tree -- every one of the above checks is a dead branch there
#define SYS_RESET                   (1UL << 12)  // Soft Game Reset (set on demo divergence when SYS_IN_GAME is clear)
#define SYS_DEMO_MODE               (1UL << 13)  // Demo Mode On/Off
#define SYS_DOOR_INIT               (1UL << 14)  // Initialize Door Routine - Set_door() function
#define SYS_XA_MOVIE                (1UL << 15)  // XA Movie is currently streaming
#define SYS_FADE_OUT                (1UL << 16)  // Fade out
#define SYS_NEW_GAME                (1UL << 17)  // New game
#define SYS_SAVE_GAME               (1UL << 18)  // Save Game (MEMCARD.BIN)
#define SYS_ARRANGE                 (1UL << 19)  // Arrange Mode On/Off
#define SYS_PSP_TRANS               (1UL << 20)  // Camera Sprite On/Off - Psp_trans() function
#define SYS_ENDING                  (1UL << 21)  // End Game (ENDING.BIN)
#define SYS_DEBUG_MENU_GATE         (1UL << 22)  // beta source only (Init_global): set unconditionally every reset to gate a per-frame Debug_menu() call. Unreferenced in Bio2\prog, and not in retail's Init_global preserve-mask (MAIN.C:730) either, so it can never become set there
#define SYS_DEBUG_STOP_MODE         (1UL << 23)  // beta source only (Init_global): set unconditionally every reset to toggle a frame-step/pause debug mode (Stop_mode). Unreferenced in Bio2\prog, and not in retail's Init_global preserve-mask either, so it can never become set there
#define SYS_EX_BATTLE               (1UL << 24)  // Ex Battle
#define SYS_DOOR_PROCESS            (1UL << 25)  // Door_main() is parsing function table (Door_proc_tbl)
#define SYS_GAME_OVER               (1UL << 26)  // Game Over (DIEDEMO.BIN)
#define SYS_CONFIG                  (1UL << 27)  // Configuration (CONFIG.BIN)
#define SYS_SPAD_STACK              (1UL << 28)  // Re/Set SpadStack
#define SYS_BS_READ_SKIP            (1UL << 29)  // Set: the BS file CD read is skipped in Bg_draw
#define SYS_IN_GAME                 (1UL << 30)  // Set in Title_game_init; cleared by Init_global (soft reset, session end, teardown)
#define SYS_PAD_REPEAT              (1UL << 31)  // Pad_set repeat logic, sign bit

// G.Status_flg -- every bit mapped against current Bio2\prog usage (2026-11-12)
// bit 0 (0x1): unused -- no reference found anywhere in Bio2\prog
#define STAT_QUAKE_RASTA            (1UL << 1)   // Screen quake with Scr_rasta (Scr_quake)
#define STAT_QUAKE_LARGE            (1UL << 2)   // Screen quake, large amplitude
#define STAT_QUAKE_SMALL            (1UL << 3)   // Screen quake, small amplitude
#define STAT_CINESCO                (1UL << 4)   // Letterbox Mode On/Off (For Cutscenes)
#define STAT_XA_VOICE               (1UL << 5)   // XA Voice is currently streaming
#define STAT_PL_BUSY                (1UL << 6)   // Player busy or locked (damage, death, stairs, drawer, timed actions, armed, item get); Sce_Hikidashi and the Start menu gate on it
#define STAT_BG_HOLD                (1UL << 7)   // Holds a pending background change: Swap_Cbuff sets Bg_chg_flg only while this is clear
#define STAT_CAM_LOCK               (1UL << 8)   // Camera Lock On/Off
#define STAT_GUEST_REG              (1UL << 9)   // Guest fingerprint registration pending (Computer613, cases 0, 7 and 10)
#define STAT_ROOM_ENTRY_A           (1UL << 10)  // cleared alongside STAT_ROOM_ENTRY_B in SCE0.C's room-entry reset (SCE0.C:510, right beside Room_enemy_flg/Room_player_flg being zeroed). No setter found in Bio2\prog or the beta source tree -- this bit is always cleared, never set, in either
#define STAT_ROOM_ENTRY_B           (1UL << 11)  // cleared alongside STAT_ROOM_ENTRY_A in SCE0.C's room-entry reset (SCE0.C:509). No setter found in Bio2\prog or the beta source tree; distinct from the unrelated per-enemy ENEMY_WORK.Status_flg bit 0x800, which both trees do use
// bit 12 (0x1000): unused as a flag -- only ever appears as a Memclr byte-count argument starting at this field, never set/cleared/tested
#define STAT_PUSH_OBJ               (1UL << 13)  // Pushing a movable object (set by Om_move; read by the push routine and its exit)
#define STAT_EX_SAVE                (1UL << 14)  // Save holds Ex-mode data (Save_push sets it; ENDING takes the Ex branch on it)
#define STAT_STATUS_SCREEN          (1UL << 15)  // Status Screen On/Off
#define STAT_MIRROR_MATRIX          (1UL << 16)  // Mirror Matrix On/Off (Mirror Reflection)
#define STAT_DOOR_LOAD              (1UL << 17)  // Door load pending (Door_* routines)
#define STAT_TAMA_PENDING           (1UL << 18)  // cross-enemy flag: set only for enemy type 0x11 to request a Tama_ck_i (bullet/weapon) check against the player; consumed and cleared once that check runs
#define STAT_ROOM_FADE              (1UL << 19)  // Room fade (Sce_fade_chk, SCE0.C)
#define STAT_BG_JUST_DRAWN          (1UL << 20)  // set for one frame right after Bg_draw() runs; gates pad-input processing alongside STAT_CINESCO, cleared at the next frame's top alongside STAT_INSPECT
#define STAT_INSPECT                (1UL << 21)  // Player pressed Check/Inspect button On/Off
#define STAT_DOOR_BG_CLEAR          (1UL << 22)  // Set_door: background clear (Bg_set_mode BG_MODE_CLEAR)
#define STAT_INF_AMMO               (1UL << 23)  // Infinite Ammo On/Off
#define STAT_EVENT_PENDING          (1UL << 24)  // when set, skips the per-frame Doordemo/timer handling and jumps straight to the event check
#define STAT_SPECIAL_RUN            (1UL << 25)  // Set with SYS_TIMER on the Title path
#define STAT_EASY_MODE              (1UL << 26)  // Easy Mode On/Off
#define STAT_TIMER                  (1UL << 27)  // Timer On/Off
#define STAT_SUB_PLAYER             (1UL << 28)  // Partner On/Off
#define STAT_ARRANGE_SAVED          (1UL << 29)  // Set in Save_push when SYS_ARRANGE is set; Load_pop reads it back
#define STAT_SCENARIO_B             (1UL << 30)  // OFF=A, ON=B
#define STAT_PLAYER                 (1UL << 31)  // OFF=PL0, ON=PL1

#define DOORDEMO_IDLE               0  // not running a door demo
#define DOORDEMO_FADE_OUT           1  // waits for the message box and pre-door fade-out to finish; if the Status Screen/Save Game isn't busy, opens the door and jumps into the fade-in step, otherwise sets up a longer fade and advances
#define DOORDEMO_ROOM_SWAP          2  // waits for the fade, then runs the Save Game/Status Screen handling for the room change before advancing
#define DOORDEMO_PLAYER_RESET       3  // resets Player_move's state for the new room, then falls into the fade-in step
#define DOORDEMO_STOP_FLG_ONLY      4  // sets G.Stop_flg then advances straight to DOORDEMO_FADE_IN; no setter found in Bio2\prog or the beta source tree
#define DOORDEMO_FADE_IN            5  // waits for the post-door fade-in to finish, then returns to DOORDEMO_IDLE
#define DOORDEMO_MOVIE_WAIT         6  // beta source only: set by Movie_cinesco_init's caller when a cinescope movie (Attribute bit 8) starts, to pause this state machine while it plays; cleared back to DOORDEMO_IDLE when that movie ends. Unreferenced in Bio2\prog -- MOVIE.C still tests the same Attribute bit, but no longer touches this flag
#define DOORDEMO_EXIT_WINDOWS       7  // runs the Windows task (menu/inventory screen), then returns to DOORDEMO_IDLE

// G.Stop_flg -- every bit mapped against current Bio2\prog usage (2026-11-13). Bits 0-23 are a
// script-settable subsystem-stop mask: Message_on's 16-bit Stop_data operand is shifted left 0x10
// and OR'd in (SCE1.C), so any of bits 16-31 can be asserted directly from scenario-script data with
// no fixed per-bit source meaning; bits 0-15 are reachable only that way and have no isolated
// hardcoded site at all. Bits 24-31 below are the ones with a real, repeatable hardcoded meaning.
#define STOP_PAD_LOCK               (1UL << 24)  // restricts G.Key to only bits 0x3C00 while set; a pad-input-lock gate used alongside STAT_CINESCO/STAT_CAM_LOCK during cutscenes
#define STOP_ROOM_TRANS             (1UL << 25)  // set during a death-demo sub-stage and specific room/event-trigger transitions
// bit 26 (0x4000000): only ever touched as part of a composite with other bits 24-31 (0xFF000000/0xFC000000/0xEF000000/0x7F000000); no isolated hardcoded site
#define STOP_OBJ_MOVE               (1UL << 27)  // object-model movement/update gate (Om_move)
#define STOP_ESP_FX                 (1UL << 28)  // pauses particle/effect (ESP) processing
#define STOP_ENEMY_MOVE             (1UL << 29)  // halts per-enemy movement/routine processing; tested as an early-out guard at the top of every enemy overlay's move function
#define STOP_DIEDEMO_ALT            (1UL << 30)  // alternates with STOP_ALL depending on a death-demo phase parity check
#define STOP_ALL                    (1UL << 31)  // master pause gate; tested via the (INT)G.Stop_flg < 0 sign idiom in several files

// G.Room_enemy_flg -- every confirmed bit mapped (2026-11-13). Some code reads this field combined
// with the adjacent G.Room_player_flg as one 32-bit value (*(ULONG*)&G.Room_enemy_flg) -- that
// composite actually tests ROOM_PF_* bits below, not a 17th/18th/19th/20th Room_enemy_flg bit.
#define ROOM_EF_LATCH_A     (1U << 0)   // one-time "already triggered" latch for a per-room enemy behavior
// bits 1-3 (0x2/0x4/0x8): unused -- no reference found in Bio2\prog
#define ROOM_EF_SOUND_DONE  (1U << 4)   // one-shot-sound-played latch
#define ROOM_EF_ALERT       (1U << 5)   // shared room-wide alert/aggro state, tested across many enemy types
#define ROOM_EF_COMBAT      (1U << 6)   // secondary room-wide combat state, often paired with ROOM_EF_ALERT
#define ROOM_EF_LATCH_B     (1U << 7)   // another one-shot latch, symmetric to ROOM_EF_SOUND_DONE
#define ROOM_EF_LATCH_C     (1U << 8)   // one-shot latch, single site

// G.Room_player_flg -- every confirmed bit mapped (2026-11-13)
#define ROOM_PF_STATE_A     (1U << 0)   // player-state latch (vulnerability/busy check read by enemies)
#define ROOM_PF_STATE_B     (1U << 1)   // player-state latch, distinct from ROOM_PF_STATE_A
#define ROOM_PF_LANDED      (1U << 2)   // raised on landing
#define ROOM_PF_WEAPON_A    (1U << 3)   // weapon-related player state, always paired with ROOM_PF_WEAPON_B
#define ROOM_PF_WEAPON_B    (1U << 4)   // weapon-related player state, always paired with ROOM_PF_WEAPON_A

// Moji.Mess_flg -- see tagMOJIDISP in DOOR.H for MESS_FLG_* (declared with the struct)

// G.SaveData.Zapping_flg[2] -- a 64-bit Flg_on/Flg_off/Flg_ck bit-vector (SUB.C), not a plain word.
// Gates Leon/Claire character-swap scenario transitions; per-index story meaning isn't fully
// recoverable from C alone, so these are generic indexed names with a behavioral comment each,
// not invented narrative labels. Confirmed indices only -- many more may exist in data not reachable
// from current Bio2\prog source.
#define ZAPPING_EVENT_5   5   // selects an enemy-spawn-table variant (EM_SET.C); also tested in ROOM.C/SPL.C
#define ZAPPING_EVENT_6   6   // selects an enemy-spawn-table variant (EM_SET.C); odd enemy Ids pick this over ZAPPING_EVENT_5
#define ZAPPING_EVENT_15  15  // selects an enemy-spawn-table variant (EM_SET.C)
#define ZAPPING_EVENT_16  16  // combined with STAT_SCENARIO_B to pick a Cut_change() destination (EM23.C)
#define ZAPPING_EVENT_18  18  // epilogue-branch selector in ENDING.C's end-game sequence
#define ZAPPING_EVENT_19  19  // epilogue-branch selector in ENDING.C's end-game sequence
#define ZAPPING_EVENT_20  20  // epilogue-branch selector in ENDING.C's end-game sequence
#define ZAPPING_EVENT_21  21  // epilogue-branch selector in ENDING.C's end-game sequence
#define ZAPPING_EVENT_63  63  // EX-Battle session marker; tied to SYS_EX_BATTLE (GAME.C), cleared on door transitions (DOOR_EX.C)

#endif      // FLAG_H