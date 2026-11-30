# AC05 — `insert_step_event`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC05**, project specification §6.2.7.

## Interface

```c
int insert_step_event(int *steps, int n, int *index, short int tindex, short int penalty);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- `steps` is an integer array of length `n` (16 for a Step Event table); `index` points to the index of the first free entry.
- If there is room, stores `tindex` in the most significant 16 bits and `penalty` in the least significant 16 bits of the first free entry, and updates `*index` to the next free entry (spec §5.2.6.3, Figure 9).
- Return `1` on success (there was room) and `0` otherwise.

## Team decisions

- There is room when `0 <= *index < n`. The function trusts `*index` as the first free entry; it does not search for one.
- `n` is not forced to 16: any `n > 0` works.
- A failure changes nothing (neither the array nor `*index`).
- `steps` or `index` NULL fails. Any `tindex` and `penalty` are accepted (no extra validation).

## Tests (`test_ac05.c`)

- Entries of the specification (`1, -1` gives `0x0001FFFF`; `2, 10` gives `0x0002000A`); a negative penalty does not change `tindex`; limits of `short int`.
- Fill the 16 entries, then one more insert fails and nothing changes; smaller `n`; `*index` not starting at 0.
- Failure: `*index` equal to or above `n`; negative `*index`; `n` 0 and -1; `NULL` pointers.
- Sentinels before and after the array are not overwritten.

## Implementation note

Leaf function. The entry is built with shifts: `slli` moves `tindex` to the upper half. The penalty is shifted up and back down (`slli` then `srli`) to clear the sign bits of a negative value, otherwise they would overwrite `tindex` in the `or`. The address is `steps + *index * 4` (`slli ... 2`) and the entry is stored with `sw`.
