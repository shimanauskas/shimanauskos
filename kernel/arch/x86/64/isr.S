.macro ISR n
isr\n:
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

	movl $\n - 0x20, %edi
	call irq_dispatch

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

	iretq
.endm

.global isr0x00, isr0x01, isr0x02, isr0x03
.global isr0x04, isr0x05, isr0x06, isr0x07
.global isr0x08, isr0x09, isr0x0A, isr0x0B
.global isr0x0C, isr0x0D, isr0x0E, isr0x0F

.global isr0x10, isr0x11, isr0x12, isr0x13
.global isr0x14, isr0x15, isr0x16, isr0x17
.global isr0x18, isr0x19, isr0x1A, isr0x1B
.global isr0x1C, isr0x1D, isr0x1E, isr0x1F

.global isr0x20, isr0x21, isr0x22, isr0x23
.global isr0x24, isr0x25, isr0x26, isr0x27
.global isr0x28, isr0x29, isr0x2A, isr0x2B
.global isr0x2C, isr0x2D, isr0x2E, isr0x2F

.global isr0x30, isr0x31, isr0x32, isr0x33
.global isr0x34, isr0x35, isr0x36, isr0x37
.global isr0x38, isr0x39, isr0x3A, isr0x3B
.global isr0x3C, isr0x3D, isr0x3E, isr0x3F

.section .text

.code64

isr0x00:
	xorl %edi, %edi
	call exception_no_error_code

	jmp hang

isr0x01:
	movl $1, %edi
	call exception_no_error_code

	jmp hang

isr0x02:
	movl $2, %edi
	call exception_no_error_code

	jmp hang

isr0x03:
	movl $3, %edi
	call exception_no_error_code

	jmp hang

isr0x04:
	movl $4, %edi
	call exception_no_error_code

	jmp hang

isr0x05:
	movl $5, %edi
	call exception_no_error_code

	jmp hang

isr0x06:
	movl $6, %edi
	call exception_no_error_code

	jmp hang

isr0x07:
	movl $7, %edi
	call exception_no_error_code

	jmp hang

isr0x08:
	popq %rsi

	movl $8, %edi
	call exception_error_code

	jmp hang

isr0x09:
	movl $9, %edi
	call exception_no_error_code

	jmp hang

isr0x0A:
	popq %rsi

	movl $0xA, %edi
	call exception_error_code

	jmp hang

isr0x0B:
	popq %rsi

	movl $0xB, %edi
	call exception_error_code

	jmp hang

isr0x0C:
	popq %rsi

	movl $0xC, %edi
	call exception_error_code

	jmp hang

isr0x0D:
	popq %rsi

	movl $0xD, %edi
	call exception_error_code

	jmp hang

isr0x0E:
	popq %rdi

	movq %cr2, %rsi
	call exception_page_fault

	jmp hang

isr0x0F:
	movl $0xF, %edi
	call exception_no_error_code

	jmp hang

isr0x10:
	movl $0x10, %edi
	call exception_no_error_code

	jmp hang

isr0x11:
	popq %rsi

	movl $0x11, %edi
	call exception_error_code

	jmp hang

isr0x12:
	movl $0x12, %edi
	call exception_no_error_code

	jmp hang

isr0x13:
	movl $0x13, %edi
	call exception_no_error_code

	jmp hang

isr0x14:
	movl $0x14, %edi
	call exception_no_error_code

	jmp hang

isr0x15:
	popq %rsi

	movl $0x15, %edi
	call exception_error_code

	jmp hang

isr0x16:
	movl $0x16, %edi
	call exception_no_error_code

	jmp hang

isr0x17:
	movl $0x17, %edi
	call exception_no_error_code

	jmp hang

isr0x18:
	movl $0x18, %edi
	call exception_no_error_code

	jmp hang

isr0x19:
	movl $0x19, %edi
	call exception_no_error_code

	jmp hang

isr0x1A:
	movl $0x1A, %edi
	call exception_no_error_code

	jmp hang

isr0x1B:
	movl $0x1B, %edi
	call exception_no_error_code

	jmp hang

isr0x1C:
	movl $0x1C, %edi
	call exception_no_error_code

	jmp hang

isr0x1D:
	popq %rsi

	movl $0x1D, %edi
	call exception_error_code

	jmp hang

isr0x1E:
	popq %rsi

	movl $0x1E, %edi
	call exception_error_code

	jmp hang

isr0x1F:
	movl $0x1F, %edi
	call exception_no_error_code

	jmp hang

ISR 0x20
ISR 0x21
ISR 0x22
ISR 0x23
ISR 0x24
ISR 0x25
ISR 0x26
ISR 0x27
ISR 0x28
ISR 0x29
ISR 0x2A
ISR 0x2B
ISR 0x2C
ISR 0x2D
ISR 0x2E
ISR 0x2F

ISR 0x30
ISR 0x31
ISR 0x32
ISR 0x33
ISR 0x34
ISR 0x35
ISR 0x36
ISR 0x37
ISR 0x38
ISR 0x39
ISR 0x3A
ISR 0x3B
ISR 0x3C
ISR 0x3D
ISR 0x3E
ISR 0x3F
