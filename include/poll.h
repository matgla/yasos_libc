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

/* sys._time: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module poll (poll.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_POLL_H
#define YASC_MODULE_POLL_H
#include <sys/types.h>
#include <stddef.h>
#include <stdint.h>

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

#ifndef YASC_MODULE_POLL_BLOCKS


#define POLLIN 0x0001
#define POLLPRI 0x0002
#define POLLOUT 0x0004
#define POLLERR 0x0008
#define POLLHUP 0x0010
#define POLLNVAL 0x0020
#define POLLRDNORM 0x0040
#define POLLRDBAND 0x0080
#define POLLWRNORM 0x0100
#define POLLWRBAND 0x0200
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr POLLIN
#pragma tcc yasc_constexpr POLLPRI
#pragma tcc yasc_constexpr POLLOUT
#pragma tcc yasc_constexpr POLLERR
#pragma tcc yasc_constexpr POLLHUP
#pragma tcc yasc_constexpr POLLNVAL
#pragma tcc yasc_constexpr POLLRDNORM
#pragma tcc yasc_constexpr POLLRDBAND
#pragma tcc yasc_constexpr POLLWRNORM
#pragma tcc yasc_constexpr POLLWRBAND
#endif
#endif

#ifdef __YASC__
#pragma yasc import poll
#else
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
#ifndef __yasc_def_sys_ucontext_sigset
#define __yasc_def_sys_ucontext_sigset
typedef struct sigset {
  unsigned long __bits[128 / sizeof(long)];
} sigset_t;
#endif
#ifndef __yasc_def_poll_pollfd
#define __yasc_def_poll_pollfd
struct pollfd {
  int fd;
  short events;
  short revents;
};
#endif
typedef unsigned int nfds_t;
int poll(struct pollfd * ufds, nfds_t nfds, int timeout);
__yasc_unimplemented("not written yet: use poll") int ppoll(struct pollfd * ufds, nfds_t nfds, struct timespec const * tmo, sigset_t const * sigmask);
#endif

#endif
