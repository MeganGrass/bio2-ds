/* ssvol.c - retail LIBSND member SSVOL (no archive member matches as a whole).
 * _SsSndSetVol / SsSeqSetVol / SsSepSetVol: the 4.6/4.7 revision (SSVOL_2):
 * when the score's flags word is exactly 1 the volume goes to the voice
 * manager with arg3 = 1, otherwise it is only latched in voll/volr.
 * SsSeqGetVol is byte-identical to the 3.5 SSVOL member.
 * Library flags (psyz libsnd): -O2 -G0 -funsigned-char, no debug records. */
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

void SsSeqGetVol(short access_num, short seq_num, short* voll, short* volr)
{
    _SsVmGetSeqVol(access_num | (seq_num << 8), voll, volr);
}
