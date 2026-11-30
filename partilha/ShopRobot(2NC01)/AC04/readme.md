# AC04 — `get_event`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC04**, project specification §6.2.7.

## Interface

```c
#define TABLE_SIZE 50
char *get_event(char *table[TABLE_SIZE], int n, int index);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- `table` is an array of strings of length `n`; `index` is the entry to retrieve.
- Returns the string pointer at position `index`, or `NULL` if the index is invalid.

## Team decisions

- `n` is the length of the table and must be between 1 and `TABLE_SIZE`; otherwise returns `NULL`.
- The index is valid when `0 <= index < n`.
- Returns the stored pointer itself (no copy). An entry that was never filled is `NULL`, so it also returns `NULL`.
- `table` NULL returns `NULL`. The table is not changed.

## Tests (`test_ac04.c`)

- Valid indexes return the same pointer that was stored.
- Invalid index: equal to or above `n`, large, negative. Decoy values placed just outside the table (`table[n]` and `table[-1]`) must not be returned.
- Free entry inside the table; `n = 1`; full capacity (`n = TABLE_SIZE`).
- `n` 0, -1 and above `TABLE_SIZE`; `NULL` table.
- The table is unchanged after all calls.

## Implementation note

Leaf function. The address is `table + index * 4` (`mul`) and the pointer is read with `lw`.
