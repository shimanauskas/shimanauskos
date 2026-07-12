.global acquire
.global release

.section .text

.code64

acquire:
	pause
	movq $-1, %rax
	xchgq %rax, (%rdi)
	testq %rax, %rax

	jnz acquire

	ret

release:
	xorl %eax, %eax
	xchgq %rax, (%rdi)

	ret
