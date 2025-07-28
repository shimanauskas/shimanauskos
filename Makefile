ARCH = x86/64

CC = x86_64-elf-gcc
AS = x86_64-elf-as
LD = x86_64-elf-ld

x86/OBJ = x86/acpi.o x86/kprintf.o x86/lapic.o x86/pit.o x86/vga.o

x86/64/OBJ = x86/64/asm.o x86/64/kernel.o x86/64/mm.o $(x86/OBJ)

OBJ = $($(ARCH)/OBJ) align.o heap.o memcmp.o memcpy.o memset.o

x86/64/CFLAGS = -Ix86/64 -Ix86

CFLAGS = $($(ARCH)/CFLAGS) -I. -O3 -Wpedantic -Wall -Wextra -ffreestanding \
	-mcmodel=kernel -mno-red-zone -mno-sse -mno-sse2 -std=c99

all: $(ARCH)/disk

x86/64/disk: x86/64/loader x86/64/kernel
	dd if=/dev/zero of=x86/64/disk bs=512 count=66
	dd if=x86/64/loader of=x86/64/disk conv=notrunc
	dd if=x86/64/kernel of=x86/64/disk bs=512 seek=2 conv=notrunc

x86/64/loader: x86/64/loader.o
	$(LD) -o x86/64/loader --oformat binary -Ttext 0x7C00 x86/64/loader.o

x86/64/kernel: $(OBJ) x86/64/kernel.ld
	$(LD) -o x86/64/kernel --oformat binary -T x86/64/kernel.ld $(OBJ)

%.o: %.c
	$(CC) -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	$(AS) -c -o $*.o $*.S

run: all $(ARCH)/run

x86/64/run:
	qemu-system-x86_64 -drive format=raw,file=x86/64/disk -smp cores=2

clean: $(ARCH)/clean
	rm -f *.o

x86/64/clean:
	rm -f x86/64/loader x86/64/kernel x86/64/disk x86/64/*.o x86/*.o
