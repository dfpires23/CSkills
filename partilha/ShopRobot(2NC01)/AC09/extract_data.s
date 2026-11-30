.global extract_data

.text
# int extract_data(char *str, int *tvalue, int *hvalue)
# Parses {"hum":xx, "temp":xx} (keys in any order, exactly once each).
# a0 = p (read pointer, moves along the string), a1 = tvalue, a2 = hvalue
# s0 = tvalue, s1 = hvalue
# s2 = temp value, s3 = hum value
# s4 = key of the first pair (0 = none), s5 = pair counter (0 or 1)
# s6 = key of the current pair (1 = hum, 2 = temp)
# t0 = current char, t1 = constants, t2 = number, t3 = 1 if negative
# t4 = digit, t5 = number of digits
extract_data:
    # check the output pointers
    beqz a1, null          # tvalue == NULL: nothing can be written
    beqz a2, null          # hvalue == NULL

    # save ra and s0-s6 on the stack
    addi sp, sp, -32       # stack frame: 8 words = 32 bytes (aligned)
    sw ra, 28(sp)          # save ra: skip_ws is called below
    sw s0, 24(sp)          # save s0-s6: they belong to the caller
    sw s1, 20(sp)
    sw s2, 16(sp)
    sw s3, 12(sp)
    sw s4, 8(sp)
    sw s5, 4(sp)
    sw s6, 0(sp)

    # initial values
    mv s0, a1              # s0 = tvalue
    mv s1, a2              # s1 = hvalue
    li s2, 0               # temp = 0
    li s3, 0               # hum = 0
    li s4, 0               # no key seen yet
    li s5, 0               # pair counter = 0 (first pair)
    beqz a0, fail          # str == NULL

    # the object must start with '{'
    call skip_ws           # skip spaces before '{'
    lb t0, 0(a0)           # t0 = current char
    li t1, '{'
    bne t0, t1, fail
    addi a0, a0, 1         # skip '{'

pair:                      # one "key": value pair (runs twice)
    # the key starts with '"'
    call skip_ws           # skip spaces before the key
    lb t0, 0(a0)
    li t1, '"'
    bne t0, t1, fail
    addi a0, a0, 1         # skip the opening '"'

    # which key is it?
    lb t0, 0(a0)           # first letter of the key
    li t1, 'h'
    beq t0, t1, key_hum    # starts with 'h': check "hum"
    li t1, 't'
    beq t0, t1, key_temp   # starts with 't': check "temp"
    j fail                 # unknown key

key_hum:                   # the rest of the key must be: u m "
    lb t0, 1(a0)           # second letter
    li t1, 'u'
    bne t0, t1, fail
    lb t0, 2(a0)           # third letter
    li t1, 'm'
    bne t0, t1, fail
    lb t0, 3(a0)           # closing quote
    li t1, '"'
    bne t0, t1, fail
    addi a0, a0, 4         # skip hum" (4 chars)
    li s6, 1               # current key = hum
    j key_done

key_temp:                  # the rest of the key must be: e m p "
    lb t0, 1(a0)           # second letter
    li t1, 'e'
    bne t0, t1, fail
    lb t0, 2(a0)           # third letter
    li t1, 'm'
    bne t0, t1, fail
    lb t0, 3(a0)           # fourth letter
    li t1, 'p'
    bne t0, t1, fail
    lb t0, 4(a0)           # closing quote
    li t1, '"'
    bne t0, t1, fail
    addi a0, a0, 5         # skip temp" (5 chars)
    li s6, 2               # current key = temp

key_done:
    beq s4, s6, fail       # same key as the first pair: duplicate

    # a ':' must follow the key
    call skip_ws           # skip spaces before ':'
    lb t0, 0(a0)
    li t1, ':'
    bne t0, t1, fail
    addi a0, a0, 1         # skip ':'

    # optional '-' before the number
    call skip_ws           # skip spaces before the number
    li t3, 0               # t3 = 0: not negative
    lb t0, 0(a0)
    li t1, '-'
    bne t0, t1, digits     # no sign: go read the digits
    li t3, 1               # negative number
    addi a0, a0, 1         # skip '-'

digits:
    li t2, 0               # t2 = number so far
    li t5, 0               # t5 = digits read

digit_loop:                # one digit per iteration
    # is it a digit?
    lb t0, 0(a0)           # t0 = current char
    addi t4, t0, -'0'      # t4 = char - '0'
    bltz t4, digits_end    # below '0': not a digit
    li t1, 9               # a digit is 0..9
    blt t1, t4, digits_end # above '9': not a digit

    # overflow check before number * 10 + digit
    li t1, 214748364       # INT_MAX / 10
    bltu t1, t2, fail      # number > INT_MAX / 10: number * 10 overflows
    bne t2, t1, add_digit  # number < INT_MAX / 10: always fits
    li t1, 7               # number == INT_MAX / 10: limit for the last digit
    add t1, t1, t3         # 7 (INT_MAX), or 8 if negative (INT_MIN)
    blt t1, t4, fail       # digit above the limit: overflow

add_digit:
    li t1, 10
    mul t2, t2, t1         # number = number * 10
    add t2, t2, t4         # number = number + digit
    addi t5, t5, 1         # one more digit
    addi a0, a0, 1         # next char
    j digit_loop

digits_end:
    beqz t5, fail          # no digits: invalid
    beqz t3, store_value   # positive: keep the number
    sub t2, zero, t2       # negative: number = -number

store_value:               # keep the number for the current key
    li t1, 1
    beq s6, t1, store_hum  # current key is hum
    mv s2, t2              # temp = number
    j value_done

store_hum:
    mv s3, t2              # hum = number

value_done:
    mv s4, s6              # remember this key (to detect a duplicate)

    # what comes after the number?
    call skip_ws           # skip spaces after the number
    lb t0, 0(a0)           # t0 = char after the number
    bnez s5, last_pair     # second pair: expect '}'
    li t1, ','
    bne t0, t1, fail       # first pair: expect ','
    addi a0, a0, 1         # skip ','
    li s5, 1               # the next pair is the last one
    j pair

last_pair:
    li t1, '}'
    bne t0, t1, fail       # expect '}'
    addi a0, a0, 1         # skip '}'
    call skip_ws           # skip spaces after '}'
    lb t0, 0(a0)
    bnez t0, fail          # anything but '\0' after '}': invalid

    # everything is valid: write the outputs
    sw s2, 0(s0)           # *tvalue = temp (only now, everything is valid)
    sw s3, 0(s1)           # *hvalue = hum
    li a0, 1               # return 1
    j end

fail:
    sw zero, 0(s0)         # failure: *tvalue = 0
    sw zero, 0(s1)         # failure: *hvalue = 0
    li a0, 0               # return 0

end:                       # single exit: restore and return
    lw ra, 28(sp)          # restore ra
    lw s0, 24(sp)          # restore s0-s6 for the caller
    lw s1, 20(sp)
    lw s2, 16(sp)
    lw s3, 12(sp)
    lw s4, 8(sp)
    lw s5, 4(sp)
    lw s6, 0(sp)
    addi sp, sp, 32        # free the stack frame
    ret

null:
    li a0, 0               # tvalue or hvalue is NULL: return 0
    ret

# skip_ws: a0 = pointer, returns a0 after space, tab, LF, CR
# only changes a0, t0 and t1
skip_ws:
    lb t0, 0(a0)           # t0 = current char
    li t1, ' '
    beq t0, t1, next_ws
    li t1, '\t'
    beq t0, t1, next_ws
    li t1, '\n'
    beq t0, t1, next_ws
    li t1, '\r'
    beq t0, t1, next_ws
    ret                    # not whitespace: stop, a0 points at it

next_ws:
    addi a0, a0, 1         # skip this char
    j skip_ws              # check the next one
