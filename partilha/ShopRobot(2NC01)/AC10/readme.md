# AC10 — `sort_array`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC10**, project specification §6.2.7.

## Interface

```c
int sort_array(int *vec, int length, char order);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- Sorts `vec` in place. `order == 1` is ascending, `order == 0` is descending.
- Return `1` on success and `0` on failure, including `length <= 0`.

## Team decisions

- Any other `order` value fails, leaving the array unchanged. (`char` is unsigned in this ABI, so `-1` arrives as 255 and fails.)
- `vec == NULL` returns `0`.
- The caller provides at least `length` elements. Duplicates are preserved.
- A single element is a successful no-op.
- Bubble sort: simple, enough for small sensor windows. Signed comparisons.

## Tests (`test_ac10.c`)

- Ascending and descending; one element; repeated values; already sorted and reversed.
- `INT_MIN` and `INT_MAX`.
- Failure: `length` 0 and -1; `order` 2 and -1; `NULL` vector. The array stays unchanged.
- Sentinels before and after the vector are not overwritten.
