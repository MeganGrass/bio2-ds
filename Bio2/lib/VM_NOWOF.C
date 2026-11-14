/* vm_nowof.c - retail LIBSND member VM_NOWOF (no archive member matches as a whole).
 *   sub_80083638   @0x80083638  retail-only: key off a noise voice (clears the
 *                               voice's pitch/state and switches the SPU noise
 *                               voices off); called by _SsVmKeyOff for a voice
 *                               whose vag index is 0xFF.  No name recovered (no
 *                               SYM, no sibling symbol); role [INFERRED].
 *   _SsVmKeyOffNow @0x80083690  NEAR 4.1/4.2 VM_NOWOF (2 diffs: the 0x36 voice
 *                               stride is 27*2, retail subu where 0x34 is addu).
 * Library flags (psyz libsnd): -O2 -G0 -funsigned-char, no debug records.
 * Source shape follows the byte-matched psyz libsnd/vm_nowof.c. */
#include "libsnd_private.h"

extern void SpuSetNoiseVoice(long on_off, unsigned long voice_bit);

/* DS 0x80083638 */
void sub_80083638(char voice)
{
    _svm_voice[voice].unk04 = 0;
    _svm_voice[voice].unk1b = 0;
    SpuSetNoiseVoice(0, 0xFFFFFF);
}

/* @0x80083690 */
void _SsVmKeyOffNow(int mode)
{
    int bitsUpper;
    int bitsLower;
    unsigned short voice;

    voice = _svm_cur.voice;
    if (voice < 16)
    {
        bitsLower = 1 << voice;
        bitsUpper = 0;
    }
    else
    {
        bitsLower = 0;
        bitsUpper = 1 << (voice - 16);
    }
    _svm_voice[voice].unk1b = 0;
    _svm_voice[voice].unk04 = 0;
    _svm_voice[voice].unk0 = 0;
    _svm_okof1 |= bitsLower;
    _svm_okof2 |= bitsUpper;
    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
}
