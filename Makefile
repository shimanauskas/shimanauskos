ARCH = x86/64

CC = x86_64-elf-gcc
AS = x86_64-elf-as
LD = x86_64-elf-ld

x86/OBJ = x86/idle.o x86/interrupts.o x86/kprintf.o x86/lapic.o x86/pit.o \
	 x86/vga.o

x86/64/OBJ = x86/64/entry.o x86/64/cpu.o x86/64/e820.o x86/64/io.o \
	x86/64/kernel.o x86/64/mm.o $(x86/OBJ)

OBJ = $($(ARCH)/OBJ) align.o heap.o memcpy.o memset.o

x86/64/CFLAGS = -Ix86/64 -Ix86

CFLAGS = $($(ARCH)/CFLAGS) -I. -O3 -Wpedantic -Wall -Wextra \
	-ffreestanding -mcmodel=large -mno-red-zone -mno-sse -mno-sse2 -std=c99

all: $(ARCH)/disk

x86/64/disk: x86/64/mbr x86/64/kernel
	cat x86/64/mbr x86/64/kernel > x86/64/disk

x86/64/mbr: x86/64/mbr.o
	$(LD) -o x86/64/mbr --oformat binary -Ttext 0x7C00 x86/64/mbr.o

$(ARCH)/kernel: $(OBJ)
	$(LD) -o $(ARCH)/kernel --oformat binary -T $(ARCH)/kernel.ld $(OBJ)

%.o: %.c
	$(CC) -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	$(AS) -c -o $*.o $*.S

run: all $(ARCH)/run

x86/64/run:
	qemu-system-x86_64 -drive format=raw,file=x86/64/disk

clean: $(ARCH)/clean
	rm -f *.o

x86/64/clean:
	rm -f x86/64/mbr x86/64/kernel x86/64/disk x86/64/*.o x86/*.o
