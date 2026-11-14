/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MEM_CARD.H
 */

#ifndef MEM_CARD_H
#define MEM_CARD_H

#include <LIBGPU.H>
#include <LIBSPU.H>
#include "DEF\TYPES.H"
#include "STATUS.H"

// Memory card message and area indices. No code uses these names yet.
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
    EMESS_0,
    EMESS_1,
    EMESS_2,
    EMESS_3,
    EMESS_4,
    EMESS_5,
    EMESS_6,
    EMESS_7,
    EMESS_8,
    MESS_LEON,
    MESS_CLAIRE,
    MESS_LEON_R,
    MESS_CLAIRE_R,
    MESS_SPY,
    MESS_SAVE_CNT,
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
};

// Card_access state numbers (switch on Rno).
enum
{
    SLOT_CHECK,     // 0x00 calls Wslot_check
    USE_CARD,       // 0x01
    SEL_SLOT,       // 0x02 slot-select options
    ERR_MESS,       // 0x03 error message
    CHECK_WAIT,     // 0x04
    NOW_CHECKING,   // 0x05
    CARD_CHECK,     // 0x06 calls Card_check, Card_format_check
    FILE_SEL,       // 0x07
    READY,          // 0x08
    SAVE_MESS,      // 0x09
    SAVE_MESS2,     // 0x0A
    SAVE,           // 0x0B backs up Item_work/Equip_no, Search_item_id, Save_push, Card_write
    SAVE_DEMO,      // 0x0C post-save wait/cursor animation
    LOAD,           // 0x0D thin passthrough to LOAD2
    LOAD2,          // 0x0E Card_read into G.SaveData
    FORMAT_CHECK,   // 0x0F format confirm screen
    FORMAT,         // 0x10 calls Card_check, Card_format_check and Card_format
    ERR_MESS2,      // 0x11
    OVERWRITE,      // 0x12
    SCRL_UP,        // 0x13 slide +0x14 toward 0
    SCRL_DOWN,      // 0x14 slide -0x14
    PAGE_CHANGE,    // 0x15
    OTHER_SLOT,     // 0x16
    EXIT_CHECK,     // 0x17
    IDENT_SEL       // 0x18
};

// Directory listing of the save files on a memory card: up to 15 entries, each with a title and
// block size, plus the number of entries and the total block count.
struct tagCFILE_INFO
{
    UCHAR title[15][22];
    UCHAR num;
    ULONG total_size;
    ULONG size[15];
};

// Save image written to the memory card: the card header, play-time counters, the player and
// option settings and the saved game state. Game_play_time through ExData3 is the zero-cleared
// block (ENDING.H's twin SAVE_COPY struct marks its matching range with zero-size
// Save_data_head/Zero_clr_end fields).
struct tagSAVE_DATA
{
    _CARD Card_Head;            // card header
    ULONG Game_play_time;       // total play time, frame count
    ULONG Front_play_time;      // play time at the last save
    UCHAR Max_item_num;         // inventory slot capacity
    UCHAR Stereo;               // stereo sound option
    UCHAR Pl_id;                // player character id
    UCHAR Save_area;            // save area index
    UCHAR Vol_Se;               // sound effect volume
    UCHAR Vol_Bgm;              // music volume
    UCHAR Key_idx;              // key config index
    UCHAR Pl_poison_down;       // poison damage-down flag
    USHORT Pl_poison_timer;     // poison timer
    USHORT Dummy16;             // unused
    ULONG Status_bak;           // saved player status flags
    UCHAR Equip_id;             // equipped weapon id
    UCHAR Equip_no;             // equipped weapon inventory slot
    SHORT Pl_life;              // player life
    USHORT Zonbi_cnt;           // zombie kill count
    USHORT Cure_cnt;            // cure-item use count
    USHORT Save_cnt;            // save count
    SHORT Pl_pos_x;             // player x position
    SHORT Pl_pos_y;             // player y position
    SHORT Pl_pos_z;             // player z position
    ULONG Weapon_mugen;         // infinite-ammo weapon bits
    USHORT Bgm_tbl[142];        // per-room music table
    SHORT F_atari;              // floor hit flags
    SHORT U_atari;              // upper hit flags
    SHORT Use_id;               // last used item id
    SHORT Get_id;               // last obtained item id
    SHORT Sce_work[8];          // scene work values
    SHORT DSce_work[4];         // door scene work values
    SHORT Sce_tmp_work[8];      // scene temporary work values
    SHORT Stage_no;             // current stage number
    SHORT Room_no;              // current room number
    SHORT Cut_no;               // current cut number
    SHORT Room_no_old;          // previous room number
    SHORT Cut_no_old;           // previous cut number
    SHORT Sce_random;           // scene random seed
    SHORT Player_life;          // player life (duplicate of Pl_life)
    SHORT Sce_timer;            // scene timer
    SHORT Change_player;        // player-swap flag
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
    ULONG Item_c_flg[7];        // item-container event flags
    ULONG Map_o_flg;            // map object flags
    ULONG Map_flg[4];           // map event flags
    ULONG Map_c_flg[2];         // map-container event flags
    ULONG Map_i_flg;            // map item flags
    ULONG Pri_be_flg[16][4];    // per-room object priority/behavior flags
    ULONG File_flg;             // file (document) read flags
    ULONG Zapping_flg[2];       // zapping (character-swap scene) flags
    ULONG Key_flg[2];           // key item flags
    ITEM_WORK Item_work[11];    // inventory items
    ITEM_WORK Item_boxwork[64]; // item box (storage) items
    UCHAR File_tag_bk[24];      // saved file-read tag bits
    USHORT Dummy0;              // unused
    UCHAR Dummy1[2];            // unused
    USHORT Dummy[2];            // unused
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
    ULONG Front_play_time;   // play time at the last save
    UCHAR Max_item_num;      // inventory slot capacity
    UCHAR Stereo;            // stereo sound option
    UCHAR Pl_id;             // player character id
    UCHAR Save_area;         // save area index
    UCHAR Vol_Se;            // sound effect volume
    UCHAR Vol_Bgm;           // music volume
    UCHAR Key_idx;           // key config index
    UCHAR Pl_poison_down;    // poison damage-down flag
    USHORT Pl_poison_timer;  // poison timer
    UCHAR Dummy16_lo;        // low byte of SAVE_DATA.Dummy16, the only byte MEM_CARD reads
    UCHAR Dummy16_hi;        // high byte of SAVE_DATA.Dummy16, unread
    ULONG Status_bak;        // saved player status flags
    UCHAR Equip_id;          // equipped weapon id
    UCHAR Equip_no;          // equipped weapon inventory slot
    SHORT Pl_life;           // player life
    USHORT Zonbi_cnt;        // zombie kill count
    USHORT Cure_cnt;         // cure-item use count
    USHORT Save_cnt;         // save count
    UCHAR Rest[0x80 - 0x22]; // rest of the block, copied but not read by MEM_CARD
} SAVE_BLOCK;

// Memory card work block.
struct tagMWORK
{
    UCHAR Port;               // card port 0/1
    UCHAR Blink_phase;        // blink phase of the text: 0 = visible half
    UCHAR Anim_wait;          // frame countdown to the next animation step
    SCHAR Msg_idx;            // reveal index into the save message line (-1 at start); compared
                              // signed against the -1/-2 sentinels, so reads of this field cast
                              // it to (SCHAR)
    UCHAR F_num[16];          // card file index per save slot, 0x0F = none
    UCHAR Anim_step;          // index into Mc_wait_tbl
    UCHAR Scrl_ofs;           // top visible slot of the save list, 0..10
    UCHAR Arrow_tmr;          // 0..31 timer for the scroll arrows
    UCHAR Pad_stop;           // 1 = pad input gated
    SHORT Bg_kido;            // fade level 0..30 of Bg_rect
    SHORT Scrl_slide_y;       // list slide offset, 0 at rest
    UCHAR Card_err_flg;       // card status error seen
    UCHAR Card_poll_req;      // card status poll requested
    UCHAR Card_ready;         // card ready result
    UCHAR Sel_row_bk;         // saved highlight row of the list
    ULONG Card_total_size;    // copy of CFILE_INFO.total_size from a card search (0x1E000 = empty card)
    RECT Bg_rect;             // background panel rect, Fade_adjust(3)
    CFILE_INFO File_info;     // card directory
    UCHAR Unk_1b8[60];        // the gap up to the card image
    SAVE_DATA Card_save;      // 2 KB card image; its Game_play_time (the save summary) is the save time shown
    UCHAR Card_tail[104];     // rest of the 0x800-byte card read; written by the transfer, not read
    DR_MOVE Scrl_mask[2][2];  // four MoveImage records of the list scroll mask, row-major
    SAVE_BLOCK Save_info[15]; // save blocks, one per slot
    UCHAR Ident_sel;          // 0 = BASLUS-00421, nonzero = BASLUS-00748
    UCHAR Unk_11d5;           // written in states 3 and 7, cleared on exit; never read
    UCHAR Mark_pulse;         // pulse phase 0..15 of the slot marker
    SCHAR Mark_step;          // pulse step, +1 or -1
    UCHAR Win_show_flg;       // selects the state 0x18 window (1) or bypasses it (0)
    UCHAR Unk_11d9;           // never accessed; alignment byte before Win_kido
    SHORT Win_kido;           // fade level of the window rects
    RECT Win_rect[2];         // Fade_adjust(1) and (2) rects
};

extern MWORK* pMwork;                     // current card work block
extern UCHAR Mess_text[1092];             // message string pool
extern USHORT Mess_offs[76];              // per-message pool offsets
extern UCHAR Mess_ctrl[6];                // string control codes, [0] = end
extern UCHAR Mc_wait_tbl[34];             // per-step wait counts (halved) for the slot animation
extern UCHAR Mc_slot_ofs[16];             // slot index -> digit offset table
extern MWORK Mcard;                       // memory card work block
extern const UCHAR Mc_fname_tmpl[8];      // memory-card file name head "bu00"+2, 8 bytes incl 2 PSY-Q pad
extern UCHAR Mc_area_name[21][29];        // save area names, 29-byte rows

// Message index n -> pointer into Mess_text
#define MESS_STR(n)        (&Mess_text[Mess_offs[n]])

/*
    MEMCARD overlay task entry
 */
VOID Mem_card(VOID);

/*
    main memory card menu state machine
 */
VOID Card_access(VOID);

/*
    set up the work block for one card access pass
 */
VOID Cardaccess_init(CHAR Mode);

/*
    tear down the work block and return the access result
 */
VOID Cardaccess_exit(INT Param);

/*
    draw the message line for the current state
 */
VOID Card_mess_disp(INT Rno, INT Mode, UINT Cursor, INT Err_code);

/*
    draw the slot cursor sprite
 */
VOID Cursor_disp(ULONG X, ULONG Y);

/*
    search the card directory and fill F_num with a file index per slot
 */
VOID Search_f_num(UCHAR* F_num);

/*
    check the save files referenced by F_num against the current card
 */
INT Check_card(UCHAR* F_num);

/*
    animate and draw the pulsing identity-select marker (Mode is unused)
 */
VOID Card_blink_head(ULONG Mode);

/*
    return nonzero when the card on Port has an event ready
 */
BOOL Card_poll(INT Port);

/*
    show the slot prompt and test both card slots; bit 0 of the result is
    slot 1 present, bit 1 is slot 2 present
 */
UINT Wslot_check(VOID);

/*
    build the save-summary message block shown on a slot
 */
VOID Card_mess_make(VOID* Mess, ULONG Save_data, CHAR Cursor);

/*
    copy the player state into the save image before writing
 */
VOID Save_push(VOID);

/*
    copy the save image into the player state after loading
 */
VOID Load_pop(VOID);

/*
    clear the pending card event
 */
VOID Clear_event(VOID);

/*
    clear the secondary pending card event
 */
VOID Clear_event2(VOID);

/*
    write one save block to the card
 */
ULONG Card_write(VOID* Head, CHAR Port, CHAR* Name, CHAR* Title, UINT Cap);

/*
    read one save block from the card
 */
ULONG Card_read(VOID* Head, CHAR* Name, size_t Cap, off_t Offset);

/*
    search the card directory for files matching Pattern
 */
VOID Card_search(CHAR Port, CFILE_INFO* Buff, CHAR* Pattern);

/*
    check the card for presence/format errors
 */
UINT Card_check(INT Port);

/*
    check whether the card still needs formatting
 */
INT Card_format_check(INT Port);

/*
    format the card
 */
UINT Card_format(INT Port);

/*
    fetch the pending card event
 */
ULONG Get_card_event(VOID);

/*
    fetch the secondary pending card event
 */
ULONG Get_card_event2(VOID);

/*
    clear a pending card error, retrying until clear or exhausted
 */
INT Card_clear(INT Port);

#endif // MEM_CARD_H
