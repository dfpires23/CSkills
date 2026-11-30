# AC08 — `format_command`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC08**, project specification §6.2.7 and §5.2.5.1 (Figures 6 and 7).

## Interface

```c
char format_command(char *op, int arg);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- Receives a command name (`op`) and an integer (`arg`). If it succeeds, returns the Pico command byte: 2 command bits (bits 7-6) and 6 argument bits.
- `gth` is command `01` with no arguments; `sli` is command `10` and its arguments are the LEDs (bit 0 RB, 1 RS, 2 GB, 3 GS, 4 YB).
- Returns `0` otherwise.

## Team decisions

- `gth` needs `arg == 0` (it takes no arguments) and returns `0x40`.
- `sli` needs `0 <= arg <= 31`: Figure 7 only defines 5 LEDs, so bit 5 is not used. The result is `0x80 + arg`. (Open point: §5.2.5.1 says six bits are arguments. If the teacher wants 0 to 63, change `31` to `63` in the `.s`.)
- The name must match exactly (lower case, no extra characters or spaces). `op` NULL fails.
- `sli` returns a byte from `0x80` to `0x9F`: in C, keep the result in an `unsigned char`.

## Tests (`test_ac08.c`)

- `gth` gives `0x40`; `sli` with each LED, with no LED (`0x80`), all LEDs (`0x9F`) and a combination.
- Failure: `gth` with an argument; `sli` with 32, 63, 64 and -1; names with a missing, extra or wrong letter, upper case, spaces; empty name; `NULL`.
- A name followed by other characters after the `\0` is accepted (the function stops at the end of the string).

## Implementation note

Leaf function. Characters are read with `lb` and compared with `'g'`, `'s'`, `'l'`, `'i'`, `'t'` and `'h'`. The first letter chooses between `gth` and `sli`; then each branch checks the other letters and that the string ends. Since the argument is at most 31, `addi a0, a1, 128` sets the command bits `10` without touching the argument bits.
