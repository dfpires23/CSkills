#include "sort_array.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>

int main(void) {
    /* ascending */
    int a[] = {3, -1, 2, 2};
    assert(sort_array(a, 4, 1) == 1);
    assert(a[0] == -1 && a[1] == 2 && a[2] == 2 && a[3] == 3);

    /* descending */
    int b[] = {3, -1, 2, 2};
    assert(sort_array(b, 4, 0) == 1);
    assert(b[0] == 3 && b[1] == 2 && b[2] == 2 && b[3] == -1);

    /* one element and repeated values */
    int c[] = {7};
    assert(sort_array(c, 1, 1) == 1);
    assert(c[0] == 7);
    int d[] = {2, 2, 2};
    assert(sort_array(d, 3, 0) == 1);
    assert(d[0] == 2 && d[1] == 2 && d[2] == 2);

    /* already sorted and reversed */
    int e[] = {1, 2, 3, 4};
    assert(sort_array(e, 4, 1) == 1);
    assert(e[0] == 1 && e[1] == 2 && e[2] == 3 && e[3] == 4);
    int f[] = {4, 3, 2, 1};
    assert(sort_array(f, 4, 1) == 1);
    assert(f[0] == 1 && f[1] == 2 && f[2] == 3 && f[3] == 4);

    /* integer limits (signed comparison) */
    int g[] = {INT_MAX, 0, INT_MIN};
    assert(sort_array(g, 3, 1) == 1);
    assert(g[0] == INT_MIN && g[1] == 0 && g[2] == INT_MAX);

    /* invalid length: array unchanged */
    int h[] = {3, 1, 2};
    assert(sort_array(h, 0, 1) == 0);
    assert(sort_array(h, -1, 1) == 0);
    assert(h[0] == 3 && h[1] == 1 && h[2] == 2);

    /* invalid order: array unchanged */
    assert(sort_array(h, 3, 2) == 0);
    assert(sort_array(h, 3, -1) == 0);
    assert(h[0] == 3 && h[1] == 1 && h[2] == 2);

    /* NULL vector */
    assert(sort_array(NULL, 3, 1) == 0);

    /* boundaries: sentinels must not change */
    int s[] = {99, 3, 1, 2, 99};
    assert(sort_array(s + 1, 3, 1) == 1);
    assert(s[0] == 99 && s[4] == 99);
    assert(s[1] == 1 && s[2] == 2 && s[3] == 3);

    printf("AC10: all tests passed\n");
    return 0;
}
