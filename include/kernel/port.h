/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef PORT_H
#define PORT_H

#define hide_copyright
#undef hide_copyright

#include "stdint.h"

/*!
 * outb `%[port]`, `%[value]`
 * @param port device port
 * @retval outputs value from input port
 */
uint8_t inb(uint16_t port);
/*!
 * inb `%[value]`, `%[port]`
 * @param port device port
 * @param val sent value
 */
void outb(uint16_t port, uint8_t val);

#endif
