#include "get_event.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(void *) == 4, "RV32 pointers required");
_Static_assert(sizeof(int) == 4, "32-bit int required");

static unsigned checks;
static unsigned failures;

static void check(int condition, const char *id, const char *detail) {
    ++checks;
    if (!condition) {
        ++failures;
        fprintf(stderr, "FAIL %s: %s\n", id, detail);
    }
}

static void fill(char **slots, char *value) {
    for (int i = 0; i < TABLE_SIZE; ++i)
        slots[i] = value;
}

static void check_slots(const char *id, char **slots, char **snapshot) {
    for (int i = 0; i < TABLE_SIZE; ++i)
        check(slots[i] == snapshot[i], id, "table unchanged");
}

int main(void) {
    struct {
        uint32_t before;
        char *slots[TABLE_SIZE];
        uint32_t after;
    } table;
    char first[] = "Crash";
    char last[] = "Halt";
    char other[] = "Existing";
    char empty[] = "";
    char *snapshot[TABLE_SIZE];

    table.before = 0x12345678;
    table.after = 0x87654321;
    fill(table.slots, other);
    table.slots[0] = first;
    table.slots[TABLE_SIZE - 1] = last;
    memcpy(snapshot, table.slots, sizeof snapshot);

    check(get_event(table.slots, TABLE_SIZE, 0) == first,
          "AC04-T01", "first pointer");
    check(get_event(table.slots, TABLE_SIZE, TABLE_SIZE - 1) == last,
          "AC04-T01", "last pointer");
    check(get_event(table.slots, 1, 0) == first,
          "AC04-T01", "minimum capacity");
    table.slots[2] = empty;
    check(get_event(table.slots, 3, 2) == empty,
          "AC04-T01", "empty name pointer");
    table.slots[2] = other;
    check_slots("AC04-T01", table.slots, snapshot);
    check(table.before == 0x12345678 && table.after == 0x87654321,
          "AC04-T01", "table guards");

    check(get_event(table.slots, TABLE_SIZE, -1) == NULL,
          "AC04-T02", "index -1");
    check(get_event(table.slots, TABLE_SIZE, INT_MIN) == NULL,
          "AC04-T02", "index INT_MIN");
    check_slots("AC04-T02", table.slots, snapshot);

    check(get_event(table.slots, TABLE_SIZE, TABLE_SIZE) == NULL,
          "AC04-T03", "index n");
    check(get_event(table.slots, TABLE_SIZE, TABLE_SIZE + 1) == NULL,
          "AC04-T03", "index n+1");
    check(get_event(table.slots, 1, 1) == NULL,
          "AC04-T03", "index n when n is 1");
    check(get_event(table.slots, TABLE_SIZE, INT_MAX) == NULL,
          "AC04-T03", "index INT_MAX");
    check_slots("AC04-T03", table.slots, snapshot);

    check(get_event(table.slots, 0, 0) == NULL, "AC04-T04", "n=0");
    check(get_event(table.slots, -1, 0) == NULL, "AC04-T04", "n=-1");
    check(get_event(table.slots, 51, 0) == NULL, "AC04-T04", "n=51");
    check(get_event(table.slots, INT_MAX, 0) == NULL, "AC04-T04", "n=INT_MAX");
    check(get_event(table.slots, INT_MIN, 0) == NULL, "AC04-T04", "n=INT_MIN");
    check(get_event(NULL, TABLE_SIZE, 0) == NULL, "AC04-T04", "null table");
    check_slots("AC04-T04", table.slots, snapshot);
    check(strcmp(first, "Crash") == 0 && strcmp(last, "Halt") == 0 &&
              strcmp(other, "Existing") == 0,
          "AC04-T04", "strings unchanged");

    table.slots[1] = NULL;
    check(get_event(table.slots, TABLE_SIZE, 1) == NULL,
          "AC04-T05", "valid slot containing NULL");
    check(get_event(table.slots, TABLE_SIZE, 0) == first,
          "AC04-T05", "neighbour remains readable");
    table.slots[1] = other;
    check_slots("AC04-T05", table.slots, snapshot);

    check(get_event(table.slots, TABLE_SIZE, 0) == first, "AC04-T06", "lookup");
    check_slots("AC04-T06", table.slots, snapshot);
    check(table.before == 0x12345678 && table.after == 0x87654321,
          "AC04-T06", "table guards");
    check(strcmp(first, "Crash") == 0 && strcmp(last, "Halt") == 0 &&
              strcmp(other, "Existing") == 0,
          "AC04-T06", "strings unchanged");

    first[0] = 'c';
    check(get_event(table.slots, TABLE_SIZE, 0) == first &&
              get_event(table.slots, TABLE_SIZE, 0)[0] == 'c',
          "AC04-T01", "stored address refers to caller-owned string");

    printf("get_event: %u checks, %u failures\n", checks, failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
