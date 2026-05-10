/**
 * Copyright (C) 2026 BhJaipal <jaipalbhanwariya001@gmail.com>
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
 * @author BhJaipal
 */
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
