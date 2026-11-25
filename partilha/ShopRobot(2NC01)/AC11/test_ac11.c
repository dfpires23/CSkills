#include "median.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>

int main(void) {
    int m;

    /* odd length: sorts the vector and returns the middle */
    int a[] = {9, 1, 5};
    m = -1;
    assert(median(a, 3, &m) == 1);
    assert(m == 5);
    assert(a[0] == 1 && a[1] == 5 && a[2] == 9);

    /* single element */
    int b[] = {7};
    assert(median(b, 1, &m) == 1);
    assert(m == 7);

    /* even length */
    int c[] = {4, 1, 3, 2};
    assert(median(c, 4, &m) == 1);
    assert(m == 2);
    assert(c[0] == 1 && c[1] == 2 && c[2] == 3 && c[3] == 4);

    /* negative average truncates toward zero */
    int d[] = {-4, -1};
    assert(median(d, 2, &m) == 1);
    assert(m == -2);

    /* mixed extremes */
    int e[] = {INT_MIN, INT_MAX};
    assert(median(e, 2, &m) == 1);
    assert(m == 0);

    /* same extremes: no overflow */
    int f[] = {INT_MAX, INT_MAX};
    assert(median(f, 2, &m) == 1);
    assert(m == INT_MAX);
    int g[] = {INT_MIN, INT_MIN};
    assert(median(g, 2, &m) == 1);
    assert(m == INT_MIN);

    /* repeated values */
    int h[] = {3, 3, 3};
    assert(median(h, 3, &m) == 1);
    assert(m == 3);

    /* positive average truncates toward zero */
    int i[] = {1, 2};
    assert(median(i, 2, &m) == 1);
    assert(m == 1);

    /* invalid length: me = 0, vector unchanged */
    int j[] = {3, 1, 2};
    m = 55;
    assert(median(j, 0, &m) == 0);
    assert(m == 0);
    m = 55;
    assert(median(j, -1, &m) == 0);
    assert(m == 0);
    assert(j[0] == 3 && j[1] == 1 && j[2] == 2);

    /* NULL vector: failure, me = 0 */
    m = 55;
    assert(median(NULL, 3, &m) == 0);
    assert(m == 0);

    /* NULL me: failure, vector unchanged */
    assert(median(j, 3, NULL) == 0);
    assert(j[0] == 3 && j[1] == 1 && j[2] == 2);

    printf("AC11: all tests passed\n");
    return 0;
}
