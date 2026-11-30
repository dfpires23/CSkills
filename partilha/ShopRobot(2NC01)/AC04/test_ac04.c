#include "get_event.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define TABLE_SIZE 50

int main(void) {
    /* buf[0] and buf[TABLE_SIZE + 1] hold "decoys" outside the table */
    char *buf[TABLE_SIZE + 2] = {0};
    char **table = buf + 1;
    char e1[] = "boot";
    char e2[] = "crash";
    char e3[] = "low battery";
    char decoy[] = "decoy";
    table[0] = e1;
    table[1] = e2;
    table[2] = e3;

    /* valid indexes: the same pointer is returned (not a copy) */
    assert(get_event(table, 3, 0) == e1);
    assert(get_event(table, 3, 1) == e2);
    assert(get_event(table, 3, 2) == e3);
    assert(strcmp(get_event(table, 3, 1), "crash") == 0);

    /* index outside the table: NULL, even if there is something there */
    table[3] = decoy;
    buf[0] = decoy;
    assert(get_event(table, 3, 3) == NULL); /* index == n */
    assert(get_event(table, 3, 4) == NULL);
    assert(get_event(table, 3, 1000) == NULL);
    assert(get_event(table, 3, -1) == NULL);
    assert(get_event(table, 3, -1000) == NULL);

    /* free (never filled) entry inside the table */
    assert(get_event(table, 10, 5) == NULL);

    /* n = 1 */
    assert(get_event(table, 1, 0) == e1);
    assert(get_event(table, 1, 1) == NULL);

    /* full capacity: n = TABLE_SIZE */
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = e1;
    }
    table[TABLE_SIZE - 1] = e3;
    buf[TABLE_SIZE + 1] = decoy;
    assert(get_event(table, TABLE_SIZE, 0) == e1);
    assert(get_event(table, TABLE_SIZE, TABLE_SIZE - 1) == e3);
    assert(get_event(table, TABLE_SIZE, TABLE_SIZE) == NULL);

    /* invalid n: 0, negative and above TABLE_SIZE */
    assert(get_event(table, 0, 0) == NULL);
    assert(get_event(table, -1, 0) == NULL);
    assert(get_event(table, TABLE_SIZE + 1, 0) == NULL);
    assert(get_event(table, TABLE_SIZE + 1, TABLE_SIZE) == NULL);

    /* NULL table */
    assert(get_event(NULL, 3, 0) == NULL);

    /* the table is not changed */
    assert(table[0] == e1 && table[TABLE_SIZE - 1] == e3);
    assert(buf[0] == decoy && buf[TABLE_SIZE + 1] == decoy);

    printf("AC04: all tests passed\n");
    return 0;
}
