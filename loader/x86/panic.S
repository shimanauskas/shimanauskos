hang:
	hlt

	jmp hang

panic:
	cld
	lodsb
	orb %al, %al

	jz hang

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp panic
