/* ssdecres.c - LIBSND member SSDECRES: decrescendo setup.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

/*
    start a decrescendo of a sequence: sets flags 0x20, clears 0x10

    sep_access_num    access number of the SEP
    seq_num           sequence number within the SEP
    vol               amount to lower the volume by; limited to the current left volume if that is
                      smaller, otherwise to the right volume if that is smaller
    v_time            duration in ticks
 */
void _SsSndSetDecres(short sep_access_num, short seq_num, short vol, long v_time)
{
    unsigned short voll;
    unsigned short volr;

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
    start a decrescendo on sequence seq_access_num (SEP 0), see _SsSndSetDecres

    seq_access_num    sequence access number
    vol               amount to lower the volume by
    v_time            duration in ticks
 */
void SsSeqSetDecrescendo(short seq_access_num, short vol, long v_time)
{
    _SsSndSetDecres(seq_access_num, 0, vol, v_time);
}

/*
    start a decrescendo on one sequence of a SEP, see _SsSndSetDecres

    sep_access_num    access number of the SEP
    seq_num           sequence number within the SEP
    vol               amount to lower the volume by
    v_time            duration in ticks
 */
void SsSepSetDecrescendo(short sep_access_num, short seq_num, short vol, long v_time)
{
    _SsSndSetDecres(sep_access_num, seq_num, vol, v_time);
}
