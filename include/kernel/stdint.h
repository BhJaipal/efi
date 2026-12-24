/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef STDINT_H
#define STDINT_H

#define hide_copyright
#undef hide_copyright

#ifdef WIN32
typedef unsigned long long u64;
typedef signed long long s64;
#else
typedef unsigned long u64;
typedef signed long s64;
#endif /* ifdef WIN32 */

typedef unsigned int u32;
typedef signed int s32;

typedef unsigned short u16;
typedef signed short s16;

typedef unsigned char u8;
typedef signed char s8;

typedef char uchar;
typedef signed char schar;

typedef unsigned short wuchar;
typedef signed short wschar;

typedef signed char *sstr;
typedef char *ustr;
typedef signed short *wsstr;
typedef unsigned short *wustr;

typedef u64 usize;

#ifndef __cplusplus
#define true (u8)1
#define false (u8)0
#endif // !__cplusplus

#define NULL (void *)0

#endif /* ifndef STDINT_H */
