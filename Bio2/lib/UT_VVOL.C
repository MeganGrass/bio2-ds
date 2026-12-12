/* ut_vvol.c - LIBSND member UT_VVOL: read and set a voice's volume.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

/*
    read a voice's SPU volume as stored (SpuGetVoiceVolume)

    voice      voice number, 0-23
    voll       receives the left volume
    volr       receives the right volume
    returns    0, or -1 when voice is out of range
 */
short SsUtGetDetVVol(short voice, short* voll, short* volr)
{
    if (voice >= 0 && voice < NUM_VOICES)
    {
        SpuGetVoiceVolume(voice, voll, volr);
        return 0;
    }
    return -1;
}

/*
    store the volumes unscaled in the voice's register shadow and mark them dirty, for _SsVmFlush to write

    voice      voice number, 0-23
    voll       left volume
    volr       right volume
    returns    0, or -1 when voice is out of range
 */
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

/*
    read a voice's SPU volume divided by 129 (127 * 129 = 0x3FFF)

    voice      voice number, 0-23
    voll       receives the left volume
    volr       receives the right volume
    returns    0, or -1 when voice is out of range
 */
short SsUtGetVVol(short voice, short* voll, short* volr)
{
    short l;
    short r;

    if (voice >= 0 && voice < NUM_VOICES)
    {
        SpuGetVoiceVolume(voice, &l, &r);
        *voll = l / 129;
        *volr = r / 129;
        return 0;
    }
    return -1;
}

/*
    store the volumes multiplied by 129 in the voice's register shadow and mark them dirty, for _SsVmFlush to write

    voice      voice number, 0-23
    voll       left volume, 0-127
    volr       right volume, 0-127
    returns    0, or -1 when voice is out of range
 */
short SsUtSetVVol(short voice, short voll, short volr)
{
    short l;
    short r;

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
