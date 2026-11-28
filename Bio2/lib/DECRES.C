/* decres.c - LIBSND member DECRES: _SsSndDecrescendo.
 * Source shape as in CRES: the two "vol_r >= 0" else-arms are identical and cross-jump
 * into one block after the ramp code.  The step>0 test is written as
 * !(x - 1 < x - vol_r && ...) because that is the operand order the compiler must evaluate.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

void _SsSndDecrescendo(short sep_access_num, short seq_num)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];
    unsigned short voll;   // current left volume
    unsigned short volr;   // current right volume
    short step;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
    }
    else
    {
        step = score->unk4C;
        if (step > 0)
        {
            if (score->v_time_r % step != 0)
                goto end;
            score->vol_r--;
            if (score->vol_r >= 0)
            {
                _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (!(voll - 1 < voll - score->vol_r && volr - 1 < volr - score->vol_r))
                {
                    if (voll == 0 || volr == 0)
                    {
                        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                    }
                    else
                    {
                        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll - 1, volr - 1, 1);
                    }
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0, 0, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x20;
            }
        }
        else
        {
            if (step >= 0)
                goto end;
            score->vol_r += step;
            if (score->vol_r >= 0)
            {
                _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (voll + score->unk4C < 1 && volr + score->unk4C < 1)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0, 0, 1);
                    _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    if (voll == 0 || volr == 0)
                    {
                        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                    }
                    else
                    {
                        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll + score->unk4C, volr + score->unk4C, 1);
                    }
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0, 0, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x20;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[sep_access_num][seq_num].flags &= ~0x20;
        }
    }
end:
    _SsVmGetSeqVol(sep_access_num | (seq_num << 8), &score->unk5C, &score->unk5E);
}
