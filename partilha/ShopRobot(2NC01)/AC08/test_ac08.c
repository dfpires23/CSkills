#include <assert.h>
#include <limits.h>
#include <stdio.h>

#include "format_command.h"

int main(void)
{
    char gth[] = "gth";
    char sli[] = "sli";

    assert((unsigned char)format_command(gth, 0) == 0x40u);
    assert(format_command(gth, 1) == 0);
    assert(format_command(gth, -1) == 0);

    for (int flags = 0; flags <= 63; ++flags) {
        assert((unsigned char)format_command(sli, flags) == 0x80u + (unsigned int)flags);
    }

    assert(format_command(sli, -1) == 0);
    assert(format_command(sli, 64) == 0);
    assert(format_command(sli, INT_MIN) == 0);
    assert(format_command(sli, INT_MAX) == 0);

    char invalid[][5] = {"", "g", "gt", "gta", "gthx", "GTH", "s", "sl", "sla", "slix", "bad"};
    for (size_t i = 0; i < sizeof invalid / sizeof invalid[0]; ++i) {
        assert(format_command(invalid[i], 0) == 0);
    }
    assert(format_command(NULL, 0) == 0);

    puts("AC08 (format_command): testes passaram.");
    return 0;
}
