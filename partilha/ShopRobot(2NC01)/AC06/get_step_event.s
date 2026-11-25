# AC06 - Reads the event index and penalty from an entry.
.section .text
.global get_step_event

get_step_event:			# a0 = array, a1 = capacity, a2 = position, a3 and a4 = output pointers.
    beq  a3, zero, obter_erro			# Rejects a null output pointer for the event index.
    beq  a4, zero, obter_erro			# Rejects a null output pointer for the penalty.
    beq  a3, a4, obter_erro			# Requires a distinct address for each output.
    beq  a0, zero, obter_erro			# Rejects a null array pointer.
    bge  zero, a1, obter_erro			# Rejects a capacity of zero or less.
    blt  a2, zero, obter_erro			# Rejects a negative index.
    bge  a2, a1, obter_erro			# Rejects an index outside the array.

    slli t0, a2, 2			# Computes the offset using four bytes per integer.
    add  t0, a0, t0			# Computes the address of the requested entry.
    lw   t0, 0(t0)			# Reads all 32 bits of the entry.
    srli t1, t0, 16			# Shifts the 16 bits of the event index into the lower half.
    sh   t1, 0(a3)			# Writes the event index to its short output.
    sh   t0, 0(a4)			# Writes only the 16 penalty bits to the other short.
    li   a0, 1			# Returns 1 to indicate success.
    ret			# Returns to the caller.

obter_erro:			# Sets the available outputs to zero.
    beq  a3, zero, obter_limpar_penalizacao			# Skips ahead if the first output pointer is null.
    sh   zero, 0(a3)			# Clears the event index.

obter_limpar_penalizacao:			# Handles the penalty output.
    beq  a4, zero, obter_devolver_erro			# Skips ahead if the second output pointer is null.
    sh   zero, 0(a4)			# Clears the penalty.

obter_devolver_erro:			# Prepares the return value on failure.
    li   a0, 0			# Returns 0 to indicate failure.
    ret			# Returns to the caller.
