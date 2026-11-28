/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\RESULT.H
 */

#ifndef RESULT_H
#define RESULT_H
#include "DEF\TYPES.H"
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

// Result overlay: post-game result / ranking screen

#define RESULT_MOJI_USE         0x01    // entry in use
#define RESULT_MOJI_F1          0x02    // set from mode bit 0; draw uses it as semi-trans
#define RESULT_MOJI_FADE_IN     0x04    // colour ramps up towards 0x80
#define RESULT_MOJI_FADE_OUT    0x08    // colour ramps down 0x10 a frame, entry freed near zero (see FAST)
#define RESULT_MOJI_FAST        0x10    // pulse: steps are 4 up and 0x0C down, turning back at full and below
                                        // 0x40 instead of stopping or freeing
#define RESULT_MOJI_HOLD        0x80    // set when a fade-in reaches full; never read

/*
    one text entry of the overlay, 12 bytes. Mode bits passed to
    Result_moji_set(): bits 8-15 -> OT layer, bits 16-23 -> Dummy. unless
    bit 7 is set: bit 0 -> RESULT_MOJI_F1; then the first set of bit 1 ->
    FADE_IN from colour 0, bit 2 -> FADE_OUT, bit 3 -> FADE_IN|FAST from
    colour 0
 */
struct tagRESULT_MOJI
{
    UCHAR Flg;          // +0x00 RESULT_MOJI_* bits
    UCHAR Ot_no;        // +0x01 OT layer offset (mode >> 8)
    UCHAR Dummy;        // +0x02 mode >> 16, never read by draw
    UCHAR Str_no;       // +0x03 string index into Result_str_ofs
    SHORT X;            // +0x04
    SHORT Y;            // +0x06
    LONG Rgb;           // +0x08 R,G,B in bytes 0-2 (0x80 = full); signed, compared with plain "<"/">"
};

// One ranking record, 16 bytes, at Result_ex.Rec[n] (G.ExData + 4 + 16*n).
struct tagRESULT_REC
{
    UCHAR Rank;         // +0x00 Result_ex.Mode of the stored run, shown as string Rank + 0x0C
    UCHAR Dummy;        // +0x01 zeroed by the halfword store that sets Rank
    SHORT Recorded;     // +0x02 1 once a run has been stored
    ULONG Time[3];      // +0x04 three 60 Hz frame counters
};

// Result data kept in G.ExData[64] (ExData is a plain byte array in GLOBAL).
struct tagRESULT_EX
{
    UCHAR Valid;        // ExData[0] nonzero: result data pending
    UCHAR Variant;      // ExData[1] 0-2, highest record block shown on the rank page; picks its layout
    UCHAR Cur_rec;      // ExData[2] 1-based index of current record
    UCHAR Mode;         // ExData[3] 0-3, shown as string 0x0C-0x0F (a name)
    RESULT_REC Rec[3];  // ExData[4]
    ULONG Run[3];       // ExData[52] current run times
};

extern USHORT Result_str_ofs[28];      // offset into Result_str_buf, one per string
extern UCHAR Result_str_buf[164];      // 0xFF-terminated glyph strings
extern USHORT Result_row_y[3];         // Y of record block 0 by Variant
extern USHORT Result_row_y2[3];        // Y of record block 1 by Variant
extern USHORT Result_time_ofs[12];     // rank page row Y offsets within a block [Variant * 4 + row]
extern UCHAR Result_glyph[66][4];      // {u, v, w, h} per glyph
extern VOID* Result_state_tbl[4];      // state handlers (Result_ctl.State)
extern VOID* Result_sel_tbl[4];        // selector handlers (Result_ctl.Sel)

/*
    Result_prim (2 x 128 POLY_FT4), Result_ctl (8 bytes: Timer, State, Sel and
    4 bytes of filler) and Result_moji (32 x 12 bytes) are uninitialised statics of RESULT.C,
    laid out in this order in .bss
 */

// Result_state_tbl[0] = Result_init, Result_sel_tbl[0] = Result_sel_rtn.

/*
    task entry point; suspends task 0, then each frame runs the
    Result_state_tbl handler and draws the text until State reaches 4, signals
    task 0 and exits
 */
extern VOID Result_task(VOID);

/*
    clears the text slots, loads the result screen TIM and glyph TIM, maps the
    glyph texture, starts the fade in, and advances to the fade-wait state
 */
extern VOID Result_init(VOID);

/*
    waits for the fade-in to finish, then advances to the main state
 */
extern VOID Result_fade_wait(VOID);

/*
    dispatches through Result_sel_tbl by Result_ctl.Sel
 */
extern VOID Result_main(VOID);

/*
    selects the score page (Sel 2) if Result_ex.Valid is set, else the rank
    page (Sel 1)
 */
extern VOID Result_sel_rtn(VOID);

/*
    rank page: once the rank timeline has finished, a trigger of START,
    SQUARE, X or CIRCLE fades out and moves to state 3
 */
extern VOID Result_rank_main(VOID);

/*
    score page: once the score timeline has finished, a trigger of START,
    SQUARE, X or CIRCLE starts the BGM and screen fades and selects
    Result_bgm_end with Result_ctl.Timer at 90
 */
extern VOID Result_score_main(VOID);

/*
    counts Result_ctl.Timer down every call, clearing the text slots and
    setting Bg mode 2 once the fade has finished. when the timer runs out,
    resets pFree_work, sets both BGM numbers to 0xFF and sequence 0 to volume
    100, calls Snd_bgm_main and moves to state 3
 */
extern VOID Result_bgm_end(VOID);

/*
    once the fade has finished: if Result_ex.Valid is set, reloads
    G.SaveData from the init table, sets its save fields from the result
    data and runs the MEM_CARD overlay task with SYS_ENDING set; otherwise
    clears the text slots. then moves to state 4
 */
extern VOID Result_exit(VOID);

/*
    fills a text slot from X, Y, string number and Mode: the first free one
    of slots 0-30, or slot 31 (not tested) when all of those are in use
 */
extern VOID Result_moji_set(LONG X, LONG Y, UCHAR Str_no, ULONG Mode);

/*
    for each used entry of slots 0-30 (slot 31 is never drawn): steps its
    colour fade, then emits one POLY_FT4 per glyph into
    Result_prim[G.Cbuf_id] and adds it to the OT at G.pOt1 + Ot_no
 */
extern VOID Result_moji_draw(VOID);

/*
    rank page timeline: title at frame 0, record labels and names at 30,
    times at 60. returns 1 once Result_ctl.Timer is above 90, else advances
    it and returns 0
 */
extern ULONG Result_rank_timeline(VOID);

/*
    adds the label of each record block 0..Variant and, for stored records,
    the name string under it, fading in
 */
extern VOID Result_rank_name_set(VOID);

/*
    adds, for each record block 0..Variant, its three times, a divider and
    their total, fading in
 */
extern VOID Result_rank_time_set(VOID);

/*
    score page timeline: shows the stored record for Cur_rec beside the run
    just finished, line by line, then the totals (the run total is added with
    mode 0x10A, so its bit 3 pulse is ignored in favour of bit 1). at frame
    180 it adds string 0x1A when Cur_rec is 3, else, if Variant is below
    Cur_rec, adds string 0x17 and raises Variant; then, if the run's total is
    lower or no record exists, adds string 0x15 and stores the run as the
    record. returns 1 once Result_ctl.Timer is above 200, else advances it
    and returns 0
 */
extern ULONG Result_score_timeline(VOID);

/*
    writes Time (60 Hz frames) as hours, minutes and seconds digits into
    time string Slot and returns Slot. strings 3, 7 and 11 use the larger
    digit glyphs and their colons are not rewritten; the other strings get
    the smaller colon glyph written too, except in the 100-hour case. 100
    hours or more shows 99:59:59 digits; zero shows a placeholder glyph in
    each digit
 */
extern ULONG Result_time_moji_set(ULONG Time, ULONG Slot);

/*
    reads INIT_TBL.DAT and copies its 0x798-byte initial save data into
    G.SaveData
 */
extern VOID Result_inittbl_load(VOID);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // RESULT_H
