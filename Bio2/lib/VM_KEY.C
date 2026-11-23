/* vm_key.c - LIBSND member VM_KEY (no PSY-Q archive member matches as a whole).  Five functions:
 *   _SsVmKeyOn    differs from the 4.0 VM_KEY (338 words): it calls
 *                 _SsVmKeyOff/_SsVmSelectToneAndVag/_SsVmKeyOnNow and
 *                 stores the score channel volume in the voice record
 *   _SsVmKeyOff   like 3.7 VM_KEY except 4 words (the 0x36 voice stride)
 *   _SsVmSeKeyOn  identical to 3.7 VM_KEY
 *   _SsVmSeKeyOff identical to 3.7 VM_KEY
 *   KeyOnCheck    empty
 * Library flags: -O2 -G0 -funsigned-char, no debug records.
 * Uses the 0x36-byte voice record (libsnd_private.h). */
#include "libsnd_private.h"

extern unsigned char _SsVmSelectToneAndVag(unsigned char* toneIdx, unsigned char* vagIdx);
extern unsigned short note2pitch(void); /* VM_N2P */

int _SsVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note,
    unsigned short voll, unsigned short volr)
{
    struct SeqStruct* score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    unsigned char vagIdx[0x80];
    unsigned char toneIdx[0x80];
    unsigned char i;
    int bits;
    int tone;
    unsigned char vagCount;

    bits = 0;
    if (_SsVmVSetUp(vabId, prog))
        return -1;
    _svm_cur.seq_sep_no = seq_sep_no;
    _svm_cur.note = note;
    _svm_cur.fine = 0;
    if (seq_sep_no == 0x21)
    {
        _svm_cur.volume = voll;
    }
    else
    {
        _svm_cur.volume = (voll * score->vol[score->unk17]) / 0x7F; /* unk17: channel index */
    }
    _svm_cur.pan = volr;
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;
    if (_svm_cur.field_7_fake_program >= _svm_vh->ps)
        return -1;
    if (voll == 0)
    {
        bits = _SsVmKeyOff(seq_sep_no, vabId, prog, note);
    }
    else
    {
        vagCount = _SsVmSelectToneAndVag(toneIdx, vagIdx);
        for (i = 0; i < vagCount; i++)
        {
            _svm_cur.tone_vag_idx = vagIdx[i];
            _svm_cur.tone = toneIdx[i];
            tone = _svm_cur.tone + _svm_cur.field_7_fake_program * 16;
            _svm_cur.tone_prior = _svm_tn[tone].prior;
            _svm_cur.tone_vol = _svm_tn[tone].vol;
            _svm_cur.tone_pan = _svm_tn[tone].pan;
            _svm_cur.tone_center = _svm_tn[tone].center;
            _svm_cur.tone_shift = _svm_tn[tone].shift;
            _svm_cur.tone_mode = _svm_tn[tone].mode;
            _svm_cur.tone_min = _svm_tn[tone].min;
            _svm_cur.tone_max = _svm_tn[tone].max;
            _svm_cur.voice = _SsVmAlloc(0);
            if (_svm_cur.voice < _SsVmMaxVoice)
            {
                _svm_voice[_svm_cur.voice].unk1b = 1;
                _svm_voice[_svm_cur.voice].unk2 = 0;
                _svm_voice[_svm_cur.voice].unke = seq_sep_no;
                _svm_voice[_svm_cur.voice].vabId = _svm_cur.vabId;
                _svm_voice[_svm_cur.voice].unk10 = _svm_cur.field_7_fake_program;
                _svm_voice[_svm_cur.voice].prog = prog;
                if (seq_sep_no != 0x21)
                {
                    _svm_voice[_svm_cur.voice].unk8 = voll;
                    _svm_voice[_svm_cur.voice].unkc = score->unk17;
                }
                _svm_voice[_svm_cur.voice].unka = volr;
                _svm_voice[_svm_cur.voice].tone = _svm_cur.tone;
                _svm_voice[_svm_cur.voice].note = note;
                _svm_voice[_svm_cur.voice].unk18 = _svm_cur.tone_prior;
                _svm_voice[_svm_cur.voice].unk0 = _svm_cur.tone_vag_idx;
                _SsVmDoAllocate();
                if (_svm_cur.tone_vag_idx == 0xFF)
                {
                    vmNoiseOn(_svm_cur.voice);
                }
                else
                {
                    _SsVmKeyOnNow(vagCount, note2pitch());
                }
                bits |= 1 << _svm_cur.voice;
            }
            else
            {
                bits = -1;
            }
        }
    }
    return bits;
}

int _SsVmKeyOff(short seq_sep_no, short vabId, short prog, unsigned short note)
{
    unsigned char voice;
    int count;

    count = 0;
    for (voice = 0; voice < _SsVmMaxVoice; voice++)
    {
        if (_svm_voice[voice].note == note && _svm_voice[voice].prog == prog &&
            _svm_voice[voice].unke == seq_sep_no && _svm_voice[voice].vabId == vabId)
            {
            if (_svm_voice[voice].unk0 == 0xFF)
            {
                sub_80083638(voice);
            }
            else
            {
                _svm_cur.voice = voice;
                _SsVmKeyOffNow(0);
            }
            count++;
        }
    }
    return count;
}

void _SsVmSeKeyOn(short vabId, short prog, unsigned short note, int pitch,
    unsigned short voll, unsigned short volr)
{
    unsigned short pan;
    unsigned short vol;

    if (voll == volr)
    {
        pan = 0x40;
        vol = voll;
    }
    else if (volr < voll)
    {
        vol = voll;
        pan = (volr * 0x40) / voll;
    }
    else
    {
        vol = volr;
        pan = 0x7F - (voll * 0x40) / volr;
    }
    _SsVmKeyOn(0x21, vabId, prog, note, vol, pan);
}

void _SsVmSeKeyOff(short vabId, short prog, unsigned short note)
{
    _SsVmKeyOff(0x21, vabId, prog, note);
}

void KeyOnCheck(void)
{
}
