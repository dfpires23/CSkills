#include "insert_event.h"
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

static void run_case(const char *id, int n, int initial, int success) {
    struct {
        uint32_t before;
        char *slots[TABLE_SIZE];
        uint32_t after;
    } table;
    struct { int before; int value; int after; } index = {123, initial, 456};
    char existing[] = "Existing";
    char event[] = "Crash";
    table.before = 0x12345678;
    table.after = 0x87654321;
    for (int i = 0; i < TABLE_SIZE; ++i) table.slots[i] = existing;

    int result = insert_event(table.slots, n, &index.value, event);
    check(result == success, id, "return value");
    check(index.value == (success ? initial + 1 : initial), id, "index");
    check(index.before == 123 && index.after == 456, id, "index guards");
    check(table.before == 0x12345678 && table.after == 0x87654321,
          id, "table guards");
    for (int i = 0; i < TABLE_SIZE; ++i) {
        check(table.slots[i] == (success && i == initial ? event : existing),
              id, "target pointer and other slots");
    }
    check(strcmp(event, "Crash") == 0 && strcmp(existing, "Existing") == 0,
          id, "strings unchanged");
}

int main(void) {
    run_case("AC03-T01", 50, 0, 1);
    run_case("AC03-T02", 50, 49, 1);
    run_case("AC03-T03", 50, 50, 0);
    run_case("AC03-T04", 50, -1, 0);
    run_case("AC03-T04", 50, 51, 0);
    run_case("AC03-T04", 0, 0, 0);
    run_case("AC03-T04", -1, 0, 0);
    run_case("AC03-T04", 51, 0, 0);
    run_case("AC03-T04", INT_MAX, 0, 0);
    run_case("AC03-T04", INT_MIN, 0, 0);
    run_case("AC03-T04", 50, INT_MIN, 0);
    run_case("AC03-T04", 50, INT_MAX, 0);
    run_case("AC03-T07", 1, 0, 1);
    run_case("AC03-T07", 1, 1, 0);

    char *table[TABLE_SIZE] = {0};
    char event[] = "Crash";
    char empty[] = "";
    int index = 0;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        check(insert_event(table, TABLE_SIZE, &index, event) == 1,
              "AC03-T05", "repeated insertion succeeds");
        check(index == i + 1, "AC03-T05", "sequential index");
        check(table[i] == event, "AC03-T05", "borrowed pointer");
    }
    check(insert_event(table, TABLE_SIZE, &index, empty) == 0,
          "AC03-T03", "reject insertion after filling");
    check(index == TABLE_SIZE, "AC03-T03", "full index unchanged");
    for (int i = 0; i < TABLE_SIZE; ++i)
        check(table[i] == event, "AC03-T03", "full table unchanged");

    event[0] = 'c';
    check(table[0][0] == 'c' && table[49][0] == 'c',
          "AC03-T06", "stored addresses refer to caller-owned string");
    index = 0;
    check(insert_event(table, 1, &index, empty) == 1,
          "AC03-T08", "empty name accepted");
    check(table[0] == empty && index == 1, "AC03-T08", "empty name pointer");

    printf("insert_event: %u checks, %u failures\n", checks, failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
