/* vm_nowof.c - LIBSND member VM_NOWOF: sub_80083638 (stop a noise voice) and _SsVmKeyOffNow (queue the key off of
 * _svm_cur.voice).
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

/*
    stop a noise voice: clear its pitch field and state and switch the noise generator off

    voice      voice number
 */
void sub_80083638(char voice)
{
    _svm_voice[voice].unk04 = 0;
    _svm_voice[voice].unk1b = 0;
    SpuSetNoiseVoice(0, 0xFFFFFF);
}

/*
    queue the key off of _svm_cur.voice for the next _SsVmFlush and cancel its pending key on

    mode       not used
 */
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
