/* vm_aloc2.c - LIBSND member VM_ALOC2 (PsyQ 4.0 object FILE record:
 * C:\PSX\SRC\SND\VM\VM_ALOC2.C).  No PSY-Q archive holds this revision: the
 * 4.0 member differs only in the voice-record stride (0x34 -> 0x36,
 * see struct SpuVoice in libsnd_private.h), which also changes the order of the
 * instructions that scale the voice index (voice * 27 halfwords).
 * Built like the library (-O2 -G0 -funsigned-char).
 *
 * _SsVmDoAllocate reads _svm_cur byte 0x07 (field_7_fake_program), the shadow
 * program field, rather than byte 0x06 (prog); all three reads here use the shadow field. */
#include "libsnd_private.h"

extern unsigned long _svm_envx_hist[16]; /* per-channel voice bit masks */
extern unsigned short _svm_damper;

/* Set up the SPU register shadow of the voice chosen by _SsVmAlloc
 * from the current program/tone (start address, ADSR1/ADSR2 + damper) and mark
 * the voice as allocated. */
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
