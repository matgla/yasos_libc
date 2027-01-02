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

/* sched: */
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

/* C header of yasc module pthread.attr (attr.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_ATTR_H
#define YASC_MODULE_PTHREAD_ATTR_H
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

#ifndef YASC_MODULE_PTHREAD_ATTR_BLOCKS


#define PTHREAD_CREATE_JOINABLE 0
#define PTHREAD_CREATE_DETACHED 1
#define PTHREAD_INHERIT_SCHED 0
#define PTHREAD_EXPLICIT_SCHED 1
#define PTHREAD_SCOPE_SYSTEM 0
#define PTHREAD_SCOPE_PROCESS 1
#define PTHREAD_PROCESS_PRIVATE 0
#define PTHREAD_PROCESS_SHARED 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_CREATE_JOINABLE
#pragma tcc yasc_constexpr PTHREAD_CREATE_DETACHED
#pragma tcc yasc_constexpr PTHREAD_INHERIT_SCHED
#pragma tcc yasc_constexpr PTHREAD_EXPLICIT_SCHED
#pragma tcc yasc_constexpr PTHREAD_SCOPE_SYSTEM
#pragma tcc yasc_constexpr PTHREAD_SCOPE_PROCESS
#pragma tcc yasc_constexpr PTHREAD_PROCESS_PRIVATE
#pragma tcc yasc_constexpr PTHREAD_PROCESS_SHARED
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread.attr
#else
typedef unsigned long pthread_t;
#ifndef __yasc_def_sys_types_pthread_attr
#define __yasc_def_sys_types_pthread_attr
typedef struct pthread_attr {
  long __data[8];
} pthread_attr_t;
#endif
#ifndef __yasc_def_sched_sched_param
#define __yasc_def_sched_sched_param
struct sched_param {
  int sched_priority;
};
#endif
__yasc_unimplemented("threads are not written yet") int pthread_attr_init(pthread_attr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_destroy(pthread_attr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getdetachstate(pthread_attr_t const * attr, int * detachstate) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setdetachstate(pthread_attr_t * attr, int detachstate) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getguardsize(pthread_attr_t const * attr, size_t * guardsize) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setguardsize(pthread_attr_t * attr, size_t guardsize) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getinheritsched(pthread_attr_t const * attr, int * inheritsched) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setinheritsched(pthread_attr_t * attr, int inheritsched) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getschedpolicy(pthread_attr_t const * attr, int * schedpolicy) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setschedpolicy(pthread_attr_t * attr, int schedpolicy) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getscope(pthread_attr_t const * attr, int * scope) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setscope(pthread_attr_t * attr, int scope) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getstacksize(pthread_attr_t const * attr, size_t * stacksize) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setstacksize(pthread_attr_t * attr, size_t stacksize) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getschedparam(pthread_attr_t const * attr, struct sched_param * param) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setschedparam(pthread_attr_t * attr, struct sched_param const * param) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_getstack(pthread_attr_t const * attr, void * * stackaddr, size_t * stacksize) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_attr_setstack(pthread_attr_t * attr, void * stackaddr, size_t stacksize) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_getschedparam(pthread_t thread, int * policy, struct sched_param * param) __attribute__((__nonnull__(2, 3)));
__yasc_unimplemented("threads are not written yet") int pthread_setschedparam(pthread_t thread, int policy, struct sched_param const * param) __attribute__((__nonnull__(3)));
__yasc_unimplemented("threads are not written yet") int pthread_setschedprio(pthread_t thread, int prio);
#endif

#endif
