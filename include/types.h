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
#ifndef TYPES_H
#define TYPES_H

#define hide_copyright
#undef hide_copyright

#include "kernel/stdint.h"

#define STRUCT(NAME, ...)   \
	typedef struct NAME __VA_ARGS__;


typedef void* efi_handle_t;
typedef void* efi_event_t;
/// stdcall result
typedef sint64_t efi_status;
/// EFI Logical Block Addressing
typedef uint64_t efi_lba_t;
typedef uint64_t efi_tpl_t;

/// Argument's value passed to function
#define input
/// Argument takes out value from function
#define output
/// Argument is optional
#define optional

/**
 * |        Mnemonic        |  Byte Offset  |  Byte Length  |           Description                                                |
 * |------------------------|---------------|---------------|----------------------------------------------------------------------|
 * |        TimeLow         |      0        |       4       | The low field of the timestamp.                                      |
 * |        TimeMid         |      4        |       2       | The middle field of the timestamp.                                   |
 * |  TimeHighAndVersion    |      6        |       2       | The high field of the timestamp multiplexed with the version number. |
 * |ClockSeqHighAndReserved |      8        |       1       | The high field of the clock sequence multiplexed with the variant.   |
 * |     ClockSeqLow        |      9        |       1       | The low field of the clock sequence.                                 |
 * |         Node           |     10        |       6       | The spatially unique node identifier                                 |
 *
 */
typedef struct {
	/// TimeLow
    uint32_t  data1;
	/// TimeMid
    uint16_t  data2;
	/// TimeHighAndVersion
    uint16_t  data3;
	/// | ClockSeqHighAndReserved | ClockSeqLow | Node  |
	/// |--|--|--|
	/// |        0                |   1         | 2..7 |
    uint8_t   data4[8];
} efi_guid_t;

typedef struct {
	uint16_t year;
	uint8_t  month;
	uint8_t  day;
	uint8_t  hour;
	uint8_t  minute;
	uint8_t  second;
	uint8_t  pad1;
	/// 0 - 999,999,999
	uint32_t nanosecond;
	/// -1440 to 1440 or 2047
	uint16_t timezone;
	uint8_t  daylight;
	uint8_t  pad2;
} efi_time_t;

#define EFI_TIME_DAYLIGHT_ADJUST    0x01
#define EFI_TIME_DAYLIGHT_IN        0x02

#define EFI_UNSPECIFIED_TIMEZONE    0x07FF

/// Format
/// Byte.Byte.Byte.Byte
typedef struct {
	uint8_t addr[4];
} efi_ipv4_addr_t;

/// Short:Short:Short:Short:Short:Short:Short:Short
typedef struct {
	uint16_t addr[8];
} efi_ipv6_addr_t;

typedef struct {
	uint8_t addr[32];
} efi_mac_addr_t;


typedef struct {
    uint32_t received_queue_timeout_value;
    uint32_t transmit_queue_timeout_value;
    uint16_t protocol_type_filter;
    bool enable_unicast_receive;
    bool enable_multicast_receive;
    bool enable_broadcast_receive;
    bool enable_promiscuous_receive;
    bool flush_queues_on_reset;
    bool enable_receive_timestamps;
    bool disable_background_polling;
} efi_managed_network_config_data_t;


typedef uint64_t efi_physical_addr_t;
typedef uint64_t efi_virtual_addr_t;

typedef enum {
    ALLOCATE_ANY_PAGES,
    ALLOCATE_MAX_ADDRESS,
    ALLOCATE_ADDRESS,
    MAX_ALLOCATE_TYPE
} efi_allocate_type_t;

typedef enum {
	EFI_RESERVED_MEMORY_TYPE,
	EFI_LOADER_CODE,
	EFI_LOADER_DATA,
	EFI_BOOT_SERVICES_CODE,
	EFI_BOOT_SERVICES_DATA,
	EFI_RUNTIME_SERVICES_CODE,
	EFI_RUNTIME_SERVICES_DATA,
	EFI_CONVENTIONAL_MEMORY,
	EFI_UNUSABLE_MEMORY,
	EFI_ACPI_RECLAIM_MEMORY,
	EFI_ACPI_MEMORY_NVS,
	EFI_MEMORY_MAPPED_IO,
	EFI_MEMORY_MAPPED_IO_PORT_SPACE,
	EFI_PAL_CODE,
	EFI_MAX_MEMORY_TYPE
} efi_memory_type_t;

// possible caching types for the memory range
#define EFI_MEMORY_UC           0x0000000000000001
#define EFI_MEMORY_WC           0x0000000000000002
#define EFI_MEMORY_WT           0x0000000000000004
#define EFI_MEMORY_WB           0x0000000000000008
#define EFI_MEMORY_UCE          0x0000000000000010  

// physical memory protection on range 
#define EFI_MEMORY_WP           0x0000000000001000
#define EFI_MEMORY_RP           0x0000000000002000
#define EFI_MEMORY_XP           0x0000000000004000

// range requires a runtime mapping
#define EFI_MEMORY_RUNTIME      0x8000000000000000
//
// International Language
//
typedef struct {
    uint32_t              type;             // Field size is 32 bits followed by 32 bit pad
    uint32_t              pad;
    efi_physical_addr_t physical_start;   // Field size is 64 bits
    efi_virtual_addr_t  virtual_start;    // Field size is 64 bits
    uint64_t              number_of_pages;  // Field size is 64 bits
    uint64_t              attribute;        // Field size is 64 bits
} efi_memory_descriptor_t;

typedef uint8_t   iso_639_2_t;
#define ISO_639_2_ENTRY_SIZE    3

#define EFI_PAGE_SIZE   4096
#define EFI_PAGE_MASK   0xFFF
#define EFI_PAGE_SHIFT  12

#define EFI_SIZE_TO_PAGES(a)  \
    ( ((a) >> EFI_PAGE_SHIFT) + ((a) & EFI_PAGE_MASK ? 1 : 0) )

#define EFI_OS_INDICATIONS_BOOT_TO_FW_UI        0x0000000000000001
#define EFI_OS_INDICATIONS_TIMESTAMP_REVOCATION 0x0000000000000002
#define EFI_OS_INDICATIONS_FILE_CAPSULE_DELIVERY_SUPPORTED \
                                                0x0000000000000004
#define EFI_OS_INDICATIONS_FMP_CAPSULE_SUPPORTED \
                                                0x0000000000000008
#define EFI_OS_INDICATIONS_CAPSULE_RESULT_VAR_SUPPORTED \
                                                0x0000000000000010

#define ALIGN(x) __attribute__((__aligned__(x)))

#endif // !TYPES_H
