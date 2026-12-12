/* vm_pb.c - LIBSND member VM_PB: pitch bend of one voice (_SsVmPBVoice) and of all matching voices (_SsVmPitchBend).
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

/*
    bend the pitch of one voice if it matches the sequence, VAB and program

    voice         voice number
    seq_sep_no    sequence number in the low byte, SEP in the high byte
    vabId         VAB id
    prog          program number
    pbend         bend value, 0x40 = none
    returns       1 when the voice matched, else 0
 */
short _SsVmPBVoice(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend)
{
    short amount;
    unsigned short tone;
    unsigned short fine;
    unsigned short base;
    unsigned short note;

    amount = pbend - 0x40;
    if (_svm_voice[voice].unke == seq_sep_no && _svm_voice[voice].vabId == vabId &&
        _svm_voice[voice].prog == prog)
        {
        tone = _svm_voice[voice].tone + _svm_cur.field_7_fake_program * 16;
        base = _svm_voice[voice].note;
        if (amount > 0)
        {
            note = _svm_voice[voice].note + (amount * _svm_tn[tone].pbmax) / 0x3F;
            fine = ((amount * _svm_tn[tone].pbmax) % 0x3F) * 2;
        }
        else
        {
            note = base;
            if (amount < 0)
            {
                note = (base + (amount * _svm_tn[tone].pbmin) / 0x40) - 1;
                fine = (((amount * _svm_tn[tone].pbmin) % 0x40) * 2) + 0x7F;
            }
            else
            {
                fine = 0;
            }
        }
        _svm_cur.tone = _svm_voice[voice].tone;
        _svm_cur.voice = voice;
        _svm_sreg_buf[voice * 8 + 2] = note2pitch2(note, fine);
        _svm_sreg_dirty[voice] |= 4;
        return 1;
    }
    return 0;
}

/*
    bend every voice below _SsVmMaxVoice that matches, with _SsVmPBVoice; the _SsVmVSetUp result is not checked

    seq_sep_no    sequence number in the low byte, SEP in the high byte (0x21: sound effect)
    vabId         VAB id
    prog          program number
    pbend         bend value, 0x40 = none
    returns       number of voices bent
 */
int _SsVmPitchBend(short seq_sep_no, short vabId, short prog, short pbend)
{
    short voice;
    int count;

    _SsVmVSetUp(vabId, prog);
    _svm_cur.seq_sep_no = seq_sep_no;
    count = 0;
    for (voice = 0; voice < _SsVmMaxVoice; voice++)
    {
        count += _SsVmPBVoice(voice, seq_sep_no, vabId, prog, pbend);
    }
    return count;
}
