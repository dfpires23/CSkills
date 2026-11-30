.global trim_string

.text
# int trim_string(char *str)
# a0 = str (also the start of the string, never changed)
# t0 = read pointer, t1 = write pointer
# t2 = current char, t3 = ' ', t4 = last char written
trim_string:
    beqz a0, fail          # str == NULL

    # both pointers start at the beginning of the string
    mv t0, a0              # read pointer
    mv t1, a0              # write pointer
    li t3, ' '             # t3 = ' ' (space)

loop:                      # one char per iteration
    # read the next char
    lb t2, 0(t0)           # t2 = next char
    beqz t2, done          # '\0': end of the string
    addi t0, t0, 1         # read pointer moves 1 byte

    # decide if the char is copied or skipped
    bne t2, t3, copy       # not a space: copy it
    beq t1, a0, loop       # space and nothing written yet: leading space, skip
    lb t4, -1(t1)          # t4 = last char written
    beq t4, t3, loop       # last char written is a space: repeated space, skip

copy:
    sb t2, 0(t1)           # write 1 byte (sb, not sw)
    addi t1, t1, 1         # write pointer moves 1 byte
    j loop

done:                      # all chars read, t0 points at the old '\0'
    # remove the trailing space, if any
    beq t1, a0, end        # nothing written: the result is empty
    lb t4, -1(t1)          # t4 = last char written
    bne t4, t3, end        # not a space: keep it
    addi t1, t1, -1        # remove the trailing space

end:
    sb zero, 0(t1)         # new '\0' at the end of the result
    sub a0, t0, t1         # removed = old length - new length
    ret

fail:
    li a0, 0               # str == NULL: return 0
    ret
