# AC03 — `insert_event`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC03**, project specification §6.2.7.

## Interface

```c
#define TABLE_SIZE 50
int insert_event(char *table[TABLE_SIZE], int n, int *index, char *event);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- `table` is an array of strings of length `n`; `index` points to the index of the first free entry; `event` is the event name.
- If there is room, inserts the event in the first free entry and updates `*index` to the next free entry.
- Return `1` on success (there was room) and `0` otherwise.

## Team decisions

- `n` is the length of the table and must be between 1 and `TABLE_SIZE`; otherwise the call fails.
- There is room when `0 <= *index < n`. The function trusts `*index` as the first free entry; it does not search for one.
- The pointer `event` is stored, the string is not copied. The caller keeps the string alive.
- A failure changes nothing (neither the table nor `*index`).
- `table`, `index` or `event` NULL fails. An empty string is a valid event.

## Tests (`test_ac03.c`)

- First insert: the pointer is stored and `*index` moves. Fill the table up to `n`, then one more insert fails and nothing changes.
- `n = 1`; `*index` not starting at 0; full capacity (`n = TABLE_SIZE`).
- Failure: `*index` equal to or above `n`; negative `*index`; `n` 0, -1 and above `TABLE_SIZE`; `NULL` pointers.
- Sentinels before and after the table are not overwritten.

## Implementation note

Leaf function. Each element is a 4-byte pointer, so the address is `table + *index * 4` (`mul`) and the pointer is stored with `sw`.
