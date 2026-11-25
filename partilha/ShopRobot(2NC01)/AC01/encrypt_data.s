/* int encrypt_data(char *in, unsigned int key, char *out)
 *   a0 (in):  pointer to the input string; advanced one byte per character
 *   a1 (key): unsigned shift; reduced modulo 90 before it is applied
 *   a2 (out): pointer to the output buffer; advanced as encrypted bytes are stored
 *   return:   a0 = 1 on success, a0 = 0 if a byte is outside '!'..'z'
 * Temporary registers:
 *   t0: original value of a2, so a failed call can still clear the start of out
 *   t1: alphabet size, 90 (ASCII '!' = 33 through 'z' = 122)
 *   t2: normalized shift, key % 90, kept in [0, 89]
 *   t3: current input byte, then its offset in the alphabet, then the cipher byte
 *   t4: upper ASCII limit, 'z' (122)
 * Leaf function: only caller-saved registers are used, so no stack frame is needed.
 */

    .text                                 # switches to the executable code section
    .globl encrypt_data                   # makes the encrypt_data symbol visible to the linker
    .type encrypt_data, @function         # marks encrypt_data as a function

encrypt_data:                             # entry point; a0=in, a1=key, a2=out
    mv      t0, a2                        # moves the value a2 (start of out) to the temporary t0
    li      t1, 90                        # loads the immediate 90 into t1 (size of the alphabet)
    remu    t2, a1, t1                    # unsigned remainder: t2 = a1 % t1, so key becomes a shift in [0, 89]
    li      t4, 122                       # loads the immediate 122 into t4 (ASCII code of 'z')

.Lencrypt_loop:                           # reads and encrypts one input byte per iteration
    lbu     t3, 0(a0)                     # loads the unsigned byte at address a0 into t3 (no sign extension)
    beqz    t3, .Lencrypt_success         # branches to success when t3 is 0 (end of the input string)

    bltu    t4, t3, .Lencrypt_failure     # branches to failure when t4 < t3, i.e. the byte is above 'z'
    addi    t3, t3, -33                   # adds -33 to t3, converting the ASCII byte into an offset from '!'
    blt     t3, zero, .Lencrypt_failure   # branches to failure when t3 is negative, i.e. the byte is below '!'

    add     t3, t3, t2                    # adds the shift t2 to the offset t3
    bltu    t3, t1, .Lencrypt_store       # branches to store when t3 < 90, so no wrap is needed
    sub     t3, t3, t1                    # subtracts t1 (90) from t3, wrapping the offset back into [0, 89]

.Lencrypt_store:                          # writes one encrypted byte and advances both cursors
    addi    t3, t3, 33                    # adds 33 to t3, converting the offset back into an ASCII byte
    sb      t3, 0(a2)                     # stores the byte t3 at the address in a2 (current out position)
    addi    a0, a0, 1                     # adds 1 to a0, moving the input cursor to the next character
    addi    a2, a2, 1                     # adds 1 to a2, moving the output cursor to the next free byte
    j       .Lencrypt_loop                # jumps back to the loop to process the next input byte

.Lencrypt_success:                        # input ended on a NUL; the cipher so far is valid
    sb      zero, 0(a2)                   # stores a 0 byte at a2, terminating the output string
    li      a0, 1                         # loads the immediate 1 into a0 (C return value: success)
    ret                                   # returns to the caller; a0 holds the result

.Lencrypt_failure:                        # a byte was outside '!'(33)..'z'(122)
    sb      zero, 0(t0)                   # stores a 0 byte at t0, emptying out even after a valid prefix
    li      a0, 0                         # loads the immediate 0 into a0 (C return value: failure)
    ret                                   # returns to the caller; a0 holds the result

    .size encrypt_data, .-encrypt_data    # sets the symbol size to the bytes occupied by encrypt_data
    .section .note.GNU-stack,"",@progbits # marks the stack note as non-executable for the GNU toolchain
