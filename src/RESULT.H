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
#define RESULT_NAME_X           96      // name string x
#define RESULT_NAME_DY          0       // name string y offset from the label line
#define RESULT_NEW_REC_Y        176     // score page: y of the new record string (RESULT_STR_NEW_RECORD)
#else
#define RESULT_NAME_X           32
#define RESULT_NAME_DY          16
#define RESULT_NEW_REC_Y        180
#endif

#define RESULT_MOJI_USE         0x01    // RESULT_MOJI.Flg: slot in use
#define RESULT_MOJI_F1          0x02    // semi-transparent draw (from Mode bit 0)
#define RESULT_MOJI_FADE_IN     0x04    // colour rises 8 per channel a frame to 0x80 (4 with FAST)
#define RESULT_MOJI_FADE_OUT    0x08    // colour falls 0x10 per channel a frame (0x0C with FAST); slot freed near zero
#define RESULT_MOJI_FAST        0x10    // pulse: fade out turns into fade in below 0x40 and back at full, no freeing
#define RESULT_MOJI_HOLD        0x80    // a fade in reached full; never read

#define RESULT_MODE_SOLID       0x00    // Result_moji_set Mode bits 0-7: drawn solid at once
#define RESULT_MODE_SEMI        0x01    // semi-transparent
#define RESULT_MODE_FADE_IN     0x02    // fade in from colour 0
#define RESULT_MODE_FADE_OUT    0x04    // fade out; ignored with FADE_IN
#define RESULT_MODE_PULSE       0x08    // fade in and out repeatedly; ignored with FADE_IN or FADE_OUT
#define ResultMode(ot, bits)    (((ot) << 8) | (bits))    // Result_moji_set Mode: OT layer offset and RESULT_MODE_* bits

#define RESULT_STR_LEON         12      // Result_moji_set Str_no: character names, RESULT_STR_LEON + Chara_no
#define RESULT_STR_CLAIRE       13      // CLAIRE
#define RESULT_STR_ADA          14      // ADA
#define RESULT_STR_CHRIS        15      // CHRIS
#define RESULT_STR_LV1          17      // LV1, followed by LV2 and LV3
#define RESULT_STR_RESULT       20      // page heading
#define RESULT_STR_NEW_RECORD   21      // NEW RECORD
#define RESULT_STR_DIVIDER      22      // divider above a total
#define RESULT_STR_NEXT_LEVEL   23      // TRY TO NEXT LEVEL!!
#define RESULT_STR_BEST_PLAY    24      // BEST PLAY
#define RESULT_STR_NOW_PLAY     25      // NOW PLAY
#define RESULT_STR_GREAT        26      // YOU ARE GREAT!!

#define RESULT_ST_INIT          0       // RESULT_CTL.State, index into Result_state_tbl: Result_init
#define RESULT_ST_FADE_WAIT     1       // Result_fade_wait
#define RESULT_ST_MAIN          2       // Result_main
#define RESULT_ST_EXIT          3       // Result_exit
#define RESULT_ST_END           4       // Result_task leaves its loop

#define RESULT_SEL_CHECK        0       // RESULT_CTL.Sel, index into Result_sel_tbl: Result_sel_rtn picks the page
#define RESULT_SEL_RANK         1       // rank page
#define RESULT_SEL_SCORE        2       // score page
#define RESULT_SEL_BGM_END      3       // Result_bgm_end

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
    UCHAR State;    // RESULT_ST_*
    UCHAR Sel;      // RESULT_SEL_*
    UCHAR Pad[4];   // unused, only keeps the struct size
} RESULT_CTL;

/*
    RESULT.BIN overlay entry (Ld_task_tbl): suspends the main task, runs the
    Result_state_tbl handler and draws the text every frame until State
    reaches RESULT_ST_END, then signals the main task and exits
 */
VOID Result_task(VOID);

/*
    RESULT_ST_INIT: clears the text slots, loads the result screen and glyph TIMs,
    starts the fade in and moves to RESULT_ST_FADE_WAIT
 */
VOID Result_init(VOID);

/*
    RESULT_ST_FADE_WAIT: moves to RESULT_ST_MAIN once the fade in has finished
 */
VOID Result_fade_wait(VOID);

/*
    RESULT_ST_MAIN: runs the Result_sel_tbl handler selected by Result_ctl.Sel
 */
VOID Result_main(VOID);

/*
    RESULT_SEL_CHECK: selects the score page (RESULT_SEL_SCORE) if EX_BATTLE.Result_on is set, else
    the rank page (RESULT_SEL_RANK)
 */
VOID Result_sel_rtn(VOID);

/*
    RESULT_SEL_RANK: once the rank timeline has finished, START, SQUARE, X or
    CIRCLE fades out and moves to RESULT_ST_EXIT
 */
VOID Result_rank_main(VOID);

/*
    RESULT_SEL_SCORE: once the score timeline has finished, START, SQUARE, X
    or CIRCLE starts the BGM and screen fades and selects RESULT_SEL_BGM_END with
    Result_ctl.Timer at 90
 */
VOID Result_score_main(VOID);

/*
    RESULT_SEL_BGM_END: counts Result_ctl.Timer down, clearing the text slots and setting
    BG_MODE_CLEAR once the fade has finished. when the timer runs out, resets
    pFree_work, sets both BGM numbers to 0xFF and sequence 0 to volume 100,
    calls Snd_bgm_main and moves to RESULT_ST_EXIT
 */
VOID Result_bgm_end(VOID);

/*
    RESULT_ST_EXIT: once the fade has finished, with EX_BATTLE.Result_on set reloads
    G.SaveData from the init table, fills its save fields from the result data
    and runs the MEM_CARD overlay task with SYS_ENDING set; otherwise clears the
    text slots. then moves to RESULT_ST_END
 */
VOID Result_exit(VOID);

/*
    adds a text entry in the first free slot of 0-30; when all are in use,
    overwrites slot 31

    X         screen x
    Y         screen y
    Str_no    string index into Result_str_ofs
    Mode      ResultMode(OT layer offset, RESULT_MODE_*). bits 16-23 go to Dummy; bit 7 set
              ignores the RESULT_MODE_* bits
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
