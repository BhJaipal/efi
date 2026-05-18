/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
KERNEL_PHYS_START = 16M;
KERNEL_VIRT_ADDR  = 0xFFFFFFFF80000000;
KERNEL_STACK_SIZE = 0x4000;
ENTRY (_start)

SECTIONS
{
    . = KERNEL_VIRT_ADDR + KERNEL_PHYS_START;

    .text ALIGN(4K) : AT(ADDR(.text) - KERNEL_VIRT_ADDR)
    {
        *(.text*)
    }
    .rodata ALIGN(4K) : AT(ADDR(.rodata) - KERNEL_VIRT_ADDR)
    {
        *(.rodata*)
    }
    .data ALIGN(4K) : AT(ADDR(.data) - KERNEL_VIRT_ADDR)
    {
        *(.data*)
    }
    .bss ALIGN(4K) : AT(ADDR(.bss) - KERNEL_VIRT_ADDR)
    {
        *(COMMON)
        *(.bss*)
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
