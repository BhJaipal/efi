#include <kernel/bootparam.h>
#include <err.h>
#include <lib.h>
#include <ser.h>
#include <elf.h>

#define KERNEL_EXECUTABLE_PATH u"\\kernel.elf"

efi_status efi_main(efi_handle_t img_handle, efi_system_table_t *system_table) {
	system_table->cout->set_attribute(system_table->cout, EFI_TEXT_ATTR(EFI_YELLOW, EFI_GREEN));
	system_table->cout->clear_screen (system_table->cout);
	initialize_lib(img_handle, system_table);

	efi_guid_t gEfiSimpleFileSystemProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
	uint64 fs_handle_sz = 0;
	efi_handle_t *fs_handles = NULL;

	if (EFI_ERROR(global.boot->locate_handle_buffer(BY_PROTOCOL, &gEfiSimpleFileSystemProtocolGuid, NULL, &fs_handle_sz, &fs_handles))) {
		printf("Can't load FS handle\r\n");
	} else {
		printf("Loaded FS handle, %d handles\r\n", fs_handle_sz);
	}

	efi_simple_file_system_protocol_t *fs_proto = NULL;
	if (EFI_ERROR(global.boot->locate_protocol(&gEfiSimpleFileSystemProtocolGuid, NULL, (void**)&fs_proto))) {
		printf("FS protocol error\r\n");
	} else {
		printf("FS protocol loaded\r\n");
	}

	efi_file_t *root_fs = NULL;

	if (EFI_ERROR(fs_proto->open_volume(fs_proto, &root_fs))) {
		printf("Can't load RootFS\r\n");
	} else {
		printf("RootFS loaded\r\n");
	}

	Elf64 *kernel = NULL;
	global.boot->memory.allocate_pool(EFI_LOADER_DATA, sizeof(Elf64), (void**)&kernel);
	load_kernel_image(root_fs, KERNEL_EXECUTABLE_PATH, kernel);

	efi_status s;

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

	init_graphics(img_handle, &boot_params);

	uint64 memory_map_key = 0;
	init_mmap(boot_params, &memory_map_key);

	// Your GDT entries
	__attribute__((aligned(16)))
	uint64 gdt64[] = {
		0x0000000000000000, // Null
		0x00209a0000000000, // Code (Offset 0x08)
		0x0000920000000000  // Data (Offset 0x10)
	};

	struct __attribute__((packed)) GDTDescriptor {
		unsigned short      size;
		unsigned long long  offset;
	};
	struct GDTDescriptor gdt_ptr = {
		.size = sizeof(gdt64) - 1,
		.offset = (uint64)gdt64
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
			[entry] "m" (kernel->head.e_entry),
			[info]  "m" (system_table),
			[boot]  "r" (boot_params)
		: "memory"
	);

	printf("Back to bootloader\r\n");

	while (true) {
		asm("hlt");
	}
	return EFI_SUCCESS;
}
