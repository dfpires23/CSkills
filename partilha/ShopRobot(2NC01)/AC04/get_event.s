/* char *get_event(char *table[TABLE_SIZE], int n, int index)
 *   a0 (table): base address of the array of char *; each entry is one RV32 pointer (4 bytes)
 *   a1 (n):     usable capacity; a lookup requires 1 <= n <= 50
 *   a2 (index): slot to read, passed by value; it must satisfy 0 <= index < n
 *   return:     a0 = table[index] (the stored pointer, which may be NULL), or a0 = 0 if the call is rejected
 * Temporary registers:
 *   t0: TABLE_SIZE (50) during the capacity check, then the byte offset and the slot address
 * Leaf function: only caller-saved registers are used, so no stack frame is needed.
 * The function only reads the table. A rejected call returns NULL without loading a slot.
 */

    .text                                 # switches to the executable code section
    .globl get_event                      # makes the get_event symbol visible to the linker
    .type get_event, @function            # marks get_event as a function

get_event:                                # entry point; a0=table, a1=n, a2=index
    beq     a0, zero, .Lget_event_failure # branches to failure when a0 is 0 (the table pointer is NULL)
    bge     zero, a1, .Lget_event_failure # branches to failure when a1 <= 0 (no usable capacity)
    li      t0, 50                        # loads the immediate 50 into t0 (TABLE_SIZE)
    blt     t0, a1, .Lget_event_failure   # branches to failure when t0 < a1, i.e. n is above 50
    blt     a2, zero, .Lget_event_failure # branches to failure when a2 is negative
    bge     a2, a1, .Lget_event_failure   # branches to failure when index >= n (the slot is outside the table)

    slli    t0, a2, 2                     # shifts a2 left by 2 into t0: byte offset = index * 4
    add     t0, a0, t0                    # adds a0 to t0, forming the address of table[index]
    lw      a0, 0(t0)                     # loads the word at that address into a0: return table[index]
    ret                                   # returns to the caller; a0 holds the stored pointer, which may be NULL

.Lget_event_failure:                      # table, capacity, or index was rejected
    li      a0, 0                         # loads the immediate 0 into a0 (C return value: NULL)
    ret                                   # returns to the caller; a0 holds the result

    .size get_event, .-get_event          # sets the symbol size to the bytes occupied by get_event
    .section .note.GNU-stack,"",@progbits # marks the stack note as non-executable for the GNU toolchain
