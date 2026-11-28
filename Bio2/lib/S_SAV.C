/* s_sav.c - LIBSPU member S_SAV: _SpuSetAnyVoice, which sets (1), clears (0) or assigns (8)
 * bits of a 24-bit per-voice SPU register pair.  Built like the library (-O2 -G 0 -funsigned-char).
 *
 * Why the source has this odd shape (with cc1psx 2.7.2.SN32.3.7):
 *   - The "previous value" read at the top is written as two complete if/else arms.  cse runs before the
 *     arms are merged, so the shifted indices of hi_reg/lo_reg are NOT available in the cases below and each
 *     case recomputes them.  Cross-jumping after reload then merges the identical tails of the two
 *     arms into the shared lhu/andi/sll code (base pointer in a0).  A shared pointer variable instead makes
 *     cse reuse the shifted indices in every case, which gives different code.
 *   - The request queue is accessed through a volatile pointer and _spu_RQmask is volatile
 *     (libspu_private.h).  That keeps the lo, hi, mask store order of the request-queue arms; with
 *     plain objects the scheduler sinks the hi update behind the mask update.
 */
#include "libspu_private.h"

unsigned long _SpuSetAnyVoice(long on_off, unsigned long voice_bit, int lo_reg, int hi_reg)
{
    unsigned long ret;

    if (_spu_env & 1)
    {
        ret = ((SPUR_RQ(hi_reg) & 0xFF) << 16) | SPUR_RQ(lo_reg);
    }
    else
    {
        ret = ((SPUR_RAW(hi_reg) & 0xFF) << 16) | SPUR_RAW(lo_reg);
    }

    switch (on_off)
    {
    case 1:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) |= voice_bit;
            SPUR_RQ(hi_reg) |= (voice_bit >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, SPUR_RAW(lo_reg) | voice_bit);
            SPUW_RAW(hi_reg, SPUR_RAW(hi_reg) | ((voice_bit >> 16) & 0xFF));
        }
        ret |= voice_bit & 0xFFFFFF;
        break;
    case 0:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) &= ~voice_bit;
            SPUR_RQ(hi_reg) &= ~((voice_bit >> 16) & 0xFF);
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, SPUR_RAW(lo_reg) & ~voice_bit);
            SPUW_RAW(hi_reg, SPUR_RAW(hi_reg) & ~((voice_bit >> 16) & 0xFF));
        }
        ret &= ~(voice_bit & 0xFFFFFF);
        break;
    case 8:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) = voice_bit;
            SPUR_RQ(hi_reg) = (voice_bit >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, voice_bit);
            SPUW_RAW(hi_reg, (voice_bit >> 16) & 0xFF);
        }
        ret = voice_bit & 0xFFFFFF;
        break;
    }
    return ret & 0xFFFFFF;
}
