# AC01 — `encrypt_data`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC01**, project specification §6.2.7.

## Interface

```c
int encrypt_data(char *in, unsigned int key, char *out);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- `in` contains only characters from `'!'` (33) to `'z'` (122).
- Encrypts `in` with an approach similar to the Caesar cipher, bounded by this range, and writes the result to `out`.
- Return `1` on success. Return `0` on failure, setting `out` to an empty string.

## Team decisions

- The range has 90 characters, so the key is reduced modulo 90 (key 90 leaves the text unchanged). The shift wraps around inside the range (`'z'` + 1 = `'!'`).
- A character outside the range fails (including the space, DEL and bytes above 127). `out` becomes empty.
- An empty string succeeds, with an empty `out`.
- `NULL`: `out` NULL returns `0` and writes nothing. `in` NULL returns `0` and sets `out` to empty.
- `in` and `out` are different buffers; `out` has room for `strlen(in) + 1` bytes. `in` is not modified.

## Tests (`test_ac01.c`)

- Normal text; keys 0, 90 and 180 (unchanged) and 91 (same as 1); wrap-around at both ends of the range; `UINT_MAX` (checks the unsigned remainder); every character of the range.
- Empty string.
- Failure: space, `'{'`, DEL, byte above 127. Each returns `0` with `out` empty.
- `NULL` pointers.
- Sentinels before and after `out` are not overwritten; `in` is unchanged.

## Implementation note

Leaf function. The key is unsigned, so the remainder uses `remu`. Characters are read with `lbu` and written with `sb`.
