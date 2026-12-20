/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef DEVPATH_H
#define DEVPATH_H

#define hide_copyright
#undef hide_copyright

typedef struct {
        unsigned char   type;
        unsigned char   sub_type;
        unsigned char   length[2];
} efi_device_path_protocol_t, efi_device_path_t;

#endif // !DEVPATH_H
