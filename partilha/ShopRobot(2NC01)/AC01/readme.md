# AC01 — `encrypt_data`

[ARQCP overview](../readme.md) · [Shared contract decisions](../decisions.md) · [Testing guide](../testing.md)

Requirement reference: **NFR12AC01**, project specification §6.2.7.
Status: implemented and validated in AntiX/QEMU on 2026-11-05; 1096 checks, 0 failures.

## Purpose

Encrypt a string with a circular Caesar-style shift over the 90 ASCII characters from `!` (33) to `z` (122).

## Interface

```c
int encrypt_data(char *in, unsigned int key, char *out);
```

## Required contract

- `in` is the input string; `key` is an unsigned shift; `out` receives the encrypted string.
- On success, return `1` and produce a null-terminated string.
- On failure, return `0` and set `out[0]` to `'\0'`.
- Lecturer clarification R56: handle every possible `unsigned int` key.

## Design decisions and preconditions

The following design decisions complete the interface contract. Requirements from the specification remain distinguished from implementation decisions.

- Reduce the key modulo 90 before character arithmetic: `33 + ((c - 33 + key % 90) % 90)`.
- Accept the empty string as a successful empty result; reject characters outside 33–122.
- Caller supplies at least `strlen(in) + 1` writable bytes. No buffer capacity is passed to the function.
- Input and output buffers must not overlap. Keep the input unchanged.

## Test cases

These cases are implemented in the [C test suite](../../../arqcp/AC01/test_encrypt_data.c). **R** denotes a requirement or lecturer clarification; **D** denotes an implementation decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC01-T01 — Zero shift | `"ABC"`, key `0` | Return `1`, output `"ABC"` | R |
| AC01-T02 — Wrap | `"!z"`, key `1` | Return `1`, bytes `{34, 33, 0}` | R |
| AC01-T03 — Full cycle | `"Az!"`, key `90` | Return `1`, output `"Az!"` | D |
| AC01-T04 — Largest key | `"!"`, key `UINT_MAX` on RV32 | Return `1`, output `"l"` (`UINT_MAX % 90 == 75`) | D |
| AC01-T05 — Whole alphabet | All bytes 33–122, key `1` | Each shifts once, final `z` wraps to `!` | R |
| AC01-T06 — Empty | `""`, key `7` | Return `1`, output `""` | D |
| AC01-T07 — Invalid character | `"A B"`; separately bytes 32, 123, 255 | Return `0`, output starts with NUL | D |
| AC01-T08 — Buffer boundaries | Exact output capacity, surrounding sentinels | Sentinels and input unchanged | D |

## Implementation and review notes

The key is treated as unsigned and normalized before addition to avoid overflow for large keys. On a late invalid character, an empty output is required; clearing the entire buffer is not required.

## Implementation links

- [Assembly source](../../../arqcp/AC01/encrypt_data.s)
- [C interface](../../../arqcp/AC01/encrypt_data.h)
- [Build instructions and explanation](../../../arqcp/README.md)

The implementation adopts the documented AC01 decisions: modulo-90 keys, successful empty input, rejected out-of-range bytes, valid non-overlapping buffers supplied by the caller. The test suite includes AC01-T01 through T08, exhaustive non-NUL byte validation and additional key boundaries. The suite passed in AntiX with the course compiler, Bootlin sysroot and QEMU on 2026-11-05.

Note: AI was used in the research and development of this funtion (AC01).