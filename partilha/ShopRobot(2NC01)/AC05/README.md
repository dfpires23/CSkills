# AC05 — `insert_step_event`

[ARQCP overview](../README.md) · [Shared contract decisions](../../doc/USARQCP/decisions.md) · [Testing guide](../../doc/USARQCP/testing.md)

Requirement reference: **NFR12AC05**, project specification §6.2.7.
Run `make run` for the C tests or `make run-demo` for the C example from this directory.

## Purpose

Pack an event-table index and its penalty into one 32-bit step-event entry.

## Interface

```c
int insert_step_event(int *steps, int n, int *index, short int tindex, short int penalty);
```

## Required contract

- The high 16 bits hold `tindex`; the low 16 bits hold `penalty`.
- Insert at the first free entry `*index`, update the index and return `1` when there is room; otherwise return `0`.
- In the application, the step-event array contains 16 entries.
- §5.2.6.3: negative penalty means immobilization, zero means no penalty, positive means extra battery consumption.

## Proposed decisions and preconditions

These supplement the specification; they are not additional lecturer requirements. See the shared decisions for pointer and memory assumptions.

- Treat `n` as supplied capacity: accept any positive capacity backed by actual storage; production arrays use 16.
- Reject `*index < 0` or `*index >= n`, leaving storage and index unchanged.
- Pack the exact 16-bit patterns. Validate semantic event-table indices in the caller, since this function does not receive the global table.
- Reference packing: `((uint32_t)(uint16_t)tindex << 16) | (uint16_t)penalty`.

## Test cases

These cases are covered by `test_ac05.c`. **R** denotes a requirement or lecturer clarification; **D** denotes a proposed decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC05-T01 — Negative penalty | `tindex=1`, `penalty=-1`, index `0` | Entry bits `0x0001FFFF`, index 1, return `1` | R |
| AC05-T02 — Positive penalty | `tindex=2`, `penalty=10` | Entry bits `0x0002000A` | R |
| AC05-T03 — Zero | `tindex=0`, `penalty=0` | Entry bits `0x00000000`, successful insertion | R |
| AC05-T04 — Short extremes | Penalty `SHRT_MIN` / `SHRT_MAX`, tindex `1` | `0x00018000` / `0x00017FFF` | R |
| AC05-T05 — Last slot | `n=16`, index `15` | Insert, index becomes 16 | R |
| AC05-T06 — Full / invalid | Index 16 or -1 for n=16; n<=0 | Return `0`, no mutation | R/D |
| AC05-T07 — Bit preservation | tindex `-1`, penalty `-1` | `0xFFFFFFFF` under proposed raw-packing policy | D |

## Implementation and review notes

Mask the penalty before combining fields: sign extension must not overwrite the high half. Compare packed words as `uint32_t` in tests.

## Validation

On 2026-11-17, the Makefile built the C tests and example without warnings using GCC 14.2.0, `-march=rv32imd -mabi=ilp32d`, `-fanalyzer` and `-Werror`. Both executables passed in QEMU 9.2.4 RV32. Tests include filling all 16 entries, unchanged surrounding entries and memory guards. This Windows validation used a temporary bare-metal startup/output harness; the course Linux/AntiX compiler and sysroot were unavailable.
