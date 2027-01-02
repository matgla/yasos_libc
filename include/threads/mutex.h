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

/* C header of yasc module threads.mutex (mutex.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_THREADS_MUTEX_H
#define YASC_MODULE_THREADS_MUTEX_H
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

#ifndef YASC_MODULE_THREADS_MUTEX_BLOCKS


#define mtx_plain 0
#define mtx_recursive 1
#define mtx_timed 2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr mtx_plain
#pragma tcc yasc_constexpr mtx_recursive
#pragma tcc yasc_constexpr mtx_timed
#endif
#endif

#ifdef __YASC__
#pragma yasc import threads.mutex
#else
#ifndef __yasc_def_sys_types_pthread_mutex
#define __yasc_def_sys_types_pthread_mutex
typedef struct pthread_mutex {
  long __data[6];
} pthread_mutex_t;
#endif
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef pthread_mutex_t mtx_t;
__yasc_unimplemented("threads are not written yet") int mtx_init(mtx_t * mtx, int type) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") void mtx_destroy(mtx_t * mtx) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int mtx_lock(mtx_t * mtx) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int mtx_timedlock(mtx_t * mtx, struct timespec const * ts) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int mtx_trylock(mtx_t * mtx) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int mtx_unlock(mtx_t * mtx) __attribute__((__nonnull__(1)));
#endif

#endif
