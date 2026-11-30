.global get_step_event

.text
# int get_step_event(int *steps, int n, int index, short int *tindex, short int *penalty)
# a0 = steps, a1 = n, a2 = index, a3 = tindex (pointer), a4 = penalty (pointer)
# t0 = the entry, t1 = tindex
get_step_event:
    # check the pointers
    beqz a0, fail          # steps == NULL
    beqz a3, fail          # tindex == NULL
    beqz a4, fail          # penalty == NULL

    # check n and the index
    blez a1, fail          # n <= 0
    bltz a2, fail          # negative index
    bge a2, a1, fail       # index >= n

    # read the entry: steps[index]
    slli t0, a2, 2         # an int takes 4 bytes: offset = index * 4
    add t0, a0, t0         # &steps[index]
    lw t0, 0(t0)           # t0 = the whole entry (32 bits)

    # split the entry in the two halves
    srli t1, t0, 16        # t1 = upper 16 bits: tindex
    sh t1, 0(a3)           # *tindex = tindex (sh: 2 bytes, not sw)
    sh t0, 0(a4)           # *penalty = lower 16 bits of the entry
    li a0, 1
    ret

fail:
    # failure: both outputs are set to 0 (only the ones that exist)
    beqz a3, clear_penalty
    sh zero, 0(a3)         # *tindex = 0

clear_penalty:
    beqz a4, end
    sh zero, 0(a4)         # *penalty = 0

end:
    li a0, 0
    ret
