OBJ = \
	entry.o \
	align.o \
	cpu.o \
	e820.o \
	hang.o \
	heap.o \
	interrupts.o \
	io.o \
	kernel.o \
	memcpy.o \
	memset.o \
	pit.o \
	pmm.o \
	vga.o \
	vmm.o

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
	-Os

all: disk

disk: mbr kernel
	cat mbr kernel > disk

mbr: mbr.o
	x86_64-elf-ld -o mbr --oformat binary -Ttext 0x7C00 mbr.o

kernel: $(OBJ)
	x86_64-elf-ld -o kernel --oformat binary -T kernel.ld $(OBJ)

%.o: %.c
	x86_64-elf-gcc -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	x86_64-elf-as -c -o $*.o $*.S

run: all
	qemu-system-x86_64 -drive format=raw,file=disk

clean:
	rm -f mbr kernel disk *.o
