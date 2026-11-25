# AC06 — `get_step_event`

[ARQCP overview](../README.md) · [Shared contract decisions](../../doc/USARQCP/decisions.md) · [Testing guide](../../doc/USARQCP/testing.md)

Requirement reference: **NFR12AC06**, project specification §6.2.7.
Run `make run` for the C tests or `make run-demo` for the C example from this directory.

## Purpose

Unpack a step-event entry into its event-table index and signed penalty.

## Interface

```c
int get_step_event(int *steps, int n, int index, short int *tindex, short int *penalty);
```

## Required contract

- Extract the high and low 16-bit fields into the corresponding output objects.
- Return `1` on success.
- On failure, return `0` and set both output values to zero.

## Proposed decisions and preconditions

These supplement the specification; they are not additional lecturer requirements. See the shared decisions for pointer and memory assumptions.

- Accept positive `n` and `0 <= index < n`; the caller provides an array of that capacity.
- Output objects are distinct, valid `short int` objects and do not overlap `steps`.
- Preserve the input array. No semantic event lookup is performed here.

## Test cases

These cases are covered by `test_ac06.c`. **R** denotes a requirement or lecturer clarification; **D** denotes a proposed decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC06-T01 — Immobilizing event | Entry `0x0001FFFF` | Return `1`, tindex 1, penalty -1 | R |
| AC06-T02 — Additional consumption | Entry `0x0002000A` | Return `1`, tindex 2, penalty 10 | R |
| AC06-T03 — Zero entry | Entry `0x00000000` | Return `1`, both outputs zero | R |
| AC06-T04 — Limits | Low field `0x8000` / `0x7FFF` | Penalty -32768 / 32767 | R |
| AC06-T05 — Invalid index | `-1`, `n`, `n+1`, outputs prefilled nonzero | Return `0`, both outputs zero | R |
| AC06-T06 — Invalid capacity | `n=0` or `-1` | Return `0`, both outputs zero | D |
| AC06-T07 — Round trip | Insert then get several short-value pairs | Recover both fields | R/D |
| AC06-T08 — Output width | Guard bytes around each output | Only two bytes per output written; input unchanged | R/D |

## Implementation and review notes

Store halfwords to the output pointers; writing a full word would corrupt adjacent memory.

## Validation

On 2026-11-17, the Makefile built the C tests and example without warnings using GCC 14.2.0, `-march=rv32imd -mabi=ilp32d`, `-fanalyzer` and `-Werror`. Both executables passed in QEMU 9.2.4 RV32. Tests include 25 insert/get combinations of zero, positive, negative and extreme short values, output guards and preservation of the input. This Windows validation used a temporary bare-metal startup/output harness; the course Linux/AntiX compiler and sysroot were unavailable.
