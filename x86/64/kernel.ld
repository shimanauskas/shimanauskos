ENTRY(_start)

SECTIONS{
	. = 0xFFFFFFFF80000000;

	.text : {
		*(.text)
	}

	.rodata : {
		*(.rodata)
	}

	.data : {
		*(.data)
	}

	bss = .;

	.bss : {
		*(.bss)
	}

	end = 0xFFFFFFFF80008000;
}
