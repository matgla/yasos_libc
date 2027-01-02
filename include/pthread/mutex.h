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

/* C header of yasc module pthread.mutex (mutex.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_MUTEX_H
#define YASC_MODULE_PTHREAD_MUTEX_H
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

#ifndef YASC_MODULE_PTHREAD_MUTEX_BLOCKS


#define PTHREAD_MUTEX_NORMAL 0
#define PTHREAD_MUTEX_RECURSIVE 1
#define PTHREAD_MUTEX_ERRORCHECK 2
#define PTHREAD_MUTEX_DEFAULT 0
#define PTHREAD_MUTEX_STALLED 0
#define PTHREAD_MUTEX_ROBUST 1
#define PTHREAD_PRIO_NONE 0
#define PTHREAD_PRIO_INHERIT 1
#define PTHREAD_PRIO_PROTECT 2
#define PTHREAD_MUTEX_INITIALIZER {{0}}
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_MUTEX_NORMAL
#pragma tcc yasc_constexpr PTHREAD_MUTEX_RECURSIVE
#pragma tcc yasc_constexpr PTHREAD_MUTEX_ERRORCHECK
#pragma tcc yasc_constexpr PTHREAD_MUTEX_DEFAULT
#pragma tcc yasc_constexpr PTHREAD_MUTEX_STALLED
#pragma tcc yasc_constexpr PTHREAD_MUTEX_ROBUST
#pragma tcc yasc_constexpr PTHREAD_PRIO_NONE
#pragma tcc yasc_constexpr PTHREAD_PRIO_INHERIT
#pragma tcc yasc_constexpr PTHREAD_PRIO_PROTECT
#pragma tcc yasc_constexpr PTHREAD_MUTEX_INITIALIZER
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread.mutex
#else
#ifndef __yasc_def_sys_types_pthread_mutex
#define __yasc_def_sys_types_pthread_mutex
typedef struct pthread_mutex {
  long __data[6];
} pthread_mutex_t;
#endif
#ifndef __yasc_def_sys_types_pthread_mutexattr
#define __yasc_def_sys_types_pthread_mutexattr
typedef struct pthread_mutexattr {
  int __flags;
} pthread_mutexattr_t;
#endif
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
__yasc_unimplemented("threads are not written yet") int pthread_mutex_init(pthread_mutex_t * mutex, pthread_mutexattr_t const * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_destroy(pthread_mutex_t * mutex) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_lock(pthread_mutex_t * mutex) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_trylock(pthread_mutex_t * mutex) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_unlock(pthread_mutex_t * mutex) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_consistent(pthread_mutex_t * mutex) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_timedlock(pthread_mutex_t * mutex, struct timespec const * abstime) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_clocklock(pthread_mutex_t * mutex, clockid_t clock_id, struct timespec const * abstime) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_getprioceiling(pthread_mutex_t const * mutex, int * prioceiling) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutex_setprioceiling(pthread_mutex_t * mutex, int prioceiling, int * old_ceiling) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_init(pthread_mutexattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_destroy(pthread_mutexattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_getprioceiling(pthread_mutexattr_t const * attr, int * prioceiling) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_setprioceiling(pthread_mutexattr_t * attr, int prioceiling) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_getprotocol(pthread_mutexattr_t const * attr, int * protocol) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_setprotocol(pthread_mutexattr_t * attr, int protocol) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_getpshared(pthread_mutexattr_t const * attr, int * pshared) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_setpshared(pthread_mutexattr_t * attr, int pshared) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_getrobust(pthread_mutexattr_t const * attr, int * robust) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_setrobust(pthread_mutexattr_t * attr, int robust) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_gettype(pthread_mutexattr_t const * attr, int * type) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_mutexattr_settype(pthread_mutexattr_t * attr, int type) __attribute__((__nonnull__(1)));
#endif

#endif
