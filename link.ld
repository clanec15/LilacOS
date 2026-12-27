ENTRY(_start)
SECTIONS{
	. = 0x80100000;

	.text ALIGN(4) : {
		*(.text.boot)
		*(.text*)
	}

	.rodata ALIGN(4) : {
		*(.rodata*)
	}

	.data ALIGN(4) : {
		*(.data*)
	}

	.bss ALIGN(4) : {
		_bss_start = .;
		*(.bss*)
		*(COMMON)
		. = ALIGN(4);
		_bss_end = .;
	}

	. = ALIGN(16);
	. = . + 0x10000;
	_stack_top = .;
}

