ARCH = x86/64

CC = x86_64-elf-gcc
AS = x86_64-elf-as
LD = x86_64-elf-ld

x86/64/OBJ = \
	x86/64/entry.o \
	x86/64/cpu.o \
	x86/64/e820.o \
	x86/64/hang.o \
	x86/64/heap.o \
	x86/64/interrupts.o \
	x86/64/io.o \
	x86/64/kernel.o \
	x86/64/pit.o \
	x86/64/pmm.o \
	x86/64/vga.o \
	x86/64/vmm.o

OBJ = \
	$($(ARCH)/OBJ) \
	align.o \
	memcpy.o \
	memset.o

CFLAGS = \
	-std=c99 \
	-Wpedantic \
	-Wall \
	-Wextra \
	-ffreestanding \
	-mno-sse \
	-mno-sse2 \
	-mno-red-zone \
	-mcmodel=large \
	-I$(ARCH) \
	-Iinclude \
	-O3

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
	rm -f $(ARCH)/mbr $(ARCH)/kernel $(ARCH)/disk $(ARCH)/*.o
