/* int insert_event(char *table[TABLE_SIZE], int n, int *index, char *event)
 *   a0 (table): base address of the array of char *; each entry is one RV32 pointer (4 bytes)
 *   a1 (n):     usable capacity; insertion requires 1 <= n <= 50
 *   a2 (index): address of the first free slot; *index must satisfy 0 <= *index < n
 *   a3 (event): address of the event name; the pointer is stored, not the characters
 *   return:     a0 = 1 after table[*index] = event and *index is incremented, a0 = 0 otherwise
 * Temporary registers:
 *   t0: TABLE_SIZE (50) during the capacity check, then the loaded *index
 *   t1: byte offset of the chosen slot, then the address table + offset
 * Leaf function: only caller-saved registers are used, so no stack frame is needed.
 * A rejected call returns before any store, so table and *index stay unchanged.
 */

    .text                                 # switches to the executable code section
    .globl insert_event                   # makes the insert_event symbol visible to the linker
    .type insert_event, @function         # marks insert_event as a function

insert_event:                             # entry point; a0=table, a1=n, a2=index, a3=event
    bge     zero, a1, .Linsert_event_failure # branches to failure when a1 <= 0 (no usable capacity)
    li      t0, 50                        # loads the immediate 50 into t0 (TABLE_SIZE)
    blt     t0, a1, .Linsert_event_failure # branches to failure when t0 < a1, i.e. n is above 50
    lw      t0, 0(a2)                     # loads the word at address a2 into t0 (*index, the first free slot)
    blt     t0, zero, .Linsert_event_failure # branches to failure when *index is negative
    bge     t0, a1, .Linsert_event_failure # branches to failure when *index >= n (the table is full or the index is past n)

    slli    t1, t0, 2                     # shifts t0 left by 2 into t1: byte offset = *index * 4
    add     t1, a0, t1                    # adds a0 to t1, forming the address of table[*index]
    sw      a3, 0(t1)                     # stores a3 (event) at that address: table[*index] = event
    addi    t0, t0, 1                     # adds 1 to t0, computing the next free index
    sw      t0, 0(a2)                     # stores t0 at address a2, advancing *index
    li      a0, 1                         # loads the immediate 1 into a0 (C return value: success)
    ret                                   # returns to the caller; a0 holds the result

.Linsert_event_failure:                   # capacity or index was rejected; nothing has been stored
    li      a0, 0                         # loads the immediate 0 into a0 (C return value: failure)
    ret                                   # returns to the caller; a0 holds the result

    .size insert_event, .-insert_event    # sets the symbol size to the bytes occupied by insert_event
    .section .note.GNU-stack,"",@progbits # marks the stack note as non-executable for the GNU toolchain
