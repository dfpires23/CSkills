#include "get_rnd_value.h"
#include <assert.h>
#include <stdio.h>

#define CALLS 200

int main(void) {
    int seen[16] = {0};
    int different = 0;
    int high = 0;
    volatile int work = 0;

    /* every value is in the range 0..15; the pause changes between calls */
    for (int i = 0; i < CALLS; i++) {
        unsigned char v = get_rnd_value();
        assert(v <= 15);
        seen[v] = 1;
        for (int j = 0; j < i; j++) {
            work = work + 1;
        }
    }

    /* the counter is not constant: more than one value shows up */
    for (int v = 0; v < 16; v++) {
        different = different + seen[v];
    }
    assert(different > 1);

    /* the upper values (8..15) show up too, so all 4 bits are used */
    for (int v = 8; v < 16; v++) {
        high = high + seen[v];
    }
    assert(high > 0);

    printf("AC07: all tests passed\n");
    return 0;
}
