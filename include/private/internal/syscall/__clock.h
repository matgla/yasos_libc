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

/* C header of yasc module internal.syscall.clock (clock.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_CLOCK_H
#define YASC_MODULE_INTERNAL_SYSCALL_CLOCK_H
#include <private/internal/syscall/__core.h>

#ifdef __YASC__
#pragma yasc import internal.syscall.clock
#else
struct timeval;
struct timezone;
struct timespec;
#ifndef __yasc_def_internal_syscall_clock_gettimeofday_context
#define __yasc_def_internal_syscall_clock_gettimeofday_context
typedef struct gettimeofday_context {
  struct timeval * tv;
  struct timezone * tz;
} gettimeofday_context;
#endif
#ifndef __yasc_def_internal_syscall_clock_settimeofday_context
#define __yasc_def_internal_syscall_clock_settimeofday_context
typedef struct settimeofday_context {
  const struct timeval * tv;
  const struct timezone * tz;
} settimeofday_context;
#endif
#ifndef __yasc_def_internal_syscall_clock_nanosleep_context
#define __yasc_def_internal_syscall_clock_nanosleep_context
typedef struct nanosleep_context {
  const struct timespec * req;
  struct timespec * rem;
} nanosleep_context;
#endif
#ifndef __yasc_def_internal_syscall_clock_time_context
#define __yasc_def_internal_syscall_clock_time_context
typedef struct time_context {
  time_t * timep;
  time_t * result;
} time_context;
#endif
#endif

#endif
