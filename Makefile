ARCH = x86/64
PLATFORM = pc
FIRMWARE = bios

KERNEL/arch/x86/64/OBJ = \
	kernel/arch/x86/64/entry.o \
	kernel/arch/x86/64/cpu.o \
	kernel/arch/x86/64/idt.o \
	kernel/arch/x86/64/isr.o \
	kernel/arch/x86/64/port_io.o \
	kernel/arch/x86/64/spinlock.o \
	kernel/arch/x86/64/vmm.o

KERNEL/arch/x86/OBJ = \
	kernel/arch/x86/apic.o \
	kernel/arch/x86/asm.o \
	kernel/arch/x86/exceptions.o \
	kernel/arch/x86/idt.o \
	kernel/arch/x86/pmm.o

KERNEL/platform/pc/boot/bios = \
	kernel/platform/pc/boot/bios/e820.o \
	kernel/platform/pc/boot/bios/rsdp.o \
	kernel/platform/pc/boot/bios/vbe.o

KERNEL/platform/pc/OBJ = \
	$(KERNEL/platform/pc/boot/$(FIRMWARE)) \
	kernel/platform/pc/acpi/acpi.o \
	kernel/platform/pc/acpi/madt.o \
	kernel/platform/pc/cons.o \
	kernel/platform/pc/irq.o \
	kernel/platform/pc/kernel.o \
	kernel/platform/pc/pic.o \
	kernel/platform/pc/pit.o

KERNEL/pc/x86/64/OBJ = \
	$(KERNEL/arch/x86/64/OBJ) \
	$(KERNEL/arch/x86/OBJ) \
	$(KERNEL/platform/pc/OBJ)

KERNEL/OBJ = \
	kernel/cons.o \
	kernel/fb.o \
	kernel/panic.o \
	kernel/timer.o

LIB/OBJ = \
	lib/align.o \
	lib/checksum.o \
	lib/font.o \
	lib/memcpy.o \
	lib/memset.o \
	lib/strnlen.o

LOADER/pc/x86/64/OBJ = \
	loader/pc/x86/64/loader.o \
	loader/pc/x86/mbr.o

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

x86/64/CFLAGS = -mcmodel=kernel

CFLAGS = \
	$($(ARCH)/CFLAGS) \
	$(WARNINGS) \
	-Ikernel \
	-Ilib \
	-O3 \
	-ffreestanding \
	-fno-pic \
	-fpack-struct \
	-m64 \
	-mgeneral-regs-only \
	-mno-red-zone \
	-mno-sse \
	-mno-sse2 \
	-std=c23

all: target target/$(PLATFORM)/$(ARCH)/disk

%.o: %.c
	$(CC) -c -o $*.o $(CFLAGS) $*.c

%.o: %.S
	$(CC) -c -o $*.o -Ilib $*.S

lib/lib.a: $(LIB/OBJ)
	$(AR) -rs lib/lib.a $(LIB/OBJ)

target:
	mkdir -p target/$(PLATFORM)/$(ARCH)

target/pc/x86/mbr: loader/pc/x86/mbr.o
	$(LD) -o target/pc/x86/mbr --fatal-warnings --oformat binary \
	-Ttext 0x7C00 loader/pc/x86/mbr.o

target/pc/x86/64/loader: loader/pc/x86/64/loader.o
	$(LD) -o target/pc/x86/64/loader --fatal-warnings --oformat binary \
	-Ttext 0x7E00 loader/pc/x86/64/loader.o

target/pc/x86/64/kernel: $(KERNEL/pc/x86/64/OBJ) $(KERNEL/OBJ) lib/lib.a \
kernel/arch/x86/64/kernel.ld
	$(LD) -o target/pc/x86/64/kernel --fatal-warnings \
	--oformat elf64-little -T kernel/arch/x86/64/kernel.ld \
	$(KERNEL/pc/x86/64/OBJ) $(KERNEL/OBJ) lib/lib.a

target/pc/x86/64/disk: target/pc/x86/mbr target/pc/x86/64/loader \
target/pc/x86/64/kernel
	dd if=/dev/zero of=target/pc/x86/64/disk count=75
	dd if=target/pc/x86/mbr of=target/pc/x86/64/disk conv=notrunc
	dd if=target/pc/x86/64/loader of=target/pc/x86/64/disk conv=notrunc \
	seek=1
	dd if=target/pc/x86/64/kernel of=target/pc/x86/64/disk conv=notrunc \
	seek=11

run/pc/x86/64:
	qemu-system-x86_64 -drive format=raw,file=target/pc/x86/64/disk -smp 2

run: all run/$(PLATFORM)/$(ARCH)

clean:
	rm -rf target lib/lib.a $(KERNEL/$(PLATFORM)/$(ARCH)/OBJ) \
	$(KERNEL/OBJ) $(LIB/OBJ) $(LOADER/$(PLATFORM)/$(ARCH)/OBJ)
