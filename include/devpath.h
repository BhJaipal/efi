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
#ifndef DEVPATH_H
#define DEVPATH_H


typedef struct efi_device_path_protocol_t {
        unsigned char   type;
        unsigned char   sub_type;
        unsigned char   length[2];
} efi_device_path_protocol_t;

typedef efi_device_path_protocol_t efi_device_path_t;

#endif // !DEVPATH_H
