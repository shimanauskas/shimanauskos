.global halt
.global hang

halt:
	hlt
	ret

hang:
	hlt
	jmp hang
