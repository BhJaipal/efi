/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef TYPES_H
#define TYPES_H

#define hide_copyright
#undef hide_copyright

#include "kernel/stdint.h"

#define STRUCT(NAME, ...) typedef struct NAME __VA_ARGS__;
#define DECL(pair) DECL_I pair
#define DECL_I(type, name) type name

#define ARG(pair) ARG_I pair
#define ARG_I(type, name) name

#define MAP_1(m, a) m(a)
#define MAP_2(m, a, b) m(a), m(b)
#define MAP_3(m, a, b, c) m(a), m(b), m(c)
#define MAP_4(m, a, b, c, d) m(a), m(b), m(c), m(d)
#define MAP_5(m, a, b, c, d, e) m(a), m(b), m(c), m(d), m(e)
#define MAP_6(m, a, b, c, d, e, f) m(a), m(b), m(c), m(d), m(e), m(f)

#define MAP_SELECT(_0, _1, _2, _3, _4, _5, _6, NAME, ...) NAME
#define MAP_LIST(m, ...)                                                  \
    MAP_SELECT(0, __VA_ARGS__, MAP_6, MAP_5, MAP_4, MAP_3, MAP_2, MAP_1)( \
        m, __VA_ARGS__)

#define CALL_FN(name, self, ...)                                       \
    efi_status (*name##_fn)(self * This, MAP_LIST(DECL, __VA_ARGS__)); \
    efi_status name(MAP_LIST(DECL, __VA_ARGS__))                       \
    {                                                                  \
        return name##_fn(this, MAP_LIST(ARG, __VA_ARGS__));            \
    }
#define CALL_FN_NO_ARGS(name, self)       \
    efi_status (*name##_fn)(self * This); \
    efi_status name()                     \
    {                                     \
        return name##_fn(this);           \
    }

typedef void *efi_handle_t;
typedef void *efi_event_t;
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
    uint32_t data1;
    /// TimeMid
    uint16_t data2;
    /// TimeHighAndVersion
    uint16_t data3;
    /// | ClockSeqHighAndReserved | ClockSeqLow | Node  |
    /// |--|--|--|
    /// |        0                |   1         | 2..7 |
    uint8_t data4[8];
} efi_guid_t;

typedef struct {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t pad1;
    /// 0 - 999,999,999
    uint32_t nanosecond;
    /// -1440 to 1440 or 2047
    uint16_t timezone;
    uint8_t daylight;
    uint8_t pad2;
} efi_time_t;

#define EFI_TIME_DAYLIGHT_ADJUST 0x01
#define EFI_TIME_DAYLIGHT_IN 0x02

#define EFI_UNSPECIFIED_TIMEZONE 0x07FF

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

enum class efi_allocate_type_t {
    ALLOCATE_ANY_PAGES,
    ALLOCATE_MAX_ADDRESS,
    ALLOCATE_ADDRESS,
    MAX_ALLOCATE_TYPE
};

enum class efi_memory_type_t {
    RESERVED_MEMORY_TYPE,
    LOADER_CODE,
    LOADER_DATA,
    BOOT_SERVICES_CODE,
    BOOT_SERVICES_DATA,
    RUNTIME_SERVICES_CODE,
    RUNTIME_SERVICES_DATA,
    CONVENTIONAL_MEMORY,
    UNUSABLE_MEMORY,
    ACPI_RECLAIM_MEMORY,
    ACPI_MEMORY_NVS,
    MEMORY_MAPPED_IO,
    MEMORY_MAPPED_IO_PORT_SPACE,
    PAL_CODE,
    MAX_MEMORY_TYPE
};

enum class caching_type_bits : uint64_t {
    UC = 0x0000000000000001,
    WC = 0x0000000000000002,
    WT = 0x0000000000000004,
    WB = 0x0000000000000008,
    UCE = 0x0000000000000010
};
// possible caching types for the memory range
#define EFI_MEMORY_UC 0x0000000000000001
#define EFI_MEMORY_WC 0x0000000000000002
#define EFI_MEMORY_WT 0x0000000000000004
#define EFI_MEMORY_WB 0x0000000000000008
#define EFI_MEMORY_UCE 0x0000000000000010

enum class memory_protection_bits : uint64_t {
    WRITE = 0x0000000000001000,
    READ = 0x0000000000002000,
    EXECUTE = 0x0000000000008000
};
// physical memory protection on range
#define EFI_MEMORY_WP 0x0000000000001000
#define EFI_MEMORY_RP 0x0000000000002000
#define EFI_MEMORY_XP 0x0000000000004000

// range requires a runtime mapping
#define EFI_MEMORY_RUNTIME 0x8000000000000000
//
// International Language
//
typedef struct {
    uint32_t type;
    uint32_t pad;
    efi_physical_addr_t physical_start;
    efi_virtual_addr_t virtual_start;
    uint64_t number_of_pages;
    uint64_t attribute;
} efi_memory_descriptor_t;

typedef uint8_t iso_639_2_t;
#define ISO_639_2_ENTRY_SIZE 3

#define EFI_PAGE_SIZE 4096
#define EFI_PAGE_MASK 0xFFF
#define EFI_PAGE_SHIFT 12

#define EFI_SIZE_TO_PAGES(a) \
    (((a) >> EFI_PAGE_SHIFT) + ((a) & EFI_PAGE_MASK ? 1 : 0))

template <class T> struct Flags {
    uint64_t value = 0;

    constexpr Flags() = default;
    constexpr Flags(T flag)
        : value(static_cast<uint64_t>(flag))
    {
    }

    explicit constexpr operator uint64_t() const
    {
        return value;
    }

    constexpr Flags &operator|=(T flag)
    {
        value |= static_cast<uint64_t>(flag);
        return *this;
    }

    constexpr Flags &operator&=(T flag)
    {
        value &= static_cast<uint64_t>(flag);
        return *this;
    }

    constexpr Flags operator|(T flag) const
    {
        return Flags(value | static_cast<uint64_t>(flag), Raw{});
    }

    constexpr Flags operator&(T flag) const
    {
        return Flags(value & static_cast<uint64_t>(flag), Raw{});
    }

    struct Raw {};
    constexpr Flags(uint64_t bits, Raw)
        : value(bits)
    {
    }
};

enum class os_indications_bits : uint64_t {
    boot_to_fw_ui = 0x0000000000000001,
    timestamp_revocation = 0x0000000000000002,
    file_capsule_delivery_supported = 0x0000000000000004,
    fmp_capsule_supported = 0x0000000000000008,
    capsule_result_var_supported = 0x0000000000000010
};
using os_indications = Flags<os_indications_bits>;

#define ALIGN(x) __attribute__((__aligned__(x)))

#endif // !TYPES_H
