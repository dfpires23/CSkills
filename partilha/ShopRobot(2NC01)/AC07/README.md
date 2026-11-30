# AC07 — `get_rnd_value`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC07**, project specification §6.2.7 and §5.2.6.2.

## Interface

```c
unsigned char get_rnd_value(void);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- Reads the cycle counter CSR (`rdcycle`), extracts the four least significant bits and returns them (0 to 15).

## Team decisions

- The function takes no arguments and cannot fail.
- The four bits are extracted with `andi a0, t0, 15`, which is exactly what the specification says.

## Tests (`test_ac07.c`)

- 200 calls, with a pause that changes between calls: every value is between 0 and 15, more than one value shows up, and some value is 8 or more (all 4 bits are used).
- The value is random by nature, so the test cannot check exact values. For the simulation, the Sprint 3 tests will replace this function by one that returns a fixed sequence.

## Implementation note

Leaf function. `rdcycle t0` reads the lower 32 bits of the counter. If the assembler does not know `rdcycle`, try `-march=rv32imd_zicsr_zicntr`. If the program stops with "illegal instruction" when it runs, the system does not allow user programs to read the counter: tell the teacher.
