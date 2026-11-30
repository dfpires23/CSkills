# ARQCP — Robot support functions

## Scope and Status

Sprint 2 delivers twelve RISC-V Assembly functions callable from C, accompanied by automated tests.

- **Implemented and tested:** AC01 to AC12.

## Function Catalogue

| Criterion | Function | Status |
| :--- | :--- | :--- |
| AC01 | [`encrypt_data`](../../arqcp/AC01/readme.md)       | ✅ Implemented |
| AC02 | [`decrypt_data`](../../arqcp/AC02/readme.md)       | ✅ Implemented |
| AC03 | [`insert_event`](../../arqcp/AC03/readme.md)       | ✅ Implemented |
| AC04 | [`get_event`](../../arqcp/AC04/readme.md)          | ✅ Implemented |
| AC05 | [`insert_step_event`](../../arqcp/AC05/readme.md)  | ✅ Implemented |
| AC06 | [`get_step_event`](../../arqcp/AC06/readme.md)     | ✅ Implemented |
| AC07 | [`get_rnd_value`](../../arqcp/AC07/readme.md)      | ✅ Implemented |
| AC08 | [`format_command`](../../arqcp/AC08/readme.md)     | ✅ Implemented |
| AC09 | [`extract_data`](../../arqcp/AC09/readme.md)       | ✅ Implemented |
| AC10 | [`sort_array`](../../arqcp/AC10/readme.md)         | ✅ Implemented |
| AC11 | [`median`](../../arqcp/AC11/readme.md)             | ✅ Implemented |
| AC12 | [`trim_string`](../../arqcp/AC12/readme.md)        | ✅ Implemented |

## Repository Organization

```text
doc/USARQCP/        # Documentation for the ARQCP project
    readme.md
    decisions.md
    testing.md
arqcp/              # Assembly source code, C tests, and Makefiles
    AC09/
        extract_data.s
        extract_data.h
        test_ac09.c
        Makefile
        readme.md
    AC10/
        ...
```

*📌 **Additional Note:** The root `arqcp/` directory contains all source code and the orchestration scripts. No executable code is kept inside the `doc/USARQCP/` folder. For instructions on how to compile and run the tests in the **AntiX/QEMU** environment, please refer to the [README.md](../../arqcp/README.md) in the `arqcp/` directory.*
