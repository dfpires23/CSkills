# AC04 — `get_event`

[ARQCP overview](../readme.md) · [Shared contract decisions](../decisions.md) · [Testing guide](../testing.md)

Requirement reference: **NFR12AC04**, project specification §6.2.7.
Status: documentation prepared; implementation and executable tests pending.

## Purpose

Look up an event string by table index.

## Interface

```c
#define TABLE_SIZE 50
char *get_event(char *table[TABLE_SIZE], int n, int index);
```

## Required contract

- Return the string pointer at `table[index]`.
- Return `NULL` if the index is invalid.

## Proposed decisions and preconditions

These supplement the specification; they are not additional lecturer requirements. See the shared decisions for pointer and memory assumptions.

- Require `1 <= n <= TABLE_SIZE` and `0 <= index < n`; otherwise return `NULL`.
- Do not modify the table or strings.
- Initialize unused slots to `NULL`. This function has no occupied-entry count and cannot infer whether a non-NULL slot is logically populated.

## Planned test cases

These are specifications for future automated C tests, not test execution results. **R** denotes a requirement or lecturer clarification; **D** denotes a proposed decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC04-T01 — First and last | Populated table, indices `0` and `n-1` | Exact stored pointers | R |
| AC04-T02 — Negative | Index `-1` | `NULL` | R |
| AC04-T03 — Upper boundary | Index `n` and `n+1` | `NULL` | R |
| AC04-T04 — Invalid capacity | `n=0`, `-1`, `51` | `NULL` | D |
| AC04-T05 — Empty slot | Valid slot containing `NULL` | `NULL` | R |
| AC04-T06 — Read only | Snapshot table and strings before call | No mutation | D |

## Implementation and review notes

Implement in RISC-V Assembly, callable from C. Follow the shared ABI and memory checks in the testing guide.

Note: AI was used in the research and development of this function (AC04).
