.global insert_step_event

.text
# int insert_step_event(int *steps, int n, int *index, short int tindex, short int penalty)
# a0 = steps, a1 = n, a2 = index (pointer), a3 = tindex, a4 = penalty
# t0 = *index, t1 = the entry (tindex + penalty), t2 = temporary
insert_step_event:
    # check the pointers
    beqz a0, fail          # steps == NULL
    beqz a2, fail          # index == NULL

    # check n
    blez a1, fail          # n <= 0

    # check the index
    lw t0, 0(a2)           # t0 = *index
    bltz t0, fail          # negative index
    bge t0, a1, fail       # index >= n: no room

    # build the entry: tindex in the upper 16 bits, penalty in the lower 16 bits
    slli t1, a3, 16        # tindex moves to the upper half
    slli t2, a4, 16        # penalty moves up...
    srli t2, t2, 16        # ...and back down: the upper half is 0 (no sign bits)
    or t1, t1, t2          # join the two halves

    # steps[*index] = entry
    slli t2, t0, 2         # an int takes 4 bytes: offset = index * 4
    add t2, a0, t2         # &steps[*index]
    sw t1, 0(t2)

    # next free entry
    addi t0, t0, 1
    sw t0, 0(a2)
    li a0, 1
    ret

fail:
    li a0, 0
    ret
