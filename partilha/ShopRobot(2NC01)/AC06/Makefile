CC=riscv32-linux-gcc
CFLAGS=-Wall -Wextra -fanalyzer -g
ARCHFLAGS=-march=rv32imd -mabi=ilp32d
LIBRV32=${HOME}/bin/bootlin/riscv32-buildroot-linux-gnu/sysroot

.PHONY: all clean run debug

all: program.elf

program.elf: test_ac06.o get_step_event.o insert_step_event.o
	$(CC) $(CFLAGS) $(ARCHFLAGS) test_ac06.o get_step_event.o insert_step_event.o -o program.elf

test_ac06.o: test_ac06.c get_step_event.h ../AC05/insert_step_event.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c test_ac06.c

get_step_event.o: get_step_event.s get_step_event.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c get_step_event.s

insert_step_event.o: ../AC05/insert_step_event.s ../AC05/insert_step_event.h
	$(CC) $(CFLAGS) $(ARCHFLAGS) -c ../AC05/insert_step_event.s -o insert_step_event.o

clean:
	rm -f *.o *.elf .gdbinit

run: program.elf
	qemu-riscv32 -L $(LIBRV32) ./program.elf

debug: program.elf .gdbinit
	@echo "On other terminal window do:"
	@echo "riscv32-linux-gdb --tui ./program.elf"
	qemu-riscv32 -L $(LIBRV32) -g 1234 ./program.elf

define GDBINIT
target extended-remote localhost:1234
set sysroot $(LIBRV32)
break main
continue

endef

export GDBINIT

.gdbinit:
	@echo "$$GDBINIT" >.gdbinit
