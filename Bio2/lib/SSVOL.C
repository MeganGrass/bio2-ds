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
    read the left and right volume of a sequence

    access_num    access number of the sequence or SEP
    seq_num       sequence number within the SEP
    voll          receives the left volume
    volr          receives the right volume
 */
void SsSeqGetVol(short access_num, short seq_num, short* voll, short* volr)
{
    _SsVmGetSeqVol(access_num | (seq_num << 8), voll, volr);
}
