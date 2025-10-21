.set INTERRUPT, 0xE
.set TRAP, 0xF

.macro PUSHALL
	pushq %rax
	pushq %rbx
	pushq %rcx
	pushq %rdx
	pushq %rsi
	pushq %rdi
	pushq %rbp
	pushq %r8
	pushq %r9
	pushq %r10
	pushq %r11
	pushq %r12
	pushq %r13
	pushq %r14
	pushq %r15
.endm

.macro POPALL
	popq %r15
	popq %r14
	popq %r13
	popq %r12
	popq %r11
	popq %r10
	popq %r9
	popq %r8
	popq %rbp
	popq %rdi
	popq %rsi
	popq %rdx
	popq %rcx
	popq %rbx
	popq %rax
.endm

.macro ISRPIC1 n
isr\n:
	PUSHALL

	movq $\n, %rdi
	call isrcommon
	movb $0x20, %al
	outb %al, $0x20

	POPALL

	iretq
.endm

.macro ISRPIC2 n
isr\n:
	PUSHALL

	movq $\n, %rdi
	call isrcommon
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20

	POPALL

	iretq
.endm

.macro IDTENTRY n, type
	.word (isr\n - _start + 0xFFFFFFFF80000000) & 0xFFFF
	.word 8
	.byte 0
	.byte 0x80 | \type
	.word (isr\n - _start + 0xFFFFFFFF80000000) >> 16 & 0xFFFF
	.quad (isr\n - _start + 0xFFFFFFFF80000000) >> 32
.endm

.global _start
.global currlapicid
.global invlpg
.global outb
.global spinlock
.global spinunlock

.section .text

.code64

_start:
	movb $0x11, %al
	outb %al, $0x20
	outb %al, $0x80
	outb %al, $0xA0
	outb %al, $0x80

	movb $0x20, %al
	outb %al, $0x21
	outb %al, $0x80
	movb $0x28, %al
	outb %al, $0xA1
	outb %al, $0x80

	movb $4, %al
	outb %al, $0x21
	outb %al, $0x80
	movb $2, %al
	outb %al, $0xA1
	outb %al, $0x80

	movb $1, %al
	outb %al, $0x21
	outb %al, $0x80
	outb %al, $0xA1
	outb %al, $0x80

	movb $0, %al
	outb %al, $0x21
	outb %al, $0x80
	outb %al, $0xA1
	outb %al, $0x80

	lidt idtr
	sti

	call kernel

	jmp allcores

. = 0x80

allcores:
	movl $1, %eax
	xorq %rbx, %rbx
	cpuid
	shrl $24, %ebx
	movq $lapicids, %rsi

0:
	movb (%rsi), %al
	incq %rsi
	cmpb %al, %bl

	jne 0b

	movq $lapicids + 1, %rbx
	subq %rbx, %rsi
	shlq $12, %rsi
	movq $kbreak, %rsp
	movq (%rsp), %rsp
	subq %rsi, %rsp

	lidt idtr
	sti

	call core

	jmp hang

currlapicid:
	pushq %rbx

	movl $1, %eax
	cpuid
	shrl $24, %ebx
	movb %bl, %al

	popq %rbx

	ret

invlpg:
	invlpg (%rdi)

	ret

outb:
	movw %di, %dx
	movb %sil, %al
	outb %al, %dx

	ret

0:
	pause

spinlock:
	movq $1, %rax
	xchgq %rax, (%rdi)
	testq %rax, %rax

	jnz 0b

	ret

spinunlock:
	xorq %rax, %rax
	xchgq %rax, (%rdi)

	ret

isr0x00:
	xorq %rdi, %rdi
	call isrcommon

	jmp hang

isr0x01:
	movq $1, %rdi
	call isrcommon

	jmp hang

isr0x02:
	movq $2, %rdi
	call isrcommon

	jmp hang

isr0x03:
	movq $3, %rdi
	call isrcommon

	jmp hang

isr0x04:
	movq $4, %rdi
	call isrcommon

	jmp hang

isr0x05:
	movq $5, %rdi
	call isrcommon

	jmp hang

isr0x06:
	movq $6, %rdi
	call isrcommon

	jmp hang

isr0x07:
	movq $7, %rdi
	call isrcommon

	jmp hang

isr0x08:
	popq %rsi

	movq $8, %rdi
	call isrerrorcode

	jmp hang

isr0x09:
	movq $9, %rdi
	call isrcommon

	jmp hang

isr0x0A:
	popq %rsi

	movq $0xA, %rdi
	call isrerrorcode

	jmp hang

isr0x0B:
	popq %rsi

	movq $0xB, %rdi
	call isrerrorcode

	jmp hang

isr0x0C:
	popq %rsi

	movq $0xC, %rdi
	call isrerrorcode

	jmp hang

isr0x0D:
	popq %rsi

	movq $0xD, %rdi
	call isrerrorcode

	jmp hang

isr0x0E:
	popq %rdi

	movq %cr2, %rsi
	call isrpagefault

	jmp hang

isr0x0F:
	movq $0xF, %rdi
	call isrcommon

	jmp hang

isr0x10:
	movq $0x10, %rdi
	call isrcommon

	jmp hang

isr0x11:
	popq %rsi

	movq $0x11, %rdi
	call isrerrorcode

	jmp hang

isr0x12:
	movq $0x12, %rdi
	call isrcommon

	jmp hang

isr0x13:
	movq $0x13, %rdi
	call isrcommon

	jmp hang

isr0x14:
	movq $0x14, %rdi
	call isrcommon

	jmp hang

isr0x15:
	popq %rsi

	movq $0x15, %rdi
	call isrerrorcode

	jmp hang

isr0x16:
	movq $0x16, %rdi
	call isrcommon

	jmp hang

isr0x17:
	movq $0x17, %rdi
	call isrcommon

	jmp hang

isr0x18:
	movq $0x18, %rdi
	call isrcommon

	jmp hang

isr0x19:
	movq $0x19, %rdi
	call isrcommon

	jmp hang

isr0x1A:
	movq $0x1A, %rdi
	call isrcommon

	jmp hang

isr0x1B:
	movq $0x1B, %rdi
	call isrcommon

	jmp hang

isr0x1C:
	movq $0x1C, %rdi
	call isrcommon

	jmp hang

isr0x1D:
	popq %rsi

	movq $0x1D, %rdi
	call isrerrorcode

	jmp hang

isr0x1E:
	popq %rsi

	movq $0x1E, %rdi
	call isrerrorcode

	jmp hang

isr0x1F:
	movq $0x1F, %rdi
	call isrcommon

	jmp hang

isr0x20:
	PUSHALL

	call isrpit
	movb $0x20, %al
	outb %al, $0x20

	POPALL

	iretq

isr0x21:
	PUSHALL

	inb $0x60, %al
	movq $0x21, %rdi
	call isrcommon
	movb $0x20, %al
	outb %al, $0x20

	POPALL

	iretq

ISRPIC1 0x22
ISRPIC1 0x23
ISRPIC1 0x24
ISRPIC1 0x25
ISRPIC1 0x26

isr0x27:
	PUSHALL

	movb $0xB, %al
	outb %al, $0x20
	inb $0x20, %al
	testb $0x80, %al
	movq $0x27, %rdi

	jz 0f

	call isrcommon
	movb $0x20, %al
	outb %al, $0x20

	jmp 1f

0:
	call isrspurious

1:
	POPALL

	iretq

ISRPIC2 0x28
ISRPIC2 0x29
ISRPIC2 0x2A
ISRPIC2 0x2B
ISRPIC2 0x2C
ISRPIC2 0x2D
ISRPIC2 0x2E

isr0x2F:
	PUSHALL

	movb $0xB, %al
	outb %al, $0xA0
	inb $0xA0, %al
	testb $0x80, %al
	movq $0x2F, %rdi

	jz 0f

	call isrcommon
	movb $0x20, %al
	outb %al, $0xA0

	jmp 1f

0:
	call isrspurious
	movb $0x20, %al

1:
	outb %al, $0x20

	POPALL

	iretq

isr0x30:
	PUSHALL

	call isrlapictimer

	POPALL

	iretq

isr0x31:
	PUSHALL

	movq $0x31, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x32:
	PUSHALL

	movq $0x32, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x33:
	PUSHALL

	movq $0x33, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x34:
	PUSHALL

	movq $0x34, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x35:
	PUSHALL

	movq $0x35, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x36:
	PUSHALL

	movq $0x36, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x37:
	PUSHALL

	movq $0x37, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x38:
	PUSHALL

	movq $0x38, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x39:
	PUSHALL

	movq $0x39, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x3A:
	PUSHALL

	movq $0x3A, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x3B:
	PUSHALL

	movq $0x3B, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x3C:
	PUSHALL

	movq $0x3C, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x3D:
	PUSHALL

	movq $0x3D, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x3E:
	PUSHALL

	movq $0x3E, %rdi
	call isrlapicdefault

	POPALL

	iretq

isr0x3F:
	PUSHALL

	movq $0x3F, %rdi
	call isrlapicspurious

	POPALL

	iretq

.section .rodata

.align 16

idt:
	IDTENTRY 0x00, TRAP
	IDTENTRY 0x01, TRAP
	IDTENTRY 0x02, INTERRUPT
	IDTENTRY 0x03, TRAP
	IDTENTRY 0x04, TRAP
	IDTENTRY 0x05, TRAP
	IDTENTRY 0x06, TRAP
	IDTENTRY 0x07, TRAP
	IDTENTRY 0x08, TRAP
	IDTENTRY 0x09, TRAP
	IDTENTRY 0x0A, TRAP
	IDTENTRY 0x0B, TRAP
	IDTENTRY 0x0C, TRAP
	IDTENTRY 0x0D, TRAP
	IDTENTRY 0x0E, TRAP
	IDTENTRY 0x0F, TRAP
	IDTENTRY 0x10, TRAP
	IDTENTRY 0x11, TRAP
	IDTENTRY 0x12, TRAP
	IDTENTRY 0x13, TRAP
	IDTENTRY 0x14, TRAP
	IDTENTRY 0x15, TRAP
	IDTENTRY 0x16, TRAP
	IDTENTRY 0x17, TRAP
	IDTENTRY 0x18, TRAP
	IDTENTRY 0x19, TRAP
	IDTENTRY 0x1A, TRAP
	IDTENTRY 0x1B, TRAP
	IDTENTRY 0x1C, TRAP
	IDTENTRY 0x1D, TRAP
	IDTENTRY 0x1E, TRAP
	IDTENTRY 0x1F, TRAP
	IDTENTRY 0x20, INTERRUPT
	IDTENTRY 0x21, INTERRUPT
	IDTENTRY 0x22, INTERRUPT
	IDTENTRY 0x23, INTERRUPT
	IDTENTRY 0x24, INTERRUPT
	IDTENTRY 0x25, INTERRUPT
	IDTENTRY 0x26, INTERRUPT
	IDTENTRY 0x27, INTERRUPT
	IDTENTRY 0x28, INTERRUPT
	IDTENTRY 0x29, INTERRUPT
	IDTENTRY 0x2A, INTERRUPT
	IDTENTRY 0x2B, INTERRUPT
	IDTENTRY 0x2C, INTERRUPT
	IDTENTRY 0x2D, INTERRUPT
	IDTENTRY 0x2E, INTERRUPT
	IDTENTRY 0x2F, INTERRUPT
	IDTENTRY 0x30, INTERRUPT
	IDTENTRY 0x31, INTERRUPT
	IDTENTRY 0x32, INTERRUPT
	IDTENTRY 0x33, INTERRUPT
	IDTENTRY 0x34, INTERRUPT
	IDTENTRY 0x35, INTERRUPT
	IDTENTRY 0x36, INTERRUPT
	IDTENTRY 0x37, INTERRUPT
	IDTENTRY 0x38, INTERRUPT
	IDTENTRY 0x39, INTERRUPT
	IDTENTRY 0x3A, INTERRUPT
	IDTENTRY 0x3B, INTERRUPT
	IDTENTRY 0x3C, INTERRUPT
	IDTENTRY 0x3D, INTERRUPT
	IDTENTRY 0x3E, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT

idtr:
	.word idtr - idt - 1
	.quad idt
