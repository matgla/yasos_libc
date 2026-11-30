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

/* sys._time: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* signal: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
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

/* C header of yasc module time.timer (timer.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TIME_TIMER_H
#define YASC_MODULE_TIME_TIMER_H
#include <sys/types.h>
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <stddef.h>
#include <sys/types.h>
#include <sys/_time.h>
#include <sys/ucontext.h>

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



#define TIMER_ABSTIME 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr TIMER_ABSTIME
#endif

#ifdef __YASC__
#pragma yasc import time.timer
#else
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
typedef int timer_t;
#ifndef __yasc_def_signal_sigval
#define __yasc_def_signal_sigval
union sigval {
  int sival_int;
  void * sival_ptr;
};
#endif
#ifndef __yasc_def_signal_sigevent
#define __yasc_def_signal_sigevent
struct sigevent {
  int sigev_notify;
  int sigev_signo;
  union sigval sigev_value;
  void(* sigev_notify_function) (union sigval);
  pthread_attr_t * sigev_notify_attributes;
};
#endif
#ifndef __yasc_def_time_timer_itimerspec
#define __yasc_def_time_timer_itimerspec
struct itimerspec {
  struct timespec it_interval;
  struct timespec it_value;
};
#endif
__yasc_unimplemented("the kernel has no per-process timers") int timer_create(clockid_t clockid, struct sigevent * evp, timer_t * timerid) __attribute__((__nonnull__(3)));
__yasc_unimplemented("the kernel has no per-process timers") int timer_delete(timer_t timerid);
__yasc_unimplemented("the kernel has no per-process timers") int timer_getoverrun(timer_t timerid);
__yasc_unimplemented("the kernel has no per-process timers") int timer_gettime(timer_t timerid, struct itimerspec * value) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no per-process timers") int timer_settime(timer_t timerid, int flags, struct itimerspec const * value, struct itimerspec * ovalue) __attribute__((__nonnull__(3)));
#endif

#endif
