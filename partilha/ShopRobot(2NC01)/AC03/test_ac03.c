#include "insert_event.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define TABLE_SIZE 50

int main(void) {
    /* buf[0] and buf[TABLE_SIZE + 1] are sentinels around the table */
    char *buf[TABLE_SIZE + 2] = {0};
    char **table = buf + 1;
    int index = 0;
    char e1[] = "boot";
    char e2[] = "crash";
    char e3[] = "low battery";
    char e4[] = "";

    /* first insert: pointer is stored (not copied), index moves */
    assert(insert_event(table, 3, &index, e1) == 1);
    assert(table[0] == e1);
    assert(index == 1);
    assert(table[1] == NULL);

    /* fill the table up to n */
    assert(insert_event(table, 3, &index, e2) == 1);
    assert(insert_event(table, 3, &index, e3) == 1);
    assert(table[1] == e2 && table[2] == e3);
    assert(index == 3);

    /* full: fails and nothing changes */
    assert(insert_event(table, 3, &index, e4) == 0);
    assert(index == 3);
    assert(table[0] == e1 && table[1] == e2 && table[2] == e3);
    assert(table[3] == NULL); /* entry n is not written */

    /* n = 1: one insert, then full */
    char *one[TABLE_SIZE] = {0};
    index = 0;
    assert(insert_event(one, 1, &index, e1) == 1);
    assert(index == 1 && one[0] == e1);
    assert(insert_event(one, 1, &index, e2) == 0);
    assert(index == 1 && one[0] == e1 && one[1] == NULL);

    /* index does not start at 0 */
    memset(buf, 0, sizeof buf);
    index = 5;
    assert(insert_event(table, 10, &index, e2) == 1);
    assert(table[5] == e2 && table[4] == NULL && table[6] == NULL);
    assert(index == 6);

    /* empty string is a valid event */
    assert(insert_event(table, 10, &index, e4) == 1);
    assert(table[6] == e4 && index == 7);

    /* index at or after n: no room */
    index = 10;
    assert(insert_event(table, 10, &index, e1) == 0);
    assert(index == 10 && table[10] == NULL);
    index = 20;
    assert(insert_event(table, 10, &index, e1) == 0);
    assert(index == 20 && table[20] == NULL);

    /* negative index: fails without writing before the table */
    index = -1;
    assert(insert_event(table, 10, &index, e1) == 0);
    assert(index == -1);
    assert(buf[0] == NULL);

    /* full capacity: n = TABLE_SIZE */
    memset(buf, 0, sizeof buf);
    index = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        assert(insert_event(table, TABLE_SIZE, &index, e1) == 1);
        assert(index == i + 1);
    }
    for (int i = 0; i < TABLE_SIZE; i++) {
        assert(table[i] == e1);
    }
    assert(insert_event(table, TABLE_SIZE, &index, e2) == 0);
    assert(index == TABLE_SIZE);
    assert(buf[0] == NULL && buf[TABLE_SIZE + 1] == NULL); /* sentinels */

    /* invalid n: 0, negative and above TABLE_SIZE */
    memset(buf, 0, sizeof buf);
    index = 0;
    assert(insert_event(table, 0, &index, e1) == 0);
    assert(insert_event(table, -1, &index, e1) == 0);
    assert(insert_event(table, TABLE_SIZE + 1, &index, e1) == 0);
    assert(index == 0 && table[0] == NULL);

    /* NULL pointers */
    assert(insert_event(NULL, 3, &index, e1) == 0);
    assert(insert_event(table, 3, NULL, e1) == 0);
    assert(insert_event(table, 3, &index, NULL) == 0);
    assert(index == 0 && table[0] == NULL);

    printf("AC03: all tests passed\n");
    return 0;
}
