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

/* C header of yasc module time.clock (clock.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TIME_CLOCK_H
#define YASC_MODULE_TIME_CLOCK_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <sys/_time.h>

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

#ifndef YASC_MODULE_TIME_CLOCK_BLOCKS

#define CLOCKS_PER_SEC 1000000L
#define TIME_UTC 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr CLOCKS_PER_SEC
#pragma tcc yasc_constexpr TIME_UTC
#endif
#endif

#ifdef __YASC__
#pragma yasc import time.clock
#else
typedef long time_t;
typedef int32_t pid_t;
typedef long clock_t;
clock_t clock(void);
int clock_gettime(clockid_t clockid, struct timespec * res) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the clock\'s resolution is not known") int clock_getres(clockid_t clockid, struct timespec * res);
__yasc_unimplemented("use settimeofday()") int clock_settime(clockid_t clockid, struct timespec const * tp) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there are no CPU-time clocks") int clock_getcpuclockid(pid_t pid, clockid_t * clock_id) __attribute__((__nonnull__(2)));
time_t time(time_t * timep);
__yasc_unimplemented("use clock_gettime()") int timespec_get(struct timespec * ts, int base) __attribute__((__nonnull__(1)));
__yasc_unimplemented("subtract the time_t values") double difftime(time_t time1, time_t time0);
int nanosleep(struct timespec const * req, struct timespec * rem) __attribute__((__nonnull__(1)));
__yasc_unimplemented("use nanosleep()") int clock_nanosleep(clockid_t clockid, int flags, struct timespec const * rqtp, struct timespec * rmtp) __attribute__((__nonnull__(3)));
#endif

#endif
