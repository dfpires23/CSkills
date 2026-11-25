#include "decrypt_data.h"
#include "../AC01/encrypt_data.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(CHAR_BIT == 8, "Tests require 8-bit bytes");
_Static_assert(sizeof(int) == 4, "Tests require 32-bit int");
_Static_assert(sizeof(short) == 2, "Tests require 16-bit short");
_Static_assert(sizeof(void *) == 4, "Run these tests on the RV32 target");
_Static_assert(UINT_MAX == UINT32_MAX, "Tests require 32-bit unsigned int");

static unsigned int checks;
static unsigned int failures;

static void check(int condition, const char *id, const char *detail) {
    ++checks;
    if (!condition) {
        ++failures;
        fprintf(stderr, "FAIL %s: %s\n", id, detail);
    }
}

/* Exact-size output area surrounded by guard bytes; fresh input per call. */
static void run_case(const char *id, const char *input, unsigned int key,
                     int expected_status, const char *expected_output) {
    const size_t capacity = strlen(input) + 1;
    char *copy = malloc(capacity);
    unsigned char *guarded = malloc(capacity + 2);
    if (copy == NULL || guarded == NULL) {
        fputs("Unable to allocate test buffers\n", stderr);
        free(copy);
        free(guarded);
        exit(EXIT_FAILURE);
    }

    memcpy(copy, input, capacity);
    memset(guarded, 0xA5, capacity + 2);
    char *output = (char *)(guarded + 1);
    int status = decrypt_data(copy, key, output);

    check(status == expected_status, id, "return value");
    check(guarded[0] == 0xA5 && guarded[capacity + 1] == 0xA5,
          id, "AC02-T08: output guard bytes");
    check(memcmp(copy, input, capacity) == 0, id, "AC02-T08: input unchanged");
    if (expected_status == 1) {
        /* Compare a bounded region, including NUL; never scan a broken output. */
        check(memcmp(output, expected_output, capacity) == 0,
              id, "output including terminator");
    } else {
        check(output[0] == '\0', id, "empty output after failure");
    }

    free(guarded);
    free(copy);
}

int main(void) {
    run_case("AC02-T01", "ABC", 0, 1, "ABC");
    run_case("AC02-T02", "\"!", 1, 1, "!z");
    run_case("AC02-T03", "Az!", 90, 1, "Az!");
    run_case("AC02-T04", "l", UINT_MAX, 1, "!");

    char alphabet[91];
    char shifted[91];
    for (int i = 0; i < 90; ++i) {
        alphabet[i] = (char)(33 + i);
        shifted[i] = (char)(i == 0 ? 122 : 32 + i);
    }
    alphabet[90] = '\0';
    shifted[90] = '\0';
    run_case("AC02-T09", alphabet, 1, 1, shifted);
    run_case("AC02-T05", "", 7, 1, "");
    run_case("AC02-T05", "", UINT_MAX, 1, "");
    run_case("AC02-T06", "A B", 1, 0, "");
    run_case("AC02-T06", " ", 0, 0, "");
    run_case("AC02-T06", "{", 1, 0, "");
    const char high_byte[] = {(char)0xFF, '\0'};
    run_case("AC02-T06", high_byte, UINT_MAX, 0, "");

    /* All non-NUL byte values: catches signed-byte and ASCII boundary errors. */
    for (unsigned int byte = 1; byte <= 255; ++byte) {
        char input[] = {(char)byte, '\0'};
        const int valid = byte >= 33 && byte <= 122;
        run_case("AC02-T06/T08 byte coverage", input, 0, valid, valid ? input : "");
    }

    /* Independent expected outputs for boundary keys. */
    const unsigned int keys[] = {0, 1, 89, 90, 91, 180, UINT_MAX - 1, UINT_MAX};
    for (size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); ++k) {
        for (int i = 0; i < 90; ++i) {
            shifted[i] = (char)(33 + (i + 90 - keys[k] % 90) % 90);
        }
        run_case("AC02-T03/T04/T09 key coverage", alphabet, keys[k], 1, shifted);
    }

    /* AC02-T07: integration with the separately tested encryption function. */
    char encrypted[91];
    for (size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); ++k) {
        int status = encrypt_data(alphabet, keys[k], encrypted);
        check(status == 1, "AC02-T07", "encryption succeeds");
        if (status == 1) {
            run_case("AC02-T07", encrypted, keys[k], 1, alphabet);
        }
    }

    printf("decrypt_data: %u checks, %u failures\n", checks, failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
