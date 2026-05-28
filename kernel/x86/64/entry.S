#include <layout.h>
#include <ps2.h>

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

	movl $\n, %edi
	call isrcommon
	movb $0x20, %al
	outb %al, $0x20

	POPALL

	iretq
.endm

.macro ISRPIC2 n
isr\n:
	PUSHALL

	movl $\n, %edi
	call isrcommon
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20

	POPALL

	iretq
.endm

.macro IDTENTRY n, type
	.word (isr\n - _start + KERNELVADDR) & 0xFFFF
	.word 8
	.byte 0
	.byte 0x80 | \type
	.word (isr\n - _start + KERNELVADDR) >> 16 & 0xFFFF
	.quad (isr\n - _start + KERNELVADDR) >> 32
.endm

.global _start

.section .text

.code64

_start:
	jmp start

. = APENTRYOFFSET

	jmp allcores

start:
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

	cli

allcores:
	movq apstack, %rsp

	lidt idtr

	call core

	jmp hang

isr0x00:
	xorl %edi, %edi
	call isrcommon

	jmp hang

isr0x01:
	movl $1, %edi
	call isrcommon

	jmp hang

isr0x02:
	movl $2, %edi
	call isrcommon

	jmp hang

isr0x03:
	movl $3, %edi
	call isrcommon

	jmp hang

isr0x04:
	movl $4, %edi
	call isrcommon

	jmp hang

isr0x05:
	movl $5, %edi
	call isrcommon

	jmp hang

isr0x06:
	movl $6, %edi
	call isrcommon

	jmp hang

isr0x07:
	movl $7, %edi
	call isrcommon

	jmp hang

isr0x08:
	popq %rsi

	movl $8, %edi
	call isrerrorcode

	jmp hang

isr0x09:
	movl $9, %edi
	call isrcommon

	jmp hang

isr0x0A:
	popq %rsi

	movl $0xA, %edi
	call isrerrorcode

	jmp hang

isr0x0B:
	popq %rsi

	movl $0xB, %edi
	call isrerrorcode

	jmp hang

isr0x0C:
	popq %rsi

	movl $0xC, %edi
	call isrerrorcode

	jmp hang

isr0x0D:
	popq %rsi

	movl $0xD, %edi
	call isrerrorcode

	jmp hang

isr0x0E:
	popq %rdi

	movq %cr2, %rsi
	call isrpagefault

	jmp hang

isr0x0F:
	movl $0xF, %edi
	call isrcommon

	jmp hang

isr0x10:
	movl $0x10, %edi
	call isrcommon

	jmp hang

isr0x11:
	popq %rsi

	movl $0x11, %edi
	call isrerrorcode

	jmp hang

isr0x12:
	movl $0x12, %edi
	call isrcommon

	jmp hang

isr0x13:
	movl $0x13, %edi
	call isrcommon

	jmp hang

isr0x14:
	movl $0x14, %edi
	call isrcommon

	jmp hang

isr0x15:
	popq %rsi

	movl $0x15, %edi
	call isrerrorcode

	jmp hang

isr0x16:
	movl $0x16, %edi
	call isrcommon

	jmp hang

isr0x17:
	movl $0x17, %edi
	call isrcommon

	jmp hang

isr0x18:
	movl $0x18, %edi
	call isrcommon

	jmp hang

isr0x19:
	movl $0x19, %edi
	call isrcommon

	jmp hang

isr0x1A:
	movl $0x1A, %edi
	call isrcommon

	jmp hang

isr0x1B:
	movl $0x1B, %edi
	call isrcommon

	jmp hang

isr0x1C:
	movl $0x1C, %edi
	call isrcommon

	jmp hang

isr0x1D:
	popq %rsi

	movl $0x1D, %edi
	call isrerrorcode

	jmp hang

isr0x1E:
	popq %rsi

	movl $0x1E, %edi
	call isrerrorcode

	jmp hang

isr0x1F:
	movl $0x1F, %edi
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

	inb $PS2DATAPORT, %al
	movl $0x21, %edi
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
	movl $0x27, %edi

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
	movl $0x2F, %edi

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

isr0x3F:
	PUSHALL

	call lapicack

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
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT
	IDTENTRY 0x3F, INTERRUPT

idtr:
	.word idtr - idt - 1
	.quad idt
