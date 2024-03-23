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

	end = ALIGN(0x1000);
}
