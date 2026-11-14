/* vm_aloc2.c - retail LIBSND member VM_ALOC2 (PsyQ 4.0 object FILE record:
 * C:\PSX\SRC\SND\VM\VM_ALOC2.C).  No archive holds the retail revision: the
 * 4.0 member differs only in the voice-record stride (0x34 -> retail 0x36,
 * see struct SpuVoice in libsnd_private.h), which also changes the order of the
 * instructions that scale the voice index (voice * 27 halfwords).
 * Built like the library (-O2 -G0 -funsigned-char).  Names follow psyz.
 *
 * 2026-11-09: a whole-file byte diff against the real retail EXE found 3
 * remaining differing bytes (DS 0x80081D30/0x80081E48/0x80081E88), all the
 * low byte of the same lui/lbu pair's immediate, confirmed via retail
 * disassembly to be _svm_cur's byte 0x07 (field_7_fake_program) where this
 * file read byte 0x06 (prog) instead -- retail's real _SsVmDoAllocate reads
 * the shadow/"fake" program field here, not the authoritative one. Fixed by
 * switching all 3 _svm_cur.prog reads in this file to field_7_fake_program;
 * rebuilt byte-identical to retail at all 3 addresses, zero regression
 * (main EXE 1150/1155, screen/enemy overlays unchanged). */
#include "libsnd_private.h"

extern unsigned long _svm_envx_hist[16]; /* retail 0x800EAE58: per-channel voice bit masks */
extern unsigned short _svm_damper;  /* retail 0x800D52B0 */

/* @0x80081CEC: set up the SPU register shadow of the voice chosen by _SsVmAlloc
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
