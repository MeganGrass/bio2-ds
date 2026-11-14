/* vm_pb.c - retail LIBSND member VM_PB (3.7/4.0 VM_PB differs only by the voice
 * record stride).
 *   _SsVmPBVoice   @0x80083C2C  3.7 VM_PB + 8 diffs (sll stride: 0x36 records)
 *   _SsVmPitchBend @0x80083E2C  EXACT 3.7 VM_PB
 * Library flags (psyz libsnd): -O2 -G0 -funsigned-char, no debug records.
 * Source shape follows the matched sotn vmanager.c SpuVmPBVoice/SpuVmPitchBend. */
#include "libsnd_private.h"

extern unsigned short note2pitch2(unsigned short note, unsigned short fine); /* DS 0x80083010, VM_N2P */

/* @0x80083C2C */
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

/* @0x80083E2C */
int _SsVmPitchBend(short seq_sep_no, short vabId, short prog, short pbend)
{
    short voice;
    int count;

    _SsVmVSetUp(vabId, prog);
    _svm_cur.seq_sep_no = seq_sep_no;
    count = 0;
    for (voice = 0; voice < _SsVmMaxVoice; voice++)
        count += _SsVmPBVoice(voice, seq_sep_no, vabId, prog, pbend);
    return count;
}
