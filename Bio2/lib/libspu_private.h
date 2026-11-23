/* libspu_private.h - private declarations shared by the LIBSPU member
 * reconstructions (S_SAV).  Names follow PsyQ 4.0 libspu. */
#ifndef LIBSPU_PRIVATE_H
#define LIBSPU_PRIVATE_H

/* SPU register block 0x1F801C00 (MMIO: volatile), union SpuUnion */
union SpuUnion
{
    volatile unsigned short raw[0x100];
};

#define SPUR_RAW(idx) (_spu_RXX->raw[idx])
#define SPUW_RAW(idx, val) _spu_RXX->raw[idx] = (val)

extern union SpuUnion* _spu_RXX;
extern long _spu_env;

/* Register request queue (RAM shadow of the SPU registers 0xC4.., 2 bytes each) and its dirty mask.  The queue is
 * addressed through a volatile pointer biased by -0xC4 (so it is indexed by the register number, like the SPU block
 * itself), and the mask is volatile: the three stores must stay in the order lo, hi, mask in every case of
 * _SpuSetAnyVoice, and with plain accesses cc1psx's scheduler moves the mask update ahead of the hi store. */
extern unsigned short _spu_RQ[10]; /* register 0xC4 */
extern volatile long _spu_RQmask;

#define SPUR_RQ(idx) (((volatile unsigned short *)(_spu_RQ - 0xC4))[idx])

#endif
