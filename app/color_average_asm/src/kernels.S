    .text
    .align  2
    .globl  avg_sum_div3_asm
avg_sum_div3_asm:
    beqz    a2, 2f
    li      t3, 3
1:
    lbu     t0, 0(a0)
    lbu     t1, 1(a0)
    lbu     t2, 2(a0)
    add     t0, t0, t1
    add     t0, t0, t2
    divu    t0, t0, t3
    sb      t0, 0(a1)
    addi    a0, a0, 3
    addi    a1, a1, 1
    addi    a2, a2, -1
    bnez    a2, 1b
2:
    ret

    .align  2
    .globl  avg_div_each_asm
avg_div_each_asm:
    beqz    a2, 4f
    li      t3, 3
3:
    lbu     t0, 0(a0)
    lbu     t1, 1(a0)
    lbu     t2, 2(a0)
    divu    t0, t0, t3
    divu    t1, t1, t3
    add     t0, t0, t1
    divu    t2, t2, t3
    add     t0, t0, t2
    sb      t0, 0(a1)
    addi    a0, a0, 3
    addi    a1, a1, 1
    addi    a2, a2, -1
    bnez    a2, 3b
4:
    ret
