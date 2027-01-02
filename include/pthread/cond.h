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

/* C header of yasc module pthread.cond (cond.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_COND_H
#define YASC_MODULE_PTHREAD_COND_H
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

#ifndef YASC_MODULE_PTHREAD_COND_BLOCKS


#define PTHREAD_COND_INITIALIZER {{0}}
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_COND_INITIALIZER
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread.cond
#else
#ifndef __yasc_def_sys_types_pthread_mutex
#define __yasc_def_sys_types_pthread_mutex
typedef struct pthread_mutex {
  long __data[6];
} pthread_mutex_t;
#endif
#ifndef __yasc_def_sys_types_pthread_cond
#define __yasc_def_sys_types_pthread_cond
typedef struct pthread_cond {
  long __data[4];
} pthread_cond_t;
#endif
#ifndef __yasc_def_sys_types_pthread_condattr
#define __yasc_def_sys_types_pthread_condattr
typedef struct pthread_condattr {
  int __flags;
} pthread_condattr_t;
#endif
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
__yasc_unimplemented("threads are not written yet") int pthread_cond_init(pthread_cond_t * cond, pthread_condattr_t const * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_cond_destroy(pthread_cond_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_cond_signal(pthread_cond_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_cond_broadcast(pthread_cond_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_cond_wait(pthread_cond_t * cond, pthread_mutex_t * mutex) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_cond_timedwait(pthread_cond_t * cond, pthread_mutex_t * mutex, struct timespec const * abstime) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_cond_clockwait(pthread_cond_t * cond, pthread_mutex_t * mutex, clockid_t clock_id, struct timespec const * abstime) __attribute__((__nonnull__(1, 2, 4)));
__yasc_unimplemented("threads are not written yet") int pthread_condattr_init(pthread_condattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_condattr_destroy(pthread_condattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_condattr_getclock(pthread_condattr_t const * attr, clockid_t * clock_id) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_condattr_setclock(pthread_condattr_t * attr, clockid_t clock_id) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_condattr_getpshared(pthread_condattr_t const * attr, int * pshared) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_condattr_setpshared(pthread_condattr_t * attr, int pshared) __attribute__((__nonnull__(1)));
#endif

#endif
