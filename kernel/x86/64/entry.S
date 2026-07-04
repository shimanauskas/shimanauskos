.global _start

.section .text

.code64

_start:
	jmp bsp

. = 8

	jmp ap

bsp:
	call singlecore

	cli

ap:
	movq kbreak, %rsp

	call multicore

	jmp hang
