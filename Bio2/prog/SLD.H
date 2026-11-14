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
    SLD decompressor. Unpacks compressed TIM data into Bg_tim_buf. Input is
    read 0x400 bytes at a time from a scratchpad window refilled by the
    caller via memcpy16; output goes to main RAM.

    Desld_proc returns 0 when it needs the next 0x400-byte chunk, and 0xFFFF
    on the 0xFF end-of-stream marker.
*/

// decompressor state carried between calls to Desld_proc.
struct DesldState
{
    UCHAR* dst;            // output cursor in main RAM (set by Desld_init)
    ULONG reserved04;      // unused
    UCHAR* src;            // input cursor in scratchpad; reused as the saved match source during DESLD_ST_MATCH_LEN
    ULONG reserved0c;      // written during setup; never read back
    ULONG state;           // resume state (see DESLD_ST_*)
    ULONG pending;         // parked control byte (SHORT_TAIL) or remaining literal count (LIT_TAIL)
    UCHAR* end;            // end of the current input chunk
    ULONG copy_base;       // copy-routine base; Desld_init stores it, Desld_proc loads it into s3
    ULONG saved_regs[8];   // saved s0..s7 (asm register save only)
};

// resume states stored in DesldState.state; selects where Desld_proc resumes decoding on the next call
#define DESLD_ST_START       0x00    // start of a fresh chunk
#define DESLD_ST_SHORT_TAIL  0x04    // resume after a short literal/match tail
#define DESLD_ST_LIT_TAIL    0x08    // resume mid-literal-run
#define DESLD_ST_MATCH_LEN   0x0C    // resume while reading a match length
#define DESLD_ST_LONG_LEN    0x10    // resume while reading a long length

extern DESLD_STATE Desld_st;   // decompressor state

/*
    starts a new decompression into pBuf.
*/
VOID Desld_init(ULONG* pBuf);

/* decodes the next chunk of decompressed data; called from Bg_draw. Returns
   0 when the next input chunk is needed, 0xFFFF on end-of-stream. */
INT Desld_proc(VOID);

/*
    sets the CPU exception mask.
*/
VOID setexmask(VOID);

/*
    copies size bytes between dest and source, 16 bytes at a time.
*/
VOID memcpy16(ULONG* dest, ULONG* source, INT size);

#endif // SLD_H
