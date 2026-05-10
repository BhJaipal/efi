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

#ifndef API_H
#define API_H

#define hide_copyright
#undef hide_copyright

#include "types.h"
#include "devpath.h"
#include "con.h"

#define BAD_POINTER         0xFBFBFBFBFBFBFBFB
#define MAX_ADDRESS         0xFFFFFFFFFFFFFFFF
#define BREAKPOINT()        while (true);    // Make it hang on Bios[Dbg]32

#define MIN_ALIGNMENT_SIZE  4

#define ALIGN_VARIABLE(value, adjustment) \
            (uint64_t)adjustment = 0; \
            if((uint64_t)value % MIN_ALIGNMENT_SIZE) \
                (uint64_t)adjustment = MIN_ALIGNMENT_SIZE - ((uint64)value % MIN_ALIGNMENT_SIZE); \
            value = (uint64_t)value + (uint64)adjustment

struct efi_system_table_t;

// EFI Memory
#undef NextMemoryDescriptor
#define NextMemoryDescriptor(Ptr,Size)  ((efi_memory_descriptor_t *) (((uint8_t *) Ptr) + Size))


#define EFI_OPTIONAL_PTR            0x00000001
#define EFI_INTERNAL_FNC            0x00000002      // Pointer to internal runtime fnc
#define EFI_INTERNAL_PTR            0x00000004      // Pointer to internal runtime data


#define CAPSULE_FLAGS_PERSIST_ACROSS_RESET    0x00010000
#define CAPSULE_FLAGS_POPULATE_SYSTEM_TABLE   0x00020000
#define CAPSULE_FLAGS_INITIATE_RESET          0x00040000


// EFI Events
#define EVT_TIMER                           0x80000000
#define EVT_RUNTIME                         0x40000000
#define EVT_RUNTIME_CONTEXT                 0x20000000

#define EVT_NOTIFY_WAIT                     0x00000100
#define EVT_NOTIFY_SIGNAL                   0x00000200

#define EVT_SIGNAL_EXIT_BOOT_SERVICES       0x00000201
#define EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE   0x60000202

#define EVT_EFI_SIGNAL_MASK                 0x000000FF
#define EVT_EFI_SIGNAL_MAX                  4

#define EFI_EVENT_TIMER                         EVT_TIMER
#define EFI_EVENT_RUNTIME                       EVT_RUNTIME
#define EFI_EVENT_RUNTIME_CONTEXT               EVT_RUNTIME_CONTEXT
#define EFI_EVENT_NOTIFY_WAIT                   EVT_NOTIFY_WAIT
#define EFI_EVENT_NOTIFY_SIGNAL                 EVT_NOTIFY_SIGNAL
#define EFI_EVENT_SIGNAL_EXIT_BOOT_SERVICES     EVT_SIGNAL_EXIT_BOOT_SERVICES
#define EFI_EVENT_SIGNAL_VIRTUAL_ADDRESS_CHANGE EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE
#define EFI_EVENT_EFI_SIGNAL_MASK               EVT_EFI_SIGNAL_MASK
#define EFI_EVENT_EFI_SIGNAL_MAX                EVT_EFI_SIGNAL_MAX

// Task priority level
#define TPL_APPLICATION       4
#define TPL_CALLBACK          8
#define TPL_NOTIFY           16
#define TPL_HIGH_LEVEL       31
#define EFI_TPL_APPLICATION  TPL_APPLICATION
#define EFI_TPL_CALLBACK     TPL_CALLBACK
#define EFI_TPL_NOTIFY       TPL_NOTIFY
#define EFI_TPL_HIGH_LEVEL   TPL_HIGH_LEVEL

// EFI platform varibles
#define EFI_GLOBAL_VARIABLE     \
    { 0x8BE4DF61, 0x93CA, 0x11d2, {0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C} }

// Variable attributes
#define EFI_VARIABLE_NON_VOLATILE                          0x00000001
#define EFI_VARIABLE_BOOTSERVICE_ACCESS                    0x00000002
#define EFI_VARIABLE_RUNTIME_ACCESS                        0x00000004
#define EFI_VARIABLE_HARDWARE_ERROR_RECORD                 0x00000008
#define EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS            0x00000010
#define EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS 0x00000020
#define EFI_VARIABLE_APPEND_WRITE                          0x00000040

// Variable size limitation
#define EFI_MAXIMUM_VARIABLE_SIZE           1024

// PE32+ Subsystem type for EFI images

#if !defined(IMAGE_SUBSYSTEM_EFI_APPLICATION)
#define IMAGE_SUBSYSTEM_EFI_APPLICATION             10
#define IMAGE_SUBSYSTEM_EFI_BOOT_SERVICE_DRIVER     11
#define IMAGE_SUBSYSTEM_EFI_RUNTIME_DRIVER          12
#endif

// PE32+ Machine type for EFI images

#if !defined(EFI_IMAGE_MACHINE_IA32)
#define EFI_IMAGE_MACHINE_IA32      0x014c
#endif

#if !defined(EFI_IMAGE_MACHINE_IA64)
#define EFI_IMAGE_MACHINE_IA64      0x0200
#endif

#if !defined(EFI_IMAGE_MACHINE_EBC)
#define EFI_IMAGE_MACHINE_EBC      0x0EBC
#endif

#if !defined(EFI_IMAGE_MACHINE_X64)
#define EFI_IMAGE_MACHINE_X64       0x8664
#endif

#if !defined(EFI_IMAGE_MACHINE_ARMTHUMB_MIXED)
#define EFI_IMAGE_MACHINE_ARMTHUMB_MIXED 0x01C2
#endif

#if !defined(EFI_IMAGE_MACHINE_AARCH64)
#define EFI_IMAGE_MACHINE_AARCH64   0xAA64
#endif

#if !defined(EFI_IMAGE_MACHINE_RISCV32)
#define EFI_IMAGE_MACHINE_RISCV32   0x5032
#endif

#if !defined(EFI_IMAGE_MACHINE_RISCV64)
#define EFI_IMAGE_MACHINE_RISCV64   0x5064
#endif

#if !defined(EFI_IMAGE_MACHINE_RISCV128)
#define EFI_IMAGE_MACHINE_RISCV128  0x5128
#endif

// EFI open protocol options

#define EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL  0x00000001
#define EFI_OPEN_PROTOCOL_GET_PROTOCOL        0x00000002
#define EFI_OPEN_PROTOCOL_TEST_PROTOCOL       0x00000004
#define EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER 0x00000008
#define EFI_OPEN_PROTOCOL_BY_DRIVER           0x00000010
#define EFI_OPEN_PROTOCOL_EXCLUSIVE           0x00000020

// Image Entry prototype

typedef 
efi_status
(*efi_image_entry_point_t) (
    input efi_handle_t              image_handle,
    input struct efi_system_table_t *system_table
    );

// event notify
typedef
void
(*efi_event_notify_t) (
    input efi_event_t   event,
    input void          *context
    );

/// Options

typedef enum {
    TIMER_CANCEL,
    TIMER_PERIODIC,
    TIMER_RELATIVE,
    TIMER_TYPE_MAX
} efi_timer_delay_t;

typedef enum {
    ALL_HANDLES,
    BY_REGISTER_NOTIFY,
    BY_PROTOCOL
} efi_locate_search_type_t;

typedef enum {
    EFI_RESET_COLD,
    EFI_RESET_WARM,
    EFI_RESET_SHUTDOWN
} efi_reset_type_t;

// Protocol handler options
typedef enum {
    EFI_NATIVE_INTERFACE,
    EFI_PCODE_INTERFACE
} efi_interface_type_t;

typedef struct {
    uint64_t                     length;
    union {
        efi_physical_addr_t    data_block;
		efi_physical_addr_t    continuation_pointer;
    } group;
} efi_capsule_block_descriptor_t;

typedef struct {
    efi_guid_t          capsule_guid;
    uint32_t              header_size;
    uint32_t              flags;
    uint32_t              capsule_image_size;
} efi_capsule_header_t;

typedef struct {
    efi_handle_t    agent_handle;
    efi_handle_t    controller_handle;
    uint32_t          attributes;
    uint32_t          open_count;
} efi_open_protocol_information_entry_t;

// EFI Time
typedef struct {
        uint32_t  resolution;     // 1e-6 parts per million
        uint32_t  accuracy;       // hertz
        bool    sets_to_zero;     // Set clears sub-second time
} efi_time_capabilities_t;

// Standard EFI table header

typedef struct {
    uint64_t  signature;
    uint32_t  revision;
    uint32_t  header_size;
    uint32_t  CRC32;
    uint32_t  reserved;
} efi_table_header_t;

// EFI Runtime Serivces Table

#define EFI_RUNTIME_SERVICES_SIGNATURE  0x56524553544e5552
#define EFI_RUNTIME_SERVICES_REVISION   (EFI_SPECIFICATION_MAJOR_REVISION<<16) | (EFI_SPECIFICATION_MINOR_REVISION)

STRUCT(efi_runtime_services_t, efi_runtime_services_t);
struct efi_runtime_services_t {
	efi_table_header_t                header;

	// Time services
	struct {
		efi_status (*get_time) (
			output efi_time_t                    *time,
			output efi_time_capabilities_t       *capabilities optional
			);

		efi_status (*set_time) (
			input efi_time_t *time
			);

		efi_status (*get_wakeup_time) (
			output bool         *enabled,
			output bool         *pending,
			output efi_time_t   *time
			);

		efi_status (*set_wakeup_time) (
			input bool         enable,
			input efi_time_t   *time optional
			);
	} time;

	// Virtual memory services
	efi_status (*set_virtual_address_map) (
		input uint64_t                    memory_map_size,
		input uint64_t                    descriptor_size,
		input uint32_t                    descriptor_version,
		input efi_memory_descriptor_t   *virtual_map
		);

	efi_status (*convert_pointer) (
		input uint64_t        debug_disposition,
		input output void   **address
		);

	// Variable serviers
	struct {
		efi_status (*get_variable) (
			input sint16_t        *variable_name,
			input efi_guid_t    *vendor_guid,
			output uint32_t       *attributes optional,
			input output uint64_t *data_size,
			output void         *data
			);

		efi_status (*get_next_variable_name) (
			input output uint64_t       *variable_name_size,
			input output sint16_t       *variable_name,
			input output efi_guid_t   *vendor_guid
			);

		efi_status (*set_variable) (
			input sint16_t        *variable_name,
			input efi_guid_t    *vendor_guid,
			input uint32_t        attributes,
			input uint64_t        data_size,
			input void          *data
			);
	} variable;

    // Misc
    efi_status (*get_next_high_monotonic_count) (output uint32_t *high_count);

    efi_status (*reset_system) (
		input efi_reset_type_t  reset_type,
		input efi_status        reset_status,
		input uint64_t            data_size,
		input sint16_t            *reset_data optional
		);

    efi_status (*update_capsule) (
		input efi_capsule_header_t  **capsule_header_array,
		input uint64_t                capsule_count,
		input efi_physical_addr_t   scatter_gather_list optional
		);

    efi_status (*query_capsule_capabilities) (
		input  efi_capsule_header_t     **capsule_header_array,
		input  uint64_t                   capsule_count,
		output uint64_t                   *maximum_capsule_size,
		output efi_reset_type_t         *reset_type
		);

    efi_status (*query_variable_info) (
		input  uint32_t       mttributes,
		output uint64_t       *maximum_variable_storage_size,
		output uint64_t       *remaining_variable_storage_size,
		output uint64_t       *maximum_variable_size
		);
};

// EFI Boot Services Table

#define EFI_BOOT_SERVICES_SIGNATURE     0x56524553544f4f42
#define EFI_BOOT_SERVICES_REVISION      (EFI_SPECIFICATION_MAJOR_REVISION<<16) | (EFI_SPECIFICATION_MINOR_REVISION)

STRUCT(efi_boot_services_t, efi_boot_services_t);
struct efi_boot_services_t {
    efi_table_header_t              header;

	// Task priority functions
    efi_tpl_t (*raise_tpl) (input efi_tpl_t  new_tpl);
    void    (*restore_tpl) (input efi_tpl_t  old_tpl);

	// Memory functions
	struct {
		efi_status (*allocate_pages) (
			input efi_allocate_type_t   type,
			input efi_memory_type_t     memory_type,
			input uint64_t                no_pages,
			output efi_physical_addr_t  *memory
			);

		efi_status (*free_pages) (
			input efi_physical_addr_t  memory,
			input uint64_t               no_pages
			);

		efi_status (*get_memory_map) (
			input output uint64_t                     *memory_map_size,
			input output efi_memory_descriptor_t    *memory_map,
			output uint64_t                           *map_key,
			output uint64_t                           *descriptor_size,
			output uint32_t                           *descriptor_version
			);

		efi_status (*allocate_pool) (
			input efi_memory_type_t pool_type,
			input uint64_t            size,
			output void             **buffer
			);

		efi_status (*free_pool) (
			input void  *buffer
			);
	} memory;

	// Event & timer functions
	struct {
		efi_status (*create_event) (
			input uint32_t                type,
			input efi_tpl_t             notify_tpl,
			input efi_event_notify_t    notify_function,
			input void                  *notify_context,
			output efi_event_t          *event
			);

		efi_status (*set_timer) (
			input efi_event_t       event,
			input efi_timer_delay_t type,
			input uint64_t            trigger_time
			);

		efi_status (*wait_for_event) (
			input uint64_t            number_of_events,
			input efi_event_t       *event,
			output uint64_t           *index
			);

		efi_status (*signal_event) (input efi_event_t event);
		efi_status (*close_event)  (input efi_event_t event);
		efi_status (*check_event)  (input efi_event_t event);
	} event;

	// Protocol handler functions
	struct {
		efi_status (*install_protocol_interface) (
			input output efi_handle_t       *handle,
			input efi_guid_t                *protocol,
			input efi_interface_type_t      interface_type,
			input void                      *interface
			);

		efi_status (*reinstall_protocol_interface) (
			input efi_handle_t              handle,
			input efi_guid_t                *protocol,
			input void                      *old_interface,
			input void                      *new_interface
			);

		efi_status (*uninstall_protocol_interface) (
			input efi_handle_t          handle,
			input efi_guid_t            *protocol,
			input void                  *interface
			);

		efi_status (*handle_protocol) (
			input efi_handle_t          handle,
			input efi_guid_t            *protocol,
			output void                 **interface
			);

		efi_status (*pc_handle_protocol) (
			input efi_handle_t          handle,
			input efi_guid_t            *protocol,
			output void                 **interface
			);

		efi_status (*register_protocol_notify) (
			input efi_guid_t            *protocol,
			input efi_event_t           event,
			output void                 **registration
			);

		efi_status (*locate_handle) (
			input efi_locate_search_type_t  search_type,
			input efi_guid_t                *protocol   optional,
			input void                      *search_key optional,
			input output uint64_t             *buffer_size,
			output efi_handle_t             *buffer
			);

		efi_status (*locate_device_path) (
			input efi_guid_t                *protocol,
			input output efi_device_path_t  **device_path,
			output efi_handle_t             *device
			);

		efi_status (*install_configuration_table) (
			input efi_guid_t                *guid,
			input void                      *table
			);
	} protocol_handle;

    // Image functions
	struct {
		efi_status (*load_image) (
			input bool              boot_policy,
			input efi_handle_t      parent_image_handle,
			input efi_device_path_t *file_path,
			input void              *source_buffer   optional,
			input uint64_t          source_size,
			output efi_handle_t     *image_handle
			);

		efi_status (*start_image) (
			input efi_handle_t  image_handle,
			output uint64_t     *exit_data_size,
			output sint16_t     **exit_data optional
			);

		efi_status (*exit) (
			input efi_handle_t  image_handle,
			input efi_status    exit_status,
			input uint64_t      exit_data_size,
			input sint16_t      *exit_data optional
			);

		efi_status (*unload_image) (
			input efi_handle_t  image_handle
			);

		efi_status (*exit_boot_services) (
			input efi_handle_t  image_handle,
			input uint64_t      map_key
			);
	} image;

    // Misc functions
    efi_status (*get_next_monotonic_count) (output uint64_t *count);
    efi_status (*stall) (input uint64_t microseconds);
    efi_status (*set_watchdog_timer) (
		input uint64_t    timeout,
		input uint64_t    watchdog_code,
		input uint64_t    data_size,
		input sint16_t    *watchdog_data optional
		);

    // DriverSupport Services
    efi_status (*connect_controller) (
		input efi_handle_t      controller_handle,
		input efi_handle_t      *driver_image_handle optional,
		input efi_device_path_t *remaining_device_path optional,
		input bool              recursive
		);
	efi_status (*disconnect_controller) (
		input efi_handle_t  controller_handle,
		input efi_handle_t  driver_image_handle optional,
		input efi_handle_t  child_handle optional
		);

    // Open and Close Protocol Services
    efi_status (*open_protocol) (
		input efi_handle_t  handle,
		input efi_guid_t    *protocol,
		output void         **interface optional,
		input efi_handle_t  agent_handle,
		input efi_handle_t  controller_handle,
		input uint32_t      attributes
		);

	efi_status (*close_protocol) (
		input efi_handle_t  handle,
		input efi_guid_t    *protocol,
		input efi_handle_t  agent_handle,
		input efi_handle_t  controller_handle
		);

	efi_status (*open_protocol_information) (
		input efi_handle_t      handle,
		input efi_guid_t        *protocol,
		output efi_open_protocol_information_entry_t **entry_buffer,
		output uint64_t         *entry_count
		);

    // Library Services
    efi_status (*protocols_per_handle) (
		input efi_handle_t  handle,
		output efi_guid_t   ***protocol_buffer,
		output uint64_t     *protocol_buffer_count
		);
	efi_status (*locate_handle_buffer) (
		input efi_locate_search_type_t  searchType,
		input efi_guid_t                *protocol   optional,
		input void                      *search_key optional,
		input output uint64_t           *no_handles,
		output efi_handle_t             **buffer
		);
	efi_status (*locate_protocol) (
		input efi_guid_t    *protocol,
		input void          *registration optional,
		output void         **interface
		);

    efi_status (*install_multiple_protocol_interfaces) (
		input output efi_handle_t *handle,
		...);

    efi_status (*uninstall_multiple_protocol_interfaces) (
		input output efi_handle_t *handle,
		...);

    // 32-bit CRC Services
    efi_status (*calculate_crc32) (
		input void      *data,
		input uint64_t  data_size,
		output uint32_t *crc32
		);

    // Misc Services
    efi_status (*copy_mem) (
		input void      *destination,
		input void      *source,
		input uint64_t  length
		);
	efi_status (*set_mem) (
		input void      *buffer,
		input uint64_t  size,
		input uint8_t   value
		);
	efi_status (*create_event_ex) (
		input uint32_t              type,
		input efi_tpl_t             notify_tpl,
		input efi_event_notify_t    notify_function optional,
		input const void            *notify_context optional,
		input const efi_guid_t      *event_group    optional,
		output efi_event_t          *event
		);
};

// EFI Configuration Table and GUID definitions

#define MPS_TABLE_GUID    \
    { 0xeb9d2d2f, 0x2d88, 0x11d3, {0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d} }

#define ACPI_TABLE_GUID    \
    { 0xeb9d2d30, 0x2d88, 0x11d3, {0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d} }

#define ACPI_20_TABLE_GUID  \
    { 0x8868e871, 0xe4f1, 0x11d3, {0xbc, 0x22, 0x0, 0x80, 0xc7, 0x3c, 0x88, 0x81} }

#define SMBIOS_TABLE_GUID    \
    { 0xeb9d2d31, 0x2d88, 0x11d3, {0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d} }

#define SMBIOS3_TABLE_GUID    \
    { 0xf2fd1544, 0x9794, 0x4a2c, {0x99, 0x2e, 0xe5, 0xbb, 0xcf, 0x20, 0xe3, 0x94} }

#define SAL_SYSTEM_TABLE_GUID    \
    { 0xeb9d2d32, 0x2d88, 0x11d3, {0x9a, 0x16, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d} }

#define EFI_DTB_TABLE_GUID \
    { 0xb1b621d5, 0xf19c, 0x41a5, {0x83, 0x0b, 0xd9, 0x15, 0x2c, 0x69, 0xaa, 0xe0} }

typedef struct {
    efi_guid_t  vendor_guid;
    void        *vendor_table;
} efi_configuration_table_t;


#define EFI_SYSTEM_TABLE_SIGNATURE      0x5453595320494249
#define EFI_SYSTEM_TABLE_REVISION      (EFI_SPECIFICATION_MAJOR_REVISION<<16) | (EFI_SPECIFICATION_MINOR_REVISION)

STRUCT(efi_system_table_t, efi_system_table_t);

struct efi_system_table_t {
    efi_table_header_t              header;

    sint16_t                        *firmware_vendor;
    uint32_t                        firmware_revision;
	uint32_t                        __padding;

    efi_handle_t                    console_in_handle;
    simple_input_interface_t        *cin;

    efi_handle_t                    console_out_handle;
    simple_text_output_interface_t  *cout;

    efi_handle_t                    standard_error_handle;
    simple_text_output_interface_t  *stderr;

    efi_runtime_services_t          *runtime_services;
    efi_boot_services_t             *boot_services;

    uint64_t                        number_of_table_entries;
    efi_configuration_table_t       *configuration_table;

};

#endif // !API_H
