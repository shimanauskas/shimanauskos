# In: si - message address.

panic:
	pushw %si

	movw $component_prefix, %si
	call print

	popw %si

	call print

hang:
	hlt

	jmp hang
