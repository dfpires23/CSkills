.global decrypt_data

.text
# int decrypt_data(char *in, unsigned int key, char *out)
# a0 = in (moves along the string), a1 = key, a2 = out (start, never changed)
# t0 = shift to undo the key = 90 - key % 90, t1 = write pointer
# t2 = current char, t3 = constants
decrypt_data:
    # check the pointers
    beqz a2, null          # out == NULL: nothing can be written
    beqz a0, fail          # in == NULL

    # prepare the shift and the write pointer
    li t3, 90
    remu t0, a1, t3        # key is unsigned: remu, not rem
    sub t0, t3, t0         # going back k = going forward 90 - k
    mv t1, a2

loop:
    # read the next char
    lb t2, 0(a0)           # a char >= 128 becomes negative: it fails the '!' test
    beqz t2, done          # end of string

    # only '!' to 'z' are valid
    li t3, '!'
    blt t2, t3, fail       # below '!'
    li t3, 'z'
    blt t3, t2, fail       # above 'z'

    # shift the char inside the range
    addi t2, t2, -'!'      # offset from '!': 0..89
    add t2, t2, t0         # never negative
    li t3, 90
    rem t2, t2, t3         # wrap around the range
    addi t2, t2, '!'       # back to a char

    # write the result and move on
    sb t2, 0(t1)
    addi a0, a0, 1
    addi t1, t1, 1
    j loop

done:
    sb zero, 0(t1)         # end of out
    li a0, 1
    ret

fail:
    sb zero, 0(a2)         # failure: out = empty string

null:
    li a0, 0
    ret
