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
#define RESULT_MOJI_FADE_OUT    0x08    // colour ramps down, entry freed at zero
#define RESULT_MOJI_FAST        0x10    // fade step is faster (x3 for fade-out)
#define RESULT_MOJI_HOLD        0x80    // fully lit, colour held

/*
    one text entry of the overlay, 12 bytes. Mode bits passed to
    Result_moji_set(): bit 0 -> RESULT_MOJI_F1, bit 1 -> FADE_IN with colour
    0, bit 2 -> FADE_OUT, bit 3 -> FADE_IN|FAST with colour 0, bits 8-15 ->
    OT layer, bit 7 -> static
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
    UCHAR Rank;         // +0x00 stored from Result_ex.Mode
    UCHAR Dummy;        // +0x01
    SHORT Recorded;     // +0x02 1 once a run has been stored
    ULONG Time[3];      // +0x04 three 60 Hz frame counters
};

// Result data kept in G.ExData[64] (ExData is a plain byte array in GLOBAL).
struct tagRESULT_EX
{
    UCHAR Valid;        // ExData[0] nonzero: result data pending
    UCHAR Variant;      // ExData[1] layout 0-2
    UCHAR Cur_rec;      // ExData[2] 1-based index of current record
    UCHAR Mode;         // ExData[3] 0-3, shown as text 0x0C-0x0F
    RESULT_REC Rec[3];  // ExData[4]
    ULONG Run[3];       // ExData[52] current run times
};

extern USHORT Result_str_ofs[28];      // offset into Result_str_buf, one per string
extern UCHAR Result_str_buf[164];      // 0xFF-terminated glyph strings
extern USHORT Result_row_y[3];         // Y of row 0 by Variant
extern USHORT Result_row_y2[3];        // Y of row 1 by Variant
extern USHORT Result_time_ofs[12];     // X offsets [Variant * 4 + col]
extern UCHAR Result_glyph[66][4];      // {u, v, w, h} per glyph
extern VOID* Result_state_tbl[4];      // state handlers (Result_ctl.State)
extern VOID* Result_sel_tbl[4];        // selector handlers (Result_ctl.Sel)

/*
    Result_prim (2 x 128 POLY_FT4), Result_ctl (4 bytes: Timer, State and Sel)
    and Result_moji (32 x 12 bytes) are uninitialised statics of RESULT.C,
    laid out in this order in .bss
 */


// Result_state_tbl[0] = Result_init, Result_sel_tbl[0] = Result_sel_rtn.

/*
    task entry point; dispatches through Result_state_tbl each frame, draws
    the overlay text, then sleeps until State reaches 4
 */
extern VOID Result_task(VOID);

/*
    loads the result screen TIM and glyph TIM, maps the glyph texture,
    starts the fade in, and advances to the fade-wait state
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
    selects the score page (Sel 1) or the rank page (Sel 2) depending on
    whether Result_ex.Valid is set
 */
extern VOID Result_sel_rtn(VOID);

/*
    rank page: once the rank timeline has finished, a confirm press (pad
    mask 0x8E0) fades out and moves to state 3
 */
extern VOID Result_rank_main(VOID);

/*
    score page: after the score timeline finishes, a confirm press (pad
    mask 0x8E0) starts the result BGM fade and fades the screen, then
    waits 0x5A frames (Result_ctl.Timer) in selection 3
 */
extern VOID Result_score_main(VOID);

/*
    waits for the fade, clears the Result_moji slots, then counts
    Result_ctl.Timer down; when the timer runs out the BGM sequencer is
    reset to its defaults (main and sub bank 0xFF, full volume) and the
    state moves to 3
 */
extern VOID Result_bgm_end(VOID);

/*
    waits for the fade, then either stores the current run into the
    ranking table and plays the ending or just clears the overlay text,
    and advances to state 4
 */
extern VOID Result_exit(VOID);

/*
    claims the first free entry (or the one-past-end slot when the table
    is full, as the original does) and fills it from X, Y, string and
    mode
 */
extern VOID Result_moji_set(LONG X, LONG Y, UCHAR Str_no, ULONG Mode);

/*
    ramps each active entry's colour, then emits one POLY_FT4 per glyph
    into Result_prim[G.Cbuf_id] and adds it to the OT at G.pOt1 + Ot_no
 */
extern VOID Result_moji_draw(VOID);

/*
    drives the rank page by Result_ctl.Timer; returns 1 once the timer
    passes 0x5A
 */
extern ULONG Result_rank_timeline(VOID);

/*
    fills in the rank/name text rows for the ranking page
 */
extern VOID Result_rank_name_set(VOID);

/*
    fills in the time text rows for the ranking page
 */
extern VOID Result_rank_time_set(VOID);

/*
    drives the score page by Result_ctl.Timer; returns 1 once the timer
    passes 0xC8
 */
extern ULONG Result_score_timeline(VOID);

/*
    writes an "HH:MM:SS" glyph string (60 Hz frame count input) into
    string Slot and returns Slot; slots 3, 7 and 11 use the alternate
    glyph set
 */
extern ULONG Result_time_moji_set(ULONG Time, ULONG Slot);

/*
    reads the SaveData init table file and copies the template into
    G.SaveData
 */
extern VOID Result_inittbl_load(VOID);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // RESULT_H
