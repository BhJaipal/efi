/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef API_H
#define API_H

#define hide_copyright
#undef hide_copyright

#include "types.hpp"
#include "devpath.hpp"
#include "con.hpp"

namespace efi
{
using namespace types;

#define BAD_POINTER 0xFBFBFBFBFBFBFBFB
#define MAX_ADDRESS 0xFFFFFFFFFFFFFFFF
#define BREAKPOINT() \
    while (true)     \
        ; // Make it hang on Bios[Dbg]32

#define MIN_ALIGNMENT_SIZE 4

#define ALIGN_VARIABLE(value, adjustment)                               \
    (efi::types::u64) adjustment = 0;                                   \
    if ((efi::types::u64)value % MIN_ALIGNMENT_SIZE)                    \
        (efi::types::u64)                                               \
            adjustment = MIN_ALIGNMENT_SIZE -                           \
                         ((efi::types::u64)value % MIN_ALIGNMENT_SIZE); \
    value = (efi::types::u64)value + (efi::types::u64)adjustment

struct system_table;

// EFI Memory
#undef NextMemoryDescriptor
#define NextMemoryDescriptor(Ptr, Size) \
    ((memory::descriptor *)(((efi::types::u8 *)Ptr) + Size))

#define OPTIONAL_PTR 0x00000001
#define INTERNAL_FNC 0x00000002 // Pointer to internal runtime fnc
#define INTERNAL_PTR 0x00000004 // Pointer to internal runtime data

#define CAPSULE_FLAGS_PERSIST_ACROSS_RESET 0x00010000
#define CAPSULE_FLAGS_POPULATE_SYSTEM_TABLE 0x00020000
#define CAPSULE_FLAGS_INITIATE_RESET 0x00040000

// EFI Events
#define EVT_TIMER 0x80000000
#define EVT_RUNTIME 0x40000000
#define EVT_RUNTIME_CONTEXT 0x20000000

#define EVT_NOTIFY_WAIT 0x00000100
#define EVT_NOTIFY_SIGNAL 0x00000200

#define EVT_SIGNAL_EXIT_BOOT_SERVICES 0x00000201
#define EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE 0x60000202

#define EVT_SIGNAL_MASK 0x000000FF
#define EVT_SIGNAL_MAX 4

#define EVENT_TIMER EVT_TIMER
#define EVENT_RUNTIME EVT_RUNTIME
#define EVENT_RUNTIME_CONTEXT EVT_RUNTIME_CONTEXT
#define EVENT_NOTIFY_WAIT EVT_NOTIFY_WAIT
#define EVENT_NOTIFY_SIGNAL EVT_NOTIFY_SIGNAL
#define EVENT_SIGNAL_EXIT_BOOT_SERVICES EVT_SIGNAL_EXIT_BOOT_SERVICES
#define EVENT_SIGNAL_VIRTUAL_ADDRESS_CHANGE EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE
#define EVENT_SIGNAL_MASK EVT_SIGNAL_MASK
#define EVENT_SIGNAL_MAX EVT_SIGNAL_MAX

// Task priority level
#define TPL_APPLICATION 4
#define TPL_CALLBACK 8
#define TPL_NOTIFY 16
#define TPL_HIGH_LEVEL 31

// EFI platform varibles
#define GLOBAL_VARIABLE           \
    { 0x8BE4DF61, 0x93CA, 0x11d2, \
        { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C } }

// Variable attributes
#define VARIABLE_NON_VOLATILE 0x00000001
#define VARIABLE_BOOTSERVICE_ACCESS 0x00000002
#define VARIABLE_RUNTIME_ACCESS 0x00000004
#define VARIABLE_HARDWARE_ERROR_RECORD 0x00000008
#define VARIABLE_AUTHENTICATED_WRITE_ACCESS 0x00000010
#define VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS 0x00000020
#define VARIABLE_APPEND_WRITE 0x00000040

// Variable size limitation
#define MAXIMUM_VARIABLE_SIZE 1024

// PE32+ Subsystem type for EFI images

#if !defined(IMAGE_SUBSYSTEM_APPLICATION)
#define IMAGE_SUBSYSTEM_APPLICATION 10
#define IMAGE_SUBSYSTEM_BOOT_SERVICE_DRIVER 11
#define IMAGE_SUBSYSTEM_RUNTIME_DRIVER 12
#endif

// PE32+ Machine type for EFI images

#if !defined(IMAGE_MACHINE_IA32)
#define IMAGE_MACHINE_IA32 0x014c
#endif

#if !defined(IMAGE_MACHINE_IA64)
#define IMAGE_MACHINE_IA64 0x0200
#endif

#if !defined(IMAGE_MACHINE_EBC)
#define IMAGE_MACHINE_EBC 0x0EBC
#endif

#if !defined(IMAGE_MACHINE_X64)
#define IMAGE_MACHINE_X64 0x8664
#endif

#if !defined(IMAGE_MACHINE_ARMTHUMB_MIXED)
#define IMAGE_MACHINE_ARMTHUMB_MIXED 0x01C2
#endif

#if !defined(IMAGE_MACHINE_AARCH64)
#define IMAGE_MACHINE_AARCH64 0xAA64
#endif

#if !defined(IMAGE_MACHINE_RISCV32)
#define IMAGE_MACHINE_RISCV32 0x5032
#endif

#if !defined(IMAGE_MACHINE_RISCV64)
#define IMAGE_MACHINE_RISCV64 0x5064
#endif

#if !defined(IMAGE_MACHINE_RISCV128)
#define IMAGE_MACHINE_RISCV128 0x5128
#endif

// EFI open protocol options

#define OPEN_PROTOCOL_BY_HANDLE_PROTOCOL 0x00000001
#define OPEN_PROTOCOL_GET_PROTOCOL 0x00000002
#define OPEN_PROTOCOL_TEST_PROTOCOL 0x00000004
#define OPEN_PROTOCOL_BY_CHILD_CONTROLLER 0x00000008
#define OPEN_PROTOCOL_BY_DRIVER 0x00000010
#define OPEN_PROTOCOL_EXCLUSIVE 0x00000020

// Image Entry prototype

typedef status (*image_entry_point)(
    input handle image_handle, input struct system_table *system_table);

// event notify
typedef void (*event_notify)(input types::event event, input void *context);

/// Options

enum class timer_delay { CANCEL, PERIODIC, RELATIVE, TYPE_MAX };

enum class locate_search_type { ALL_HANDLES, BY_REGISTER_NOTIFY, BY_PROTOCOL };

enum class reset_type { COLD, WARM, SHUTDOWN };

// Protocol handler options
enum class interface_type { NATIVE, PCODE };

struct capsule_block_descriptor {
    u64 length;
    union {
        memory::physical_addr data_block;
        memory::physical_addr continuation_pointer;
    } group;
};

struct capsule_header {
    guid capsule_guid;
    u32 header_size;
    u32 flags;
    u32 capsule_image_size;
};

struct open_protocol_information_entry {
    handle agent_handle;
    handle controller_handle;
    u32 attributes;
    u32 open_count;
};

// EFI Time
struct time_capabilities {
    u32 resolution; // 1e-6 parts per million
    u32 accuracy; // hertz
    bool sets_to_zero; // Set clears sub-second time
};

// Standard EFI table header

struct table_header {
    u64 signature;
    u32 revision;
    u32 header_size;
    u32 CRC32;
    u32 reserved;
};

// EFI Runtime Serivces Table

#define RUNTIME_SERVICES_SIGNATURE 0x56524553544e5552
#define RUNTIME_SERVICES_REVISION \
    (SPECIFICATION_MAJOR_REVISION << 16) | (SPECIFICATION_MINOR_REVISION)

struct runtime_services {
    table_header header;

    // Time services
    struct {
        status (*get_time)(output types::time *time,
            output time_capabilities *capabilities optional);

        status (*set_time)(input types::time *time);

        status (*get_wakeup_time)(output bool *enabled, output bool *pending,
            output types::time *time);

        status (*set_wakeup_time)(
            input bool enable, input types::time *time optional);
    } time;

    // Virtual memory services
    status (*set_virtual_address_map)(input u64 memory_map_size,
        input u64 descriptor_size, input u32 descriptor_version,
        input memory::descriptor *virtual_map);

    status (*convert_pointer)(
        input u64 debug_disposition, input output void **address);

    // Variable serviers
    struct {
        status (*get_variable)(input s16 *variable_name,
            input guid *vendor_guid, output u32 *attributes optional,
            input output u64 *data_size, output void *data);

        status (*get_next_variable_name)(input output u64 *variable_name_size,
            input output s16 *variable_name, input output guid *vendor_guid);

        status (*set_variable)(input s16 *variable_name,
            input guid *vendor_guid, input u32 attributes, input u64 data_size,
            input void *data);
    } variable;

    // Misc
    status (*get_next_high_monotonic_count)(output u32 *high_count);

    status (*reset_system)(input reset_type reset_type,
        input status reset_status, input u64 data_size,
        input s16 *reset_data optional);

    status (*update_capsule)(input capsule_header **capsule_header_array,
        input u64 capsule_count,
        input memory::physical_addr scatter_gather_list optional);

    status (*query_capsule_capabilities)(
        input capsule_header **capsule_header_array, input u64 capsule_count,
        output u64 *maximum_capsule_size, output reset_type *reset_type);

    status (*query_variable_info)(input u32 attributes,
        output u64 *maximum_variable_storage_size,
        output u64 *remaining_variable_storage_size,
        output u64 *maximum_variable_size);
};

// EFI Boot Services Table

#define BOOT_SERVICES_SIGNATURE 0x56524553544f4f42
#define BOOT_SERVICES_REVISION \
    (SPECIFICATION_MAJOR_REVISION << 16) | (SPECIFICATION_MINOR_REVISION)

struct boot_services {
    table_header header;

    // Task priority functions
    tpl (*raise_tpl)(input tpl new_tpl);
    void (*restore_tpl)(input tpl old_tpl);

    // Memory functions
    struct {
        status (*allocate_pages)(input memory::allocate_type type,
            input memory::type memory_type, input u64 no_pages,
            output memory::physical_addr *memory);

        status (*free_pages)(
            input memory::physical_addr memory, input u64 no_pages);

        status (*get_memory_map)(input output u64 *memory_map_size,
            input output memory::descriptor *memory_map, output u64 *map_key,
            output u64 *descriptor_size, output u32 *descriptor_version);

        status (*allocate_pool)(
            input memory::type pool_type, input u64 size, output void **buffer);

        status (*free_pool)(input void *buffer);
    } memory;

    // Event & timer functions
    struct {
        status (*create_event)(input u32 type, input tpl notify_tpl,
            input event_notify notify_function, input void *notify_context,
            output types::event *event);

        status (*set_timer)(input types::event event, input timer_delay type,
            input u64 trigger_time);

        status (*wait_for_event)(input u64 number_of_events,
            input types::event *event, output u64 *index);

        status (*signal_event)(input types::event event);
        status (*close_event)(input types::event event);
        status (*check_event)(input types::event event);
    } event;

    // Protocol handler functions
    struct {
        status (*install_protocol_interface)(input output handle *handle,
            input guid *protocol, input interface_type interface_type,
            input void *interface);

        status (*reinstall_protocol_interface)(input handle handle,
            input guid *protocol, input void *old_interface,
            input void *new_interface);

        status (*uninstall_protocol_interface)(
            input handle handle, input guid *protocol, input void *interface);

        status (*handle_protocol)(
            input handle handle, input guid *protocol, output void **interface);

        status (*pc_handle_protocol)(
            input handle handle, input guid *protocol, output void **interface);

        status (*register_protocol_notify)(input guid *protocol,
            input types::event event, output void **registration);

        status (*locate_handle)(input locate_search_type search_type,
            input guid *protocol optional, input void *search_key optional,
            input output u64 *buffer_size, output handle *buffer);

        status (*locate_device_path)(input guid *protocol,
            input output device_path **device_path, output handle *device);

        status (*install_configuration_table)(
            input guid *guid, input void *table);
    } protocol_handle;

    // Image functions
    struct {
        status (*load_image)(input bool boot_policy,
            input handle parent_image_handle, input device_path *file_path,
            input void *source_buffer optional, input u64 source_size,
            output handle *image_handle);

        status (*start_image)(input handle image_handle,
            output u64 *exit_data_size, output s16 **exit_data optional);

        status (*exit)(input handle image_handle, input status exit_status,
            input u64 exit_data_size, input s16 *exit_data optional);

        status (*unload_image)(input handle image_handle);

        status (*exit_boot_services)(
            input handle image_handle, input u64 map_key);
    } image;

    // Misc functions
    status (*get_next_monotonic_count)(output u64 *count);
    status (*stall)(input u64 microseconds);
    status (*set_watchdog_timer)(input u64 timeout, input u64 watchdog_code,
        input u64 data_size, input s16 *watchdog_data optional);

    // DriverSupport Services
    status (*connect_controller)(input handle controller_handle,
        input handle *driver_image_handle optional,
        input device_path *remaining_device_path optional,
        input bool recursive);
    status (*disconnect_controller)(input handle controller_handle,
        input handle driver_image_handle optional,
        input handle child_handle optional);

    // Open and Close Protocol Services
    status (*open_protocol)(input types::handle handle, input guid *protocol,
        output void **interface optional, input types::handle agent_handle,
        input types::handle controller_handle, input u32 attributes);

    status (*close_protocol)(input handle handle, input guid *protocol,
        input types::handle agent_handle,
        input types::handle controller_handle);

    status (*open_protocol_information)(input handle handle,
        input guid *protocol,
        output open_protocol_information_entry **entry_buffer,
        output u64 *entry_count);

    // Library Services
    status (*protocols_per_handle)(input handle handle,
        output guid ***protocol_buffer, output u64 *protocol_buffer_count);
    status (*locate_handle_buffer)(input locate_search_type searchType,
        input guid *protocol optional, input void *search_key optional,
        input output u64 *no_handles, output handle **buffer);
    status (*locate_protocol)(input guid *protocol,
        input void *registration optional, output void **interface);

    status (*install_multiple_protocol_interfaces)(
        input output handle *handle, ...);

    status (*uninstall_multiple_protocol_interfaces)(
        input output handle *handle, ...);

    // 32-bit CRC Services
    status (*calculate_crc32)(
        input void *data, input u64 data_size, output u32 *crc32);

    // Misc Services
    status (*copy_mem)(
        input void *destination, input void *source, input u64 length);
    status (*set_mem)(input void *buffer, input u64 size, input u8 value);
    status (*create_event_ex)(input u32 type, input tpl notify_tpl,
        input event_notify notify_function optional,
        input const void *notify_context optional,
        input const guid *event_group optional, output types::event *event);
};

// EFI Configuration Table and GUID definitions

#define MPS_TABLE_GUID            \
    { 0xeb9d2d2f, 0x2d88, 0x11d3, \
        { 0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }

#define ACPI_TABLE_GUID           \
    { 0xeb9d2d30, 0x2d88, 0x11d3, \
        { 0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }

#define ACPI_20_TABLE_GUID        \
    { 0x8868e871, 0xe4f1, 0x11d3, \
        { 0xbc, 0x22, 0x0, 0x80, 0xc7, 0x3c, 0x88, 0x81 } }

#define SMBIOS_TABLE_GUID         \
    { 0xeb9d2d31, 0x2d88, 0x11d3, \
        { 0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }

#define SMBIOS3_TABLE_GUID        \
    { 0xf2fd1544, 0x9794, 0x4a2c, \
        { 0x99, 0x2e, 0xe5, 0xbb, 0xcf, 0x20, 0xe3, 0x94 } }

#define SAL_SYSTEM_TABLE_GUID     \
    { 0xeb9d2d32, 0x2d88, 0x11d3, \
        { 0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }

#define DTB_TABLE_GUID            \
    { 0xb1b621d5, 0xf19c, 0x41a5, \
        { 0x83, 0x0b, 0xd9, 0x15, 0x2c, 0x69, 0xaa, 0xe0 } }

struct configuration_table {
    guid vendor_guid;
    void *vendor_table;
};

#define SYSTEM_TABLE_SIGNATURE 0x5453595320494249
#define SYSTEM_TABLE_REVISION \
    (SPECIFICATION_MAJOR_REVISION << 16) | (SPECIFICATION_MINOR_REVISION)

struct system_table {
    table_header header;

    s16 *firmware_vendor;
    u32 firmware_revision;
    u32 __padding;

    handle console_in_handle;
    simple_input_interface *cin;

    handle console_out_handle;
    simple_text_output_interface *cout;

    handle standard_error_handle;
    simple_text_output_interface *stderr;

    runtime_services *runtime_services;
    boot_services *boot_services;

    u64 number_of_table_entries;
    configuration_table *configuration_table;
};
}
#endif // !API_H
