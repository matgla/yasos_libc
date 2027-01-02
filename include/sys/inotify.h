// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/* C header of yasc module sys.inotify (inotify.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_INOTIFY_H
#define YASC_MODULE_SYS_INOTIFY_H
#include <stdint.h>
#include <sys/xattr.h>
#include <sys/_attrs.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_unimplemented
#if defined(__TINYC__) && defined(__has_attribute)
#if __has_attribute(__yasc_unimplemented__)
#define __yasc_unimplemented(why) __attribute__((__yasc_unimplemented__(why)))
#endif
#endif
#ifndef __yasc_unimplemented
#if defined(__GNUC__) || defined(__clang__) || defined(__TINYC__)
#define __yasc_unimplemented(why) __attribute__((__deprecated__("unimplemented: " why)))
#else
#define __yasc_unimplemented(why)
#endif
#endif
#endif

#ifndef YASC_MODULE_SYS_INOTIFY_BLOCKS

#define IN_ACCESS 0x00000001
#define IN_ATTRIB 0x00000002
#define IN_CLOSE_WRITE 0x00000004
#define IN_CLOSE_NOWRITE 0x00000008
#define IN_CREATE 0x00000010
#define IN_DELETE 0x00000020
#define IN_DELETE_SELF 0x00000040
#define IN_MODIFY 0x00000080
#define IN_MOVE_SELF 0x00000100
#define IN_MOVED_FROM 0x00000200
#define IN_MOVED_TO 0x00000400
#define IN_OPEN 0x00000800
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr IN_ACCESS
#pragma tcc yasc_constexpr IN_ATTRIB
#pragma tcc yasc_constexpr IN_CLOSE_WRITE
#pragma tcc yasc_constexpr IN_CLOSE_NOWRITE
#pragma tcc yasc_constexpr IN_CREATE
#pragma tcc yasc_constexpr IN_DELETE
#pragma tcc yasc_constexpr IN_DELETE_SELF
#pragma tcc yasc_constexpr IN_MODIFY
#pragma tcc yasc_constexpr IN_MOVE_SELF
#pragma tcc yasc_constexpr IN_MOVED_FROM
#pragma tcc yasc_constexpr IN_MOVED_TO
#pragma tcc yasc_constexpr IN_OPEN
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.inotify
#else
__yasc_unimplemented("the kernel has no inotify") int inotify_init(void);
__yasc_unimplemented("the kernel has no inotify") int inotify_init1(int flags);
__yasc_unimplemented("the kernel has no inotify") int inotify_add_watch(int fd, char const * pathname, uint32_t mask) __attribute__((__nonnull__(2)));
#ifndef __yasc_def_sys_inotify_inotify_event
#define __yasc_def_sys_inotify_inotify_event
struct inotify_event {
  int wd;
  uint32_t mask;
  uint32_t cookie;
  uint32_t len;
  char name[];
};
#endif
#endif

#endif
