/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
KERNEL_PHYS_START = 16M;
KERNEL_STACK_SIZE = 0x4000;

ENTRY (_start)

SECTIONS
{
	. = KERNEL_PHYS_START;

	.text : ALIGN (4K)
	{
		*(.text*)
	}

	.rodata : ALIGN (4K)
	{
		*(.rodata*)
	}

	.data : ALIGN (4K)
	{
		*(.data*)
	}

	.bss : ALIGN (4K)
    {
        *(COMMON)
        *(.bss*)
        
        /* Manually reserve the stack space here */
        . = ALIGN(16);
        stack_bottom = .;
        . += KERNEL_STACK_SIZE;
        stack_top = .;
    }
	kernel_end = .;
	/DISCARD/ : {
		*(.comment)
		*(.eh_frame)
	}
}
