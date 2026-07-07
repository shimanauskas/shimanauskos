ENTRY(_start)

SECTIONS{
	. = 0xFFFFFFFF80000000;

	.text : {
		*(.text*)
		*(.rodata*)
	}

	.data : {
		*(.data*)
	}

	bss = .;

	.bss : {
		*(.bss*)
	}

	kernel_end = .;
}
