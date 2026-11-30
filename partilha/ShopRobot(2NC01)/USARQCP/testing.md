# Testing and Implementation Plan

## Current Status and Execution

The per-function `readme.md` files define the specific test cases for each criterion. 

- **Implemented (AC01–AC12):** These functions have complete Assembly sources and C tests. They successfully pass all checks in the course's AntiX/QEMU environment.
- **Execution:** Run `make build` from the `arqcp/` directory to execute the complete test suite with a summary report, or `make run` to run all criteria with the Makefile. Individual criteria can be tested using `make run-acXX` (e.g., `make run-ac09`).
- **Dependencies:** `AC02` builds its own object from `../AC01/encrypt_data.s` for the round-trip test, and `AC11` from `../AC10/sort_array.s`. This avoids conflicts with the build artifacts of the other criteria.

## What to Verify (Unit Tests)

When implementing and testing individual Assembly functions, the following strict criteria must be verified:

- **Outputs & State:** Return values, output contents, pointer identity where relevant, index updates, and failure side effects.
- **Memory Boundaries:** Boundary sizes, signed values, duplicates, and representative invalid inputs within the documented memory preconditions.
- **Buffer Safety:** Use sentinels around writable buffers to detect over-writes, and confirm that input-only objects remain unchanged. Ensure exact-width stores (e.g., `short` outputs must not overwrite four bytes) and verify C-string terminators.
- **ABI Compliance:** Arguments and results must be in appropriate registers, callee-saved registers preserved, stack restored and aligned, and return address saved where calls occur.
- **Reproducibility:** Use fixed reproducible input vectors. 

*Note: `NULL` pointers are tested (the functions return `0`, or `NULL` in `get_event`). Do not test other invalid pointers, insufficient allocations, or unsupported overlaps as though the API promised to recover from them. Hardware-level Pico testing is separate and does not replace the course Linux RISC-V/QEMU tests.*

## Integration Testing Strategy

- **AC01 + AC02:** Encrypt then decrypt all 90 characters with boundary keys. The expected values of each function are also tested independently.
- **AC05 + AC06:** Tested separately with the same bit patterns (for example `0x0001FFFF` is `tindex 1`, `penalty -1`), including negative values and the limits of `short int`. `AC06` builds its entries by hand and does not need `AC05`.
- **AC10 + AC11:** `median` runs against the actual `sort_array`, including overflow-sensitive even cases.

## Randomness Exception (AC07)

For `get_rnd_value`, the test checks the range (0 to 15) over many calls, that more than one value shows up, and that some value is 8 or more (all four bits are used). Do not require a particular sequence, a uniform distribution, distinct consecutive results, or coverage of all 16 values.
