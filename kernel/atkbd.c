/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#include <port.h>

#define hide_copyright
#undef hide_copyright

void wait_kbd_write() {
    char status;
    do {
        asm volatile ("inb $0x64, %0" : "=a"(status));
    } while (status & 0x2);  // wait for input buffer empty
}

void wait_kbd_read() {
    char status;
    do {
        asm volatile ("inb $0x64, %0" : "=a"(status));
    } while (!(status & 0x1));  // wait for output buffer full
}
void kbd_disable_translation() {
    // 1. send "read config byte" command
    wait_kbd_write();
    outb(0x64, 0x20);

    // 2. read current config
    wait_kbd_read();
    unsigned char config = inb(0x60);

    // 3. clear bit 6 (translation bit)
    config &= ~(1 << 6);

    // 4. write config back
    wait_kbd_write();
    outb(0x64, 0x60);
    wait_kbd_write();
    outb(0x60, config);
}
