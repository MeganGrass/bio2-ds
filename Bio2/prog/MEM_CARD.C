/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MEM_CARD.C
 */

#define _MEM_CARD_C_

#include "DEF\TYPES.H"
#include <KERNEL.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include <STRINGS.H>
#include "MEM_CARD.H"
#include "CD.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SLD.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "TITLE.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"
#include "DEF\PRINT.H"

#ifdef LOCALE_JA_JP
#define MC_FIND_DS          "BISLPS-01510*"
#define MC_FIND_BIO2        "BISLPS-01222*"
#define MC_FNAME_DS         "BISLPS-0151000"
#define MC_FNAME_BIO2       "BISLPS-0122200"
#elif LOCALE_EN_US
#define MC_FIND_DS          "BASLUS-00748*"
#define MC_FIND_BIO2        "BASLUS-00421*"
#define MC_FNAME_DS         "BASLUS-0074800"
#define MC_FNAME_BIO2       "BASLUS-0042100"
#elif LOCALE_EN_GB
#define MC_FIND_DS          "BESLES-10972*"     // PAL versions do not use disc 2 ID for saves, so here it is repurposed for Extreme Battle savegame data
#define MC_FIND_BIO2        "BESLES-00972*"
#define MC_FNAME_DS         "BESLES-1097200"
#define MC_FNAME_BIO2       "BESLES-0097200"
#elif LOCALE_FR_FR
#define MC_FIND_DS          "BESLES-10973*"
#define MC_FIND_BIO2        "BESLES-00973*"
#define MC_FNAME_DS         "BESLES-1097300"
#define MC_FNAME_BIO2       "BESLES-0097300"
#elif LOCALE_DE_DE
#define MC_FIND_DS          "BESLES-10974*"
#define MC_FIND_BIO2        "BESLES-00974*"
#define MC_FNAME_DS         "BESLES-1097400"
#define MC_FNAME_BIO2       "BESLES-0097400"
#elif LOCALE_IT_IT
#define MC_FIND_DS          "BESLES-10975*"
#define MC_FIND_BIO2        "BESLES-00975*"
#define MC_FNAME_DS         "BESLES-1097500"
#define MC_FNAME_BIO2       "BESLES-0097500"
#elif LOCALE_ES_ES
#define MC_FIND_DS          "BESLES-10976*"
#define MC_FIND_BIO2        "BESLES-00976*"
#define MC_FNAME_DS         "BESLES-1097600"
#define MC_FNAME_BIO2       "BESLES-0097600"
#endif

#ifdef LOCALE_JA_JP

#define MC_PROP_MODE        0       // Mess_center_x Mode of the prompts: fixed 14 px advance
#define MC_PROP_ATTR        0       // proportional-spacing bit of the prompts' print attribute
#define MC_SAVE_ENTRY       SAVE    // first state of a confirmed save
#define MC_EXIT_CENTRE_MESS 0x13    // message that centres the second exit line

// identity window: the message that centres it and the X offsets from that centre
#define MC_IDENT_MESS       0x49
#define MC_IDENT_HEAD_X     (-7)
#define MC_IDENT_ITEM_X     7
#define MC_IDENT_CURSOR_X   (-0x15)
#define MC_IDENT_WIN_X      1           // left X of the window rects
#define MC_IDENT_ATTR       (MOJI_PROPORTIONAL | MOJI_PRI(2))      // print attribute of the window text

// file list, overwrite prompt and scroll arrow X positions and glyphs
#define MC_CURSOR_X         0x14
#define MC_MARK_X           MC_CURSOR_X // "&" that holds the selected row
#define MC_DOT_CODE         1           // '.' of the list number
#define MC_YESNO_X          0x8B
#define MC_YESNO_CURSOR_X   0x7B
#define MC_ARROW_X          0x99
#define MC_ARROW_UP         0x9C
#define MC_LIST_NO_X        0x1D
#define MC_LIST_DOT_X       0x37
#define MC_LIST_NAME_X      0x45
#define MC_LIST_INFO_X      0x7D
#define MC_FORMAT_X         0x61

#define MC_NAME_LEN         8       // bytes of a character name message, with its 0xFE 0x00

#elif defined(LOCALE_EN_US) || defined(LOCALE_EN_GB)

#define MC_PROP_MODE        1           // Mess_center_x Mode of the prompts: Prop_tbl advances
#define MC_PROP_ATTR        MOJI_PROPORTIONAL      // proportional-spacing bit of the prompts' print attribute
#define MC_SAVE_ENTRY       SAVE_MESS   // first state of a confirmed save
#define MC_EXIT_CENTRE_MESS 0x12        // message that centres the second exit line

 // identity window: the message that centres it and the X offsets from that centre
#define MC_IDENT_MESS       0x46
#define MC_IDENT_HEAD_X     (-0x13)
#define MC_IDENT_ITEM_X     (-5)
#define MC_IDENT_CURSOR_X   (-0x21)
#define MC_IDENT_WIN_X      (-11)       // left X of the window rects
#define MC_IDENT_ATTR       (MOJI_PROPORTIONAL | MOJI_PRI(2))      // print attribute of the window text

// file list and format prompt X positions, from the width of message 0x22
#define MC_CURSOR_X         ((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7)
#define MC_MARK_X           MC_CURSOR_X // "&" that holds the selected row
#define MC_LINES_X(Msg)     Mess_center_x(0x4B, 1)  // two-line prompts: centred on message 75
#define MC_LIST_NO_X        ((0x68 - (SHORT)Mess_width(0x22)) / 2 + 2)
#define MC_LIST_DOT_X       ((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x19)
#define MC_LIST_NAME_X      ((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25)
#define MC_LIST_INFO_X      ((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25 + (SHORT)Mess_width(0x22))
#define MC_FORMAT_X         ((SHORT)Mess_center_x(CMOJI_13, 1))
#define MC_DOT_CODE         1           // '.' of the list number

// overwrite prompt and scroll arrow X positions and glyph
#define MC_YESNO_X          0x8B
#define MC_YESNO_CURSOR_X   0x7B
#define MC_ARROW_X          0x99
#define MC_ARROW_UP         0x9C

#define MC_NAME_LEN         14          // bytes copied for a character name message

#elif defined(LOCALE_TEX_PAL)

#define MC_PROP_MODE        1           // Mess_center_x Mode of the prompts; the 8 px walk ignores it
#define MC_PROP_ATTR        0           // proportional-spacing bit of the prompts' print attribute
#define MC_SAVE_ENTRY       SAVE_MESS   // first state of a confirmed save

// left X shared by two lines or two choices: the centred X of the wider of messages A and B
#define MC_PAIR_X(A, B)     ((SHORT)Mess_center_x(A, 1) < (SHORT)Mess_center_x(B, 1) ? Mess_center_x(A, 1) : Mess_center_x(B, 1))
#define MC_LINES_X(Msg)     MC_PAIR_X(Msg, 75)      // two-line saving, loading and checking prompts

// identity window: the message that centres it and the X offsets from that centre; the offsets put
// the English text, 8 px per character, where the USA build has it
#define MC_IDENT_MESS       0x46
#define MC_IDENT_HEAD_X     (-0x26)
#define MC_IDENT_ITEM_X     (-0x18)
#define MC_IDENT_CURSOR_X   (-0x34)
#define MC_IDENT_WIN_X      (-30)
#define MC_IDENT_ATTR       MOJI_PRI(2)

// file list, overwrite prompt and scroll arrow X positions and glyphs; the German file list starts
// 12 px further right than the Italian one, and the French and Spanish file lists 16 px further left.
// the retail MEM_CARD.BIN files load these as immediates: the Italian one loads cursor 0x21, mark
// 0x25, number 0x2C, dot 0x3C and name 0x44; the German one cursor 0x2D, mark 0x31, number 0x38, dot
// 0x48 and name 0x50; the French and Spanish ones cursor 0x11, mark 0x15, number 0x1C, dot 0x2C and
// name 0x34. the same name value is added to the width of message 0x22 for the info column
#ifdef LOCALE_DE_DE
#define MC_CURSOR_X         0x2D
#define MC_MARK_X           0x31        // "&" that holds the selected row
#define MC_LIST_NO_X        0x38
#define MC_LIST_DOT_X       0x48
#define MC_LIST_NAME_X      0x50
#define MC_LIST_INFO_X      ((SHORT)Mess_width(0x22) + 0x50)
#elif defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
#define MC_CURSOR_X         0x11
#define MC_MARK_X           0x15        // "&" that holds the selected row
#define MC_LIST_NO_X        0x1C
#define MC_LIST_DOT_X       0x2C
#define MC_LIST_NAME_X      0x34
#define MC_LIST_INFO_X      ((SHORT)Mess_width(0x22) + 0x34)
#else
#define MC_CURSOR_X         0x21
#define MC_MARK_X           0x25        // "&" that holds the selected row
#define MC_LIST_NO_X        0x2C
#define MC_LIST_DOT_X       0x3C
#define MC_LIST_NAME_X      0x44
#define MC_LIST_INFO_X      ((SHORT)Mess_width(0x22) + 0x44)
#endif
#define MC_DOT_CODE         0x79        // '.' of the list number
#define MC_YESNO_X          0x94
#define MC_YESNO_CURSOR_X   0x84
#define MC_ARROW_X          0x9C
#define MC_ARROW_UP         0x9E

#define MC_NAME_LEN         14          // bytes copied for a character name message

#else

#endif

// card_mes_data through Mcard are declared inline here, rather than grouped as a separate
// data block, to keep the emission order of this overlay's .rdata/.bss.

#include "DEF\MSG_CARD.H"

#ifdef LOCALE_JA_JP
// byte table, 19 entries; the zero byte after it is alignment before pMwork
UCHAR Input_wait_tbl[19] =
{
    0x1E, 0x0E, 0x0A, 0x14, 0x1E, 0x19, 0x11, 0x1E,   // 0-7 //
    0x18, 0x14, 0x10, 0x13, 0x0E, 0x19, 0x0E, 0x12,   // 8-15 //
    0x0C, 0x14, 0x18   // 16-18 //
};
#else
// byte table, 34 entries; the 2 zero bytes after it are alignment before pMwork
UCHAR Input_wait_tbl[34] =
{
    0x0A, 0x10, 0x0C, 0x12, 0x0C, 0x0F, 0x0B, 0x0D,   // 0-7 //
    0x14, 0x13, 0x0D, 0x0C, 0x12, 0x10, 0x11, 0x13,   // 8-15 //
    0x0E, 0x12, 0x0E, 0x12, 0x0C, 0x14, 0x0E, 0x12,   // 16-23 //
    0x10, 0x11, 0x13, 0x0E, 0x12, 0x0E, 0x12, 0x0C,   // 24-31 //
    0x14, 0x0E   // 32-33 //
};
#endif

MWORK Mcard;            // memory card work block that pMwork points at
MWORK* pMwork = &Mcard; // memory card work area

#include "DEF\MSG_SAVE.H"

#if defined(LOCALE_JA_JP) && !defined(DISC2)
// string control codes, [0] = end; the last 2 entries are stale bytes up to the word boundary and
// are never read
UCHAR Mess_ctrl[8] =
{
    0xFE,   // 0 //
    0xFD,   // 1 //
    0xFB,   // 2 //
    0xFA,   // 3 //
    0xF9,   // 4 //
    0xF8,   // 5 //
    0xBE,   // 6 //
    0xBE    // 7 //
};
#else
// string control codes, [0] = end
UCHAR Mess_ctrl[6] =
{
    0xFE,   // 0 //
    0xFD,   // 1 //
    0xFB,   // 2 //
    0xFA,   // 3 //
    0xF9,   // 4 //
    0xF8    // 5 //
};
#endif

#ifndef LOCALE_JA_JP
// by Pl_id: offset in the file list name of the digit that
// Dummy16 is added to (Extreme Battle saves)
UCHAR Mc_slot_ofs[16] =
{
    0x04, 0x06, 0x04, 0x06, 0x04, 0x06, 0x04, 0x06,   // 0-7 //
    0x04, 0x06, 0x00, 0x05, 0x00, 0x00, 0x03, 0x00   // 8-15 //
};
#endif

#if defined(DISC2)
static UCHAR Cursor_x_old; // uninitialised; the first byte of the overlay .bss, ahead of Mcard
#elif defined(LOCALE_JA_JP)
// Stale bytes in the alignment gaps around Cursor_x_old, initialised so that they stay in .data and
// Cursor_x_old sits right after Mc_data_pad.
UCHAR Mc_data_pad[4] =
{
    0xBE,   // 0 //
    0xBE,   // 1 //
    0xBE,   // 2 //
    0xBE    // 3 //
};

static UCHAR Cursor_x_old = 0; // Cursor_x of the previous frame, ahead of Mcard

static UCHAR Mc_gap0 = 0;
static UCHAR Mc_gap1 = 0;
static UCHAR Mc_gap2 = 0;

UCHAR Mc_bss_pad[4] =
{
    0xF3,   // 0 //
    0x15,   // 1 //
    0xB7,   // 2 //
    0xB8    // 3 //
};
#else
// Stale words in the alignment gaps around Cursor_x_old: the 4 bytes that close .data, then the 3 + 4
// bytes between Cursor_x_old and Mcard. Initialising them keeps them in .data, so Cursor_x_old starts
// at 0 and sits right after Mc_data_pad.
UCHAR Mc_data_pad[4] =
{
    0x20,   // 0 //
    0x00,   // 1 //
    0xB4,   // 2 //
    0x8F    // 3 //
};

static UCHAR Cursor_x_old = 0; // Cursor_x of the previous frame, ahead of Mcard

static UCHAR Mc_gap0 = 0;
static UCHAR Mc_gap1 = 0;
static UCHAR Mc_gap2 = 0;

UCHAR Mc_bss_pad[4] =
{
    0x18,   // 0 //
    0x00,   // 1 //
    0xB2,   // 2 //
    0x8F    // 3 //
};
#endif

VOID Mem_card(VOID)
{
    ULONG Level;  // suspended task slot to signal on exit (0 or 2)

    if (Task_status(0) == 1)
    {
        Task_suspend(0);
        Card_access();
        Level = 0;
    }
    else
    {
        if (Task_status(2) != 1)
        {
            return;
        }
        Task_suspend(2);
        Card_access();
        Main.Bg_chg_flg = 0;
        Level = 2;
    }
    Task_signal(Level);
    Task_exit();
}

static INT Mess_center_x(INT Msg, INT Mode)
{
    INT Width;      // accumulated text width in pixels
    UINT Ch;        // glyph code at the read position
    UINT Ctrl;      // index into Mess_ctrl while matching a control code
    UCHAR* pChar;   // read position in the message string

    Width = 0;
    pChar = &card_mes_data[card_mes_ofs[Msg]];
    for (;;)
    {
        Ch = *pChar;
        if (Ch >= 0xEE)
        {
            for (Ctrl = 0; Ctrl < 6; Ctrl++)
            {
                if (*pChar == Mess_ctrl[Ctrl])
                {
                    if (Ctrl == 0)
                    {
                        goto Done;
                    }
                    pChar++;
                    break;
                }
            }
        }
        else
        {
#ifdef LOCALE_TEX_PAL
            (VOID)Mode;
            Width += 8;
#else
            if (Mode != 0 && Ch < 0x57)
            {
                Width += (SCHAR)Prop_tbl[Ch * 2 + 1];
            }
            else
            {
                Width += 0xE;
            }
#endif
        }
        pChar++;
    }
Done:
    return (SHORT)((0x140 - Width) >> 1);
}

static INT Mess_width(INT Msg)
{
    INT Width;      // accumulated text width in pixels
    UINT Ch;        // glyph code at the read position
    UINT Ctrl;      // index into Mess_ctrl while matching a control code
    UCHAR* pChar;   // read position in the message string

    Width = 0;
    pChar = &card_mes_data[card_mes_ofs[Msg]];
    for (;;)
    {
        Ch = *pChar;
        if (Ch >= 0xEE)
        {
            for (Ctrl = 0; Ctrl < 6; Ctrl++)
            {
                if (*pChar == Mess_ctrl[Ctrl])
                {
                    if (Ctrl == 0)
                    {
                        goto Done;
                    }
                    pChar++;
                    break;
                }
            }
        }
        else
        {
#if defined(LOCALE_JA_JP)
            Width += 0xE;
#elif defined(LOCALE_TEX_PAL)
            Width += 8;
#else
            if (Ch < 0x57)
            {
                Width += (SCHAR)Prop_tbl[Ch * 2 + 1];
            }
            else
            {
                Width += 0xE;
            }
#endif
        }
        pChar++;
    }
Done:
    return (SHORT)Width;
}

VOID Card_access(VOID)
{
    register UCHAR Rno;           // current menu state
    CHAR rpt_cnt;                 // up/down auto-repeat countdown, reloaded on a fresh press
    register UCHAR blink_cnt;     // cursor blink counter, 0-0x1F
    register MWORK* pMc;          // local alias for the memory card work block pMwork
    register UCHAR err_code;      // EMESS_* number shown by ERR_MESS / ERR_MESS2; card check results before that
    CFILE_INFO File_info;         // scratch file listing for the save-file search
    register UCHAR cursor;        // highlighted menu row
    UCHAR cursor_max;             // last valid cursor row in the current state
    UCHAR cursor_prev;            // cursor row last frame, restarts the blink on change
    CHAR Card_mess[72];           // save header text built by Card_mess_make
    UCHAR item_bak[48];           // item work backup, restored if the card write fails
    UCHAR equip_bak;              // Equip_no backup, restored if the card write fails
    UCHAR Mode;                   // 0 = save, 1 = load (from System_flg bit 10)
    UCHAR i;                      // title clear loop counter
    UCHAR sel_cursor;             // row confirmed in FILE_SEL
    CHAR title_bak[24];           // copy of the selected file name taken before it is rewritten, never read
    SAVE_BLOCK* pSave_info;       // save summary of the slot picked for loading
    BOOL ready;                   // Card_poll result, nonzero when the previous poll timed out
    INT i_tmp;                    // scratch: message X origin, then card event / VSync count
    UINT res;                     // card access result code
    register ULONG X;             // System_flg with SYS_TOFU_SURVIVOR cleared (LOAD2)

    Rno = SLOT_CHECK;
    blink_cnt = 0;
    pMc = pMwork;
    cursor = 0;
    Mode = (G.System_flg >> 10) & 1;
    G.System_flg &= ~SYS_CARD_LOAD;
    Cardaccess_init(Mode);
    pMc->Pad_stop = 1;
    pMc->Card_err_flg = 0;
    pMc->Card_ready = 0;
    do
    {
        pMc->Card_poll_req = 0;
        if (pMc->Pad_stop == 0)
        {
            if ((G.Padd1_trg & (PAD_UP | PAD_DOWN)) != 0)
            {
                rpt_cnt = 6;
            }
            else
            {
                if (rpt_cnt != 0)
                {
                    goto rpt_dec;
                }
                rpt_cnt = 2;
            }
            if (Rno == SEL_SLOT)
            {
                if ((G.Padd1 & PAD_UP) != 0)
                {
                    blink_cnt = 0;
                    cursor--;
                    Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                }
                if ((G.Padd1 & PAD_DOWN) != 0)
                {
                    blink_cnt = 0;
                    cursor++;
                    Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                }
                if ((SCHAR)cursor < 0)
                {
                    cursor = cursor_max;
                }
#ifdef LOCALE_JA_JP
                if (cursor > cursor_max)
#else
                if (cursor_max < cursor)
#endif
                {
                    cursor = 0;
                }
            }
            else
            {
                if (Rno == FILE_SEL)
                {
                    if (((G.Padd1 & PAD_UP) != 0) && (cursor == 0))
                    {
                        if (pMc->Scrl_ofs != 0)
                        {
                            Rno = SCRL_UP;
                            blink_cnt = 0;
                            pMc->Scrl_ofs--;
                            pMc->Scrl_cnt = -20;
                            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                            goto cursor_range;
                        }
                        if ((G.Padd1_trg & PAD_UP) != 0)
                        {
                            Rno = PAGE_CHANGE;
                            cursor = 4;
                            blink_cnt = 0;
                            pMc->Scrl_ofs = 10;
                            pMc->Pad_stop = 1;
                            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                            goto cursor_range;
                        }
                    }
                    if (((G.Padd1 & PAD_DOWN) != 0) && (cursor == 4))
                    {
                        if (pMc->Scrl_ofs < 10)
                        {
                            pMc->Scrl_ofs++;
                            Rno = SCRL_DOWN;
                            blink_cnt = 0;
                            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                            goto cursor_range;
                        }
                        if ((G.Padd1_trg & PAD_DOWN) != 0)
                        {
                            Rno = PAGE_CHANGE;
                            cursor = 0;
                            blink_cnt = 0;
                            pMc->Scrl_ofs = 0;
                            pMc->Pad_stop = 1;
                            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                            goto cursor_range;
                        }
                    }
                }
                if (((G.Padd1 & PAD_UP) != 0) && (cursor != 0))
                {
                    blink_cnt = 0;
                    cursor--;
                    Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                }
                if (((G.Padd1 & PAD_DOWN) != 0) && (cursor < cursor_max))
                {
                    blink_cnt = 0;
                    cursor++;
                    Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                }
            }
cursor_range:
            if ((cursor_max != 0) && (cursor_max < cursor))
            {
                cursor = cursor_max;
            }
            pMc->Cdisp = 0;
            goto pad_done;
rpt_dec:
            rpt_cnt--;
        }
pad_done:
        if (cursor != cursor_prev)
        {
            blink_cnt = 0;
        }
        blink_cnt = (blink_cnt + 1) & 0x1F;
        pMc->Cdisp = (CHAR)(blink_cnt >> 4);
        cursor_prev = cursor;
        switch (Rno)
        {
        case SLOT_CHECK:
            {
                ULONG X;  // Wslot_check result: bit 0 = slot 1 failed, bit 1 = slot 2 failed; if exactly one, Port = X & 1 is the other
                X = Wslot_check();
                if (X == 1 || X == 2)
                {
                    pMc->Port = X & 1;
                    if (pMc->Win_show_flg != 0)
                    {
                        cursor = 0;
                        blink_cnt = 0;
                        Rno = IDENT_SEL;
                        break;
                    }
                    Rno = NOW_CHECKING;
                    break;
                }
                if (X == 3)
                {
                    pMc->Port = 0;
                    Rno = ERR_MESS;
                    err_code = EMESS_4;
                    break;
                }
            }
            Rno = SEL_SLOT;
            blink_cnt = 0;
            pMc->Pad_stop = 0;
            cursor = 0;
            break;
        case USE_CARD:
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor == 1)
                {
                    goto cancel_snd;
                }
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                Rno = SLOT_CHECK;
#ifdef LOCALE_JA_JP
                pMc->Pad_stop = cursor_max;
                cursor = 0;
#else
                cursor = 0;
                pMc->Pad_stop = cursor_max;
#endif
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                goto cancel_snd;
            }
            break;
        case SEL_SLOT:
            cursor_max = 2;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor == 2)
                {
                    goto cancel_snd;
                }
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                pMc->Port = cursor;
                pMc->Pad_stop = 1;
                if (pMc->Win_show_flg != 0)
                {
                    cursor = 0;
                    blink_cnt = 0;
                    Rno = IDENT_SEL;
                }
                else
                {
                    Rno = NOW_CHECKING;
                }
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                goto cancel_snd;
            }
            break;
        case ERR_MESS:
            cursor_max = 0;
            cursor = 0;
            if (err_code >= EMESS_2 && err_code <= EMESS_3)
            {
                pMc->Unk_11d5 = 1;
            }
            if (((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                Rno = USE_CARD;
                pMc->Pad_stop = 0;
                pMc->Scrl_cnt = 0;
                pMc->Scrl_ofs = 0;
                pMc->Unk_11d5 = 0;
                break;
            }
            break;
        case CHECK_WAIT:
            Rno = NOW_CHECKING;
            break;
        case NOW_CHECKING:
#ifdef LOCALE_JA_JP
            i_tmp = Mess_center_x(CMOJI_07, MC_PROP_MODE);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, card_mes_data + card_mes_ofs[CMOJI_07], MOJI_PRI(2));
            Rno = CARD_CHECK;
#else
            i_tmp = MC_LINES_X(CMOJI_07);
            Mess_print((INT)(SHORT)i_tmp, 0xB2, card_mes_data + card_mes_ofs[CMOJI_07], MC_PROP_ATTR | MOJI_PRI(2));
            Rno = CARD_CHECK;
            i_tmp = MC_LINES_X(CMOJI_07);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, card_mes_data + card_mes_ofs[75], MC_PROP_ATTR | MOJI_PRI(2));
#endif
            Task_sleep(1);
            break;
        case CARD_CHECK:
            cursor_max = 5;
            pMc->Pad_stop = 0;
            err_code = Card_check(pMc->Port);
            if (err_code != 0)
            {
                switch (err_code)
                {
                case 1:
                case 2:
                    Rno = ERR_MESS;
                    err_code = EMESS_4;
                    break;
                case 3:
                    Rno = ERR_MESS;
                    err_code = EMESS_1;
                    break;
                }
            }
            else
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 0)
                {
                    err_code = Check_card(pMc->F_num);
                    Card_search(pMc->Port, &File_info, "");
                    pMc->Total_size = File_info.total_size;
                }
                switch (err_code)
                {
                case 1:
                    Rno = ERR_MESS;
                    err_code = EMESS_4;
                    break;
                case 0:
                    if (Mode == 1)
                    {
                        Rno = ERR_MESS;
                        if (pMc->File_info.num == 0)
                        {
                            err_code = EMESS_3;
                            break;
                        }
                    }
                    if (Mode == 0)
                    {
                        if (pMc->File_info.num == 0)
                        {
                            Rno = ERR_MESS;
                            if (pMc->Total_size == 0x1E000)
                            {
                                err_code = EMESS_2;
                                break;
                            }
                        }
                    }
                    blink_cnt = 0;
                    cursor = G.Save_cursor & 0xF;
                    Rno = FILE_SEL;
                    pMc->Scrl_ofs = G.Save_cursor >> 4;
                    break;
                case 2:
                    if (Mode == 1)
                    {
                        Rno = ERR_MESS;
                        err_code = EMESS_9;
                    }
                    else
                    {
                        cursor = 1;
                        Rno = FORMAT_CHECK;
                    }
                    break;
                case 3:
                    Rno = ERR_MESS;
                    err_code = EMESS_1;
                    break;
                }
            }
            break;
        case FILE_SEL:
            cursor_max = 4;
            pMc->Unk_11d5 = 1;
            G.Save_cursor = cursor | pMc->Scrl_ofs << 4;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                sel_cursor = cursor;
                if (pMwork->Ident_sel != 0)
                {
                    Card_search(pMc->Port, &File_info, MC_FIND_DS);
                }
                else
                {
                    Card_search(pMc->Port, &File_info, MC_FIND_BIO2);
                }
                if (File_info.num == 0)
                {
                    VSync(0);
                    err_code = Card_check(pMc->Port);
                    if (err_code != 0)
                    {
                        Rno = ERR_MESS;
                        err_code = EMESS_4;
                        pMc->Unk_11d5 = 0;
                        break;
                    }
                }
                Rno = READY;
                pMc->Pad_stop = 1;
                pMc->Unk_11d5 = 0;
                break;
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                blink_cnt = 0;
                if (pMc->Win_show_flg != 0)
                {
                    cursor = pMc->Ident_sel;
                    Rno = IDENT_SEL;
                }
                else
                {
                    Rno = OTHER_SLOT;
                }
                pMc->Unk_11d5 = 0;
                break;
            }
            else
            {
                ready = Card_poll(pMc->Port);
                if (ready == 0)
                {
                    break;
                }
                Rno = ERR_MESS;
                err_code = EMESS_4;
                pMc->Port = 0;
                pMc->Unk_11d5 = 0;
                break;
            }
            break;
        case READY:
            cursor = sel_cursor;
            if (Mode == 0)
            {
                strcpy(title_bak, File_info.title[cursor + pMc->Scrl_ofs]);
                i = 0;
                do
                {
                    File_info.title[cursor + pMc->Scrl_ofs][i] = 0;
                    i++;
                } while (i < 0x16);
                if (pMwork->Ident_sel != 0)
                {
                    memcpy(File_info.title[cursor + pMc->Scrl_ofs], MC_FNAME_DS, 15);
                }
                else
                {
                    memcpy(File_info.title[cursor + pMc->Scrl_ofs], MC_FNAME_BIO2, 15);
                }
                File_info.title[cursor + pMc->Scrl_ofs][12] += (cursor + pMc->Scrl_ofs) / 10;
                File_info.title[cursor + pMc->Scrl_ofs][13] += (cursor + pMc->Scrl_ofs) % 10;
                File_info.title[cursor + pMc->Scrl_ofs][14] = 0;
                Rno = OVERWRITE;
                if (pMc->F_num[cursor + pMc->Scrl_ofs] < 0xF)
                {
                    pMc->Cursor_old = cursor;
                    cursor = 1;
                    pMc->Pad_stop = 0;
                }
                else
                {
                    Rno = MC_SAVE_ENTRY;
                    if (pMc->Total_size == 0x1E000)
                    {
                        err_code = EMESS_2;
                        Rno = ERR_MESS2;
                        pMc->Cursor_old = cursor;
                    }
                }
                break;
            }
            if (pMc->F_num[cursor + pMc->Scrl_ofs] == 15)
            {
                err_code = EMESS_3;
                Rno = ERR_MESS2;
                pMc->Pad_stop = 0;
                pMc->Cursor_old = cursor;
                break;
            }
            pSave_info = (SAVE_BLOCK*)((UCHAR*)pMc->Save_info + (cursor + pMc->Scrl_ofs) * 0x80);
            if ((G.System_flg & SYS_EX_BATTLE) != 0)
            {
                if ((pSave_info->Status_bak & STAT_EX_SAVE) == 0)
                {
                    Rno = ERR_MESS2;
                    err_code = EMESS_10;
                    pMc->Pad_stop = 0;
                    pMc->Cursor_old = cursor;
                    break;
                }
            }
#ifdef DISC2
            else if (((pSave_info->Status_bak & STAT_EX_SAVE) == 0) && (pSave_info->Pl_id < 0xC || pSave_info->Pl_id > 0xD) && ((pSave_info->Pl_id & 1) == 0))
            {
                Rno = ERR_MESS2;
                err_code = EMESS_8;
#else
            else if (((pSave_info->Status_bak & STAT_EX_SAVE) == 0) && (pSave_info->Pl_id < 0xC || pSave_info->Pl_id > 0xD) && ((pSave_info->Pl_id & 1) != 0))
            {
                Rno = ERR_MESS2;
                err_code = EMESS_7;
#endif
                pMc->Pad_stop = 0;
                pMc->Cursor_old = cursor;
                break;
            }
#ifdef LOCALE_JA_JP
            i_tmp = Mess_center_x(CMOJI_16, MC_PROP_MODE);
            Mess_print((INT)(SHORT)i_tmp, 0xCA, card_mes_data + card_mes_ofs[CMOJI_16], MOJI_PRI(2));
            Rno = LOAD;
#else
            i_tmp = MC_LINES_X(CMOJI_16);
            Mess_print((INT)(SHORT)i_tmp, 0xBA, card_mes_data + card_mes_ofs[CMOJI_16], MC_PROP_ATTR | MOJI_PRI(2));
            Rno = LOAD;
            i_tmp = MC_LINES_X(CMOJI_16);
            Mess_print((INT)(SHORT)i_tmp, 0xCA, card_mes_data + card_mes_ofs[75], MC_PROP_ATTR | MOJI_PRI(2));
#endif
            break;
#ifndef LOCALE_JA_JP
        case SAVE_MESS:
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 0xB2, card_mes_data + card_mes_ofs[74], MC_PROP_ATTR | MOJI_PRI(2));
            Rno = SAVE_MESS2;
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, card_mes_data + card_mes_ofs[75], MC_PROP_ATTR | MOJI_PRI(2));
            break;
        case SAVE_MESS2:
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 0xB2, card_mes_data + card_mes_ofs[74], MC_PROP_ATTR | MOJI_PRI(2));
            Rno = SAVE;
            i_tmp = MC_LINES_X(74);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, card_mes_data + card_mes_ofs[75], MC_PROP_ATTR | MOJI_PRI(2));
            break;
#endif
        case SAVE:
            {
                LONG item_idx;   // inventory slot of the ink ribbon (item 0x1E)

                Memcpy(item_bak, G.SaveData.Item_work, 0x2C);
                equip_bak = G.SaveData.Equip_no;
                item_idx = Search_item_id(ITEM_30);
                cursor = sel_cursor;
                if (!--G.SaveData.Item_work[item_idx].Num)
                {
                    G.SaveData.Item_work[item_idx].Id = ITEM_00;
                    G.SaveData.Item_work[item_idx].Size = 0;
                    Sort_item();
                }
            }
            G.SaveData.Save_cnt++;
            Save_push();
            Memcpy(&pMc->Save_info[cursor + pMc->Scrl_ofs], &G.SaveData.Game_play_time, 0x80);
            Card_mess_make(Card_mess, (ULONG)&G.SaveData, cursor + pMc->Scrl_ofs);
            err_code = Card_write(&G.SaveData, pMc->Port, ((CHAR*)File_info.title) + (cursor + pMc->Scrl_ofs) * 0x16, Card_mess, 0x800);
            if (err_code != 0)
            {
                G.SaveData.Save_cnt--;
                Memcpy(G.SaveData.Item_work, item_bak, 0x2C);
                G.SaveData.Equip_no = equip_bak;
                err_code = EMESS_5;
                Rno = ERR_MESS;
                pMc->Pad_stop = 0;
                break;
            }
            pMc->F_num[cursor + pMc->Scrl_ofs] = 0;
            pMc->Cursor_x = -1;
            pMc->Wait_cnt = 0;
            Rno = SAVE_DEMO;
            pMc->Input_wait = Input_wait_tbl[0] >> 1;
        case SAVE_DEMO:
            pMc->Input_wait--;
            if (pMc->Input_wait == 0)
            {
                pMc->Cursor_x++;
                if ((SCHAR)pMc->Cursor_x < 0)
                {
                    goto exit_card;
                }
                pMc->Wait_cnt++;
                pMc->Input_wait = Input_wait_tbl[pMc->Wait_cnt] >> 1;
            }
            break;
        case LOAD:
            Rno = LOAD2;
            break;
        case LOAD2:
            cursor = sel_cursor;
            res = Card_read(&pMc->Card, pMc->File_info.title[pMc->F_num[cursor + pMc->Scrl_ofs]], 0x800, 0);
            if ((res & 0xFF) != 0)
            {
                err_code = EMESS_6;
                Rno = ERR_MESS2;
                pMc->Cursor_old = cursor;
                pMc->Pad_stop = 0;
                break;
            }
            memcpy16((ULONG*)&G.SaveData, (ULONG*)&pMc->Card, sizeof(SAVE_DATA));
            if (G.SaveData.Pl_id == 0xC || G.SaveData.Pl_id == 0xD)
            {
                X = G.System_flg & ~SYS_TOFU_SURVIVOR;
                G.System_flg = X | SYS_TIMER;
                G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
                err_code = 1;
                if (G.SaveData.Pl_id == 0xD)
                {
                    G.System_flg = X | SYS_TOFU_SURVIVOR | SYS_TIMER;
                }
            }
            else
            {
                G.Status_flg = G.SaveData.Status_bak;
                if ((G.SaveData.Status_bak & STAT_EX_SAVE) != 0)
                {
                    G.ExData[3] = G.SaveData.Pl_id;
                    G.ExData[1] = (UCHAR)G.SaveData.Dummy[1];
                    G.ExData[2] = (UCHAR)G.SaveData.Sce_timer;
                    Memcpy(G.ExData + 4, G.SaveData.ExData3 + 8, 0x3C);
                }
                if ((G.System_flg & SYS_EX_BATTLE) == 0)
                {
                    if ((G.Status_flg & STAT_EX_SAVE) == 0)
                    {
                        goto load_pop_exit;
                    }
                }
                else if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EX_STARTED) != 0)
                {
                    goto load_pop_exit;
                }
                G.System_flg |= SYS_EX_BATTLE;
                G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
                err_code = 1;
            }
            goto exit_check;
load_pop_exit:
            Load_pop();
            goto exit_card;
        case FORMAT_CHECK:
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor != 0)
                {
                    Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                    cursor = 0;
                    Rno = USE_CARD;
                }
                else
                {
                    Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                    Rno = FORMAT;
                }
                break;
            }
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                Rno = SLOT_CHECK;
#ifdef LOCALE_JA_JP
                pMc->Pad_stop = cursor_max;
                cursor = 0;
#else
                cursor = 0;
                pMc->Pad_stop = cursor_max;
#endif
            }
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = EMESS_4;
            }
            break;
        case FORMAT:
            res = Card_check(pMc->Port);
            if ((res & 0xFF) == 0)
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 2)
                {
                    res = Card_format(pMc->Port);
                    if (res == 0)
                    {
                        Rno = NOW_CHECKING;
                        G.Save_cursor = 0;
                        pMc->Pad_stop = 1;
                        break;
                    }
                }
                err_code = EMESS_0;
                Rno = ERR_MESS;
            }
            else
            {
                err_code = (UINT)((res & 0xFF) == 1) << 2;
                cursor = 0;
                Rno = ERR_MESS;
            }
            break;
        case ERR_MESS2:
#ifdef LOCALE_JA_JP
            cursor_max = 0;
            cursor = 0;
#else
            cursor = 0;
            cursor_max = 0;
#endif
            if (((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                pMc->Pad_stop = 0;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                Rno = FILE_SEL;
#ifdef LOCALE_JA_JP
                cursor_max = pMc->Cursor_old;
                cursor = cursor_max;
                blink_cnt = 0;
#else
                if (err_code == EMESS_2)
                {
                    Rno = USE_CARD;
                    pMc->Scrl_cnt = 0;
                    pMc->Scrl_ofs = 0;
                }
                else
                {
                    cursor_max = pMc->Cursor_old;
                    cursor = cursor_max;
                    blink_cnt = 0;
                }
#endif
            }
            i_tmp = Mess_center_x(err_code + 0x14, MC_PROP_MODE);
            Mess_print((INT)(SHORT)i_tmp, 0xC4, card_mes_data + card_mes_ofs[20 + err_code], MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = EMESS_4;
            }
            break;
        case OVERWRITE:
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor == 0)
                {
                    Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                    blink_cnt = 0;
                    pMc->Pad_stop = cursor_max;
                    Rno = MC_SAVE_ENTRY;
                }
                else
                {
                    Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                    Rno = FILE_SEL;
                    blink_cnt = 0;
                }
                cursor_max = pMc->Cursor_old;
                cursor = cursor_max;
                break;
            }
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
#ifdef LOCALE_JA_JP
                cursor_max = pMc->Cursor_old;
                cursor = cursor_max;
                Rno = FILE_SEL;
#else
                Rno = FILE_SEL;
                cursor_max = pMc->Cursor_old;
                cursor = cursor_max;
#endif
                blink_cnt = 0;
            }
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = EMESS_4;
            }
            break;
        case SCRL_UP:
            pMc->Scrl_cnt += 0x14;
            if (pMc->Scrl_cnt == 0)
            {
                Rno = FILE_SEL;
                blink_cnt = 0;
            }
            break;
        case SCRL_DOWN:
            pMc->Scrl_cnt -= 0x14;
            if (pMc->Scrl_cnt == -0x14)
            {
                pMc->Scrl_cnt = 0;
                Rno = FILE_SEL;
                blink_cnt = 0;
            }
            break;
        case PAGE_CHANGE:
            Rno = FILE_SEL;
            blink_cnt = 0;
            pMc->Pad_stop = 0;
            break;
        case OTHER_SLOT:
            // check the other slot (Port ^ 1): if Card_check returns 0 the menu goes
            // back to the slot check (state 0), otherwise it leaves
            res = Card_check(pMc->Port ^ 1);
            if (res != 0)
            {
                cursor = 0;
                goto card_chk_err;
            }
            cursor = 0;
            Rno = SLOT_CHECK;
            break;
        case EXIT_CHECK:
            cursor_max = 1;
            if ((G.Key_trg & KEY_CONFIRM) != 0)
            {
                res = cursor;
                cursor = 0;
                if (res == 0)
                {
                    goto exit_snd;
                }
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                Rno = SLOT_CHECK;
            }
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                Rno = SLOT_CHECK;
            }
            break;
        case IDENT_SEL:
            pMc->Pad_stop = 0;
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                pMc->Ident_sel = cursor;
                Rno = NOW_CHECKING;
                pMc->Pad_stop = cursor_max;
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                Rno = OTHER_SLOT;
                blink_cnt = 0;
                pMc->Unk_11d5 = 0;
            }
        }
disp:
        Card_mess_disp(Rno, Mode, cursor, err_code);
        pMc->Card_ready = 0;
        if (pMc->Card_poll_req != 0)
        {
            i_tmp = Get_card_event();
            if (i_tmp == 1)
            {
                pMc->Card_ready = 1;
            }
            do
            {
                i_tmp = VSync(1);
            } while (i_tmp < 300);
        }
        Task_sleep(1);
    } while (1);
cancel_snd:
    if (pMc->Card_err_flg == 0)
    {
        Snd_se_stad(SOUND_CORE_CANCEL, NULL);
    }
exit_check:
    if ((Mode != 0) || ((G.System_flg & SYS_ENDING) == 0))
    {
        goto exit_mode_ck;
    }
    Rno = EXIT_CHECK;
    cursor = 1;
    goto disp;
card_chk_err:
    pMc->Card_err_flg = 1;
    goto cancel_snd;
exit_snd:
    Snd_se_stad(SOUND_CORE_CANCEL, NULL);
    goto exit_card;
exit_mode_ck:
    if (Mode == 1)
    {
        G.System_flg |= SYS_CARD_LOAD;
    }
exit_card:
    Cardaccess_exit(Mode);
}

VOID Cardaccess_init(CHAR Mode)
{
    RECT Rect;     // scratch source rect for the scroll mask draw-moves
    ULONG Status;  // fade status polled until the fade-in completes
#if !defined(LOCALE_JA_JP) && !defined(LOCALE_IT_IT) && !defined(LOCALE_DE_DE) && !defined(LOCALE_FR_FR) && !defined(LOCALE_ES_ES)
    INT Width;     // pixel width of message 0x22 (file row text)
#endif
    INT Centre;    // centred X origin of message MC_IDENT_MESS (identity window text)
    SHORT Pos;     // left X of the identity window rectangles
    MWORK* pMw;    // local alias for the memory card work block pMwork

    pMw = pMwork;
    Fade_set(FADE_ATTR(1, FADE_BLEND_ADD), 0, FADE_MASK_RGB, 3);
    Fade_adjust(1, 0, RGB(0, 0, 0), NULL);
    Fade_set(FADE_ATTR(2, FADE_BLEND_ADD), 0, FADE_MASK_RGB, 3);
    Fade_adjust(2, 0, RGB(0, 0, 0), NULL);
    Fade_set(FADE_ATTR(3, FADE_BLEND_ADD), 0, FADE_MASK_RGB, 1);
    Fade_adjust(3, 0, RGB(0, 0, 0), NULL);
    Memclr(pMw, 0x47B);
    Main.Vloop = 2;
    Cd_read(TYPE00_PIX, SCRL_BUF, 0, (UCHAR*)"MEMORY CARD BG");
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x1800, FADE_MASK_RGB, 1);
    while (Status = Fade_status(0), Status == 0)
    {
        Task_sleep(1);
    }

    // four VRAM moves, Scrl_mask[strip][buffer]: each copies the strip above or below the file
    // list from the other display buffer into the one being drawn, over the sliding rows.
    // Card_mess_disp links them only while Scrl_cnt is non-zero, which no path leaves it at when
    // the screen is drawn
#if defined(LOCALE_JA_JP)
    Rect.x = 0x1B;
    Rect.w = 0x10A;
#elif defined(LOCALE_IT_IT)
    Rect.x = 0x28;
    Rect.w = 0xF0;
#elif defined(LOCALE_DE_DE)
    Rect.x = 0x34;
    Rect.w = 0xD8;
#elif defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
    Rect.x = 0x18;
    Rect.w = 0x110;
#else
    Width = Mess_width(0x22);
    Rect.x = (SHORT)((0x68 - (SHORT)Width) / 2);
    Width = Mess_width(0x22);
    Rect.w = 0x140 - (0x68 - (SHORT)Width) / 2 * 2;
#endif
    Rect.y = 0x114;
    Rect.h = 0xE;
    SetDrawMove(&pMw->Scrl_mask[0][0], &Rect, Rect.x, 0x24);
    Rect.y = 0x18C;
    Rect.h = 0x14;
    SetDrawMove(&pMw->Scrl_mask[1][0], &Rect, Rect.x, 0x9C);
    Rect.y = 0x24;
    Rect.h = 0xE;
    SetDrawMove(&pMw->Scrl_mask[0][1], &Rect, Rect.x, 0x114);
    Rect.y = 0x9C;
    Rect.h = 0x14;
    SetDrawMove(&pMw->Scrl_mask[1][1], &Rect, Rect.x, 0x18C);

    pMw->Bg_kido = 0;
#if defined(LOCALE_JA_JP)
    pMw->Bg_rect.x = 0x17;
    pMw->Bg_rect.y = 0x32;
    pMw->Bg_rect.w = 0x114;
#elif defined(LOCALE_IT_IT)
    pMw->Bg_rect.x = 0x24;
    pMw->Bg_rect.y = 0x32;
    pMw->Bg_rect.w = 0x102;
#elif defined(LOCALE_DE_DE)
    pMw->Bg_rect.x = 0x30;
    pMw->Bg_rect.y = 0x32;
    pMw->Bg_rect.w = 0xEA;
#elif defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES)
    pMw->Bg_rect.x = 0x14;
    pMw->Bg_rect.y = 0x32;
    pMw->Bg_rect.w = 0x122;
#else
    Width = Mess_width(0x22);
    pMw->Bg_rect.x = (SHORT)((0x68 - (SHORT)Width) / 2) - 4;
    pMw->Bg_rect.y = 0x32;
    Width = Mess_width(0x22);
    pMw->Bg_rect.w = (SHORT)Width + 0xE2;
#endif
    pMw->Bg_rect.h = 0x6A;

    pMw->Win_kido = 0;
    Centre = Mess_center_x(MC_IDENT_MESS, 1);
    Pos = (SHORT)Centre + MC_IDENT_WIN_X;
    pMw->Win_rect[1].x = Pos;
    pMw->Win_rect[0].x = Pos;
    pMw->Win_rect[0].y = 0x3C;
    pMw->Win_rect[1].y = 0x88;
    pMw->Win_rect[1].w = 0xE6;
    pMw->Win_rect[0].w = 0xE6;
    pMw->Win_rect[1].h = 0x2A;
    pMw->Win_rect[0].h = 0x2A;

    pMw->Mark_step = 1;
    pMw->Win_show_flg = 1;
    pMw->Scrl_ofs = 0;
    pMw->Scrl_cnt = 0;
    pMw->Scrl_disp = 0;
    pMw->Pad_stop = 0;
    pMw->Unk_11d5 = 0;
    pMw->Mark_pulse = 0;
    if (Mode == 0 || (G.System_flg & SYS_EX_BATTLE) != 0)
    {
        pMw->Win_show_flg = 0;
    }
#ifdef LOCALE_JA_JP
    if ((G.System_flg & SYS_ALT_DATA_SET) != 0)
    {
        pMw->Ident_sel = 1;
    }
    else
    {
        pMw->Ident_sel = 0;
    }
#else
    pMw->Ident_sel = 0;
#endif
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_ARRANGE)) != 0)
    {
        pMw->Ident_sel = 1;
    }
    Task_sleep(2);
}

VOID Cardaccess_exit(INT Param)
{
    ULONG Status;  // fade status polled until the fade-out completes

    Fade_off(1);
    Fade_off(2);
    Fade_off(3);
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
    while (Status = Fade_status(0), Status == 0)
    {
        Task_sleep(1);
    }
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
    Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
    Task_sleep(1);
    if (Param == 0 && (G.System_flg & SYS_ENDING) == 0)
    {
        Main.Vloop = 2;
        Main.Bg_chg_flg = 2;
    }
}

VOID Card_mess_disp(INT Rno, INT Mode, UINT Cursor, INT Err_code)
{
    ULONG i;                  // visible file row
    ULONG Kido_flg;           // 1 when the background panel brightness ramps up
    ULONG No;                 // save slot number shown on this row
    ULONG Col;                // text colour index, shifted into the print attribute
    MWORK* p;                 // local alias for the memory card work block pMwork
#ifdef LOCALE_TEX_PAL
    static UCHAR Mess_work[80] = { 0 }; // row text build buffer, 0xFE terminated
    SHORT Pair_x;             // left X of a pair of choices or prompt lines
#else
    UCHAR Mess_work[67];      // row text build buffer, 0xFE terminated
#endif
    SAVE_BLOCK* pSave_info;   // save summary of the slot shown on this row
    UCHAR Disp_ofs;           // length of the row name prefix (offset of its 0xFE terminator)
    UCHAR* pMes;              // write position inside Mess_work
    UCHAR End_flg;            // set when the typing animation reaches the last character
    ULONG Win_flg;            // 1 when the identity window brightness ramps up
    ULONG Row;                // row y shared by the two number prints
    ULONG Lim;                // loop test copy of i

    p = pMwork;
    Kido_flg = 0;
    Win_flg = 0;
    switch (Rno)
    {
    case SLOT_CHECK:
        break;
    case SEL_SLOT:
        if (Mode == 0)
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_05, MC_PROP_MODE), 0x40, MESS_STR(CMOJI_05), MC_PROP_ATTR | MOJI_PRI(2));
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x90, MESS_STR(CMOJI_00), MC_PROP_ATTR | MOJI_PRI(2));
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_06, MC_PROP_MODE), 0x40, MESS_STR(CMOJI_06), MC_PROP_ATTR | MOJI_PRI(2));
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x90, MESS_STR(CMOJI_01), MC_PROP_ATTR | MOJI_PRI(2));
        }
        Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x60, MESS_STR(CMOJI_02), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x78, MESS_STR(CMOJI_03), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case IDENT_SEL:
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_HEAD_X, 0x2C, MESS_STR(68), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 0x40, MESS_STR(70), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 0x54, MESS_STR(71), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_HEAD_X, 0x78, MESS_STR(69), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 0x8C, MESS_STR(72), MC_IDENT_ATTR);
        Mess_print((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_ITEM_X, 0xA0, MESS_STR(73), MC_IDENT_ATTR);
        Win_flg = 1;
        if (pMwork->Cdisp == 0)
        {
            if (Cursor != 0)
            {
                ((PRINT14_VA)Print14)((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_CURSOR_X, 0x78, PRINT_GREY, MOJI_PRI(0), (UCHAR*)"&", 0);
            }
            else
            {
                ((PRINT14_VA)Print14)((SHORT)Mess_center_x(MC_IDENT_MESS, 1) + MC_IDENT_CURSOR_X, 0x2C, PRINT_GREY, MOJI_PRI(0), (UCHAR*)"&", 0);
            }
        }
        break;
    case OVERWRITE:
        Mess_print((SHORT)Mess_center_x(CMOJI_08, MC_PROP_MODE), 0xB2, MESS_STR(CMOJI_08), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
        Mess_print(MC_YESNO_X, 0xC4, MESS_STR(CMOJI_09), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print(MC_YESNO_X, 0xD6, MESS_STR(CMOJI_10), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp(MC_YESNO_CURSOR_X, Cursor * 0x12 + 0xC4);
        ((PRINT14_VA)Print14)(MC_MARK_X, p->Cursor_old * 0x14 + 0x38, PRINT_DARK_GREY, MOJI_PRI(0), (UCHAR*)"&", 0);
    case FILE_SEL:
    case READY:
#ifndef LOCALE_JA_JP
    case SAVE_MESS:
    case SAVE_MESS2:
#endif
    case SAVE:
    case SAVE_DEMO:
    case LOAD:
    case ERR_MESS2:
    case SCRL_UP:
    case SCRL_DOWN:
        Card_blink_head(Mode);
        for (i = 0; (Lim = i, (p->Scrl_cnt != 0) ? Lim < 6 : Lim < 5); i++)
        {
            if (Rno == SCRL_DOWN)
            {
                Col = 0;
                No = i + p->Scrl_ofs - 1;
            }
            else
            {
                Col = 0;
                No = i + p->Scrl_ofs;
            }
            if (No < 9)
            {
                Mess_work[0] = 0;
            }
            else
            {
                Mess_work[0] = (No + 1) / 10 + 12;
            }
            Mess_work[1] = (No + 1) % 10 + 12;
            Mess_work[2] = 0xFE;
            Mess_print(MC_LIST_NO_X, p->Scrl_cnt + (Row = i * 0x14 + 0x38), Mess_work, MC_PROP_ATTR | MOJI_PRI(2));
            Mess_work[0] = MC_DOT_CODE;
            Mess_work[1] = 0xFE;
            Mess_print(MC_LIST_DOT_X, p->Scrl_cnt + Row, Mess_work, MOJI_PRI(2));
            if (p->F_num[No] < 0xF)
            {
                pSave_info = &p->Save_info[No];
                if (pSave_info->Status_bak & STAT_SCENARIO_B)
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Memcpy(Mess_work, MESS_STR(34), MC_NAME_LEN);
                        Col = 2;
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(33), MC_NAME_LEN);
                        Col = 4;
                    }
                }
                else
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Memcpy(Mess_work, MESS_STR(32), MC_NAME_LEN);
                        Col = 2;
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(31), MC_NAME_LEN);
                        Col = 4;
                    }
                }
                if (pSave_info->Status_bak & STAT_EASY_MODE)
                {
                    Col = 0;
                }
                if (pSave_info->Status_bak & STAT_EX_SAVE)
                {
                    if (pSave_info->Pl_id == 0)
                    {
                        Memcpy(Mess_work, MESS_STR(37), MC_NAME_LEN);
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(38), MC_NAME_LEN);
                    }
                    if (pSave_info->Pl_id == 11)
                    {
                        Memcpy(Mess_work, MESS_STR(40), MC_NAME_LEN);
                    }
                    if (pSave_info->Pl_id == 14)
                    {
                        Memcpy(Mess_work, MESS_STR(39), MC_NAME_LEN);
                    }
                    if (pSave_info->Pl_id == 0x10)
                    {
                        Memcpy(Mess_work, MESS_STR(41), MC_NAME_LEN);
                    }
#ifdef LOCALE_JA_JP
                    else
                    {
                        Mess_work[3] += (UCHAR)pSave_info->Dummy16;
                    }
#else
                    else
                    {
                        // reuses pMes as a pointer instead of indexing Mess_work directly
                        pMes = Mess_work;
                        pMes += Mc_slot_ofs[pSave_info->Pl_id];
                        *pMes += (UCHAR)pSave_info->Dummy16;
                    }
#endif
                    Col = 1;
                }
                if (pSave_info->Pl_id == 12)
                {
                    Memcpy(Mess_work, MESS_STR(35), MC_NAME_LEN);
                    Col = 3;
                }
                if (pSave_info->Pl_id == 13)
                {
                    Memcpy(Mess_work, MESS_STR(36), MC_NAME_LEN);
                    Col = 0;
                }
                pMes = Mess_work;
                Disp_ofs = 0;
                while (*pMes != 0xFE)
                {
                    pMes++;
                    Disp_ofs++;
                }
                // append the save count and area name; this part is printed one list-name width
                // right of the character name
                Memcpy(&Mess_work[Disp_ofs], MESS_STR(42), 4);
                Mess_work[Disp_ofs + 1] += pSave_info->Save_cnt / 10;
                Mess_work[Disp_ofs + 2] += pSave_info->Save_cnt % 10;
#ifdef LOCALE_TEX_PAL
                // one byte per 8 px character, plus the 2 bytes that end the string
                Memcpy(&Mess_work[Disp_ofs + 4], MESS_STR(43 + pSave_info->Save_area),
                       (SHORT)Mess_width(43 + pSave_info->Save_area) / 8 + 2);
#else
                Memcpy(&Mess_work[Disp_ofs + 4], MESS_STR(43 + pSave_info->Save_area), 0x18);
#endif
                if ((Rno == SAVE_DEMO) && (i == Cursor))
                {
                    End_flg = 0;
                    if (p->Input_wait == 1)
                    {
                        End_flg = (Mess_work[p->Cursor_x + 1] == 0xFE);
                    }
                    if (p->Cursor_x >= 0)
                    {
                        if ((Mess_work[p->Cursor_x] >= 0xEE && Mess_work[p->Cursor_x] <= 0xEF) || (Mess_work[p->Cursor_x] == 0xF0))
                        {
                            p->Cursor_x = p->Cursor_x + 1;
                        }
                        if (Cursor_x_old != p->Cursor_x)
                        {
                            if (Mess_work[p->Cursor_x] != 0)
                            {
                                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x22, SE_2D), NULL);
                            }
                            else
                            {
                                Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x24, SE_2D), NULL);
                                p->Input_wait = 10;
                            }
                        }
                        Mess_work[p->Cursor_x + 1] = 0xFE;
                    }
                    else
                    {
                        Mess_work[0] = 0xFE;
                    }
                    if (Disp_ofs <= p->Cursor_x)
                    {
                        Mess_print(MC_LIST_INFO_X, (p->Scrl_cnt + 0x38) + i * 0x14, &Mess_work[Disp_ofs], MC_PROP_ATTR | MOJI_PRI(2));
                    }
                    if (End_flg)
                    {
                        p->Cursor_x = -2;
                    }
                }
                else
                {
                    Mess_print(MC_LIST_INFO_X, (p->Scrl_cnt + 0x38) + i * 0x14, &Mess_work[Disp_ofs], MC_PROP_ATTR | MOJI_PRI(2));
                }
                Mess_work[Disp_ofs] = 0xFE;
                Mess_work[Disp_ofs + 1] = 0;
            }
            else
            {
                if (p->Total_size == 0x1E000)
                {
                    Col = 3;
                }
#ifdef LOCALE_TEX_PAL
                Memcpy(Mess_work, MESS_STR(CMOJI_17), (SHORT)Mess_width(CMOJI_17) / 8);
                Mess_work[(SHORT)Mess_width(CMOJI_17) / 8] = 0xFE;
                Mess_work[(SHORT)Mess_width(CMOJI_17) / 8 + 1] = 0;
#else
                Memcpy(Mess_work, MESS_STR(CMOJI_17), 0xF);
#endif
            }
            Mess_print(MC_LIST_NAME_X, (p->Scrl_cnt + 0x38) + i * 0x14, Mess_work, MOJI_COL(Col) | (MC_PROP_ATTR | MOJI_PRI(2)));
        }
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_02, MC_PROP_MODE), 0x14, MESS_STR(CMOJI_02), MC_PROP_ATTR | MOJI_PRI(2));
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x14, MESS_STR(CMOJI_03), MC_PROP_ATTR | MOJI_PRI(2));
        }
        if ((Rno != ERR_MESS2) && (Rno != OVERWRITE) && (Rno != SAVE_DEMO))
        {
            Cursor_disp(MC_CURSOR_X, Cursor * 0x14 + 0x38);
        }
        if ((Rno == ERR_MESS2) && ((Err_code == EMESS_2) || (Err_code == EMESS_3) || (Err_code == EMESS_7) || (Err_code == EMESS_8)))
        {
            ((PRINT14_VA)Print14)(MC_MARK_X, p->Cursor_old * 0x14 + 0x38, PRINT_DARK_GREY, MOJI_PRI(0), (UCHAR*)"&", 0);
        }
        Kido_flg = 1;
        if (Rno != SAVE_DEMO)
        {
            if (p->Scrl_cnt != 0)
            {
                if (Main.pDb->Draw.ofs[1] == 0xF0)
                {
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][1]);
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][1]);
                }
                else
                {
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][0]);
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][0]);
                }
            }
            Mess_work[0] = 0xFE;
            Mess_work[1] = 0xFE;
            p->Scrl_disp++;
            if (p->Scrl_disp > 0x1F)
            {
                p->Scrl_disp = 0;
            }
            if ((p->Scrl_disp < 0x10) || (p->Scrl_cnt != 0))
            {
                if (p->Scrl_ofs != 0)
                {
                    Mess_work[0] = MC_ARROW_UP;
                    Mess_print(MC_ARROW_X, 0x24, Mess_work, MOJI_PRI(2));
                }
                if (p->Scrl_ofs < 10)
                {
                    Mess_work[0] = 11;
                    Mess_print(MC_ARROW_X, 0x9C, Mess_work, MOJI_PRI(2));
                }
            }
        }
        break;
    case FORMAT_CHECK:
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_02, MC_PROP_MODE), 0x14, MESS_STR(CMOJI_02), MC_PROP_ATTR | MOJI_PRI(2));
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x14, MESS_STR(CMOJI_03), MC_PROP_ATTR | MOJI_PRI(2));
        }
        Mess_print((SHORT)Mess_center_x(CMOJI_11, MC_PROP_MODE), 0x40, MESS_STR(CMOJI_11), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
#ifdef LOCALE_TEX_PAL
        Pair_x = MC_PAIR_X(CMOJI_13, CMOJI_12);
        Mess_print(Pair_x, 0x60, MESS_STR(CMOJI_12), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print(Pair_x, 0x78, MESS_STR(CMOJI_13), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp(Pair_x - 0x10, Cursor * 0x18 + 0x60);
#else
        Mess_print(MC_FORMAT_X, 0x60, MESS_STR(CMOJI_12), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print(MC_FORMAT_X, 0x78, MESS_STR(CMOJI_13), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp(MC_FORMAT_X - 0x10, Cursor * 0x18 + 0x60);
#endif
        Card_blink_head(Mode);
        break;
    case USE_CARD:
#ifdef LOCALE_TEX_PAL
        Pair_x = MC_PAIR_X(CMOJI_15, CMOJI_14);
        Mess_print(Pair_x, 0x60, MESS_STR(CMOJI_14), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print(Pair_x, 0x78, MESS_STR(CMOJI_15), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp(Pair_x - 0x10, Cursor * 0x18 + 0x60);
#else
        Mess_print((SHORT)Mess_center_x(CMOJI_15, MC_PROP_MODE), 0x60, MESS_STR(CMOJI_14), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print((SHORT)Mess_center_x(CMOJI_15, MC_PROP_MODE), 0x78, MESS_STR(CMOJI_15), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp((SHORT)Mess_center_x(CMOJI_15, MC_PROP_MODE) - 0x10, Cursor * 0x18 + 0x60);
#endif
        break;
    case ERR_MESS:
        if (Err_code != EMESS_4)
        {
            if (pMwork->Port == 0)
            {
                Mess_print((SHORT)Mess_center_x(CMOJI_02, MC_PROP_MODE), 0x14, MESS_STR(CMOJI_02), MC_PROP_ATTR | MOJI_PRI(2));
            }
            else
            {
                Mess_print((SHORT)Mess_center_x(CMOJI_03, MC_PROP_MODE), 0x14, MESS_STR(CMOJI_03), MC_PROP_ATTR | MOJI_PRI(2));
            }
        }
        Card_blink_head(Mode);
        Mess_print((SHORT)Mess_center_x(Err_code + 0x14, MC_PROP_MODE), 0x60, MESS_STR(Err_code + 20), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
        break;
    case EXIT_CHECK:
#ifdef LOCALE_TEX_PAL
        // both lines share the X of the wider message: Italian, French and Spanish split the sentence over
        // messages 18 and 19, German keeps message 18 empty (nothing drawn on the upper line) and puts the whole
        // sentence in message 19; the retail Italian, German, French and Spanish overlays run the same code here
        Pair_x = MC_PAIR_X(18, 19);
        Mess_print(Pair_x, 0x40, MESS_STR(18), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
        Mess_print(Pair_x, 0x54, MESS_STR(19), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
        Pair_x = MC_PAIR_X(CMOJI_10, CMOJI_09);
        Mess_print(Pair_x, 0x74, MESS_STR(CMOJI_09), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print(Pair_x, 0x8C, MESS_STR(CMOJI_10), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp(Pair_x - 0x10, Cursor * 0x18 + 0x74);
#else
        Mess_print((SHORT)Mess_center_x(0x12, MC_PROP_MODE), 0x40, MESS_STR(18), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
        Mess_print((SHORT)Mess_center_x(MC_EXIT_CENTRE_MESS, MC_PROP_MODE), 0x54, MESS_STR(19), MC_PROP_ATTR | MOJI_COL(PRINT_GREEN) | MOJI_PRI(2));
        Mess_print((SHORT)Mess_center_x(CMOJI_10, MC_PROP_MODE), 0x74, MESS_STR(CMOJI_09), MC_PROP_ATTR | MOJI_PRI(2));
        Mess_print((SHORT)Mess_center_x(CMOJI_10, MC_PROP_MODE), 0x8C, MESS_STR(CMOJI_10), MC_PROP_ATTR | MOJI_PRI(2));
        Cursor_disp((SHORT)Mess_center_x(CMOJI_10, MC_PROP_MODE) - 0x10, Cursor * 0x18 + 0x74);
#endif
        break;
    }
    if (Kido_flg)
    {
        p->Bg_kido += 3;
        if (p->Bg_kido > 0x1E)
        {
            p->Bg_kido = 0x1E;
        }
    }
    else
    {
        p->Bg_kido = 0;
    }
    if (Win_flg != 0)
    {
        p->Win_kido += 3;
        if (p->Win_kido > 0x1E)
        {
            p->Win_kido = 0x1E;
        }
    }
    else
    {
        p->Win_kido = 0;
    }
    Cursor_x_old = p->Cursor_x;
    Fade_adjust(1, p->Win_kido << 7, RGB(0, 0, 0), &p->Win_rect[0]);
    Fade_adjust(2, p->Win_kido << 7, RGB(0, 0, 0), &p->Win_rect[1]);
    Fade_adjust(3, p->Bg_kido << 7, RGB(0, 0, 0), &p->Bg_rect);
}

VOID Cursor_disp(ULONG X, ULONG Y)
{
    if (pMwork->Cdisp == 0)
    {
#ifdef LOCALE_TEX_PAL
        // the cursor of the 8x14 TEX_PAL font is drawn 4 pixels right of X
        ((PRINT14_VA)Print14)(X + 4, Y, PRINT_GREY, MOJI_PRI(0), (UCHAR*)"&", 0);
#else
        ((PRINT14_VA)Print14)(X, Y, PRINT_GREY, MOJI_PRI(0), (UCHAR*)"&", 0);
#endif
    }
}

VOID Search_f_num(UCHAR* F_num)
{
    UINT i;     // file index
    UINT Slot;  // save slot number parsed from the file name digits

    for (i = 0; i < 15; i++)
    {
        F_num[i] = 0xF;
    }
    for (i = 0; i < 15; i++)
    {
        if (pMwork->File_info.num <= i)
        {
            return;
        }
        Slot = (pMwork->File_info.title[i][12] - 48) * 10 + pMwork->File_info.title[i][13] - 48;
        F_num[Slot] = (UCHAR)i;
    }
}

INT Check_card(UCHAR* F_num)
{
    UINT i;        // save slot index
    UINT Status;   // Card_check result used on the failure path
    MWORK* p;      // local alias for the memory card work block pMwork

    p = pMwork;
    if (p->Ident_sel != 0)
    {
        Card_search(p->Port, &p->File_info, MC_FIND_DS);
    }
    else
    {
        Card_search(p->Port, &p->File_info, MC_FIND_BIO2);
    }
    Search_f_num(F_num);

    if (p->File_info.num != 0)
    {
        for (i = 0; i < 15; i++)
        {
            if (F_num[i] != 0xF)
            {
                if (Card_read(&p->Card.Game_play_time, p->File_info.title[F_num[i]], 0x80, 0x200) != 0)
                {
                    goto Failed;
                }
                Memcpy(&p->Save_info[i], &p->Card.Game_play_time, 0x80);
            }
        }
        return 0;
    }

Failed:
    Status = Card_check(p->Port);
    if (Status != 0)
    {
        if (Status == 3)
        {
            return 3;
        }
        return Card_format_check(p->Port);
    }
    return 0;
}

VOID Card_blink_head(ULONG Mode)
{
    MWORK* pMw;    // local alias for the memory card work block pMwork
    SCHAR Phase;   // new pulse value; the step reverses at 0 and 0x0F

    pMw = pMwork;
    Phase = pMw->Mark_pulse + pMw->Mark_step;
    pMw->Mark_pulse = Phase;
    if (Phase == 0x0F || Phase == 0)
    {
        pMw->Mark_step *= -1;
    }
    if (pMw->Ident_sel != 0)
    {
        Mess_print(0x16, ((INT)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &card_mes_data[card_mes_ofs[67]], MC_PROP_ATTR | 0x40000 | MOJI_PRI(2));
    }
    else
    {
        Mess_print(0x16, ((INT)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &card_mes_data[card_mes_ofs[66]], MC_PROP_ATTR | 0x40000 | MOJI_PRI(2));
    }
}

BOOL Card_poll(INT Port)
{
    MWORK* pMw;  // local alias for the memory card work block pMwork

    pMw = pMwork;
    if (_card_info(Port << 4) != 0)
    {
        pMw->Card_poll_req = 1;
        return pMw->Card_ready != 0;
    }
    return 0;
}

UINT Wslot_check(VOID)
{
    UCHAR Slot0;  // bit 0 of the slot 1 Card_check result
    UINT Slot1;   // slot 2 Card_check result, bit 0 is merged into bit 1 of the return value

#ifdef LOCALE_JA_JP
    Mess_print((SHORT)Mess_center_x(CMOJI_07, MC_PROP_MODE), 0xC0, MESS_STR(CMOJI_07), MOJI_PRI(2));
#else
    Mess_print((SHORT)MC_LINES_X(CMOJI_07), 0xB2, MESS_STR(CMOJI_07), MC_PROP_ATTR | MOJI_PRI(2));
    Mess_print((SHORT)MC_LINES_X(CMOJI_07), 0xC0, MESS_STR(75), MC_PROP_ATTR | MOJI_PRI(2));
#endif
    Task_sleep(2);
    Slot0 = Card_check(0) & 1;
    Slot1 = Card_check(1);
    return Slot0 | ((Slot1 & 1) << 1);
}

#ifdef LOCALE_JA_JP
// Memory card save title: 0x24 bytes of Shift-JIS text (game name, file number, character, save
// count), then the 0x13-byte save area name, 18 text bytes and a NUL
#else
// Memory card save title: 0x26 bytes of Shift-JIS text (game name, file number, character, save
// count), then the 0x1B-byte save area name. The area names hold 26 text bytes, so with its NUL the
// string is 65 bytes: Card_write's strcpy into the 64-byte _CARD.title puts the NUL in reserve[0]
#endif
#define MC_HDR_NAME_OFS MC_TITLE_LEN

VOID Card_mess_make(VOID* Mess, ULONG Save_data, CHAR Cursor)
{
    tagGLOBAL* pG;  // local alias for the global state G

    (VOID)Save_data;
    pG = &G;
    Cursor++;

    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        if ((pG->SaveData.Pl_id & 1) != 0)
        {
            Memcpy(Mess, MC_TITLE_EX_CLAIRE, MC_TITLE_LEN);
        }
        else
        {
            Memcpy(Mess, MC_TITLE_EX_LEON, MC_TITLE_LEN);
        }
        if (pG->SaveData.Pl_id == 0x0B)
        {
            Memcpy(Mess, MC_TITLE_EX_CHRIS, MC_TITLE_LEN);
        }
        if (pG->SaveData.Pl_id == 0x0E)
        {
            Memcpy(Mess, MC_TITLE_EX_ADA, MC_TITLE_LEN);
        }
        if (pG->SaveData.Pl_id == 0x10)
        {
            Memcpy(Mess, MC_TITLE_EX_UNKNOWN, MC_TITLE_LEN);
        }
        else
        {
            ((UCHAR*)Mess)[MC_TITLE_LEVEL_OFS] = ((UCHAR*)Mess)[MC_TITLE_LEVEL_OFS] + (CHAR)pG->SaveData.Sce_timer;
        }
    }
    else
    {
        if (G.SaveData.Pl_id != 0xC && G.SaveData.Pl_id != 0xD)
        {
            if ((G.SaveData.Status_bak & STAT_SCENARIO_B) != 0)
            {
                if ((G.SaveData.Pl_id & 1) != 0)
                {
                    Memcpy(Mess, MC_TITLE_CLAIRE_B, MC_TITLE_LEN);
                }
                else
                {
                    Memcpy(Mess, MC_TITLE_LEON_B, MC_TITLE_LEN);
                }
            }
            else if ((G.SaveData.Pl_id & 1) != 0)
            {
                Memcpy(Mess, MC_TITLE_CLAIRE_A, MC_TITLE_LEN);
            }
            else
            {
                Memcpy(Mess, MC_TITLE_LEON_A, MC_TITLE_LEN);
            }
        }
        else if (G.SaveData.Pl_id == 0xC)
        {
            Memcpy(Mess, MC_TITLE_HUNK, MC_TITLE_LEN);
        }
        else
        {
            Memcpy(Mess, MC_TITLE_TOFU, MC_TITLE_LEN);
        }
    }
    if ((UCHAR)Cursor >= 10)
    {
        ((UCHAR*)Mess)[0x0B] = ((UCHAR*)Mess)[0x0B] + (UCHAR)Cursor / 10;
    }
    else
    {
        Memcpy((UCHAR*)Mess + 10, "\x81\x40", 2);
    }
    if ((pG->SaveData.Status_bak & STAT_EASY_MODE) != 0)
    {
        Memcpy((UCHAR*)Mess + MC_TITLE_MODE_OFS, "\x82\x64", 2);
    }
    if ((pG->SaveData.Status_bak & STAT_ARRANGE_SAVED) != 0)
    {
        Memcpy((UCHAR*)Mess + MC_TITLE_MODE_OFS, "\x82\x71", 2);
    }
    if ((pG->SaveData.Status_bak & STAT_QUAKE_RASTA) != 0)
    {
        Memcpy((UCHAR*)Mess + MC_TITLE_MODE_OFS, "\x82\x74", 2);
    }
    if ((pG->SaveData.Status_bak & STAT_EX_SAVE) != 0)
    {
        Memcpy((UCHAR*)Mess + MC_TITLE_MODE_OFS, "\x82\x61", 2);
    }
    ((UCHAR*)Mess)[0x0D] = ((UCHAR*)Mess)[0x0D] + (UCHAR)Cursor % 10;
    ((UCHAR*)Mess)[MC_TITLE_SAVE10_OFS] = ((UCHAR*)Mess)[MC_TITLE_SAVE10_OFS] + (CHAR)(pG->SaveData.Save_cnt / 10);
    ((UCHAR*)Mess)[MC_TITLE_SAVE1_OFS] = ((UCHAR*)Mess)[MC_TITLE_SAVE1_OFS] + (CHAR)(pG->SaveData.Save_cnt % 10);
    Memcpy((UCHAR*)Mess + MC_HDR_NAME_OFS, Save_area[pG->SaveData.Save_area], MC_AREA_LEN);
}

VOID Save_push(VOID)
{
    INT Now;            // current VSync frame count
    ULONG* pSys_flg;    // local alias for G.System_flg
    tagGLOBAL* pG;      // local alias for the global state G

    pG = &G;
    G.SaveData.Pl_id = G.Player.Id;
    G.SaveData.Pl_pos_x = (SHORT)G.Player.Pos_x;
    G.SaveData.Pl_pos_y = (SHORT)G.Player.Pos_y;
    G.SaveData.Pl_pos_z = (SHORT)G.Player.Pos_z;
    G.SaveData.Dummy0 = G.Player.Cdir_y;

    if ((G.System_flg & SYS_ENDING) != 0)
    {
        G.SaveData.Game_play_time = 0;
    }
    else
    {
        Now = VSync(-1);
        pG->SaveData.Game_play_time += Now - G.Game_time_offset;
        G.Game_time_offset = VSync(-1);
    }

    pSys_flg = &G.System_flg;
    pG->SaveData.Equip_id = St.Equip_item_id;
    pG->SaveData.Equip_no = St.Equip_item_no;

    if ((*pSys_flg & SYS_EX_BATTLE) != 0)
    {
        G.Status_flg |= STAT_EX_SAVE;
        pG->SaveData.Dummy16 = pG->SaveData.Sce_timer;
        Memcpy(pG->SaveData.ExData3 + 8, pG->ExData + 4, 0x3C);
    }
    if ((*pSys_flg & SYS_EASY_MODE) != 0)
    {
        G.Status_flg |= STAT_EASY_MODE;
    }
    if ((*pSys_flg & SYS_ARRANGE) != 0)
    {
        G.Status_flg |= STAT_ARRANGE_SAVED;
    }
    if ((*pSys_flg & SYS_ALT_DATA_SET) != 0)
    {
        G.Status_flg |= STAT_QUAKE_RASTA;
    }

    pG->SaveData.Status_bak = pG->Status_flg;
    pG->SaveData.Pl_life = pG->Player.Life;
    pG->SaveData.Pl_poison_down = pG->Player.Poison_down;
    pG->SaveData.Pl_poison_timer = pG->Player.Poison_timer;
    pG->SaveData.Vol_Se = Volume_Se;
    pG->SaveData.Vol_Bgm = Volume_Bgm;
    pG->SaveData.Stereo = pG->Sound_mode;
    pG->SaveData.Key_idx = Main.Key_idx;
}

VOID Load_pop(VOID)
{
    G.Status_flg = G.SaveData.Status_bak;
    if ((G.SaveData.Status_bak & STAT_EASY_MODE) != 0)
    {
        G.System_flg |= SYS_EASY_MODE;
    }
    if ((G.SaveData.Status_bak & STAT_ARRANGE_SAVED) != 0)
    {
        G.System_flg |= SYS_ARRANGE;
    }
    if ((G.SaveData.Status_bak & STAT_QUAKE_RASTA) != 0)
    {
        G.System_flg |= SYS_ALT_DATA_SET;
    }

    G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
    Snd_sys_stereo(G.SaveData.Stereo);
    St.Equip_item_id = G.SaveData.Equip_id;
    St.Equip_item_no = G.SaveData.Equip_no;
    G.Player.Life = G.SaveData.Pl_life;
    G.Player.Poison_down = G.SaveData.Pl_poison_down;
    G.Player.Poison_timer = G.SaveData.Pl_poison_timer;
    Volume_Se = G.SaveData.Vol_Se;
    Volume_Bgm = G.SaveData.Vol_Bgm;
    G.Sound_mode = G.SaveData.Stereo;
    Main.Key_idx = G.SaveData.Key_idx;
}

VOID Clear_event(VOID)
{
    TestEvent(Ev0);
    TestEvent(Ev1);
    TestEvent(Ev2);
    TestEvent(Ev3);
}

VOID Clear_event2(VOID)
{
    TestEvent(Ev10);
    TestEvent(Ev11);
    TestEvent(Ev13);
}

ULONG Card_write(VOID* Head, CHAR Port, CHAR* Name, CHAR* Title, UINT Cap)
{
    UCHAR Verify[512];  // read-back buffer for the write check
    CHAR Fname[32];     // full card file path: device name plus file name
    INT Fd;             // open file descriptor
    INT Try;            // open/write retry counter
    UINT Wrote;         // bytes written by write()
    UINT Attempt;       // whole write-and-verify attempt counter
    LONG Got;           // bytes read back by the verify read
    UINT Blocks;        // whole 8 KB card blocks in Cap

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);

    Blocks = Cap >> 13;
    if ((Cap & 0x1FFF) != 0)
    {
        ((_CARD*)Head)->blockEntry = Blocks + 1;
    }
    else
    {
        ((_CARD*)Head)->blockEntry = Blocks;
    }
    Fname[2] += Port;
    strcpy(Fname + 5, Name);
    strcpy(((_CARD*)Head)->title, Title);

    Fd = open(Fname, ((UINT)((_CARD*)Head)->blockEntry << 16) | 0x200);
    close(Fd);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        for (Try = 3; (Fd = open(Fname, 2)) == -1; )
        {
            if (--Try == 0)
            {
                return 1;
            }
        }
        for (Try = 3; (Wrote = write(Fd, Head, Cap)) != Cap; )
        {
            if (--Try == 0)
            {
                return 2;
            }
        }
        close(Fd);

        Fd = open(Fname, 1);
        if (Fd == -1)
        {
            return 2;
        }
        Got = read(Fd, Verify, 0x200);
        close(Fd);

        if (Got == 0x200)
        {
            return 0;
        }
    }
    return 2;
}

ULONG Card_read(VOID* Head, CHAR* Name, size_t Cap, off_t Offset)
{
    CHAR Fname[32];  // full card file path: device name plus file name
    INT Fd;          // open file descriptor
    UINT Attempt;    // retry counter

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);
    Fname[2] += pMwork->Port;
    strcpy(Fname + 5, Name);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        Fd = open(Fname, 1);
        if (Fd != -1 && lseek(Fd, Offset, 0) != -1 && read(Fd, Head, Cap) == Cap)
        {
            close(Fd);
            return 0;
        }
    }
    return 2;
}

VOID Card_search(CHAR Port, CFILE_INFO* Buff, CHAR* Pattern)
{
    struct DIRENTRY Dir;  // directory entry returned by firstfile/nextfile
    CHAR Fname[32];       // card device path plus the search pattern
    UINT i;               // file entry index

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);
    strcpy(Fname + 5, Pattern);
    Fname[2] += Port;

    Buff->num = 0;
    Buff->total_size = 0;
    if (firstfile(Fname, &Dir) == &Dir)
    {
        do
        {
            strcpy((CHAR*)Buff->title[Buff->num], (CHAR*)Dir.name);
            Buff->size[Buff->num] = Dir.size;
            Buff->total_size += Dir.size;
            Buff->num++;
        } while (nextfile(&Dir) == &Dir);
    }

    for (i = 0; i < 15; i++)
    {
        if (i < Buff->num)
        {
            Buff->title[i][20] = 0;
        }
        else
        {
            Buff->title[i][0] = 0;
        }
    }
}

UINT Card_check(INT Port)
{
    INT Tries;      // remaining polls
    UINT Status;    // card event code from the latest poll
    UINT Last;      // event code of the previous poll, 0xFF before the first

    Tries = 8;
    Last = 0xFF;
    Clear_event();
    do
    {
        if (_card_info(Port << 4) != 0)
        {
            Status = Get_card_event();
            if (Status == 3)
            {
                return 3;
            }
            if ((Status & 1) == 0 && Status == Last)
            {
                break;
            }
            Last = Status;
        }
    } while (--Tries != 0);

    if (Status == 2)
    {
        Card_clear(Port);
        Status = 0;
    }
    return Status;
}

INT Card_format_check(INT Port)
{
    INT Tries;  // remaining polls
    INT Event;  // card event code from the latest poll

    // Event is left unassigned until the first card event sets it.
    Tries = 3;
    Clear_event();
    do
    {
        if (_card_load(Port << 4) != 0)
        {
            Event = Get_card_event();
            if (Event == 0)
            {
                return 0;
            }
        }
    } while (--Tries != 0);
    return Event;
}

UINT Card_format(INT Port)
{
    UCHAR Key[6];  // card device name with the port digit patched in

    memcpy(Key, Mc_fname_tmpl, 6);
    Key[2] += Port;
    return format((CHAR*)Key) ^ 1;
}

ULONG Get_card_event(VOID)
{
    INT Tries;  // remaining event polls before giving up with 3

    Tries = 249999;
    do
    {
        if (TestEvent(Ev0) != 0)
        {
            return 0;
        }
        if (TestEvent(Ev1) != 0)
        {
            return 1;
        }
        if (TestEvent(Ev2) != 0)
        {
            return 2;
        }
    } while (TestEvent(Ev3) == 0 && --Tries != 0);
    return 3;
}

ULONG Get_card_event2(VOID)
{
    INT Tries;  // remaining event polls before giving up with 3

    for (Tries = 249999; Tries != 0; Tries--)
    {
        if (TestEvent(Ev10) != 0)
        {
            return 0;
        }
        if (TestEvent(Ev11) != 0)
        {
            return 1;
        }
        if (TestEvent(Ev13) != 0)
        {
            return 2;
        }
    }
    return 3;
}

INT Card_clear(INT Port)
{
    INT Tries;  // remaining clear attempts
    INT Event;  // card event code, starts as 2 (failure)

    Tries = 10;
    Event = 2;
    Clear_event2();
    do
    {
        if (_card_clear(Port << 4) != 0)
        {
            Event = Get_card_event2();
            if (Event == 0)
            {
                break;
            }
        }
    } while (--Tries != 0);
    return Event;
}

// Card device path template "bu00:" (6 bytes with the NUL; byte 2 is bumped by the port number),
// followed by 2 alignment pad bytes whose values are spelled out per build.
#ifdef LOCALE_JA_JP
#ifdef DISC2
const UCHAR Mc_fname_tmpl[8] =
{
    0x62,   // 0 //
    0x75,   // 1 //
    0x30,   // 2 //
    0x30,   // 3 //
    0x3A,   // 4 //
    0x00,   // 5 //
    0x73,   // 6 //
    0x07    // 7 //
};
#else
const UCHAR Mc_fname_tmpl[8] =
{
    0x62,   // 0 //
    0x75,   // 1 //
    0x30,   // 2 //
    0x30,   // 3 //
    0x3A,   // 4 //
    0x00,   // 5 //
    0x98,   // 6 //
    0x97    // 7 //
};
#endif
#elif defined(DISC2)
const UCHAR Mc_fname_tmpl[8] =
{
    0x62,   // 0 //
    0x75,   // 1 //
    0x30,   // 2 //
    0x30,   // 3 //
    0x3A,   // 4 //
    0x00,   // 5 //
    0x00,   // 6 //
    0x00    // 7 //
};
#else
const UCHAR Mc_fname_tmpl[8] =
{
    0x62,   // 0 //
    0x75,   // 1 //
    0x30,   // 2 //
    0x30,   // 3 //
    0x3A,   // 4 //
    0x00,   // 5 //
    0x00,   // 6 //
    0xE0    // 7 //
};
#endif
