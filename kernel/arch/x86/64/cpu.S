.global load_idt
.global invalidate_page

.section .text

.code64

load_idt:
	pushq idt
	pushw $64 * 16 - 1

	lidt (%rsp)

	addq $10, %rsp

	ret

invalidate_page:
	invlpg (%rdi)

	ret
