/* cres.c - LIBSND member CRES: _SsSndCrescendo (800 bytes; the 4.0 member is 764).
 * Reconstructed from the linked instructions: no PSY-Q archive holds this revision.
 * Called once per tick for a score whose flags carry the crescendo bit (0x10):
 * unk4C is the step rate (its sign selects the ramp), vol_r (0x4A) the step counter,
 * vol_l (0x48) the volume budget, v_time_l/v_time_r (0x9C/0xA0) the total and the
 * remaining ticks.  This revision differs from the 4.0 member in the extra flags clear
 * after the 0x7F/0x7F set on the step<0 path, in "vol_r <= 0" (4.0: "== 0") in the final
 * test, and in passing 1 as the fourth argument of _SsVmSetSeqVol.
 * Source shape: the two "vol_r >= 0" else-arms are identical, so gcc cross-jumps them
 * into one block placed after the ramp code; writing the test as ">= 0"
 * with the 0x7F arm in the else is what puts that block last.
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
#include "libsnd_private.h"

void _SsSndCrescendo(short sep_access_num, short seq_num)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];
    unsigned short voll;   // current left volume
    unsigned short volr;   // current right volume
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
