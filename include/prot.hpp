/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef PROT_H
#define PROT_H

#define hide_copyright
#undef hide_copyright

#include "api.hpp"
#include "devpath.hpp"
#include "types.hpp"

namespace efi
{

#define FPSWA_PROTOCOL_GUID       \
    { 0xc41b6531, 0x97b9, 0x11d3, \
        { 0x9a, 0x29, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }
#define FPSWA_PROTOCOL FPSWA_PROTOCOL_GUID

// Device Path protocol

#define DEVICE_PATH_PROTOCOL_GUID \
    { 0x9576e91, 0x6d3f, 0x11d2,  \
        { 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }
#define DEVICE_PATH_PROTOCOL DEVICE_PATH_PROTOCOL_GUID

// Block IO protocol

#define BLOCK_IO_PROTOCOL_GUID    \
    { 0x964e5b21, 0x6459, 0x11d2, \
        { 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }
#define BLOCK_IO_PROTOCOL BLOCK_IO_PROTOCOL_GUID

#define BLOCK_IO_PROTOCOL_REVISION 0x00010000
#define BLOCK_IO_PROTOCOL_REVISION2 0x00020001
#define BLOCK_IO_PROTOCOL_REVISION3 ((2 << 16) | 31)
#define BLOCK_IO_INTERFACE_REVISION BLOCK_IO_PROTOCOL_REVISION
#define BLOCK_IO_INTERFACE_REVISION2 BLOCK_IO_PROTOCOL_REVISION2
#define BLOCK_IO_INTERFACE_REVISION3 BLOCK_IO_PROTOCOL_REVISION3

typedef struct {
    types::u32 media_id;
    bool removable_media;
    bool media_present;

    bool logical_partition;
    bool read_Only;
    bool write_caching;

    types::u32 block_size;
    types::u32 io_align;

    types::lba last_block;

    /* revision 2 */
    types::lba lowest_aligned_lba;
    types::u32 logical_blocks_per_physical_block;
    /* revision 3 */
    types::u32 optimal_transfer_length_granularity;
} block_io_media;

typedef struct block_io_protocol block_io_protocol;
typedef struct block_io_protocol {
    types::u64 revision;
    block_io_media *media;

    CALL_FN(
        reset_blocks, block_io_protocol, (input bool, extended_verification));

    CALL_FN(read_blocks, block_io_protocol, //
        (input types::u32, media_id), //
        (input types::lba, lba), //
        (input types::u64, buffer_size), //
        (output void *, buffer));

    CALL_FN(write_blocks, block_io_protocol, //
        (input types::u32, media_id), //
        (input types::lba, lba), //
        (input types::u64, buffer_size), //
        (input void *, buffer));

    CALL_FN_NO_ARGS(flush_blocks, block_io_protocol);

} block_io_protocol;

typedef block_io_protocol block_io;

#define BLOCK_IO2_PROTOCOL_GUID   \
    { 0xa77b2472, 0xe282, 0x4e9f, \
        { 0xa2, 0x45, 0xc2, 0xc0, 0xe2, 0x7b, 0xbc, 0xc1 } }

typedef struct {
    types::event event;
    types::status transaction_status;
} block_io2_token;

typedef struct block_io2_protocol {
    block_io_media *media;

    CALL_FN(reset_blocks_ex, block_io2_protocol,
        (input bool, extended_verification));

    CALL_FN(read_blocks_ex, block_io2_protocol, (input types::u32, media_id),
        (input types::lba, lba), (input output block_io2_token *, token),
        (input types::u64, buffer_size), (output void *, buffer));

    CALL_FN(write_blocks_ex, block_io2_protocol, (input types::u32, media_id),
        (input types::lba, lba), (input output block_io2_token *, token),
        (input types::u64, buffer_size), (input void *, buffer));

    CALL_FN(flush_blocks_ex, block_io2_protocol,
        (input output block_io2_token *, token));
} block_io2_protocol;

// Disk Block IO protocol

#define DISK_IO_PROTOCOL_GUID     \
    { 0xce345171, 0xba0b, 0x11d2, \
        { 0x8e, 0x4f, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }
#define DISK_IO_PROTOCOL DISK_IO_PROTOCOL_GUID

#define DISK_IO_PROTOCOL_REVISION 0x00010000
#define DISK_IO_INTERFACE_REVISION DISK_IO_PROTOCOL_REVISION

typedef struct disk_io_protocol disk_io_protocol;
struct disk_io_protocol {
    types::u64 revision;

    CALL_FN(read_disk, disk_io_protocol, (input types::u32, media_id),
        (input types::u64, offset), (input types::u64, buffer_size),
        (output void *, buffer));

    CALL_FN(write_disk, disk_io_protocol, (input types::u32, media_id),
        (input types::u64, offset), (input types::u64, buffer_size),
        (input void *, buffer));
};

typedef disk_io_protocol disk_io;

#define DISK_IO2_PROTOCOL_GUID    \
    { 0x151c8eae, 0x7f2c, 0x472c, \
        { 0x9e, 0x54, 0x98, 0x28, 0x19, 0x4f, 0x6a, 0x88 } }

#define DISK_IO2_PROTOCOL_REVISION 0x00020000

typedef struct {
    types::event Event;
    types::status TransactionStatus;
} disk_io2_token;

struct disk_io2_protocol {
    types::u64 revision;

    CALL_FN_NO_ARGS(cancel, disk_io2_protocol);

    CALL_FN(read_disk_ex, disk_io2_protocol, (input types::u32, media_id),
        (input types::u64, offset), (input output disk_io2_token *, token),
        (input types::u64, buffer_size), (output void *, buffer));

    CALL_FN(write_disk_ex, disk_io2_protocol, (input types::u32, media_id),
        (input types::u64, offset), (input output disk_io2_token *, token),
        (input types::u64, buffer_size), (input void *, buffer));

    CALL_FN(flush_disk_ex, disk_io2_protocol,
        (input output disk_io2_token *, token));
};

// Open modes
#define FILE_MODE_READ 0x0000000000000001
#define FILE_MODE_WRITE 0x0000000000000002
#define FILE_MODE_CREATE 0x8000000000000000

// File attributes
#define FILE_READ_ONLY 0x0000000000000001
#define FILE_HIDDEN 0x0000000000000002
#define FILE_SYSTEM 0x0000000000000004
#define FILE_RESERVIED 0x0000000000000008
#define FILE_DIRECTORY 0x0000000000000010
#define FILE_ARCHIVE 0x0000000000000020
#define FILE_VALID_ATTR 0x0000000000000037

typedef struct {
    types::event event;
    types::status status;
    types::u64 buffer_size;
    void *buffer;
} file_io_token;

#define FILE_PROTOCOL_REVISION 0x00010000
#define FILE_PROTOCOL_REVISION2 0x00020000
#define FILE_PROTOCOL_LATEST_REVISION FILE_PROTOCOL_REVISION2
#define FILE_HANDLE_REVISION FILE_PROTOCOL_REVISION

typedef struct file {
    types::u64 revision;

    CALL_FN(open, file, (output file **, new_handle),
        (input types::wschar *, file_name), (input types::u64, open_mode),
        (input types::u64, attributes));

    CALL_FN_NO_ARGS(close, file);

    CALL_FN_NO_ARGS(delete_file, file);

    CALL_FN(read, file, //
        (input output types::u64 *, buffer_size), (output void *, buffer));

    CALL_FN(write, file, //
        (input output types::u64 *, buffer_size), (input void *, buffer));

    CALL_FN(get_position, file, //
        (output types::u64 *, position));

    CALL_FN(set_position, file, //
        (input types::u64, position));

    CALL_FN(get_info, file, //
        (input types::guid *, information_type),
        (input output types::u64 *, buffer_size), //
        (output void *, Buffer));

    CALL_FN(set_info, file, //
        (input types::guid *, information_type), //
        (input types::u64, buffer_size), //
        (input void *, buffer));

    CALL_FN_NO_ARGS(flush, file);

    CALL_FN(open_ex, file, //
        (output file **, new_handle), (input types::wschar *, file_name),
        (input types::u64, open_mode), (input types::u64, attributes),
        (input output file_io_token *, token));

    CALL_FN(read_ex, file, //
        (input output file_io_token *, token));

    CALL_FN(write_ex, file, //
        (input output file_io_token *, token));

    CALL_FN(flush_ex, file, //
        (input output file_io_token *, token));

} file_protocol, *file_handle, efi_file;

// Simple file system protocol

#define SIMPLE_FILE_SYSTEM_PROTOCOL_GUID \
    { 0x964e5b22, 0x6459, 0x11d2,        \
        { 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }
#define SIMPLE_FILE_SYSTEM_PROTOCOL SIMPLE_FILE_SYSTEM_PROTOCOL_GUID

#define SIMPLE_FILE_SYSTEM_PROTOCOL_REVISION 0x00010000
#define FILE_IO_INTERFACE_REVISION SIMPLE_FILE_SYSTEM_PROTOCOL_REVISION

typedef struct simple_file_system_protocol {
    types::u64 revision;

    types::status (*open_volume)(input struct simple_file_system_protocol *This,
        output struct file **root);

} simple_file_system_protocol;

typedef simple_file_system_protocol file_io_interface;

// File information types

#define FILE_INFO_ID             \
    { 0x9576e92, 0x6d3f, 0x11d2, \
        { 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }

typedef struct {
    types::u64 size;
    types::u64 file_size;
    types::u64 physical_size;
    types::time create_time;
    types::time last_access_time;
    types::time modification_time;
    types::u64 attribute;
    types::wschar file_name[1];
} file_info;

#define SIZE_OF_FILE_INFO FIELD_OFFSET(EFI_FILE_INFO, FileName)

#define FILE_SYSTEM_INFO_ID      \
    { 0x9576e93, 0x6d3f, 0x11d2, \
        { 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }

typedef struct {
    types::u64 size;
    bool read_only;
    types::u64 volume_size;
    types::u64 free_space;
    types::u32 block_size;
    types::wschar volume_label[1];
} file_system_info;

#define SIZE_OF_FILE_SYSTEM_INFO FIELD_OFFSET(FILE_SYSTEM_INFO, VolumeLabel)

#define FILE_SYSTEM_VOLUME_LABEL_ID \
    { 0xDB47D7D3, 0xFE81, 0x11d3,   \
        { 0x9A, 0x35, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

typedef struct {
    types::wschar volume_label[1];
} file_system_volume_label;

#define SIZE_OF_FILE_SYSTEM_VOLUME_LABEL_INFO \
    FIELD_OFFSET(FILE_SYSTEM_VOLUME_LABEL, VolumeLabel)

// For compatibility with older versions of gnu-efi
#define FILE_SYSTEM_VOLUME_LABEL_INFO_ID FILE_SYSTEM_VOLUME_LABEL_ID
#define FILE_SYSTEM_VOLUME_LABEL_INFO FILE_SYSTEM_VOLUME_LABEL

// Load file protocol

#define LOAD_FILE_PROTOCOL_GUID   \
    { 0x56EC3091, 0x954C, 0x11d2, \
        { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }
#define LOAD_FILE_PROTOCOL LOAD_FILE_PROTOCOL_GUID

typedef struct load_file_protocol {
    CALL_FN(load_file, load_file_protocol, (input device_path *, file_path),
        (input bool, boot_policy), (input output types::u64 *, buffer_size),
        (input void *, buffer optional));
} load_file_protocol;

typedef load_file_protocol load_file_interface;

// Device IO protocol
//

#define DEVICE_IO_PROTOCOL_GUID   \
    { 0xaf6ac311, 0x84c3, 0x11d2, \
        { 0x8e, 0x3c, 0x00, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }
#define DEVICE_IO_PROTOCOL DEVICE_IO_PROTOCOL_GUID

struct _DEVICE_IO_PROTOCOL;

enum class io_width {
    IO_u8,
    IO_u16,
    IO_u32,
    IO_u64,
    //
    // Specification Change: Copy from MMIO to MMIO vs. MMIO to buffer, buffer to MMIO
    //
    MMIO_COPY_u8,
    MMIO_COPY_u16,
    MMIO_COPY_u32,
    MMIO_COPY_u64
};

#define PCI_ADDRESS(_bus, _dev, _func)                                      \
    ((types::u64)((((types::u32)_bus) << 24) + (((types::u64)_dev) << 16) + \
                  (((types::u64)_func) << 8)))

struct device_io_protocol;

struct io_access {
    types::status (*read)(input struct device_io_protocol *This,
        input io_width width, input types::u64 address, input types::u64 count,
        input output void *buffer);

    types::status (*write)(input struct device_io_protocol *This,
        input io_width width, input types::u64 address, input types::u64 count,
        input output void *buffer);
};

enum class io_operation_type {
    BUS_MASTER_READ,
    BUS_MASTER_WRITE,
    BUS_Master_COMMON_BUFFER
};

struct device_io_protocol {
    io_access mem;
    io_access io;
    io_access pci;

    CALL_FN(map, device_io_protocol, (input io_operation_type, operation),
        (input memory::physical_addr *, host_address),
        (input output types::u64 *, size),
        (output memory::physical_addr *, device_address),
        (output void **, mapping));

    CALL_FN(pci_device_path, device_io_protocol, (input types::u64, address),
        (input output device_path **, pci_device_path));

    CALL_FN(unmap, device_io_protocol, (input void *, mapping));

    CALL_FN(allocate_buffer, device_io_protocol,
        (input memory::allocate_type, Type), (input memory::type, memory_type),
        (input types::u64, pages),
        (input output memory::physical_addr *, host_address));

    CALL_FN_NO_ARGS(flush, device_io_protocol);

    CALL_FN(free_buffer, device_io_protocol, (input types::u64, pages),
        (input memory::physical_addr, host_address));
};

typedef device_io_protocol device_io_interface;

// Unicode Collation protocol
//

#define UNICODE_COLLATION_PROTOCOL_GUID \
    { 0x1d85cd7f, 0xf43d, 0x11d2,       \
        { 0x9a, 0xc, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }
#define UNICODE_COLLATION_PROTOCOL UNICODE_COLLATION_PROTOCOL_GUID

#define UNICODE_BYTE_ORDER_MARK (wchar)(0xfeff)

// Hash Protocol
//
#define HASH_PROTOCOL_GUID        \
    { 0xC5184932, 0xDBA5, 0x46DB, \
        { 0xA5, 0xBA, 0xCC, 0x0B, 0xDA, 0x9C, 0x14, 0x35 } }
#define HASH_PROTOCOL HASH_PROTOCOL_GUID

#define HASH_ALGORITHM_SHA1_GUID  \
    { 0x2AE9D80F, 0x3FB2, 0x4095, \
        { 0xB7, 0xB1, 0xE9, 0x31, 0x57, 0xB9, 0x46, 0xB6 } } // Deprecated
#define HASH_ALGORITHM_SHA1 HASH_ALGORITHM_SHA1_GUID

#define HASH_ALGORITHM_SHA224_GUID \
    { 0x8DF01A06, 0x9BD5, 0x4BF7,  \
        { 0xB0, 0x21, 0xDB, 0x4F, 0xD9, 0xCC, 0xF4, 0x5B } } // Deprecated
#define HASH_ALGORITHM_SHA224 HASH_ALGORITHM_SHA224_GUID

#define HASH_ALGORITHM_SHA256_GUID \
    { 0x51AA59DE, 0xFDF2, 0x4EA3,  \
        { 0xBC, 0x63, 0x87, 0x5F, 0xB7, 0x84, 0x2E, 0xE9 } } // Deprecated
#define HASH_ALGORITHM_SHA256 HASH_ALGORITHM_SHA256_GUID

#define HASH_ALGORITHM_SHA384_GUID \
    { 0xEFA96432, 0xDE33, 0x4DD2,  \
        { 0xAE, 0xE6, 0x32, 0x8C, 0x33, 0xDF, 0x77, 0x7A } } // Deprecated
#define HASH_ALGORITHM_SHA384 HASH_ALGORITHM_SHA384_GUID

#define HASH_ALGORITHM_SHA512_GUID \
    { 0xCAA4381E, 0x750C, 0x4770,  \
        { 0xB8, 0x70, 0x7A, 0x23, 0xB4, 0xE4, 0x21, 0x30 } } // Deprecated
#define HASH_ALGORITHM_SHA512 HASH_ALGORITHM_SHA512_GUID

#define HASH_ALGORITHM_MD5_GUID   \
    { 0x0AF7C79C, 0x65B5, 0x4319, \
        { 0xB0, 0xAE, 0x44, 0xEC, 0x48, 0x4E, 0x4A, 0xD7 } } // Deprecated
#define HASH_ALGORITHM_MD5 HASH_ALGORITHM_MD5_GUID

#define HASH_ALGORITHM_SHA1_NOPAD_GUID \
    { 0x24C5DC2F, 0x53E2, 0x40CA,      \
        { 0x9E, 0xD6, 0xA5, 0xD9, 0xA4, 0x9F, 0x46, 0x3B } }
#define HASH_ALGORITHM_SHA1_NOPAD HASH_ALGORITHM_SHA1_NOPAD_GUID

#define HASH_ALGORITHM_SHA256_NOPAD_GUID \
    { 0x8628752A, 0x6CB7, 0x4814,        \
        { 0x96, 0xFC, 0x24, 0xA8, 0x15, 0xAC, 0x22, 0x26 } }
#define HASH_ALGORITHM_SHA256_NOPAD HASH_ALGORITHM_SHA256_NOPAD_GUID

typedef types::u8 MD5_hash[16];
typedef types::u8 SHA1_hash[20];
typedef types::u8 SHA224_hash[28];
typedef types::u8 SHA256_hash[32];
typedef types::u8 SHA384_hash[48];
typedef types::u8 SHA512_hash[64];

typedef union {
    MD5_hash *Md5Hash;
    SHA1_hash *Sha1Hash;
    SHA224_hash *Sha224Hash;
    SHA256_hash *Sha256Hash;
    SHA384_hash *Sha384Hash;
    SHA512_hash *Sha512Hash;
} hash_output;

typedef struct hash_protocol {
    CALL_FN(get_hash_size, hash_protocol,
        (input const types::guid *, HashAlgorithm),
        (output types::u64 *, HashSize));

    CALL_FN(hash, hash_protocol, (input const types::guid *, hash_algorithm),
        (input bool, extend), (input const types::u8 *, message),
        (input types::u64, message_size), (input output hash_output *, hash));
} hash_protocol;

typedef hash_protocol hash;

typedef struct unicode_collation_protocol unicode_collation_protocol;

typedef struct unicode_collation_protocol {
    // general
    types::s64 (*stri_coll)(input unicode_collation_protocol *This,
        input types::wschar *s1, input types::wschar *s2);

    bool (*metai_match)(input unicode_collation_protocol *This,
        input types::wschar *string, input types::wschar *pattern);

    bool (*str_lower)(input unicode_collation_protocol *This,
        input output types::wschar *str);

    bool (*str_upper)(input unicode_collation_protocol *This,
        input output types::wschar *str);

    // for supporting fat volumes
    void (*fat_to_str)(input unicode_collation_protocol *This,
        input types::u64 fat_size, input char *fat,
        output types::wschar *string);

    bool (*str_to_fat)(input unicode_collation_protocol *This,
        input types::wschar *string, input types::u64 fat_size,
        output char *fat);

    char *supported_languages;
} unicode_collation_protocol;

typedef unicode_collation_protocol unicode_collation_interface;

/* Graphics output protocol */
#define GRAPHICS_OUTPUT_PROTOCOL_GUID \
    { 0x9042a9de, 0x23dc, 0x4a38,     \
        { 0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a } }

typedef struct {
    types::u32 red_mask;
    types::u32 green_mask;
    types::u32 blue_mask;
    types::u32 reserved_mask;
} pixel_bitmask;

///
enum class graphics_pixel_format {
    PIXEL_RGB_RESERVED_8BIT_PER_COLOR,
    PIXEL_BGR_RESERVED_8BIT_PER_COLOR,
    PIXEL_BIT_MASK,
    PIXEL_BLT_ONLY,
    PIXEL_FORMAT_MAX
};

///
typedef struct {
    types::u32 version;
    types::u32 horizontal_resolution;
    types::u32 vertical_resolution;
    graphics_pixel_format pixel_format;
    pixel_bitmask pixel_information;
    types::u32 pixels_per_scan_line;
} graphics_output_mode_information;

///
typedef struct {
    types::u8 blue;
    types::u8 green;
    types::u8 red;
    types::u8 reserved;
} graphics_output_blt_pixel;

///
typedef union {
    graphics_output_blt_pixel pixel;
    types::u32 raw;
} graphics_output_blt_pixel_union;

/*
  <B>BLT_VIDEO_FILL</B> - Write data from the  BltBuffer pixel (SourceX, SourceY)
  directly to every pixel of the video display rectangle
  (DestinationX, DestinationY) (DestinationX + Width, DestinationY + Height).
  Only one pixel will be used from the BltBuffer. Delta is NOT used.

  <B>BLT_VIDEO_TO_Blt_BUFFER</B> - Read data from the video display rectangle
  (SourceX, SourceY) (SourceX + Width, SourceY + Height) and place it in
  the BltBuffer rectangle (DestinationX, DestinationY )
  (DestinationX + Width, DestinationY + Height). If DestinationX or
  DestinationY is not zero then Delta must be set to the length in bytes
  of a row in the BltBuffer.

  <B>BLT_BUFFER_TO_VIDEO</B> - Write data from the  BltBuffer rectangle
  (SourceX, SourceY) (SourceX + Width, SourceY + Height) directly to the
  video display rectangle (DestinationX, DestinationY)
  (DestinationX + Width, DestinationY + Height). If SourceX or SourceY is
  not zero then Delta must be set to the length in bytes of a row in the
  BltBuffer.

  <B>BLT_VIDEO_TO_VIDEO</B> - Copy from the video display rectangle (SourceX, SourceY)
  (SourceX + Width, SourceY + Height) .to the video display rectangle
  (DestinationX, DestinationY) (DestinationX + Width, DestinationY + Height).
  The BltBuffer and Delta  are not used in this mode.
 */
enum class graphics_output_blt_operation {
    BLT_VIDEO_FILL,
    BLT_VIDEO_TO_Blt_BUFFER,
    BLT_BUFFER_TO_VIDEO,
    BLT_VIDEO_TO_VIDEO,
    GRAPHICS_OUTPUT_BLT_OPERATION_MAX
};

struct graphics_output_protocol_mode {
    types::u32 max_mode;
    types::u32 mode;
    graphics_output_mode_information *info;
    types::u64 size_of_info;
    memory::physical_addr frame_buffer_base;
    types::u64 frame_buffer_size;
};

struct graphics_output_protocol {
    /**
  Return the current video mode information.

  @param  This           Protocol instance pointer.
  @param  mode_number    The mode number to return information on.
  @param  size_of_info   A pointer to the size, in bytes, of the Info buffer.
  @param  Info           A pointer to callee allocated buffer that returns information about ModeNumber.

  @retval SUCCESS           Mode information returned.
  @retval BUFFER_TOO_SMALL  The Info buffer was too small.
  @retval DEVICE_ERROR      A hardware error occurred trying to retrieve the video mode.
  @retval NOT_STARTED       Video display is not initialized. Call SetMode ()
  @retval INVALID_PARAMETER One of the input args was NULL.

**/
    CALL_FN(query_mode, input graphics_output_protocol,
        (input types::u32, mode_number), (output types::u64 *, size_of_info),
        (output graphics_output_mode_information **, info));

    /**
  Return the current video mode information.

  @param  This              Protocol instance pointer.
  @param  mode_number       The mode number to be set.

  @retval SUCCESS       Graphics mode was changed.
  @retval DEVICE_ERROR  The device had an error and could not complete the request.
  @retval UNSUPPORTED   ModeNumber is not supported by this device.

**/
    CALL_FN(
        set_mode, graphics_output_protocol, (input types::u32, mode_number));

    /**
  @param  This         Protocol instance pointer.
  @param  blt_buffer   Buffer containing data to blit into video buffer. This
                       buffer has a size of Width*Height*sizeof(GRAPHICS_OUTPUT_BLT_PIXEL)
  @param  blt_operation Operation to perform on BlitBuffer and video memory
  @param  SourceX      X coordinate of source for the BltBuffer.
  @param  SourceY      Y coordinate of source for the BltBuffer.
  @param  destinationX X coordinate of destination for the BltBuffer.
  @param  destinationY Y coordinate of destination for the BltBuffer.
  @param  Width        Width of rectangle in BltBuffer in pixels.
  @param  Height       Hight of rectangle in BltBuffer in pixels.
  @param  Delta        OPTIONAL

  @retval SUCCESS           The Blt operation completed.
  @retval INVALID_PARAMETER BltOperation is not valid.
  @retval DEVICE_ERROR      A hardware error occured writting to the video buffer.

**/
    types::status (*blt_fn)(graphics_output_protocol *This,
        input graphics_output_blt_pixel *blt_buffer,
        optional input graphics_output_blt_operation blt_operation,
        input types::u64 sourceX, input types::u64 sourceY,
        input types::u64 destinationX, input types::u64 destinationY,
        input types::u64 width, input types::u64 height,
        input types::u64 delta optional);
    types::status blt(input graphics_output_blt_pixel *blt_buffer,
        optional input graphics_output_blt_operation blt_operation,
        input types::u64 sourceX, input types::u64 sourceY,
        input types::u64 destinationX, input types::u64 destinationY,
        input types::u64 width, input types::u64 height,
        input types::u64 delta optional)
    {
        return blt_fn(this, blt_buffer, blt_operation, sourceX, sourceY,
            destinationX, destinationY, width, height, delta);
    }
    graphics_output_protocol_mode *mode;
};

/*
 * EFI EDID Discovered Protocol
 * UEFI Specification Version 2.5 Section 11.9
 */
#define EDID_DISCOVERED_PROTOCOL_GUID \
    { 0x1C0C34F6, 0xD380, 0x41FA,     \
        { 0xA0, 0x49, 0x8a, 0xD0, 0x6C, 0x1A, 0x66, 0xAA } }

typedef struct {
    types::u32 size_of_edid;
    types::u8 *edid;
} edid_discovered_protocol;

/*
 * EFI EDID Active Protocol
 * UEFI Specification Version 2.5 Section 11.9
 */
#define EDID_ACTIVE_PROTOCOL_GUID \
    { 0xBD8C1056, 0x9F36, 0x44EC, \
        { 0x92, 0xA8, 0xA6, 0x33, 0x7F, 0x81, 0x79, 0x86 } }

typedef struct {
    types::u32 size_of_edid;
    types::u8 *edid;
} edid_active_protocol;

/*
 * EFI EDID Override Protocol
 * UEFI Specification Version 2.5 Section 11.9
 */
#define EDID_OVERRIDE_PROTOCOL_GUID \
    { 0x48ECB431, 0xFB72, 0x45C0,   \
        { 0xA9, 0x22, 0xF4, 0x58, 0xFE, 0x04, 0x0B, 0xD5 } }

typedef struct edid_override_protocol {
    types::status (*get_edid)(input struct edid_override_protocol *This,
        input types::handle *child_handle, output types::u32 *attributes,
        input output types::u64 *edid_size, input output types::u8 **edid);
} edid_override_protocol;

typedef struct service_binding {
    types::status (*create_child)(
        input struct service_binding *This, input types::handle *child_handle);

    types::status (*destroy_child)(
        input struct service_binding *This, input types::handle child_handle);
} service_binding;

/*
 * EFI Driver Binding Protocol
 * UEFI Specification Version 2.5 Section 10.1
 */
#define DRIVER_BINDING_PROTOCOL_GUID \
    { 0x18A031AB, 0xB443, 0x4D1A,    \
        { 0xA5, 0xC0, 0x0C, 0x09, 0x26, 0x1E, 0x9F, 0x71 } }
#define DRIVER_BINDING_PROTOCOL DRIVER_BINDING_PROTOCOL_GUID

struct driver_binding_protocol {
    CALL_FN(supported, driver_binding_protocol,
        (input types::handle, controller_handle),
        (input device_path *, remaining_device_path));

    CALL_FN(start, driver_binding_protocol,
        (input types::handle, controller_handle),
        (input device_path *, remaining_device_path));

    CALL_FN(stop, driver_binding_protocol,
        (input types::handle, controller_handle),
        (input types::u64, children_length),
        (input types::handle *, child_handle_buffer));

    types::u32 version;
    types::handle image_handle;
    types::handle driver_binding_handle;
};

typedef driver_binding_protocol driver_binding;

/*
 * EFI Component Name 2 Protocol
 * UEFI Specification Version 2.5 Section 10.5
 */
#define COMPONENT_NAME2_PROTOCOL_GUID \
    { 0x6A7A5CFF, 0xE8D9, 0x4F70,     \
        { 0xBA, 0xDA, 0x75, 0xAB, 0x30, 0x25, 0xCE, 0x14 } }
#define COMPONENT_NAME2_PROTOCOL COMPONENT_NAME2_PROTOCOL_GUID

typedef struct component_name2_protocol {
    CALL_FN(get_driver_name, component_name2_protocol,
        (input char *, language), //
        (output types::wschar **, driver_name));

    CALL_FN(get_controller_name, component_name2_protocol,
        (input types::handle, controller_handle),
        (input types::handle, child_handle optional), //
        (input char *, language), //
        (output types::wschar **, controller_name));

    char *supported_languages;
} component_name2_protocol;

typedef component_name2_protocol component_name2;

/*
 * EFI Loaded Image Protocol
 * UEFI Specification Version 2.5 Section 8.1
 */
#define LOADED_IMAGE_PROTOCOL_GUID \
    { 0x5B1B31A1, 0x9562, 0x11d2,  \
        { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }
#define LOADED_IMAGE_PROTOCOL LOADED_IMAGE_PROTOCOL_GUID

#define LOADED_IMAGE_PROTOCOL_REVISION 0x1000
#define IMAGE_INFORMATION_REVISION LOADED_IMAGE_PROTOCOL_REVISION

typedef struct {
    types::u32 revision;
    types::handle parent_handle;
    struct system_table *system_table;

    // Source location of image
    types::handle device_handle;
    device_path *file_path;
    void *reserved;

    // Images load options
    types::u32 load_options_size;
    void *load_options;

    // Location of where image was loaded
    void *image_base;
    types::u64 image_size;
    memory::type image_code_type;
    memory::type image_data_type;

    // If the driver image supports a dynamic unload request
    types::status (*unload)(input types::handle image_handle);
} loaded_image_protocol;

typedef loaded_image_protocol loaded_image;

#define LOADED_IMAGE_DEVICE_PATH_PROTOCOL_GUID \
    { 0xbc62157e, 0x3e33, 0x4fec,              \
        { 0x99, 0x20, 0x2d, 0x3b, 0x36, 0xd7, 0x50, 0xdf } }

/*
 * Random Number Generator Protocol
 * UEFI Specification Version 2.5 Section 35.5
 */
#define RNG_PROTOCOL_GUID         \
    { 0x3152bca5, 0xeade, 0x433d, \
        { 0x86, 0x2e, 0xc0, 0x1c, 0xdc, 0x29, 0x1f, 0x44 } }

typedef types::guid rng_algorithm;

#define RNG_ALGORITHM_SP800_90_HASH_256_GUID \
    { 0xa7af67cb, 0x603b, 0x4d42,            \
        { 0xba, 0x21, 0x70, 0xbf, 0xb6, 0x29, 0x3f, 0x96 } }

#define RNG_ALGORITHM_SP800_90_HMAC_256_GUID \
    { 0xc5149b43, 0xae85, 0x4f53,            \
        { 0x99, 0x82, 0xb9, 0x43, 0x35, 0xd3, 0xa9, 0xe7 } }

#define RNG_ALGORITHM_SP800_90_CTR_256_GUID \
    { 0x44f0de6e, 0x4d8c, 0x4045,           \
        { 0xa8, 0xc7, 0x4d, 0xd1, 0x68, 0x85, 0x6b, 0x9e } }

#define RNG_ALGORITHM_X9_31_3DES_GUID \
    { 0x63c4785a, 0xca34, 0x4012,     \
        { 0xa3, 0xc8, 0x0b, 0x6a, 0x32, 0x4f, 0x55, 0x46 } }

#define RNG_ALGORITHM_X9_31_AES_GUID \
    { 0xacd03321, 0x777e, 0x4d3d,    \
        { 0xb1, 0xc8, 0x20, 0xcf, 0xd8, 0x88, 0x20, 0xc9 } }

#define RNG_ALGORITHM_RAW         \
    { 0xe43176d7, 0xb6e8, 0x4827, \
        { 0xb7, 0x84, 0x7f, 0xfd, 0xc4, 0xb6, 0x85, 0x61 } }

typedef struct rng_protocol {
    CALL_FN(get_info, rng_protocol,
        (input output types::u64 *, rng_algorithm_list_size),
        (output rng_algorithm *, rng_algorithm_list));

    CALL_FN(get_rng, rng_protocol, (input rng_algorithm *, rng_algorithm),
        (optional input types::u64, rng_value_length),
        (output types::u8 *, rng_value));
} rng_protocol;

// PLATFORM_DRIVER_OVERRIDE_PROTOCOL

#define PLATFORM_DRIVER_OVERRIDE_PROTOCOL_GUID \
    { 0x6b30c738, 0xa391, 0x11d4,              \
        { 0x9a, 0x3b, 0x00, 0x90, 0x27, 0x3f, 0xc1, 0x4d } }

typedef struct platform_driver_override_protocol {
    CALL_FN(get_driver, platform_driver_override_protocol,
        (input types::handle, controller_handle),
        (input output types::handle *, driver_image_handle));

    CALL_FN(get_driver_path, platform_driver_override_protocol,
        (input types::handle, controller_handle),
        (input output device_path **, driver_image_path));

    CALL_FN(driver_loaded, platform_driver_override_protocol,
        (input types::handle, controller_handle),
        (input device_path *, driver_image_path),
        (input types::handle, driver_image_handle));
} platform_driver_override_protocol;

// BUS_SPECIFIC_DRIVER_OVERRIDE_PROTOCOL

#define BUS_SPECIFIC_DRIVER_OVERRIDE_PROTOCOL_GUID \
    { 0x3bc1b285, 0x8a15, 0x4a82,                  \
        { 0xaa, 0xbf, 0x4d, 0x7d, 0x13, 0xfb, 0x32, 0x65 } }

typedef struct bus_specific_driver_override_protocol {
    types::status (*get_driver)(
        input bus_specific_driver_override_protocol *This,
        input output types::handle *driver_image_handle);
} bus_specific_driver_override_protocol;

// DRIVER_FAMILY_OVERRIDE_PROTOCOL

#define DRIVER_FAMILY_OVERRIDE_PROTOCOL_GUID \
    { 0xb1ee129e, 0xda36, 0x4181,            \
        { 0x91, 0xf8, 0x04, 0xa4, 0x92, 0x37, 0x66, 0xa7 } }

typedef struct driver_family_override_protocol {
    types::u32 (*get_version)(input driver_family_override_protocol *This);
} driver_family_override_protocol;

// EBC_PROTOCOL

#define EBC_INTERPRETER_PROTOCOL_GUID \
    { 0x13ac6dd1, 0x73d0, 0x11d4,     \
        { 0xb0, 0x6b, 0x00, 0xaa, 0x00, 0xbd, 0x6d, 0xe7 } }

#define EBC_PROTOCOL_GUID EBC_INTERPRETER_PROTOCOL_GUID

using ebc_icache_flush = types::status (*)(
    input memory::physical_addr start, input types::u64 length);

typedef struct ebc_protocol {
    CALL_FN(create_thunk, ebc_protocol, (input types::handle, image_handle), //
        (input void *, ebc_entry_point), //
        (output void **, thunk));

    CALL_FN(unload_image, ebc_protocol, //
        (input types::handle, image_handle));

    CALL_FN(
        register_icache_flush, ebc_protocol, (input ebc_icache_flush, flush));

    CALL_FN(get_version, ebc_protocol, //
        (input output types::u64 *, version));

} ebc_protocol;
}
#endif // !PROT_H
