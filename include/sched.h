// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>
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

/* C header of yasc module sched (sched.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SCHED_H
#define YASC_MODULE_SCHED_H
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

#ifndef YASC_MODULE_SCHED_BLOCKS


#define SCHED_OTHER 0
#define SCHED_FIFO 1
#define SCHED_RR 2
#define SCHED_SPORADIC 3
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SCHED_OTHER
#pragma tcc yasc_constexpr SCHED_FIFO
#pragma tcc yasc_constexpr SCHED_RR
#pragma tcc yasc_constexpr SCHED_SPORADIC
#endif
#endif

#ifdef __YASC__
#pragma yasc import sched
#else
typedef int32_t pid_t;
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
#ifndef __yasc_def_sched_sched_param
#define __yasc_def_sched_sched_param
struct sched_param {
  int sched_priority;
};
#endif
__yasc_unimplemented("no scheduler: no policies to report or set") int sched_get_priority_max(int policy);
__yasc_unimplemented("no scheduler: no policies to report or set") int sched_get_priority_min(int policy);
__yasc_unimplemented("no scheduler: no policies to report or set") int sched_getscheduler(pid_t pid);
__yasc_unimplemented("no scheduler: no policies to report or set") int sched_setscheduler(pid_t pid, int policy, struct sched_param const * param) __attribute__((__nonnull__(3)));
__yasc_unimplemented("no scheduler: no priorities to report or set") int sched_getparam(pid_t pid, struct sched_param * param) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no scheduler: no priorities to report or set") int sched_setparam(pid_t pid, struct sched_param const * param) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no scheduler: no real-time intervals") int sched_rr_get_interval(pid_t pid, struct timespec * interval) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no scheduler: nothing to yield between") int sched_yield(void);
#endif

#endif
