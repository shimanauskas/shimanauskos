# In: si - string address.

print:
	pushw %ax
	pushw %bx
	pushw %si

0:
	cld
	lodsb
	orb %al, %al

	jz 0f

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp 0b

0:
	popw %si
	popw %bx
	popw %ax

	ret
