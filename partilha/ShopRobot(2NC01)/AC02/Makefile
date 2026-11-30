CC=riscv32-linux-gcc
CFLAGS=-Wall -Wextra -fanalyzer -g
ARCHFLAGS=-march=rv32imd -mabi=ilp32d
LIBRV32=${HOME}/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot

program.elf: test_ac02.o decrypt_data.o encrypt_data.o
	$(CC) $(CFLAGS) $(ARCHFLAGS) test_ac02.o decrypt_data.o encrypt_data.o -o program.elf

test_ac02.o: test_ac02.c
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c test_ac02.c

decrypt_data.o: decrypt_data.s decrypt_data.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c decrypt_data.s

encrypt_data.o: ../AC01/encrypt_data.s ../AC01/encrypt_data.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c ../AC01/encrypt_data.s -o encrypt_data.o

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
