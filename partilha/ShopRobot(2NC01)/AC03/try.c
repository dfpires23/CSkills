#include <stdio.h>
#include <stdlib.h>
#include "insert_event.h"

int main(int argc, char **argv)
{
    char *table[TABLE_SIZE];
    int n;
    int index;
    int before;
    int result;
    int i;

    if (argc != 4) {
        fprintf(stderr, "Uso: %s <n> <index> <evento>\n", argv[0]);
        return 1;
    }

    n = (int)strtol(argv[1], NULL, 10);
    index = (int)strtol(argv[2], NULL, 10);
    before = index;

    for (i = 0; i < TABLE_SIZE; ++i)
        table[i] = NULL;

    result = insert_event(table, n, &index, argv[3]);
    if (result)
        printf("ok: devolveu 1, index %d -> %d, table[%d]=\"%s\"\n",
               before, index, before, argv[3]);
    else
        printf("falhou: devolveu 0, index manteve-se em %d\n", index);
    return 0;
}
