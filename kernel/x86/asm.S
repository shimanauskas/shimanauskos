.global hang
.global spinhint
.global interruptson
.global interruptsoff

.section .text

.code64

hang:
	hlt

	jmp hang

spinhint:
	pause

	ret

interruptson:
	sti

	ret

interruptsoff:
	cli

	ret
