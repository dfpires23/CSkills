# ARQCP — Sprint 2

Implementations of acceptance criteria AC01–AC12. Each directory contains the Assembly code (`.s`), header (`.h`), C tests (`.c`), and its corresponding `Makefile`. Directories without a `Makefile` (exercises not done yet) are reported as `--- No Make available ---`.

## How to Run Tests

In the **AntiX/QEMU** environment, open the terminal in this root directory. To run the tests, you can do:

**1. Run all tests using the build script** (recommended):
```sh
make build
```

*The script enters each directory, compiles, runs the tests in QEMU, cleans up the generated intermediate files, and returns a global report on the project's status.*

**2. Run all tests using the Makefile**:
```sh
make run
make clean
```

*Stops at the first criterion that fails. Use `make -k run` to continue after a failure.*

**3. Compile only** (all criteria, or one, e.g., AC09):
```sh
make all
make ac09
make clean
```

**4. Run a specific criterion** (e.g., AC09):
```sh
make run-ac09
make clean-ac09
```

*(You can replace `ac09` with `ac01`, `ac10`, etc.)*

## Toolchain Configuration (AntiX)

The `Makefile` files are configured for the course environment:

* **Compiler:** `riscv32-linux-gcc`
* **Flags:** `-Wall -Wextra -fanalyzer -g -march=rv32imd -mabi=ilp32d`
* **Emulator:** `qemu-riscv32` (with the Bootlin sysroot at `$(HOME)/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot`)

*📌 **Dependency Note:** `AC02` compiles the source code from `AC01`, and `AC11` compiles the source code from `AC10`. They share the `.s` source files directly, ensuring no generated `.o` files are improperly reused.*
