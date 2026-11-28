/* ssdecres.c - LIBSND member SSDECRES: decrescendo setup.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

void _SsSndSetVolData(short sep_access_num, short seq_num, short vol, long v_time);

/*
    start a decrescendo of amount vol over v_time: limit vol to the current left volume if that is
    smaller, else to the right volume if that is smaller (the right one is not checked once the
    left one applied), pass it to _SsSndSetVolData, set flags bit 0x20 and clear 0x10
 */
void _SsSndSetDecres(short sep_access_num, short seq_num, short vol, long v_time)
{
    unsigned short voll;   // current left volume
    unsigned short volr;   // current right volume

    _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
    if (voll < vol)
    {
        vol = voll;
    }
    else if (volr < vol)
    {
        vol = volr;
    }
    _SsSndSetVolData(sep_access_num, seq_num, vol, v_time);
    _ss_score[sep_access_num][seq_num].flags |= 0x20;
    _ss_score[sep_access_num][seq_num].flags &= ~0x10;
}

/*
    start a decrescendo on sep 0 of a sequence (_SsSndSetDecres)
 */
void SsSeqSetDecrescendo(short seq_access_num, short vol, long v_time)
{
    _SsSndSetDecres(seq_access_num, 0, vol, v_time);
}

/*
    start a decrescendo on one sequence of a SEP (_SsSndSetDecres)
 */
void SsSepSetDecrescendo(short sep_access_num, short seq_num, short vol, long v_time)
{
    _SsSndSetDecres(sep_access_num, seq_num, vol, v_time);
}
