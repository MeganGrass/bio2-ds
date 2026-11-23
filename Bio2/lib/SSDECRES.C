/* ssdecres.c - LIBSND member SSDECRES (no PSY-Q archive member matches whole).
 * _SsSndSetDecres follows the 4.1/4.2 SSDECRES body; SsSeqSetDecrescendo and
 * SsSepSetDecrescendo are byte-identical to the 3.3 VOL member's wrappers.
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
#include "libsnd_private.h"

void _SsSndSetVolData(short sep_access_num, short seq_num, short vol, long v_time);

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

void SsSeqSetDecrescendo(short seq_access_num, short vol, long v_time)
{
    _SsSndSetDecres(seq_access_num, 0, vol, v_time);
}

void SsSepSetDecrescendo(short sep_access_num, short seq_num, short vol, long v_time)
{
    _SsSndSetDecres(sep_access_num, seq_num, vol, v_time);
}
