# Override these with the compiler/runner supplied by the course VM.
RISCV_CC ?= riscv32-linux-gcc
QEMU ?= qemu-riscv32
ARCH_FLAGS ?= -march=rv32imd -mabi=ilp32d
CPPFLAGS += -I.
CFLAGS ?= -std=c11 -O0 -g -Wall -Wextra -Werror -pedantic -fanalyzer
LIBRV32 ?= $(HOME)/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot
LDFLAGS ?=
QEMU_FLAGS ?= -L $(LIBRV32)

TARGET := build/test_insert_event
OBJECTS := build/insert_event.o build/test_insert_event.o
TRY := build/try
ARGS ?= 50 0 Crash

.PHONY: all run test clean try
all: $(TARGET)
build:
	mkdir -p $@
build/insert_event.o: insert_event.s | build
	$(RISCV_CC) $(ARCH_FLAGS) -g -c $< -o $@
build/test_insert_event.o: test_insert_event.c insert_event.h | build
	$(RISCV_CC) $(ARCH_FLAGS) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
$(TARGET): $(OBJECTS)
	$(RISCV_CC) $(ARCH_FLAGS) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@
run: $(TARGET)
	$(QEMU) $(QEMU_FLAGS) ./$(TARGET)
test: run
build/try.o: try.c insert_event.h | build
	$(RISCV_CC) $(ARCH_FLAGS) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
$(TRY): build/insert_event.o build/try.o
	$(RISCV_CC) $(ARCH_FLAGS) $(LDFLAGS) build/insert_event.o build/try.o $(LDLIBS) -o $@
try: $(TRY)
	$(QEMU) $(QEMU_FLAGS) ./$(TRY) $(ARGS)
clean:
	rm -rf build
