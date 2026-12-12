/* vm_aloc2.c - LIBSND member VM_ALOC2: _SsVmDoAllocate; works on the 0x36-byte voice record (struct SpuVoice).
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

extern unsigned long _svm_envx_hist[16];
extern unsigned short _svm_damper;

/*
    set up the voice in _svm_cur for key on: write the sample start address, ADSR and tone data into the register
    shadow and mark them dirty
 */
void _SsVmDoAllocate(void)
{
    int i;

    _svm_cur.voiceOffset = _svm_cur.voice * 8;
    _svm_cur.field_0x1E = _svm_cur.tone + (_svm_cur.field_7_fake_program << 4);
    _svm_voice[_svm_cur.voice].unk6 = 0x7FFF;
    for (i = 0; i < 16; i++)
    {
        _svm_envx_hist[i] &= ~(1 << _svm_cur.voice);
    }
    // sample start address: halfword at +12 (odd VAG index) or +14 (even) of _svm_pg record (vag - 1) / 2, 16 bytes each
    if ((int)(_svm_cur.tone_vag_idx & 1) >= 1)
    {
        _svm_sreg_buf[_svm_cur.voiceOffset + 3] = *(unsigned short*)((char*)_svm_pg + ((_svm_cur.tone_vag_idx - 1) / 2) * 16 + 12);
        _svm_sreg_dirty[_svm_cur.voice] |= 8;
    }
    else
    {
        _svm_sreg_buf[_svm_cur.voiceOffset + 3] = *(unsigned short*)((char*)_svm_pg + ((_svm_cur.tone_vag_idx - 1) / 2) * 16 + 14);
        _svm_sreg_dirty[_svm_cur.voice] |= 8;
    }
    _svm_sreg_buf[_svm_cur.voiceOffset + 4] = *(unsigned short*)((char*)_svm_tn + (_svm_cur.field_7_fake_program * 16 + _svm_cur.tone) * 32 + 16);
    _svm_sreg_buf[_svm_cur.voiceOffset + 5] = *(unsigned short*)((char*)_svm_tn + (_svm_cur.field_7_fake_program * 16 + _svm_cur.tone) * 32 + 18) + _svm_damper;
    _svm_sreg_dirty[_svm_cur.voice] |= 0x30;
}
