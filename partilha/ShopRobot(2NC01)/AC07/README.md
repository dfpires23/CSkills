# AC07 — `get_rnd_value`

[ARQCP overview](../README.md) · [Shared contract decisions](../../doc/USARQCP/decisions.md) · [Testing guide](../../doc/USARQCP/testing.md)

Requirement reference: **NFR12AC07**, project specification §6.2.7.
Run `make run` for the C tests or `make run-demo` for the C example from this directory.

## Purpose

Select a step-event position from the low four bits of the cycle counter.

## Interface

```c
unsigned char get_rnd_value(void);
```

## Required contract

- Read the `cycle` CSR, extract its four least significant bits and return a value from 0 to 15.
- §5.2.6.2 specifies the `rdcycle` pseudo-instruction.
- R56 specifies QEMU-RISCV as the execution environment.

## Proposed decisions and preconditions

These supplement the specification; they are not additional lecturer requirements. See the shared decisions for pointer and memory assumptions.

- Use the course execution environment; confirm its compiler flags and CSR support before implementation.
- Do not replace the counter with a constant or a C random-number generator.
- No uniform distribution, cryptographic strength or uniqueness guarantee is made.

## Test cases

The range case is covered by `test_ac07.c`; the mechanism and ABI are checked by Assembly review. **R** denotes a requirement or lecturer clarification; **D** denotes a proposed decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC07-T01 — Range | Call repeatedly, e.g. 1000 times | Every result is between 0 and 15 | R |
| AC07-T02 — Required mechanism | Review Assembly / disassembly | Reads cycle and masks with `0x0F` | R |
| AC07-T03 — Environment smoke test | Execute in course QEMU setup | CSR read completes without illegal-instruction failure | R |
| AC07-T04 — ABI | Call amid C computations | Required preserved registers remain intact | R |

## Implementation and review notes

An exact expected value cannot be fixed before reading the counter. Do not assert that consecutive values differ or that all 16 values appear. A repeated value alone is not a failure.

## Validation

On 2026-11-17, the Makefile built the C tests and example without warnings using GCC 14.2.0, `-march=rv32imd -mabi=ilp32d`, `-fanalyzer` and `-Werror`. Both executables passed in QEMU 9.2.4 RV32, including 1000 calls returning values in `0..15`. Disassembly confirms `rdcycle`, `andi ... 15` and `ret`, using only caller-saved registers. This Windows validation used a temporary bare-metal startup/output harness; the course Linux/AntiX compiler and sysroot were unavailable.
