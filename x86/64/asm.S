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

.macro ISRIRQPRIMARY n
isr\n:
	PUSHALL
	movq $\n, %rdi
	call irqdefault
	movb $0x20, %al
	outb %al, $0x20
	POPALL
	iretq
.endm

.macro ISRIRQSECONDARY n
isr\n:
	PUSHALL
	movq $\n, %rdi
	call irqdefault
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20
	POPALL
	iretq
.endm

.macro IDTENTRY isr, type
	.word (\isr - _start + 0xFFFF800000000000) & 0xFFFF
	.word 8
	.byte 0
	.byte 0x80 | \type
	.word ((\isr - _start + 0xFFFF800000000000) >> 0x10) & 0xFFFF
	.quad (\isr - _start + 0xFFFF800000000000) >> 0x20
.endm

.global _start
.global hang
.global currlapicid
.global halt
.global invlpg
.global outb
.global spinlock
.global spinunlock
.global trampoline
.global trampolineend

.code64

_start:
	jmp continue

.align 8

0:
	movl $1, %eax
	xorq %rbx, %rbx
	cpuid
	shrl $24, %ebx
	movabs $lapicids, %rsi

1:
	movb (%rsi), %al
	incq %rsi
	cmpb %al, %bl
	jne 1b

	movabs $lapicids + 1, %rbx
	subq %rbx, %rsi
	shlq $12, %rsi
	movabs $kbreak, %rsp
	movq (%rsp), %rsp
	subq %rsi, %rsp

	leaq idtr(%rip), %rax
	lidt (%rax)
	sti

	leaq core(%rip), %rax
	call *%rax

hang:
	hlt
	jmp hang

continue:
	movb $0x11, %al
	outb %al, $0x20
	outb %al, $0xA0

	movb $0x20, %al
	outb %al, $0x21
	movb $0x28, %al
	outb %al, $0xA1

	movb $4, %al
	outb %al, $0x21
	movb $2, %al
	outb %al, $0xA1

	movb $1, %al
	outb %al, $0x21
	outb %al, $0xA1

	movb $0, %al
	outb %al, $0x21
	outb %al, $0xA1

	leaq idtr(%rip), %rax
	lidt (%rax)
	sti

	leaq kernel(%rip), %rax
	call *%rax

	jmp 0b

currlapicid:
	pushq %rbx
	movl $1, %eax
	cpuid
	shrl $24, %ebx
	movb %bl, %al
	popq %rbx
	ret

halt:
	hlt
	ret

invlpg:
	invlpg (%rdi)
	ret

outb:
	movw %di, %dx
	movb %sil, %al
	outb %al, %dx
	ret

spinlock:
	movq $1, %rax
	xchgq %rax, lock(%rip)
	testq %rax, %rax
	jnz spinlock
	ret

spinunlock:
	xorq %rax, %rax
	xchgq %rax, lock(%rip)
	ret

.align 0x40

.code16

trampoline:
	cli
	cld

	movl $0xA0, %eax
	movl %eax, %cr4

	movl $0x9000, %eax
	movl %eax, %cr3

	movl $0xC0000080, %ecx
	rdmsr
	orl $0x100, %eax
	wrmsr

	movl $0x80010001, %eax
	movl %eax, %cr0

	lgdt 0x8078

	ljmp $8, $0x8040

.align 0x40

.code64

	movw $0x10, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss

	movabs $0xFFFF800000000008, %rax
	jmp *%rax

.align 0x20

	.quad 0
	.quad 0x00AF98000000FFFF
	.quad 0x00CF92000000FFFF

	.word 0x17
	.quad 0x8060

trampolineend:

isr0x00:
	call excdiverr
	jmp hang

isr0x01:
	call excdefault
	jmp hang

isr0x08:
	addq $8, %rsp
	call excdefault
	jmp hang

isr0x0E:
	popq %rdi
	call excpagefault
	jmp hang

isr0x20:
	PUSHALL
	call irqpit
	movb $0x20, %al
	outb %al, $0x20
	POPALL
	iretq

isr0x21:
	PUSHALL
	inb $0x60, %al
	movb $0x20, %al
	outb %al, $0x20
	POPALL
	iretq

ISRIRQPRIMARY 0x22
ISRIRQPRIMARY 0x23
ISRIRQPRIMARY 0x24
ISRIRQPRIMARY 0x25
ISRIRQPRIMARY 0x26
ISRIRQPRIMARY 0x27
ISRIRQSECONDARY 0x28
ISRIRQSECONDARY 0x29
ISRIRQSECONDARY 0x2A
ISRIRQSECONDARY 0x2B
ISRIRQSECONDARY 0x2C
ISRIRQSECONDARY 0x2D

isr0x2E:
	PUSHALL
	call irqataprimary
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20
	POPALL
	iretq

isr0x2F:
	PUSHALL
	call irqatasecondary
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20
	POPALL
	iretq

isr0x30:
	PUSHALL
	call irqlapictimer
	POPALL
	iretq

.align 8

idt:
	IDTENTRY isr0x00, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, INTERRUPT
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x0E, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x20, INTERRUPT
	IDTENTRY isr0x21, INTERRUPT
	IDTENTRY isr0x22, INTERRUPT
	IDTENTRY isr0x23, INTERRUPT
	IDTENTRY isr0x24, INTERRUPT
	IDTENTRY isr0x25, INTERRUPT
	IDTENTRY isr0x26, INTERRUPT
	IDTENTRY isr0x27, INTERRUPT
	IDTENTRY isr0x28, INTERRUPT
	IDTENTRY isr0x29, INTERRUPT
	IDTENTRY isr0x2A, INTERRUPT
	IDTENTRY isr0x2B, INTERRUPT
	IDTENTRY isr0x2C, INTERRUPT
	IDTENTRY isr0x2D, INTERRUPT
	IDTENTRY isr0x2E, INTERRUPT
	IDTENTRY isr0x2F, INTERRUPT
	IDTENTRY isr0x30, INTERRUPT

idtr:
	.word 0x30F
	.quad idt

lock:
	.quad 0
