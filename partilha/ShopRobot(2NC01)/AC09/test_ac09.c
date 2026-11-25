#include "extract_data.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

/* success: checks return value and both outputs */
static void check_ok(const char *s, int exp_t, int exp_h) {
    char copy[200];
    int t = 99, h = 99;
    strcpy(copy, s);
    assert(extract_data(copy, &t, &h) == 1);
    assert(t == exp_t && h == exp_h);
    assert(strcmp(copy, s) == 0); /* input unchanged */
}

/* failure: checks return value and both outputs set to 0 */
static void check_fail(const char *s) {
    char copy[200];
    int t = 99, h = 99;
    strcpy(copy, s);
    assert(extract_data(copy, &t, &h) == 0);
    assert(t == 0 && h == 0);
    assert(strcmp(copy, s) == 0);
}

int main(void) {
    /* normal */
    check_ok("{\"hum\":60,\"temp\":21}", 21, 60);
    check_ok("{\"hum\":45, \"temp\":23}", 23, 45);
    check_ok("{\"hum\":-1,\"temp\":0}", 0, -1);

    /* reversed key order, extra spaces, negative */
    check_ok(" { \"temp\" : -5, \"hum\" : 60 } ", -5, 60);

    /* tabs, CR and LF between tokens */
    check_ok("\t{\r\n\"hum\"\t:\r\n7 ,\n\"temp\":8\r\n}\n", 8, 7);

    /* integer limits */
    check_ok("{\"temp\":-2147483648,\"hum\":2147483647}", INT_MIN, INT_MAX);

    /* leading zeros and minus zero are accepted */
    check_ok("{\"hum\":007,\"temp\":-0}", 0, 7);

    /* decimal values must fail */
    check_fail("{\"hum\":60,\"temp\":21.5}");
    check_fail("{\"hum\":60.0,\"temp\":21}");

    /* missing, duplicate, wrong or extra key */
    check_fail("{\"hum\":60}");
    check_fail("{\"temp\":1,\"temp\":2}");
    check_fail("{\"hum\":1,\"x\":2}");
    check_fail("{\"hum\":1,\"temps\":2}");
    check_fail("{\"hum\":1,\"temp\":2,\"x\":3}");

    /* malformed */
    check_fail("");
    check_fail("   ");
    check_fail("{\"hum\":1,\"temp\":2");
    check_fail("\"hum\":1,\"temp\":2}");
    check_fail("{\"hum\":\"1\",\"temp\":2}");
    check_fail("{\"hum\":1,\"temp\":2}x");
    check_fail("{\"hum\":1,\"temp\":2}}");
    check_fail("{\"hum\":,\"temp\":2}");
    check_fail("{\"hum\":-,\"temp\":2}");
    check_fail("{\"hum\":1 \"temp\":2}");
    check_fail("{\"hum\":1,\"temp\":2,}");
    check_fail("{\"hum\" 1,\"temp\":2}");
    check_fail("{\"hum\":+1,\"temp\":2}");
    check_fail("{\"hum\":1e2,\"temp\":2}");

    /* overflow */
    check_fail("{\"hum\":2147483648,\"temp\":1}");
    check_fail("{\"hum\":1,\"temp\":-2147483649}");
    check_fail("{\"hum\":99999999999,\"temp\":1}");

    /* failure after a valid first value: outputs still 0 */
    check_fail("{\"hum\":60,\"temp\":}");
    check_fail("{\"temp\":21,\"hum\":x}");

    /* NULL pointers: return 0 */
    int t = 99, h = 99;
    char s[] = "{\"hum\":60,\"temp\":21}";
    assert(extract_data(NULL, &t, &h) == 0);
    assert(t == 0 && h == 0);
    t = 99;
    h = 99;
    assert(extract_data(s, NULL, &h) == 0);
    assert(extract_data(s, &t, NULL) == 0);
    assert(t == 99 && h == 99);

    printf("AC09: all tests passed\n");
    return 0;
}
