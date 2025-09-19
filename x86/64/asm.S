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

.macro ISREXCNOERRORCODE n
isr\n:
	movq $intnoerrorcode, %rdi
	movq $\n, %rsi
	call kprintf
	jmp hang
.endm

.macro ISREXCERRORCODE n
isr\n:
	movq $interrorcode, %rdi
	movq $\n, %rsi
	popq %rdx
	call kprintf
	jmp hang
.endm

.macro ISRIRQPRIMARY n
isr\n:
	PUSHALL
	movq $intnoerrorcode, %rdi
	movq $\n, %rsi
	call kprintf
	movb $0x20, %al
	outb %al, $0x20
	POPALL
	iretq
.endm

.macro ISRIRQSECONDARY n
isr\n:
	PUSHALL
	movq $intnoerrorcode, %rdi
	movq $\n, %rsi
	call kprintf
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20
	POPALL
	iretq
.endm

.macro IDTENTRY isr, type
	.word (\isr - _start + 0xFFFFFFFF80000000) & 0xFFFF
	.word 8
	.byte 0
	.byte 0x80 | \type
	.word ((\isr - _start + 0xFFFFFFFF80000000) >> 0x10) & 0xFFFF
	.quad (\isr - _start + 0xFFFFFFFF80000000) >> 0x20
.endm

.global _start
.global hang
.global currlapicid
.global halt
.global pause
.global invlpg
.global outb
.global spinlock
.global spinunlock
.global trampoline
.global trampolineend

.code64

_start:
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

	lidt idtr
	sti

	call kernel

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

hang:
	hlt
	jmp hang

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

pause:
	pause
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
	xchgq %rax, lock
	testq %rax, %rax
	jnz 0b
	ret

spinunlock:
	xorq %rax, %rax
	xchgq %rax, lock
	ret

.align 0x40

.code16

trampoline:
	cli
	cld

	movl $0xA0, %eax
	movl %eax, %cr4

	movl $0x7F000, %eax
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

	movq $allcores, %rax
	jmp *%rax

.align 0x20

gdt:
	.quad 0
	.quad 0x00AF98000000FFFF
	.quad 0x00CF92000000FFFF

gdtr:
	.word (gdtr - gdt) - 1
	.quad 0x8060

trampolineend:

ISREXCNOERRORCODE 0x00
ISREXCNOERRORCODE 0x01
ISREXCNOERRORCODE 0x02
ISREXCNOERRORCODE 0x03
ISREXCNOERRORCODE 0x04
ISREXCNOERRORCODE 0x05
ISREXCNOERRORCODE 0x06
ISREXCNOERRORCODE 0x07
ISREXCERRORCODE   0x08
ISREXCNOERRORCODE 0x09
ISREXCERRORCODE   0x0A
ISREXCERRORCODE   0x0B
ISREXCERRORCODE   0x0C
ISREXCERRORCODE   0x0D
ISREXCERRORCODE   0x0E
ISREXCNOERRORCODE 0x0F
ISREXCNOERRORCODE 0x10
ISREXCERRORCODE   0x11
ISREXCNOERRORCODE 0x12
ISREXCNOERRORCODE 0x13
ISREXCNOERRORCODE 0x14
ISREXCERRORCODE   0x15
ISREXCNOERRORCODE 0x16
ISREXCNOERRORCODE 0x17
ISREXCNOERRORCODE 0x18
ISREXCNOERRORCODE 0x19
ISREXCNOERRORCODE 0x1A
ISREXCNOERRORCODE 0x1B
ISREXCNOERRORCODE 0x1C
ISREXCERRORCODE   0x1D
ISREXCERRORCODE   0x1E
ISREXCNOERRORCODE 0x1F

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
ISRIRQSECONDARY 0x2E
ISRIRQSECONDARY 0x2F

isr0x30:
	PUSHALL
	call irqlapictimer
	POPALL
	iretq

isr0x31:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x32:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x33:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x34:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x35:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x36:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x37:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x38:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x39:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x3A:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x3B:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x3C:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x3D:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x3E:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

isr0x3F:
	PUSHALL
	call irqlapicdefault
	POPALL
	iretq

.data

.align 8

idt:
	IDTENTRY isr0x00, TRAP
	IDTENTRY isr0x01, TRAP
	IDTENTRY isr0x02, INTERRUPT
	IDTENTRY isr0x03, TRAP
	IDTENTRY isr0x04, TRAP
	IDTENTRY isr0x05, TRAP
	IDTENTRY isr0x06, TRAP
	IDTENTRY isr0x07, TRAP
	IDTENTRY isr0x08, TRAP
	IDTENTRY isr0x09, TRAP
	IDTENTRY isr0x0A, TRAP
	IDTENTRY isr0x0B, TRAP
	IDTENTRY isr0x0C, TRAP
	IDTENTRY isr0x0D, TRAP
	IDTENTRY isr0x0E, TRAP
	IDTENTRY isr0x0F, TRAP
	IDTENTRY isr0x10, TRAP
	IDTENTRY isr0x11, TRAP
	IDTENTRY isr0x12, TRAP
	IDTENTRY isr0x13, TRAP
	IDTENTRY isr0x14, TRAP
	IDTENTRY isr0x15, TRAP
	IDTENTRY isr0x16, TRAP
	IDTENTRY isr0x17, TRAP
	IDTENTRY isr0x18, TRAP
	IDTENTRY isr0x19, TRAP
	IDTENTRY isr0x1A, TRAP
	IDTENTRY isr0x1B, TRAP
	IDTENTRY isr0x1C, TRAP
	IDTENTRY isr0x1D, TRAP
	IDTENTRY isr0x1E, TRAP
	IDTENTRY isr0x1F, TRAP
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
	IDTENTRY isr0x31, INTERRUPT
	IDTENTRY isr0x32, INTERRUPT
	IDTENTRY isr0x33, INTERRUPT
	IDTENTRY isr0x34, INTERRUPT
	IDTENTRY isr0x35, INTERRUPT
	IDTENTRY isr0x36, INTERRUPT
	IDTENTRY isr0x37, INTERRUPT
	IDTENTRY isr0x38, INTERRUPT
	IDTENTRY isr0x39, INTERRUPT
	IDTENTRY isr0x3A, INTERRUPT
	IDTENTRY isr0x3B, INTERRUPT
	IDTENTRY isr0x3C, INTERRUPT
	IDTENTRY isr0x3D, INTERRUPT
	IDTENTRY isr0x3E, INTERRUPT
	IDTENTRY isr0x3F, INTERRUPT

idtr:
	.word (idtr - idt) - 1
	.quad idt

intnoerrorcode:
	.asciz "Interrupt: %X\n"

interrorcode:
	.asciz "Interrupt: %X; error code: %X\n"

.bss

.align 8

lock:
	.skip 8
