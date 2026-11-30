.global get_event

.text
# char *get_event(char *table[TABLE_SIZE], int n, int index)
# a0 = table, a1 = n, a2 = index
# t0 = TABLE_SIZE (50), t1 = address of table[index]
get_event:
    # check the table
    beqz a0, null          # table == NULL

    # check n
    blez a1, null          # n <= 0
    li t0, 50              # TABLE_SIZE
    blt t0, a1, null       # n > TABLE_SIZE

    # check the index
    bltz a2, null          # negative index
    bge a2, a1, null       # index >= n

    # return table[index]
    slli t1, a2, 2         # a pointer takes 4 bytes: offset = index * 4
    add t1, a0, t1         # &table[index]
    lw a0, 0(t1)
    ret

null:
    li a0, 0
    ret
