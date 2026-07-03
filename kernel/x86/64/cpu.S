.global lidt
.global invlpg

.section .text

.code64

lidt:
	pushq %rdi
	pushw %si

	lidt (%rsp)

	addq $10, %rsp

	ret

invlpg:
	invlpg (%rdi)

	ret
