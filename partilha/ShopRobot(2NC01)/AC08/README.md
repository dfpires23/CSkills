# AC08 — `format_command`

[ARQCP overview](../README.md) · [Shared contract decisions](../../doc/USARQCP/decisions.md) · [Testing guide](../../doc/USARQCP/testing.md)

Requirement reference: **NFR12AC08**, project specification §6.2.7.
Run `make run` for the C tests or `make run-demo` for the C example from this directory.

## Purpose

Encode a Pico command in one byte, without performing hardware I/O.

## Interface

```c
char format_command(char *op, int arg);
```

## Required contract

- §5.2.5.1 and R56 define bits 7–6 as the command and bits 5–0 as arguments.
- `gth` uses command bits `01` and takes no arguments; `sli` uses `10`.
- Figure 7 assigns argument bits: 0 RB (red blinking), 1 RS (red steady), 2 GB (green blinking), 3 GS (green steady), 4 YB (yellow blinking). Bit 5 is not labelled.
- Return the formatted byte on success or `0` on failure.

## Proposed decisions and preconditions

These supplement the specification; they are not additional lecturer requirements. See the shared decisions for pointer and memory assumptions.

- Match lowercase operation strings exactly; unknown operations fail.
- For `gth`, propose requiring `arg == 0` and returning `0x40`.
- For `sli`, accept `0..63` and return `0x80 | arg`, preserving all six argument bits specified in §5.2.5.1. Figure 7 does not assign an LED meaning to bit 5; the formatter does not add a restriction requiring it to be zero.
- Encode combinations without imposing mutual-exclusion rules at this low level; LED conflict semantics still need clarification.
- Compare the result as `unsigned char` in C because plain `char` signedness varies.

## Test cases

These cases are covered by `test_ac08.c`. **R** denotes a requirement or lecturer clarification; **D** denotes a proposed decision.

| Case | Input / setup | Expected result | Basis |
| --- | --- | --- | --- |
| AC08-T01 — Read sensors | `"gth"`, 0 | Byte `0x40` | R |
| AC08-T02 — Red blinking | `"sli"`, 1 | Byte `0x81` | R |
| AC08-T03 — Other indicators | `"sli"`, args 2, 4, 8, 16 | Bytes `0x82`, `0x84`, `0x88`, `0x90` | R |
| AC08-T04 — All LEDs off | `"sli"`, 0 | Byte `0x80`, not failure | R |
| AC08-T05 — Unknown operation | `"bad"`, 0; empty string; `"GTH"` | Byte `0` | R/D |
| AC08-T06 — Nonzero gth argument | `"gth"`, 1 | Byte `0` under proposed policy | D |
| AC08-T07 — Six-bit argument bounds | `"sli"`, 32 and 63; -1 and 64 | Bytes `0xA0` and `0xBF`; invalid bounds return `0` | R/D |
| AC08-T08 — Combined flags | `"sli"`, 9 | Byte `0x89` under proposed combination policy | D |

## Implementation and review notes

The logical command strings are not the wire format: the output is a binary byte. There is no valid zero byte among the currently defined commands. Do not depend on a physical Pico to test this function.

## Validation

On 2026-11-17, the Makefile built the C tests and example without warnings using GCC 14.2.0, `-march=rv32imd -mabi=ilp32d`, `-fanalyzer` and `-Werror`. Both executables passed in QEMU 9.2.4 RV32. Tests cover all 64 six-bit arguments, invalid operations and invalid argument bounds. This Windows validation used a temporary bare-metal startup/output harness; the course Linux/AntiX compiler and sysroot were unavailable.
