/* vm_aloc1.c - retail LIBSND member VM_ALOC1 (PsyQ 4.0 object FILE record:
 * C:\PSX\SRC\SND\VM\VM_ALOC1.C).  No archive holds the retail revision: the
 * 4.0 member differs only in the voice-record stride (0x34 -> retail 0x36,
 * see struct SpuVoice in libsnd_private.h).  Built like the library
 * (-O2 -G0 -funsigned-char).  Shape follows the byte-matched sotn-decomp
 * SpuVmAlloc (gcc 2.7.2 lane); field names follow psyz. */
#include "libsnd_private.h"

extern void SpuSetNoiseVoice(long on_off, unsigned long voice_bit);

/* @0x80081774: pick a free voice, else the oldest voice of the lowest
 * priority; returns the voice number (_SsVmMaxVoice when none). */
char _SsVmAlloc(void)
{
    unsigned char count;
    unsigned short age;
    unsigned short envx;
    unsigned char i;
    unsigned char channel;
    unsigned char victim;
    unsigned short prior;

    channel = 99;
    envx = -1;
    count = 0;
    age = 0;
    prior = _svm_cur.tone_prior;
    victim = 99;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        if (_svm_voice[i].unk1b == 0 && _svm_voice[i].unk6 == 0)
        {
            channel = i;
            break;
        }
        if (_svm_voice[i].unk18 < prior)
        {
            prior = _svm_voice[i].unk18;
            victim = i;
            envx = _svm_voice[i].unk6;
            age = _svm_voice[i].unk2;
            count = 1;
        }
        else if (_svm_voice[i].unk18 == prior)
        {
            count++;
            if (_svm_voice[i].unk6 < envx)
            {
                age = _svm_voice[i].unk2;
                envx = _svm_voice[i].unk6;
                victim = i;
            }
            else if (_svm_voice[i].unk6 == envx)
            {
                if (age < _svm_voice[i].unk2)
                {
                    age = _svm_voice[i].unk2;
                    victim = i;
                }
            }
        }
    }
    if (channel == 99)
    {
        if (count == 0)
        {
            channel = _SsVmMaxVoice;
        }
        else
        {
            channel = victim;
        }
    }
    if (channel < _SsVmMaxVoice)
    {
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            _svm_voice[i].unk2++;
        }
        _svm_voice[channel].unk2 = 0;
        _svm_voice[channel].unk18 = _svm_cur.tone_prior;
        if (_svm_voice[channel].unk1b == 2)
        {
            SpuSetNoiseVoice(0, 0xFFFFFF);
        }
    }
    _svm_voice[channel].auto_pan = 0;
    return channel;
}
