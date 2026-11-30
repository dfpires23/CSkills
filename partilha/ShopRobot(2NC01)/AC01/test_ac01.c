#include "encrypt_data.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char out[20];

    /* normal */
    char a[] = "abc";
    assert(encrypt_data(a, 1, out) == 1);
    assert(strcmp(out, "bcd") == 0);
    assert(strcmp(a, "abc") == 0); /* input unchanged */

    /* key 0, key 90 and key 180 keep the text; key 91 is the same as key 1 */
    assert(encrypt_data(a, 0, out) == 1);
    assert(strcmp(out, "abc") == 0);
    assert(encrypt_data(a, 90, out) == 1);
    assert(strcmp(out, "abc") == 0);
    assert(encrypt_data(a, 180, out) == 1);
    assert(strcmp(out, "abc") == 0);
    assert(encrypt_data(a, 91, out) == 1);
    assert(strcmp(out, "bcd") == 0);

    /* wrap around at both ends of the range */
    char b[] = "z!";
    assert(encrypt_data(b, 1, out) == 1);
    assert(strcmp(out, "!\"") == 0);
    assert(encrypt_data(b, 89, out) == 1);
    assert(strcmp(out, "yz") == 0);

    /* big key: UINT_MAX % 90 = 75, so '!' becomes 'l' (unsigned remainder) */
    char c[] = "!";
    assert(encrypt_data(c, UINT_MAX, out) == 1);
    assert(strcmp(out, "l") == 0);

    /* every character of the range */
    char d[2] = {0, 0};
    for (int ch = 33; ch <= 122; ch++) {
        d[0] = (char)ch;
        assert(encrypt_data(d, 7, out) == 1);
        assert(out[1] == 0);
        assert(out[0] == 33 + (ch - 33 + 7) % 90);
    }

    /* empty string */
    char e[] = "";
    strcpy(out, "XXXX");
    assert(encrypt_data(e, 5, out) == 1);
    assert(out[0] == '\0');

    /* invalid characters: space, '{', DEL, byte above 127 */
    char *bad[] = {"ab c", "ab{", "\x7f", "ab\xff", " "};
    for (int i = 0; i < 5; i++) {
        strcpy(out, "XXXX");
        assert(encrypt_data(bad[i], 3, out) == 0);
        assert(out[0] == '\0');
    }

    /* NULL pointers */
    strcpy(out, "XXXX");
    assert(encrypt_data(NULL, 1, out) == 0);
    assert(out[0] == '\0');
    assert(encrypt_data(a, 1, NULL) == 0);

    /* boundaries: sentinels around out must not change */
    char s[6];
    memset(s, '#', sizeof s);
    assert(encrypt_data(a, 1, s + 1) == 1);
    assert(s[0] == '#' && s[5] == '#');
    assert(strcmp(s + 1, "bcd") == 0);

    printf("AC01: all tests passed\n");
    return 0;
}
