/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\FLAG.H
 */

#ifndef FLAG_H
#define FLAG_H

// background modes (Main.Bg_mode, set by Bg_set_mode)
#define BG_MODE_ROOM                0           // room background: Bg_draw on a change, otherwise the scroll buffers
#define BG_MODE_NONE                1           // neither the room background nor the clear tile is drawn
#define BG_MODE_CLEAR               2           // the flat colour clear tile (Main.Db[].Bg_clr) is drawn

// G.System_flg
#define SYS_TOFU_SURVIVOR           (1UL << 0)   // To-Fu Survivor On/Off
#define SYS_INTRO_PENDING           (1UL << 1)   // Set at boot; Capcom_logo clears it when Padoff_stop_flg[1][1] == 2
#define SYS_TIMER_EXPIRED           (1UL << 2)   // Timer has expired (0:00)
#define SYS_TIMER                   (1UL << 3)   // Timer On/Off (also the 4th Survivor start selector in Title_game_init)
#define SYS_ROOM_LOAD_WAIT          (1UL << 4)   // room-load synchronisation flag, cleared once initial room setup finishes; nothing in Bio2\prog sets, clears or tests it, its only reference is the preserve mask of Init_global (MAIN.C), which keeps its value
#define SYS_EASY_MODE               (1UL << 5)   // Easy Mode On/Off
#define SYS_ALT_DATA_SET            (1UL << 6)   // selects the alternate life/message/item data tables; every locale except Japanese: set at boot (Init_system), never cleared. Japan: cleared by Init_global and on one title-menu path, set by a title-menu choice or a loaded save (TITLE.C, MEM_CARD.C)
#define SYS_FRESH_START             (1UL << 7)   // set once when a new, non-arrange, non-save-continued game begins in scenario A; GAME.C reads it back only as a once-only latch in the same test that sets it, and Init_global keeps it
#define SYS_DIE_BLOOD               (1UL << 8)   // Death demo blood effect On/Off
#define SYS_MOVIE                   (1UL << 9)   // STR movie is streaming; Swap_Cbuff and the OPENING and Capcom_logo paths test it
#define SYS_CARD_LOAD               (1UL << 10)  // Memory card load (dual use: input mode and success result)
#define SYS_ALT_DEATH_FX            (1UL << 11)  // gates Die_blood_move_init, offsets vibration intensity on several enemy bite attacks, and selects an alternate Die_vcut_set camera-cut table. Japan: set at boot (Init_system). Every other locale: never set, so each of those checks is a dead branch
#define SYS_RESET                   (1UL << 12)  // Soft Game Reset: set by Pad_set when a demo is skipped (Start) or its recorded input runs out while SYS_IN_GAME is clear (PAD.C), and by CONFIG.C when the reset choice was made; Main tests it and restarts
#define SYS_DEMO_MODE               (1UL << 13)  // Demo Mode On/Off
#define SYS_DOOR_INIT               (1UL << 14)  // Initialize Door Routine - Set_door() function
#define SYS_XA_MOVIE                (1UL << 15)  // XA Movie is currently streaming
#define SYS_FADE_OUT                (1UL << 16)  // Fade out
#define SYS_NEW_GAME                (1UL << 17)  // New game
#define SYS_SAVE_GAME               (1UL << 18)  // Save Game (MEMCARD.BIN)
#define SYS_ARRANGE                 (1UL << 19)  // Arrange Mode On/Off
#define SYS_PSP_TRANS               (1UL << 20)  // Camera Sprite On/Off - Psp_trans() function
#define SYS_ENDING                  (1UL << 21)  // End Game (ENDING.BIN)
#define SYS_DEBUG_MENU_GATE         (1UL << 22)  // gates a per-frame Debug_menu() call; unreferenced in Bio2\prog and not in Init_global's preserve-mask, so it can never become set
#define SYS_DEBUG_STOP_MODE         (1UL << 23)  // toggles a frame-step/pause debug mode (Stop_mode); unreferenced in Bio2\prog and not in Init_global's preserve-mask, so it can never become set
#define SYS_EX_BATTLE               (1UL << 24)  // Ex Battle
#define SYS_DOOR_PROCESS            (1UL << 25)  // Door_main() is parsing function table (Door_proc_tbl)
#define SYS_GAME_OVER               (1UL << 26)  // Game Over (DIEDEMO.BIN)
#define SYS_CONFIG                  (1UL << 27)  // Configuration (CONFIG.BIN)
#define SYS_SPAD_STACK              (1UL << 28)  // Re/Set SpadStack
#define SYS_BS_READ_SKIP            (1UL << 29)  // Set: the BS file CD read is skipped in Bg_draw
#define SYS_IN_GAME                 (1UL << 30)  // Set in Title_game_init; cleared by Init_global (soft reset, session end, teardown)
#define SYS_PAD_REPEAT              (1UL << 31)  // Pad_set repeat logic, sign bit

// G.Status_flg
// bit 0 (0x1): unused -- no reference found anywhere in Bio2\prog
#define STAT_QUAKE_RASTA            (1UL << 1)   // Screen quake with Scr_rasta (Scr_quake); MEM_CARD.C also uses this bit in the saved Status_flg copy (Status_bak) to remember SYS_ALT_DATA_SET (Save_push sets it, Load_pop restores SYS_ALT_DATA_SET from it, the save list shows it)
#define STAT_QUAKE_LARGE            (1UL << 2)   // Screen quake, large amplitude
#define STAT_QUAKE_SMALL            (1UL << 3)   // Screen quake, small amplitude
#define STAT_CINESCO                (1UL << 4)   // Letterbox Mode On/Off (For Cutscenes)
#define STAT_XA_VOICE               (1UL << 5)   // XA Voice is currently streaming
#define STAT_PL_BUSY                (1UL << 6)   // Player busy or locked (damage, death, stairs, drawer, timed actions, armed, item get); Sce_Hikidashi and the Start menu gate on it
#define STAT_BG_HOLD                (1UL << 7)   // Holds a pending background change: Swap_Cbuff sets Bg_chg_flg only while this is clear
#define STAT_CAM_LOCK               (1UL << 8)   // Camera Lock On/Off
#define STAT_GUEST_REG              (1UL << 9)   // Guest fingerprint registration pending (Computer613, cases 0, 7 and 10)
#define STAT_ROOM_ENTRY_A           (1UL << 10)  // cleared alongside STAT_ROOM_ENTRY_B in SCE0.C's room-entry reset, next to Room_enemy_flg/Room_player_flg being zeroed; never set in Bio2\prog
#define STAT_ROOM_ENTRY_B           (1UL << 11)  // cleared alongside STAT_ROOM_ENTRY_A in SCE0.C's room-entry reset; never set in Bio2\prog; distinct from the unrelated per-enemy STATUS_FLG_ROOT_CK (prog\EM_SUB.H)
// bit 12 (0x1000): unused -- no reference found anywhere in Bio2\prog
#define STAT_PUSH_OBJ               (1UL << 13)  // Pushing a movable object (set by Om_move; read by the push routine and its exit)
#define STAT_EX_SAVE                (1UL << 14)  // Save holds Ex-mode data (Save_push sets it; ENDING takes the Ex branch on it)
#define STAT_STATUS_SCREEN          (1UL << 15)  // Status Screen On/Off
#define STAT_MIRROR_MATRIX          (1UL << 16)  // Mirror Matrix On/Off (Mirror Reflection)
#define STAT_DOOR_LOAD              (1UL << 17)  // Door load pending (Door_* routines)
#define STAT_TAMA_PENDING           (1UL << 18)  // request for a Tama_ck_i (bullet/weapon) check against the player: PL_WEP.C sets it every frame for weapon 17 (the player's type 0x11), EM2B.C clears it once the check passes
#define STAT_ROOM_FADE              (1UL << 19)  // Room fade (Sce_fade_chk, SCE0.C)
#define STAT_BG_JUST_DRAWN          (1UL << 20)  // set for one frame right after Bg_draw() runs; gates pad-input processing alongside STAT_CINESCO, cleared at the next frame's top alongside STAT_INSPECT
#define STAT_INSPECT                (1UL << 21)  // Player pressed Check/Inspect button On/Off
#define STAT_DOOR_BG_CLEAR          (1UL << 22)  // Set_door: background clear (Bg_set_mode BG_MODE_CLEAR)
#define STAT_INF_AMMO               (1UL << 23)  // Infinite Ammo On/Off
#define STAT_EVENT_PENDING          (1UL << 24)  // when set, skips the per-frame Doordemo/timer handling and jumps straight to the event check (GAME.C); nothing in Bio2\prog sets it, and Set_room's mask keeps its value
#define STAT_SPECIAL_RUN            (1UL << 25)  // Set with SYS_TIMER on the Title path
#define STAT_EASY_MODE              (1UL << 26)  // Easy Mode On/Off
#define STAT_TIMER                  (1UL << 27)  // Timer On/Off
#define STAT_SUB_PLAYER             (1UL << 28)  // Partner On/Off
#define STAT_ARRANGE_SAVED          (1UL << 29)  // Set in Save_push when SYS_ARRANGE is set; Load_pop reads it back
#define STAT_SCENARIO_B             (1UL << 30)  // OFF=A, ON=B
#define STAT_PLAYER                 (1UL << 31)  // OFF=PL0, ON=PL1
// the same bits counted from the top (31 - bit), for code that builds the mask with a shift or Flg_on
#define STAT_SPECIAL_RUN_NO         6
#define STAT_EX_SAVE_NO             17
#define STAT_QUAKE_SMALL_NO         28
#define STAT_QUAKE_LARGE_NO         29

#define DOORDEMO_IDLE               0  // not running a door demo
#define DOORDEMO_FADE_OUT           1  // waits for the message box and pre-door fade-out to finish; if the Status Screen/Save Game isn't busy, opens the door and jumps into the fade-in step, otherwise sets up a longer fade and advances
#define DOORDEMO_ROOM_SWAP          2  // waits for the fade, then runs the Save Game/Status Screen handling for the room change before advancing
#define DOORDEMO_PLAYER_RESET       3  // resets Player_move's state for the new room, then falls into the fade-in step
#define DOORDEMO_STOP_FLG_ONLY      4  // sets G.Stop_flg then advances straight to DOORDEMO_FADE_IN; never set in Bio2\prog
#define DOORDEMO_FADE_IN            5  // waits for the post-door fade-in to finish, then returns to DOORDEMO_IDLE
#define DOORDEMO_MOVIE_WAIT         6  // pauses this state machine while a cinescope movie (Attribute bit 8) plays; unreferenced in Bio2\prog
#define DOORDEMO_EXIT_WINDOWS       7  // runs the Windows task (menu/inventory screen), then returns to DOORDEMO_IDLE

// G.Stop_flg. Scripts can set bits 16-31 through Message_on, whose 16-bit Stop_data operand is shifted
// left 0x10 and OR'd in (SCE1.C), and any bit through the script flag opcodes (Flg_addr, def\FLG_ADDR.H).
// Bits 24-31 below are the ones the program code uses by name
#define STOP_PAD_LOCK               (1UL << 24)  // restricts G.Key to only KEY_PREV, KEY_NEXT, KEY_CONFIRM and KEY_CANCEL while set; a pad-input-lock gate used alongside STAT_CINESCO/STAT_CAM_LOCK during cutscenes
#define STOP_ROOM_TRANS             (1UL << 25)  // set during a death-demo sub-stage and specific room/event-trigger transitions
#define STOP_BIT26                  (1UL << 26)  // no code tests it; set and cleared only together with other bits of STOP_MASK
#define STOP_OBJ_MOVE               (1UL << 27)  // object-model movement/update gate (Om_move)
#define STOP_ESP_FX                 (1UL << 28)  // pauses particle/effect (ESP) processing
#define STOP_ENEMY_MOVE             (1UL << 29)  // halts per-enemy movement/routine processing; tested as an early-out guard at the top of every enemy overlay's move function
#define STOP_DIEDEMO_ALT            (1UL << 30)  // stops the sub-player: SPL.C freezes enemy slot 1 by it, in place of STOP_ENEMY_MOVE; the death demo sets it or STOP_ALL by a parity check
#define STOP_ALL                    (1UL << 31)  // stops the player: Player_move returns while it is set and Pl_before tests it, both as (INT)G.Stop_flg < 0
// all of bits 24-31
#define STOP_MASK                   (STOP_PAD_LOCK | STOP_ROOM_TRANS | STOP_BIT26 | STOP_OBJ_MOVE | \
                                     STOP_ESP_FX | STOP_ENEMY_MOVE | STOP_DIEDEMO_ALT | STOP_ALL)

// G.Room_enemy_flg. Some code reads this field combined
// with the adjacent G.Room_player_flg as one 32-bit value (*(ULONG*)&G.Room_enemy_flg) -- that
// composite actually tests ROOM_PF_* bits below, not a 17th/18th/19th/20th Room_enemy_flg bit.
#define ROOM_EF_LATCH_A     (1U << 0)   // one-time "already triggered" latch for a per-room enemy behavior
// bits 1-3 (0x2/0x4/0x8): unused
#define ROOM_EF_SOUND_DONE  (1U << 4)   // one-shot-sound-played latch
#define ROOM_EF_ALERT       (1U << 5)   // shared room-wide alert/aggro state, tested across many enemy types
#define ROOM_EF_COMBAT      (1U << 6)   // secondary room-wide combat state, often paired with ROOM_EF_ALERT
#define ROOM_EF_LATCH_B     (1U << 7)   // another one-shot latch, symmetric to ROOM_EF_SOUND_DONE
#define ROOM_EF_LATCH_C     (1U << 8)   // one-shot latch, single site

// G.Room_player_flg
#define ROOM_PF_STATE_A     (1U << 0)   // player-state latch (vulnerability/busy check read by enemies)
#define ROOM_PF_STATE_B     (1U << 1)   // player-state latch, distinct from ROOM_PF_STATE_A
#define ROOM_PF_LANDED      (1U << 2)   // raised on landing
#define ROOM_PF_WEAPON_A    (1U << 3)   // weapon-related player state, always paired with ROOM_PF_WEAPON_B
#define ROOM_PF_WEAPON_B    (1U << 4)   // weapon-related player state, always paired with ROOM_PF_WEAPON_A

// Moji.Mess_flg (UCHAR): state of the message box. Room scripts read it as flag bank FLAG_MESSAGE.
// Bits 4 and 5 are never set.
#define MESS_FLG_SEL_MASK     0x0F        // bits 0-3: entry chosen in a branch prompt, a number counted from 0
#define MESS_FLG_SEL_NO       (1 << 0)    // bit 0 of that number; in a yes/no prompt: clear = Yes, set = No
#define MESS_FLG_SEL_BIT1     (1 << 1)    // bit 1 of that number
#define MESS_FLG_SEL_BIT2     (1 << 2)    // bit 2 of that number
#define MESS_FLG_TEXT_STARTED (1 << 6)    // set at the first character (not by 0 or control codes); reveal steps are counted only once set
#define MESS_ON               (1 << 7)    // a message or prompt is open: scripts, menus and the door fade-out wait for it; PAD.C holds back vibration

// bit numbers of the SaveData flag arrays below, as Flg_ck/Flg_on/Flg_off and the script opcodes take
// them (0 is the top bit of the first word). Only the bits that the C code or its tables use are named;
// room scripts use further bits by number. A name ending in the bit number marks a bit whose purpose
// is not known beyond what its comment says

// G.SaveData.Scenario_flg (FLAG_SCENARIO)
#define SCENARIO_FLG_36         36  // raises the page count of the first-disc Rookie file (ST_SUB00.C)
#define SCENARIO_FLG_67         67  // raises the page count of the second-disc Rookie file (ST_SUB00.C)
#define SCENARIO_FLG_AIDA_PART  80  // shows an extra model part of Ada (player and partner models)
#define SCENARIO_FLG_LIGHTER    162 // first disc: Status puts the lighter in item slot 10

// G.SaveData.Common_flg (FLAG_COMMON)
#define COMMON_FLG_0              0   // raises the page count of the second-disc Rookie file
#define COMMON_FLG_6              6   // while set, Game_loop does not set SYS_FRESH_START
#define COMMON_FLG_15             15  // raises the page count of the Rookie file
#define COMMON_FLG_PL_TEX         62  // player Id 0 and 2: Texture_Move is applied to the model
#define COMMON_FLG_CARD_USED      70  // the blue card key has been used on the door lock terminal (Computer200)
#define COMMON_FLG_GUEST_REG      91  // "GUEST" has been entered on the fingerprint terminal (Computer613)
#define COMMON_FLG_EM2E_WAIT_END  95  // ends the waiting pose of enemy 0x2E
#define COMMON_FLG_98             98  // selects the map page of one stage 5 room in scenario B (ST_SUB00.C)
#define COMMON_FLG_99             99  // selects the map page of one stage 5 room (ST_SUB00.C)
#define COMMON_FLG_ESP4B_END      118 // effect 0x4B shrinks and kills itself
#define COMMON_FLG_BURST_OFF      126 // custom hand gun: the burst is switched off (item menu toggle)
#define COMMON_FLG_ITEM_BACKUP    127 // the inventory is backed up while Ada or Sherry is played (St_chenge_pl)
#define COMMON_FLG_137            137 // selects the stage 7 map page (ST_SUB00.C)
#define COMMON_FLG_EM_LIFE_DOWN   164 // enemies 0x22, 0x24 and 0x2E start with less life
#define COMMON_FLG_190            190 // selects the map page of one stage 5 room (ST_SUB00.C)
#define COMMON_FLG_BGM_UNLOCKED   252 // Bgm_unlock_ck has patched the BGM table
#define COMMON_FLG_EX_STARTED     254 // Extreme Battle: the pEx_battle task has been run
#define COMMON_FLG_255            255 // Extreme Battle: set on entering a room whose Map_flg bit is clear. also shows a model part of player Id 15 and enemy 0x45

// G.SaveData.Key_flg (FLAG_KEY): one bit per lock, set once it is open. The number is the Key_id of the
// door (DOOR_KEY_ID_FLG_MASK) or the first data word of a locked drawer; the map markers of
// map_down_floor (def\MAP_FLOOR.H) are drawn while their bit is clear. Rooms are named as the RDT files
#define LOCK_FLG_4   4   // door in room 20B (Precinct Key, item 91); a script of room 304 also sets it
#define LOCK_FLG_5   5   // door in room 204 (Precinct Key, item 89)
#define LOCK_FLG_8   8   // door in room 207 (Precinct Key, item 90)
#define LOCK_FLG_9   9   // door in room 114 (Precinct Key, item 89); a script of room 304 also sets it
#define LOCK_FLG_12  12  // door in room 20C (Precinct Key, item 92)
#define LOCK_FLG_13  13  // door in room 20C (Precinct Key, item 90)
#define LOCK_FLG_14  14  // door in room 211 (Precinct Key, item 92)
#define LOCK_FLG_17  17  // door in room 20A (no key); set by a script of room 200. while set, Computer200 in scenario B takes its other cut sequence
#define LOCK_FLG_19  19  // door in room 20F (Precinct Key, item 92)
#define LOCK_FLG_21  21  // door in room 60C (Lab Card Key)
#define LOCK_FLG_22  22  // door in room 603 (P. Room Key)
#define LOCK_FLG_23  23  // door in room 614 (Lab Card Key)
#define LOCK_FLG_24  24  // door in room 606 (Master Key)

// G.SaveData.Zapping_flg (FLAG_ZAPPING, 64 bits)
#define ZAPPING_EVENT_5   5   // on a player change even Ids become Id 8, and even enemy Ids 0x50-0x5A load the 0x58 files
#define ZAPPING_EVENT_6   6   // on a player change odd Ids become Id 9, and odd enemy Ids 0x50-0x5A load the 0x59 files
#define ZAPPING_EVENT_15  15  // on a player change even Ids become Id 10, and even enemy Ids 0x50-0x5A load the 0x5A files
#define ZAPPING_EVENT_16  16  // with STAT_SCENARIO_B, changes the camera cuts picked by enemy 0x23
#define ZAPPING_EVENT_18  18  // set by a scenario A clear (not easy mode) while Item_flg bit 156 is clear; tested by a scenario B clear
#define ZAPPING_EVENT_19  19  // set by a scenario B clear (not easy mode) with the best rank
#define ZAPPING_EVENT_20  20  // set by a later such clear when ZAPPING_EVENT_19 is set and SaveData.Dummy1[0] is 2 or more
#define ZAPPING_EVENT_21  21  // set by the first scenario B clear (not easy mode)
#define ZAPPING_EVENT_63  63  // Extreme Battle: set at a door when the low byte of Item_flg[7] is 0xFF, selecting Door_main_ex; cleared there

// G.Sound_mode: an option byte that, despite its name, also holds the vibration switch and copies of two
// G.SaveData.Weapon_mugen settings. Init_global clears Weapon_mugen but not this byte, which is zeroed
// at power-on (MAIN.C), so it carries the cheat setting (in Japan the aim setting too) over a soft reset
// or a return to the title:
//   - Config_exit copies the cheat and aim settings from Weapon_mugen into the byte
//   - Title_init and Title_game_init write them back, for loaded games as well as new ones (the aim
//     setting in Japan only: elsewhere the key type decides it and the copy is never read back)
//   - outside Japan, Config_init takes the option screen's cheat state from the byte, not Weapon_mugen
//   - Save_push and Ending_next_set save the whole byte as SaveData.Stereo; Load_pop restores it (4th
//     Survivor, To-fu and some Extreme Battle loads skip Load_pop and keep the current byte)
//   - Title_game_init narrows SaveData.Stereo to a mono bit, taken from either value (a new game then
//     overwrites SaveData from its initial table)
// Snd_sys_stereo tests only SOUND_MODE_MONO, but Set_movie_volume2 (MOVIE.C) compares the whole byte
// with 0, so any set bit mixes movie sound to mono. Outside Japan that includes a game on key type A or
// B once its option screen has been closed, which sets SOUND_MODE_MANUAL_AIM. Bits 1-4 are never set
// or tested
#define SOUND_MODE_MONO             (1UL << 0)   // mono sound (clear: stereo)
#define SOUND_MODE_CHEAT            (1UL << 5)   // the infinite-ammo cheat is on (MUGEN_CHEAT, def\ITEM.H)
#define SOUND_MODE_MANUAL_AIM       (1UL << 6)   // copy of MUGEN_MANUAL_AIM (def\ITEM.H)
#define SOUND_MODE_VIB_FLG          7            // bit number of SOUND_MODE_PAD_VIB; Config_move shifts by it to pick a sprite
#define SOUND_MODE_PAD_VIB          (1UL << SOUND_MODE_VIB_FLG)   // set means vibration OFF: Pad_set stops both motors

#endif      // FLAG_H
