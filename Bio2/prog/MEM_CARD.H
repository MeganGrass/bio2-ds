/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MEM_CARD.H
 */

#ifndef MEM_CARD_H
#define MEM_CARD_H

#include "DEF\TYPES.H"
#include "DEF\RDT_COUNT.H"
#include <LIBGPU.H>
#include "STATUS.H"

// card_mes_ofs message indices
enum
{
    CMOJI_00,
    CMOJI_01,
    CMOJI_02,
    CMOJI_03,
    CMOJI_04,
    CMOJI_05,
    CMOJI_06,
    CMOJI_07,
    CMOJI_08,
    CMOJI_09,
    CMOJI_10,
    CMOJI_11,
    CMOJI_12,
    CMOJI_13,
    CMOJI_14,
    CMOJI_15,
    CMOJI_16,
    CMOJI_17,
    MESS_LEON = 27,     // no code uses the MESS_* names
    MESS_CLAIRE,
    MESS_LEON_R,
    MESS_CLAIRE_R,
    MESS_SPY,
    MESS_SAVE_CNT,
};

// Card_access error numbers: message card_mes_ofs[20 + n]
enum
{
    EMESS_0,
    EMESS_1,
    EMESS_2,
    EMESS_3,
    EMESS_4,
    EMESS_5,
    EMESS_6,
    EMESS_7,
    EMESS_8,
    EMESS_9,
    EMESS_10,
};

// save area numbers (SAVE_DATA.Save_area), rows of Save_area (def\MSG_SAVE.H)
enum
{
    AREA_0,
    AREA_1,
    AREA_2,
    AREA_3,
    AREA_4,
    AREA_5,
    AREA_6,
    AREA_7,
    AREA_8,
    AREA_9,
    AREA_10,
    AREA_11,
    AREA_12,
    AREA_13,
    AREA_14,
    AREA_15,
    AREA_16,
    AREA_17,
    AREA_18,
    AREA_19,
    AREA_20,
};

// Card_access state numbers (switch on Rno). The numbers in the comments are the USA ones: the
// Japanese build has no SAVE_MESS states, so the states after READY are two lower there.
enum
{
    SLOT_CHECK,     // 0x00 calls Wslot_check
    USE_CARD,       // 0x01 "use memory card" yes/no prompt
    SEL_SLOT,       // 0x02 slot-select options
    ERR_MESS,       // 0x03 error message
    CHECK_WAIT,     // 0x04 goes straight to NOW_CHECKING
    NOW_CHECKING,   // 0x05 shows the checking message for a frame
    CARD_CHECK,     // 0x06 checks the card and its save files
    FILE_SEL,       // 0x07 save file list
    READY,          // 0x08 prepares the save, or validates the file to load
#ifndef LOCALE_JA_JP
    SAVE_MESS,      // 0x09 shows the saving message
    SAVE_MESS2,     // 0x0A shows it for a second frame
#endif
    SAVE,           // 0x0B uses an ink ribbon, Save_push, Card_write
    SAVE_DEMO,      // 0x0C typing animation of the saved file's line, then exit
    LOAD,           // 0x0D thin passthrough to LOAD2
    LOAD2,          // 0x0E Card_read, then copy into G.SaveData
    FORMAT_CHECK,   // 0x0F format confirm screen
    FORMAT,         // 0x10 calls Card_check, Card_format_check and Card_format
    ERR_MESS2,      // 0x11 error shown over the file list
    OVERWRITE,      // 0x12 overwrite yes/no prompt
    SCRL_UP,        // 0x13 adds 0x14 to Scrl_cnt until 0; entered with -20, so it ends on the same frame
    SCRL_DOWN,      // 0x14 subtracts 0x14; entered with 0, so it reaches -0x14, resets and ends on the same frame
    PAGE_CHANGE,    // 0x15 list wrap between top and bottom; returns to FILE_SEL on the same frame
    OTHER_SLOT,     // 0x16 checks the other slot: slot check again, or leave if it fails
    EXIT_CHECK,     // 0x17 confirm leaving without saving (save during the ending)
    IDENT_SEL       // 0x18 choose which game's save files to use
};

// SAVE_DATA records (the amount of savegame data) in INIT_TBL.DAT, the initial save data
#define INIT_TBL_NUM                6

// Directory listing filled by Card_search: up to 15 entries, each with a file name and byte
// size, plus the number of entries and the total byte size.
struct tagCFILE_INFO
{
    UCHAR title[15][22];
    UCHAR num;
    ULONG total_size;
    ULONG size[15];
};

struct tag_CARD
{
    UCHAR magic[2];     // block header magic ("SC")
    UCHAR type;         // block type
    UCHAR blockEntry;   // linked block number
    UCHAR title[64];    // save title text
    UCHAR reserve[28];  // reserved, unused
    UCHAR clut[32];     // icon clut data
    UCHAR icon[3][128]; // icon pixel data, up to 3 frames
};

// Save image written to the memory card: the card header, play-time counters, the player and
// option settings and the saved game state. ENDING.H's SAVE_COPY mirrors the part from
// Game_play_time through ExData3.
struct tagSAVE_DATA
{
    _CARD Card_head;            // card header
    ULONG Game_play_time;       // total play time, frame count
    ULONG Front_play_time;      // Game_play_time snapshot DOOR_EX.C takes after a clear; ENDING.C zeroes it
    UCHAR Max_item_num;         // inventory slot capacity
    UCHAR Stereo;               // G.Sound_mode as saved: all SOUND_MODE_* options, not only mono
    UCHAR Pl_id;                // player character id
    UCHAR Save_area;            // save area index
    UCHAR Vol_Se;               // sound effect volume
    UCHAR Vol_Bgm;              // music volume
    UCHAR Key_idx;              // key config index
    UCHAR Pl_poison_down;       // copy of Player.Poison_down, the poison damage countdown
    USHORT Pl_poison_timer;     // copy of Player.Poison_timer
    USHORT Dummy16;             // in Extreme Battle Save_push stores Sce_timer here; ENDING.C also
                                // stores a save count here. MEM_CARD reads the low byte
    ULONG Status_bak;           // copy of G.Status_flg
    UCHAR Equip_id;             // equipped weapon id
    UCHAR Equip_no;             // equipped weapon inventory slot
    SHORT Pl_life;              // player life
    USHORT Zonbi_cnt;           // zombie kill count
    USHORT Cure_cnt;            // cure-item use count
    USHORT Save_cnt;            // save count
    SHORT Pl_pos_x;             // player x position
    SHORT Pl_pos_y;             // player y position
    SHORT Pl_pos_z;             // player z position
    ULONG Weapon_mugen;         // infinite-ammo weapon bits and the aim setting (MUGEN_* in def\ITEM.H)
    USHORT Bgm_tbl[RDT_COUNT];  // per-room music table
    SHORT F_atari;              // area hit in front of the player, reset to -1 by Sce_work_clr
    SHORT U_atari;              // area hit at the actor position, reset to -1 by Sce_work_clr
    SHORT Use_id;               // item id used, reset to -1 by Sce_work_clr
    SHORT Get_id;               // item id picked up, reset to -1 by Sce_work_clr
    SHORT Sce_work[8];          // scene work values
    SHORT DSce_work[4];         // door scene work values
    SHORT Sce_tmp_work[8];      // scene temporary work values
    SHORT Stage_no;             // current stage number
    SHORT Room_no;              // current room number
    SHORT Cut_no;               // current cut number
    SHORT Room_no_old;          // previous room number
    SHORT Cut_no_old;           // previous cut number
    SHORT Sce_random;           // scene random seed
    SHORT Player_life;          // script variable; in Extreme Battle it selects the starting item set
    SHORT Sce_timer;            // script timer; in Extreme Battle a level number
    SHORT Change_player;        // player id ROOM.C switches to at room load
    SHORT Def_em_set;           // default enemy set
    SHORT Def_aot_set;          // default AOT set
    SHORT Count_down_timer;     // countdown timer
    ULONG Scenario_flg[8];      // scenario event flags
    ULONG Common_flg[8];        // common event flags
    ULONG Room_flg[2];          // room event flags
    ULONG Enemy_flg[8];         // enemy state flags
    ULONG Enemy_flg2[8];        // enemy state flags, second bank
    ULONG Item_flg[8];          // item event flags
    ULONG Item_flg2[4];         // item event flags, second bank
    ULONG Item_c_flg[7];        // bits by item attribute; a set bit gives the item its alternate name
    ULONG Map_o_flg;            // map floor flags (status screen floor selection)
    ULONG Map_flg[4];           // map flags indexed by Stage_room_to_mapno
    ULONG Map_c_flg[2];         // map-screen flags; script bank 32 is the second word
    ULONG Map_i_flg;            // flags indexed by map number (status screen)
    ULONG Pri_be_flg[16][4];    // per-cut background sprite group visibility bits (PSP.C)
    ULONG File_flg;             // no use by this name found
    ULONG Zapping_flg[2];       // zapping (character-swap scene) flags
    ULONG Key_flg[2];           // unlocked-door/lock flags
    ITEM_WORK Item_work[11];    // inventory items
    ITEM_WORK Item_boxwork[64]; // item box (storage) items
    UCHAR File_tag_bk[FILE_TAG_NUM]; // numbers of the documents read, in order; FILE_TAG_NONE = free slot
    USHORT Dummy0;              // player Cdir_y, stored by Save_push and restored by TITLE.C
    UCHAR Dummy1[2];            // [0] counter carried over by ENDING.C; [1] bit 0 set by ESP_R.C,
                                // tested by SPL_AUTO.C
    USHORT Dummy[2];            // [0] sub-player life; [1] saved copy of G.ExData[1]
    ULONG ExData0[8];           // extra save data, bank 0
    ULONG ExData1[4];           // extra save data, bank 1
    ULONG ExData2[8];           // extra save data, bank 2
    ULONG ExData3[25];          // extra save data, bank 3
};

// One 0x80-byte save block as stored in Save_info: the first 0x80 bytes of SAVE_DATA, from
// Game_play_time.
typedef struct
{
    ULONG Game_play_time;    // total play time, frame count
    ULONG Front_play_time;   // SAVE_DATA.Front_play_time
    UCHAR Max_item_num;      // inventory slot capacity
    UCHAR Stereo;            // G.Sound_mode as saved: all SOUND_MODE_* options, not only mono
    UCHAR Pl_id;             // player character id
    UCHAR Save_area;         // save area index
    UCHAR Vol_Se;            // sound effect volume
    UCHAR Vol_Bgm;           // music volume
    UCHAR Key_idx;           // key config index
    UCHAR Pl_poison_down;    // poison damage countdown
    USHORT Pl_poison_timer;  // poison timer
    USHORT Dummy16;          // SAVE_DATA.Dummy16; MEM_CARD reads only the low byte
    ULONG Status_bak;        // copy of G.Status_flg
    UCHAR Equip_id;          // equipped weapon id
    UCHAR Equip_no;          // equipped weapon inventory slot
    SHORT Pl_life;           // player life
    USHORT Zonbi_cnt;        // zombie kill count
    USHORT Cure_cnt;         // cure-item use count
    USHORT Save_cnt;         // save count
    UCHAR Rest[0x80 - 0x22]; // rest of the block, copied but not read by MEM_CARD
} SAVE_BLOCK;

// Per-file summary record.
struct tagCFILE_INFO_S
{
    UCHAR Pl;
    UCHAR Save_area;
    USHORT Save_cnt;
};

// Memory card work block.
struct tagMWORK
{
    UCHAR Port;               // card port 0/1
    UCHAR Cdisp;              // blink phase of the text: 0 = visible half
    UCHAR Input_wait;         // frame countdown to the next animation step
    SCHAR Cursor_x;           // reveal index into the save message line (-1 at start); compared
                              // signed against the -1/-2 sentinels, so reads of this field cast
                              // it to (SCHAR)
    UCHAR F_num[16];              // card file index per save slot, 0x0F = none
    UCHAR Wait_cnt;               // index into Input_wait_tbl
    UCHAR Scrl_ofs;               // top visible slot of the save list, 0..10
    UCHAR Scrl_disp;              // 0..31 timer for the scroll arrows
    UCHAR Pad_stop;               // 1 = pad input gated
    SHORT Bg_kido;                // fade level 0..30 of Bg_rect
    SHORT Scrl_cnt;               // list slide offset; the scroll states have reset it to 0 before the
                                  // screen is drawn
    UCHAR Card_err_flg;           // set when OTHER_SLOT's card check fails; mutes the cancel sound
    UCHAR Card_poll_req;          // card status poll requested
    UCHAR Card_ready;             // 1 when the last requested poll got event 1 (time-out)
    UCHAR Cursor_old;             // saved highlight row of the list
    ULONG Total_size;             // total byte size of the files found by a search with an empty
                                  // pattern (0x1E000 = all 15 blocks used)
    RECT Bg_rect;                 // background panel rect, Fade_adjust(3)
    CFILE_INFO File_info;         // card directory
    CFILE_INFO_S File_info_s[15]; // per-file summaries; no code accesses them
    SAVE_DATA Card;               // 2 KB card read buffer: LOAD2 reads a whole file into it, Check_card
                                  // reads each file's 0x80-byte save block at Game_play_time
    UCHAR Card_tail[0x800 - sizeof(SAVE_DATA)];         // rest of the 0x800-byte card read; written by the transfer, not read
    DR_MOVE Scrl_mask[2][2];      // VRAM moves masking the scrolling list, [top/bottom strip][draw buffer]
    SAVE_BLOCK Save_info[15];     // save blocks, one per slot
    UCHAR Ident_sel;              // 0 = BASLUS-00421, nonzero = BASLUS-00748 (Japanese:
                                  // BISLPS-01222 / BISLPS-01510;
                                  // Italian: BESLES-00975 / BESLES-10975; German: BESLES-00974 / BESLES-10974;
                                  // French: BESLES-00973 / BESLES-10973; Spanish: BESLES-00976 / BESLES-10976;
                                  // United Kingdom: BESLES-00972 / BESLES-10972)
    UCHAR Unk_11d5;               // set to 1 in ERR_MESS (errors 2 and 3) and FILE_SEL; cleared when
                                  // they or IDENT_SEL are cancelled or left, and by Cardaccess_init;
                                  // never read
    UCHAR Mark_pulse;             // pulse phase 0..15 of the Original/Arrange label
    SCHAR Mark_step;              // pulse step, +1 or -1
    UCHAR Win_show_flg;           // selects the state 0x18 window (1) or bypasses it (0)
    UCHAR Unk_11d9;               // never accessed; alignment byte before Win_kido
    SHORT Win_kido;               // fade level of the window rects
    RECT Win_rect[2];             // Fade_adjust(1) and (2) rects
};

// declared ahead of its definition: MEM_CARD.C defines it after its last function, which fixes its
// place in the read-only data
extern const UCHAR Mc_fname_tmpl[8];      // device path "bu00:" with its NUL, then 2 pad bytes

// Message index n -> pointer into card_mes_data
#define MESS_STR(n)        (&card_mes_data[card_mes_ofs[n]])

/*
    memory card overlay task: suspends task slot 0, or else slot 2, when its
    status is 1, runs Card_access, signals it again and exits (the slot 2
    case also clears Main.Bg_chg_flg); just returns if neither has status 1
 */
VOID Mem_card(VOID);

#ifdef _MEM_CARD_C_

/*
    walks message Msg and returns the left X origin that centres the text in
    320 px.  sums glyph advances of codes below 0xEE: the Prop_tbl width for
    codes below 0x57 when Mode != 0, otherwise a fixed 14 px advance (the
    Italian, German, French and Spanish builds advance every glyph by 8 px whatever Mode is).  codes
    from 0xEE add no width: 0xFE (Mess_ctrl[0]) ends the string and the other
    codes listed in Mess_ctrl also skip one operand byte
 */
static INT Mess_center_x(INT Msg, INT Mode);

/*
    returns the pixel width of message Msg, using the same walk as
    Mess_center_x with Mode nonzero (the Japanese build advances every glyph
    by the fixed 14 px, the Italian, German, French and Spanish builds by 8 px)
 */
static INT Mess_width(INT Msg);

#endif      // _MEM_CARD_C_

/*
    runs the memory card save/load menu until it is left; SYS_CARD_LOAD on
    entry selects load mode and is cleared.  a load-mode exit sets it again
    when the menu is cancelled or an Extreme Battle or Hunk/Tofu save was
    loaded, not after a load applied by Load_pop
 */
VOID Card_access(VOID);

/*
    sets up the panel fades, clears the work block, loads the memory card
    background, fades in and initialises the scroll mask, window rects and
    menu fields.  Mode 0 = save, 1 = load
 */
VOID Cardaccess_init(CHAR Mode);

/*
    fades the card screen out and holds a full fade; for Param 0 (save mode)
    outside the ending it also asks for the background to be redrawn
 */
VOID Cardaccess_exit(INT Param);

/*
    draws the screen for state Rno: prompts, the save file list, cursor and
    errors, and updates the panel fades.  in SAVE_DEMO it also advances the
    typing of the saved line (Cursor_x, Input_wait) and plays its sounds.
    Mode 0 = save, 1 = load
 */
VOID Card_mess_disp(INT Rno, INT Mode, UINT Cursor, INT Err_code);

/*
    prints the "&" cursor glyph at X, Y during the visible half of the blink; the Italian, German, French and Spanish builds print it at X + 4
 */
VOID Cursor_disp(ULONG X, ULONG Y);

/*
    fills F_num[0..14] with the pMwork->File_info index of the file for each
    save number (name digits 12-13), 0x0F for none
 */
VOID Search_f_num(UCHAR* F_num);

/*
    lists the selected game's save files, fills F_num and reads each file's
    0x80-byte save block into Save_info.  returns 0 when read; with no files
    or a read error returns 0, 3, or the Card_format_check result according
    to a new card check
 */
INT Check_card(UCHAR* F_num);

/*
    steps the marker pulse and prints the "Original" or "Arrange" label for
    Ident_sel, moving it one pixel with the pulse (Mode is unused)
 */
VOID Card_blink_head(ULONG Mode);

/*
    requests the card status of Port; if the request is accepted, flags the
    main loop to read the event and returns nonzero when the previous frame's
    poll got the time-out event.  returns 0 otherwise
 */
BOOL Card_poll(INT Port);

/*
    shows the checking message and runs Card_check on both slots; bit 0 (slot
    1) and bit 1 (slot 2) are bit 0 of each result, so a set bit means that
    slot failed with result 1 or 3
 */
UINT Wslot_check(VOID);

/*
    builds the card header title in Mess for file number Cursor + 1: game,
    mode letter, file number, character, save count and save area name
    (Save_data is unused)
 */
VOID Card_mess_make(VOID* Mess, ULONG Save_data, CHAR Cursor);

/*
    stores the player id, position, direction, life, poison state, equipment,
    play time (zero during the ending), mode flags, sound volumes, G.Sound_mode
    and key config in the save data
 */
VOID Save_push(VOID);

/*
    applies the loaded save data: status and mode flags, cut, sound volumes, G.Sound_mode,
    equipment, life, poison state and key config
 */
VOID Load_pop(VOID);

/*
    clears the four SwCARD events by testing them
 */
VOID Clear_event(VOID);

/*
    clears the three HwCARD events by testing them
 */
VOID Clear_event2(VOID);

/*
    creates file Name on card Port and writes Cap bytes from Head (a _CARD
    header, whose block count and title are set here), up to 3 attempts, each
    checked only by reading 512 bytes back.  returns 0 = ok, 1 = open for
    writing failed, 2 = write or read-back failed
 */
ULONG Card_write(VOID* Head, CHAR Port, CHAR* Name, CHAR* Title, UINT Cap);

/*
    reads Cap bytes at Offset of file Name on card pMwork->Port into Head,
    up to 3 attempts; returns 0 = ok, 2 = failed
 */
ULONG Card_read(VOID* Head, CHAR* Name, size_t Cap, off_t Offset);

/*
    lists the files on card Port that match Pattern into Buff (names, sizes,
    count and total size) and empties the unused names
 */
VOID Card_search(CHAR Port, CFILE_INFO* Buff, CHAR* Pattern);

/*
    polls the card status of Port up to 8 times, stopping early when an even
    event code repeats; a new card (2) is cleared.  returns 0 = ok, 1 =
    time-out, 3 = error
 */
UINT Card_check(INT Port);

/*
    loads the card directory info of Port up to 3 times; returns 0 on
    success, else the last event (1 time-out, 2 new/unformatted, 3 error)
 */
INT Card_format_check(INT Port);

/*
    formats the card in Port; returns 0 on success
 */
UINT Card_format(INT Port);

/*
    waits for a SwCARD event: 0 = I/O end, 1 = time-out, 2 = new card,
    3 = error or poll count exhausted
 */
ULONG Get_card_event(VOID);

/*
    waits for a HwCARD event: 0 = I/O end, 1 = time-out, 2 = error,
    3 = poll count exhausted
 */
ULONG Get_card_event2(VOID);

/*
    issues _card_clear on Port up to 10 times until the HwCARD I/O end event;
    returns 0 then, else the last event (2 if no request was accepted)
 */
INT Card_clear(INT Port);

#endif // MEM_CARD_H
