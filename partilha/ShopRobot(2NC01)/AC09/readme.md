# AC09 — `extract_data`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC09**, project specification §6.2.7.

## Interface

```c
int extract_data(char *str, int *tvalue, int *hvalue);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- Input is a JSON object with `hum` and `temp` values, e.g. `{"hum":xx, "temp":xx}`.
- Success: return `1`, temperature in `*tvalue`, humidity in `*hvalue`.
- Failure: return `0` and set both outputs to `0`.
- R56: reversed key order, extra spaces and negative numbers are accepted; decimal values fail.

## Team decisions

- Exactly two keys, `hum` and `temp`, each once. Missing, duplicate, unknown or extra keys fail.
- Integer: optional `-`, one or more digits, signed 32-bit range (overflow fails). Leading zeros are accepted (`007` → 7). `+`, `.` and exponents fail.
- Whitespace (space, tab, CR, LF) is allowed between tokens, not inside keys or numbers. Nothing else may follow `}`.
- Outputs are written only after the whole string is valid. The input is not modified.
- `NULL`: `tvalue` or `hvalue` NULL returns `0` and writes nothing. `str` NULL returns `0` and sets both outputs to `0`.
- No physical limits on temperature or humidity.

## Tests (`test_ac09.c`)

- **Success:** standard input; reversed keys with spaces; negative humidity; tabs/CR/LF; `INT_MIN` and `INT_MAX`; `007` and `-0`.
- **Failure:** decimals; missing, duplicate, unknown or extra key; malformed input (empty, missing brace, quoted number, trailing garbage, missing digits, comma or colon); `+1`; `1e2`; overflow in both directions; invalid second value after a valid first.
- Every failure checks the return value, both outputs equal to `0`, and the input unchanged.
- `NULL` pointers.
