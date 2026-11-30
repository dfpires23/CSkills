#include "format_command.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    /* gth: command 01, no argument */
    assert((unsigned char)format_command("gth", 0) == 0x40);

    /* sli: command 10 + LED bits */
    assert((unsigned char)format_command("sli", 1) == 0x81);  /* RB */
    assert((unsigned char)format_command("sli", 2) == 0x82);  /* RS */
    assert((unsigned char)format_command("sli", 4) == 0x84);  /* GB */
    assert((unsigned char)format_command("sli", 8) == 0x88);  /* GS */
    assert((unsigned char)format_command("sli", 16) == 0x90); /* YB */
    assert((unsigned char)format_command("sli", 0) == 0x80);  /* all LEDs off */
    assert((unsigned char)format_command("sli", 31) == 0x9F); /* all LEDs on */
    assert((unsigned char)format_command("sli", 5) == 0x85);  /* RB + GB */

    /* gth with an argument is invalid */
    assert(format_command("gth", 1) == 0);
    assert(format_command("gth", -1) == 0);
    assert(format_command("gth", 64) == 0);

    /* sli with an argument that does not fit in the 5 LED bits */
    assert(format_command("sli", 32) == 0);
    assert(format_command("sli", 63) == 0);
    assert(format_command("sli", 64) == 0);
    assert(format_command("sli", -1) == 0);

    /* wrong names: letters, case, missing or extra characters */
    assert(format_command("", 0) == 0);
    assert(format_command("g", 0) == 0);
    assert(format_command("gt", 0) == 0);
    assert(format_command("gthx", 0) == 0);
    assert(format_command("gth ", 0) == 0);
    assert(format_command(" gth", 0) == 0);
    assert(format_command("GTH", 0) == 0);
    assert(format_command("gtx", 0) == 0);
    assert(format_command("s", 1) == 0);
    assert(format_command("sl", 1) == 0);
    assert(format_command("slix", 1) == 0);
    assert(format_command("sli ", 1) == 0);
    assert(format_command("SLI", 1) == 0);
    assert(format_command("sxi", 1) == 0);
    assert(format_command("xyz", 0) == 0);
    assert(format_command("gli", 0) == 0);
    assert(format_command("sth", 1) == 0);

    /* the function stops at the end of the string: "gth" followed by other
     * chars in memory */
    char with_extra[] = {'g', 't', 'h', '\0', 'x', 'y'};
    assert((unsigned char)format_command(with_extra, 0) == 0x40);

    /* NULL op */
    assert(format_command(NULL, 0) == 0);
    assert(format_command(NULL, 1) == 0);

    printf("AC08: all tests passed\n");
    return 0;
}
