hang:
	hlt

	jmp hang

# In: si - message address.

panic:
	cld
	lodsb
	orb %al, %al

	jz hang

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp panic
