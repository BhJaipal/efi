/** SPDX-License-Identifier: GPL-3.0-or-later */
/** Copyright (c) 2026 BhJaipal <jaipalbhanwariya001@gmail.com> */
#ifndef STDINT_H
#define STDINT_H

#define hide_copyright
#undef hide_copyright

#ifdef WIN32
typedef unsigned long long  uint64_t;
typedef signed   long long  sint64_t;
#else
typedef unsigned long       uint64_t;
typedef signed   long       sint64_t;
#endif /* ifdef WIN32 */

typedef unsigned int        uint32_t;
typedef signed   int        sint32_t;

typedef unsigned short      uint16_t;
typedef signed   short      sint16_t;

typedef unsigned char       uint8_t;
typedef signed   char       sint8_t;

typedef          char       uchar_t;
typedef signed   char       schar_t;

typedef unsigned short      wuchar_t;
typedef signed   short      wschar_t;

typedef signed   char       *sstr_t;
typedef          char       *ustr_t;
typedef signed   short      *wsstr_t;
typedef unsigned short      *wustr_t;

typedef uint64_t            size_t;

#ifndef __cplusplus
typedef char  bool;
#endif /* ifndef __cplusplus */

#ifndef __cplusplus
typedef char bool;
#define true  (uint8_t) 1
#define false (uint8_t) 0
#endif // !__cplusplus

#define NULL (void *) 0

#endif /* ifndef STDINT_H */
