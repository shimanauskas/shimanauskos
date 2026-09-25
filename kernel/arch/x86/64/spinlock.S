.global acquire
.global release

.section .text

.code64

acquire:
	pause
	movb $-1, %al
	xchgb %al, (%rdi)
	testb %al, %al

	jnz acquire

	retq

release:
	xorb %al, %al
	xchgb %al, (%rdi)

	retq
