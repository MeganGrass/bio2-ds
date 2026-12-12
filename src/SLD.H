/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SLD.H
 */

#ifndef SLD_H
#define SLD_H

#include "TYPES.H"

#define DESLD_ST_START       0x00    // DesldState.state: read the next control byte at src
#define DESLD_ST_SHORT_TAIL  0x04    // chunk ended before a back-reference's offset byte
#define DESLD_ST_LIT_TAIL    0x08    // resume mid-literal-run
#define DESLD_ST_MATCH_LEN   0x0C    // chunk ended before a back-reference's extra length byte
#define DESLD_ST_LONG_LEN    0x10    // chunk ended before a literal run's extra length byte

typedef struct DesldState
{
    UCHAR* dst;            // output cursor in main RAM
    ULONG reserved04;      // not used
    UCHAR* src;            // input cursor in scratchpad; holds the match source during DESLD_ST_MATCH_LEN
    ULONG reserved0c;      // not used
    ULONG state;           // DESLD_ST_*
    ULONG pending;         // parked control byte (SHORT_TAIL) or remaining literal count (LIT_TAIL)
    UCHAR* end;            // end of the current input chunk
    ULONG copy_base;       // base address of the unrolled byte-copy routine, loaded into s3
    ULONG saved_regs[8];   // s0..s7 saved by Desld_proc; s7 is not restored
} DesldState, DESLD_STATE;

/*
    start a decompression stream; the input is read from a 0x400-byte scratchpad
    window that the caller refills with memcpy16 before each Desld_proc call

    pBuf      output buffer in main RAM; the first 6 bytes of the first window
              (the stream header) are skipped
 */
VOID Desld_init(ULONG* pBuf);

/*
    decode the chunk now in the scratchpad window

    returns   0 when the next 0x400-byte chunk is needed, 0xFFFF at the 0xFF
              end-of-stream marker
 */
INT Desld_proc(VOID);

/*
    execute break 0x406; not called
 */
VOID setexmask(VOID);

/*
    copy size bytes in 16-byte blocks; size is rounded up to a multiple of 16
    and at least one block is copied

    dest      destination
    source    source
    size      byte count
 */
VOID memcpy16(ULONG* dest, ULONG* source, INT size);

#endif      // SLD_H
