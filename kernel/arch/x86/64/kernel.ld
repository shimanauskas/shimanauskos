ENTRY(_start)

SECTIONS{
	. = 0xFFFFFFFF80000000;
	frame_stack_start = .;
	zero_page = . + 0x8000;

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
}
