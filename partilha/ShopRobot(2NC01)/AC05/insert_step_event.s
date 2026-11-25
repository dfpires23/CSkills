# AC05 - Inserts the event index and penalty into an entry.
.section .text
.global insert_step_event

insert_step_event:			# a0 = array, a1 = capacity, a2 = pointer to the index.
    beq  a0, zero, inserir_erro			# Rejects a null array pointer.
    beq  a2, zero, inserir_erro			# Rejects a null index pointer.
    bge  zero, a1, inserir_erro			# Rejects a capacity of zero or less.

    lw   t0, 0(a2)			# Reads the index of the first free slot.
    blt  t0, zero, inserir_erro			# Rejects a negative index.
    bge  t0, a1, inserir_erro			# Rejects an index outside the array.

    slli t1, a3, 16			# Places the 16 bits of tindex in the upper half.
    slli t2, a4, 16			# Shifts the 16 penalty bits into the upper half.
    srli t2, t2, 16			# Shifts them back down, filling the upper half with zeros.
    or   t1, t1, t2			# Combines the event index and penalty.

    slli t2, t0, 2			# Computes the offset using four bytes per integer.
    add  t2, a0, t2			# Computes the address of the free slot.
    sw   t1, 0(t2)			# Writes the entry to the array.
    addi t0, t0, 1			# Advances to the next slot.
    sw   t0, 0(a2)			# Updates the index through its pointer.
    li   a0, 1			# Returns 1 to indicate success.
    ret			# Returns to the caller.

inserir_erro:			# Handles an invalid insertion.
    li   a0, 0			# Returns 0 to indicate failure.
    ret			# Returns to the caller.
