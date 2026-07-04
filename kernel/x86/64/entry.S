.global _start

.section .text

.code64

_start:
	call singlecore

	jmp ap

. = 8

ap:
	movq kbreak, %rsp

	call multicore

	jmp hang
