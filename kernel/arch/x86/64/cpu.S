.global invalidate_page
.global load_idt

.section .text

.code64

invalidate_page:
	invlpg (%rdi)

	retq

load_idt:
	pushq idt
	pushw $64 * 16 - 1

	lidtq (%rsp)

	addq $10, %rsp

	retq
