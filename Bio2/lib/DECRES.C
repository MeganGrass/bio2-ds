/* decres.c - LIBSND member DECRES: _SsSndDecrescendo (940 bytes; the 4.0 member is 700).
 * Reconstructed from the linked instructions: no PSY-Q archive holds this revision.
 * Mirror of CRES for the decrescendo bit (0x20) of the score flags: it ramps the sequence
 * volume down to 0 and stops at zero (the "voll == 0 || volr == 0" tests clear the bit
 * instead of stepping below zero).  unk4C is the step rate (sign selects the ramp), vol_r
 * (0x4A) the step counter, vol_l (0x48) the volume budget, v_time_l/v_time_r (0x9C/0xA0)
 * the total and remaining ticks.  _SsVmSetSeqVol gets 1 as fourth argument.
 * Source shape as in CRES: the two "vol_r >= 0" else-arms are identical and cross-jump
 * into one block after the ramp code.  The step>0 test is written as
 * !(x - 1 < x - vol_r && ...) because that is the operand order the compiler must evaluate.
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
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
