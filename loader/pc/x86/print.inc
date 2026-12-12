# In: si - string address.

print:
	pushw %ax
	pushw %bx
	pushw %si

0:
	cld
	lodsb
	testb %al, %al

	jz 1f

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp 0b

1:
	popw %si
	popw %bx
	popw %ax

	retw
