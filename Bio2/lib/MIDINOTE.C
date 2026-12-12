/* midinote.c - LIBSND member MIDINOTE: _SsNoteOn.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

void _SsNoteOn(short sep_no, short seq_no, unsigned char note, unsigned char vol)
{
    struct SeqStruct* score = &_ss_score[sep_no][seq_no];
    unsigned short velocity = vol;     // zero-extended copy of vol
    unsigned char ch = score->unk17;   // current MIDI channel
    unsigned char pan = score->panpot[ch];

    if (vol != 0)
    {
        // channel mute mask (low halfword of +0x80): a set bit blocks key-on
        if (((*(short*)&score->unk80 >> ch) & 1) == 0)
        {
            _SsVmKeyOn(sep_no | (seq_no << 8), score->unk26, score->programs[ch], note, velocity, pan);
        }
    }
    else
    {
        _SsVmKeyOff(sep_no | (seq_no << 8), score->unk26, score->programs[ch], note);
    }
}
