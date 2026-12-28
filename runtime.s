# not runtime

    .data
    .globl score
score:
    .word 10

    .bss
    .globl lives
lives:
    .space 4

    .text
    .globl add_one
add_one:
    addi a0, a0, 1
    ret

    .globl main
main:
    addi sp, sp, -16
    sw   ra, 12(sp)

    la   t0, score
    lw   a0, 0(t0)
    call add_one

    la   t0, score
    sw   a0, 0(t0)

    li   a0, 42

    lw   ra, 12(sp)
    addi sp, sp, 16
    ret
