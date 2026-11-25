# AC07 - Returns the four least significant bits of the cycle counter.
.section .text
.global get_rnd_value

get_rnd_value:			# Takes no arguments and returns the value in a0.
    rdcycle t0			# Reads the lower 32 bits of the cycle counter.
    andi    a0, t0, 15			# Keeps only the lower four bits, yielding a value from 0 to 15.
    ret			# Returns to the caller.
