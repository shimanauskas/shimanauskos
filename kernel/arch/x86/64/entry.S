.global _start

.section .text

.code64

_start:
	jmp bsp

. = 8

# AP.

	movq kbreak, %rsp

	call init_ap

	jmp kmain

	jmp hang

bsp:
	call init_bsp

	movq kbreak, %rsp

	call kmain

	jmp hang
