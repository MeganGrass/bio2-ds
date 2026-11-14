/* libspu_private.h - private declarations shared by the retail LIBSPU member
 * reconstructions (S_SAV).  Names follow the byte-matched psyz libspu (PsyQ 4.0).
 * ADD declarations, never rewrite this file whole. */
#ifndef RETAIL_LIBSPU_PRIVATE_H
#define RETAIL_LIBSPU_PRIVATE_H

/* SPU register block 0x1F801C00 (MMIO: volatile), as psyz union SpuUnion */
union SpuUnion
{
    volatile unsigned short raw[0x100];
};

#define SPUR_RAW(idx) (_spu_RXX->raw[idx])
#define SPUW_RAW(idx, val) _spu_RXX->raw[idx] = (val)

extern union SpuUnion* _spu_RXX; /* DS 0x800AB21C */
extern long _spu_env;   /* DS 0x800AB6E4 */

/* Register request queue (RAM shadow of the SPU registers 0xC4.., 2 bytes each) and its dirty mask.  The queue is
 * addressed through a volatile pointer biased by -0xC4 (so it is indexed by the register number, like the SPU block
 * itself), and the mask is volatile: DS keeps the order lo, hi, mask of the three stores in every case of
 * _SpuSetAnyVoice, and with plain accesses cc1psx's scheduler moves the mask update ahead of the hi store. */
extern unsigned short _spu_RQ[10]; /* DS 0x800D5B88 (register 0xC4) */
extern volatile long _spu_RQmask; /* DS 0x800AB2B0 */

#define SPUR_RQ(idx) (((volatile unsigned short *)(_spu_RQ - 0xC4))[idx])

#endif
