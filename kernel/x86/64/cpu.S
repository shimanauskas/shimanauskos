.global currlapicid
.global invlpg

.section .text

.code64

currlapicid:
	pushq %rbx

	movl $1, %eax
	cpuid
	shrl $24, %ebx
	movb %bl, %al

	popq %rbx

	ret

invlpg:
	invlpg (%rdi)

	ret
