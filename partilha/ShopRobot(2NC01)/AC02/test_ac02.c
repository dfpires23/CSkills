#include "../AC01/encrypt_data.h"
#include "decrypt_data.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char out[120];

    /* normal */
    char a[] = "bcd";
    assert(decrypt_data(a, 1, out) == 1);
    assert(strcmp(out, "abc") == 0);
    assert(strcmp(a, "bcd") == 0); /* input unchanged */

    /* key 0, key 90 and key 180 keep the text; key 91 is the same as key 1 */
    assert(decrypt_data(a, 0, out) == 1);
    assert(strcmp(out, "bcd") == 0);
    assert(decrypt_data(a, 90, out) == 1);
    assert(strcmp(out, "bcd") == 0);
    assert(decrypt_data(a, 180, out) == 1);
    assert(strcmp(out, "bcd") == 0);
    assert(decrypt_data(a, 91, out) == 1);
    assert(strcmp(out, "abc") == 0);

    /* wrap around at both ends of the range */
    char b[] = "!\"";
    assert(decrypt_data(b, 1, out) == 1);
    assert(strcmp(out, "z!") == 0);
    char c[] = "yz";
    assert(decrypt_data(c, 89, out) == 1);
    assert(strcmp(out, "z!") == 0);

    /* big key: UINT_MAX % 90 = 75, so 'l' goes back to '!' (unsigned remainder)
     */
    char d[] = "l";
    assert(decrypt_data(d, UINT_MAX, out) == 1);
    assert(strcmp(out, "!") == 0);

    /* every character of the range */
    char e[2] = {0, 0};
    for (int ch = 33; ch <= 122; ch++) {
        e[0] = (char)ch;
        assert(decrypt_data(e, 7, out) == 1);
        assert(out[1] == 0);
        assert(out[0] == 33 + (ch - 33 - 7 + 90) % 90);
    }

    /* empty string */
    char f[] = "";
    strcpy(out, "XXXX");
    assert(decrypt_data(f, 5, out) == 1);
    assert(out[0] == '\0');

    /* invalid characters: space, '{', DEL, byte above 127 */
    char *bad[] = {"ab c", "ab{", "\x7f", "ab\xff", " "};
    for (int i = 0; i < 5; i++) {
        strcpy(out, "XXXX");
        assert(decrypt_data(bad[i], 3, out) == 0);
        assert(out[0] == '\0');
    }

    /* NULL pointers */
    strcpy(out, "XXXX");
    assert(decrypt_data(NULL, 1, out) == 0);
    assert(out[0] == '\0');
    assert(decrypt_data(a, 1, NULL) == 0);

    /* boundaries: sentinels around out must not change */
    char s[6];
    memset(s, '#', sizeof s);
    assert(decrypt_data(a, 1, s + 1) == 1);
    assert(s[0] == '#' && s[5] == '#');
    assert(strcmp(s + 1, "abc") == 0);

    /* round trip with encrypt_data: all 90 characters, several keys */
    char all[91];
    char mid[91];
    char back[91];
    for (int i = 0; i < 90; i++) {
        all[i] = (char)(33 + i);
    }
    all[90] = '\0';
    unsigned int keys[] = {0, 1, 45, 89, 90, 12345, UINT_MAX};
    for (int i = 0; i < 7; i++) {
        assert(encrypt_data(all, keys[i], mid) == 1);
        assert(decrypt_data(mid, keys[i], back) == 1);
        assert(strcmp(back, all) == 0);
    }

    printf("AC02: all tests passed\n");
    return 0;
}
