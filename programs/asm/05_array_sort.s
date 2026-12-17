; NORAlite In-Memory Bubble Sort Test
; Exercises: LUI, ADDI, ADD, LW, SW, BEQ, BGE, JAL, nested loops, and Integer Debug MMIO
;
; Register Map:
;   s0 = MMIO base address (0x1000_0000)
;   s1 = Base address of array in Data RAM (0x0000_0000)
;   t0 = Left element arr[j] / halt signal
;   t1 = Right element arr[j + 1]
;   t2 = Current element byte pointer (0, 4, 8, 12, 16)
;   t3 = Outer pass counter i (0..3)
;   t4 = Outer pass limit (4)
;   t5 = Inner loop end offset (16) / print loop end offset (20)
;   a0 = Current element loaded for Integer Debug MMIO output

main:
    ; Load MMIO base address (0x10000000) into s0 (x8)
    lui  s0, 0x10000

    ; Set Data RAM array base pointer (0x0000_0000) in s1 (x9)
    addi s1, zero, 0

    ; Store unsorted 5-element array [42, -7, 19, 0, 12] in Data RAM
    addi t0, zero, 42       ; arr[0] = 42
    sw   t0, 0(s1)
    addi t0, zero, -7       ; arr[1] = -7
    sw   t0, 4(s1)
    addi t0, zero, 19       ; arr[2] = 19
    sw   t0, 8(s1)
    addi t0, zero, 0        ; arr[3] = 0
    sw   t0, 12(s1)
    addi t0, zero, 12       ; arr[4] = 12
    sw   t0, 16(s1)

    ; Initialize Bubble Sort loop bounds (4 outer passes, inner stop at offset 16)
    addi t3, zero, 0        ; outer pass counter i = 0
    addi t4, zero, 4        ; max passes = n - 1 = 4
    addi t5, zero, 16       ; inner pointer limit = (n - 1) * 4 = 16

outer_loop:
    beq  t3, t4, sort_done  ; exit once all 4 passes complete
    addi t2, s1, 0          ; reset inner pointer to start of array (0x0000_0000)

inner_loop:
    beq  t2, t5, next_outer ; end of pass when pointer reaches offset 16
    lw   t0, 0(t2)          ; load arr[j]
    lw   t1, 4(t2)          ; load arr[j + 1]
    bge  t1, t0, no_swap    ; skip swap if arr[j + 1] >= arr[j] (ascending order)
    sw   t1, 0(t2)          ; arr[j] = arr[j + 1]
    sw   t0, 4(t2)          ; arr[j + 1] = arr[j]

no_swap:
    addi t2, t2, 4          ; advance pointer to next 32-bit word (+4 bytes)
    jal  zero, inner_loop   ; repeat inner comparison

next_outer:
    addi t3, t3, 1          ; increment outer pass counter (i++)
    jal  zero, outer_loop   ; start next pass

sort_done:
    ; Print all 5 sorted elements (-7, 0, 12, 19, 42) to Integer Debug MMIO
    add  t2, zero, s1       ; reset pointer to start of array (0x0000_0000)
    addi t5, zero, 20       ; print loop end offset = 5 * 4 = 20

print_loop:
    beq  t2, t5, print_done ; exit once all 5 words are printed
    lw   a0, 0(t2)          ; load sorted element
    sw   a0, 4(s0)          ; print to Integer Debug MMIO (0x1000_0004)
    addi t2, t2, 4          ; advance pointer (+4 bytes)
    jal  zero, print_loop   ; repeat for next element

print_done:
    ; Trigger System Halt MMIO (0x1000_0008)
    addi t0, zero, 1
    sb   t0, 8(s0)

halt_spin:
    jal  zero, halt_spin
