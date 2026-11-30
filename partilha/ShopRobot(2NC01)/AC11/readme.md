# AC11 — `median`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC11**, project specification §6.2.7.

## Interface

```c
int median(int *vec, int length, int *me);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- Sorts the vector by calling `sort_array` and writes the median to `*me`.
- Return `1` on success and `0` on failure, including `length <= 0`.
- R56 leaves the even-length rule to the team.

## Team decisions

- Sorts ascending in place, so the caller's vector ends up sorted.
- Odd length: `vec[length / 2]`.
- Even length: mean of the two central values `a <= b`, truncated toward zero, without overflow:
  `a >= 0` → `a + (b - a) / 2`; `b < 0` → `b + (a - b) / 2`; otherwise `(a + b) / 2`.
  (The lower middle element would be simpler, but it is not what we adopted.)
- Failure: return `0` and set `*me = 0`. The vector is unchanged when `length` is invalid.
- `me == NULL` returns `0` and writes nothing. `vec == NULL` returns `0` and sets `*me = 0` (the check is done by `sort_array`).
- `me` must not overlap `vec`.

## Tests (`test_ac11.c`)

- Odd (vector ends sorted); single element; repeated values.
- Even: `{4,1,3,2}` → 2; `{1,2}` → 1; `{-4,-1}` → -2; `{INT_MIN,INT_MAX}` → 0; `{INT_MAX,INT_MAX}` and `{INT_MIN,INT_MIN}` without overflow.
- Failure: `length` 0 and -1 (`*me == 0`, vector unchanged); `NULL` vector; `NULL` `me`.
- The Makefile builds the real `sort_array` from `../AC10`.

## Implementation note

Non-leaf function: saves `ra` and `s0–s2` on the stack before calling `sort_array`.
