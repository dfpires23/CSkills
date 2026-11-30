.global sort_array

.text
# int sort_array(int *vec, int length, char order)
# a0 = vec, a1 = length, a2 = order (1 = ascending, 0 = descending)
# t0 = passes left, t1 = pointer to the current element
# t2 = comparisons left in this pass, t3 = vec[j], t4 = vec[j+1]
sort_array:
    # check the arguments
    beqz a0, fail          # vec == NULL
    blez a1, fail          # length <= 0
    li t0, 1               # t0 = 1, to compare with order
    beq a2, t0, valid      # order == 1: ascending
    beqz a2, valid         # order == 0: descending
    j fail                 # any other order is invalid

valid:                     # bubble sort: length - 1 passes
    addi t0, a1, -1        # passes left = length - 1

outer:                     # start of one pass
    blez t0, success       # no passes left: sorted
    mv t1, a0              # t1 = &vec[0]
    mv t2, t0              # each pass needs one comparison less than the one before

inner:                     # compare vec[j] with vec[j+1]
    blez t2, next_pass     # no comparisons left in this pass
    lw t3, 0(t1)           # t3 = vec[j]
    lw t4, 4(t1)           # t4 = vec[j+1] (an int is 4 bytes)
    beqz a2, descending    # order 0: use the descending test
    bge t4, t3, noswap     # ascending: in order if t3 <= t4
    j swap                 # out of order

descending:
    bge t3, t4, noswap     # descending: in order if t3 >= t4

swap:                      # exchange the two values
    sw t4, 0(t1)           # vec[j] = old vec[j+1]
    sw t3, 4(t1)           # vec[j+1] = old vec[j]

noswap:
    addi t1, t1, 4         # next element (4 bytes ahead)
    addi t2, t2, -1        # one comparison less
    j inner                # next pair

next_pass:
    addi t0, t0, -1        # one pass less
    j outer                # start the next pass

success:
    li a0, 1               # return 1
    ret

fail:
    li a0, 0               # return 0
    ret
