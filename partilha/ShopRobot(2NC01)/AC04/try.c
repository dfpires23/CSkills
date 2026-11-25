#include <stdio.h>
#include <stdlib.h>
#include "get_event.h"

int main(int argc, char **argv)
{
    char *table[TABLE_SIZE];
    int n;
    int index;
    char *result;
    int i;

    if (argc < 3) {
        fprintf(stderr, "Uso: %s <n> <index> [evento...]\n", argv[0]);
        return 1;
    }

    n = (int)strtol(argv[1], NULL, 10);
    index = (int)strtol(argv[2], NULL, 10);

    for (i = 0; i < TABLE_SIZE; ++i)
        table[i] = NULL;
    for (i = 0; i < argc - 3 && i < TABLE_SIZE; ++i)
        table[i] = argv[i + 3];

    result = get_event(table, n, index);
    if (result != NULL)
        printf("\"%s\"\n", result);
    else
        printf("NULL\n");
    return 0;
}
