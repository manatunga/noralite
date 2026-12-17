; NORAlite SoC Full-Stack Smoke Test
; Exercises: LUI, ADDI, SW/LW (Data RAM), loops (BNE/JAL), and MMIO peripherals

main:
    ; Load MMIO base address (0x10000000) into s0 (x8)
    lui  s0, 0x10000

    ; Print "OK!\n" to UART TX Console (0x1000_0000)
    addi t0, zero, 79       ; 'O'
    sw   t0, 0(s0)
    addi t0, zero, 75       ; 'K'
    sw   t0, 0(s0)
    addi t0, zero, 33       ; '!'
    sw   t0, 0(s0)
    addi t0, zero, 10       ; '\n'
    sw   t0, 0(s0)

    ; Compute sum of 1..5 in Data RAM (address 0x0000_0000)
    addi t1, zero, 1        ; counter i = 1
    addi t2, zero, 6        ; limit = 6
    sw   zero, 0(zero)      ; mem[0] = 0

sum_loop:
    lw   t3, 0(zero)        ; load running total from RAM
    add  t3, t3, t1         ; total += i
    sw   t3, 0(zero)        ; store updated total back to RAM
    addi t1, t1, 1          ; i++
    bne  t1, t2, sum_loop   ; repeat while i != 6

    ; Read final sum (15) from RAM and write to Integer Debug MMIO (0x1000_0004)
    lw   a0, 0(zero)
    sw   a0, 4(s0)

    ; Trigger System Halt MMIO (0x1000_0008)
    addi t0, zero, 1
    sw   t0, 8(s0)

halt_spin:
    jal  zero, halt_spin
