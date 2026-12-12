/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\RESULT.H
 */

#ifndef RESULT_H
#define RESULT_H

#include "TYPES.H"

// record name string placement: the Japanese build draws it beside the label, the English build below it
#ifdef LOCALE_JA_JP
#define RESULT_NAME_X           0x60    // name string x
#define RESULT_NAME_DY          0       // name string y offset from the label line
#define RESULT_NEW_REC_Y        0xB0    // score page: y of the new record string (string 0x15)
#else
#define RESULT_NAME_X           0x20
#define RESULT_NAME_DY          0x10
#define RESULT_NEW_REC_Y        0xB4
#endif

#define RESULT_MOJI_USE         0x01    // RESULT_MOJI.Flg: slot in use
#define RESULT_MOJI_F1          0x02    // semi-transparent draw (from Mode bit 0)
#define RESULT_MOJI_FADE_IN     0x04    // colour rises 8 per channel a frame to 0x80 (4 with FAST)
#define RESULT_MOJI_FADE_OUT    0x08    // colour falls 0x10 per channel a frame (0x0C with FAST); slot freed near zero
#define RESULT_MOJI_FAST        0x10    // pulse: fade out turns into fade in below 0x40 and back at full, no freeing
#define RESULT_MOJI_HOLD        0x80    // a fade in reached full; never read

typedef struct RESULT_MOJI
{
    UCHAR Flg;          // +0x00 RESULT_MOJI_*
    UCHAR Ot_no;        // +0x01 OT layer offset (Mode bits 8-15)
    UCHAR Dummy;        // +0x02 Mode bits 16-23, never read
    UCHAR Str_no;       // +0x03 string index into Result_str_ofs
    SHORT X;            // +0x04 screen x
    SHORT Y;            // +0x06 screen y
    LONG Rgb;           // +0x08 tint, bytes 0-2 = R,G,B (0x80 full); compared as signed
} RESULT_MOJI;

typedef struct
{
    SHORT Timer;    // frame timer of the current page
    UCHAR State;    // index into Result_state_tbl
    UCHAR Sel;      // index into Result_sel_tbl
    UCHAR Pad[4];   // unused, only keeps the struct size
} RESULT_CTL;

/*
    RESULT.BIN overlay entry (Ld_task_tbl): suspends the main task, runs the
    Result_state_tbl handler and draws the text every frame until State
    reaches 4, then signals the main task and exits
 */
VOID Result_task(VOID);

/*
    state 0: clears the text slots, loads the result screen and glyph TIMs,
    starts the fade in and moves to state 1
 */
VOID Result_init(VOID);

/*
    state 1: moves to state 2 once the fade in has finished
 */
VOID Result_fade_wait(VOID);

/*
    state 2: runs the Result_sel_tbl handler selected by Result_ctl.Sel
 */
VOID Result_main(VOID);

/*
    Sel 0: selects the score page (Sel 2) if EX_BATTLE.Result_on is set, else
    the rank page (Sel 1)
 */
VOID Result_sel_rtn(VOID);

/*
    Sel 1, rank page: once the rank timeline has finished, START, SQUARE, X or
    CIRCLE fades out and moves to state 3
 */
VOID Result_rank_main(VOID);

/*
    Sel 2, score page: once the score timeline has finished, START, SQUARE, X
    or CIRCLE starts the BGM and screen fades and selects Sel 3 with
    Result_ctl.Timer at 90
 */
VOID Result_score_main(VOID);

/*
    Sel 3: counts Result_ctl.Timer down, clearing the text slots and setting
    BG_MODE_CLEAR once the fade has finished. when the timer runs out, resets
    pFree_work, sets both BGM numbers to 0xFF and sequence 0 to volume 100,
    calls Snd_bgm_main and moves to state 3
 */
VOID Result_bgm_end(VOID);

/*
    state 3: once the fade has finished, with EX_BATTLE.Result_on set reloads
    G.SaveData from the init table, fills its save fields from the result data
    and runs the MEM_CARD overlay task with SYS_ENDING set; otherwise clears the
    text slots. then moves to state 4
 */
VOID Result_exit(VOID);

/*
    adds a text entry in the first free slot of 0-30; when all are in use,
    overwrites slot 31

    X         screen x
    Y         screen y
    Str_no    string index into Result_str_ofs
    Mode      bits 8-15 OT layer offset, bits 16-23 Dummy. unless bit 7 is set:
              bit 0 semi-transparent; then the first set of bit 1 (fade in from
              colour 0), bit 2 (fade out), bit 3 (fade in from colour 0, FAST)
 */
VOID Result_moji_set(LONG X, LONG Y, UCHAR Str_no, ULONG Mode);

/*
    steps the colour fade of every used entry of slots 0-30 (slot 31 is never
    drawn), emits one POLY_FT4 per glyph into Result_prim[G.Cbuf_id] and adds
    it to the OT at G.pOt1 + Ot_no
 */
VOID Result_moji_draw(VOID);

/*
    rank page timeline: title at frame 0, record labels and names at 30,
    times at 60

    returns   1 once Result_ctl.Timer is above 90, else advances it and returns 0
 */
ULONG Result_rank_timeline(VOID);

/*
    adds the label of each record block 0..Open_level and, for stored records,
    the name string under it (beside it in the Japanese build), fading in
 */
VOID Result_rank_name_set(VOID);

/*
    adds, for each record block 0..Open_level, its three times, a divider and
    their total, fading in
 */
VOID Result_rank_time_set(VOID);

/*
    score page timeline: shows the stored record for Level beside the run just
    finished, line by line, then the totals. at frame 180 adds string 0x1A when
    Level is 3, else, if Open_level is below Level, string 0x17 and raises
    Open_level; then, if the run total is lower or no record exists, adds
    string 0x15 and stores the run as the record

    returns   1 once Result_ctl.Timer is above 200, else advances it and returns 0
 */
ULONG Result_score_timeline(VOID);

/*
    writes Time as hh:mm:ss digit glyphs into time string Slot. strings 3, 7
    and 11 use the large digits and keep their colons; the others also get the
    small colon glyph (except at 100 hours or more). 100 hours or more shows
    99:59:59; zero shows a placeholder glyph in every digit

    Time      duration in 60 Hz frames
    Slot      time string index into Result_str_ofs
    returns   Slot
 */
ULONG Result_time_moji_set(ULONG Time, ULONG Slot);

/*
    reads INIT_TBL.DAT and copies its record 5 (the initial save data) into
    G.SaveData
 */
VOID Result_inittbl_load(VOID);

#endif      // RESULT_H
