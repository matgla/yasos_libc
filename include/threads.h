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

/* C header of yasc module threads (threads.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_THREADS_H
#define YASC_MODULE_THREADS_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <sys/types.h>
#include <time.h>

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

#ifndef YASC_MODULE_THREADS_BLOCKS


#define thrd_success 0
#define thrd_busy 1
#define thrd_error 2
#define thrd_nomem 3
#define thrd_timedout 4

#define ONCE_FLAG_INIT {0}

#define mtx_plain 0
#define mtx_recursive 1
#define mtx_timed 2

#define TSS_DTOR_ITERATIONS 4

#if ! __cplusplus && __STDC_VERSION__ < 202311L
#ifndef __YASC__
#define thread_local _Thread_local
#endif
#endif
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr thrd_success
#pragma tcc yasc_constexpr thrd_busy
#pragma tcc yasc_constexpr thrd_error
#pragma tcc yasc_constexpr thrd_nomem
#pragma tcc yasc_constexpr thrd_timedout
#pragma tcc yasc_constexpr ONCE_FLAG_INIT
#pragma tcc yasc_constexpr mtx_plain
#pragma tcc yasc_constexpr mtx_recursive
#pragma tcc yasc_constexpr mtx_timed
#pragma tcc yasc_constexpr TSS_DTOR_ITERATIONS
#endif
#endif

#ifdef __YASC__
#pragma yasc import threads
#else
typedef unsigned long pthread_t;
typedef unsigned int pthread_key_t;
#ifndef __yasc_def_sys_types_pthread_once
#define __yasc_def_sys_types_pthread_once
typedef struct pthread_once {
  int __done;
} pthread_once_t;
#endif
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
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef pthread_t thrd_t;
typedef int(* thrd_start_t) (void * arg);
__yasc_unimplemented("threads are not written yet") int thrd_create(thrd_t * thr, thrd_start_t func, void * arg) __attribute__((__nonnull__(1, 2)));
thrd_t thrd_current(void);
__yasc_unimplemented("threads are not written yet") int thrd_detach(thrd_t thr);
int thrd_equal(thrd_t thr0, thrd_t thr1);
__attribute__((__noreturn__)) void thrd_exit(int res);
__yasc_unimplemented("threads are not written yet") int thrd_join(thrd_t thr, int * res);
__yasc_unimplemented("threads are not written yet") int thrd_sleep(struct timespec const * duration, struct timespec * remaining) __attribute__((__nonnull__(1)));
void thrd_yield(void);
typedef pthread_once_t once_flag;
void call_once(once_flag * flag, void(* func) (void)) __attribute__((__nonnull__(1, 2)));
typedef pthread_mutex_t mtx_t;
__yasc_unimplemented("threads are not written yet") int mtx_init(mtx_t * mtx, int type) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") void mtx_destroy(mtx_t * mtx) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int mtx_lock(mtx_t * mtx) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int mtx_timedlock(mtx_t * mtx, struct timespec const * ts) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int mtx_trylock(mtx_t * mtx) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int mtx_unlock(mtx_t * mtx) __attribute__((__nonnull__(1)));
typedef pthread_cond_t cnd_t;
__yasc_unimplemented("threads are not written yet") int cnd_init(cnd_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") void cnd_destroy(cnd_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int cnd_signal(cnd_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int cnd_broadcast(cnd_t * cond) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int cnd_wait(cnd_t * cond, mtx_t * mtx) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int cnd_timedwait(cnd_t * cond, mtx_t * mtx, struct timespec const * ts) __attribute__((__nonnull__(1, 2, 3)));
typedef pthread_key_t tss_t;
typedef void(* tss_dtor_t) (void * val);
__yasc_unimplemented("threads are not written yet") int tss_create(tss_t * key, tss_dtor_t dtor) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") void tss_delete(tss_t key);
__yasc_unimplemented("threads are not written yet") void * tss_get(tss_t key);
__yasc_unimplemented("threads are not written yet") int tss_set(tss_t key, void * val);
#endif

#endif
