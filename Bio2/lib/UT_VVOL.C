/* ut_vvol.c - LIBSND member UT_VVOL (no PSY-Q archive member matches whole).
 * SsUtGetDetVVol is byte-identical to the 4.1-4.5 UT_VVOL member,
 * SsUtSetDetVVol / SsUtSetVVol to the 3.5 VMANAGER bodies (plain *0x81 scale,
 * no squaring), SsUtGetVVol to the 4.6/4.7 UT_VVOL3 body except the epilogue.
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
#include "libsnd_private.h"

short SsUtGetDetVVol(short voice, short* voll, short* volr)
{
    if (voice >= 0 && voice < NUM_VOICES)
    {
        SpuGetVoiceVolume(voice, voll, volr);
        return 0;
    }
    return -1;
}

short SsUtSetDetVVol(short voice, short voll, short volr)
{
    if (voice >= 0 && voice < NUM_VOICES)
    {
        _svm_sreg_buf[voice * 8 + 1] = volr;
        _svm_sreg_buf[voice * 8] = voll;
        _svm_sreg_dirty[voice] |= 3;
        return 0;
    }
    return -1;
}

short SsUtGetVVol(short voice, short* voll, short* volr)
{
    short l;   // left volume as read from or written to the SPU
    short r;   // right volume as read from or written to the SPU

    if (voice >= 0 && voice < NUM_VOICES)
    {
        SpuGetVoiceVolume(voice, &l, &r);
        *voll = l / 129;
        *volr = r / 129;
        return 0;
    }
    return -1;
}

short SsUtSetVVol(short voice, short voll, short volr)
{
    short l;   // left volume as read from or written to the SPU
    short r;   // right volume as read from or written to the SPU

    if (voice >= 0 && voice < NUM_VOICES)
    {
        l = voll * 0x81;
        r = volr * 0x81;
        _svm_sreg_buf[voice * 8 + 1] = r;
        _svm_sreg_buf[voice * 8] = l;
        _svm_sreg_dirty[voice] |= 3;
        return 0;
    }
    return -1;
}
