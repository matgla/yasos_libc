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

/* C header of yasc module pthread.rwlock (rwlock.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_RWLOCK_H
#define YASC_MODULE_PTHREAD_RWLOCK_H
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

#ifndef YASC_MODULE_PTHREAD_RWLOCK_BLOCKS


#define PTHREAD_RWLOCK_INITIALIZER {{0}}
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_RWLOCK_INITIALIZER
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread.rwlock
#else
#ifndef __yasc_def_sys_types_pthread_rwlock
#define __yasc_def_sys_types_pthread_rwlock
typedef struct pthread_rwlock {
  long __data[6];
} pthread_rwlock_t;
#endif
#ifndef __yasc_def_sys_types_pthread_rwlockattr
#define __yasc_def_sys_types_pthread_rwlockattr
typedef struct pthread_rwlockattr {
  int __flags;
} pthread_rwlockattr_t;
#endif
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_init(pthread_rwlock_t * rwlock, pthread_rwlockattr_t const * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_destroy(pthread_rwlock_t * rwlock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_rdlock(pthread_rwlock_t * rwlock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_tryrdlock(pthread_rwlock_t * rwlock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_wrlock(pthread_rwlock_t * rwlock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_trywrlock(pthread_rwlock_t * rwlock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_unlock(pthread_rwlock_t * rwlock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_timedrdlock(pthread_rwlock_t * rwlock, struct timespec const * abstime) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_clockrdlock(pthread_rwlock_t * rwlock, clockid_t clock_id, struct timespec const * abstime) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_timedwrlock(pthread_rwlock_t * rwlock, struct timespec const * abstime) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlock_clockwrlock(pthread_rwlock_t * rwlock, clockid_t clock_id, struct timespec const * abstime) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlockattr_init(pthread_rwlockattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlockattr_destroy(pthread_rwlockattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlockattr_getpshared(pthread_rwlockattr_t const * attr, int * pshared) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_rwlockattr_setpshared(pthread_rwlockattr_t * attr, int pshared) __attribute__((__nonnull__(1)));
#endif

#endif
