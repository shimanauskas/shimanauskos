#include <arch/x86/paging.h>

#include "../dap.inc"

.set LONG_MODE, 1 < 29

.set PAGING_BASE, 0x20000

.set PML4, 0

.set BOTTOM_PML3, PAGE_SIZE
.set BOTTOM_PML2, PAGE_SIZE * 2
.set BOTTOM_PML1, PAGE_SIZE * 3

.set TOP_PML3, PAGE_SIZE * 4

.set FRAME_STACK_PML2, PAGE_SIZE * 5
.set FRAME_STACK_PML1, PAGE_SIZE * 6

.set KERNEL_PML2, PAGE_SIZE * 7
.set KERNEL_PML1, PAGE_SIZE * 8

.set ELF_PADDR, 0x30000
.set KERNEL_PADDR, 0x10000

.set SIG_ELF_, 0x464C457F

.set ELF_64_BIT, 2
.set ELF_LITTLE_ENDIAN, 1

.set ELF_EXECUTABLE, 2

.set SECTION_ALLOC, 1 << 1
.set SECTION_RW, 1

.set MSR, 1 << 5 # Model-Specific Registers.
.set PAT_MSR, 1 << 16

.set PAT, 0x277 # Page Attribute Table.

.set SIG_VESA, 0x41534556

.set LINEAR_FB_SUPPORTED, 1 << 7

.set PAE, 1 << 5 # Physical Address Extension.

.set EFER, 0xC0000080 # Extended Feature Enable Register.
.set LME, 1 << 8 # Long Mode Enable.

.set PE, 1 # Protected Mode Enable.
.set WP, 1 << 16 # Write Protect.
.set PG, 1 << 31 # Paging.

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

# Check long mode support.

	movl $0x80000001, %eax
	cpuid
	testl $LONG_MODE, %edx
	movw $msg_long_mode, %si

	jz panic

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

	# Map paging structures for the frame stack.

	movw $PML4 + 511 * 8, %di
	movl $PAGING_BASE + TOP_PML3 | PAGE_PRESENT_RW, (%di)

	movw $TOP_PML3 + 509 * 8, %di
	movl $PAGING_BASE + FRAME_STACK_PML2 | PAGE_PRESENT_RW, (%di)

	movw $FRAME_STACK_PML2 + 511 * 8, %di
	movl $PAGING_BASE + FRAME_STACK_PML1 | PAGE_PRESENT_RW, (%di)

	# Map paging structures for the higher-half kernel.

	movw $TOP_PML3 + 510 * 8, %di
	movl $PAGING_BASE + KERNEL_PML2 | PAGE_PRESENT_RW, (%di)

	movw $KERNEL_PML2, %di
	movl $PAGING_BASE + KERNEL_PML1 | PAGE_PRESENT_RW, (%di)

	# Parse ELF.

	movw $ELF_PADDR >> 4, %ax
	movw %ax, %ds
	movw $KERNEL_PADDR >> 4, %ax
	movw %ax, %es

	# Validate ELF.

	cmpl $SIG_ELF_, 0

	jne 0f

	cmpw $ELF_64_BIT | ELF_LITTLE_ENDIAN << 8, 4

	jne 0f

	cmpw $ELF_EXECUTABLE, 16

	je 1f

0:
	popw %es
	popw %ds

	movw $msg_elf, %si

	jmp panic

1:

	# Relocate ELF segments.

	movw 54, %dx # Program header entry size.
	movw 56, %cx # Number of entries in the program header.
	movw 32, %si # Program header offset.
	xorb %al, %al

	jcxz 3f

2:
	pushw %cx
	pushw %si

	movw 16(%si), %di # Virtual address of the segment.
	movw 32(%si), %cx # Size of the segment in the file.

	pushw %di
	pushw %cx

	movw 8(%si), %si # Segment offset in the file.
	rep movsb # Relocate segment.

	popw %cx
	popw %di
	popw %si

	addw %cx, %di
	movw 40(%si), %cx # Size of the segment in the memory.
	subw 32(%si), %cx
	rep stosb # Clear uninitialized memory.

	popw %cx

	addw %dx, %si

	loop 2b

3:

	# Map ELF sections.

	movw 58, %ax # Section header entry size.
	movw 60, %cx # Number of section header entries.
	movw 40, %si # Section header address.

	jcxz 7f

4:
	pushw %ax
	pushw %cx
	pushw %ds

	testb $SECTION_ALLOC, 8(%si)

	jz 6f

	movw 16(%si), %di # Section virtual address.
	movw %di, %cx
	andw $PAGE_MASK, %cx
	andw $~PAGE_MASK, %di
	movzx %di, %eax
	shrw $9, %di
	addl $KERNEL_PADDR | PAGE_PRESENT, %eax
	testb $SECTION_RW, 8(%si)

	jz 5f

	orw $PAGE_RW, %ax

5:
	addw $KERNEL_PML1, %di
	addw 32(%si), %cx # Section size.
	addw $PAGE_SIZE - 1, %cx
	shrw $12, %cx
	movw $PAGING_BASE >> 4, %dx
	movw %dx, %ds

	callw map

6:
	popw %ds
	popw %cx
	popw %ax

	addw %ax, %si

	loop 4b

7:
	popw %es
	popw %ds

# Check MSR support.

	movl $1, %eax
	cpuid
	testb $MSR, %dl
	movw $msg_msr, %si

	jz panic

# Set up write-combining caching.

	movl $1, %eax
	cpuid
	testl $PAT_MSR, %edx
	movw $msg_pat, %si

	jz panic

	movl $PAT, %ecx
	rdmsr
	orl $0x1000000, %edx
	wrmsr

# Set video mode.

	movw $0x4F00, %ax
	movw $0x1000, %di
	int $0x10

	cmpw $0x004F, %ax

	jne 2f

	cmpl $SIG_VESA, (%di)

	jne 2f

	movw 14(%di), %si
	movw 16(%di), %gs

0:
	movw %gs:(%si), %cx
	cmpw $0xFFFF, %cx

	je 2f

	movw $0x1200, %di
	movw $0x4F01, %ax
	int $0x10

	cmpw $0x004F, %ax

	jne 2f

	testb $LINEAR_FB_SUPPORTED, (%di)

	jz 1f

	cmpw $640, 18(%di) # Width.

	jne 1f

	cmpw $480, 20(%di) # Height.

	jne 1f

	cmpb $32, 25(%di) # Bits per pixel.

	je 3f

	cmpb $24, 25(%di) # Bits per pixel.

	je 3f

1:
	addw $2, %si

	jmp 0b

2:
	movw $msg_video_mode, %si

	jmp panic

3:
	movw $0x4F02, %ax
	movw %cx, %bx
	orw $0x4000, %bx
	int $0x10

	cmpw $0x004F, %ax

	jne 2b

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

#include "../print.inc"
#include "../panic.inc"

# In: eax - starting page frame;
#     cx - number of page frames;
#     di - page table.

map:
	pushl %eax
	pushw %cx
	pushw %di

	jcxz 1f

0:
	movl %eax, (%di)
	addl $PAGE_SIZE, %eax
	addw $8, %di

	loop 0b

1:
	popw %di
	popw %cx
	popl %eax

	retw

.align 4

dap:
	DISK_ADDR_PACKET 11, ELF_PADDR, 64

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

msg_long_mode:
	.asciz "Loader: Long mode not supported\r\n"

msg_elf:
	.asciz "Loader: Kernel format not valid\r\n"

msg_msr:
	.asciz "Loader: MSRs not supported\r\n"

msg_pat:
	.asciz "Loader: PAT not supported\r\n"

msg_video_mode:
	.asciz "Loader: Can not set video mode\r\n"

. = 0x1200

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
	movq $0xFFFFFFFF80000000 + 2, %rax

	jmp *%rax

. = 0x1400
