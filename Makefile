ARCH = x86/64

CC = x86_64-elf-gcc
LD = x86_64-elf-ld

x86/OBJ = \
	x86/acpi.o \
	x86/asm.o \
	x86/isr.o \
	x86/kprintf.o \
	x86/lapic.o \
	x86/pit.o \
	x86/vga.o

x86/64/OBJ = \
	x86/64/asm.o \
	x86/64/cpu.o \
	x86/64/kernel.o \
	x86/64/mm.o \
	x86/64/portio.o \
	x86/64/spinlock.o \
	$(x86/OBJ)

LIB/OBJ = \
	lib/memcmp.o \
	lib/memcpy.o \
	lib/memset.o

OBJ = \
	$($(ARCH)/OBJ) \
	$(LIB/OBJ) \
	align.o \
	panic.o

WARNINGS = \
	-Wall \
	-Wcast-align \
	-Wconversion \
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

x86/64/CFLAGS = -Ix86/64 -Ix86

CFLAGS = $(WARNINGS) $($(ARCH)/CFLAGS) -I. -Ilib -std=c99 -fno-pic -O3 \
	-ffreestanding -mcmodel=kernel -mno-red-zone -mno-sse -mno-sse2

all: $(ARCH)/disk

%.o: %.c
	$(CC) -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	$(CC) -c -o $*.o $(CFLAGS) $*.S

x86/64/loader: x86/64/loader.o
	$(LD) -o x86/64/loader --oformat binary -Ttext 0x7C00 x86/64/loader.o

x86/64/kernel: $(OBJ) x86/64/kernel.ld
	$(LD) -o x86/64/kernel --oformat binary -T x86/64/kernel.ld $(OBJ)

x86/64/disk: x86/64/loader x86/64/kernel
	dd if=/dev/zero of=x86/64/disk count=68
	dd if=x86/64/loader of=x86/64/disk conv=notrunc
	dd if=x86/64/kernel of=x86/64/disk conv=notrunc seek=4

x86/64/run:
	qemu-system-x86_64 -drive format=raw,file=x86/64/disk -smp cores=2

run: all $(ARCH)/run

usb: $(ARCH)/disk
	dd if=$(ARCH)/disk of=/dev/disk2

x86/64/clean:
	rm -f x86/64/loader x86/64/kernel x86/64/disk x86/64/*.o x86/*.o

clean: $(ARCH)/clean
	rm -f lib/*.o *.o
