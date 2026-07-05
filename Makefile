ARCH = x86/64

KERNEL/x86/OBJ = \
	kernel/x86/E820.o \
	kernel/x86/acpi.o \
	kernel/x86/asm.o \
	kernel/x86/exceptions.o \
	kernel/x86/idt.o \
	kernel/x86/irq.o \
	kernel/x86/kernel.o \
	kernel/x86/keyboard.o \
	kernel/x86/kprintf.o \
	kernel/x86/lapic.o \
	kernel/x86/madt.o \
	kernel/x86/pic.o \
	kernel/x86/pit.o \
	kernel/x86/vga.o

KERNEL/x86/64/OBJ = \
	kernel/x86/64/entry.o \
	kernel/x86/64/cpu.o \
	kernel/x86/64/idt.o \
	kernel/x86/64/isr.o \
	kernel/x86/64/mm.o \
	kernel/x86/64/portio.o \
	kernel/x86/64/spinlock.o \
	$(KERNEL/x86/OBJ)

KERNEL/OBJ = \
	$(KERNEL/$(ARCH)/OBJ) \
	kernel/panic.o \
	kernel/timer.o

LIB/OBJ = \
	lib/align.o \
	lib/checksum.o \
	lib/memcmp.o \
	lib/memcpy.o \
	lib/memset.o

LOADER/x86/64/OBJ = \
	loader/x86/mbr.o \
	loader/x86/64/loader.o

OBJ = \
	$(KERNEL/OBJ) \
	$(LIB/OBJ) \
	$(LOADER/$(ARCH)/OBJ)

WARNINGS = \
	-Wall \
	-Wcast-align \
	-Wconversion \
	-Werror \
	-Wextra \
	-Winline \
	-Wmissing-declarations \
	-Wnested-externs \
	-Wno-array-bounds \
	-Wno-long-long \
	-Wpedantic \
	-Wpointer-arith \
	-Wredundant-decls \
	-Wshadow \
	-Wstrict-prototypes \
	-Wwrite-strings

CFLAGS/x86/64 = -Ikernel/x86/64 -Ikernel/x86 -Iloader/x86

CFLAGS = $(WARNINGS) $(CFLAGS/$(ARCH)) -Ikernel -Ilib -std=c99 -fno-pic -O3 \
	-ffreestanding -mcmodel=kernel -mno-red-zone -mno-sse -mno-sse2

all: target target/$(ARCH)/disk

%.o: %.c
	$(CC) -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	$(CC) -c -o $*.o $(CFLAGS) $*.S

lib/lib.a: $(LIB/OBJ)
	$(AR) -rs lib/lib.a $(LIB/OBJ)

target:
	mkdir -p target/$(ARCH)

target/x86/mbr: loader/x86/mbr.o
	$(LD) -o target/x86/mbr --fatal-warnings --oformat binary \
	-Ttext 0x7C00 loader/x86/mbr.o

target/x86/64/loader: loader/x86/64/loader.o
	$(LD) -o target/x86/64/loader --fatal-warnings --oformat binary \
	-Ttext 0x7E00 loader/x86/64/loader.o

target/x86/64/kernel: $(KERNEL/OBJ) kernel/x86/64/kernel.ld lib/lib.a
	$(LD) -o target/x86/64/kernel --fatal-warnings --oformat binary \
	-T kernel/x86/64/kernel.ld $(KERNEL/OBJ) lib/lib.a

target/x86/64/disk: target/x86/mbr target/x86/64/loader target/x86/64/kernel
	dd if=/dev/zero of=target/x86/64/disk count=68
	dd if=target/x86/mbr of=target/x86/64/disk conv=notrunc
	dd if=target/x86/64/loader of=target/x86/64/disk conv=notrunc seek=1
	dd if=target/x86/64/kernel of=target/x86/64/disk conv=notrunc seek=3

run/x86/64:
	qemu-system-x86_64 -drive format=raw,file=target/x86/64/disk \
	-smp cores=2

run: all run/$(ARCH)

clean:
	rm -rf target lib/lib.a $(OBJ)
