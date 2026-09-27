#include <arch/x86/paging.h>

#include "../dap.S"

.set PAGING_STRUCTURE_BASE, 0x70000

.set PAE, (1 << 5) # Physical Address Extension.

.set EFER, 0xC0000080 # Extended Feature Enable Register.
.set LME, (1 << 8) # Long Mode Enable.

.set PE, 1 # Protected Mode Enable.
.set WP, (1 << 16) # Write Protect.
.set PG, (1 << 31) # Paging.

.global _start

.code16

_start:

# Load kernel.

	movw $msg_load, %si
	callw print

	movb $0x42, %ah
	movw $dap, %si
	int $0x13

	jc hang

	movw $msg_ok, %si
	callw print

# Set up paging.

	pushw %ds
	pushw %es

	# Set segments for working with paging.

	movw $PAGING_STRUCTURE_BASE >> 4, %ax
	movw %ax, %ds
	movw %ax, %es

	# Clear page tables.

	xorl %eax, %eax
	movw $PAGE_SIZE * 9 / 4, %cx
	movw $0x7000, %di
	rep stosl

	popw %es

	# Identity-map the first 1MiB.

	movw $0xF000, %di
	movl $(PAGING_STRUCTURE_BASE + 0xE000) | PAGE_PRESENT_RW, (%di)

	movw $0xE000, %di
	movl $(PAGING_STRUCTURE_BASE + 0xD000) | PAGE_PRESENT_RW, (%di)

	movw $0xD000, %di
	movl $(PAGING_STRUCTURE_BASE + 0xC000) | PAGE_PRESENT_RW, (%di)

	movl $0 | PAGE_PRESENT_RW, %eax
	movw $0x100, %cx
	movw $0xC000, %di
	callw map

	# Set up recursive paging.

	movw $0xF800, %di
	movl $(PAGING_STRUCTURE_BASE + 0xF000) | PAGE_PRESENT_RW, (%di)

	# Map PML4 through PML2 for the frame stack.

	movw $0xFFF8, %di
	movl $(PAGING_STRUCTURE_BASE + 0xB000) | PAGE_PRESENT_RW, (%di)

	movw $0xBFE8, %di
	movl $(PAGING_STRUCTURE_BASE + 0xA000) | PAGE_PRESENT_RW, (%di)

	movw $0xAFF8, %di
	movl $(PAGING_STRUCTURE_BASE + 0x9000) | PAGE_PRESENT_RW, (%di)

	# Map higher-half kernel.

	movw $0xBFF0, %di
	movl $(PAGING_STRUCTURE_BASE + 0x8000) | PAGE_PRESENT_RW, (%di)

	movw $0x8000, %di
	movl $(PAGING_STRUCTURE_BASE + 0x7000) | PAGE_PRESENT_RW, (%di)

	movl $0x10000 | PAGE_PRESENT_RW, %eax
	movw $8, %cx
	movw $0x7000, %di
	callw map

	popw %ds

# Enter long mode.

	movl $PAE, %eax
	movl %eax, %cr4

	movl $PAGING_STRUCTURE_BASE + 0xF000, %eax
	movl %eax, %cr3

	movl $EFER, %ecx
	rdmsr
	orl $LME, %eax
	wrmsr

	movl $PE | WP | PG, %eax
	movl %eax, %cr0

	cli
	lgdtl gdtr

	ljmp $8, $bsp_trampoline

#include "../print.S"
#include "../hang.S"

# In: eax - starting page frame;
#     cx - number of page frames;
#     di - page table.

map:
	pushl %eax
	pushw %cx
	pushw %di

0:
	movl %eax, (%di)
	addl $PAGE_SIZE, %eax
	addw $8, %di

	loop 0b

	popw %di
	popw %cx
	popl %eax

	retw

.align 0x10

dap:
	DISK_ADDR_PACKET 3, 0x10000, 64

.align 0x40

gdt:
	.skip 2

gdtr:
	.word 8 * 3 - 1
	.long gdt

	.quad 0x00209A0000000000
	.quad 0x0000920000000000

msg_load:
	.asciz "Loader: Loading kernel..."

msg_ok:
	.asciz " OK\r\n"

. = 0x200

# AP start. Enter long mode.

	cli
	cld

	movl $PAE, %eax
	movl %eax, %cr4

	movl $PAGING_STRUCTURE_BASE + 0xF000, %eax
	movl %eax, %cr3

	movl $EFER, %ecx
	rdmsr
	orl $LME, %eax
	wrmsr

	movl $PE | WP | PG, %eax
	movl %eax, %cr0

	lgdtl gdtr

	ljmp $8, $ap_trampoline

.code64

bsp_trampoline:
	movw $16, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movl $0x7C00, %esp
	movq $0xFFFFFFFF80000000, %rax

	jmp *%rax

ap_trampoline:
	movw $16, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movq $0xFFFFFFFF80000000 + 8, %rax

	jmp *%rax

. = 0x400
