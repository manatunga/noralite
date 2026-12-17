; NORAlite Data RAM String Loop Hello World
; Exercises: LUI, ADDI, SB, LBU, BEQ, JAL, and MMIO peripherals (UART TX & System Halt)

main:
    ; Load MMIO base address (0x10000000) into s0 (x8)
    lui  s0, 0x10000

    ; Set Data RAM base pointer (0x0000_0000) in s1 (x9)
    addi s1, zero, 0

    ; Store null-terminated "Hello, World!\n" into Data RAM byte-by-byte
    addi t0, zero, 72       ; 'H'
    sb   t0, 0(s1)
    addi t0, zero, 101      ; 'e'
    sb   t0, 1(s1)
    addi t0, zero, 108      ; 'l'
    sb   t0, 2(s1)
    addi t0, zero, 108      ; 'l'
    sb   t0, 3(s1)
    addi t0, zero, 111      ; 'o'
    sb   t0, 4(s1)
    addi t0, zero, 44       ; ','
    sb   t0, 5(s1)
    addi t0, zero, 32       ; ' '
    sb   t0, 6(s1)
    addi t0, zero, 87       ; 'W'
    sb   t0, 7(s1)
    addi t0, zero, 111      ; 'o'
    sb   t0, 8(s1)
    addi t0, zero, 114      ; 'r'
    sb   t0, 9(s1)
    addi t0, zero, 108      ; 'l'
    sb   t0, 10(s1)
    addi t0, zero, 100      ; 'd'
    sb   t0, 11(s1)
    addi t0, zero, 33       ; '!'
    sb   t0, 12(s1)
    addi t0, zero, 10       ; '\n'
    sb   t0, 13(s1)
    sb   zero, 14(s1)       ; '\0' (null terminator)

    ; Initialize traversal pointer t1 to start of string
    addi t1, s1, 0

print_loop:
    lbu  t0, 0(t1)          ; load unsigned byte from Data RAM
    beq  t0, zero, print_done ; exit loop on null terminator
    sb   t0, 0(s0)          ; transmit character to UART TX (0x1000_0000)
    addi t1, t1, 1          ; advance string pointer
    jal  zero, print_loop   ; repeat for next character

print_done:
    ; Trigger System Halt MMIO (0x1000_0008)
    addi t0, zero, 1
    sb   t0, 8(s0)

halt_spin:
    jal  zero, halt_spin
