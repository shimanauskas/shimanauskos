.global _start

.section .text

.code64

_start:
	jmp bsp

. = 8

# AP.

	movq kbreak, %rsp
	callq init_ap
	callq kmain

	jmp hang

bsp:
	callq init_bsp
	movq kbreak, %rsp
	callq kmain

	jmp hang
