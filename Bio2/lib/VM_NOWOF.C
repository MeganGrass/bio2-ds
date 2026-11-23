/* vm_nowof.c - LIBSND member VM_NOWOF (no PSY-Q archive member matches as a whole).
 *   sub_80083638   key off a noise voice (clears the voice's pitch/state and
 *                  switches the SPU noise voices off); called by _SsVmKeyOff for
 *                  a voice whose vag index is 0xFF.  Not part of any PSY-Q member;
 *                  the name is a placeholder.
 *   _SsVmKeyOffNow like the 4.1/4.2 VM_NOWOF member except for the 0x36 voice
 *                  stride (27*2, subu where 0x34 is addu).
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
#include "libsnd_private.h"

extern void SpuSetNoiseVoice(long on_off, unsigned long voice_bit);

void sub_80083638(char voice)
{
    _svm_voice[voice].unk04 = 0;
    _svm_voice[voice].unk1b = 0;
    SpuSetNoiseVoice(0, 0xFFFFFF);
}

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
