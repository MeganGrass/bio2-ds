/* playmode.c - LIBSND member PLAYMODE: Snd_SetPlayMode.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

/*
    rewind a sequence to its start, clear flags 0x200 and 0x4 and apply a play mode

    sep_access_num    access number of the SEP
    seq_num           sequence number within the SEP
    play_mode         1 = play: set flags 0x1, zero the plays-done count, apply the score volume;
                      0 = set flags 0x2; other values do nothing more
    l_count           play count, only the low byte is kept; 0 = endless
 */
void Snd_SetPlayMode(short sep_access_num, short seq_num, unsigned char play_mode, short l_count)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];

    score->unk0 = score->read_pos;
    score->next_sep_pos = score->read_pos;
    score->loop_pos = score->read_pos;
    _ss_score[sep_access_num][seq_num].flags &= ~0x200;
    _ss_score[sep_access_num][seq_num].flags &= ~0x4;
    score->unk20 = l_count;

    if (play_mode == 1)
    {
        _ss_score[sep_access_num][seq_num].flags |= 0x1;
        score->unk21 = 0;
        score->play_mode = 1;   // SSPLAY_PLAY
        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), score->voll, score->volr, 1);
    }
    else if (play_mode == 0)
    {
        _ss_score[sep_access_num][seq_num].flags |= 0x2;
    }
}
