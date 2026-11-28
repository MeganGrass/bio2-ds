/* ssvol.c - LIBSND member SSVOL: set and get the volume of a sequence.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

void _SsSndSetVol(short sep_access_num, short seq_num, short voll, short volr)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];

    if (score->flags != 1)
    {
        score->voll = voll;
        score->volr = volr;
    }
    else
    {
        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll, volr, 1);
    }
}

void SsSeqSetVol(short seq_access_num, short voll, short volr)
{
    struct SeqStruct* score = _ss_score[seq_access_num];

    if (score->flags != 1)
    {
        score->voll = voll;
        score->volr = volr;
    }
    else
    {
        _SsVmSetSeqVol(seq_access_num, voll, volr, 1);
    }
}

void SsSepSetVol(short sep_access_num, short seq_num, short voll, short volr)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];

    if (score->flags != 1)
    {
        score->voll = voll;
        score->volr = volr;
    }
    else
    {
        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll, volr, 1);
    }
}

/*
    copy the left/right volume of sequence access_num, sep seq_num to *voll / *volr
 */
void SsSeqGetVol(short access_num, short seq_num, short* voll, short* volr)
{
    _SsVmGetSeqVol(access_num | (seq_num << 8), voll, volr);
}
