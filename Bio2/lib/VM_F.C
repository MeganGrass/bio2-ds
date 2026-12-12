/* vm_f.c - LIBSND member VM_F: _SsVmFlush. The voice registers are written through sub_8007F478 (UT_AKO).
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

// common symbols: the library header lists them under VM_F, so the linker pulls VM_F in for any this object lacks
struct SpuVoice _svm_voice[NUM_VOICES];   // voice records
short _svm_sreg_buf[NUM_VOICES * 8];      // SPU voice register shadow, 8 halfwords per voice
char _svm_sreg_dirty[NUM_VOICES];         // per voice: 0x1 volume, 0x4 pitch, 0x8 start address, 0x10 ADSR to write
unsigned long _svm_envx_hist[16];         // ring: per _SsVmFlush call, the mask of voices whose envelope read 0
unsigned long _svm_envx_ptr;              // index of the newest ring entry
unsigned char _svm_auto_kof_mode;         // 0: _SsVmFlush frees the voices silent in the ring
unsigned short _svm_okof1;                // key-off request mask, voices 0-15
unsigned short _svm_okof2;                // key-off request mask, voices 16-23
unsigned short _svm_okon1;                // key-on request mask, voices 0-15
unsigned short _svm_okon2;                // key-on request mask, voices 16-23
unsigned short _svm_orev1;                // reverb mask, voices 0-15
unsigned short _svm_orev2;                // reverb mask, voices 16-23
void (*_autovol)(int);                    // called by _SsVmFlush for each voice with auto_vol set
void (*_autopan)(int);                    // called by _SsVmFlush for each voice with auto_pan set

unsigned short* _svm_sreg __attribute__ ((section (".sbss")));   // in .sbss, so no initialiser; no member reads it

/*
    once per tick: track silent voices, run the auto-volume / auto-pan callbacks, write the dirty voice registers
    to the SPU, then send the queued key off, key on and reverb masks
 */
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
        {
            _svm_envx_hist[_svm_envx_ptr] |= 1 << i;
        }
    }
    if (_svm_auto_kof_mode == 0)
    {
        all = -1;
        for (i = 0; i < 15; i++)
        {
            all &= _svm_envx_hist[i];
        }
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            if (all & (1 << i))
            {
                if (_svm_voice[i].unk1b == 2)
                {
                    SpuSetNoiseVoice(0, 0xFFFFFF);
                }
                _svm_voice[i].unk1b = 0;
            }
        }
    }
    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
    for (i = 0; i < NUM_VOICES; i++)
    {
        if (_svm_voice[i].auto_vol)
        {
            _autovol(i);
        }
        if (_svm_voice[i].auto_pan)
        {
            _autopan(i);
        }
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
        {
            sub_8007F478(&attr);
        }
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
