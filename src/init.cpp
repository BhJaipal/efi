/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */

#include "types.hpp"
#define hide_copyright
#undef hide_copyright

#include <api.hpp>
#include <prot.hpp>
#include <kernel/bootparam.h>
#include <lib.hpp>
#include <err.hpp>

global_t global = { 0 };

void efi_debug_variable()
{
    efi_status status;
    uint32_t attributes;
    uint64_t data_size;
    uint64_t new_efi_debug;

    data_size = sizeof(global.efi_debug);
    status = global.runtime->variable.get_variable((short *)u"EFIDebug",
        &global.efi_global_variable, &attributes, &data_size, &new_efi_debug);
    if (EFI_ERROR(status)) {
        global.efi_debug = new_efi_debug;
    }
}
void initialize_lib(efi_handle_t ImageHandle, efi_system_table_t *SystemTable)
{
    global.sys = SystemTable;
    global.boot = SystemTable->boot_services;
    global.runtime = SystemTable->runtime_services;
    global.efi_debug = 0;

    if (ImageHandle) {
        efi_debug_variable();
    }
}
void shutdown()
{
    global.runtime->reset_system(EFI_RESET_SHUTDOWN, 0, 0, nullptr);
    __builtin_unreachable();
}

void exit(efi_status exit_status, sint64_t data_size, sint16_t *data)
{
    global.runtime->reset_system(
        EFI_RESET_SHUTDOWN, exit_status, data_size, data);
    __builtin_unreachable();
}

efi_status find_video_mode(input efi_graphics_output_protocol_t *const protocol,
    input const uint32_t target_width, input const uint32_t target_height,
    input const efi_graphics_pixel_format_t target_pixel_format,
    output uint64_t *video_mode)
{
    /** Program status. */
    efi_status status;
    /** The size of the video mode info struct. */
    uint64_t size_of_mode_info;
    /** The video mode info struct. */
    efi_graphics_output_mode_information_t *mode_info;

    uint64_t i = 0;
    for (i = 0; i < protocol->mode->max_mode; i++) {
        status = protocol->query_mode(i, &size_of_mode_info, &mode_info);
        if (EFI_ERROR(status)) {
            return status;
        }

        if (mode_info->horizontal_resolution == target_width &&
            mode_info->vertical_resolution == target_height &&
            mode_info->pixel_format == target_pixel_format) {
            *video_mode = i;
            return EFI_SUCCESS;
        }
    }

    return EFI_UNSUPPORTED;
}
efi_status set_graphics_mode(
    input efi_graphics_output_protocol_t *const protocol,
    input const uint32_t target_width, input const uint32_t target_height,
    input const efi_graphics_pixel_format_t target_pixel_format)
{
    efi_status status = 0;
    uint64_t graphics_mode_num = 0;

    status = find_video_mode(protocol, target_width, target_height,
        target_pixel_format, &graphics_mode_num);
    if (EFI_ERROR(status)) {
        return status;
    }

    protocol->set_mode(graphics_mode_num);
    return status;
}

static void find_bits(uint32_t mask, uint8_t *pos_size)
{
    uint32_t tmp;
    uint8_t lo = 0;
    uint8_t hi = 0;

    if (mask == 0) {
        pos_size[0] = 0;
        pos_size[1] = 0;
        return;
    }

    /* lo = index of least-significant set bit */
    tmp = mask;
    while ((tmp & 1u) == 0u) {
        tmp >>= 1;
        lo++;
    }

    /* hi = index of most-significant set bit */
    tmp = mask;
    while (tmp >>= 1) {
        hi++;
    }

    pos_size[1] = lo;
    pos_size[0] = (uint8_t)(hi - lo + 1);
}

void init_graphics(efi_handle_t img_handle, void *linux_kernel_screen_info)
{
    struct screen_info *screen_info =
        reinterpret_cast<struct screen_info *>(linux_kernel_screen_info);
    efi_graphics_output_protocol_t *graphics_out_proto = nullptr;
    efi_guid_t gra_out_guid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
    efi_status s = 0;
    s = global.boot->open_protocol(global.sys->console_out_handle,
        &gra_out_guid, (void **)&graphics_out_proto, img_handle, NULL,
        EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL);
    ON_ERR(s, , "can't connect GO proto to cout handle\r\n");
    if (graphics_out_proto) {
        s = set_graphics_mode(graphics_out_proto, 640 * 3, 480 * 3,
            efi_graphics_pixel_format_t::PIXEL_BGR_RESERVED_8BIT_PER_COLOR);

        efi_graphics_output_mode_information_t *info =
            graphics_out_proto->mode->info;

        ON_ERR(s, , "can't set graphics mode\r\n");

        screen_info->lfb_height = info->vertical_resolution;
        screen_info->lfb_width = info->horizontal_resolution;
        screen_info->lfb_base = graphics_out_proto->mode->frame_buffer_base &
                                0xffffffff;
        screen_info->ext_lfb_base =
            graphics_out_proto->mode->frame_buffer_base >> 32;
        screen_info->lfb_size =
            screen_info->lfb_linelength * screen_info->lfb_height;
        screen_info->orig_video_isVGA = VIDEO_TYPE_EFI;

        if (info->pixel_format == efi_graphics_pixel_format_t::PIXEL_BIT_MASK) {
            find_bits(info->pixel_information.red_mask, &screen_info->red_size);
            find_bits(
                info->pixel_information.blue_mask, &screen_info->blue_size);
            find_bits(
                info->pixel_information.green_mask, &screen_info->green_size);
            find_bits(
                info->pixel_information.reserved_mask, &screen_info->rsvd_size);
            screen_info->lfb_depth =
                screen_info->red_size + screen_info->green_size +
                screen_info->blue_size + screen_info->rsvd_size;
            screen_info->lfb_linelength =
                (info->pixels_per_scan_line * screen_info->lfb_depth) / 8;
        } else {
            screen_info->lfb_depth = 32;
            screen_info->lfb_linelength = info->pixels_per_scan_line * 4;
        }
        screen_info->lfb_size =
            screen_info->lfb_linelength * screen_info->lfb_height;
        screen_info->capabilities |= VIDEO_CAPABILITY_SKIP_QUIRKS;
    }
}

// Allocate 4 pages: PML4, PDPT, PD, PT
#define PAGE_PRESENT (1ULL << 0)
#define PAGE_WRITE (1ULL << 1)
#define PAGE_SIZE_2MB (1ULL << 7)

void setup_kernel_paging()
{
    uint64_t old_cr3;
    asm volatile("mov %%cr3, %0" : "=r"(old_cr3));
    uint64_t *old_pml4 = (uint64_t *)(old_cr3 & ~0xFFFULL); // mask off flags

    // Allocate a new writable PML4
    efi_physical_addr_t new_pml4_phys = 0;
    global.boot->memory.allocate_pages(efi_allocate_type_t::ALLOCATE_ANY_PAGES,
        efi_memory_type_t::LOADER_DATA, 1, &new_pml4_phys);
    uint64_t *new_pml4 = (uint64_t *)new_pml4_phys;

    // Copy UEFI's entire PML4 into our new one
    global.boot->copy_mem(new_pml4, old_pml4, 0x1000);

    // Allocate higher-half tables
    uint64_t *pdpt, *pd;
    efi_physical_addr_t pdpt_phys = 0, pd_phys = 0;
    global.boot->memory.allocate_pages(efi_allocate_type_t::ALLOCATE_ANY_PAGES,
        efi_memory_type_t::LOADER_DATA, 1, &pdpt_phys);
    global.boot->memory.allocate_pages(efi_allocate_type_t::ALLOCATE_ANY_PAGES,
        efi_memory_type_t::LOADER_DATA, 1, &pd_phys);
    pdpt = (uint64_t *)pdpt_phys;
    pd = (uint64_t *)pd_phys;
    global.boot->set_mem(pdpt, 0x1000, 0);
    global.boot->set_mem(pd, 0x1000, 0);

    // Graft higher-half onto new PML4
    new_pml4[511] = pdpt_phys | PAGE_PRESENT | PAGE_WRITE;
    pdpt[510] = pd_phys | PAGE_PRESENT | PAGE_WRITE;
    pd[8] = 0x1000000ULL | PAGE_PRESENT | PAGE_WRITE | PAGE_SIZE_2MB;
    pd[9] = 0x1200000ULL | PAGE_PRESENT | PAGE_WRITE | PAGE_SIZE_2MB;

    // Switch to new PML4
    asm volatile("mov %0, %%cr3" ::"r"(new_pml4_phys) : "memory");
}

efi_status init_mmap(struct boot_params *boot_params, uint64_t *memory_map_key)
{
    efi_memory_descriptor_t *mmap = nullptr;
    uint64_t memory_map_size = 0;
    uint64_t descriptor_size = 0;
    uint32_t descriptor_version = 0;
    efi_status s = global.boot->memory.get_memory_map(
        &memory_map_size, nullptr, memory_map_key, &descriptor_size, nullptr);

    if (s & EFI_BUFFER_TOO_SMALL) {
        memory_map_size += (descriptor_size * 4);
        s = global.boot->memory.allocate_pool(
            efi_memory_type_t::LOADER_DATA, memory_map_size, (void **)&mmap);
        ON_ERR(s, return s, "Failed to allocate memory map pool\r\n");
    } else {
        ON_ERR(s, return s, "Unexpected MMap probe status\r\n");
    }
    s = global.boot->memory.get_memory_map(&memory_map_size, mmap,
        memory_map_key, &descriptor_size, &descriptor_version);

    ON_ERR(s, , "Can't get MMap\r\n");

    boot_params->efi_info.efi_memdesc_size = descriptor_size;
    boot_params->efi_info.efi_memdesc_version = descriptor_version;
    boot_params->efi_info.efi_memmap_size = memory_map_size;
    boot_params->efi_info.efi_memmap = (uint32_t)(uint64_t)mmap;
    boot_params->efi_info.efi_memmap_hi = ((uint64_t)mmap >> 32);
    return 0;
}
efi_status load_root_fs(efi_file_t **root_fs)
{
    efi_guid_t gEfiSimpleFileSystemProtocolGuid =
        EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    efi_simple_file_system_protocol_t *fs_proto = nullptr;
    efi_status s = global.boot->locate_protocol(
        &gEfiSimpleFileSystemProtocolGuid, NULL, (void **)&fs_proto);

    if (EFI_ERROR(s)) {
        printf("FS protocol error\r\n");
        return s;
    } else {
        printf("FS protocol loaded\r\n");
    }

    if (EFI_ERROR(fs_proto->open_volume(fs_proto, root_fs))) {
        printf("Can't load RootFS\r\n");
        return s;
    } else {
        printf("RootFS loaded\r\n");
    }
    global.boot->memory.free_pool(fs_proto);
    return s;
}
