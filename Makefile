ARCH = x86/64

CC = x86_64-elf-gcc
LD = x86_64-elf-ld

KERNEL/x86/OBJ = \
	kernel/x86/acpi.o \
	kernel/x86/asm.o \
	kernel/x86/isr.o \
	kernel/x86/kprintf.o \
	kernel/x86/lapic.o \
	kernel/x86/pit.o \
	kernel/x86/vga.o

KERNEL/x86/64/OBJ = \
	kernel/x86/64/asm.o \
	kernel/x86/64/cpu.o \
	kernel/x86/64/kernel.o \
	kernel/x86/64/mm.o \
	kernel/x86/64/portio.o \
	kernel/x86/64/spinlock.o \
	$(KERNEL/x86/OBJ)

KERNEL/OBJ = \
	$(KERNEL/$(ARCH)/OBJ) \
	kernel/align.o \
	kernel/panic.o

LIB/OBJ = \
	lib/memcmp.o \
	lib/memcpy.o \
	lib/memset.o

OBJ = \
	$(KERNEL/OBJ) \
	$(LIB/OBJ)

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

KERNEL/x86/64/CFLAGS = -Ikernel/x86/64 -Ikernel/x86

CFLAGS = $(WARNINGS) $(KERNEL/$(ARCH)/CFLAGS) -Ikernel -Ilib -std=c99 \
	-fno-pic -O3 -ffreestanding -mcmodel=kernel -mno-red-zone \
	-mno-sse -mno-sse2

all: kernel/$(ARCH)/disk

%.o: %.c
	$(CC) -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	$(CC) -c -o $*.o $(CFLAGS) $*.S

kernel/x86/64/loader: kernel/x86/64/loader.o
	$(LD) -o kernel/x86/64/loader --oformat binary -Ttext 0x7C00 \
	kernel/x86/64/loader.o

kernel/x86/64/kernel: $(OBJ) kernel/x86/64/kernel.ld
	$(LD) -o kernel/x86/64/kernel --oformat binary \
	-T kernel/x86/64/kernel.ld $(OBJ)

kernel/x86/64/disk: kernel/x86/64/loader kernel/x86/64/kernel
	dd if=/dev/zero of=kernel/x86/64/disk count=68
	dd if=kernel/x86/64/loader of=kernel/x86/64/disk conv=notrunc
	dd if=kernel/x86/64/kernel of=kernel/x86/64/disk conv=notrunc seek=4

kernel/x86/64/run:
	qemu-system-x86_64 -drive format=raw,file=kernel/x86/64/disk \
	-smp cores=2

run: all kernel/$(ARCH)/run

usb: kernel/$(ARCH)/disk
	dd if=kernel/$(ARCH)/disk of=/dev/disk2

kernel/x86/64/clean:
	rm -f kernel/x86/64/loader kernel/x86/64/loader.o \
	kernel/x86/64/kernel kernel/x86/64/disk

clean: kernel/$(ARCH)/clean
	rm -f $(OBJ)
