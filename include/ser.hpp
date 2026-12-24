/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef SER_H
#define SER_H

#define hide_copyright
#undef hide_copyright

#include "types.hpp"

// Serial protocol

namespace efi
{
#define SERIAL_IO_PROTOCOL_GUID   \
    { 0xBB25CF6F, 0xF1D4, 0x11D2, \
        { 0x9A, 0x0C, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0xFD } }

enum class parity {
    DEFAULT_PARITY,
    NO_PARITY,
    EVEN_PARITY,
    ODD_PARITY,
    MARK_PARITY,
    SPACE_PARITY
};

enum class stop_bits_type {
    /// Default value
    DEFAULT_STOP_BITS,
    /// 1 stop bit
    ONE_STOP_BIT,
    /// 1.5 stop bits
    ONE_FIVE_STOP_BITS,
    /// 2 stop bits
    TWO_STOP_BITS
};

#define CLEAR_TO_SEND 0x0010 // RO
#define DATA_SET_READY 0x0020 // RO
#define RING_INDICATE 0x0040 // RO
#define CARRIER_DETECT 0x0080 // RO
#define REQUEST_TO_SEND 0x0002 // WO
#define DATA_TERMINAL_READY 0x0001 // WO
#define INPUT_BUFFER_EMPTY 0x0100 // RO
#define OUTPUT_BUFFER_EMPTY 0x0200 // RO
#define HARDWARE_LOOPBACK_ENABLE 0x1000 // RW
#define SOFTWARE_LOOPBACK_ENABLE 0x2000 // RW
#define HARDWARE_FLOW_CONTROL_ENABLE 0x4000 // RW

typedef struct {
    efi::types::u32 control_mask;

    efi::types::u32 timeout;
    efi::types::u64 baud_rate;
    efi::types::u32 receive_fifo_depth;
    efi::types::u32 data_bits;
    efi::types::u32 parity;
    efi::types::u32 stop_bits;
} serial_io_mode;

#define SERIAL_IO_INTERFACE_REVISION 0x00010000

STRUCT(serial_io_protocol, efi_serial_io_protocol);
struct serial_io_protocol {
    efi::types::u32 revision;

    /**
	 * Reset serial io device
	 * @param This
	 */
    efi::types::status (*reset)(input serial_io_protocol *This);

    /**
	 * @param This
	 * @param baud_rate
	 * @param receive_fifo_depth
	 * @param timeout
	 * @param parity
	 * @param data_bits
	 * @param stop_bits
	 */
    efi::types::status (*set_attributes)(input serial_io_protocol *This,
        input efi::types::u64 baud_rate,
        input efi::types::u32 receive_fifo_depth, input efi::types::u32 timeout,
        input parity parity, input efi::types::u8 data_bits,
        input stop_bits_type stop_bits);

    /**
	 * @param This
	 * @param control
	 */
    efi::types::status (*set_control_bits)(
        input serial_io_protocol *This, input efi::types::u32 control);

    /**
	 * @param This
	 * @param control
	 */
    efi::types::status (*get_control_bits)(
        input serial_io_protocol *This, output efi::types::u32 *control);

    /**
	 * @param This
	 * @param buffer_size data length
	 * @param buffer data
	 */
    efi::types::status (*write)(input serial_io_protocol *This,
        input output efi::types::u64 *buffer_size, input void *buffer);

    /**
	 * @param This
	 * @param buffer_size data length
	 * @param buffer data
	 */
    efi::types::status (*read)(input serial_io_protocol *This,
        input output efi::types::u64 *buffer_size, output void *buffer);

    serial_io_mode *Mode;
};

}

#endif /* ifndef SER_H */
