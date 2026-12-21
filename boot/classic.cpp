/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */

#define hide_copyright
#undef hide_copyright

#include <kernel/bootparam.h>
#include <err.hpp>
#include <lib.hpp>
#include <ser.hpp>
#include <elf.hpp>

#define KERNEL_EXECUTABLE_PATH (wustr_t)u"\\kernel.elf"

/*!
 * Entry point if bootloader
 */
efi_status efi_main(efi_handle_t img_handle, efi_system_table_t *system_table)
{
    system_table->cout->set_attribute(
        text_attr(console_color::YELLOW, console_color::GREEN));
    system_table->cout->clear_screen();
    initialize_lib(img_handle, system_table);

    efi_status s;

    efi_file_t *root_fs = nullptr;
    s = load_root_fs(&root_fs);

    if (EFI_ERROR(s)) {
        return s;
    }

    uint64_t kentry = 0;
    load_kernel_image(root_fs, KERNEL_EXECUTABLE_PATH, &kentry);

    {
        efi_guid_t gSerial = EFI_SERIAL_IO_PROTOCOL_GUID;
        efi_serial_io_protocol_t *serial_proto = nullptr;
        s = global.boot->locate_protocol(
            &gSerial, NULL, (void **)&serial_proto);
        ON_ERR(s, , "Can't get serial protocol\r\n");
        s = serial_proto->set_attributes(serial_proto, 0, 0, 0,
            efi_parity_type_t::DEFAULT_PARITY, 0,
            efi_stop_bits_type_t::DEFAULT_STOP_BITS);
        ON_ERR(s, , "Can't set serial attr\r\n");
    }

    struct boot_params *boot_params = nullptr;
    global.boot->memory.allocate_pool(efi_memory_type_t::LOADER_DATA,
        sizeof(struct boot_params), (void **)&boot_params);
    global.boot->set_mem(boot_params, sizeof(struct boot_params), 0);

    efi_guid_t var_guid = EFI_GLOBAL_VARIABLE;
    void *data = NULL;
    uint64_t data_len = 0;
    global.runtime->variable.get_variable(
        (wsstr_t)u"SecureBoot", &var_guid, nullptr, &data_len, data);
    boot_params->secure_boot = ((sint8_t *)data)[0];

    global.runtime->variable.get_variable(
        (wsstr_t)u"SetupMode", &var_guid, nullptr, &data_len, data);

    init_graphics(img_handle, &boot_params->screen_info);

    uint64_t memory_map_key = 0;
    init_mmap(boot_params, &memory_map_key);

    static __attribute__((aligned(16))) gdt_entry_t gdt64[] = {
        GDT_NULL, // Null
        GDT_PARSE(0x00af9a000000ffff), // Code
        GDT_PARSE(0x00af92000000ffff) // Data
    };

    struct __attribute__((packed)) GDTDescriptor {
        unsigned short size;
        unsigned long long offset;
    };

    memcpy(&boot_params->efi_info.efi_loader_signature, "EL64", 4);
    boot_params->efi_info.efi_systab = (uint32_t)(uint64_t)system_table;
    boot_params->efi_info.efi_systab_hi = (uint64_t)system_table >> 32;

    struct GDTDescriptor gdt_ptr = { .size = sizeof(gdt64) - 1,
        .offset = (uint64_t)gdt64 };

    s = global.boot->image.exit_boot_services(img_handle, memory_map_key);
    ON_ERR(
        s, , "Can't exit boot service %p %d\r\n", img_handle, memory_map_key);

    asm volatile(
        "cli\n\t"
        "lgdt (%[gdtr])\n\t"
        "pushq $0x10\n\t" // Push Data Segment selector (0x10)
        "pushq %%rsp\n\t" // Push current Stack Pointer
        "pushfq\n\t" // Push Flags
        "pushq $0x08\n\t" // Push Code Segment selector (0x08)
        "pushq %[entry]\n\t" // Push the address to jump to
        "movq %[info], %%rdi\n\t" // Pass boot info pointer to kernel (System V ABI)
        "movq %[boot], %%rsi\n\t" // Pass boot info pointer to kernel (System V ABI)
        "iretq" // The "Magic" jump
        :
        : [gdtr] "r"(&gdt_ptr), [entry] "r"(kentry), [info] "r"(system_table),
        [boot] "r"(boot_params)
        : "memory");

    printf("Back to bootloader\r\n");

    while (true) {
        asm("hlt");
    }
    return EFI_SUCCESS;
}
