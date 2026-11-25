# AC03 — `insert_event`

[ARQCP overview](../readme.md) · [Shared contract decisions](../decisions.md) · [Testing guide](../testing.md)

Requirement reference: **NFR12AC03**, project specification §6.2.7.
Status: implemented and validated in AntiX/QEMU on 2026-11-06 with zero failures.

## Purpose

Register an event name in the first free table entry.

## Interface

```c
#define TABLE_SIZE 50
int insert_event(char *table[TABLE_SIZE], int n, int *index, char *event);
```

## Required contract

- `n` is the table capacity; `*index` identifies the first free entry.
- If there is room, insert the event at `*index`, advance `*index`, and return `1`.
- If there is no room, return `0`. The declared table size is 50.

## Design decisions and preconditions

These decisions complete the interface contract. Pointer arguments must refer to valid storage. The index object must not overlap the table or event string.

- Store the pointer, rather than allocate or copy a string. Its storage must remain valid while the table uses it.
- Require `1 <= n <= TABLE_SIZE` and `0 <= *index < n` for insertion.
- On rejected insertion, leave the table and index unchanged.
- Allow duplicate event names and empty names; the specification does not prohibit them.

## Test cases

Cases are implemented in `arqcp/AC03/test_insert_event.c`. **R** denotes a requirement or lecturer clarification; **D** denotes an implementation decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC03-T01 — First entry | Empty table, `n=50`, index `0`, event `"Crash"` | Slot 0 points to event, index becomes 1, return `1` | R/D |
| AC03-T02 — Last entry | `n=50`, index `49` | Slot 49 filled, index becomes 50, return `1` | R |
| AC03-T03 — Full | `n=50`, index `50` | Return `0`, no mutation | R/D |
| AC03-T04 — Invalid bounds | Index `-1` or `51`; capacity `0`, `-1`, `51` | Return `0`, no mutation | D |
| AC03-T05 — Duplicate | Insert same pointer twice with room | Two entries, index advances twice | D |
| AC03-T06 — Ownership | Insert writable event buffer | Table stores the same pointer; string untouched | D |
| AC03-T07 — Minimum capacity | Capacity 1, index 0 then 1 | Success then failure | D |
| AC03-T08 — Empty name | Empty string and available slot | Store pointer and advance index | D |

## Implementation and review notes

Implement in RISC-V Assembly, callable from C. Follow the shared ABI and memory checks in the testing guide.

## Algorithm and validation

Validate capacity and index before writing memory. Multiply the index by four using `slli`, add the table base address, and store the event pointer using `sw`. Increment the index and return one. Invalid bounds return zero without modifying storage. The function uses only caller-saved registers and does not call other functions.

Run `make test-ac03` in `arqcp/` under AntiX for this suite, or `make test` for all implemented functions. Tests cover every insertion position through sequential filling, unchanged surrounding slots and guard words, invalid signed bounds, duplicates and borrowed string storage. The suite passed in AntiX/QEMU on 2026-11-06 with zero failures.

Note: AI was used in the research and development of this funtion (AC03).