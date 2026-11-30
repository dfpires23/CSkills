.global median

.text
# int median(int *vec, int length, int *me)
# a0 = vec, a1 = length, a2 = me
# s0 = vec, s1 = length, s2 = me (saved: a0-a2 are lost after the call)
# t1 = length / 2, t2 = length % 2, t3 = &vec[length/2]
# t4 = upper middle value (b), t5 = lower middle value (a)
median:
    beqz a2, null          # me == NULL: nothing can be written

    # save ra and s0-s2 on the stack
    addi sp, sp, -16       # stack frame: 4 words = 16 bytes (aligned)
    sw ra, 12(sp)          # save ra: the call below overwrites it
    sw s0, 8(sp)           # save s0-s2: they belong to the caller
    sw s1, 4(sp)
    sw s2, 0(sp)

    # keep the arguments, a0-a2 are lost after the call
    mv s0, a0              # s0 = vec
    mv s1, a1              # s1 = length
    mv s2, a2              # s2 = me

    # sort the vector in ascending order
    li a2, 1               # sort_array(vec, length, 1): a0 and a1 are already set
    call sort_array        # a0 = 1 ok, 0 failed
    beqz a0, fail          # sort_array failed (e.g. length <= 0)

    # find the middle element
    li t0, 2               # t0 = 2
    div t1, s1, t0         # t1 = length / 2 (middle index)
    rem t2, s1, t0         # t2 = length % 2 (1 if odd)
    slli t3, t1, 2         # offset = middle * 4 (an int is 4 bytes)
    add t3, s0, t3         # t3 = &vec[middle]
    lw t4, 0(t3)           # t4 = b = vec[middle]
    bnez t2, store         # odd length: median = b

    # even length: mean of the two middle values, without overflow
    lw t5, -4(t3)          # t5 = a = vec[middle - 1], a <= b
    bgez t5, positive      # a >= 0, so b >= 0 too
    bltz t4, negative      # b < 0, so a < 0 too
    add t6, t5, t4         # a < 0 <= b: a + b cannot overflow
    li t0, 2
    div t4, t6, t0         # median = (a + b) / 2
    j store

positive:                  # both >= 0: a + (b - a) / 2
    sub t6, t4, t5         # t6 = b - a >= 0, cannot overflow
    li t0, 2
    div t6, t6, t0         # t6 = (b - a) / 2
    add t4, t5, t6         # median = a + (b - a) / 2
    j store

negative:                  # both < 0: b + (a - b) / 2
    sub t6, t5, t4         # t6 = a - b <= 0, cannot overflow
    li t0, 2
    div t6, t6, t0         # div truncates toward zero
    add t4, t4, t6         # median = b + (a - b) / 2

store:
    sw t4, 0(s2)           # *me = median
    li a0, 1               # return 1
    j end

fail:
    sw zero, 0(s2)         # failure: *me = 0
    li a0, 0               # return 0

end:                       # single exit: restore and return
    lw ra, 12(sp)          # restore ra
    lw s0, 8(sp)           # restore s0-s2 for the caller
    lw s1, 4(sp)
    lw s2, 0(sp)
    addi sp, sp, 16        # free the stack frame
    ret

null:
    li a0, 0               # me == NULL: return 0
    ret
