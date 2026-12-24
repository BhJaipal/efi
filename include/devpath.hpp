/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef DEVPATH_H
#define DEVPATH_H

#define hide_copyright
#undef hide_copyright

namespace efi
{
typedef struct {
    unsigned char type;
    unsigned char sub_type;
    unsigned char length[2];
} device_path_protocol, device_path;
}

#endif // !DEVPATH_H
