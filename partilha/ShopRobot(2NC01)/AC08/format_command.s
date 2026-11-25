# AC08 - Encodes a Pico command in one byte.
.section .text
.global format_command

format_command:			# a0 = command name, a1 = argument.
    beq  a0, zero, comando_erro			# Rejects a null command name pointer.
    lbu  t0, 0(a0)			# Reads the first letter of the command.
    li   t1, 103			# Loads the ASCII code for 'g'.
    beq  t0, t1, comando_gth			# Checks for 'gth' if the name starts with 'g'.
    li   t1, 115			# Loads the ASCII code for 's'.
    bne  t0, t1, comando_erro			# Rejects any other initial letter.

comando_sli:			# Verifies that the name is exactly 'sli'.
    lbu  t0, 1(a0)			# Reads the second letter.
    li   t1, 108			# Loads the ASCII code for 'l'.
    bne  t0, t1, comando_erro			# Rejects a mismatch in the second letter.
    lbu  t0, 2(a0)			# Reads the third letter.
    li   t1, 105			# Loads the ASCII code for 'i'.
    bne  t0, t1, comando_erro			# Rejects a mismatch in the third letter.
    lbu  t0, 3(a0)			# Reads the byte after 'sli'.
    bne  t0, zero, comando_erro			# Requires the string to end here.
    li   t1, 63			# The argument field occupies the lower six bits.
    bltu t1, a1, comando_erro			# Rejects negative values and values above 63.
    ori  a0, a1, 128			# Combines command bits 10 with the LED bits.
    ret			# Returns the byte to the caller.

comando_gth:			# Verifies that the name is exactly 'gth'.
    lbu  t0, 1(a0)			# Reads the second letter.
    li   t1, 116			# Loads the ASCII code for 't'.
    bne  t0, t1, comando_erro			# Rejects a mismatch in the second letter.
    lbu  t0, 2(a0)			# Reads the third letter.
    li   t1, 104			# Loads the ASCII code for 'h'.
    bne  t0, t1, comando_erro			# Rejects a mismatch in the third letter.
    lbu  t0, 3(a0)			# Reads the byte after 'gth'.
    bne  t0, zero, comando_erro			# Requires the string to end here.
    bne  a1, zero, comando_erro			# Requires zero because 'gth' takes no argument.
    li   a0, 64			# Returns 0x40, the byte with command bits 01.
    ret			# Returns to the caller.

comando_erro:			# Handles an invalid name or argument.
    li   a0, 0			# Returns zero to indicate failure.
    ret			# Returns to the caller.
