; NORAlite Recursive Fibonacci Test
; Exercises: LUI, ADDI, ADD, BLT, SW, LW, JAL, JALR, recursive stack frames, and MMIO
;
; Register Map:
;   sp = Stack pointer (initialized to top of Data RAM: 0x0000_4000)
;   s0 = MMIO base address (0x1000_0000)
;   s1 = Callee-saved temp holding n across recursive calls
;   s2 = Callee-saved temp holding fib(n - 1) across second recursive call
;   a0 = Input n / return value fib(n)
;   t0 = Base-case threshold (2) / halt signal

main:
    ; Initialize stack pointer to top of 16 KB Data RAM (0x0000_4000)
    lui  sp, 0x4

    ; Load MMIO base address (0x10000000) into s0 (x8)
    lui  s0, 0x10000

    ; Compute fib(7) = 13 and print to Integer Debug MMIO (0x1000_0004)
    addi a0, zero, 7        ; arg 1: n = 7
    jal  ra, fib            ; call fib(7) -> returns 13 in a0
    sw   a0, 4(s0)          ; print 13 to Integer Debug MMIO

    ; Trigger System Halt MMIO (0x1000_0008)
    addi t0, zero, 1
    sb   t0, 8(s0)

halt_spin:
    jal  zero, halt_spin


; Function: fib(a0 = n) -> a0 = fib(n)
; Recursive function: pushes a new 16-byte stack frame per recursion depth
;
fib:
    ; Base case: if n < 2, a0 already holds fib(n) (0 or 1), return immediately
    addi t0, zero, 2
    blt  a0, t0, fib_base

    ; Prologue: allocate 16-byte stack frame and save ra, s1, s2
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s1, 8(sp)
    sw   s2, 4(sp)

    ; Preserve n in callee-saved s1
    add  s1, zero, a0

    ; First recursive call: fib(n - 1)
    addi a0, s1, -1         ; set arg 1 = n - 1
    jal  ra, fib            ; call fib(n - 1) -> result in a0
    add  s2, zero, a0       ; save fib(n - 1) in callee-saved s2

    ; Second recursive call: fib(n - 2)
    addi a0, s1, -2         ; set arg 1 = n - 2
    jal  ra, fib            ; call fib(n - 2) -> result in a0

    ; Sum both results into return register a0
    add  a0, a0, s2         ; a0 = fib(n - 2) + fib(n - 1)

    ; Epilogue: restore ra, s1, s2, free stack frame, and return
    lw   ra, 12(sp)
    lw   s1, 8(sp)
    lw   s2, 4(sp)
    addi sp, sp, 16
    jalr zero, 0(ra)

fib_base:
    jalr zero, 0(ra)        ; return base-case result in a0
