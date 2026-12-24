/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */

#define hide_copyright
#undef hide_copyright

#include <kernel/bootparam.h>
#include <err.hpp>
#include <lib.hpp>
#include <ser.hpp>
#include <elf.hpp>

using namespace efi::types;
#define KERNEL_EXECUTABLE_PATH (efi::types::wustr)u"\\kernel.elf"

/*!
 * Entry point if bootloader
 */
extern "C" efi::status efi_main(
    efi::handle img_handle, efi::system_table *system_table)
{
    system_table->cout->set_attribute(
        text_attr(efi::console_color::YELLOW, efi::console_color::GREEN));
    system_table->cout->clear_screen();
    initialize_lib(img_handle, system_table);

    efi::status s;

    efi::file *root_fs = nullptr;
    s = load_root_fs(&root_fs);

    if (EFI_ERROR(s)) {
        return s;
    }

    u64 kentry = 0;
    load_kernel_image(root_fs, KERNEL_EXECUTABLE_PATH, &kentry);

    {
        guid gSerial = SERIAL_IO_PROTOCOL_GUID;
        efi::serial_io_protocol *serial_proto = nullptr;
        s = global.boot->locate_protocol(
            &gSerial, NULL, (void **)&serial_proto);
        ON_ERR(s, , "Can't get serial protocol\r\n");
        s = serial_proto->set_attributes(serial_proto, 0, 0, 0,
            efi::parity::DEFAULT_PARITY, 0,
            efi::stop_bits_type::DEFAULT_STOP_BITS);
        ON_ERR(s, , "Can't set serial attr\r\n");
    }

    struct boot_params *boot_params = nullptr;
    global.boot->memory.allocate_pool(efi::memory::type::LOADER_DATA,
        sizeof(struct boot_params), (void **)&boot_params);
    global.boot->set_mem(boot_params, sizeof(struct boot_params), 0);

    efi::guid var_guid = GLOBAL_VARIABLE;
    void *data = NULL;
    u64 data_len = 0;
    global.runtime->variable.get_variable(
        (wsstr)u"SecureBoot", &var_guid, nullptr, &data_len, data);
    boot_params->secure_boot = ((s8 *)data)[0];

    global.runtime->variable.get_variable(
        (wsstr)u"SetupMode", &var_guid, nullptr, &data_len, data);

    init_graphics(img_handle, &boot_params->screen_info);

    u64 memory_map_key = 0;
    init_mmap(boot_params, &memory_map_key);

    static __attribute__((aligned(16))) gdt_entry gdt64[] = {
        GDT_NULL, // Null
        GDT_PARSE(0x00af9a000000ffff), // Code
        GDT_PARSE(0x00af92000000ffff) // Data
    };

    struct __attribute__((packed)) GDTDescriptor {
        unsigned short size;
        unsigned long long offset;
    };

    memcpy(&boot_params->efi_info.efi_loader_signature, "EL64", 4);
    boot_params->efi_info.efi_systab = (u32)(u64)system_table;
    boot_params->efi_info.efi_systab_hi = (u64)system_table >> 32;

    struct GDTDescriptor gdt_ptr = { .size = sizeof(gdt64) - 1,
        .offset = (u64)gdt64 };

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
