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

/* C header of yasc module pthread.thread (thread.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_THREAD_H
#define YASC_MODULE_PTHREAD_THREAD_H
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

#ifndef YASC_MODULE_PTHREAD_THREAD_BLOCKS


#define PTHREAD_NULL 0ul
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_NULL
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread.thread
#else
typedef unsigned long pthread_t;
#ifndef __yasc_def_sys_types_pthread_attr
#define __yasc_def_sys_types_pthread_attr
typedef struct pthread_attr {
  long __data[8];
} pthread_attr_t;
#endif
typedef int clockid_t;
__yasc_unimplemented("threads are not written yet") int pthread_create(pthread_t * thread, pthread_attr_t const * attr, void * (* start_routine) (void * arg), void * arg) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_join(pthread_t thread, void * * value_ptr);
__yasc_unimplemented("threads are not written yet") int pthread_detach(pthread_t thread);
__attribute__((__noreturn__)) void pthread_exit(void * value_ptr);
pthread_t pthread_self(void);
int pthread_equal(pthread_t t1, pthread_t t2);
__yasc_unimplemented("threads are not written yet") int pthread_atfork(void(* prepare) (void), void(* parent) (void), void(* child) (void));
__yasc_unimplemented("threads are not written yet") int pthread_getcpuclockid(pthread_t thread, clockid_t * clock_id) __attribute__((__nonnull__(2)));
#endif

#endif
