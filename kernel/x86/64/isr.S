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

	movl $\n - 32, %edi
	call irq_common
	movb $0x20, %al
	outb %al, $0x20

	POP_ALL

	iretq
.endm

.macro ISR_PIC2 n
isr_\n:
	PUSH_ALL

	movl $\n - 32, %edi
	call irq_common
	movb $0x20, %al
	outb %al, $0xA0
	outb %al, $0x20

	POP_ALL

	iretq
.endm

.macro ISR_LAPIC n
isr_\n:
	PUSH_ALL

	call lapic_ack

	POP_ALL

	iretq
.endm

.global isr_0x00, isr_0x01, isr_0x02, isr_0x03
.global isr_0x04, isr_0x05, isr_0x06, isr_0x07
.global isr_0x08, isr_0x09, isr_0x0A, isr_0x0B
.global isr_0x0C, isr_0x0D, isr_0x0E, isr_0x0F

.global isr_0x10, isr_0x11, isr_0x12, isr_0x13
.global isr_0x14, isr_0x15, isr_0x16, isr_0x17
.global isr_0x18, isr_0x19, isr_0x1A, isr_0x1B
.global isr_0x1C, isr_0x1D, isr_0x1E, isr_0x1F

.global isr_0x20, isr_0x21, isr_0x22, isr_0x23
.global isr_0x24, isr_0x25, isr_0x26, isr_0x27
.global isr_0x28, isr_0x29, isr_0x2A, isr_0x2B
.global isr_0x2C, isr_0x2D, isr_0x2E, isr_0x2F

.global isr_0x30, isr_0x31, isr_0x32, isr_0x33
.global isr_0x34, isr_0x35, isr_0x36, isr_0x37
.global isr_0x38, isr_0x39, isr_0x3A, isr_0x3B
.global isr_0x3C, isr_0x3D, isr_0x3E, isr_0x3F

.section .text

.code64

isr_0x00:
	xorl %edi, %edi
	call exception_no_error_code

	jmp hang

isr_0x01:
	movl $1, %edi
	call exception_no_error_code

	jmp hang

isr_0x02:
	movl $2, %edi
	call exception_no_error_code

	jmp hang

isr_0x03:
	movl $3, %edi
	call exception_no_error_code

	jmp hang

isr_0x04:
	movl $4, %edi
	call exception_no_error_code

	jmp hang

isr_0x05:
	movl $5, %edi
	call exception_no_error_code

	jmp hang

isr_0x06:
	movl $6, %edi
	call exception_no_error_code

	jmp hang

isr_0x07:
	movl $7, %edi
	call exception_no_error_code

	jmp hang

isr_0x08:
	popq %rsi

	movl $8, %edi
	call exception_error_code

	jmp hang

isr_0x09:
	movl $9, %edi
	call exception_no_error_code

	jmp hang

isr_0x0A:
	popq %rsi

	movl $0xA, %edi
	call exception_error_code

	jmp hang

isr_0x0B:
	popq %rsi

	movl $0xB, %edi
	call exception_error_code

	jmp hang

isr_0x0C:
	popq %rsi

	movl $0xC, %edi
	call exception_error_code

	jmp hang

isr_0x0D:
	popq %rsi

	movl $0xD, %edi
	call exception_error_code

	jmp hang

isr_0x0E:
	popq %rdi

	movq %cr2, %rsi
	call exception_page_fault

	jmp hang

isr_0x0F:
	movl $0xF, %edi
	call exception_no_error_code

	jmp hang

isr_0x10:
	movl $0x10, %edi
	call exception_no_error_code

	jmp hang

isr_0x11:
	popq %rsi

	movl $0x11, %edi
	call exception_error_code

	jmp hang

isr_0x12:
	movl $0x12, %edi
	call exception_no_error_code

	jmp hang

isr_0x13:
	movl $0x13, %edi
	call exception_no_error_code

	jmp hang

isr_0x14:
	movl $0x14, %edi
	call exception_no_error_code

	jmp hang

isr_0x15:
	popq %rsi

	movl $0x15, %edi
	call exception_error_code

	jmp hang

isr_0x16:
	movl $0x16, %edi
	call exception_no_error_code

	jmp hang

isr_0x17:
	movl $0x17, %edi
	call exception_no_error_code

	jmp hang

isr_0x18:
	movl $0x18, %edi
	call exception_no_error_code

	jmp hang

isr_0x19:
	movl $0x19, %edi
	call exception_no_error_code

	jmp hang

isr_0x1A:
	movl $0x1A, %edi
	call exception_no_error_code

	jmp hang

isr_0x1B:
	movl $0x1B, %edi
	call exception_no_error_code

	jmp hang

isr_0x1C:
	movl $0x1C, %edi
	call exception_no_error_code

	jmp hang

isr_0x1D:
	popq %rsi

	movl $0x1D, %edi
	call exception_error_code

	jmp hang

isr_0x1E:
	popq %rsi

	movl $0x1E, %edi
	call exception_error_code

	jmp hang

isr_0x1F:
	movl $0x1F, %edi
	call exception_no_error_code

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

	call irq_keyboard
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
	movl $0x7, %edi

	jz 0f

	call irq_common
	movb $0x20, %al
	outb %al, $0x20

	jmp 1f

0:
	call irq_spurious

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
	movl $0xF, %edi

	jz 0f

	call irq_common
	movb $0x20, %al
	outb %al, $0xA0

	jmp 1f

0:
	call irq_spurious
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

ISR_LAPIC 0x31
ISR_LAPIC 0x32
ISR_LAPIC 0x33
ISR_LAPIC 0x34
ISR_LAPIC 0x35
ISR_LAPIC 0x36
ISR_LAPIC 0x37
ISR_LAPIC 0x38
ISR_LAPIC 0x39
ISR_LAPIC 0x3A
ISR_LAPIC 0x3B
ISR_LAPIC 0x3C
ISR_LAPIC 0x3D
ISR_LAPIC 0x3E
ISR_LAPIC 0x3F
