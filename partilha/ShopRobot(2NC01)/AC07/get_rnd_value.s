.global get_rnd_value

.text
# unsigned char get_rnd_value(void)
# no arguments; returns a value from 0 to 15 in a0
# t0 = cycle counter
get_rnd_value:
    rdcycle t0             # lower 32 bits of the cycle counter
    andi a0, t0, 15        # keep only the 4 least significant bits: 0..15
    ret
