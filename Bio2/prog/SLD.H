/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SLD.H
 */

#ifndef SLD_H
#define SLD_H
#include "DEF\TYPES.H"

/*
    SLD decompressor. Unpacks compressed data into the buffer given to
    Desld_init (Bg_draw passes BG_TIM_BUF for a background's TIM data).
    Input is read from a 0x400-byte scratchpad window that the caller
    refills via memcpy16; output goes to main RAM.

    Desld_proc returns 0 when it needs the next 0x400-byte chunk, and 0xFFFF
    on the 0xFF end-of-stream marker.
*/

// decompressor state carried between calls to Desld_proc.
struct DesldState
{
    UCHAR* dst;            // output cursor in main RAM (set by Desld_init)
    ULONG reserved04;      // not accessed by the decompressor
    UCHAR* src;            // input cursor in scratchpad; reused as the saved match source during DESLD_ST_MATCH_LEN
    ULONG reserved0c;      // cleared only by pre_desld (ASM.S), which has no caller; never read
    ULONG state;           // resume state (see DESLD_ST_*)
    ULONG pending;         // parked control byte (SHORT_TAIL) or remaining literal count (LIT_TAIL)
    UCHAR* end;            // end of the current input chunk
    ULONG copy_base;       // copy-routine base; Desld_init stores it, Desld_proc loads it into s3
    ULONG saved_regs[8];   // Desld_proc saves s0..s7 here; s0..s6 are restored on return, s7 is not
};

// resume states stored in DesldState.state; selects where Desld_proc resumes decoding on the next call
#define DESLD_ST_START       0x00    // read the next control byte at src
#define DESLD_ST_SHORT_TAIL  0x04    // chunk ended before a back-reference's offset byte
#define DESLD_ST_LIT_TAIL    0x08    // resume mid-literal-run
#define DESLD_ST_MATCH_LEN   0x0C    // chunk ended before a back-reference's extra length byte
#define DESLD_ST_LONG_LEN    0x10    // chunk ended before a literal run's extra length byte

extern DESLD_STATE Desld_st;   // decompressor state

/*
    starts a new decompression into pBuf; input starts 6 bytes into the
    first scratchpad window, past the stream header
*/
VOID Desld_init(ULONG* pBuf);

/*
    decodes the input chunk now in the scratchpad window; called from
    Bg_draw. returns 0 when the next chunk is needed, 0xFFFF at the end of
    the stream
*/
INT Desld_proc(VOID);

/*
    executes break 0x406 and returns; no caller found
*/
VOID setexmask(VOID);

/*
    copies from source to dest in 16-byte blocks: size is rounded up to a
    multiple of 16 and at least one block is copied
*/
VOID memcpy16(ULONG* dest, ULONG* source, INT size);

#endif // SLD_H
