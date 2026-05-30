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

	ret

interrupts_on:
	sti

	ret

interrupts_off:
	cli

	ret
