/* vm_f.c - retail LIBSND member VM_F (_SsVmFlush).  The 4.0 member (948 bytes)
 * writes the SPU registers itself; the retail revision (DS 0x80081F20, 1084
 * bytes) records the envelope history, frees finished voices, runs the
 * auto-volume / auto-pan callbacks and then pushes every dirty voice through
 * sub_8007F478 (the SpuSetVoiceAttr body in UT_AKO) and the key on/off and
 * reverb masks through SpuSetKey / SpuSetReverbVoice.
 * Library flags (psyz libsnd): -O2 -G0 -funsigned-char, no debug records.
 * Source shape follows psyz libsnd/vm_f.c. */
#include "libsnd_private.h"

extern void SpuSetNoiseVoice(long on_off, unsigned long voice_bit);
extern unsigned long SpuSetKey(long on_off, unsigned long voice_bit);
extern unsigned long SpuSetReverbVoice(long on_off, unsigned long voice_bit);
extern void SpuGetVoiceEnvelope(int vNum, short* envx);

/* Uninitialised (common) symbols this member defines in the 4.0 library; the library header
 * lists them as members of VM_F, so the linker pulls VM_F in again for any of them that this
 * object does not define. */
struct SpuVoice _svm_voice[NUM_VOICES];
short _svm_sreg_buf[NUM_VOICES * 8];
char _svm_sreg_dirty[NUM_VOICES];
unsigned long _svm_envx_hist[16];
unsigned long _svm_envx_ptr;
unsigned char _svm_auto_kof_mode;
unsigned short _svm_okof1;
unsigned short _svm_okof2;
unsigned short _svm_okon1;
unsigned short _svm_okon2;
unsigned short _svm_orev1;
unsigned short _svm_orev2;
void (*_autovol)(int);
void (*_autopan)(int);

/* WAVE 67 (2026-11-09): _svm_sreg relocated into .sbss instead of removed. Wave 66 found removing it
 * outright regresses .bss's position (-8, not the needed -4) because it simply shrinks .data with
 * nothing to replace the 4 bytes retail's real .sbss composition needs there. Wave 67's section-size
 * arithmetic found retail's real .sbss must be 52+4=56 bytes, not 52 -- i.e. this exact 4 bytes belongs
 * IN .sbss, not deleted. Since nothing currently linked reads the bare _svm_sreg pointer (only
 * _svm_sreg_buf/_svm_sreg_dirty are used elsewhere in this file and project), the static initializer is
 * dropped to 0 -- .sbss is uninitialised-only (zero at load, no file bytes stored), so a real non-zero
 * initializer cannot live there; retail's actual S_INI revision likely assigns this value at runtime
 * (e.g. inside its own init path) rather than statically, which this project does not yet model, but
 * since the bare pointer has no reader here, this is content-neutral for this build. Verified in an
 * isolated sandbox (C:\ws\w66_sinit_fix): .sbss grows 52->56 bytes exactly as predicted, .bss lands
 * exactly on retail's real 0x800C3A80, 0 regression (main EXE 1150/1155, both overlay residues
 * unchanged), .data(sdk)/.sbss/.bss all reach 100.00% match to retail, whole-file diff 63493 -> 123
 * (73 of which are the already-known game-code CODEGEN ties -- the SDK side is now ~50 bytes). */
unsigned short* _svm_sreg __attribute__ ((section (".sbss")));

/* @0x80081F20 */
void _SsVmFlush(void)
{
    SpuVoiceAttr attr;
    int i;
    unsigned long all;

    _svm_envx_ptr = (_svm_envx_ptr + 1) & 0xF;
    _svm_envx_hist[_svm_envx_ptr] = 0;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        SpuGetVoiceEnvelope(i, &_svm_voice[i].unk6);
        if (_svm_voice[i].unk6 == 0)
            _svm_envx_hist[_svm_envx_ptr] |= 1 << i;
    }
    if (_svm_auto_kof_mode == 0)
    {
        all = -1;
        for (i = 0; i < 15; i++)
            all &= _svm_envx_hist[i];
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            if (all & (1 << i))
            {
                if (_svm_voice[i].unk1b == 2)
                    SpuSetNoiseVoice(0, 0xFFFFFF);
                _svm_voice[i].unk1b = 0;
            }
        }
    }
    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
    for (i = 0; i < NUM_VOICES; i++)
    {
        if (_svm_voice[i].auto_vol)
            _autovol(i);
        if (_svm_voice[i].auto_pan)
            _autopan(i);
    }
    for (i = 0; i < NUM_VOICES; i++)
    {
        attr.mask = 0;
        attr.voice = 1 << i;
        if (_svm_sreg_dirty[i] & 1)
        {
            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
            attr.volume.left = _svm_sreg_buf[i * 8 + 0];
            attr.volume.right = _svm_sreg_buf[i * 8 + 1];
        }
        if (_svm_sreg_dirty[i] & 4)
        {
            attr.mask |= SPU_VOICE_PITCH;
            attr.pitch = _svm_sreg_buf[i * 8 + 2];
        }
        if (_svm_sreg_dirty[i] & 8)
        {
            attr.mask |= SPU_VOICE_WDSA;
            attr.addr = (unsigned short)_svm_sreg_buf[i * 8 + 3] << 3;
        }
        if (_svm_sreg_dirty[i] & 0x10)
        {
            attr.mask |= SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
            attr.adsr1 = _svm_sreg_buf[i * 8 + 4];
            attr.adsr2 = _svm_sreg_buf[i * 8 + 5];
        }
        if (attr.mask)
            sub_8007F478(&attr);
        _svm_sreg_dirty[i] = 0;
    }
    SpuSetKey(0, ((_svm_okof2 & 0xFF) << 16) | _svm_okof1);
    SpuSetKey(1, ((_svm_okon2 & 0xFF) << 16) | _svm_okon1);
    SpuSetReverbVoice(8, ((_svm_orev2 & 0xFF) << 16) | _svm_orev1);
    _svm_okof1 = 0;
    _svm_okof2 = 0;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
}
