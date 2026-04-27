#include "types.h"
#include <err.h>
#include <lib.h>
#include <ser.h>
#include <elf.h>

#define KERNEL_EXECUTABLE_PATH u"\\kernel.elf"

typedef struct {
	efi_memory_descriptor_t        *memory_map;
	uint64                         memory_map_size;
	uint64                         memory_map_descriptor_size;
	Kernel_Boot_Video_Mode_Info    video_mode_info;
} Kernel_Boot_Info;

// Allocate 4 pages: PML4, PDPT, PD, PT
#define PAGE_PRESENT  (1ULL << 0)
#define PAGE_WRITE    (1ULL << 1)
#define PAGE_SIZE_2MB (1ULL << 7)

void setup_kernel_paging(void) {
	uint64 old_cr3;
    asm volatile("mov %%cr3, %0" : "=r"(old_cr3));
    uint64 *old_pml4 = (uint64*)(old_cr3 & ~0xFFFULL); // mask off flags

    // Allocate a new writable PML4
    efi_physical_addr_t new_pml4_phys = 0;
    global.boot->memory.allocate_pages(ALLOCATE_ANY_PAGES, EFI_LOADER_DATA, 1, &new_pml4_phys);
    uint64 *new_pml4 = (uint64*)new_pml4_phys;

    // Copy UEFI's entire PML4 into our new one
    global.boot->copy_mem(new_pml4, old_pml4, 0x1000);

    // Allocate higher-half tables
    uint64 *pdpt, *pd;
    efi_physical_addr_t pdpt_phys = 0, pd_phys = 0;
    global.boot->memory.allocate_pages(ALLOCATE_ANY_PAGES, EFI_LOADER_DATA, 1, &pdpt_phys);
    global.boot->memory.allocate_pages(ALLOCATE_ANY_PAGES, EFI_LOADER_DATA, 1, &pd_phys);
    pdpt = (uint64*)pdpt_phys;
    pd   = (uint64*)pd_phys;
    global.boot->set_mem(pdpt, 0x1000, 0);
    global.boot->set_mem(pd,   0x1000, 0);

    // Graft higher-half onto new PML4
    new_pml4[511] = pdpt_phys | PAGE_PRESENT | PAGE_WRITE;
    pdpt[510]     = pd_phys   | PAGE_PRESENT | PAGE_WRITE;
    pd[8] = 0x1000000ULL | PAGE_PRESENT | PAGE_WRITE | PAGE_SIZE_2MB;
    pd[9] = 0x1200000ULL | PAGE_PRESENT | PAGE_WRITE | PAGE_SIZE_2MB;

    // Switch to new PML4
    asm volatile("mov %0, %%cr3" :: "r"(new_pml4_phys) : "memory");
}

efi_status efi_main(efi_handle_t img_handle, efi_system_table_t *system_table) {
	system_table->cout->set_attribute(system_table->cout, EFI_TEXT_ATTR(EFI_YELLOW, EFI_GREEN));
	system_table->cout->clear_screen (system_table->cout);
	initialize_lib(img_handle, system_table);


	efi_guid_t gEfiSimpleFileSystemProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;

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

	efi_handle_t *graphics_handle_buffer;

	/** Function pointer to the kernel entry point. */
	void (*kernel_entry)(Kernel_Boot_Info*);

	efi_memory_descriptor_t *mmap = NULL;
	uint64 memory_map_key = 0;
	/** The size of the memory map buffer. */
	uint64 memory_map_size = 0;
	/** The memory map descriptor size. */
	uint64 descriptor_size = 0;
	/** The memory map descriptor. */
	uint32 descriptor_version = 0;

	efi_status s;

	efi_guid_t gSerial = EFI_SERIAL_IO_PROTOCOL_GUID;
	efi_serial_io_protocol_t *serial_proto = NULL;
	s = global.boot->locate_protocol(&gSerial, NULL, (void**)&serial_proto);
	ON_ERR(s, , "Can't get serial protocol\r\n");
	s = serial_proto->set_attributes(serial_proto, 0, 0, 0, 0, 0, DEFAULT_STOP_BITS);
	ON_ERR(s, , "Can't set serial attr\r\n");


	Kernel_Boot_Info boot_info = {0};
	init_graphics(img_handle, &boot_info.video_mode_info, &graphics_handle_buffer);

	global.boot->memory.free_pool(graphics_handle_buffer);

	kernel_entry = (void (*)(Kernel_Boot_Info*))kernel->head.e_entry;

	setup_kernel_paging();
	s = global.boot->memory.get_memory_map(&memory_map_size, NULL, &memory_map_key, &descriptor_size, NULL);

	if (s & EFI_BUFFER_TOO_SMALL) {
		// Add a safety margin of at least 4 descriptors. 
		// Allocating memory can actually create new map entries!
		memory_map_size += (descriptor_size * 4);
		s = global.boot->memory.allocate_pool(EFI_LOADER_DATA, memory_map_size, (void**)&mmap);
		ON_ERR(s, return s, "Failed to allocate memory map pool\r\n");
	} else {
		// If it didn't return 'too small', something else is wrong
		ON_ERR(s, return s, "Unexpected MMap probe status\r\n");
	}
	s = global.boot->memory.get_memory_map(&memory_map_size, mmap, &memory_map_key,
		&descriptor_size, &descriptor_version);

	ON_ERR(s,, "Can't get MMap\r\n");

	for (uint64 i = 0; i < memory_map_size / descriptor_size; i++) {
        efi_memory_descriptor_t *d = (efi_memory_descriptor_t*)((uint8*)mmap + i * descriptor_size);
        efi_physical_addr_t start = d->physical_start;
        efi_physical_addr_t end   = start + d->number_of_pages * 0x1000;

        // Only print entries overlapping our target range
        if (start <= 0x1100000 && end >= 0x1000000) {
            printf("  [0x%x - 0x%x] type=%u\r\n", start, end, d->type);
            // Type 7 = EfiConventionalMemory (free)
            // Anything else = taken
        }
    }

	boot_info.memory_map = mmap;
	boot_info.memory_map_size = memory_map_size;
	boot_info.memory_map_descriptor_size = descriptor_size;

	// Your GDT entries
	static __attribute__((aligned(16)))
	uint64 gdt64[] = {
		0x0000000000000000, // Null
		0x00af9a000000ffff, // Code (Offset 0x08)
		0x00af92000000ffff  // Data (Offset 0x10)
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

	uint64 boot_info_addr = (uint64)&boot_info;
	asm volatile(
		"cli\n\t"
		"lgdt (%[gdtr])\n\t"
		"pushq $0x10\n\t"            // Push Data Segment selector (0x10)
		"pushq %%rsp\n\t"            // Push current Stack Pointer
		"pushfq\n\t"                 // Push Flags
		"pushq $0x08\n\t"            // Push Code Segment selector (0x08)
		"pushq %[entry]\n\t"         // Push the address to jump to
		"movq %[info], %%rdi\n\t"    // Pass boot info pointer to kernel (System V ABI)
		"iretq"                      // The "Magic" jump
		:
		:
			[gdtr]  "r" (&gdt_ptr),
			[entry] "r" (kernel_entry),
			[info]  "r" (boot_info_addr)
		: "memory"
	);

	printf("Back to bootloader\r\n");

	while (true) {
		asm("hlt");
	}
	return EFI_SUCCESS;
}
