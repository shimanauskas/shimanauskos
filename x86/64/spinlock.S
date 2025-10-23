.global spinlock
.global spinunlock

.section .text

.code64

0:
	pause

spinlock:
	movq $1, %rax
	xchgq %rax, (%rdi)
	testq %rax, %rax

	jnz 0b

	ret

spinunlock:
	xorq %rax, %rax
	xchgq %rax, (%rdi)

	ret
