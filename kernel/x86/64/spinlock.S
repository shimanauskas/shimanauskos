.global acquire
.global release

.section .text

.code64

0:
	pause

acquire:
	movq $-1, %rax
	xchgq %rax, (%rdi)
	testq %rax, %rax

	jnz 0b

	ret

release:
	xorq %rax, %rax
	xchgq %rax, (%rdi)

	ret
