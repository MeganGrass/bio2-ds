# PADIF.S - LIBPAD member PADIF: the pad polling state table padIntFunc and its five states (SLUS-00748)
# Resident Evil 2 (SLUS-00748) decompilation
# Assembled with ASPSX 2.56 (-G0); replaces the PADIF member of LIBPAD at its archive position.
#
# PADMAIN's vsync handler steps each port through _padPortStep, which calls padIntFunc[_padSioState++], one state
# per call. A state sends the next byte of the polling packet (padState4: all the remaining bytes) with _padSioRW /
# _padSioRW2 and returns >= 0 on success or a negative code, which _padPortStep passes to _padFuncNextPort:
# -2 / -20 (the byte could not be exchanged, from _padSioRW2 / _padSioRW), -3 (no acknowledge, _padClrIntSio0 timed
# out), -9 (a reply that does not fit the protocol).
#
#   state  routine    job
#     0    padState0  SendAuto on the channel, start the packet (0x01 address byte)
#     1    padState1  light-gun hook, auto-info of ports A and B, command byte (0x42, or the port's mode byte)
#     2    padState2  auto-info of ports C and D, second command byte (multitap select); the id byte it returns
#                     gives padByteCount
#     3    padState3  next byte out; the byte returned must be 0x5A or 0
#     4    padState4  multitap preamble, bookkeeping for the other channel, the remaining bytes; the reply to the
#                     last byte is read straight from the SIO0 data register
#
# Only padIntFunc is exported; padByteCount, padData and padSendFlag are file-local. _padFunc*, _padSioChan,
# _padChanStart, _padGunExec, _padModeMtap, _padInfoDir and _padFixResult are defined by PADMAIN.
#
# Why assembly: many branch delay slots hold a store, a load or the release of the stack frame. The 4.0 compiler
# writes the release as its own instruction and ASPSX 2.56 never fills a delay slot, so C source does not give this code.
#
# Source conventions (ASPSX 2.56; sdklibbuild gives it a CRLF copy)
#   - Registers are numeric except $sp: $1 at, $2-$3 v0-v1, $4-$5 a0-a1, $16-$21 s0-s5, $31 ra.
#   - Branch delay slots are written out under .set noreorder; the instruction in a slot is indented two extra spaces.
#   - "lw $2,sym", "sw $2,sym" and "la $3,sym" are assembler macros (lui + lw, lui $at + sw, lui + addiu), each half
#     with its own relocation.
#   - The two "--padByteCount" tests of padState4 keep the lui before the branch with the store in its delay slot.
#     ASPSX 2.56 has no %hi / %lo and rejects a .word as a delay-slot instruction, so the lui uses the hi expression
#     and the branch and the store are .word values (branch offset from the labels, low half of the address of
#     padByteCount from the linker). These four words are the only instructions not written as mnemonics.

    .set    noreorder

# pad channel record passed in $a0 (only the fields PADIF uses)
    .equ    CH_INFO,0x0c                # char *info: port info records of the channel (ports A..D)
    .equ    CH_MODE,0x36                # u_char mode: command byte of the port, 0 = plain poll (sent as 0x42)
    .equ    CH_RX,0x3c                  # u_char *rx: receive buffer of the packet
    .equ    CH_RXCNT,0x44               # u_char: next index into rx (rxPos in PADMAIN), 0xFF after the first byte
    .equ    INFO_SIZE,240               # size of one info record

# padState0: SendAuto on the channel (result in padSendFlag), then _padSioRW(p, -2) puts the 0x01 address byte on
# the line. $16 (s0) = p.
    .text
padState0:
    addiu   $sp,$sp,-24
    sw      $16,16($sp)
    lw      $2,_padFuncSendAuto         # $v0 = the SendAuto routine of the port flavour
    sw      $31,20($sp)
    jalr    $2                          # (*_padFuncSendAuto)(p)
      move  $16,$4                      # $s0 = p
    move    $4,$16                      # $a0 = p
    sw      $2,padSendFlag              # padSendFlag = result
    jal     _padSioRW                   # return _padSioRW(p, -2)
      li    $5,-2                       # -2 = start of packet
    lw      $31,20($sp)
    lw      $16,16($sp)
    jr      $31
      addiu $sp,$sp,24

# padState1: light-gun hook (first channel of the cycle, when _padGunExec is set), auto-info of ports A and B when
# padSendFlag is set, then _padSioRW2 with the command byte: p->mode, or 0x42 (poll) when it is 0. The loads of
# _padSioChan and _padChanStart are scheduled ahead of the frame setup. $16 (s0) = p.
padState1:
    lw      $3,_padSioChan              # $v1 = _padSioChan
    lw      $2,_padChanStart            # $v0 = _padChanStart
    addiu   $sp,$sp,-24
    sw      $16,16($sp)
    move    $16,$4                      # $s0 = p
    bne     $3,$2,padState1_auto        # not the first channel of the cycle: no gun handling
      sw    $31,20($sp)
    lw      $2,_padGunExec              # $v0 = _padGunExec
    nop
    beq     $2,$0,padState1_auto        # no gun active
      nop
    lw      $2,_padFuncGetGunPos        # (*_padFuncGetGunPos)()
    nop
    jalr    $2
      nop
    lw      $2,_padFuncSetGunPort       # (*_padFuncSetGunPort)()
    nop
    jalr    $2
      nop
padState1_auto:         # auto-info of ports A and B
    lw      $2,padSendFlag              # if (padSendFlag) ...
    nop
    beq     $2,$0,padState1_cmd         # ... else skip the auto-info
      nop
    lw      $4,CH_INFO($16)             # (*_padFuncSendAuto)(p->info)
    lw      $2,_padFuncSendAuto
    nop
    jalr    $2
      nop
    lw      $4,CH_INFO($16)             # (*_padFuncSendAuto)(p->info + INFO_SIZE)
    lw      $2,_padFuncSendAuto
    nop
    jalr    $2
      addiu $4,$4,INFO_SIZE             # $a0 = p->info + 240
padState1_cmd:          # command byte
    lbu     $2,CH_MODE($16)             # $v0 = p->mode (tested here ...)
    nop
    bne     $2,$0,padState1_modeByte    # nonzero: the mode byte is the command
      move  $4,$16                      # $a0 = p
    j       padState1_send              # zero: the command is 0x42
      li    $5,0x42                     # $a1 = 0x42 (poll)
padState1_modeByte:
    lbu     $5,CH_MODE($16)             # $a1 = p->mode (... and read a second time)
padState1_send:
    jal     _padSioRW2                  # return _padSioRW2(p, command)
      nop
    lw      $31,20($sp)
    lw      $16,16($sp)
    jr      $31
      addiu $sp,$sp,24

# padState2: auto-info of ports C and D when padSendFlag is set, then _padSioRW2(p, p->mode == 0 ? _padModeMtap : 0)
# returns the id byte r. r < 0 is returned as is; a high nibble of 0 returns -9; otherwise padByteCount is
# (r & 0xf) * 2, or 32 for nibble 0. padSendFlag is loaded ahead of the frame setup. $16 (s0) = p.
padState2:
    lw      $2,padSendFlag              # $v0 = padSendFlag
    addiu   $sp,$sp,-24
    sw      $16,16($sp)
    move    $16,$4                      # $s0 = p
    beq     $2,$0,padState2_probe       # padSendFlag == 0: no auto-info
      sw    $31,20($sp)
    lw      $4,CH_INFO($16)             # (*_padFuncSendAuto)(p->info + 2 * INFO_SIZE)
    lw      $2,_padFuncSendAuto
    nop
    jalr    $2
      addiu $4,$4,INFO_SIZE*2           # $a0 = p->info + 480
    lw      $4,CH_INFO($16)             # (*_padFuncSendAuto)(p->info + 3 * INFO_SIZE)
    lw      $2,_padFuncSendAuto
    nop
    jalr    $2
      addiu $4,$4,INFO_SIZE*3           # $a0 = p->info + 720
padState2_probe:        # second command byte
    lbu     $2,CH_MODE($16)             # $v0 = p->mode
    nop
    bne     $2,$0,padState2_send        # mode != 0: the second byte is 0
      move  $5,$0                       # $a1 = 0
    lw      $5,_padModeMtap             # mode == 0: $a1 = _padModeMtap
padState2_send:
    jal     _padSioRW2                  # r = _padSioRW2(p, $a1)
      move  $4,$16                      # $a0 = p
    move    $3,$2                       # $v1 = r
    bltz    $3,padState2_ret            # r < 0: return r
      nop
    andi    $2,$3,0xf0                  # high nibble of the id byte
    bne     $2,$0,padState2_count
      andi  $2,$3,0xf                   # $v0 = low nibble
    j       padState2_ret               # high nibble 0: return -9
      li    $2,-9                       # $v0 = -9
padState2_count:        # byte count from the id byte
    sll     $2,$2,1                     # low nibble * 2 = number of bytes
    sw      $2,padByteCount             # padByteCount = bytes
    bne     $2,$0,padState2_ret         # count != 0: done, return 0
      move  $2,$0                       # $v0 = 0
    li      $2,32                       # nibble 0: 32 bytes
    sw      $2,padByteCount
    move    $2,$0                       # return 0
padState2_ret:
    lw      $31,20($sp)
    lw      $16,16($sp)
    jr      $31
      addiu $sp,$sp,24

# padState3: sends the next byte, (*_padFuncGetTxd)(p, mtap), with _padSioRW2; mtap is 1 when the first received
# byte has id nibble 8 and p->mode is 0. The byte returned must be 0x5A or 0, any other non-negative value
# returns -9. The nibble is shifted with srl here, padState4 uses sra for the same test. $16 (s0) = p.
padState3:
    addiu   $sp,$sp,-24
    sw      $16,16($sp)
    move    $16,$4                      # $s0 = p
    sw      $31,20($sp)
    lw      $2,CH_RX($16)               # $v0 = p->rx
    nop
    lbu     $2,0($2)                    # $v0 = *p->rx
    li      $3,8                        # $v1 = 8
    srl     $2,$2,4                     # $v0 = *p->rx >> 4
    bne     $2,$3,padState3_send        # not a multitap id
      move  $5,$0                       # mtap = 0
    lbu     $2,CH_MODE($16)             # $v0 = p->mode
    nop
    sltiu   $5,$2,1                     # mtap = (p->mode == 0)
padState3_send:
    lw      $2,_padFuncGetTxd           # $v0 = _padFuncGetTxd
    nop
    jalr    $2                          # byte = (*_padFuncGetTxd)(p, mtap)
      move  $4,$16                      # $a0 = p
    move    $4,$16                      # $a0 = p
    jal     _padSioRW2                  # r = _padSioRW2(p, byte & 0xff)
      andi  $5,$2,0xff                  # $a1 = byte & 0xff
    move    $3,$2                       # $v1 = r
    li      $2,0x5a                     # $v0 = 0x5a
    beq     $3,$2,padState3_ret         # r == 0x5a: return r
      move  $2,$3                       # $v0 = r
    beq     $3,$0,padState3_ret         # r == 0: return r
      nop
    bgez    $3,padState3_ret            # any other r >= 0: return -9
      li    $2,-9                       # $v0 = -9
    move    $2,$3                       # r < 0: return r
padState3_ret:
    lw      $31,20($sp)
    lw      $16,16($sp)
    jr      $31
      addiu $sp,$sp,24

# padState4: multitap preamble, bookkeeping for the other channel (_padFixResult), the remaining bytes of the packet,
# then the reply to the last byte is read straight from the SIO0 data register into p->rx and _padFuncNextPort(0)
# is called. Returns -3 when an acknowledge is missing.
# Registers: $17 (s1) = p, $20 (s4) = mtap, $16 (s0) = i, later the _padFixResult pointer, $18 (s2) = off, later
# chan * INFO_SIZE, $19 (s3) = cur (a port info pointer), $21 (s5) = 3; $4 (a0) is chan for a moment, then st.
padState4:
    addiu   $sp,$sp,-48
    sw      $17,20($sp)
    move    $17,$4                      # $s1 = p
    lw      $2,_padFuncCurrLimit        # $v0 = _padFuncCurrLimit
    sw      $31,40($sp)
    sw      $21,36($sp)
    sw      $20,32($sp)
    sw      $19,28($sp)
    sw      $18,24($sp)
    jalr    $2                          # (*_padFuncCurrLimit)(p), p is still in $a0
      sw    $16,16($sp)
    lw      $2,_padModeMtap             # if (_padModeMtap) ...
    nop
    beq     $2,$0,padState4_mtapTest    # ... else mtap stays 0
      move  $20,$0                      # mtap = 0
    lw      $2,CH_RX($17)               # $v0 = p->rx
    nop
    lbu     $2,0($2)                    # $v0 = *p->rx
    li      $3,8                        # $v1 = 8
    sra     $2,$2,4                     # $v0 = *p->rx >> 4
    bne     $2,$3,padState4_mtapTest    # not a multitap id
      nop
    lbu     $2,CH_MODE($17)             # $v0 = p->mode
    nop
    sltiu   $20,$2,1                    # mtap = (p->mode == 0)
padState4_mtapTest:     # multitap preamble if mtap
    beq     $20,$0,padState4_ports      # no multitap: skip the preamble
      nop
    li      $16,-1                      # i = -1
    li      $18,-INFO_SIZE              # off = -INFO_SIZE
padState4_mtapLoop:
    lw      $2,padByteCount             # $v0 = padByteCount
    nop
    addiu   $2,$2,-1                    # $v0 = padByteCount - 1
    # --padByteCount with the store in the branch delay slot: lui, branch and store (.word values, see the header)
    .set    noat
    lui     $1,((padByteCount+0x8000)>>16)  # $at = hi(padByteCount)
padState4_mtapCountBr:
    .word   0x18400000|(((padState4_ports-padState4_mtapCountBr-4)>>2)&0xffff)  # blez $v0,padState4_ports
    .word   0xac220000|(padByteCount&0xffff)  # sw $v0,lo(padByteCount)($at), in the delay slot of the blez
    .set    at
    bltz    $16,padState4_mtapSend      # i < 0: no CurrLimit for the first byte
      nop
    lw      $4,CH_INFO($17)             # (*_padFuncCurrLimit)(p->info + off)
    lw      $2,_padFuncCurrLimit
    nop
    jalr    $2
      addu  $4,$4,$18                   # $a0 = p->info + off
padState4_mtapSend:
    move    $4,$17                      # $a0 = p
    lw      $2,_padFuncGetTxd           # (*_padFuncGetTxd)(p, 1)
    nop
    jalr    $2
      li    $5,1                        # $a1 = 1
    move    $4,$17                      # $a0 = p
    jal     _padSioRW2                  # r = _padSioRW2(p, byte & 0xff)
      andi  $5,$2,0xff                  # $a1 = byte & 0xff
    bltz    $2,padState4_ret            # r < 0: return r
      nop
    jal     setRC2wait                  # setRC2wait(60)
      li    $4,60                       # $a0 = 60
    jal     _padClrIntSio0              # ok = _padClrIntSio0()
      nop
    beq     $2,$0,padState4_noAck       # no acknowledge: return -3
      addiu $16,$16,1                   # i++
    slti    $2,$16,4                    # i < 4: next byte
    bne     $2,$0,padState4_mtapLoop
      addiu $18,$18,INFO_SIZE           # off += INFO_SIZE
padState4_ports:        # bookkeeping for the other channel while padByteCount > 1
    lw      $3,_padSioChan              # $v1 = _padSioChan
    lw      $2,padByteCount             # $v0 = padByteCount
    nop
    slti    $2,$2,2                     # padByteCount < 2: on to the last loop
    bne     $2,$0,padState4_lastTest
      sltiu $4,$3,1                     # chan = (_padSioChan == 0)
    la      $3,_padFixResult            # $v1 = &_padFixResult[0]
    sll     $2,$4,2                     # $v0 = chan * 4
    addu    $16,$2,$3                   # $s0 = fix = &_padFixResult[chan]
    sll     $2,$4,4                     # $v0 = chan * 16
    subu    $2,$2,$4                    # $v0 = chan * 15
    sll     $18,$2,4                    # $s2 = chan * 240 = chan * INFO_SIZE
    li      $21,3                       # $s5 = 3
padState4_portLoop:
    lw      $4,0($16)                   # $a0 = st = *fix
    nop
    bltz    $4,padState4_lastTest       # st < 0: leave the loop
      nop
    blez    $4,padState4_portSt         # st == 0: no RecvAuto for a port record
      sll   $2,$4,4                     # $v0 = st * 16
    lw      $3,_padInfoDir              # $v1 = _padInfoDir
    subu    $2,$2,$4                    # $v0 = st * 15
    addu    $3,$18,$3                   # $v1 = _padInfoDir + chan * INFO_SIZE
    lw      $3,CH_INFO($3)              # $v1 = the info pointer of that record
    sll     $2,$2,4                     # $v0 = st * 240
    addu    $3,$3,$2                    # $v1 = info + st * INFO_SIZE
    addiu   $19,$3,-INFO_SIZE           # $s3 = cur = info + (st - 1) * INFO_SIZE
    lw      $2,_padFuncRecvAuto         # (*_padFuncRecvAuto)(cur)
    nop
    jalr    $2
      move  $4,$19                      # $a0 = cur
padState4_portSt:       # second look at st
    lw      $3,0($16)                   # $v1 = st = *fix (read again)
    nop
    beq     $3,$21,padState4_portSt3    # st == 3
      nop
    slti    $2,$3,4
    beq     $2,$0,padState4_portSt4     # st >= 4
      slti  $2,$3,2                     # $v0 = (st < 2)
    beq     $2,$0,padState4_portSend    # 2 <= st < 4, i.e. st == 2: nothing to change
      move  $4,$17                      # $a0 = p
    bltz    $3,padState4_portSend       # st < 0: nothing to change
      nop
    j       padState4_portSt01          # st is 0 or 1
      nop
padState4_portSt4:      # st >= 4
    li      $2,4
    bne     $3,$2,padState4_portSend    # st > 4: nothing to change
      move  $4,$17                      # $a0 = p
    j       padState4_portSend          # st == 4: *fix = 3
      sw    $21,0($16)                  # *fix = 3
padState4_portSt3:      # st == 3
    lw      $2,_padFuncRecvAuto         # (*_padFuncRecvAuto)(cur - INFO_SIZE)
    nop
    jalr    $2
      addiu $4,$19,-INFO_SIZE           # $a0 = cur - 240
    j       padState4_portStore         # *fix = 1
      li    $2,1                        # v = 1
padState4_portSt01:     # st is 0 or 1
    lw      $2,_padInfoDir              # cur = _padInfoDir + chan * INFO_SIZE
    nop
    addu    $19,$2,$18
    lw      $2,_padFuncRecvAuto         # (*_padFuncRecvAuto)(cur)
    nop
    jalr    $2
      move  $4,$19                      # $a0 = cur
    lw      $2,_padFuncClrCmdNo         # (*_padFuncClrCmdNo)(cur)
    nop
    jalr    $2
      move  $4,$19                      # $a0 = cur
    li      $2,-1                       # v = -1
padState4_portStore:
    sw      $2,0($16)                   # *fix = v
    move    $4,$17                      # $a0 = p
padState4_portSend:     # one byte for this port
    lw      $2,_padFuncGetTxd           # (*_padFuncGetTxd)(p, mtap)
    nop
    jalr    $2
      move  $5,$20                      # $a1 = mtap
    move    $4,$17                      # $a0 = p
    jal     _padSioRW                   # r = _padSioRW(p, byte & 0xff)
      andi  $5,$2,0xff                  # $a1 = byte & 0xff
    bltz    $2,padState4_ret            # r < 0: return r
      nop
    jal     setRC2wait                  # setRC2wait(60)
      li    $4,60                       # $a0 = 60
    jal     _padClrIntSio0
      nop
    bne     $2,$0,padState4_portNext    # acknowledged
      nop
padState4_noAck:        # shared "return -3"
    j       padState4_ret               # no acknowledge: return -3
      li    $2,-3                       # $v0 = -3
padState4_portNext:
    lw      $2,padByteCount             # padByteCount--
    nop
    addiu   $2,$2,-1
    sw      $2,padByteCount
    slti    $2,$2,2                     # padByteCount >= 2: next round
    beq     $2,$0,padState4_portLoop
      nop
    j       padState4_lastTest          # otherwise on to the last loop
      nop
padState4_lastBody:     # one byte of the last loop
    move    $4,$17                      # $a0 = p
    lw      $2,_padFuncGetTxd           # (*_padFuncGetTxd)(p, mtap)
    nop
    jalr    $2
      move  $5,$20                      # $a1 = mtap
    move    $4,$17                      # $a0 = p
    jal     _padSioRW                   # r = _padSioRW(p, byte & 0xff)
      andi  $5,$2,0xff                  # $a1 = byte & 0xff
    bltz    $2,padState4_ret            # r < 0: return r
      nop
    jal     setRC2wait                  # setRC2wait(60)
      li    $4,60                       # $a0 = 60
    jal     _padClrIntSio0
      nop
    beq     $2,$0,padState4_ret         # no acknowledge: return -3
      li    $2,-3                       # $v0 = -3
padState4_lastTest:     # while (--padByteCount > 0)
    lw      $2,padByteCount             # $v0 = padByteCount
    nop
    addiu   $2,$2,-1                    # $v0 = padByteCount - 1
    # same arrangement for the branch back to padState4_lastBody
    .set    noat
    lui     $1,((padByteCount+0x8000)>>16)  # $at = hi(padByteCount)
padState4_lastCountBr:
    .word   0x1c400000|(((padState4_lastBody-padState4_lastCountBr-4)>>2)&0xffff)  # bgtz $v0,padState4_lastBody
    .word   0xac220000|(padByteCount&0xffff)  # sw $v0,lo(padByteCount)($at), in the delay slot of the bgtz
    .set    at
    jal     _padWaitRXready             # wait until the receiver holds the last byte
      nop
    lbu     $3,CH_RXCNT($17)            # $v1 = c = p->rxcnt
    nop
    addiu   $2,$3,1
    sb      $2,CH_RXCNT($17)            # p->rxcnt = c + 1
    lw      $2,padData                  # $v0 = padData (the SIO0 data register)
    lw      $4,CH_RX($17)               # $a0 = p->rx
    lbu     $2,0($2)                    # $v0 = *padData
    addu    $3,$3,$4                    # $v1 = &p->rx[c]
    sb      $2,0($3)                    # p->rx[c] = *padData
    lw      $2,_padFuncNextPort         # $v0 = _padFuncNextPort
    nop
    jalr    $2                          # (*_padFuncNextPort)(0)
      move  $4,$0                       # $a0 = 0
    move    $2,$0                       # return 0
padState4_ret:
    lw      $31,40($sp)
    lw      $21,36($sp)
    lw      $20,32($sp)
    lw      $19,28($sp)
    lw      $18,24($sp)
    lw      $17,20($sp)
    lw      $16,16($sp)
    jr      $31
      addiu $sp,$sp,48

    .data
padByteCount:           # bytes of the packet still to move: set by padState2, counted down by padState4
    .word   0
padData:                # pointer to the SIO0 data register (JOY_DATA)
    .word   0x1f801040
padSendFlag:            # result of SendAuto in padState0, tested by padState1 and padState2
    .word   0
    .globl  padIntFunc
padIntFunc:             # state table indexed by _padSioState; the only exported symbol
    .word   padState0
    .word   padState1
    .word   padState2
    .word   padState3
    .word   padState4
