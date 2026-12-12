/* cres.c - LIBSND member CRES: _SsSndCrescendo.
 * The two "vol_r >= 0" else-arms are identical; gcc cross-jumps them into one block after the ramp code, and
 * testing ">= 0" with the 0x7F arm in the else puts that block last.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

void _SsSndCrescendo(short sep_access_num, short seq_num)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];
    unsigned short voll;
    unsigned short volr;
    short step;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[sep_access_num][seq_num].flags &= ~0x10;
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
                if (voll + 1 <= voll + score->vol_r)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll + 1, volr + 1, 1);
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0x7F, 0x7F, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x10;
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
                if (voll - score->unk4C >= 0x7F && volr - score->unk4C >= 0x7F)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0x7F, 0x7F, 1);
                    _ss_score[sep_access_num][seq_num].flags &= ~0x10;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll - score->unk4C, volr - score->unk4C, 1);
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0x7F, 0x7F, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x10;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[sep_access_num][seq_num].flags &= ~0x10;
        }
    }
end:
    _SsVmGetSeqVol(sep_access_num | (seq_num << 8), &score->unk5C, &score->unk5E);
}
