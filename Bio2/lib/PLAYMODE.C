/* playmode.c - LIBSND member PLAYMODE (no PSY-Q archive member matches).
 * The 4.0 PLAYMODE body except that the voice manager volume call passes
 * arg3 = 1 (`li a3,1`; 4.0 has `move a3,zero`), as the SSVOL setters do.
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
#include "libsnd_private.h"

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
        score->play_mode = 1; /* SSPLAY_PLAY */
        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), score->voll, score->volr, 1);
    }
    else if (play_mode == 0)
    {
        _ss_score[sep_access_num][seq_num].flags |= 0x2;
    }
}
