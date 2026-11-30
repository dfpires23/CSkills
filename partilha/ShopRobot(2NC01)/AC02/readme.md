# AC02 — `decrypt_data`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC02**, project specification §6.2.7.

## Interface

```c
int decrypt_data(char *in, unsigned int key, char *out);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- `in` contains only characters from `'!'` (33) to `'z'` (122).
- Decrypts `in` with an approach similar to the Caesar cipher, bounded by this range, and writes the result to `out`.
- Return `1` on success. Return `0` on failure, setting `out` to an empty string.

## Team decisions

- Undoes `encrypt_data` for the same key: key reduced modulo 90, wrap-around inside the range (`'!'` - 1 = `'z'`).
- Same failure rules as AC01: a character outside the range fails with `out` empty; an empty string succeeds; `NULL` returns `0` (`out` is set to empty when it is not NULL).
- `in` and `out` are different buffers; `out` has room for `strlen(in) + 1` bytes. `in` is not modified.

## Tests (`test_ac02.c`)

- Expected values written by hand: normal text; keys 0, 90, 180 and 91; wrap-around at both ends; `UINT_MAX`; every character of the range.
- Empty string; failure with invalid characters; `NULL` pointers; sentinels around `out`.
- Round trip: encrypt then decrypt all 90 characters with 7 keys. The Makefile builds `encrypt_data` from `../AC01`.

## Implementation note

Leaf function. It goes back `k` positions by going forward `90 - k`, so the value before the remainder is never negative.
