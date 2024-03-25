ENTRY(_start)

SECTIONS{
	. = 0xFFFF800000000000;

	.text : {
		*(.text)
	}

	.rodata : {
		*(.rodata)
	}

	.bss : {
		*(.bss)
	}

	.data : {
		*(.data)
	}

	end = ALIGN(0x1000);
}
