#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#include "insert_step_event.h"

int main(void)
{
    int steps[16] = {0};
    int index = 0;

    assert(insert_step_event(steps, 16, &index, 1, -1) == 1);
    assert((uint32_t)steps[0] == 0x0001FFFFu && index == 1);
    assert(insert_step_event(steps, 16, &index, 2, 10) == 1);
    assert((uint32_t)steps[1] == 0x0002000Au && index == 2);

    steps[2] = 123;
    assert(insert_step_event(steps, 16, &index, 0, 0) == 1);
    assert(steps[2] == 0 && index == 3);
    assert(insert_step_event(steps, 16, &index, 1, SHRT_MIN) == 1);
    assert((uint32_t)steps[3] == 0x00018000u);
    assert(insert_step_event(steps, 16, &index, 1, SHRT_MAX) == 1);
    assert((uint32_t)steps[4] == 0x00017FFFu);

    index = 15;
    assert(insert_step_event(steps, 16, &index, -1, -1) == 1);
    assert((uint32_t)steps[15] == 0xFFFFFFFFu && index == 16);
    assert(insert_step_event(steps, 16, &index, 1, 0) == 0 && index == 16);
    assert((uint32_t)steps[15] == 0xFFFFFFFFu);

    index = -1;
    assert(insert_step_event(steps, 16, &index, 1, 0) == 0 && index == -1);
    index = 0;
    assert(insert_step_event(steps, 0, &index, 2, 0) == 0 && index == 0);
    assert(insert_step_event(steps, -1, &index, 2, 0) == 0 && index == 0);
    assert(insert_step_event(NULL, 16, &index, 2, 0) == 0 && index == 0);
    assert(insert_step_event(steps, 16, NULL, 2, 0) == 0);
    assert((uint32_t)steps[0] == 0x0001FFFFu);

    struct {
        int before;
        int entries[16];
        int after;
    } guarded = {12345, {0}, 23456};
    index = 0;
    for (int i = 0; i < 16; ++i) {
        assert(insert_step_event(guarded.entries, 16, &index, (short int)i, -1) == 1);
        assert(index == i + 1);
        for (int j = 0; j < 16; ++j) {
            uint32_t expected = j <= i ? ((uint32_t)j << 16) | 0xFFFFu : 0;
            assert((uint32_t)guarded.entries[j] == expected);
        }
    }
    assert(insert_step_event(guarded.entries, 16, &index, 0, 0) == 0 && index == 16);
    for (int i = 0; i < 16; ++i) {
        assert((uint32_t)guarded.entries[i] == (((uint32_t)i << 16) | 0xFFFFu));
    }
    assert(guarded.before == 12345 && guarded.after == 23456);

    puts("AC05 (insert_step_event): testes passaram.");
    return 0;
}
