/**
 * Copyright (C) 2026 BhJaipal <jaipalbhanwariya001@gmail.com>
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
#ifndef LIB_H
#define LIB_H

#include "types.h"
#define hide_copyright
#undef hide_copyright

#include "api.h"
#include "prot.h"
#include "elf.h"

#ifndef va_list
typedef __builtin_va_list va_list;
# define va_start(v,l)  __builtin_va_start(v,l)
# define va_end(v)      __builtin_va_end(v)
# define va_arg(v,l)    __builtin_va_arg(v,l)
# define va_copy(d,s)   __builtin_va_copy(d,s)
typedef struct __va_list_tag __va_list_tag;
#endif // !va_list

typedef struct __attribute__((packed)) gdt_entry_t gdt_entry_t;

/// priviledge and access
struct gdt_access_t {
	/// must be 0, cpu set it to 1
	uint8_t cpu_set       : 1;
	uint8_t read_write    : 1;
	/// conforming code and direction data (1 means data adds to lower like stack, 0 normal)
	uint8_t conform_direct: 1;
	uint8_t executable    : 1;
	/// 1 for code and data
	uint8_t descriptor    : 1;
	/// kernel 0, userland 3
	uint8_t priviledge    : 2;
	/// 1 always
	uint8_t present       : 1;
};
/// bit mode and paging size
struct gdt_granuality {
	/// must be ffff if its not null entry
	uint8_t limit_high    : 4;
	/// 0 as its ignored for segments
	uint8_t __pad_avl     : 1;
	/// 64-bit long mode, set protected_mode 0
	uint8_t long_mode     : 1;
	/// 0 16-bit real mode, 1 32-bit protected mode
	uint8_t protected_mode: 1;
	/// paging size, 1= 4KB, 0 = 1KB
	uint8_t page_size     : 1;
};

/// GDT Entries struct
struct  gdt_entry_t {
	/// must be ffff if its not null entry
	uint16_t limit_low;
	/// must be 0
	uint16_t base_low;
	/// must be 0
	uint8_t base_middle;

	struct gdt_access_t access;
	/// new bit mode & paging update
	struct gdt_granuality granuality;
	/// must be 0
	uint8_t  base_high;
};

#define GDT_NULL (gdt_entry_t){0x0000000000000000}
#define GDT_PARSE(uint64_hex_value) {                         \
		.limit_low  = (uint64_hex_value)          & (0xffff), \
		.base_low   = (uint64_hex_value >> (2*8)) & (0xffff), \
		.base_middle= (uint64_hex_value >> (4*8)) & (0xff),   \
		.access     = {                                       \
		              (uint64_hex_value >> (5*8)) & (0x01),   \
		              (uint64_hex_value >> (5*8 + 1)) & (0b1),   \
		              (uint64_hex_value >> (5*8 + 2)) & (0b1),   \
		              (uint64_hex_value >> (5*8 + 3)) & (0b1),   \
		              (uint64_hex_value >> (5*8 + 4)) & (0b1),   \
		              (uint64_hex_value >> (5*8 + 5)) & (0b11),   \
		              (uint64_hex_value >> (5*8 + 7)) & (0b1),   \
		},                                                    \
		.granuality = {                                       \
		              (uint64_hex_value >> (6*8)) & (0xf),   \
		              (uint64_hex_value >> (6*8 + 4)) & (0b1),   \
		              (uint64_hex_value >> (6*8 + 5)) & (0b1),   \
		              (uint64_hex_value >> (6*8 + 6)) & (0b1),   \
		              (uint64_hex_value >> (6*8 + 7)) & (0b1),   \
		},                                                    \
		.base_high  = (uint64_hex_value >> (7*8)) & (0xff)    \
	}

typedef struct {
	efi_system_table_t      *sys;
	efi_boot_services_t     *boot;
	efi_runtime_services_t  *runtime;
	efi_guid_t              efi_global_variable;
	uint64_t                efi_debug;
} global_t;

extern global_t global;

/*!
 * @brief Initializes global variables
 *
 * @param ImageHandle uefi image handle
 * @param SystemTable uefi system table
 */
extern void initialize_lib(efi_handle_t ImageHandle, efi_system_table_t *SystemTable);

/*!
 * @brief prints values to stdout
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern uint64_t printf(ustr_t fmt, ...);

/*!
 * @brief format variadic value and prints values to given output device
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern uint64_t vprintf(ustr_t fmt, va_list args, simple_text_output_interface_t *out);
/*!
 * @brief format variadic value and prints values to given output device with long char/ short
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern uint64_t vwprintf(wustr_t fmt, va_list args, simple_text_output_interface_t *out);

/*!
 * @brief prints values to stdout with long char/ short
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern uint64_t wprintf(wustr_t fmt, ...);

/*!
 * @brief prints value to stderr
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern uint64_t errorf(ustr_t fmt, ...);

/*!
 * prints value to stderr with long char/ short
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern uint64_t werrorf(wustr_t fmt, ...);

/*!
 * prints value to stderr from error status
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern void efi_error(efi_status status, ustr_t fmt, ...);

/*!
 * prints value to stderr with long char/ short from error status
 *
 * @param fmt format string, supports %s, %ls, %d, %p, %ld
 * @return returns printed value length
*/
extern void wefi_error(efi_status status, wustr_t fmt, ...);

/*!
 * Copy data from a memory location to new memory location
 *
 * @param dest target to copy to
 * @param src source to copy from
 * @param n amount of values to copy
 * */
void *memcpy(void *dest, const void *src, uint64_t n);

/*!
 * compare 2 memory locations
 *
 * @param dest target to compare to
 * @param src source to compare from
 * @param n amount of values to compare
 * */
int memcmp(const void *dest, const void *src, uint64_t n);

#define ON_ERR(status, body, ...)       \
	if (status < 0) {                   \
		efi_error(status, __VA_ARGS__); \
		body;                           \
	}

efi_status get_protocol(efi_guid_t protocol, void output *protocol_handle);

struct boot_params;

/*!
 * Initializes graphics protocol to write to screen
 *
 * @param img_handle UEFI image
 * @param linux_kernel_screen_info linux screen_info struct pointer
 */
void init_graphics(efi_handle_t img_handle, void *linux_kernel_screen_info);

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
efi_status load_root_fs(efi_file_t **root_fs);

/*!
 * @brief loads program header into memory
 * @kernel_img kernel file
 * @phdr program header pointer
 */
void load_segment(efi_file_t *kernel_img, Elf64_phdr_t *phdr);
/*!
 * @root_file_system root FS
 * @kernel_image_filename kernel file name (ELF)
 * @elf_object elf parsed kernel header
 */
void load_kernel_image(
	input efi_file_t* root_file_system,
	input wustr_t kernel_image_filename,
	Elf64 *elf_object
);

/*!
 * gets memory map, size, key and descriptor size and version
 * @return status
 */
efi_status init_mmap(struct boot_params *boot_params, uint64_t *memory_map_key);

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
extern void exit(efi_status exit_status, sint64_t data_size, sint16_t *data);

#endif // !LIB_H
