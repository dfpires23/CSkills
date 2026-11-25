#include <assert.h>
#include <limits.h>
#include <stdio.h>

#include "get_step_event.h"
#include "../AC05/insert_step_event.h"

int main(void)
{
    int steps[16] = {0x0001FFFF, 0x0002000A, 0, 0x00018000, 0x00017FFF};
    short int event[3] = {11, 99, 12};
    short int penalty[3] = {21, 99, 22};
    int original[16];
    const short int expected_event[] = {1, 2, 0, 1, 1};
    const short int expected_penalty[] = {-1, 10, 0, SHRT_MIN, SHRT_MAX};

    for (int i = 0; i < 16; ++i) {
        original[i] = steps[i];
    }
    for (int i = 0; i < 5; ++i) {
        assert(get_step_event(steps, 16, i, &event[1], &penalty[1]) == 1);
        assert(event[1] == expected_event[i] && penalty[1] == expected_penalty[i]);
    }
    assert(steps[0] == 0x0001FFFF);

    const int invalid_index[] = {-1, 16, 17};
    for (int i = 0; i < 3; ++i) {
        event[1] = penalty[1] = 99;
        assert(get_step_event(steps, 16, invalid_index[i], &event[1], &penalty[1]) == 0);
        assert(event[1] == 0 && penalty[1] == 0);
    }

    event[1] = penalty[1] = 99;
    assert(get_step_event(steps, 0, 0, &event[1], &penalty[1]) == 0);
    assert(event[1] == 0 && penalty[1] == 0);
    event[1] = penalty[1] = 99;
    assert(get_step_event(steps, -1, 0, &event[1], &penalty[1]) == 0);
    assert(event[1] == 0 && penalty[1] == 0);
    event[1] = penalty[1] = 99;
    assert(get_step_event(NULL, 16, 0, &event[1], &penalty[1]) == 0);
    assert(event[1] == 0 && penalty[1] == 0);

    event[1] = penalty[1] = 99;
    assert(get_step_event(steps, 16, 0, &event[1], NULL) == 0 && event[1] == 0);
    assert(get_step_event(steps, 16, 0, NULL, &penalty[1]) == 0 && penalty[1] == 0);

    for (int i = 0; i < 16; ++i) {
        assert(steps[i] == original[i]);
    }

    const short int values[] = {0, 1, -1, SHRT_MIN, SHRT_MAX};
    for (size_t i = 0; i < sizeof values / sizeof values[0]; ++i) {
        for (size_t j = 0; j < sizeof values / sizeof values[0]; ++j) {
            int last = 15;
            assert(insert_step_event(steps, 16, &last, values[i], values[j]) == 1 && last == 16);
            int packed = steps[15];
            assert(get_step_event(steps, 16, 15, &event[1], &penalty[1]) == 1);
            assert(event[1] == values[i] && penalty[1] == values[j]);
            assert(steps[15] == packed);
        }
    }
    assert(event[0] == 11 && event[2] == 12);
    assert(penalty[0] == 21 && penalty[2] == 22);

    puts("AC06 (get_step_event): testes passaram.");
    return 0;
}
