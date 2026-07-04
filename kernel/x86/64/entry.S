.global _start

.section .text

.code64

_start:
	call singlecore

	cli

. = 8

	movq kbreak, %rsp

	call multicore

	jmp hang
