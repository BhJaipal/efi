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

global_t global = { 0, 0, 0, //
    0, 0, 0, 0, //
    0, 0, 0, 0, //
    0, 0, 0, 0 };
using namespace efi::types;

void efi_debug_variable()
{
    efi::status status;
    u32 attributes;
    u64 data_size;
    u64 new_efi_debug;

    data_size = sizeof(global.efi_debug);
    status = global.runtime->variable.get_variable((short *)u"EFIDebug",
        &global.efi_global_variable, &attributes, &data_size, &new_efi_debug);
    if (EFI_ERROR(status)) {
        global.efi_debug = new_efi_debug;
    }
}
void initialize_lib(handle ImageHandle, efi::system_table *SystemTable)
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
    global.runtime->reset_system(efi::reset_type::SHUTDOWN, 0, 0, nullptr);
    __builtin_unreachable();
}

void exit(status exit_status, s64 data_size, s16 *data)
{
    global.runtime->reset_system(
        efi::reset_type::SHUTDOWN, exit_status, data_size, data);
    __builtin_unreachable();
}

status find_video_mode(input efi::graphics_output_protocol *const protocol,
    input const u32 target_width, input const u32 target_height,
    input const efi::graphics_pixel_format target_pixel_format,
    output u64 *video_mode)
{
    /** Program status. */
    status status;
    /** The size of the video mode info struct. */
    u64 size_of_mode_info;
    /** The video mode info struct. */
    efi::graphics_output_mode_information *mode_info;

    u64 i = 0;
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
status set_graphics_mode(input efi::graphics_output_protocol *const protocol,
    input const u32 target_width, input const u32 target_height,
    input const efi::graphics_pixel_format target_pixel_format)
{
    status status = 0;
    u64 graphics_mode_num = 0;

    status = find_video_mode(protocol, target_width, target_height,
        target_pixel_format, &graphics_mode_num);
    if (EFI_ERROR(status)) {
        return status;
    }

    protocol->set_mode(graphics_mode_num);
    return status;
}

static void find_bits(u32 mask, u8 *pos_size)
{
    u32 tmp;
    u8 lo = 0;
    u8 hi = 0;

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
    pos_size[0] = (u8)(hi - lo + 1);
}

void init_graphics(handle img_handle, void *linux_kernel_screen_info)
{
    struct screen_info *screen_info =
        reinterpret_cast<struct screen_info *>(linux_kernel_screen_info);
    efi::graphics_output_protocol *graphics_out_proto = nullptr;
    guid gra_out_guid = GRAPHICS_OUTPUT_PROTOCOL_GUID;
    status s = 0;
    s = global.boot->open_protocol(global.sys->console_out_handle,
        &gra_out_guid, (void **)&graphics_out_proto, img_handle, NULL,
        OPEN_PROTOCOL_BY_HANDLE_PROTOCOL);
    ON_ERR(s, , "can't connect GO proto to cout handle\r\n");
    if (graphics_out_proto) {
        s = set_graphics_mode(graphics_out_proto, 640 * 3, 480 * 3,
            efi::graphics_pixel_format::PIXEL_BGR_RESERVED_8BIT_PER_COLOR);

        efi::graphics_output_mode_information *info =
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

        if (info->pixel_format == efi::graphics_pixel_format::PIXEL_BIT_MASK) {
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
    u64 old_cr3;
    asm volatile("mov %%cr3, %0" : "=r"(old_cr3));
    u64 *old_pml4 = (u64 *)(old_cr3 & ~0xFFFULL); // mask off flags

    // Allocate a new writable PML4
    efi::memory::physical_addr new_pml4_phys = 0;
    global.boot->memory.allocate_pages(
        efi::memory::allocate_type::ALLOCATE_ANY_PAGES,
        efi::memory::type::LOADER_DATA, 1, &new_pml4_phys);
    u64 *new_pml4 = (u64 *)new_pml4_phys;

    // Copy UEFI's entire PML4 into our new one
    global.boot->copy_mem(new_pml4, old_pml4, 0x1000);

    // Allocate higher-half tables
    u64 *pdpt, *pd;
    efi::memory::physical_addr pdpt_phys = 0, pd_phys = 0;
    global.boot->memory.allocate_pages(
        efi::memory::allocate_type::ALLOCATE_ANY_PAGES,
        efi::memory::type::LOADER_DATA, 1, &pdpt_phys);
    global.boot->memory.allocate_pages(
        efi::memory::allocate_type::ALLOCATE_ANY_PAGES,
        efi::memory::type::LOADER_DATA, 1, &pd_phys);
    pdpt = (u64 *)pdpt_phys;
    pd = (u64 *)pd_phys;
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

status init_mmap(struct boot_params *boot_params, u64 *memory_map_key)
{
    efi::memory::descriptor *mmap = nullptr;
    u64 memory_map_size = 0;
    u64 descriptor_size = 0;
    u32 descriptor_version = 0;
    status s = global.boot->memory.get_memory_map(
        &memory_map_size, nullptr, memory_map_key, &descriptor_size, nullptr);

    if (s & EFI_BUFFER_TOO_SMALL) {
        memory_map_size += (descriptor_size * 4);
        s = global.boot->memory.allocate_pool(
            efi::memory::type::LOADER_DATA, memory_map_size, (void **)&mmap);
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
    boot_params->efi_info.efi_memmap = (u32)(u64)mmap;
    boot_params->efi_info.efi_memmap_hi = ((u64)mmap >> 32);
    return 0;
}
status load_root_fs(efi::file **root_fs)
{
    efi::guid gEfiSimpleFileSystemProtocolGuid =
        SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    efi::simple_file_system_protocol *fs_proto = nullptr;
    status s = global.boot->locate_protocol(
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
