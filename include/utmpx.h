// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module utmpx (utmpx.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UTMPX_H
#define YASC_MODULE_UTMPX_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <sys/types.h>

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

#ifndef YASC_MODULE_UTMPX_BLOCKS


#define EMPTY 0
#define BOOT_TIME 2
#define NEW_TIME 3
#define OLD_TIME 4
#define INIT_PROCESS 5
#define LOGIN_PROCESS 6
#define USER_PROCESS 7
#define DEAD_PROCESS 8
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr EMPTY
#pragma tcc yasc_constexpr BOOT_TIME
#pragma tcc yasc_constexpr NEW_TIME
#pragma tcc yasc_constexpr OLD_TIME
#pragma tcc yasc_constexpr INIT_PROCESS
#pragma tcc yasc_constexpr LOGIN_PROCESS
#pragma tcc yasc_constexpr USER_PROCESS
#pragma tcc yasc_constexpr DEAD_PROCESS
#endif
#endif

#ifdef __YASC__
#pragma yasc import utmpx
#else
typedef int32_t pid_t;
#ifndef __yasc_def_sys__time_timeval
#define __yasc_def_sys__time_timeval
typedef struct timeval {
  time_t tv_sec;
  suseconds_t tv_usec;
} timeval;
#endif
#ifndef __yasc_def_utmpx_utmpx
#define __yasc_def_utmpx_utmpx
struct utmpx {
  char ut_user[32];
  char ut_id[4];
  char ut_line[32];
  pid_t ut_pid;
  short ut_type;
  struct timeval ut_tv;
};
#endif
__yasc_unimplemented("there is no user accounting database") void setutxent(void);
__yasc_unimplemented("there is no user accounting database") void endutxent(void);
__yasc_unimplemented("there is no user accounting database") struct utmpx * getutxent(void);
__yasc_unimplemented("there is no user accounting database") struct utmpx * getutxid(struct utmpx const * id) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no user accounting database") struct utmpx * getutxline(struct utmpx const * line) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no user accounting database") struct utmpx * pututxline(struct utmpx const * utmpx) __attribute__((__nonnull__(1)));
#endif

#endif
