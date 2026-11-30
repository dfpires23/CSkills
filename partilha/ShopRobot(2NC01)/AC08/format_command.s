.global format_command

.text
# char format_command(char *op, int arg)
# a0 = op (command name), a1 = arg
# t0 = current char, t1 = constants
# result: "gth" -> 0x40 (01 000000), "sli" + LED bits (0..31) -> 0x80 + bits (10 0xxxxx)
format_command:
    beqz a0, fail          # op == NULL

    # which command? look at the first letter
    lb t0, 0(a0)
    li t1, 'g'
    beq t0, t1, gth        # starts with 'g': check "gth"
    li t1, 's'
    bne t0, t1, fail       # any other first letter is invalid

sli:                       # the name must be exactly "sli"
    lb t0, 1(a0)
    li t1, 'l'
    bne t0, t1, fail
    lb t0, 2(a0)
    li t1, 'i'
    bne t0, t1, fail
    lb t0, 3(a0)
    bnez t0, fail          # the string must end here

    # the argument has one bit per LED (5 LEDs): 0..31
    bltz a1, fail          # negative argument
    li t1, 31
    blt t1, a1, fail       # argument above 31
    addi a0, a1, 128       # command bits 10 (128) + the LED bits
    ret

gth:                       # the name must be exactly "gth"
    lb t0, 1(a0)
    li t1, 't'
    bne t0, t1, fail
    lb t0, 2(a0)
    li t1, 'h'
    bne t0, t1, fail
    lb t0, 3(a0)
    bnez t0, fail          # the string must end here
    bnez a1, fail          # gth takes no argument: arg must be 0
    li a0, 64              # command bits 01 (64), no arguments
    ret

fail:
    li a0, 0
    ret
