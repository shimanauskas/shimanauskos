#include <layout.h>
#include <ps2.h>

.set INTERRUPT, 0xE
.set TRAP, 0xF

.macro PUSH_ALL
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

.macro POP_ALL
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

.macro ISR_PIC1 n
isr_\n:
	PUSH_ALL

	movl $\n, %edi
	call isr_common
	movb $0x20, %al
	outb %al, $0x20

	POP_ALL

	iretq
.endm

.macro ISR_PIC2 n
isr_\n:
	PUSH_ALL

	movl $\n, %edi
	call isr_common
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20

	POP_ALL

	iretq
.endm

.macro IDT_ENTRY n, type
	.word (isr_\n - _start + 0xFFFFFFFF80000000) & 0xFFFF
	.word 8
	.byte 0
	.byte 0x80 | \type
	.word (isr_\n - _start + 0xFFFFFFFF80000000) >> 16 & 0xFFFF
	.quad (isr_\n - _start + 0xFFFFFFFF80000000) >> 32
.endm

.global _start

.section .text

.code64

_start:
	jmp start

. = AP_ENTRY_OFFSET

	jmp all_cores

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

all_cores:
	movq ap_stack, %rsp

	lidt idtr

	call core

	jmp hang

isr_0x00:
	xorl %edi, %edi
	call isr_common

	jmp hang

isr_0x01:
	movl $1, %edi
	call isr_common

	jmp hang

isr_0x02:
	movl $2, %edi
	call isr_common

	jmp hang

isr_0x03:
	movl $3, %edi
	call isr_common

	jmp hang

isr_0x04:
	movl $4, %edi
	call isr_common

	jmp hang

isr_0x05:
	movl $5, %edi
	call isr_common

	jmp hang

isr_0x06:
	movl $6, %edi
	call isr_common

	jmp hang

isr_0x07:
	movl $7, %edi
	call isr_common

	jmp hang

isr_0x08:
	popq %rsi

	movl $8, %edi
	call isr_error_code

	jmp hang

isr_0x09:
	movl $9, %edi
	call isr_common

	jmp hang

isr_0x0A:
	popq %rsi

	movl $0xA, %edi
	call isr_error_code

	jmp hang

isr_0x0B:
	popq %rsi

	movl $0xB, %edi
	call isr_error_code

	jmp hang

isr_0x0C:
	popq %rsi

	movl $0xC, %edi
	call isr_error_code

	jmp hang

isr_0x0D:
	popq %rsi

	movl $0xD, %edi
	call isr_error_code

	jmp hang

isr_0x0E:
	popq %rdi

	movq %cr2, %rsi
	call isr_pagefault

	jmp hang

isr_0x0F:
	movl $0xF, %edi
	call isr_common

	jmp hang

isr_0x10:
	movl $0x10, %edi
	call isr_common

	jmp hang

isr_0x11:
	popq %rsi

	movl $0x11, %edi
	call isr_error_code

	jmp hang

isr_0x12:
	movl $0x12, %edi
	call isr_common

	jmp hang

isr_0x13:
	movl $0x13, %edi
	call isr_common

	jmp hang

isr_0x14:
	movl $0x14, %edi
	call isr_common

	jmp hang

isr_0x15:
	popq %rsi

	movl $0x15, %edi
	call isr_error_code

	jmp hang

isr_0x16:
	movl $0x16, %edi
	call isr_common

	jmp hang

isr_0x17:
	movl $0x17, %edi
	call isr_common

	jmp hang

isr_0x18:
	movl $0x18, %edi
	call isr_common

	jmp hang

isr_0x19:
	movl $0x19, %edi
	call isr_common

	jmp hang

isr_0x1A:
	movl $0x1A, %edi
	call isr_common

	jmp hang

isr_0x1B:
	movl $0x1B, %edi
	call isr_common

	jmp hang

isr_0x1C:
	movl $0x1C, %edi
	call isr_common

	jmp hang

isr_0x1D:
	popq %rsi

	movl $0x1D, %edi
	call isr_error_code

	jmp hang

isr_0x1E:
	popq %rsi

	movl $0x1E, %edi
	call isr_error_code

	jmp hang

isr_0x1F:
	movl $0x1F, %edi
	call isr_common

	jmp hang

isr_0x20:
	PUSH_ALL

	call isr_pit
	movb $0x20, %al
	outb %al, $0x20

	POP_ALL

	iretq

isr_0x21:
	PUSH_ALL

	inb $PS2_DATA_PORT, %al
	movl $0x21, %edi
	call isr_common
	movb $0x20, %al
	outb %al, $0x20

	POP_ALL

	iretq

ISR_PIC1 0x22
ISR_PIC1 0x23
ISR_PIC1 0x24
ISR_PIC1 0x25
ISR_PIC1 0x26

isr_0x27:
	PUSH_ALL

	movb $0xB, %al
	outb %al, $0x20
	inb $0x20, %al
	testb $0x80, %al
	movl $0x27, %edi

	jz 0f

	call isr_common
	movb $0x20, %al
	outb %al, $0x20

	jmp 1f

0:
	call isr_spurious

1:
	POP_ALL

	iretq

ISR_PIC2 0x28
ISR_PIC2 0x29
ISR_PIC2 0x2A
ISR_PIC2 0x2B
ISR_PIC2 0x2C
ISR_PIC2 0x2D
ISR_PIC2 0x2E

isr_0x2F:
	PUSH_ALL

	movb $0xB, %al
	outb %al, $0xA0
	inb $0xA0, %al
	testb $0x80, %al
	movl $0x2F, %edi

	jz 0f

	call isr_common
	movb $0x20, %al
	outb %al, $0xA0

	jmp 1f

0:
	call isr_spurious
	movb $0x20, %al

1:
	outb %al, $0x20

	POP_ALL

	iretq

isr_0x30:
	PUSH_ALL

	call isr_lapic_timer

	POP_ALL

	iretq

isr_0x3F:
	PUSH_ALL

	call lapic_ack

	POP_ALL

	iretq

.section .rodata

.align 16

idt:
	IDT_ENTRY 0x00, TRAP
	IDT_ENTRY 0x01, TRAP
	IDT_ENTRY 0x02, INTERRUPT
	IDT_ENTRY 0x03, TRAP
	IDT_ENTRY 0x04, TRAP
	IDT_ENTRY 0x05, TRAP
	IDT_ENTRY 0x06, TRAP
	IDT_ENTRY 0x07, TRAP
	IDT_ENTRY 0x08, TRAP
	IDT_ENTRY 0x09, TRAP
	IDT_ENTRY 0x0A, TRAP
	IDT_ENTRY 0x0B, TRAP
	IDT_ENTRY 0x0C, TRAP
	IDT_ENTRY 0x0D, TRAP
	IDT_ENTRY 0x0E, TRAP
	IDT_ENTRY 0x0F, TRAP
	IDT_ENTRY 0x10, TRAP
	IDT_ENTRY 0x11, TRAP
	IDT_ENTRY 0x12, TRAP
	IDT_ENTRY 0x13, TRAP
	IDT_ENTRY 0x14, TRAP
	IDT_ENTRY 0x15, TRAP
	IDT_ENTRY 0x16, TRAP
	IDT_ENTRY 0x17, TRAP
	IDT_ENTRY 0x18, TRAP
	IDT_ENTRY 0x19, TRAP
	IDT_ENTRY 0x1A, TRAP
	IDT_ENTRY 0x1B, TRAP
	IDT_ENTRY 0x1C, TRAP
	IDT_ENTRY 0x1D, TRAP
	IDT_ENTRY 0x1E, TRAP
	IDT_ENTRY 0x1F, TRAP
	IDT_ENTRY 0x20, INTERRUPT
	IDT_ENTRY 0x21, INTERRUPT
	IDT_ENTRY 0x22, INTERRUPT
	IDT_ENTRY 0x23, INTERRUPT
	IDT_ENTRY 0x24, INTERRUPT
	IDT_ENTRY 0x25, INTERRUPT
	IDT_ENTRY 0x26, INTERRUPT
	IDT_ENTRY 0x27, INTERRUPT
	IDT_ENTRY 0x28, INTERRUPT
	IDT_ENTRY 0x29, INTERRUPT
	IDT_ENTRY 0x2A, INTERRUPT
	IDT_ENTRY 0x2B, INTERRUPT
	IDT_ENTRY 0x2C, INTERRUPT
	IDT_ENTRY 0x2D, INTERRUPT
	IDT_ENTRY 0x2E, INTERRUPT
	IDT_ENTRY 0x2F, INTERRUPT
	IDT_ENTRY 0x30, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT
	IDT_ENTRY 0x3F, INTERRUPT

idtr:
	.word idtr - idt - 1
	.quad idt
