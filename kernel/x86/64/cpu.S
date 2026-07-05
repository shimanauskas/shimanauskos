.global lidt
.global invlpg

.section .text

.code64

lidt:
	pushq idt
	pushw $64 * 16 - 1

	lidt (%rsp)

	addq $10, %rsp

	ret

invlpg:
	invlpg (%rdi)

	ret
