; NORAlite Shift-and-Add Multiplication & ALU Test
; Exercises: LUI, ADDI, ANDI, ADD, SLLI, SRLI, SRAI, BEQ, JAL, and Integer Debug MMIO
;
; Register Map:
;   s0 = MMIO base address (0x1000_0000)
;   a0 = multiplicand (A, shifted left each step)
;   a1 = multiplier   (B, shifted right each step)
;   a2 = product      (running accumulator)
;   t0 = scratch bit  (B & 1) / signed test value (-16)
;   t1 = arithmetic shift result (-16 >> 2 = -4)
;   t2 = logical shift result (-16 >>> 2 = 0x3ffffffc)

main:
    ; Load MMIO base address (0x10000000) into s0 (x8)
    lui  s0, 0x10000

    ; Initialize operands for 13 * 7 = 91
    addi a0, zero, 13       ; multiplicand A = 13
    addi a1, zero, 7        ; multiplier B = 7
    addi a2, zero, 0        ; running product = 0

mul_loop:
    beq  a1, zero, mul_done ; exit once multiplier reaches 0
    andi t0, a1, 1          ; extract lowest bit of multiplier (B & 1)
    beq  t0, zero, skip_add ; skip addition if bit is 0
    add  a2, a2, a0         ; product += shifted multiplicand

skip_add:
    slli a0, a0, 1          ; double multiplicand (A <<= 1)
    srli a1, a1, 1          ; advance to next bit of multiplier (B >>= 1)
    jal  zero, mul_loop     ; repeat loop

mul_done:
    ; Write final product (91) to Integer Debug MMIO (0x1000_0004)
    sw   a2, 4(s0)

    ; Verify barrel shifter sign-extension: SRAI vs. SRLI on -16 (0xfffffff0)
    addi t0, zero, -16      ; load twos-complement -16
    srai t1, t0, 2          ; arithmetic right shift by 2 -> -4 (0xfffffffc)
    sw   t1, 4(s0)          ; print -4 to Integer Debug MMIO
    srli t2, t0, 2          ; logical right shift by 2 -> 1073741820 (0x3ffffffc)
    sw   t2, 4(s0)          ; print 1073741820 to Integer Debug MMIO

    ; Trigger System Halt MMIO (0x1000_0008)
    addi t0, zero, 1
    sb   t0, 8(s0)

halt_spin:
    jal  zero, halt_spin
