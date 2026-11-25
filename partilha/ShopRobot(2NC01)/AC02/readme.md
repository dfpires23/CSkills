# AC02 — `decrypt_data`

[ARQCP overview](../readme.md) · [Shared contract decisions](../decisions.md) · [Testing guide](../testing.md)

Requirement reference: **NFR12AC02**, project specification §6.2.7.
Status: implemented and validated in AntiX/QEMU on 2026-11-06; 1136 checks, 0 failures.

## Purpose

Reverse the circular shift used by `encrypt_data`.

## Interface

```c
int decrypt_data(char *in, unsigned int key, char *out);
```

## Required contract

- Accept an input string in the ASCII range 33–122 and an unsigned key.
- Write the decrypted null-terminated string to `out`; return `1` on success.
- Return `0` and set `out[0]` to NUL on failure.
- R56 requires handling all unsigned key values.

## Design decisions and preconditions

These decisions complete the interface contract. Input and output buffers must be valid, non-overlapping, and large enough for the string and its terminator.

- Use `33 + ((c - 33 + 90 - key % 90) % 90)`.
- Use the same empty-string, invalid-character, capacity and non-overlap decisions as encryption.
- Preserve the input.

## Test cases

The cases are implemented in `arqcp/AC02/test_decrypt_data.c`. **R** denotes a requirement or lecturer clarification; **D** denotes an implementation decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC02-T01 — Zero shift | `"ABC"`, key `0` | Return `1`, output `"ABC"` | R |
| AC02-T02 — Reverse wrap | Bytes `{34, 33, 0}`, key `1` | Return `1`, output `"!z"` | R |
| AC02-T03 — Full cycle | `"Az!"`, key `90` | Output unchanged, return `1` | D |
| AC02-T04 — Largest key | `"l"`, key `UINT_MAX` on RV32 | Output `"!"`, return `1` | D |
| AC02-T05 — Empty | `""`, key `7` | Return `1`, empty output | D |
| AC02-T06 — Invalid input | `"A B"` | Return `0`, empty output | D |
| AC02-T07 — Round trip | Encrypt then decrypt whole alphabet with keys 0, 1, 89, 90, 91, UINT_MAX | Recover original string | R/D |
| AC02-T08 — Boundaries | Exact output capacity with sentinels | No writes outside output; input unchanged | D |
| AC02-T09 — Whole alphabet | All bytes 33–122 with boundary keys | Independently calculated reverse shifts | R/D |

## Implementation and review notes

Use independent expected-value tests as well as round trips: matching bugs in encryption and decryption could otherwise cancel each other out.

## Build and validation

Run `make test-ac02` from `arqcp/` in AntiX. Run `make test` to execute all implemented suites. AC02 includes independent expected-value checks, all non-NUL input byte values, boundary keys, memory guards and encryption/decryption round trips. Validated on 2026-11-06 using the course Bootlin compiler and sysroot with QEMU: `decrypt_data: 1136 checks, 0 failures`. The same run confirmed the AC01 regression suite: `encrypt_data: 1096 checks, 0 failures`.

## Algorithm

Normalize the unsigned key modulo 90. Convert each valid character to an offset from 33, subtract the normalized key and add 90 if the result is negative. Convert back to ASCII and write the output byte. Terminate the output with NUL. On invalid input, clear the first output byte and return zero.

The function uses only argument and temporary registers, performs no nested calls and does not allocate a stack frame.

Note: AI was used in the research and development of this funtion (AC02).