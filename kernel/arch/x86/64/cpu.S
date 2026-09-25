.global load_idt
.global invalidate_page

.section .text

.code64

load_idt:
	pushq idt
	pushw $64 * 16 - 1

	lidtq (%rsp)

	addq $10, %rsp

	retq

invalidate_page:
	invlpg (%rdi)

	retq
