.global hang
.global pause
.global interruptson
.global interruptsoff

.section .text

.code64

hang:
	hlt

	jmp hang

pause:
	pause

	ret

interruptson:
	sti

	ret

interruptsoff:
	cli

	ret
