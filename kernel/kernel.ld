/** The physical starting address of the kernel. */
KERNEL_PHYS_START = 1M;
/** The size of the kernel stack. */
KERNEL_STACK_SIZE = 0x4000;

ENTRY (_start)

SECTIONS
{
	. = KERNEL_PHYS_START;
	_start = .;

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
