#include <assert.h>
#include <stdio.h>

#include "get_rnd_value.h"

int main(void)
{
    for (int i = 0; i < 1000; ++i) {
        unsigned char value = get_rnd_value();
        assert(value <= 15);
    }

    puts("AC07 (get_rnd_value): testes passaram.");
    return 0;
}
