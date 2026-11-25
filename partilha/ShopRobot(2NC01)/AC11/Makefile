CC=riscv32-linux-gcc
CFLAGS=-Wall -Wextra -fanalyzer -g
ARCHFLAGS=-march=rv32imd -mabi=ilp32d
LIBRV32=${HOME}/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot
SORT_DIR=../AC10

program.elf: test_ac11.o median.o sort_array.o
	$(CC) $(CFLAGS) $(ARCHFLAGS) test_ac11.o median.o sort_array.o -o program.elf

test_ac11.o: test_ac11.c
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c test_ac11.c

median.o: median.s median.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c median.s

sort_array.o: $(SORT_DIR)/sort_array.s $(SORT_DIR)/sort_array.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c $(SORT_DIR)/sort_array.s -o sort_array.o

clean:
	rm -f *.o *.elf .gdbinit

run: program.elf
	qemu-riscv32 -L $(LIBRV32) ./program.elf

debug: program.elf .gdbinit
	@echo "On other terminal window do:"
	@echo "riscv32-linux-gdb --tui ./program.elf"
	@echo "or just paste"
	@echo -n "cd $(CURDIR) ; riscv32-linux-gdb --tui ./program.elf" \
		| xclip -selection clipboard
	qemu-riscv32 -L $(LIBRV32) -g 1234 program.elf -S

define GDBINIT
target extended-remote localhost:1234
set sysroot ~/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot
break main
continue

endef

export GDBINIT

.gdbinit:
	@echo "$$GDBINIT" >.gdbinit
