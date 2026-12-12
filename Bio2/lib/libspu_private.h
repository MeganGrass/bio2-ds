/* libspu_private.h - private declarations for the project's LIBSPU member
 * (S_SAV). */
#ifndef LIBSPU_PRIVATE_H
#define LIBSPU_PRIVATE_H

union SpuUnion
{
    volatile unsigned short raw[0x100]; // SPU register block (0x1F801C00), 16-bit registers
};

#define SPUR_RAW(idx) (_spu_RXX->raw[idx])            // read SPU register idx
#define SPUW_RAW(idx, val) _spu_RXX->raw[idx] = (val) // write val to SPU register idx

extern union SpuUnion* _spu_RXX;
extern long _spu_env;

extern unsigned short _spu_RQ[10];
extern volatile long _spu_RQmask;

#define SPUR_RQ(idx) (((volatile unsigned short *)(_spu_RQ - 0xC4))[idx]) // request-queue entry for SPU register idx (0xC4..)

/*
    set (on_off 1), clear (0) or assign (8) the voice bits voice_bit in the 24-bit mask held in
    the register pair lo_reg/hi_reg, directly in the SPU registers or, when _spu_env & 1, in the
    request queue (marking the register dirty in _spu_RQmask).  any other on_off writes nothing.
    the store order lo, hi, mask is required (volatile keeps the scheduler from reordering them)

    on_off      1 = set, 0 = clear, 8 = assign
    voice_bit   24-bit voice mask
    lo_reg      register index of the low half
    hi_reg      register index of the high half
    returns     the resulting 24-bit mask
 */
unsigned long _SpuSetAnyVoice(long on_off, unsigned long voice_bit, int lo_reg, int hi_reg);

#endif
