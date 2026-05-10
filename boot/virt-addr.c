/**
 * efi
 *
 * Copyright (C) 2024 BhJaipal <jaipalbhanwariya001@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * @author BhJaipal
 */
#include "types.h"
#include <kernel/bootparam.h>
#include <err.h>
#include <lib.h>
#include <ser.h>
#include <elf.h>

#define KERNEL_EXECUTABLE_PATH u"\\kernel.elf"

/*!
 * Entry point if bootloader
 */
efi_status efi_main(efi_handle_t img_handle, efi_system_table_t *system_table) {
	system_table->cout->set_attribute(system_table->cout, EFI_TEXT_ATTR(EFI_YELLOW, EFI_GREEN));
	system_table->cout->clear_screen (system_table->cout);
	initialize_lib(img_handle, system_table);

	efi_status s;

	efi_file_t *root_fs = NULL;
	s = load_root_fs(&root_fs);

	if (EFI_ERROR(s)) {
		return s;
	}

	Elf64 *kernel = NULL;
	global.boot->memory.allocate_pool(EFI_LOADER_DATA, sizeof(Elf64), (void**)&kernel);
	load_kernel_image(root_fs, KERNEL_EXECUTABLE_PATH, kernel);

	{
		efi_guid_t gSerial = EFI_SERIAL_IO_PROTOCOL_GUID;
		efi_serial_io_protocol_t *serial_proto = NULL;
		s = global.boot->locate_protocol(&gSerial, NULL, (void**)&serial_proto);
		ON_ERR(s, , "Can't get serial protocol\r\n");
		s = serial_proto->set_attributes(serial_proto, 0, 0, 0, 0, 0, DEFAULT_STOP_BITS);
		ON_ERR(s, , "Can't set serial attr\r\n");
	}

	struct boot_params *boot_params = NULL;
	global.boot->memory.allocate_pool(EFI_LOADER_DATA, sizeof(struct boot_params), (void**)&boot_params);
	global.boot->set_mem(boot_params, sizeof(struct boot_params), 0);

	efi_guid_t var_guid = EFI_GLOBAL_VARIABLE;
	void *data = NULL;
	uint64_t data_len = 0;
	global.runtime->variable.get_variable((wsstr_t)u"SecureBoot", &var_guid, NULL, &data_len, data);
	boot_params->secure_boot = ((sint8_t*)data)[0];

	global.runtime->variable.get_variable((wsstr_t)u"SetupMode", &var_guid, NULL, &data_len, data);

	setup_kernel_paging();
	init_graphics(img_handle, &boot_params->screen_info);

	uint64_t memory_map_key = 0;
	init_mmap(boot_params, &memory_map_key);

	static __attribute__((aligned(16)))
	gdt_entry_t gdt64[] = {
		GDT_NULL,                      // Null
		GDT_PARSE(0x00af9a000000ffff), // Code
		GDT_PARSE(0x00af92000000ffff)  // Data
	};

	struct __attribute__((packed)) GDTDescriptor {
		unsigned short      size;
		unsigned long long  offset;
	};

	struct GDTDescriptor gdt_ptr = {
		.size = sizeof(gdt64) - 1,
		.offset = (uint64_t)gdt64
	};

	s = global.boot->image.exit_boot_services(img_handle, memory_map_key);
	ON_ERR(s,, "Can't exit boot service %p %d\r\n", img_handle, memory_map_key);

	asm volatile(
		"cli\n\t"
		"lgdt (%[gdtr])\n\t"
		"pushq $0x10\n\t"            // Push Data Segment selector (0x10)
		"pushq %%rsp\n\t"            // Push current Stack Pointer
		"pushfq\n\t"                 // Push Flags
		"pushq $0x08\n\t"            // Push Code Segment selector (0x08)
		"pushq %[entry]\n\t"         // Push the address to jump to
		"movq %[info], %%rdi\n\t"    // Pass boot info pointer to kernel (System V ABI)
		"movq %[boot], %%rsi\n\t"    // Pass boot info pointer to kernel (System V ABI)
		"iretq"                      // The "Magic" jump
		:
		:
			[gdtr]  "r" (&gdt_ptr),
			[entry] "r" (kernel->head.e_entry),
			[info]  "r" (system_table),
			[boot]  "r" (boot_params)
		: "memory"
	);

	printf("Back to bootloader\r\n");

	while (true) {
		asm("hlt");
	}
	return EFI_SUCCESS;
}

