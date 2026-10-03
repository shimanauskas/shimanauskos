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
	movl $0x277, %ecx
	rdmsr
	orl $0x1000000, %edx
	wrmsr

	callq init_bsp
	movq kbreak, %rsp
	callq kmain

	jmp hang
