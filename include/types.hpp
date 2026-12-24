/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef TYPES_H
#define TYPES_H

#define hide_copyright
#undef hide_copyright

namespace efi::types
{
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

#define CALL_FN(name, self, ...)                                               \
    efi::types::status (*name##_fn)(self * This, MAP_LIST(DECL, __VA_ARGS__)); \
    efi::types::status name(MAP_LIST(DECL, __VA_ARGS__))                       \
    {                                                                          \
        return name##_fn(this, MAP_LIST(ARG, __VA_ARGS__));                    \
    }
#define CALL_FN_NO_ARGS(name, self)               \
    efi::types::status (*name##_fn)(self * This); \
    efi::types::status name()                     \
    {                                             \
        return name##_fn(this);                   \
    }

typedef void *handle;
typedef void *event;

/// stdcall result
typedef s64 status;
/// EFI Logical Block Addressing
typedef u64 lba;
typedef u64 tpl;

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
    efi::types::u32 data1;
    /// TimeMid
    efi::types::u16 data2;
    /// TimeHighAndVersion
    efi::types::u16 data3;
    /// | ClockSeqHighAndReserved | ClockSeqLow | Node  |
    /// |--|--|--|
    /// |        0                |   1         | 2..7 |
    efi::types::u8 data4[8];
} guid;

typedef struct {
    efi::types::u16 year;
    efi::types::u8 month;
    efi::types::u8 day;
    efi::types::u8 hour;
    efi::types::u8 minute;
    efi::types::u8 second;
    efi::types::u8 pad1;
    /// 0 - 999,999,999
    efi::types::u32 nanosecond;
    /// -1440 to 1440 or 2047
    efi::types::u16 timezone;
    efi::types::u8 daylight;
    efi::types::u8 pad2;
} time;

#define EFIIME_DAYLIGHT_ADJUST 0x01
#define EFIIME_DAYLIGHT_IN 0x02

#define UNSPECIFIEDIMEZONE 0x07FF

template <class T> struct Flags {
    efi::types::u64 value = 0;

    constexpr Flags() = default;
    constexpr Flags(T flag)
        : value(static_cast<efi::types::u64>(flag))
    {
    }

    explicit constexpr operator efi::types::u64() const
    {
        return value;
    }

    constexpr Flags &operator|=(T flag)
    {
        value |= static_cast<efi::types::u64>(flag);
        return *this;
    }

    constexpr Flags &operator&=(T flag)
    {
        value &= static_cast<efi::types::u64>(flag);
        return *this;
    }

    constexpr Flags operator|(T flag) const
    {
        return Flags(value | static_cast<efi::types::u64>(flag), Raw{});
    }

    constexpr Flags operator&(T flag) const
    {
        return Flags(value & static_cast<efi::types::u64>(flag), Raw{});
    }

    struct Raw {};
    constexpr Flags(efi::types::u64 bits, Raw)
        : value(bits)
    {
    }
};
}
namespace efi::memory
{

/// Format
/// Byte.Byte.Byte.Byte
typedef struct {
    efi::types::u8 addr[4];
} ipv4_addr;

/// Short:Short:Short:Short:Short:Short:Short:Short
typedef struct {
    efi::types::u16 addr[8];
} ipv6_addr;

typedef struct {
    efi::types::u8 addr[32];
} mac_addr;

typedef struct {
    efi::types::u32 received_queueimeout_value;
    efi::types::u32 transmit_queueimeout_value;
    efi::types::u16 protocolype_filter;
    bool enable_unicast_receive;
    bool enable_multicast_receive;
    bool enable_broadcast_receive;
    bool enable_promiscuous_receive;
    bool flush_queues_on_reset;
    bool enable_receiveimestamps;
    bool disable_background_polling;
} managed_network_config_data;

typedef efi::types::u64 physical_addr;
typedef efi::types::u64 virtual_addr;

enum class allocate_type {
    ALLOCATE_ANY_PAGES,
    ALLOCATE_MAX_ADDRESS,
    ALLOCATE_ADDRESS,
    MAX_ALLOCATE_TYPE
};

enum class type {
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
    MAX_MEMORYYPE
};

enum class caching_type_bits : efi::types::u64 {
    UC = 0x0000000000000001,
    WC = 0x0000000000000002,
    WT = 0x0000000000000004,
    WB = 0x0000000000000008,
    UCE = 0x0000000000000010
};
// possible caching types for the memory range
#define MEMORY_UC 0x0000000000000001
#define MEMORY_WC 0x0000000000000002
#define MEMORY_WT 0x0000000000000004
#define MEMORY_WB 0x0000000000000008
#define MEMORY_UCE 0x0000000000000010

enum class protection_bits : efi::types::u64 {
    WRITE = 0x0000000000001000,
    READ = 0x0000000000002000,
    EXECUTE = 0x0000000000008000
};
// physical memory protection on range
#define MEMORY_WP 0x0000000000001000
#define MEMORY_RP 0x0000000000002000
#define MEMORY_XP 0x0000000000004000

// range requires a runtime mapping
#define MEMORY_RUNTIME 0x8000000000000000
//
// International Language
//
typedef struct {
    efi::types::u32 type;
    efi::types::u32 pad;
    physical_addr physical_start;
    virtual_addr virtual_start;
    efi::types::u64 number_of_pages;
    efi::types::u64 attribute;
} descriptor;

typedef efi::types::u8 iso_639_2_t;
#define ISO_639_2_ENTRY_SIZE 3

#define PAGE_SIZE 4096
#define PAGE_MASK 0xFFF
#define PAGE_SHIFT 12

#define SIZE_TO_PAGES(a) (((a) >> PAGE_SHIFT) + ((a) & PAGE_MASK ? 1 : 0))

#define ALIGN(x) __attribute__((__aligned__(x)))
}

namespace efi
{
enum class os_indications_bits : types::u64 {
    booto_fw_ui = 0x0000000000000001,
    timestamp_revocation = 0x0000000000000002,
    file_capsule_delivery_supported = 0x0000000000000004,
    fmp_capsule_supported = 0x0000000000000008,
    capsule_result_var_supported = 0x0000000000000010
};
using os_indications = types::Flags<os_indications_bits>;
}

#endif // !TYPES_H
