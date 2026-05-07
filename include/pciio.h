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
#ifndef PCI_IO_H
#define PCI_IO_H

#include "types.h"

/* UEFI PCI IO Protocol GUIDs */
#define EFI_PCI_IO_PROTOCOL_GUID \
	{ 0x4cf5b200, 0x68b8, 0x4ca5, {0x9e, 0xec, 0xb2, 0x3e, 0x3f, 0x50, 0x02, 0x9a} }

#define EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL_GUID \
	{ 0x2f707ebb, 0x4a1a, 0x11d4, {0x9a, 0x38, 0x00, 0x90, 0x27, 0x3f, 0xc1, 0x4d} }

enum pci_io_protocol_width {
	PCI_IO_WIDTH_UINT8,
	PCI_IO_WIDTH_UINT16,
	PCI_IO_WIDTH_UINT32,
	PCI_IO_WIDTH_UINT64,
	PCI_IO_WIDTH_FIFO_UINT8,
	PCI_IO_WIDTH_FIFO_UINT16,
	PCI_IO_WIDTH_FIFO_UINT32,
	PCI_IO_WIDTH_FIFO_UINT64,
	PCI_IO_WIDTH_FILL_UINT8,
	PCI_IO_WIDTH_FILL_UINT16,
	PCI_IO_WIDTH_FILL_UINT32,
	PCI_IO_WIDTH_FILL_UINT64,
	PCI_IO_WIDTH_MAXIMUM
};

#define PCI_IO_PASS_THROUGH_BAR 0xff

/* Function Pointer Type Definitions */

struct pci_io_protocol;
struct pci_root_bridge_io_protocol;

typedef int (*pci_io_protocol_poll_io_mem)(
	struct pci_io_protocol *self,
	enum pci_io_protocol_width width,
	uint8 bar_index,
	uint64 offset,
	uint64 mask,
	uint64 value,
	uint64 delay,
	uint64 *result
);

typedef int (*pci_io_protocol_io_mem)(
	struct pci_io_protocol *self,
	enum pci_io_protocol_width width,
	uint8 bar_index,
	uint64 offset,
	uint64 count,
	void *buffer
);

struct pci_io_protocol_access {
	pci_io_protocol_io_mem read;
	pci_io_protocol_io_mem write;
};

typedef int (*pci_io_protocol_config)(
	struct pci_io_protocol *self,
	enum pci_io_protocol_width width,
	uint32 offset,
	uint64 count,
	void *buffer
);

struct pci_io_protocol_config_access {
	pci_io_protocol_config read;
	pci_io_protocol_config write;
};

/* DMA Operations */
enum pci_io_protocol_operation {
	PCI_IO_OP_BUS_MASTER_READ,
	PCI_IO_OP_BUS_MASTER_WRITE,
	PCI_IO_OP_BUS_MASTER_COMMON_BUFFER,
	PCI_IO_OP_MAXIMUM
};

/* Protocol Attributes */
#define PCI_ATTR_ISA_MOTHERBOARD_IO      0x0001
#define PCI_ATTR_ISA_IO                 0x0002
#define PCI_ATTR_VGA_PALETTE_IO         0x0004
#define PCI_ATTR_VGA_MEMORY             0x0008
#define PCI_ATTR_VGA_IO                 0x0010
#define PCI_ATTR_IDE_PRIMARY_IO         0x0020
#define PCI_ATTR_IDE_SECONDARY_IO       0x0040
#define PCI_ATTR_MEMORY_WRITE_COMBINE   0x0080
#define PCI_ATTR_IO                     0x0100
#define PCI_ATTR_MEMORY                 0x0200
#define PCI_ATTR_BUS_MASTER             0x0400
#define PCI_ATTR_MEMORY_CACHED          0x0800
#define PCI_ATTR_MEMORY_DISABLE         0x1000

/* Main Protocol Structures */

struct pci_io_protocol {
	pci_io_protocol_poll_io_mem poll_mem;
	pci_io_protocol_poll_io_mem poll_io;
	struct pci_io_protocol_access mem;
	struct pci_io_protocol_access io;
	struct pci_io_protocol_config_access pci;
	
	int (*copy_mem)(
		struct pci_io_protocol *self,
		enum pci_io_protocol_width width,
		uint8 dest_bar_index,
		uint64 dest_offset,
		uint8 src_bar_index,
		uint64 src_offset,
		uint64 count
	);

	int (*map)(
		struct pci_io_protocol *self,
		enum pci_io_protocol_operation operation,
		void *host_address,
		uint64 *num_bytes,
		uint64 *device_address,
		void **mapping
	);

	int (*unmap)(struct pci_io_protocol *self, void *mapping);

	int (*allocate_buffer)(
		struct pci_io_protocol *self,
		int type,
		int memory_type,
		uint64 pages,
		void **host_address,
		uint64 attributes
	);

	int (*free_buffer)(struct pci_io_protocol *self, uint64 pages, void *host_address);
	int (*flush)(struct pci_io_protocol *self);
	
	int (*get_location)(
		struct pci_io_protocol *self,
		uint64 *segment,
		uint64 *bus,
		uint64 *device,
		uint64 *function
	);

	uint64 rom_size;
	void *rom_image;
};

struct pci_root_bridge_io_protocol {
	void *parent_handle;
	/* ... mirrored root bridge functions follow same snake_case pattern ... */
	uint32 segment_number;
};

#endif /* PCI_IO_H */
