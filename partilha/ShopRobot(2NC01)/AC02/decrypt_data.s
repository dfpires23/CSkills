/* int decrypt_data(char *in, unsigned int key, char *out)
 *   a0 (in):  pointer to the encrypted string; advanced one byte per character
 *   a1 (key): unsigned shift used by encrypt_data; reduced modulo 90 before it is undone
 *   a2 (out): pointer to the output buffer; advanced as decrypted bytes are stored
 *   return:   a0 = 1 on success, a0 = 0 if a byte is outside '!'..'z'
 * Temporary registers:
 *   t0: original value of a2, so a failed call can still clear the start of out
 *   t1: alphabet size, 90 (ASCII '!' = 33 through 'z' = 122)
 *   t2: normalized shift, key % 90, kept in [0, 89]
 *   t3: current input byte, then its offset in the alphabet, then the plain byte
 *   t4: upper ASCII limit, 'z' (122)
 * Leaf function: only caller-saved registers are used, so no stack frame is needed.
 * Plain byte = 33 + ((c - 33 - key % 90) mod 90). A negative offset is wrapped by adding 90 once.
 */

    .text                                 # switches to the executable code section
    .globl decrypt_data                   # makes the decrypt_data symbol visible to the linker
    .type decrypt_data, @function         # marks decrypt_data as a function

decrypt_data:                             # entry point; a0=in, a1=key, a2=out
    mv      t0, a2                        # moves the value a2 (start of out) to the temporary t0
    li      t1, 90                        # loads the immediate 90 into t1 (size of the alphabet)
    remu    t2, a1, t1                    # unsigned remainder: t2 = a1 % t1, so key becomes a shift in [0, 89]
    li      t4, 122                       # loads the immediate 122 into t4 (ASCII code of 'z')

.Ldecrypt_loop:                           # reads and decrypts one input byte per iteration
    lbu     t3, 0(a0)                     # loads the unsigned byte at address a0 into t3 (no sign extension)
    beqz    t3, .Ldecrypt_success         # branches to success when t3 is 0 (end of the input string)

    bltu    t4, t3, .Ldecrypt_failure     # branches to failure when t4 < t3, i.e. the byte is above 'z'
    addi    t3, t3, -33                   # adds -33 to t3, converting the ASCII byte into an offset from '!'
    blt     t3, zero, .Ldecrypt_failure   # branches to failure when t3 is negative, i.e. the byte is below '!'

    sub     t3, t3, t2                    # subtracts the shift t2 from the offset t3 (result is in [-89, 89])
    bge     t3, zero, .Ldecrypt_store     # branches to store when t3 >= 0, so no wrap is needed
    add     t3, t3, t1                    # adds t1 (90) to t3, wrapping a negative offset back into [0, 89]

.Ldecrypt_store:                          # writes one decrypted byte and advances both cursors
    addi    t3, t3, 33                    # adds 33 to t3, converting the offset back into an ASCII byte
    sb      t3, 0(a2)                     # stores the byte t3 at the address in a2 (current out position)
    addi    a0, a0, 1                     # adds 1 to a0, moving the input cursor to the next character
    addi    a2, a2, 1                     # adds 1 to a2, moving the output cursor to the next free byte
    j       .Ldecrypt_loop                # jumps back to the loop to process the next input byte

.Ldecrypt_success:                        # input ended on a NUL; the plaintext so far is valid
    sb      zero, 0(a2)                   # stores a 0 byte at a2, terminating the output string
    li      a0, 1                         # loads the immediate 1 into a0 (C return value: success)
    ret                                   # returns to the caller; a0 holds the result

.Ldecrypt_failure:                        # a byte was outside '!'(33)..'z'(122)
    sb      zero, 0(t0)                   # stores a 0 byte at t0, emptying out even after a valid prefix
    li      a0, 0                         # loads the immediate 0 into a0 (C return value: failure)
    ret                                   # returns to the caller; a0 holds the result

    .size decrypt_data, .-decrypt_data    # sets the symbol size to the bytes occupied by decrypt_data
    .section .note.GNU-stack,"",@progbits # marks the stack note as non-executable for the GNU toolchain
