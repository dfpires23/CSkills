#include "insert_step_event.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define N 16

int main(void) {
    /* buf[0] and buf[N + 1] are sentinels around the array */
    int buf[N + 2] = {0};
    int *steps = buf + 1;
    int index = 0;
    buf[0] = 99;
    buf[N + 1] = 99;

    /* first insert: tindex 1, penalty -1 (0xFFFF) */
    assert(insert_step_event(steps, N, &index, 1, -1) == 1);
    assert((unsigned int)steps[0] == 0x0001FFFFu);
    assert(index == 1);
    assert(steps[1] == 0);

    /* second insert: tindex 2, penalty 10 */
    assert(insert_step_event(steps, N, &index, 2, 10) == 1);
    assert((unsigned int)steps[1] == 0x0002000Au);
    assert(steps[0] != 0 && index == 2);

    /* the two halves do not disturb each other */
    index = 0;
    assert(insert_step_event(steps, N, &index, 0, -1) == 1);
    assert((unsigned int)steps[0] ==
           0x0000FFFFu); /* negative penalty keeps tindex 0 */
    index = 0;
    assert(insert_step_event(steps, N, &index, -1, 0) == 1);
    assert((unsigned int)steps[0] == 0xFFFF0000u);
    index = 0;
    assert(insert_step_event(steps, N, &index, 1, 0) == 1);
    assert((unsigned int)steps[0] == 0x00010000u);
    index = 0;
    assert(insert_step_event(steps, N, &index, 0, 0) == 1);
    assert(steps[0] == 0);

    /* limits of short int */
    index = 0;
    assert(insert_step_event(steps, N, &index, 32767, -32768) == 1);
    assert((unsigned int)steps[0] == 0x7FFF8000u);
    index = 0;
    assert(insert_step_event(steps, N, &index, -32768, 32767) == 1);
    assert((unsigned int)steps[0] == 0x80007FFFu);
    index = 0;
    assert(insert_step_event(steps, N, &index, -1, -1) == 1);
    assert((unsigned int)steps[0] == 0xFFFFFFFFu);

    /* fill the 16 entries, then one more insert fails and nothing changes */
    memset(buf, 0, sizeof buf);
    buf[0] = 99;
    buf[N + 1] = 99;
    index = 0;
    for (int i = 0; i < N; i++) {
        assert(insert_step_event(steps, N, &index, i, -i) == 1);
        assert(index == i + 1);
    }
    for (int i = 0; i < N; i++) {
        assert((unsigned int)steps[i] ==
               (((unsigned int)i << 16) | ((unsigned int)(-i) & 0xFFFFu)));
    }
    assert(insert_step_event(steps, N, &index, 5, 5) == 0);
    assert(index == N);
    assert(buf[0] == 99 && buf[N + 1] == 99); /* sentinels */

    /* smaller n: the entry n is not written */
    memset(buf, 0, sizeof buf);
    index = 0;
    assert(insert_step_event(steps, 3, &index, 1, 1) == 1);
    assert(insert_step_event(steps, 3, &index, 2, 2) == 1);
    assert(insert_step_event(steps, 3, &index, 3, 3) == 1);
    assert(insert_step_event(steps, 3, &index, 4, 4) == 0);
    assert(index == 3 && steps[3] == 0);

    /* index does not start at 0 */
    memset(buf, 0, sizeof buf);
    index = 5;
    assert(insert_step_event(steps, N, &index, 2, 10) == 1);
    assert((unsigned int)steps[5] == 0x0002000Au);
    assert(steps[4] == 0 && steps[6] == 0 && index == 6);

    /* index at or after n: no room */
    index = N;
    assert(insert_step_event(steps, N, &index, 1, 1) == 0);
    assert(index == N && buf[N + 1] == 0);
    index = 40;
    assert(insert_step_event(steps, N, &index, 1, 1) == 0);
    assert(index == 40);

    /* negative index: fails without writing before the array */
    index = -1;
    assert(insert_step_event(steps, N, &index, 1, 1) == 0);
    assert(index == -1 && buf[0] == 0);

    /* invalid n */
    index = 0;
    assert(insert_step_event(steps, 0, &index, 1, 1) == 0);
    assert(insert_step_event(steps, -1, &index, 1, 1) == 0);
    assert(index == 0 && steps[0] == 0);

    /* NULL pointers */
    assert(insert_step_event(NULL, N, &index, 1, 1) == 0);
    assert(insert_step_event(steps, N, NULL, 1, 1) == 0);
    assert(index == 0 && steps[0] == 0);

    printf("AC05: all tests passed\n");
    return 0;
}
