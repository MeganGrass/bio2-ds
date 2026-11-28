/* ut_key.c - LIBSND member UT_KEY: direct key on / key off.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

unsigned short note2pitch2(unsigned short note, unsigned short fine);
void sub_80083638(char voice);

/*
    key on one tone of a VAB program on a voice from _SsVmAlloc, with voll/volr turned into a
    volume and pan; VAG index 0xFF starts a noise voice.  returns the voice number, or -1 when
    _snd_ev_flag is 1, setup fails, the tone has no VAG or no voice is available
 */
short SsUtKeyOn(short vabId, short prog, short tone, short note, short fine,
        short voll, short volr)
{
    short voice;
    int tn;

    if (_snd_ev_flag == 1)
    {
        return -1;
    }
    _snd_ev_flag = 1;

    if (_SsVmVSetUp(vabId, prog))
    {
        _snd_ev_flag = 0;
        return -1;
    }
    _svm_cur.seq_sep_no = 0x21;
    _svm_cur.note = note;
    _svm_cur.fine = fine;
    _svm_cur.tone = tone;
    if (voll == volr)
    {
        _svm_cur.pan = 0x40;
        _svm_cur.volume = voll;
    }
    else if (volr < voll)
    {
        _svm_cur.volume = voll;
        _svm_cur.pan = (volr * 0x40) / voll;
    }
    else
    {
        _svm_cur.volume = volr;
        _svm_cur.pan = 0x7F - ((voll * 0x40) / volr);
    }
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;

    tn = _svm_cur.tone + (_svm_cur.field_7_fake_program * 16);
    _svm_cur.tone_prior = _svm_tn[tn].prior;
    _svm_cur.tone_vag_idx = _svm_tn[tn].vag;
    _svm_cur.tone_vol = _svm_tn[tn].vol;
    _svm_cur.tone_pan = _svm_tn[tn].pan;
    _svm_cur.tone_center = _svm_tn[tn].center;
    _svm_cur.tone_shift = _svm_tn[tn].shift;
    _svm_cur.tone_mode = _svm_tn[tn].mode;
    _svm_cur.tone_min = _svm_tn[tn].min;
    _svm_cur.tone_max = _svm_tn[tn].max;
    if (_svm_cur.tone_vag_idx == 0)
    {
        _snd_ev_flag = 0;
        return -1;
    }

    voice = _SsVmAlloc(_svm_cur.tone_vag_idx);
    if (voice == _SsVmMaxVoice)
    {
        _snd_ev_flag = 0;
        return -1;
    }

    _svm_cur.voice = voice;
    _svm_voice[voice].unke = 0x21;
    _svm_voice[voice].vabId = vabId;
    _svm_voice[voice].unk10 = _svm_cur.field_7_fake_program;
    _svm_voice[voice].prog = prog;
    _svm_voice[voice].unk0 = _svm_cur.tone_vag_idx;
    _svm_voice[voice].tone = _svm_cur.tone;
    _svm_voice[voice].note = note;
    _svm_voice[voice].unk1b = 1;
    _svm_voice[voice].unk2 = 0;

    _SsVmDoAllocate();
    if (_svm_cur.tone_vag_idx == 0xFF)
    {
        vmNoiseOn(voice);
    }
    else
    {
        _SsVmKeyOnNow(1, note2pitch2(note, fine));
    }
    _snd_ev_flag = 0;
    return voice;
}

/*
    key off a voice and clear its auto-volume / auto-pan flags.  vabId/prog/tone/note do not
    filter: only a matching noise voice goes through sub_80083638, anything else (including a
    mismatch) goes through _SsVmKeyOffNow.  returns 0, or -1 when busy or voice is out of range
 */
short SsUtKeyOff(short voice, short vabId, short prog, short tone, short note)
{
    if (_snd_ev_flag != 1)
    {
        _snd_ev_flag = 1;
        if (voice >= 0 && voice < NUM_VOICES)
        {
            if (_svm_voice[voice].vabId == vabId &&
                _svm_voice[voice].prog == prog &&
                _svm_voice[voice].tone == tone &&
                _svm_voice[voice].note == note &&
                _svm_voice[voice].unk0 == 0xFF)
                {
                sub_80083638(voice);
            }
            else
            {
                _svm_cur.voice = voice;
                _SsVmKeyOffNow(0);
            }
            _svm_voice[voice].auto_pan = 0;
            _svm_voice[voice].auto_vol = 0;
            _snd_ev_flag = 0;
            return 0;
        }
        _snd_ev_flag = 0;
    }
    return -1;
}
