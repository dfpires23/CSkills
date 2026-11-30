# Shared Contract Decisions

## Environment and Memory

- **Architecture:** Linux RV32IM using the course RISC-V calling convention (`riscv32-linux-gcc`, ILP32D).
- **Data Types:** 32-bit `int` and pointers, 16-bit `short`, and 8-bit bytes.
- **Memory Ownership:** The caller owns all memory; no allocation is performed by the functions.
- **Pointer Validity:** Pointers must refer to valid accessible storage. `NULL` pointers make the function fail (return `0`, or `NULL` in `get_event`; see the table below). Handling of any other invalid address is undefined.
- **Overlap:** Input and output buffers must not overlap unless the function explicitly operates in-place (e.g., `sort_array`, `median`, `trim_string`). `encrypt_data` and `decrypt_data` need different `in` and `out` buffers.

## Technical Decisions & Status

| Criterion | Topic | Decision | Status |
| :--- | :--- | :--- | :--- |
| **AC01** | Cipher | Key reduced modulo 90 (the range `'!'`–`'z'` has 90 characters). A character outside the range fails and leaves `out` empty. An empty string succeeds. | ✅ Implemented |
| **AC02** | Decipher | Same rules as AC01; undoes `encrypt_data` for the same key. | ✅ Implemented |
| **AC03** | Insert Event | `n` is the table length (1 to `TABLE_SIZE`). There is room when `0 <= *index < n`. Stores the pointer (no copy). A failure changes nothing; a `NULL` event fails. | ✅ Implemented |
| **AC04** | Get Event | Valid index is `0` to `n - 1`, otherwise `NULL`. Returns the stored pointer; a never-filled entry is `NULL`. | ✅ Implemented |
| **AC05** | Step Entry | `tindex` goes in the upper 16 bits and `penalty` in the lower 16 bits, both as raw bit patterns (a negative penalty does not change the upper half). Any `n > 0` is accepted (production: `n = 16`). There is room when `0 <= *index < n`. A failure changes nothing. | ✅ Implemented |
| **AC06** | Get Step Entry | Valid index is `0` to `n - 1` and `n` must be greater than 0. On failure the outputs that are not `NULL` are set to `0`. A `NULL` `steps`, `tindex` or `penalty` fails. The array is not changed. | ✅ Implemented |
| **AC07** | Random Value | Returns the four least significant bits of the cycle counter (`rdcycle`), from 0 to 15. No particular sequence or distribution is required. | ✅ Implemented |
| **AC08** | Command Byte | Names are exactly `gth` and `sli` (lowercase). `gth` needs `arg = 0` and returns `0x40`. `sli` accepts `arg` from 0 to 31 (one bit per LED) and returns `0x80 + arg`. Anything else returns `0`. | ✅ Implemented |
| **AC09** | Sensor JSON | Requires exactly two unique keys and signed int32 values. Rejects extras or malformed syntax. Leading zeros are accepted (`007` → 7). | ✅ Implemented |
| **AC10** | Sort Order | Accepts only `1` (ascending) or `0` (descending); other values fail. | ✅ Implemented |
| **AC11** | Even Median | Uses the mean of the central pair, truncating toward zero, computed without overflow. | ✅ Implemented |
| **AC11** | Failed Median | Returns `0` on failure and sets `*me = 0`. | ✅ Implemented |
| **AC12** | Trim Spaces | Only the space (ASCII 32) is removed; tabs and newlines are kept. | ✅ Implemented |

## Implementation Rationale

The following technical choices were made to ensure consistent and testable behavior across the project:

- **AC01/AC02 (Cipher Key):** The range has 90 characters, so a shift of 90 gives the same text. Reducing the key first keeps the arithmetic small. The key is unsigned, so the remainder is unsigned (`remu`); a signed remainder would be negative for keys above `INT_MAX`.
- **AC03/AC04 (Event Table):** The API gives no string sizes, so the table stores the caller's pointers and the caller keeps the strings alive. `n` is the length of the table, not the number of entries in use.
- **AC05/AC06 (Step Entries):** The specification puts `tindex` in the most significant 16 bits and `penalty` in the least significant 16 bits. Each `short` is packed as its raw 16 bits, so a negative value does not spill into the other half, and unpacking returns the same `short` values.
- **AC08 (Command Byte):** The two most significant bits are the command (`01` for `gth`, `10` for `sli`) and the six least significant bits are the argument. Figure 7 only defines five LEDs (bits 0 to 4), so the code accepts 0 to 31 and bit 5 is never set; the text of section 5.2.5.1 mentions six argument bits, so this is to be confirmed with the lecturer (to accept 0 to 63, change one constant in `format_command.s`). The result is `0x80` to `0x9F`, so C code must keep it in an `unsigned char`.
- **AC09 (JSON Parsing):** Parsing is separated from physical validation. The parser validates syntax and integer range; any real-world physical limits belong to the application using those readings.
- **AC11 (Even Median):** Using the mean of the central pair is a familiar convention. Truncation toward zero was chosen because it is explicit, reproducible, and highly testable.
