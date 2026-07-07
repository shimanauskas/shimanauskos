.global _start

.section .text

.code64

_start:
	call singlecore

	jmp 0f

. = 8

0:
	movq kbreak, %rsp

	call multicore

	jmp hang
