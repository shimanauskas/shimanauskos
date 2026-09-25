.global hang
.global spin_hint
.global interrupts_on
.global interrupts_off

.section .text

.code64

hang:
	hlt

	jmp hang

spin_hint:
	pause

	retq

interrupts_on:
	sti

	retq

interrupts_off:
	cli

	retq
