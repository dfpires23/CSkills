# AC06 — `get_step_event`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC06**, project specification §6.2.7.

## Interface

```c
int get_step_event(int *steps, int n, int index, short int *tindex, short int *penalty);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- `steps` is an integer array of length `n` (16 for a Step Event table); `index` is the entry to read.
- Unpacks the entry and saves the event table index (upper 16 bits) in `*tindex` and the penalty (lower 16 bits) in `*penalty`.
- Return `1` on success and `0` otherwise, setting `*tindex` and `*penalty` to zero on failure.

## Team decisions

- Valid `index` is `0 <= index < n`; `n` must be greater than 0 (it is not forced to 16).
- The penalty is a signed `short`: `0xFFFF` is `-1` (immobilized).
- On failure, the outputs that are not NULL are set to 0. If `steps`, `tindex` or `penalty` is NULL, the function fails.
- The array is never changed.

## Tests (`test_ac06.c`)

- Entries of the specification (`0x0001FFFF` gives `1, -1`; `0x0002000A` gives `2, 10`); empty entry; limits of `short int`; every entry of a full array.
- Failure: `index` equal to or above `n`, negative, far out; `n` 0 and -1; each `NULL` pointer. The outputs are zero and the array is unchanged.
- Sentinels next to the two outputs show that only 2 bytes are written to each.

## Implementation note

Leaf function. The address is `steps + index * 4` (`slli ... 2`). `srli` brings the upper half down to get `tindex`; `sh` (not `sw`) writes 2 bytes, and for the penalty it writes the lower 16 bits of the entry.
