ENTRY(_start)

SECTIONS{
	. = 0xFFFFFFFF80000000;
	frame_stack_start = .;

	.text : {
		*(.text*)
	}

	. = ALIGN(0x1000);

	.rodata : {
		*(.rodata*)
	}

	. = ALIGN(0x1000);

	.data : {
		*(.data*)
	}

	.bss : {
		*(.bss*)
	}

	zero_page = ALIGN(0x1000);
}
