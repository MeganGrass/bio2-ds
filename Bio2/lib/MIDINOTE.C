/* midinote.c - LIBSND member MIDINOTE (no PSY-Q archive member matches).
 * Same logic as the 4.1-4.7 MIDINOTE member: note-on with velocity 0 is a
 * key-off; otherwise the key-on is skipped while the channel's bit is set in
 * the halfword channel mask at score+0x80.  This member reads the VAB id at +0x26
 * unsigned (lbu; the 4.1 member sign-extends it).
 * Library flags: -O2 -G0 -funsigned-char, no debug records. */
#include "libsnd_private.h"

void _SsNoteOn(short sep_no, short seq_no, unsigned char note, unsigned char vol)
{
    struct SeqStruct* score = &_ss_score[sep_no][seq_no];
    unsigned short velocity = vol; /* separate zero-extended copy of vol */
    unsigned char ch = score->unk17; /* current MIDI channel */
    unsigned char pan = score->panpot[ch];

    if (vol != 0)
    {
        /* halfword channel-mute mask in the low half of +0x80 */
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
