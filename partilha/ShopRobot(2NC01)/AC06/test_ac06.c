#include "get_step_event.h"
#include <assert.h>
#include <stdio.h>

#define N 16

int main(void) {
    int steps[N] = {0};
    /* out[0] and out[3] are sentinels around the two outputs */
    short out[4] = {7, 111, 222, 7};
    short *tindex = &out[1];
    short *penalty = &out[2];

    steps[0] = (int)0x0001FFFFu; /* tindex 1, penalty -1 */
    steps[3] = (int)0x0002000Au; /* tindex 2, penalty 10 */
    steps[4] = (int)0x7FFF8000u; /* tindex 32767, penalty -32768 */
    steps[5] = (int)0x80007FFFu; /* tindex -32768, penalty 32767 */
    steps[6] = (int)0xFFFFFFFFu; /* tindex -1, penalty -1 */
    steps[7] = (int)0x0000FFFFu; /* tindex 0, penalty -1 */
    steps[8] = (int)0xFFFF0000u; /* tindex -1, penalty 0 */

    /* the two values of the figure of the specification */
    assert(get_step_event(steps, N, 0, tindex, penalty) == 1);
    assert(*tindex == 1 && *penalty == -1);
    assert(get_step_event(steps, N, 3, tindex, penalty) == 1);
    assert(*tindex == 2 && *penalty == 10);

    /* empty entry and limits of short int */
    assert(get_step_event(steps, N, 1, tindex, penalty) == 1);
    assert(*tindex == 0 && *penalty == 0);
    assert(get_step_event(steps, N, 4, tindex, penalty) == 1);
    assert(*tindex == 32767 && *penalty == -32768);
    assert(get_step_event(steps, N, 5, tindex, penalty) == 1);
    assert(*tindex == -32768 && *penalty == 32767);
    assert(get_step_event(steps, N, 6, tindex, penalty) == 1);
    assert(*tindex == -1 && *penalty == -1);
    assert(get_step_event(steps, N, 7, tindex, penalty) == 1);
    assert(*tindex == 0 && *penalty == -1);
    assert(get_step_event(steps, N, 8, tindex, penalty) == 1);
    assert(*tindex == -1 && *penalty == 0);

    /* only the 2 bytes of each output are written */
    assert(out[0] == 7 && out[3] == 7);

    /* every entry of a full array */
    for (int i = 0; i < N; i++) {
        steps[i] =
            (int)(((unsigned int)i << 16) | ((unsigned int)(-i) & 0xFFFFu));
    }
    for (int i = 0; i < N; i++) {
        assert(get_step_event(steps, N, i, tindex, penalty) == 1);
        assert(*tindex == i && *penalty == -i);
    }

    /* index outside the array: fails and clears both outputs */
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, N, N, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, N, -1, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, N, 100, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);

    /* smaller n: the entry n exists in memory but is out of range */
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, 3, 3, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);
    assert(get_step_event(steps, 3, 2, tindex, penalty) == 1);
    assert(*tindex == 2 && *penalty == -2);

    /* invalid n */
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, 0, 0, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, -1, 0, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);

    /* NULL pointers: the outputs that exist are cleared */
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(NULL, N, 0, tindex, penalty) == 0);
    assert(*tindex == 0 && *penalty == 0);
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, N, 0, NULL, penalty) == 0);
    assert(*tindex == 111 && *penalty == 0);
    *tindex = 111;
    *penalty = 222;
    assert(get_step_event(steps, N, 0, tindex, NULL) == 0);
    assert(*tindex == 0 && *penalty == 222);
    assert(get_step_event(steps, N, 0, NULL, NULL) == 0);

    /* the array is never changed */
    for (int i = 0; i < N; i++) {
        assert((unsigned int)steps[i] ==
               (((unsigned int)i << 16) | ((unsigned int)(-i) & 0xFFFFu)));
    }
    assert(out[0] == 7 && out[3] == 7);

    printf("AC06: all tests passed\n");
    return 0;
}
