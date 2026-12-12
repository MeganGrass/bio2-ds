/* vm_init.c - LIBSND member VM_INIT: _SsVmInit; silences the voices through sub_8007F478 (UT_AKO) and works on
 * the 0x36-byte voice record (struct SpuVoice). The SpuInitMalloc record area is this member's own .bss.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

struct SpuRevAttr
{
    unsigned long mask;   // fields to set
    long mode;            // reverb mode
    SpuVolume depth;      // reverb depth, left and right
    long delay;           // delay time
    long feedback;        // feedback
};

extern short _svm_damper;
extern short _svm_vab_count;
extern unsigned char _svm_vab_used[16];
extern unsigned char _svm_auto_kof_mode;
extern struct SpuRevAttr _svm_rattr;
extern short kMaxPrograms;

static char _ss_spu_vm_rec[272];   // SpuInitMalloc record table, passed at +8; the first 8 bytes are not used

/*
    reset the voice state, SPU voice registers and reverb settings, and key off every voice

    voiceCount    number of voices to manage; more than 23 gives 24
 */
void _SsVmInit(unsigned char voiceCount)
{
    SpuVoiceAttr attr;
    unsigned short i;

    _spu_setInTransfer(0);
    _svm_damper = 0;
    SpuInitMalloc(32, _ss_spu_vm_rec + 8);
    for (i = 0; i < NUM_VOICES * 8; i++)
    {
        _svm_sreg_buf[i] = 0;
    }
    for (i = 0; i < NUM_VOICES; i++)
    {
        _svm_sreg_dirty[i] = 0;
    }
    _svm_vab_count = 0;
    for (i = 0; i < 16; i++)
    {
        _svm_vab_used[i] = 0;
    }
    // one zero-extended copy of the argument is both compared and stored (andi a0,s1,0xFF; sltiu v0,a0,0x18; sb a0)
    {
        unsigned long count = voiceCount & 0xFF;

        if (count > NUM_VOICES - 1)
        {
            _SsVmMaxVoice = NUM_VOICES;
        }
        else
        {
            _SsVmMaxVoice = count;
        }
    }
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA
        | SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
    attr.pitch = 0x1000;
    attr.addr = 0x1000;
    attr.adsr1 = 0x80FF;
    attr.volume.left = 0;
    attr.volume.right = 0;
    attr.adsr2 = 0x4000;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        _svm_voice[i].unk2 = 0x18;
        _svm_voice[i].unke = -1;
        _svm_voice[i].unk0 = 0xFF;
        _svm_voice[i].unk1b = 0;
        _svm_voice[i].unk04 = 0;
        _svm_voice[i].unk6 = 0;
        _svm_voice[i].unk10 = 0;
        _svm_voice[i].prog = 0;
        _svm_voice[i].tone = 0xFF;
        _svm_voice[i].unk8 = 0;
        _svm_voice[i].unkc = 0;
        _svm_voice[i].unka = 0x40;
        _svm_voice[i].auto_vol = 0;
        _svm_voice[i].unk1e = 0;
        _svm_voice[i].unk20 = 0;
        _svm_voice[i].unk22 = 0;
        _svm_voice[i].auto_pan = 0;
        _svm_voice[i].unk2a = 0;
        _svm_voice[i].unk2c = 0;
        _svm_voice[i].unk2e = 0;
        _svm_voice[i].start_pan = 0;
        _svm_voice[i].start_vol = 0;
        attr.voice = 1 << i;
        sub_8007F478(&attr);
        _svm_cur.voice = i;
        _SsVmKeyOffNow(1);
    }
    _svm_rattr.depth.left = 0x3FFF;
    _svm_rattr.depth.right = 0x3FFF;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
    _svm_okof1 = 0;
    _svm_orev1 = 0;
    _svm_orev2 = 0;
    _svm_rattr.mask = 0;
    _svm_rattr.mode = 0;
    _svm_auto_kof_mode = 0;
    _svm_stereo_mono = 0;
    kMaxPrograms = 0x80;
    _SsVmFlush();
}
