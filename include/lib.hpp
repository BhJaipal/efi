/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef LIB_H
#define LIB_H

#include "types.hpp"
#define hide_copyright
#undef hide_copyright

#include "api.hpp"
#include "prot.hpp"
#include "elf.hpp"

#ifndef va_list
typedef __builtin_va_list va_list;
#define va_start(v, l) __builtin_va_start(v, l)
#define va_end(v) __builtin_va_end(v)
#define va_arg(v, l) __builtin_va_arg(v, l)
#define va_copy(d, s) __builtin_va_copy(d, s)
typedef struct __va_list_tag __va_list_tag;
#endif // !va_list

typedef struct gdt_entry gdt_entry;

/// priviledge and access
struct gdt_access {
    /// must be 0, cpu set it to 1
    efi::types::u8 cpu_set : 1;
    efi::types::u8 read_write : 1;
    /// conforming code and direction data (1 means data adds to lower like stack, 0 normal)
    efi::types::u8 conform_direct : 1;
    efi::types::u8 executable : 1;
    /// 1 for code and data
    efi::types::u8 descriptor : 1;
    /// kernel 0, userland 3
    efi::types::u8 priviledge : 2;
    /// 1 always
    efi::types::u8 present : 1;
};
/// bit mode and paging size
struct gdt_granuality {
    /// must be ffff if its not null entry
    efi::types::u8 limit_high : 4;
    /// 0 as its ignored for segments
    efi::types::u8 __pad_avl : 1;
    /// 64-bit long mode, set protected_mode 0
    efi::types::u8 long_mode : 1;
    /// 0 16-bit real mode, 1 32-bit protected mode
    efi::types::u8 protected_mode : 1;
    /// paging size, 1= 4KB, 0 = 1KB
    efi::types::u8 page_size : 1;
};

/// GDT Entries struct
struct __attribute__((packed)) gdt_entry {
    /// must be ffff if its not null entry
    efi::types::u16 limit_low;
    /// must be 0
    efi::types::u16 base_low;
    /// must be 0
    efi::types::u8 base_middle;

    struct gdt_access access;
    /// new bit mode & paging update
    struct gdt_granuality granuality;
    /// must be 0
    efi::types::u8 base_high;
};

#define GDT_NULL (gdt_entry){ 0x0000000000000000 }
#define GDT_PARSE(u64_hex_value) \
    {                         \
		.limit_low  = (u64_hex_value)          & (0xffff), \
		.base_low   = (u64_hex_value >> (2*8)) & (0xffff), \
		.base_middle= (u64_hex_value >> (4*8)) & (0xff),   \
		.access     = {                                       \
		              (u64_hex_value >> (5*8)) & (0x01),   \
		              (u64_hex_value >> (5*8 + 1)) & (0b1),   \
		              (u64_hex_value >> (5*8 + 2)) & (0b1),   \
		              (u64_hex_value >> (5*8 + 3)) & (0b1),   \
		              (u64_hex_value >> (5*8 + 4)) & (0b1),   \
		              (u64_hex_value >> (5*8 + 5)) & (0b11),   \
		              (u64_hex_value >> (5*8 + 7)) & (0b1),   \
		},                                                    \
		.granuality = {                                       \
		              (u64_hex_value >> (6*8)) & (0xf),   \
		              (u64_hex_value >> (6*8 + 4)) & (0b1),   \
		              (u64_hex_value >> (6*8 + 5)) & (0b1),   \
		              (u64_hex_value >> (6*8 + 6)) & (0b1),   \
		              (u64_hex_value >> (6*8 + 7)) & (0b1),   \
		},                                                    \
		.base_high  = (u64_hex_value >> (7*8)) & (0xff)    \
	}

typedef struct {
    efi::system_table *sys;
    efi::boot_services *boot;
    efi::runtime_services *runtime;
    efi::types::guid efi_global_variable;
    efi::types::u64 efi_debug;
} global_t;

extern global_t global;

extern "C" {
/*!
 * @brief Initializes global variables
 *
 * @param ImageHandle uefi image handle
 * @param SystemTable uefi system table
 */
extern void initialize_lib(
    efi::types::handle ImageHandle, efi::system_table *SystemTable);

/*!
 * @brief prints values to stdout
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern efi::types::u64 printf(efi::types::ustr fmt, ...);

/*!
 * @brief format variadic value and prints values to given output device
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern efi::types::u64 vprintf(
    efi::types::ustr fmt, va_list args, efi::simple_text_output_interface *out);
/*!
 * @brief format variadic value and prints values to given output device with long char/ short
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern efi::types::u64 vwprintf(efi::types::wustr fmt, va_list args,
    efi::simple_text_output_interface *out);

/*!
 * @brief prints values to stdout with long char/ short
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern efi::types::u64 wprintf(efi::types::wustr fmt, ...);

/*!
 * @brief prints value to stderr
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern efi::types::u64 errorf(efi::types::ustr fmt, ...);

/*!
 * prints value to stderr with long char/ short
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern efi::types::u64 werrorf(efi::types::wustr fmt, ...);

/*!
 * prints value to stderr from error status
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern void efi_error(efi::types::status status, efi::types::ustr fmt, ...);

/*!
 * prints value to stderr with long char/ short from error status
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern void wefi_error(efi::types::status status, efi::types::wustr fmt, ...);

/*!
 * Copy data from a memory location to new memory location
 *
 * @param dest target to copy to
 * @param src source to copy from
 * @param n amount of values to copy
 * */
void *memcpy(void *dest, const void *src, efi::types::u64 n);

/*!
 * compare 2 memory locations
 *
 * @param dest target to compare to
 * @param src source to compare from
 * @param n amount of values to compare
 * */
int memcmp(const void *dest, const void *src, efi::types::u64 n);

#define ON_ERR(status, body, ...)       \
    if (status < 0) {                   \
        efi_error(status, __VA_ARGS__); \
        body;                           \
    }

efi::types::status get_protocol(
    efi::types::guid protocol, void output *protocol_handle);

struct boot_params;

/*!
 * Initializes graphics protocol to write to screen
 *
 * @param img_handle UEFI image
 * @param linux_kernel_screen_info linux screen_info struct pointer
 */
void init_graphics(
    efi::types::handle img_handle, void *linux_kernel_screen_info);

/*!
 * Sets up memory paging and PML and enable virtual memory supports
 */
void setup_kernel_paging();

/*!
 * Loads simple file system protocol to load root FS to load stuff
 *
 * @param root_fs root_fs file handle pointer pointer
 * @return loading status
 */
efi::types::status load_root_fs(efi::file **root_fs);

/*!
 * @brief loads program header into memory
 * @param kernel_img kernel file
 * @param phdr program header pointer
 */
void load_segment(efi::file *kernel_img, efi::types::Elf64_phdr *phdr);
/*!
 * @root_file_system root FS
 * @param kernel_image_filename kernel file name (ELF)
 * @param kentry kernel entry point
 */
void load_kernel_image(input efi::file *root_file_system,
    input efi::types::wustr kernel_image_filename, efi::types::u64 *kentry);

/*!
 * gets memory map, size, key and descriptor size and version
 * @return status
 */
efi::types::status init_mmap(
    struct boot_params *boot_params, efi::types::u64 *memory_map_key);

/*! 
 * UEFI shutdown with data 
 */
extern void shutdown();

/*!
 * UEFI shutdown with data
 *
 * @param exit_status exit status, 0 is success
 * @param data_size
 * @param data
*/
extern void exit(efi::types::status exit_status, efi::types::s64 data_size,
    efi::types::s16 *data);
}
#endif // !LIB_H
