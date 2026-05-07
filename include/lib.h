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
 * \author BhJaipal
 */
#ifndef LIB_H
#define LIB_H

#include "api.h"
#include "prot.h"
#include "types.h"

#ifndef va_list
typedef __builtin_va_list va_list;
# define va_start(v,l)  __builtin_va_start(v,l)
# define va_end(v)      __builtin_va_end(v)
# define va_arg(v,l)    __builtin_va_arg(v,l)
# define va_copy(d,s)   __builtin_va_copy(d,s)
typedef struct __va_list_tag __va_list_tag;
#endif // !va_list

typedef struct gdt_entry_t gdt_entry_t;
/// GDT Entries struct
struct __attribute__((packed)) gdt_entry_t {
	/// must be ffff if its not null entry
	uint16 limit_low;
	/// must be 0
	uint16 base_low;
	/// must be 0
	uint8 base_middle;

	struct {
		/// must be 0, cpu set it to 1
		uint8 cpu_set       : 1;
		uint8 read_write    : 1;
		/// conforming code and direction data (1 means data adds to lower like stack, 0 normal)
		uint8 conform_direct: 1;
		uint8 executable    : 1;
		/// 1 for code and data
		uint8 descriptor    : 1;
		/// kernel 0, userland 3
		uint8 priviledge    : 2;
		/// 1 always
		uint8 present       : 1;
	} access;

	struct {
		/// must be ffff if its not null entry
		uint8 limit_high    : 4;
		/// 0 as its ignored for segments
		uint8 __pad_avl     : 1;
		/// 64-bit long mode, set protected_mode 0
		uint8 long_mode     : 1;
		/// 0 16-bit real mode, 1 32-bit protected mode
		uint8 protected_mode: 1;
		/// paging size, 1= 4KB, 0 = 1KB
		uint8 page_size     : 1;
	} granuality;
	/// must be 0
	uint8  base_high;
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
} global_t;

extern global_t global;

extern efi_guid_t efi_global_variable;

extern uint64     efi_debug;
extern void initialize_lib(efi_handle_t ImageHandle, efi_system_table_t *SystemTable);
extern void efi_debug_variable();

extern uint64 printf(const char *fmt, ...);

extern uint64 errorf(const char *fmt, ...);
extern uint64 werrorf(unsigned short *fmt, ...);

extern uint64 vprint(unsigned char*, va_list args, simple_text_output_interface_t *out);
extern uint64 vwprint(unsigned short*, va_list args, simple_text_output_interface_t *out);
extern uint64 wprintf(unsigned short *fmt, ...);

// Exit the system
extern void exit(efi_status exit_status, int64 data_size, int16 *data);
extern void efi_error(efi_status status, char *fmt, ...);
extern void wefi_error(efi_status status, wuchar *fmt, ...);
void *memcpy(void *dest, const void *src, uint64 n);
int memcmp(const void *dest, const void *src, uint64 n);

#define ON_ERR(status, body, ...)       \
	if (status < 0) {                   \
		efi_error(status, __VA_ARGS__); \
		body;                           \
	}


void init_graphics(efi_handle_t img_handle, void *linux_kernel_screen_info);

void setup_kernel_paging();
efi_status load_root_fs(efi_file_t **root_fs);
struct boot_params;
efi_status init_mmap(struct boot_params *boot_params, uint64 *memory_map_key);
extern void shutdown();

#endif // !LIB_H
