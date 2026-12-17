; NORAlite Calling Convention & Stack Frame Test
; Exercises: LUI, ADDI, ADD, SW, LW, JAL, JALR, stack frames (sp/ra/s1/s2), and MMIO
;
; Register Map:
;   sp = Stack pointer (initialized to top of Data RAM: 0x0000_4000)
;   s0 = MMIO base address (0x1000_0000)
;   s1 = Callee-saved temp holding second argument (b) across calls
;   s2 = Callee-saved temp holding first square (a * a) across second call
;   a0 = First function argument / return value
;   a1 = Second function argument
;   t0 = Scratch bit (B & 1) / halt signal
;   t1 = Running product accumulator inside multiply

main:
    ; Initialize stack pointer to top of 16 KB Data RAM (0x0000_4000)
    lui  sp, 0x4

    ; Load MMIO base address (0x10000000) into s0 (x8)
    lui  s0, 0x10000

    ; Load arguments a = 3, b = 4 and call sum_of_squares(3, 4)
    addi a0, zero, 3        ; arg 1: a = 3
    addi a1, zero, 4        ; arg 2: b = 4
    jal  ra, sum_of_squares ; call sum_of_squares(3, 4) -> returns 25 in a0

    ; Print returned result (25) to Integer Debug MMIO (0x1000_0004)
    sw   a0, 4(s0)

    ; Trigger System Halt MMIO (0x1000_0008)
    addi t0, zero, 1
    sb   t0, 8(s0)

halt_spin:
    jal  zero, halt_spin


; Function: sum_of_squares(a0 = a, a1 = b) -> a0 = (a * a) + (b * b)
; Non-leaf function: saves ra, s1, and s2 on the stack before calling multiply
; 
sum_of_squares:
    ; Prologue: allocate 16-byte stack frame and save ra, s1, s2
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s1, 8(sp)
    sw   s2, 4(sp)

    ; Compute a * a
    add  s1, zero, a1       ; preserve b (a1) in callee-saved s1
    add  a1, zero, a0       ; set arg 2 = a so a0=a, a1=a
    jal  ra, multiply       ; call multiply(a, a) -> result in a0
    add  s2, zero, a0       ; save (a * a) in callee-saved s2

    ; Compute b * b
    add  a0, zero, s1       ; set arg 1 = b
    add  a1, zero, s1       ; set arg 2 = b
    jal  ra, multiply       ; call multiply(b, b) -> result in a0

    ; Sum both squares into return register a0
    add  a0, s2, a0         ; a0 = (a * a) + (b * b)

    ; Epilogue: restore s2, s1, ra, free stack frame, and return
    lw   ra, 12(sp)
    lw   s1, 8(sp)
    lw   s2, 4(sp)
    addi sp, sp, 16
    jalr zero, 0(ra)


; Function: multiply(a0 = multiplicand, a1 = multiplier) -> a0 = a0 * a1
; Leaf function: uses only temporary registers (t0, t1), no stack needed
; 
multiply:
    addi t1, zero, 0        ; running product = 0

mul_loop:
    beq  a1, zero, mul_done ; exit loop once multiplier reaches 0
    andi t0, a1, 1          ; extract lowest bit of multiplier (B & 1)
    beq  t0, zero, skip_add ; skip addition if bit is 0
    add  t1, t1, a0         ; product += shifted multiplicand

skip_add:
    slli a0, a0, 1          ; double multiplicand (A <<= 1)
    srli a1, a1, 1          ; advance to next bit of multiplier (B >>= 1)
    jal  zero, mul_loop     ; repeat loop

mul_done:
    add  a0, zero, t1       ; move final product into return register a0
    jalr zero, 0(ra)        ; return to caller
