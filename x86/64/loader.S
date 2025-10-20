#include <E820.h>
#include <paging.h>

.set BOOT, 0x80

.macro PARTITION flag, type, start, len
	.byte \flag
	.skip 3
	.byte \type
	.skip 3
	.long \start
	.long \len
.endm

.global _start

.code16

_start:
	jmp boot

. = 11

.skip 79 # Space for full DOS 7.1 Extended BIOS Parameter Block for FAT32.

boot:
	xorw %ax, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %ss
	movw $0x7C00, %sp

# Enable A20.

	call a20waitout
	movb $0xAD, %al
	outb %al, $0x64

	call a20waitout
	movb $0xD0, %al
	outb %al, $0x64

a20waitin:
	inb $0x64, %al
	testb $1, %al

	jz a20waitin

	inb $0x60, %al

	pushw %ax

	call a20waitout
	movb $0xD1, %al
	outb %al, $0x64

	call a20waitout

	popw %ax

	orb $2, %al
	outb %al, $0x60

	call a20waitout
	movb $0xAE, %al
	outb %al, $0x64

# Load the rest of loader.

	movb $0x42, %ah
	movw $daploader, %si
	int $0x13
	movw $msgloader, %si

	jc error

# Load kernel.

	movb $0x42, %ah
	movw $dapkernel, %si
	int $0x13
	movw $msgkernel, %si

	jc error

# Get memory map.

	xorl %ebx, %ebx
	movw $E820START, %di

0:
	cmpw $E820LIMIT, %di

	jge 0f

	movl $0xE820, %eax
	movl $24, %ecx
	movl $0x534D4150, %edx # Big-endian "SMAP".
	movl $1, 20(%di)
	int $0x15

	jc 0f

	addw $24, %di
	testl %ebx, %ebx

	jnz 0b

0:
	cld

	xorl %eax, %eax
	movw $6, %cx
	rep stosl

	jmp continue

a20waitout:
	inb $0x64, %al
	testb $2, %al

	jnz a20waitout

	ret

hang:
	hlt

	jmp hang

error:
	cld
	lodsb
	orb %al, %al

	jz hang

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp error

.align 16

daploader:
	.byte 16
	.byte 0
	.word 3
	.word 0x7E00
	.word 0
	.quad 1

msgloader:
	.asciz "Can not load the rest of loader\r\n"

. = 440

.skip 4 # Unique disk ID.
.skip 2 # Reserved.

PARTITION BOOT, 0x7F, 4, 64
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0

.word 0xAA55

continue:

# Clear page tables.

	movw $0x7000, %ax
	movw %ax, %ds
	movw %ax, %es

	xorl %eax, %eax
	movw $0x2800, %cx
	movw $0x6000, %di
	rep stosl

# Map the first 1MiB.

	movw $0xF000, %di
	movl $0x7E000 | RW | PRESENT, (%di)

	movw $0xE000, %di
	movl $0x7D000 | RW | PRESENT, (%di)

	movw $0xD000, %di
	movl $0x7C000 | RW | PRESENT, (%di)

	movl $0 | PCD | PWT | RW | PRESENT, %eax
	movw $0x100, %cx
	movw $0xC000, %di
	call map

# Set up recursive paging.

	movw $0xF800, %di
	movl $0x7F000 | RW | PRESENT, (%di)

# Map the first page for page frame stack.

	movw $0xFFF8, %di
	movl $0x7B000 | RW | PRESENT, (%di)

	movw $0xBFE8, %di
	movl $0x7A000 | RW | PRESENT, (%di)

	movw $0xAFF8, %di
	movl $0x79000 | RW | PRESENT, (%di)

	movw $0x9FF8, %di
	movl $0x78000 | RW | PRESENT, (%di)

# Map higher half kernel.

	movw $0xBFF0, %di
	movl $0x77000 | RW | PRESENT, (%di)

	movw $0x7000, %di
	movl $0x76000 | RW | PRESENT, (%di)

	movl $0x10000 | RW | PRESENT, %eax
	movw $8, %cx
	movw $0x6000, %di
	call map

# Enter long mode.

	xorw %ax, %ax
	movw %ax, %ds

	movl $0x20, %eax
	movl %eax, %cr4

	movl $0x7F000, %eax
	movl %eax, %cr3

	movl $0xC0000080, %ecx
	rdmsr
	orl $0x100, %eax
	wrmsr

	movl $0x80000001, %eax
	movl %eax, %cr0

	cli
	lgdt gdtr

	ljmp $8, $trampoline

map:
	movl %eax, (%di)
	addl $PAGE, %eax
	addw $8, %di

	loop map

	ret

.code64

trampoline:
	movw $0x10, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movq $0x7C00, %rsp
	movq $0xFFFFFFFF80000000, %rax

	jmp *%rax

.align 16

dapkernel:
	.byte 16
	.byte 0
	.word 64
	.word 0
	.word 0x1000
	.quad 4

gdt:
	.quad 0
	.quad 0x00AF9A000000FFFF
	.quad 0x00CF92000000FFFF

gdtr:
	.word gdtr - gdt - 1
	.quad gdt

msgkernel:
	.asciz "Can not load kernel\r\n"

. = 0x400

.code16

	cli
	cld

	movl $0x20, %eax
	movl %eax, %cr4

	movl $0x7F000, %eax
	movl %eax, %cr3

	movl $0xC0000080, %ecx
	rdmsr
	orl $0x100, %eax
	wrmsr

	movl $0x80000001, %eax
	movl %eax, %cr0

	lgdt gdtr

	ljmp $8, $aptrampoline

.code64

aptrampoline:
	movw $0x10, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movq $0xFFFFFFFF80000080, %rax

	jmp *%rax

. = 0x800
