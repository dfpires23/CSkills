#include "trim_string.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    /* both ends and middle */
    char a[] = "  hello   world  ";
    assert(trim_string(a) == 6);
    assert(strcmp(a, "hello world") == 0);

    /* already normalized */
    char b[] = "hello world";
    assert(trim_string(b) == 0);
    assert(strcmp(b, "hello world") == 0);

    /* empty string */
    char c[] = "";
    assert(trim_string(c) == 0);
    assert(strcmp(c, "") == 0);

    /* only spaces */
    char d[] = "   ";
    assert(trim_string(d) == 3);
    assert(strcmp(d, "") == 0);

    /* leading only, trailing only */
    char e[] = "  a";
    assert(trim_string(e) == 2);
    assert(strcmp(e, "a") == 0);
    char f[] = "a  ";
    assert(trim_string(f) == 2);
    assert(strcmp(f, "a") == 0);

    /* run in the middle */
    char g[] = "a   b";
    assert(trim_string(g) == 2);
    assert(strcmp(g, "a b") == 0);

    /* single space between words and single space only */
    char h[] = " ";
    assert(trim_string(h) == 1);
    assert(strcmp(h, "") == 0);

    /* other whitespace is not removed */
    char i[] = "\ta\n";
    assert(trim_string(i) == 0);
    assert(strcmp(i, "\ta\n") == 0);
    char j[] = "  a\t  b  ";
    assert(trim_string(j) == 5);
    assert(strcmp(j, "a\t b") == 0);

    /* bounds: sentinels must not change */
    char s[] = {'#', ' ', ' ', 'a', ' ', ' ', 'b', ' ', 0, '#'};
    int len = (int)strlen(s + 1);
    int removed = trim_string(s + 1);
    assert(s[0] == '#' && s[9] == '#');
    assert(strcmp(s + 1, "a b") == 0);
    assert(removed == len - (int)strlen(s + 1));

    /* NULL pointer */
    assert(trim_string(NULL) == 0);

    printf("AC12: all tests passed\n");
    return 0;
}
