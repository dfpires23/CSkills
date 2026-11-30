.global insert_event

.text
# int insert_event(char *table[TABLE_SIZE], int n, int *index, char *event)
# a0 = table, a1 = n, a2 = index (pointer), a3 = event
# t0 = TABLE_SIZE (50), t1 = *index, t2 = address of table[*index]
insert_event:
    # check the pointers
    beqz a0, fail          # table == NULL
    beqz a2, fail          # index == NULL
    beqz a3, fail          # event == NULL

    # check n
    blez a1, fail          # n <= 0
    li t0, 50              # TABLE_SIZE
    blt t0, a1, fail       # n > TABLE_SIZE

    # check the index
    lw t1, 0(a2)           # t1 = *index
    bltz t1, fail          # negative index
    bge t1, a1, fail       # index >= n: no room

    # table[*index] = event
    slli t2, t1, 2         # a pointer takes 4 bytes: offset = index * 4
    add t2, a0, t2         # &table[*index]
    sw a3, 0(t2)

    # next free entry
    addi t1, t1, 1
    sw t1, 0(a2)
    li a0, 1
    ret

fail:
    li a0, 0
    ret
