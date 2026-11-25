# Override these with the compiler/runner supplied by the course VM.
RISCV_CC ?= riscv32-linux-gcc
QEMU ?= qemu-riscv32
ARCH_FLAGS ?= -march=rv32imd -mabi=ilp32d
CPPFLAGS += -I.
CFLAGS ?= -std=c11 -O0 -g -Wall -Wextra -Werror -pedantic -fanalyzer
LIBRV32 ?= $(HOME)/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot
LDFLAGS ?=
QEMU_FLAGS ?= -L $(LIBRV32)

TARGET := build/test_decrypt_data
OBJECTS := build/decrypt_data.o build/test_decrypt_data.o build/encrypt_data.o
TRY := build/try
ARGS ?= ShopRobot! 7

.PHONY: all run test clean try
all: $(TARGET)
build:
	mkdir -p $@
build/decrypt_data.o: decrypt_data.s | build
	$(RISCV_CC) $(ARCH_FLAGS) -g -c $< -o $@
build/test_decrypt_data.o: test_decrypt_data.c decrypt_data.h ../AC01/encrypt_data.h | build
	$(RISCV_CC) $(ARCH_FLAGS) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
$(TARGET): $(OBJECTS)
	$(RISCV_CC) $(ARCH_FLAGS) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@
run: $(TARGET)
	$(QEMU) $(QEMU_FLAGS) ./$(TARGET)
test: run
build/try.o: try.c decrypt_data.h | build
	$(RISCV_CC) $(ARCH_FLAGS) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
$(TRY): build/decrypt_data.o build/try.o
	$(RISCV_CC) $(ARCH_FLAGS) $(LDFLAGS) build/decrypt_data.o build/try.o $(LDLIBS) -o $@
try: $(TRY)
	$(QEMU) $(QEMU_FLAGS) ./$(TRY) $(ARGS)
clean:
	rm -rf build

build/encrypt_data.o: ../AC01/encrypt_data.s | build
	$(RISCV_CC) $(ARCH_FLAGS) -g -c $< -o $@
