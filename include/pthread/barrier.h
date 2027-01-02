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

/* C header of yasc module pthread.barrier (barrier.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_BARRIER_H
#define YASC_MODULE_PTHREAD_BARRIER_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_PTHREAD_BARRIER_BLOCKS

#define PTHREAD_BARRIER_SERIAL_THREAD -1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_BARRIER_SERIAL_THREAD
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread.barrier
#else
#ifndef __yasc_def_sys_types_pthread_barrier
#define __yasc_def_sys_types_pthread_barrier
typedef struct pthread_barrier {
  long __data[4];
} pthread_barrier_t;
#endif
#ifndef __yasc_def_sys_types_pthread_barrierattr
#define __yasc_def_sys_types_pthread_barrierattr
typedef struct pthread_barrierattr {
  int __flags;
} pthread_barrierattr_t;
#endif
__yasc_unimplemented("threads are not written yet") int pthread_barrier_init(pthread_barrier_t * barrier, pthread_barrierattr_t const * attr, unsigned count) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrier_destroy(pthread_barrier_t * barrier) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrier_wait(pthread_barrier_t * barrier) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_init(pthread_barrierattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_destroy(pthread_barrierattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_getpshared(pthread_barrierattr_t const * attr, int * pshared) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_setpshared(pthread_barrierattr_t * attr, int pshared) __attribute__((__nonnull__(1)));
#endif

#endif
