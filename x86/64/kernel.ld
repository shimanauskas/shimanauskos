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

	.bss : {
		*(.bss)
	}

	. = ALIGN(8);

	end = .;
}
