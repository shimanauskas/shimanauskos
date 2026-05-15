#include <paging.h>

.set PAE, (1 << 5) # Physical Address Extension.

.set EFER, 0xC0000080
.set LME, (1 << 8) # Long Mode Enable.

.set PE, 1 # Protected Mode Enable.
.set PG, (1 << 31) # Paging.

.global _start

.code16

_start:

# Load kernel.

	movb $0x42, %ah
	movw $dap, %si
	int $0x13
	movw $msg, %si

	jc panic

# Set segments for working with paging.

	movw $0x7000, %ax
	movw %ax, %ds
	movw %ax, %es

# Clear page tables.

	xorb %al, %al
	movw $PAGE * 10, %cx
	movw $0x6000, %di
	rep stosb

# Identity map the first 1MiB.

	movw $0xF000, %di
	movl $0x7E000 | PRESENT | RW, (%di)

	movw $0xE000, %di
	movl $0x7D000 | PRESENT | RW, (%di)

	movw $0xD000, %di
	movl $0x7C000 | PRESENT | RW, (%di)

	movl $0 | PRESENT | RW | PWT | PCD, %eax
	movw $0x100, %cx
	movw $0xC000, %di
	call map

# Set up recursive paging.

	movw $0xF800, %di
	movl $0x7F000 | PRESENT | RW, (%di)

# Map the first page for page frame stack.

	movw $0xFFF8, %di
	movl $0x7B000 | PRESENT | RW, (%di)

	movw $0xBFE8, %di
	movl $0x7A000 | PRESENT | RW, (%di)

	movw $0xAFF8, %di
	movl $0x79000 | PRESENT | RW, (%di)

	movw $0x9FF8, %di
	movl $0x78000 | PRESENT | RW, (%di)

# Map higher half kernel.

	movw $0xBFF0, %di
	movl $0x77000 | PRESENT | RW, (%di)

	movw $0x7000, %di
	movl $0x76000 | PRESENT | RW, (%di)

	movl $0x10000 | PRESENT | RW, %eax
	movw $8, %cx
	movw $0x6000, %di
	call map

# Enter long mode.

	xorw %ax, %ax
	movw %ax, %ds

	movl $PAE, %eax
	movl %eax, %cr4

	movl $0x7F000, %eax
	movl %eax, %cr3

	movl $EFER, %ecx
	rdmsr
	orl $LME, %eax
	wrmsr

	movl $PE | PG, %eax
	movl %eax, %cr0

	cli
	lgdt gdtr

	ljmp $8, $trampoline

hang:
	hlt

	jmp hang

panic:
	cld
	lodsb
	orb %al, %al

	jz hang

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp panic

map:
	movl %eax, (%di)
	addl $PAGE, %eax
	addw $8, %di

	loop map

	ret

.code64

trampoline:
	movw $16, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movq $0x7C00, %rsp
	movq $0xFFFFFFFF80000000, %rax

	jmp *%rax

.align 16

dap:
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

msg:
	.asciz "Loader: Can not load kernel"

. = 0x200

.code16

	cli
	cld

	movl $PAE, %eax
	movl %eax, %cr4

	movl $0x7F000, %eax
	movl %eax, %cr3

	movl $EFER, %ecx
	rdmsr
	orl $LME, %eax
	wrmsr

	movl $PE | PG, %eax
	movl %eax, %cr0

	lgdt gdtr

	ljmp $8, $aptrampoline

.code64

aptrampoline:
	movw $16, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movq $0xFFFFFFFF80000008, %rax

	jmp *%rax

. = 0x600
