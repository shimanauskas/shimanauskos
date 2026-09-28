#include <arch/x86/paging.h>

#include "../dap.S"

.set KERNEL_PADDR, 0x10000
.set PAGING_BASE, 0x20000

.set PML4, 0

.set BOTTOM_PML3, PAGE_SIZE
.set BOTTOM_PML2, (PAGE_SIZE * 2)
.set BOTTOM_PML1, (PAGE_SIZE * 3)

.set TOP_PML3, (PAGE_SIZE * 4)

.set KERNEL_PML2, (PAGE_SIZE * 5)
.set KERNEL_PML1, (PAGE_SIZE * 6)

.set FRAME_STACK_PML2, (PAGE_SIZE * 7)
.set FRAME_STACK_PML1, (PAGE_SIZE * 8)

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

	movw $PAGING_BASE >> 4, %ax
	movw %ax, %ds
	movw %ax, %es

	# Clear page tables.

	xorl %eax, %eax
	movw $PAGE_SIZE * 9 / 4, %cx
	xorw %di, %di
	rep stosl

	popw %es

	# Identity-map the first 1MiB.

	movw $PML4, %di
	movl $PAGING_BASE + BOTTOM_PML3 | PAGE_PRESENT_RW, (%di)

	movw $BOTTOM_PML3, %di
	movl $PAGING_BASE + BOTTOM_PML2 | PAGE_PRESENT_RW, (%di)

	movw $BOTTOM_PML2, %di
	movl $PAGING_BASE + BOTTOM_PML1 | PAGE_PRESENT_RW, (%di)

	movl $0 | PAGE_PRESENT_RW, %eax
	movw $0x100000 / PAGE_SIZE, %cx
	movw $BOTTOM_PML1, %di
	callw map

	# Set up recursive paging.

	movw $PML4 + 256 * 8, %di
	movl $PAGING_BASE + PML4 | PAGE_PRESENT_RW, (%di)

	# Map higher-half kernel.

	movw $PML4 + 511 * 8, %di
	movl $PAGING_BASE + TOP_PML3 | PAGE_PRESENT_RW, (%di)

	movw $TOP_PML3 + 510 * 8, %di
	movl $PAGING_BASE + KERNEL_PML2 | PAGE_PRESENT_RW, (%di)

	movw $KERNEL_PML2, %di
	movl $PAGING_BASE + KERNEL_PML1 | PAGE_PRESENT_RW, (%di)

	movl $KERNEL_PADDR | PAGE_PRESENT_RW, %eax
	movw $0x8000 / PAGE_SIZE, %cx
	movw $KERNEL_PML1, %di
	callw map

	# Map paging structures for the frame stack.

	movw $TOP_PML3 + 509 * 8, %di
	movl $PAGING_BASE + FRAME_STACK_PML2 | PAGE_PRESENT_RW, (%di)

	movw $FRAME_STACK_PML2 + 511 * 8, %di
	movl $PAGING_BASE + FRAME_STACK_PML1 | PAGE_PRESENT_RW, (%di)

	popw %ds

# Enter long mode.

	movl $PAE, %eax
	movl %eax, %cr4

	movl $PAGING_BASE + PML4, %eax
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
	DISK_ADDR_PACKET 3, KERNEL_PADDR, 64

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

	movl $PAGING_BASE + PML4, %eax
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
