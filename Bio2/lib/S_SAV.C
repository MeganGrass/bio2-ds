/* s_sav.c - LIBSPU member S_SAV: _SpuSetAnyVoice.
 * Library flags: -O2 -G0 -funsigned-char.
 * Code shape:
 *   - The "previous value" read at the top is two complete if/else arms. cse runs before the arms merge, so each
 *     case recomputes the shifted hi_reg/lo_reg indices and cross-jumping merges the identical tails; a shared
 *     pointer variable would make cse reuse the indices and change the code.
 *   - The request queue is accessed through a volatile pointer and _spu_RQmask is volatile (libspu_private.h).
 *     That keeps the lo, hi, mask store order; with plain objects the scheduler sinks the hi update behind the
 *     mask update. */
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
