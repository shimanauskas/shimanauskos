ENTRY(_start)

SECTIONS{
	. = 0xFFFF800000000000;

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

	end = 0xFFFF800000020000;

}
