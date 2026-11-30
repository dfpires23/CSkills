# AC12 — `trim_string`

[Overview](../../doc/USARQCP/readme.md) · [Decisions](../../doc/USARQCP/decisions.md) · [Testing](../../doc/USARQCP/testing.md)

Requirement: **NFR12AC12**, project specification §6.2.7.

## Interface

```c
int trim_string(char *str);
```
*Note: AI was used in the research and development of this funtion.*

## Required contract

- Removes leading and trailing spaces and reduces consecutive spaces between words to one.
- Returns the number of removed spaces.
- R56: only spaces are removed.

## Team decisions

- Space means ASCII 32 only. Tabs and newlines are normal characters.
- The string is changed in place and ends with `\0`. Bytes after the new terminator are not erased.
- Return value = old length − new length.
- Empty string returns `0`. A string with only spaces becomes empty and returns the number of spaces.
- `str == NULL` returns `0`.

## Tests (`test_ac12.c`)

- Both ends and middle (`"  hello   world  "` → 6); already normalized; empty; only spaces; leading only; trailing only; internal run.
- Tabs and newlines kept, including around spaces (`"  a\t  b  "` → `"a\t b"`, 5).
- Sentinels around the buffer are not overwritten, and the return value equals old length − new length.
- `NULL` pointer.
