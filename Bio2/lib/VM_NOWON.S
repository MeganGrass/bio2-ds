# VM_NOWON.S - LIBSND member VM_NOWON: _SsVmKeyOnNow, start a sample voice.
# Resident Evil 2 Dual Shock (SLUS-00748) decompilation.
# SLPS-01510 (Leon), SLPS-01511 (Claire)
#
# This member is assembler source because it needs a 16-byte stack frame, while CC1PSX 2.7.2
# allocates only 8 bytes for the same C body.  The extra 8 bytes are a stack slot that is never
# referenced; forcing it from C (an inline-asm pad) also disturbs the instruction schedule.  The
# file is the compiler-emitted assembly with only the two sp adjustments changed from 8 to 16.
# Assembled with ASPSX 2.56 (-G0) and spliced into LIBSND.LIB, like the C members.
    .file   1 "Bio2/prog/asm/VM_NOWON.C"

gcc2_compiled.:
__gnu_compiled_c:
    .text
    .align  2

# void _SsVmKeyOnNow(vagCount, pitch): starts sample voice _svm_cur.voice.  vagCount (a0) is ignored.
#   base = _svm_cur.volume * (_svm_vh->mvol * 0x3FFF) / (127 * 127), then * _svm_cur.mvol * tone_vol / (127 * 127).
#   left and right start at base; unless _svm_cur.seq_sep_no is 0x21 they are multiplied by the score's voll / volr
#   and divided by 127.  The tone pan, program pan and key-on pan each attenuate one side by pan / 63 (below 64) or
#   (127 - pan) / 63.  With _svm_stereo_mono == 1 both sides take the larger value.  For sequence notes (not 0x21)
#   each side is then squared and divided by 0x3FFF.
#   Left, right and pitch go to the voice's register shadow (dirty bits 7) and pitch also to the voice record's
#   unk04; the voice's reverb bit is set or cleared from tone_mode & 4; its key on is queued and cancels a pending
#   key off.
    .globl  _SsVmKeyOnNow
    .ent    _SsVmKeyOnNow
_SsVmKeyOnNow:
    .frame  $sp,16,$31              # vars= 16, regs= 0/0, args= 0, extra= 0
    .mask   0x00000000,0
    .fmask  0x00000000,0
    lw      $2,_svm_vh
    #nop
    lbu     $4,24($2)
    lbu     $3,_svm_cur+4
    sll     $2,$4,14
    subu    $2,$2,$4
    mult    $3,$2
    mflo    $3
    #nop
    li      $2,-2113536000                  # 0x82060000
    ori     $2,$2,0x1029
    mult    $3,$2
    lbu     $4,_svm_cur+10
    mfhi    $2
    #nop
    #nop
    addu    $2,$2,$3
    sra     $2,$2,13
    sra     $3,$3,31
    subu    $7,$2,$3
    mult    $7,$4
    mflo    $3
    #nop
    lbu     $2,_svm_cur+13
    #nop
    mult    $3,$2
    mflo    $2
    #nop
    li      $4,0x040c0000           # 67895296
    ori     $4,$4,0x2051
    multu   $2,$4
    subu    $sp,$sp,16
    lh      $3,_svm_cur+26
    move    $8,$5
    sll     $9,$3,3
    lhu     $3,_svm_cur+22
    mfhi    $4
    #nop
    #nop
    subu    $2,$2,$4
    srl     $2,$2,1
    addu    $4,$4,$2
    srl     $6,$4,13
    andi    $4,$3,0x00ff
    sll     $4,$4,2
    sll     $3,$3,16
    sra     $5,$3,16
    srl     $3,$3,24
    sll     $2,$3,1
    addu    $2,$2,$3
    sll     $2,$2,2
    subu    $2,$2,$3
    lw      $3,_ss_score($4)
    sll     $2,$2,4
    addu    $3,$3,$2
    li      $2,0x00000021           # 33
    .set    noreorder
    .set macro
    beq     $5,$2,$L2
    move    $7,$6
    .set    macro
    .set    reorder

    lhu     $2,88($3)
    #nop
    mult    $6,$2
    mflo    $2
    #nop
    lhu     $3,90($3)
    #nop
    mult    $6,$3
    mflo    $3
    #nop
    li      $4,0x02040000           # 33816576
    ori     $4,$4,0x0811
    multu   $2,$4
    mfhi    $5
    #nop
    #nop
    multu   $3,$4
    subu    $2,$2,$5
    srl     $2,$2,1
    addu    $5,$5,$2
    srl     $7,$5,6
    mfhi    $4
    #nop
    #nop
    subu    $3,$3,$4
    srl     $3,$3,1
    addu    $4,$4,$3
    srl     $6,$4,6
$L2:
    lbu     $3,_svm_cur+14
    #nop
    sltu    $2,$3,64
    .set    noreorder
    .set macro
    beq     $2,$0,$L3
    mult    $6,$3
    .set    macro
    .set    reorder

    mflo    $2
    #nop
    li      $3,0x04100000           # 68157440
    ori     $3,$3,0x4105
    multu   $2,$3
    move    $6,$7
    mfhi    $3
    #nop
    #nop
    subu    $2,$2,$3
    srl     $2,$2,1
    addu    $3,$3,$2
    .set    noreorder
    .set macro
    j       $L4
    srl     $5,$3,5
    .set    macro
    .set    reorder

$L3:
    li      $2,0x0000007f           # 127
    subu    $2,$2,$3
    mult    $7,$2
    mflo    $2
    #nop
    li      $3,0x04100000           # 68157440
    ori     $3,$3,0x4105
    multu   $2,$3
    move    $5,$6
    mfhi    $3
    #nop
    #nop
    subu    $2,$2,$3
    srl     $2,$2,1
    addu    $3,$3,$2
    srl     $6,$3,5
$L4:
    lbu     $3,_svm_cur+11
    #nop
    sltu    $2,$3,64
    .set    noreorder
    .set macro
    beq     $2,$0,$L5
    mult    $5,$3
    .set    macro
    .set    reorder

    mflo    $2
    #nop
    li      $3,0x04100000           # 68157440
    ori     $3,$3,0x4105
    multu   $2,$3
    mfhi    $3
    #nop
    #nop
    subu    $2,$2,$3
    srl     $2,$2,1
    addu    $3,$3,$2
    .set    noreorder
    .set macro
    j       $L6
    srl     $5,$3,5
    .set    macro
    .set    reorder

$L5:
    li      $2,0x0000007f           # 127
    subu    $2,$2,$3
    mult    $6,$2
    mflo    $2
    #nop
    li      $3,0x04100000           # 68157440
    ori     $3,$3,0x4105
    multu   $2,$3
    mfhi    $3
    #nop
    #nop
    subu    $2,$2,$3
    srl     $2,$2,1
    addu    $3,$3,$2
    srl     $6,$3,5
$L6:
    lbu     $3,_svm_cur+5
    #nop
    sltu    $2,$3,64
    .set    noreorder
    .set macro
    beq     $2,$0,$L7
    mult    $5,$3
    .set    macro
    .set    reorder

    mflo    $2
    #nop
    li      $3,0x04100000           # 68157440
    ori     $3,$3,0x4105
    multu   $2,$3
    mfhi    $3
    #nop
    #nop
    subu    $2,$2,$3
    srl     $2,$2,1
    addu    $3,$3,$2
    .set    noreorder
    .set macro
    j       $L8
    srl     $5,$3,5
    .set    macro
    .set    reorder

$L7:
    li      $2,0x0000007f           # 127
    subu    $2,$2,$3
    mult    $6,$2
    mflo    $2
    #nop
    li      $3,0x04100000           # 68157440
    ori     $3,$3,0x4105
    multu   $2,$3
    mfhi    $3
    #nop
    #nop
    subu    $2,$2,$3
    srl     $2,$2,1
    addu    $3,$3,$2
    srl     $6,$3,5
$L8:
    lh      $3,_svm_stereo_mono
    li      $2,0x00000001           # 1
    .set    noreorder
    .set macro
    bne     $3,$2,$L9
    sltu    $2,$6,$5
    .set    macro
    .set    reorder

    beq     $2,$0,$L10
    .set    noreorder
    .set macro
    j       $L9
    move    $6,$5
    .set    macro
    .set    reorder

$L10:
    move    $5,$6
$L9:
    lh      $3,_svm_cur+22
    li      $2,0x00000021           # 33
    .set    noreorder
    .set macro
    beq     $3,$2,$L12
    li      $2,0x00040000           # 262144
    .set    macro
    .set    reorder

    mult    $6,$6
    mflo    $4
    #nop
    #nop
    mult    $5,$5
    mflo    $5
    #nop
    ori     $2,$2,0x0011
    multu   $4,$2
    mfhi    $3
    #nop
    #nop
    multu   $5,$2
    subu    $4,$4,$3
    srl     $4,$4,1
    addu    $3,$3,$4
    srl     $6,$3,13
    mfhi    $2
    #nop
    #nop
    subu    $5,$5,$2
    srl     $5,$5,1
    addu    $2,$2,$5
    srl     $5,$2,13
$L12:
    andi    $3,$9,0xffff
    sll     $3,$3,1
    la      $4,_svm_sreg_buf+4
    addu    $2,$4,-4
    addu    $2,$3,$2
    addu    $4,$4,-2
    sh      $8,_svm_sreg_buf+4($3)
    addu    $3,$3,$4
    sh      $6,0($2)
    sh      $5,0($3)
    lh      $3,_svm_cur+26
    #nop
    lbu     $2,_svm_sreg_dirty($3)
    #nop
    ori     $2,$2,0x0007
    sb      $2,_svm_sreg_dirty($3)
    lh      $3,_svm_cur+26
    #nop
    sll     $2,$3,3
    subu    $2,$2,$3
    sll     $2,$2,2
    subu    $2,$2,$3
    sll     $2,$2,1
    sh      $8,_svm_voice+4($2)
    lh      $3,_svm_cur+26
    #nop
    slt     $2,$3,16
    .set    noreorder
    .set macro
    beq     $2,$0,$L13
    li      $2,0x00000001           # 1
    .set    macro
    .set    reorder

    sll     $6,$2,$3
    .set    noreorder
    .set macro
    j       $L14
    move    $5,$0
    .set    macro
    .set    reorder

$L13:
    move    $6,$0
    addu    $3,$3,-16
    sll     $5,$2,$3
$L14:
    lbu     $2,_svm_cur+20
    #nop
    andi    $2,$2,0x0004
    .set    noreorder
    .set macro
    beq     $2,$0,$L15
    nor     $3,$0,$6
    .set    macro
    .set    reorder

    lhu     $2,_svm_orev1
    lhu     $3,_svm_orev2
    or      $2,$2,$6
    or      $3,$3,$5
    sh      $2,_svm_orev1
    sh      $3,_svm_orev2
    j       $L16
$L15:
    lhu     $2,_svm_orev1
    #nop
    and     $2,$2,$3
    sh      $2,_svm_orev1
    lhu     $2,_svm_orev2
    nor     $3,$0,$5
    and     $2,$2,$3
    sh      $2,_svm_orev2
$L16:
    lhu     $3,_svm_okon1
    lhu     $4,_svm_okon2
    lhu     $2,_svm_okof1
    or      $3,$3,$6
    sh      $3,_svm_okon1
    nor     $3,$0,$3
    and     $2,$2,$3
    sh      $2,_svm_okof1
    lhu     $2,_svm_okof2
    or      $4,$4,$5
    sh      $4,_svm_okon2
    nor     $4,$0,$4
    and     $2,$2,$4
    sh      $2,_svm_okof2
    addu    $sp,$sp,16
    j       $31
    .end    _SsVmKeyOnNow
