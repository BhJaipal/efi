/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */

#include "types.hpp"
#define hide_copyright
#undef hide_copyright

#include <stdint.h>
#include <err.hpp>
#include <lib.hpp>

void load_segment(efi_file_t *kernel_img, Elf64_phdr_t *phdr)
{
    void *program_data = NULL;
    uint64_t buffer_size = 0;
    uint64_t page_segment_count = EFI_SIZE_TO_PAGES(phdr->p_memsz);

    printf("  phdr->p_type    = 0x%d\r\n", phdr->p_type);
    printf("  phdr->p_offset  = 0x%ld\r\n", phdr->p_offset);
    printf("  phdr->p_vaddr   = 0x%ld\r\n", phdr->p_vir_addr);
    printf("  phdr->p_paddr   = 0x%ld\r\n", phdr->p_phy_addr);
    printf("  phdr->p_filesz  = 0x%ld\r\n", phdr->p_filesz);
    printf("  phdr->p_memsz   = 0x%ld\r\n", phdr->p_memsz);
    printf("  phdr->p_align   = 0x%ld\r\n", phdr->p_align);
    printf("  pages requested = %ld\r\n", EFI_SIZE_TO_PAGES(phdr->p_memsz));

    efi_status status;

    status = kernel_img->set_position(phdr->p_offset);
    ON_ERR(status, , "  Can't set position\r\n");
    status = global.boot->memory.allocate_pages(
        efi_allocate_type_t::ALLOCATE_ADDRESS, efi_memory_type_t::LOADER_DATA,
        page_segment_count, &phdr->p_phy_addr);
    ON_ERR(status, , "  Can't create memory page\r\n");

    if (phdr->p_filesz) {
        buffer_size = phdr->p_filesz;
        status = global.boot->memory.allocate_pool(
            efi_memory_type_t::LOADER_CODE, buffer_size, &program_data);
        ON_ERR(status, , "  Can't make memory pool\r\n");

        status = kernel_img->read(&buffer_size, program_data);
        ON_ERR(status, , "  Can't read phdr data\r\n");
        status = global.boot->copy_mem(
            (void *)phdr->p_phy_addr, program_data, phdr->p_filesz);
        ON_ERR(status, , "  Can't copy phdr to physical address\r\n");

        status = global.boot->memory.free_pool(program_data);
        ON_ERR(status, , "  Can't free memory\r\n");
    }

    uint64_t zero_fill_count = phdr->p_memsz - phdr->p_filesz;
    efi_physical_addr_t zero_fill_start = phdr->p_phy_addr + phdr->p_filesz;

    if (zero_fill_count) {
        global.boot->set_mem((void *)zero_fill_start, zero_fill_count, 0);
    }
}
void load_kernel_image(input efi_file_t *root_file_system,
    input wustr_t kernel_image_filename, uint64_t *kentry)
{
    efi_file_t *kernel_img = nullptr;
    if (EFI_ERROR(
            root_file_system->open(&kernel_img, (wsstr_t)kernel_image_filename,
                EFI_FILE_MODE_READ, EFI_FILE_READ_ONLY))) {
        printf("Can't find kernel\r\n");
        return;
    } else {
        printf("Found kernel\r\n");
    }

    Elf64_hdr_t elf_object = { 0 };
    uint64_t size = 64;
    kernel_img->read(&size, &elf_object);

    efi_status s = 0;

    if (!memcmp(elf_object.e_ident.ei_magic, Elf_Ident_Magic, 4) &&
        elf_object.e_type == ET_EXEC && elf_object.e_machine == EM_X86_64) {
        printf("Valid elf executable\r\n");
        printf(
            "ehdr:\r\n  ehdr.e_type = ET_EXEC\r\n  ehdr.e_machine = EM_X86_64\r\n");
    } else {
        printf("Invalid elf file\r\n");
        return;
    }

    kernel_img->set_position(elf_object.e_phoff);

    Elf64_phdr_t *phdr = nullptr;
    size = elf_object.e_phnum * elf_object.e_phentsize;
    global.boot->memory.allocate_pool(
        efi_memory_type_t::LOADER_DATA, size, (void **)&phdr);
    s = kernel_img->read(&size, phdr);
    ON_ERR(s, return, "Can't load program r\r\n");
    printf("sizeof phdr: %ld = %d * %d\r\n", size, elf_object.e_phnum,
        elf_object.e_phentsize);

    for (uint16_t i = 0; i < elf_object.e_phnum; i++) {
        Elf64_phdr_t *phdr_ = phdr + i;
        if (phdr_->p_type == PT_LOAD) {
            load_segment(kernel_img, phdr_);
        }
    }
    printf("Done all phdr\r\n");
    global.boot->memory.free_pool(phdr);
    kernel_img->close();
    printf("Kernel loaded\r\n");
    *kentry = elf_object.e_entry;
}
