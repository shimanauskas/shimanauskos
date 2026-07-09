ENTRY(_start)

SECTIONS{
	. = 0xFFFFFFFF80000000;
	frame_stack_start = .;
	zero_page = . + 0x8000;

	.text : {
		*(.text*)
		*(.rodata*)
	}

	.data : {
		*(.data*)
	}

	bss_start = .;

	.bss : {
		*(.bss*)
	}

	bss_end = .;
}
