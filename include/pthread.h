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

/* C header of yasc module pthread (pthread.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PTHREAD_H
#define YASC_MODULE_PTHREAD_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <sys/types.h>
#include <sched.h>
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

#ifndef YASC_MODULE_PTHREAD_BLOCKS


#define PTHREAD_NULL 0ul


#define PTHREAD_CREATE_JOINABLE 0
#define PTHREAD_CREATE_DETACHED 1
#define PTHREAD_INHERIT_SCHED 0
#define PTHREAD_EXPLICIT_SCHED 1
#define PTHREAD_SCOPE_SYSTEM 0
#define PTHREAD_SCOPE_PROCESS 1
#define PTHREAD_PROCESS_PRIVATE 0
#define PTHREAD_PROCESS_SHARED 1

#define PTHREAD_ONCE_INIT {0}

#define PTHREAD_CANCEL_ENABLE 0
#define PTHREAD_CANCEL_DISABLE 1
#define PTHREAD_CANCEL_DEFERRED 0
#define PTHREAD_CANCEL_ASYNCHRONOUS 1
#define PTHREAD_CANCELED ((void *)-1)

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

#define PTHREAD_COND_INITIALIZER {{0}}

#define PTHREAD_RWLOCK_INITIALIZER {{0}}

#define PTHREAD_BARRIER_SERIAL_THREAD -1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PTHREAD_NULL
#pragma tcc yasc_constexpr PTHREAD_CREATE_JOINABLE
#pragma tcc yasc_constexpr PTHREAD_CREATE_DETACHED
#pragma tcc yasc_constexpr PTHREAD_INHERIT_SCHED
#pragma tcc yasc_constexpr PTHREAD_EXPLICIT_SCHED
#pragma tcc yasc_constexpr PTHREAD_SCOPE_SYSTEM
#pragma tcc yasc_constexpr PTHREAD_SCOPE_PROCESS
#pragma tcc yasc_constexpr PTHREAD_PROCESS_PRIVATE
#pragma tcc yasc_constexpr PTHREAD_PROCESS_SHARED
#pragma tcc yasc_constexpr PTHREAD_ONCE_INIT
#pragma tcc yasc_constexpr PTHREAD_CANCEL_ENABLE
#pragma tcc yasc_constexpr PTHREAD_CANCEL_DISABLE
#pragma tcc yasc_constexpr PTHREAD_CANCEL_DEFERRED
#pragma tcc yasc_constexpr PTHREAD_CANCEL_ASYNCHRONOUS
#pragma tcc yasc_constexpr PTHREAD_CANCELED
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
#pragma tcc yasc_constexpr PTHREAD_COND_INITIALIZER
#pragma tcc yasc_constexpr PTHREAD_RWLOCK_INITIALIZER
#pragma tcc yasc_constexpr PTHREAD_BARRIER_SERIAL_THREAD
#endif
#endif

#ifdef __YASC__
#pragma yasc import pthread
#else
typedef unsigned long pthread_t;
typedef unsigned int pthread_key_t;
#ifndef __yasc_def_sys_types_pthread_once
#define __yasc_def_sys_types_pthread_once
typedef struct pthread_once {
  int __done;
} pthread_once_t;
#endif
#ifndef __yasc_def_sys_types_pthread_attr
#define __yasc_def_sys_types_pthread_attr
typedef struct pthread_attr {
  long __data[8];
} pthread_attr_t;
#endif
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
typedef volatile int pthread_spinlock_t;
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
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
int pthread_once(pthread_once_t * once_control, void(* init_routine) (void)) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_key_create(pthread_key_t * key, void(* destructor) (void * value)) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_key_delete(pthread_key_t key);
__yasc_unimplemented("threads are not written yet") void * pthread_getspecific(pthread_key_t key);
__yasc_unimplemented("threads are not written yet") int pthread_setspecific(pthread_key_t key, void const * value);
__yasc_unimplemented("threads are not written yet") int pthread_cancel(pthread_t thread);
__yasc_unimplemented("threads are not written yet") int pthread_setcancelstate(int state, int * oldstate);
__yasc_unimplemented("threads are not written yet") int pthread_setcanceltype(int type, int * oldtype);
__yasc_unimplemented("threads are not written yet") void pthread_testcancel(void);
__yasc_unimplemented("threads are not written yet") void pthread_cleanup_push(void(* routine) (void * arg), void * arg) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") void pthread_cleanup_pop(int execute);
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
__yasc_unimplemented("threads are not written yet") int pthread_barrier_init(pthread_barrier_t * barrier, pthread_barrierattr_t const * attr, unsigned count) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrier_destroy(pthread_barrier_t * barrier) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrier_wait(pthread_barrier_t * barrier) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_init(pthread_barrierattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_destroy(pthread_barrierattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_getpshared(pthread_barrierattr_t const * attr, int * pshared) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("threads are not written yet") int pthread_barrierattr_setpshared(pthread_barrierattr_t * attr, int pshared) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_spin_init(pthread_spinlock_t * lock, int pshared) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_spin_destroy(pthread_spinlock_t * lock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_spin_lock(pthread_spinlock_t * lock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_spin_trylock(pthread_spinlock_t * lock) __attribute__((__nonnull__(1)));
__yasc_unimplemented("threads are not written yet") int pthread_spin_unlock(pthread_spinlock_t * lock) __attribute__((__nonnull__(1)));
#endif

#endif
